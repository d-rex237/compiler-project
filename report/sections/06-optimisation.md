# 6. Optimisation and CFG

## 6.1 Basic blocks and CFG

The TAC is split into basic blocks by `src/optimiser/basic_blocks.c`.
A leader is (i) the first instruction, (ii) any instruction that is a jump
target (a label), (iii) the instruction after a jump. Each block runs from
one leader to the next.

The CFG is built by `cfg.c`: a block whose last instruction is `goto L`
has one successor (the block starting at `L`); an `ifgoto` has two
successors (the jump target and the fall-through); any other block falls
through to the next. The CFG is exportable to Graphviz with `--cfg`
(`cfg_dot.c`).

## 6.2 Local optimisations

Four passes run on each block, iterated to a fixed point by `optimise()`
in `peephole.c`. Each pass is local (it rewrites one instruction using
only its own operands) and each is meaning-preserving.

### 6.2.1 Constant folding (`constant_fold`)

**Rule.** If both operands of an arithmetic instruction are constants,
replace it by `res = <computed constant>`.

**Meaning preservation.** The TAC semantics defines arithmetic on
constants as the corresponding mathematical operation on their values.
Evaluating it at compile time yields the same value that the run-time
instruction would yield, so every subsequent use of `res` reads the same
value. Division by zero is **not** folded, so a program that divides by
zero still raises the run-time error it would have raised before folding.

### 6.2.2 Algebraic simplification (`algebraic_simplify`)

**Rules.** `x + 0 -> x`, `x - 0 -> x`, `x * 1 -> x`, `x * 0 -> 0`, `x / 1 -> x`.

**Meaning preservation.** Each rule is an arithmetic identity in the
source language's semantics (integers and floats, bounded, no NaN or
infinity). The rewritten instruction defines the same value for `res`.
`x * 0 -> 0` is safe only because the source language has no side effects
in expressions and no NaN — both hold here. `x / 0` is **not** simplified.

### 6.2.3 Copy propagation (`copy_propagate`)

**Rule.** If `t = v` is followed, before either `t` or `v` is written, by
an instruction that uses `t`, replace that use by `v`.

**Meaning preservation.** Between the copy and the use, neither `t` nor
`v` is assigned, so `t` and `v` hold the same value at the use. The
rewritten instruction reads the same value it read before. The pass is
local to one block, so it does not need to reason about CFG paths.

### 6.2.4 Dead-code removal (`remove_dead_code`)

**Rule.** If an instruction defines `res` and `res` is not used later in
the same block before being redefined, replace it by `nop` and drop it.

**Meaning preservation.** The instruction had no observable effect: its
result is overwritten before any read, so removing it cannot change the
values read by any later instruction. The pass is local, so it only needs
to show the definition is dead within its own block — conservative but
sound.

## 6.3 Fixed-point iteration

The four passes are run in order on every block, and the whole sequence is
repeated until no pass reports a rewrite. Because every pass is
meaning-preserving and each rewrite strictly reduces (or leaves unchanged)
the number of instructions, the iteration terminates: the number of
instructions is a non-increasing natural number bounded below by zero.

## 6.4 Test evidence

`tests/valid/opt_demo.src` exercises folding, simplification and copy
propagation; `tests/expected/opt_demo.out` is the expected optimised TAC.
`tests/valid/no_fold_div0.src` confirms that division by zero is not folded.
