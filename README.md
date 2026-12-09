# Topic 4 Mini-Compiler

A compiler for a small toy language (int/float variables, arithmetic, if/else,
while, print) that produces assembly for an imaginary machine. The focus is the
back end: basic blocks, local optimisation, Sethi-Ullman labelling and
graph-colouring register allocation with spilling.

Course: CENP4111 Introduction to Compiler Construction
The University of Bamenda, COLTECH

## Requirements

gcc, flex, bison, make, python3 (used by the tests to run the assembly),
graphviz (optional, only for drawing the control-flow graph).

## Build and test

    make          build ./compiler
    make test     run every test (should end with "0 failed")
    make clean    remove generated files

## Use

    ./compiler [options] program.src

Options that print what a phase produced:

    --ast  --symtab  --tac  --opt  --blocks  --cfg  --su
    --live  --graph  --alloc  --asm

Options that control the compiler:

    --no-opt      do not optimise
    --no-su       evaluate the left operand first (no Sethi-Ullman ordering)
    --regs N      use N registers (1 to 16, default 4)
    -o out.asm    write the assembly to a file

Draw the control-flow graph (needs graphviz):

    ./compiler --cfg program.src
    dot -Tpng build/cfg.dot -o build/cfg.png

Run the generated assembly:

    ./compiler -o build/out.asm program.src
    python3 scripts/simulate.py build/out.asm

Exit codes: 0 success, 1 the program has errors, 2 wrong use of the compiler.

## The language

    int a;  float x = 2.5;
    a = 3 * 4 + 1;
    while (a > 0) { if (a < 5) print a; else print x * 2;  a = a - 3; }

Types: int and float (an int is converted to float when mixed; float to int
is an error). Operators: + - * /. Comparisons: < > <= >= == !=.
Comments start with //. Variables must be declared before use.

## How it works

    source -> scanner (Flex) -> parser (Bison) -> syntax tree -> type check
           -> three-address code -> basic blocks + CFG -> local optimisations
           -> liveness -> interference graph -> register allocation (colouring)
           -> assembly

## Repository layout

    src/scanner    lexer.l (Flex)
    src/parser     parser.y (Bison), ast.c / ast.h
    src/semantic   symbol table and type checker
    src/ir         three-address code
    src/optimiser  basic blocks, CFG, local optimisations
    src/codegen    Sethi-Ullman, liveness, interference, allocation, assembly
    src/driver     main.c and the shared error reporter
    tests          valid/, invalid/, scanner/, expected/
    scripts        run_tests.sh, simulate.py, check_equivalence.py
    docs           notes for each phase
    report         the final report

See CONTRIBUTIONS.md for who did what.