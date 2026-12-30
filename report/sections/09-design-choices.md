# 9. Three justified design choices

The brief asks for three design choices, each with a justification.

## 9.1 Local (block-local) optimisation rather than global dataflow

**Choice.** All four optimisation passes operate on one basic block at a
time; no global dataflow analysis (reaching definitions, live variables
across the CFG) is performed.

**Justification.** The source language is small and its programs short,
so the marginal gain from global analysis is small while the
implementation cost (worklist dataflow solver, lattice definitions,
transfer functions per instruction kind) is large and error-prone. The
four local passes already cover the cases the test suite exercises, and
their meaning-preservation proofs are short enough to be written out in
full in Section 6 — a property the brief values. Global analysis is listed
in Section 10 as future work.

## 9.2 Graph-colouring register allocation with spilling

**Choice.** Register allocation is by graph colouring of the interference
graph built from liveness ranges (`interference.c`,
`register_allocator.c`), with spilling when a temporary cannot be coloured.

**Justification.** The alternative — linear-scan allocation — is simpler
but allocates suboptimally on the small, branch-heavy blocks this language
produces, where live ranges interleave. Graph colouring is the standard
method for exactly this shape of code and is well understood. Spilling is
supported so that programs with more simultaneously-live temporaries than
registers still compile correctly.

## 9.3 Sethi-Ullman numbering for expression evaluation order

**Choice.** The code generator evaluates expression trees in Sethi-Ullman
order (`sethi_ullman.c`), choosing the child with the larger Sethi-Ullman
number first.

**Justification.** Sethi-Ullman order minimises the number of registers
needed to evaluate an expression tree without spilling, for any tree, by
a standard theorem. For an expression language like Topic 4's, expressions
are the dominant construct, so the payoff is direct. The implementation is
a straightforward post-order traversal that computes the number and orders
the children; it is described in Section 7.
