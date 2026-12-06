import Hidama.FlowRV
/-!
# Spike 5036: FlowRV compiled into microKanren

The FlowRV model's instruction semantics (`opImm`, `opReg`, the branch tests, loads and stores) become microKanren
goals: each basic block of an RV64 program is one rule over its 32 register terms, each instruction a fresh variable
and a functional op goal, a branch a disjunction of two exclusive guards, and a jump to the next block a suspended
call (the trampoline, one unit of fuel). Memory is a value threaded through the state. The gate is one kernel step:
a unification, a functional op, a load or store, a fresh variable, or a forced suspension.
-/
namespace Hidama.FlowRVKanren

open Hidama.FlowRV

inductive Term where
  | variable (index : Nat)
  | atom (value : UInt64)
  deriving Inhabited, BEq

structure State where
  substitution : Array (Option Term)
  memory : ByteArray
  memoryBase : UInt64
  /-- Kernel steps on this answer's path. -/
  steps : Nat := 0
  /-- Disjunctions taken: each also ran one failed guard unification on the other side. -/
  branches : Nat := 0

instance : Inhabited State := ⟨{ substitution := #[], memory := ByteArray.empty, memoryBase := 0 }⟩

inductive Stream where
  | empty
  | mature (state : State) (rest : Stream)
  | immature (force : Unit → Stream)

instance : Inhabited Stream := ⟨.empty⟩

abbrev Goal := State → Stream

partial def walk (state : State) : Term → Term
  | .variable index =>
    match state.substitution[index]? with
    | some (some bound) => walk state bound
    | _ => .variable index
  | atom => atom

def unify (left right : Term) : Goal := fun state =>
  let state := { state with steps := state.steps + 1 }
  match walk state left, walk state right with
  | .atom a, .atom b => if a == b then .mature state .empty else .empty
  | .variable a, .variable b =>
    if a == b then .mature state .empty
    else .mature { state with substitution := state.substitution.set! a (some (.variable b)) } .empty
  | .variable a, value => .mature { state with substitution := state.substitution.set! a (some value) } .empty
  | value, .variable b => .mature { state with substitution := state.substitution.set! b (some value) } .empty

def fresh (body : Term → Goal) : Goal := fun state =>
  let index := state.substitution.size
  body (.variable index) { state with substitution := state.substitution.push none, steps := state.steps + 1 }

partial def mplus : Stream → Stream → Stream
  | .empty, other => other
  | .mature state rest, other => .mature state (mplus rest other)
  | .immature force, other => .immature fun _ => mplus other (force ())

partial def bind : Stream → Goal → Stream
  | .empty, _ => .empty
  | .mature state rest, goal => mplus (goal state) (bind rest goal)
  | .immature force, goal => .immature fun _ => bind (force ()) goal

def disj (left right : Goal) : Goal := fun state => mplus (left state) (right state)
def conj (left right : Goal) : Goal := fun state => bind (left state) right

/-- A moded functional op: both inputs ground, the output unified with the model's result. -/
def apply (operation : UInt64 → UInt64 → UInt64) (left right output : Term) : Goal := fun state =>
  match walk state left, walk state right with
  | .atom a, .atom b => unify output (.atom (operation a b)) { state with steps := state.steps + 1 }
  | _, _ => .empty

def readLittle (memory : ByteArray) (offset width : Nat) : UInt64 :=
  (List.range width).foldr (fun k value => (value <<< 8) ||| (memory.get! (offset + k)).toUInt64) 0

def writeLittle (memory : ByteArray) (offset width : Nat) (value : UInt64) : ByteArray :=
  (List.range width).foldl (fun memory k => memory.set! (offset + k) (value >>> (8 * k).toUInt64).toUInt8) memory

def inArena (state : State) (address : UInt64) (width : Nat) : Bool :=
  address ≥ state.memoryBase && (address - state.memoryBase).toNat + width ≤ state.memory.size

/-- LOAD: the address from a ground base register plus the immediate; out-of-arena fails, as the model halts. -/
def load (width : Nat) (signed : Bool) (base : Term) (offset : UInt64) (output : Term) : Goal := fun state =>
  match walk state base with
  | .atom value =>
    let address := value + offset
    if !inArena state address width then .empty
    else
      let raw := readLittle state.memory (address - state.memoryBase).toNat width
      let loaded := if signed then sext raw.toNat (width * 8) else raw
      unify output (.atom loaded) { state with steps := state.steps + 1 }
  | _ => .empty

def store (width : Nat) (base : Term) (offset : UInt64) (value : Term) : Goal := fun state =>
  match walk state base, walk state value with
  | .atom baseValue, .atom stored =>
    let address := baseValue + offset
    if !inArena state address width then .empty
    else .mature { state with memory := writeLittle state.memory (address - state.memoryBase).toNat width stored,
                              steps := state.steps + 1 } .empty
  | _, _ => .empty

abbrev Registers := Array Term
/-- A compiled block: given the program's dispatch and the incoming register terms, its goal. -/
abbrev Block := (UInt64 → Registers → Goal) → Registers → Goal

def setRegister (registers : Registers) (index : Nat) (value : Term) : Registers :=
  if index == 0 then registers else registers.set! index value

/-- The trampoline: a jump is a suspended call to the target block. -/
def jump (dispatch : UInt64 → Registers → Goal) (target : UInt64) (registers : Registers) : Goal := fun state =>
  .immature fun _ => dispatch target registers state

/-- Takes a disjunction branch: counted so that the other side's failed guard is in the gate total. -/
def taken (goal : Goal) : Goal := fun state => goal { state with branches := state.branches + 1 }

def branchTest (f3 : Nat) (a b : UInt64) : UInt64 :=
  b2u (match f3 with
    | 0 => a == b
    | 1 => a != b
    | 4 => decide (toS a < toS b)
    | 5 => decide (toS a ≥ toS b)
    | 6 => a < b
    | 7 => a ≥ b
    | _ => false)

def fetchWord (code : ByteArray) (codeBase pc : UInt64) : UInt32 :=
  (readLittle code (pc - codeBase).toNat 4).toUInt32

/-- `wrongAdd` plants a fault for the gate's control: ADD compiles as SUB. -/
structure CompileOptions where
  wrongAdd : Bool := false

/-- Compiles the straight-line run from `pc` up to and including its terminator, or up to the next leader. -/
partial def compileFrom (options : CompileOptions) (code : ByteArray) (codeBase : UInt64) (leaders : List UInt64)
    (pc : UInt64) (first : Bool) : Block :=
  if !first && leaders.contains pc then fun dispatch registers => jump dispatch pc registers
  else if (pc - codeBase).toNat + 4 > code.size then fun _ _ _ => .empty
  else
  let ins := fetchWord code codeBase pc
  let opcode := fld ins 0 7
  let rd := fld ins 7 5
  let f3 := fld ins 12 3
  let f7 := fld ins 25 7
  let rs1 := fld ins 15 5
  let rs2 := fld ins 20 5
  let immI := sext (fld ins 20 12) 12
  let immU := sext (ins.toNat &&& 0xfffff000) 32
  let immS := sext (fld ins 25 7 * 32 + fld ins 7 5) 12
  let immB := sext (fld ins 31 1 * 4096 + fld ins 7 1 * 2048 + fld ins 25 6 * 32 + fld ins 8 4 * 2) 13
  let immJ := sext (fld ins 31 1 * (2 ^ 20) + fld ins 12 8 * (2 ^ 12) + fld ins 20 1 * (2 ^ 11) + fld ins 21 10 * 2) 21
  let next := pc + 4
  let rest := fun (_ : Unit) => compileFrom options code codeBase leaders next false
  let arithmetic (operation : UInt64 → UInt64 → UInt64) (second : Registers → Term) : Block :=
    let continuation := rest ()
    fun dispatch registers =>
      fresh fun output => conj (apply operation registers[rs1]! (second registers) output)
        (continuation dispatch (setRegister registers rd output))
  match opcode with
  | 0x37 => let continuation := rest (); fun dispatch registers => continuation dispatch (setRegister registers rd (.atom immU))
  | 0x17 => let continuation := rest (); fun dispatch registers => continuation dispatch (setRegister registers rd (.atom (pc + immU)))
  | 0x13 => arithmetic (fun a b => opImm f3 ins a b) (fun _ => .atom immI)
  | 0x1b => arithmetic (fun a b => opImm32 f3 ins a b) (fun _ => .atom immI)
  | 0x33 =>
    let operation := if options.wrongAdd && f3 == 0 && f7 == 0 then fun a b => a - b else fun a b => opReg f3 f7 a b
    arithmetic operation (fun registers => registers[rs2]!)
  | 0x3b => arithmetic (fun a b => opReg32 f3 f7 a b) (fun registers => registers[rs2]!)
  | 0x03 =>
    let width := match f3 % 4 with | 0 => 1 | 1 => 2 | 2 => 4 | _ => 8
    let continuation := rest ()
    fun dispatch registers =>
      fresh fun output => conj (load width (f3 < 4) registers[rs1]! immI output)
        (continuation dispatch (setRegister registers rd output))
  | 0x23 =>
    let width := match f3 with | 0 => 1 | 1 => 2 | 2 => 4 | _ => 8
    let continuation := rest ()
    fun dispatch registers => conj (store width registers[rs1]! immS registers[rs2]!) (continuation dispatch registers)
  | 0x63 =>
    fun dispatch registers =>
      fresh fun outcome => conj (apply (branchTest f3) registers[rs1]! registers[rs2]! outcome)
        (disj (conj (unify outcome (.atom 1)) (taken (jump dispatch (pc + immB) registers)))
              (conj (unify outcome (.atom 0)) (taken (jump dispatch next registers))))
  | 0x6f => fun dispatch registers => jump dispatch (pc + immJ) (setRegister registers rd (.atom (pc + 4)))
  | 0x67 =>
    fun dispatch registers state =>
      match walk state registers[rs1]! with
      | .atom base => jump dispatch ((base + immI) &&& (~~~ (1 : UInt64))) (setRegister registers rd (.atom (pc + 4))) state
      | _ => .empty
  | 0x0f => let continuation := rest (); fun dispatch registers => continuation dispatch registers
  | _ => fun _ _ _ => .empty

/-- Block leaders: the entry, every branch and jump target, and the instruction after each. -/
def leadersOf (code : ByteArray) (codeBase entry : UInt64) : List UInt64 := Id.run do
  let mut leaders := [entry]
  for k in [0:code.size / 4] do
    let pc := codeBase + (4 * k).toUInt64
    let ins := fetchWord code codeBase pc
    match fld ins 0 7 with
    | 0x63 =>
      leaders := (pc + sext (fld ins 31 1 * 4096 + fld ins 7 1 * 2048 + fld ins 25 6 * 32 + fld ins 8 4 * 2) 13) :: (pc + 4) :: leaders
    | 0x6f =>
      leaders := (pc + sext (fld ins 31 1 * (2 ^ 20) + fld ins 12 8 * (2 ^ 12) + fld ins 20 1 * (2 ^ 11) + fld ins 21 10 * 2) 21) :: (pc + 4) :: leaders
    | 0x67 => leaders := (pc + 4) :: leaders
    | _ => pure ()
  return leaders.eraseDups

/-- The compiled program: one rule per leader, plus the halt rule at the return sentinel, which binds the result
    variable (index 0) to a0. -/
structure Program where
  blocks : List (UInt64 × Block)
  sentinel : UInt64

def compile (options : CompileOptions) (code : ByteArray) (codeBase entry sentinel : UInt64) : Program :=
  let leaders := leadersOf code codeBase entry
  { blocks := leaders.map fun leader => (leader, compileFrom options code codeBase leaders leader true), sentinel }

partial def dispatch (program : Program) (target : UInt64) (registers : Registers) : Goal :=
  if target == program.sentinel then unify (.variable 0) registers[10]!
  else match program.blocks.lookup target with
    | some block => block (dispatch program) registers
    | none => fun _ => .empty

/-- Pulls the first answer, forcing suspensions with fuel; each force is one step. -/
partial def pull (fuel forces : Nat) : Stream → Option State × Nat
  | .empty => (none, forces)
  | .mature state _ => (some state, forces)
  | .immature force => if fuel == 0 then (none, forces) else pull (fuel - 1) (forces + 1) (force ())

structure Outcome where
  result : Option UInt64
  memory : ByteArray
  gates : Nat

/-- Runs the program from `entry` with `arguments` in a0.. and ra at the sentinel. -/
def runKanren (program : Program) (memory : ByteArray) (memoryBase entry : UInt64) (arguments : List UInt64)
    (fuel : Nat) : Outcome :=
  let registers : Registers := (Array.range 32).map fun index =>
    if index == 1 then .atom program.sentinel
    else if 10 ≤ index && index < 10 + arguments.length then .atom arguments[index - 10]!
    else .atom 0
  let start : State := { substitution := #[none], memory, memoryBase }
  match pull fuel 0 (dispatch program entry registers start) with
  | (some state, forces) =>
    let result := match walk state (.variable 0) with | .atom value => some value | _ => none
    { result, memory := state.memory, gates := state.steps + state.branches + forces }
  | (none, forces) => { result := none, memory, gates := forces }

/-- The reference: the FlowRV model's own `step`, until the pc reaches the sentinel. -/
def runModel (arena : ByteArray) (memoryBase entry sentinel : UInt64) (arguments : List UInt64) (budget : Nat) :
    Option UInt64 × List UInt8 × Nat := Id.run do
  let registers := (List.range 32).map fun index =>
    if index == 1 then sentinel else if 10 ≤ index && index < 10 + arguments.length then arguments[index - 10]! else 0
  let mut machine : Machine := { x := registers, mem := arena.toList, memBase := memoryBase, pc := entry }
  let mut count := 0
  for _ in [0:budget] do
    if machine.pc == sentinel then return (some (rget machine.x 10), machine.mem, count)
    match step machine with
    | (.ok, next) => machine := next; count := count + 1
    | _ => return (none, machine.mem, count)
  return (none, machine.mem, count)

end Hidama.FlowRVKanren
