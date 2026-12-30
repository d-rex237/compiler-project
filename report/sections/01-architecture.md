# 1. Architecture and phases

The compiler is a pipeline of six stages: scanner, parser, type checker,
TAC generator, optimiser, and code generator, driven by `src/driver/main.c`.
Each stage is a separate source directory and can be inspected with a
command-line flag (`--ast`, `--tac`, `--opt`, `--blocks`, `--cfg`, `--su`,
`--live`, `--graph`, `--alloc`, `--asm`). The build and bootstrap are shown
in the T-diagram in `docs/t-diagram.md`.
