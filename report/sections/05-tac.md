# 5. Intermediate code

The intermediate representation is three-address code (`src/ir/tac.c`,
`tac_gen.c`). Instructions are `res = a op b`, `res = a`, `res = itof a`,
`print a`, `goto L`, `if a rel b goto L`, and `label L`. The generator
walks the AST and emits instructions for expressions, assignments,
`if`/`else`, and `while`.
