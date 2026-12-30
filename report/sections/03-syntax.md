# 3. Syntax analysis

The parser is a Bison LR grammar (`src/parser/parser.y`). It builds an
abstract syntax tree (`ast.c`, `ast.h`). Expression precedence and
associativity are declared with `%left`/`%right`, and the dangling-`else`
ambiguity is resolved by preferring to attach `else` to the nearest `if`.
