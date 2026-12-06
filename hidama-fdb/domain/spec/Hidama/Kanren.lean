import Hidama.Tuple
import Std.Data.HashMap
/-!
# hidama — the microKanren kernel of the logic API, version 1

The evaluator of `docs/design/ecto-wire-v1.md` (V-Sekai-fire/hidama-netphysd#57): microKanren (Hemann and
Friedman 2013) over interleaving streams, with tabling, `not` and `collect` in strata, and fuel spent per
forced suspension. It reads the store only through `RangeRead`, the rows of one key range, so a server
gives it FDB range reads and the wire corpus gives it a list of rows.

A stream is empty, an answer before the rest, a suspension, or a failure that ends every stream it
reaches. Suspensions sit at `relation` and `fresh`. The tables, the stratum and the fuel are the
`Machine`, threaded through every step, so the kernel is a pure function of the reads.
-/
namespace Hidama.Kanren

open Hidama.TupleCodec

/-- The pinned relation of rule rows: key `(relation, clause)`, value `(variables, head, body)`. -/
def ruleRelation : Int := -1
def defaultFuel : Nat := 10000000

inductive Term where
  | atom (element : Element)
  | var (id : Nat)
  | pair (car cdr : Term)
  deriving BEq, Inhabited

/-- A parsed wire term: variables are de Bruijn levels until a goal runs. -/
inductive Pattern where
  | atom (element : Element)
  | level (index : Nat)
  | pair (car cdr : Pattern)
  | term (value : Term)
  deriving Inhabited

inductive Operator where
  | less | lessOrEqual | greater | greaterOrEqual | notEqual
  deriving Inhabited

inductive Goal where
  | unify (left right : Pattern)
  | fresh (count : Nat) (body : Goal)
  | conj (goals : List Goal)
  | disj (goals : List Goal)
  | relation (id : Int) (keys values : List Pattern)
  | negation (body : Goal)
  | compare (operator : Operator) (left right : Pattern)
  | collect (count : Nat) (template : Pattern) (body : Goal) (list : Pattern)
  /-- A stored rule as a goal over a call's arguments. -/
  | clause (variables : Nat) (head : List Pattern) (arguments : List Term) (body : Goal)
  deriving Inhabited

structure Failure where
  code : String
  detail : List Element := []
  deriving Inhabited

/-- One stored row: its key columns and its value columns. -/
abbrev Row := List Element × List Element

/-- The rows of `relation` whose key starts with `keyPrefix`, in key order: the kernel's only read. -/
abbrev RangeRead := Int → List Element → List Row

/-! ## Parsing wire goals -/

def Operator.ofName? : String → Option Operator
  | "<" => some .less
  | "<=" => some .lessOrEqual
  | ">" => some .greater
  | ">=" => some .greaterOrEqual
  | "!=" => some .notEqual
  | _ => none

def goalTags : List String := ["==", "fresh", "conj", "disj", "relation", "not", "compare", "collect"]

def malformed : Failure := { code := "malformed" }

partial def parseTerm (depth : Nat) : Element → Except Failure Pattern
  | .nested [.integer 0, element] => pure (.atom element)
  | .nested [.integer 1, .integer level] =>
      match level with
      | .ofNat index => if index < depth then pure (.level index) else throw malformed
      | .negSucc _ => throw malformed
  | .nested [.integer 2, car, cdr] => return .pair (← parseTerm depth car) (← parseTerm depth cdr)
  | _ => throw malformed

def parseTerms (depth : Nat) (terms : List Element) : Except Failure (List Pattern) :=
  terms.mapM (parseTerm depth)

