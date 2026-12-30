# 4. Semantic analysis and symbol table

The symbol table (`src/semantic/symtab.c`) stores each declared variable's
name and type. `typecheck.c` enforces declaration-before-use, rejects
redeclaration, and enforces the type rules: `int` and `float` are the only
types; mixing `int` and `float` in an expression promotes the `int` to
`float`; assigning a `float` to an `int` is an error.
