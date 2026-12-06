import Hidama.FlowRVKanren
open Hidama.FlowRVKanren

def memoryBase : UInt64 := 0x10000
def dataOffset : Nat := 0x1000
def sentinel : UInt64 := memoryBase + 0x800

/-- The seated person's 23 pose cells (x, level, z), relative to the chair's slot. -/
def seated : List (Int × Int × Int) := Id.run do
  let mut cells := []
  for x in [-1, 1] do
    for z in [-1, 1] do cells := cells ++ [(x, 0, z)]
  for level in [0:4] do
    for x in [-1, 1] do cells := cells ++ [(x, Int.ofNat level - 3, -3)]
  for level in [4:7] do
    for x in [-1, 1] do cells := cells ++ [(x, Int.ofNat level - 3, 1)]
  for level in [4:6] do
    for x in [-3, 3] do cells := cells ++ [(x, Int.ofNat level - 3, 1)]
  return cells ++ [(0, 4, 1)]

def arenaFor (code : ByteArray) : ByteArray := Id.run do
  let mut arena := ByteArray.mk (Array.replicate (dataOffset + 24 * seated.length) 0)
  for k in [0:code.size] do arena := arena.set! k (code.get! k)
  let mut offset := dataOffset
  for (x, y, z) in seated do
    for value in [x, y, z] do
      arena := writeLittle arena offset 8 (UInt64.ofInt value)
      offset := offset + 8
  return arena

def main (arguments : List String) : IO UInt32 := do
  let code ← IO.FS.readBinFile (arguments.headD "sit.bin")
  let repeats := (arguments[1]?.bind String.toNat?).getD 2000
  let arena := arenaFor code
  let entry := memoryBase
  let callArguments (turn : Nat) : List UInt64 :=
    [memoryBase + dataOffset.toUInt64, seated.length.toUInt64, 0, 3, 0, turn.toUInt64]
  let program := compile {} code memoryBase entry sentinel
  let planted := compile { wrongAdd := true } code memoryBase entry sentinel
  let mut failures := 0
  let mut instructions := 0
  let mut gates := 0
  for turn in [0:4] do
    let (modelResult, modelMemory, count) := runModel arena memoryBase entry sentinel (callArguments turn) 100000
    let outcome := runKanren program arena memoryBase entry (callArguments turn) 100000
    let same := outcome.result == modelResult && outcome.memory.toList == modelMemory
    let control := runKanren planted arena memoryBase entry (callArguments turn) 100000
    let controlCaught := !(control.result == modelResult && control.memory.toList == modelMemory)
    IO.println s!"turn {turn}: model {count} instructions, kanren {outcome.gates} gates, k = {(outcome.gates.toFloat / count.toFloat)}, bit-identical {same}, planted control caught {controlCaught}"
    if !same || !controlCaught then failures := failures + 1
    instructions := instructions + count
    gates := gates + outcome.gates
  -- Throughput on one core: repeat the turn-1 call.
  let start ← IO.monoNanosNow
  let mut check := 0
  for k in [0:repeats] do
    let outcome := runKanren program arena memoryBase entry (callArguments (1 + k % 1)) 100000
    check := check + outcome.gates + (outcome.memory.get! dataOffset).toNat
  let elapsed := (← IO.monoNanosNow) - start
  let gatesPerRun := gates / 4
  let instructionsPerRun := instructions / 4
  let seconds := elapsed.toFloat / 1.0e9
  IO.println s!"kanren: {repeats} runs in {seconds} s, {(repeats * gatesPerRun).toFloat / seconds / 1.0e6} M gates/s, {(repeats * instructionsPerRun).toFloat / seconds / 1.0e6} M instructions/s (check {check})"
  let start ← IO.monoNanosNow
  let modelRepeats := repeats / 10 + 1
  let mut modelCheck := 0
  for _ in [0:modelRepeats] do
    let (_, _, count) := runModel arena memoryBase entry sentinel (callArguments 1) 100000
    modelCheck := modelCheck + count
  let modelSeconds := ((← IO.monoNanosNow) - start).toFloat / 1.0e9
  IO.println s!"model step (List arena): {(modelRepeats * instructionsPerRun).toFloat / modelSeconds / 1.0e6} M instructions/s (check {modelCheck})"
  return if failures == 0 then 0 else 1
