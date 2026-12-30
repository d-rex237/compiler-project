# 10. Limits and future work

- Optimisation is block-local; no global dataflow is performed (Section 9.1).
- No loop-invariant code motion, no common-subexpression elimination.
- Register allocation is greedy; a linear-scan or Chaitin-Briggs allocator
  would be more aggressive.
- The source language has no functions, so no calling convention or
  activation records are implemented (this is Topic 4's scope; Topic 11
  covers that).
- Float division by zero is not guarded at compile time (only integer
  division by zero is, in `constant_fold`).
