# Spike 5036: FlowRV compiled into microKanren

The FlowRV model (`domain/spec/Hidama/FlowRV.lean`) compiled into microKanren goals (`Hidama/FlowRVKanren.lean`).
Each basic block is one rule over 32 register terms, each instruction a fresh variable and a moded functional op,
a branch a disjunction of two exclusive guards, a jump a suspended call (one unit of fuel), memory a threaded value.
The gate is one kernel step: a unification, a functional op, a load or store, a fresh variable, or a forced
suspension. The failed guard of each taken disjunction counts too.

Workload: the chair's `sit` script (`sit.c`, RV64I, gcc -O2, 37 instructions), placing the seated person's 23
pose cells at the slot, for each of the 4 facings. Reference: the model's own `step` until the return sentinel.

Build `sit.bin`: `riscv64-linux-gnu-gcc -march=rv64i -mabi=lp64 -O2 -ffreestanding -nostdlib -fno-pic -fno-jump-tables -c sit.c -o sit.o && riscv64-linux-gnu-objcopy -O binary -j .text sit.o sit.bin`. Run, from `hidama-fdb/domain/spec`: `lake build flowrv-kanren-bench && .lake/build/bin/flowrv-kanren-bench ../../spike/5036-flowrv-kanren/sit.bin 2000`

## Baseline (this desk, one core)

| Facing | Instructions | Gates | k (gates per instruction) | Bit-identical | Planted ADD-as-SUB caught |
|---|---|---|---|---|---|
| 0 | 358 | 1,212 | 3.39 | yes | yes |
| 1 | 404 | 1,373 | 3.40 | yes | yes |
| 2 | 358 | 1,028 | 2.87 | yes | yes |
| 3 | 404 | 1,235 | 3.06 | yes | yes |

Throughput: 1.44 M gates/s (0.45 M instructions/s) per core. The model's `step` over its List arena: 0.010 M
instructions/s. C++ FlowRV: about 70 M instructions/s.

## Scale unit: CPK-count of `use` primitives

The owner's unit (2026-12-06): 156,716 concurrent `use(actor, object, interaction)` primitives, one character using
one smart object each. One `sit` firing costs about 1,200 gates (k ≈ 3.2 over about 380 instructions); a CPK burst
where every character sits in the same tick is about 1.9 × 10^8 gates. Holding the result is physics, every tick:
1.11 M FlowRV instructions per pair-tick today (interactor-avbd-guest spike/chair-pairs), so about 3.6 M gates at
this k. That is 5.6 × 10^11 gates per tick for the CPK count, or 8.4 × 10^12 gates/s at 15 Hz.

## Frontier: gates per core per second

| Change | M gates/s (two runs) | Kept |
|---|---|---|
| Baseline, branch = disjunction | 1.35, 1.46 | yes |
| Guarded choice: pick the side by the ground outcome before forking the state | 1.46, 1.45 | no, inside noise; forking is not the cost |