/-- Checks a wire goal at `depth` variables in scope, and that every relation it names is catalogued. -/
partial def parseGoal (catalogued : Int → Bool) (depth : Nat) : Element → Except Failure Goal
  | .nested (.string tag :: arguments) =>
      match tag, arguments with
      | "==", [left, right] => return .unify (← parseTerm depth left) (← parseTerm depth right)
      | "fresh", [.integer (.ofNat count), body] => return .fresh count (← parseGoal catalogued (depth + count) body)
      | "conj", goals => return .conj (← goals.mapM (parseGoal catalogued depth))
      | "disj", goals => return .disj (← goals.mapM (parseGoal catalogued depth))
      | "relation", [.integer id, .nested keys, .nested values] => do
          unless catalogued id do throw { code := "unknown_relation", detail := [.integer id] }
          return .relation id (← parseTerms depth keys) (← parseTerms depth values)
      | "not", [body] => return .negation (← parseGoal catalogued depth body)
      | "compare", [.string name, left, right] =>
          match Operator.ofName? name with
          | some operator => return .compare operator (← parseTerm depth left) (← parseTerm depth right)
          | none => throw malformed
      | "collect", [.integer (.ofNat count), template, body, list] =>
          return .collect count (← parseTerm (depth + count) template)
            (← parseGoal catalogued (depth + count) body) (← parseTerm depth list)
      | other, _ =>
          if goalTags.contains other then throw malformed
          else throw { code := "unsupported", detail := [.string other] }
  | _ => throw malformed

/-! ## Terms and substitutions -/

abbrev Substitution := Std.HashMap Nat Term

structure State where
  substitution : Substitution
  /-- The next fresh variable. -/
  counter : Nat
  deriving Inhabited

partial def walk (substitution : Substitution) : Term → Term
  | .var id =>
      match substitution.get? id with
      | some bound => walk substitution bound
      | none => .var id
  | term => term

partial def walkDeep (substitution : Substitution) (term : Term) : Term :=
  match walk substitution term with
  | .pair car cdr => .pair (walkDeep substitution car) (walkDeep substitution cdr)
  | other => other

partial def resolve (levels : List Nat) : Pattern → Term
  | .atom element => .atom element
  | .level index => .var (levels.getD index 0)
  | .pair car cdr => .pair (resolve levels car) (resolve levels cdr)
  | .term value => value

mutual
  partial def unify (substitution : Substitution) (left right : Term) : Option Substitution :=
    let left := walk substitution left
    let right := walk substitution right
    if left == right then some substitution
    else
      match left, right with
      | .var id, other => some (substitution.insert id other)
      | other, .var id => some (substitution.insert id other)
      | .pair leftCar leftCdr, .pair rightCar rightCdr =>
          unifyAll substitution [leftCar, leftCdr] [rightCar, rightCdr]
      -- Atoms are equal when their packed bytes are, so 1 and 1.0 never unify.
      | .atom leftElement, .atom rightElement =>
          if pack [leftElement] == pack [rightElement] then some substitution else none
      | _, _ => none

  partial def unifyAll (substitution : Substitution) : List Term → List Term → Option Substitution
    | [], [] => some substitution
    | left :: lefts, right :: rights =>
        match unify substitution left right with
        | some extended => unifyAll extended lefts rights
        | none => none
    | _, _ => none
end

partial def ground : Term → Bool
  | .atom _ => true
  | .pair car cdr => ground car && ground cdr
  | .var _ => false

/-- A term on the wire: unbound variables become `(1, k)` numbered by first appearance in `names`. -/
partial def toWire (names : List Nat) : Term → Element × List Nat
  | .atom element => (.nested [.integer 0, element], names)
  | .var id =>
      match names.idxOf? id with
      | some index => (.nested [.integer 1, .integer index], names)
      | none => (.nested [.integer 1, .integer names.length], names ++ [id])
  | .pair car cdr =>
      let (carWire, afterCar) := toWire names car
      let (cdrWire, afterCdr) := toWire afterCar cdr
      (.nested [.integer 2, carWire, cdrWire], afterCdr)

def toWireAll (terms : List Term) : List Element :=
  (terms.foldl (fun (wire, names) term => let (element, next) := toWire names term; (wire ++ [element], next))
    ([], [])).1

partial def termOfWire : Element → Term
  | .nested [.integer 1, .integer index] => .var index.toNat
  | .nested [.integer 2, car, cdr] => .pair (termOfWire car) (termOfWire cdr)
  | .nested [.integer 0, element] => .atom element
  | element => .atom element

