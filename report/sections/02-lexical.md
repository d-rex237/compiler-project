# 2. Lexical analysis

The scanner is a Flex specification (`src/scanner/lexer.l`). Tokens:
identifiers, integer and float literals, the keywords `int`, `float`,
`if`, `else`, `while`, `print`, the operators `+ - * /`, the comparisons
`< > <= >= == !=`, the punctuation `( ) { } ; =`, and comments starting
with `//`. Longest-match applies; keywords take priority over identifiers.
