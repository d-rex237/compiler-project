# T-diagram — how the Topic 4 compiler is built

A T-diagram shows a translator as a "T": source language on the left arm,
target language on the right arm, implementation language in the middle.

## 1. The compiler itself

        source: OPTILANG              target: 3-address asm
                 \                      /
                  \                    /
                   +------------------+
                   |   optilang-cc    |   (built in C)
                   +------------------+
                   |        C         |
                   +------------------+

The compiler translates OPTILANG source to 3-address assembly. It is
implemented in C and built with Flex, Bison and gcc.

## 2. Building the compiler

     C source of optilang-cc       3-address asm
              \                          /
               \                        /
                +----------------------+
                | gcc + flex + bison   |   (C toolchain)
                +----------------------+
                |         C            |
                +----------------------+

`gcc` plus `flex` (scanner generator) and `bison` (parser generator)
together build the compiler from its C sources.

## 3. Running the compiler

     test.src (OPTILANG)            test.s (3-address asm)
              \                          /
               \                        /
                +----------------------+
                |     optilang-cc      |   (built by step 2)
                +----------------------+
                |         C            |
                +----------------------+

The built compiler runs on any platform that can execute the compiled C
binary; it reads `test.src` and writes `test.s`.

## 4. Cross-compile (for reference only)

This project does not cross-compile: the compiler is built and run on the
same architecture.
