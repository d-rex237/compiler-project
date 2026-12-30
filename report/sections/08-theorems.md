# 8. Theorems

## 8.1 Correctness of the local optimisations

**Theorem.** Each of the four passes in Section 6 preserves the
input-output behaviour of the program.

**Proof sketch.** For each pass, the argument in Section 6 shows that any
instruction the pass rewrites computes, on every input that reaches it,
the same value as the original instruction. Since the rest of the program
sees only the values computed by instructions, and the set of live values
at every program point is unchanged, the observable behaviour (print output
and error behaviour) is unchanged. Since the passes are run to a fixed
point and each is individually sound, their composition is sound.

## 8.2 Termination of the optimisation loop

**Theorem.** The fixed-point loop in `optimise()` terminates.

**Proof.** Let N be the number of TAC instructions. Constant folding and
algebraic simplification replace an instruction by a copy or constant
(same count); copy propagation replaces a use by a variable (same count);
dead-code removal replaces an instruction by `nop` (count unchanged during
the pass) and the `nop`s are deleted after the pass (count decreases).
Deletion strictly decreases N whenever at least one `nop` is produced.
Between deletions, the other passes cannot loop: they only rewrite
instructions whose operands are constants or copies, and a rewrite
strictly reduces the "distance" from constants along a chain, so a fixed
point is reached in finitely many iterations. Hence the loop terminates.

## 8.3 Sethi-Ullman optimality

**Theorem (Sethi-Ullman).** For an expression tree T, the minimum number
of registers needed to evaluate T without spilling is given by the
Sethi-Ullman number su(T):
- su(leaf) = 1
- su(node) = max(su(left), su(right)) if su(left) != su(right)
- su(node) = su(left) + 1 if su(left) = su(right)

**Proof.** Standard; see Sethi & Ullman (1970). The implementation in
`sethi_ullman.c` computes exactly this number and orders evaluation so
that the child with the larger su is evaluated first, achieving the bound.
