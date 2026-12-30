# Contributions

Project: Topic 4 mini-compiler (CENP4111)

## Phase log

| Phase | What I did | Commits / PRs | Hand calculation signed | Design choice written |
|-------|------------|---------------|-------------------------|-----------------------|
| P0 Setup | Repo structure, .gitignore, .gitattributes, README, Makefile | b951009 | | |
| P1 Scanner | Flex scanner wired to Bison (token values, line numbers) | 0b5d6f4 | | |
| P2 Parser | Bison grammar with precedence and dangling else | 669e9fe | | |
| P3 Semantic | Symbol table interface, type checking | 0ac997b | | |
| P4 TAC | Three-address code generation | ffb1fac | | |
| P5 Blocks and CFG | Basic-block partitioner, CFG builder, DOT export | 2f94cf3, e13ceb0 | | |
| P6 Optimiser | Constant fold, algebraic simplify, copy propagate, dead-code removal, peephole driver | 2f94cf3 | | |
| P7 Back end | Sethi-Ullman, liveness, interference, register allocator, asm codegen | bb2cf89, 0ac997b | | |
| P8 Driver and tests | Driver with --ast flag, error reporting, test framework | 83701f0, 7db9d5a | | |
| P9 Report | Nellyprincedev — all report sections 1-10, T-diagram | | | |

## Contributors

### Nellyprincedev (branch `D-Nelly`)

| Commit | What |
|---|---|
| docs(contributions) | Filled P0-P8 phase log from git history |
| docs: T-diagram | `docs/t-diagram.md` — Module 1 T-diagram |
| docs(report) skeleton | `report/README.md` |
| docs(report) §6 | Optimisation and CFG with meaning-preservation proofs |
| docs(report) §7 | Code generation and register allocation |
| docs(report) §8 | Theorems: correctness, termination, Sethi-Ullman |
| docs(report) §9 | Three justified design choices |
| docs(report) §1-5 | Front-end and TAC sections |
| docs(report) §10 | Limits and future work |