partial def variablesOfWire : Element → Nat
  | .nested [.integer 1, .integer index] => index.toNat + 1
  | .nested [.integer 2, car, cdr] => max (variablesOfWire car) (variablesOfWire cdr)
  | _ => 0

def reify (variables : Nat) (state : State) (projection : List Pattern) : List Element :=
  toWireAll (projection.map fun pattern => walkDeep state.substitution (resolve (List.range variables) pattern))

/-! ## Tables and the machine -/

/-- A call variant: the relation and its packed, reified arguments. -/
abbrev Variant := Int × List UInt8

def variantLess (left right : Variant) : Bool :=
  left.1 < right.1 || (left.1 == right.1 && lexLt left.2 right.2)

structure Entry where
  id : Int
  keyCount : Nat
  wire : List Element
  stratum : Nat
  complete : Bool
  /-- Ground answers keyed by their packed argument tuple. -/
  answers : List (List UInt8 × List Term)
  deriving Inhabited

structure Machine where
  tables : List (Variant × Entry) := []
  stratum : Nat := 0
  leading : List Nat := []
  fuel : Nat
  deriving Inhabited

inductive AnswerStream where
  | empty
  | cons (state : State) (rest : AnswerStream)
  | suspended (force : Machine → AnswerStream × Machine)
  | failed (reason : String)

instance : Inhabited AnswerStream := ⟨.empty⟩

abbrev Kernel := StateM Machine

def delay (action : Kernel AnswerStream) : AnswerStream :=
  .suspended fun machine => Id.run (action.run machine)

def ofStates (states : List State) : AnswerStream := states.foldr .cons .empty

/-- `mplus` swaps when its first stream is immature: this is the interleaving. -/
partial def mplus : AnswerStream → AnswerStream → AnswerStream
  | .empty, second => second
  | .failed reason, _ => .failed reason
  | .cons state rest, second => .cons state (mplus rest second)
  | .suspended force, second =>
      .suspended fun machine => let (forced, after) := force machine; (mplus second forced, after)

partial def bind (stream : AnswerStream) (goal : State → Kernel AnswerStream) : Kernel AnswerStream :=
  match stream with
  | .empty => pure .empty
  | .failed reason => pure (.failed reason)
  | .cons state rest => do
      let first ← goal state
      let others ← bind rest goal
      pure (mplus first others)
  | .suspended force =>
      pure (.suspended fun machine => let (forced, after) := force machine; Id.run ((bind forced goal).run after))

/-- Pulls up to `count` answers (all of them for `none`); forcing a suspension costs one unit of fuel. -/
partial def take (count : Option Nat) (stream : AnswerStream) : Kernel (Except String (List State × AnswerStream)) := do
  match count, stream with
  | some 0, _ => pure (.ok ([], stream))
  | _, .empty => pure (.ok ([], .empty))
  | _, .failed reason => pure (.error reason)
  | _, .cons state rest =>
      match ← take (count.map (· - 1)) rest with
      | .ok (states, remainder) => pure (.ok (state :: states, remainder))
      | .error reason => pure (.error reason)
  | _, .suspended force =>
      let machine ← get
      match machine.fuel with
      | 0 => pure (.error "fuel_exhausted")
      | remaining + 1 =>
          let (forced, after) := force { machine with fuel := remaining }
          set after
          take count forced

/-- The body of a `not` or a `collect` needs complete answers, so it is a stratum of its own. -/
def inStratum (evaluation : Kernel α) : Kernel α := do
  let outer := (← get).stratum
  modify fun machine => { machine with stratum := outer + 1 }
  let result ← evaluation
  modify fun machine => { machine with stratum := outer }
  pure result

/-- The answers of `goal` with `variables` fresh variables, as a stream to `take` from. -/
def run (_read : RangeRead) (_variables : Nat) (_goal : Goal) : Kernel AnswerStream :=
  pure .empty

end Hidama.Kanren
