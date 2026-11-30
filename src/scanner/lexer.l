%option noyywrap yylineno

%{
#include <stdio.h>
#include "tokens.h"

int lex_errors = 0;
%}

DIGIT   [0-9]
LETTER  [a-zA-Z_]

%%

"int"       { return TOK_KW_INT; }
"float"     { return TOK_KW_FLOAT; }
"if"        { return TOK_KW_IF; }
"else"      { return TOK_KW_ELSE; }
"while"     { return TOK_KW_WHILE; }
"print"     { return TOK_KW_PRINT; }

{LETTER}({LETTER}|{DIGIT})*   { return TOK_ID; }
{DIGIT}+\.{DIGIT}+            { return TOK_FLOAT_LIT; }
{DIGIT}+                      { return TOK_INT_LIT; }

"<="    { return TOK_LE; }
">="    { return TOK_GE; }
"=="    { return TOK_EQ; }
"!="    { return TOK_NE; }
"<"     { return TOK_LT; }
">"     { return TOK_GT; }
"="     { return TOK_ASSIGN; }
"+"     { return TOK_PLUS; }
"-"     { return TOK_MINUS; }
"*"     { return TOK_STAR; }
"/"     { return TOK_SLASH; }
"("     { return TOK_LPAREN; }
")"     { return TOK_RPAREN; }
"{"     { return TOK_LBRACE; }
"}"     { return TOK_RBRACE; }
";"     { return TOK_SEMI; }

"//".*        { /* comment: skip it */ }
[ \t\r\n]+    { /* whitespace: skip it */ }

.   { fprintf(stderr, "lexical: line %d: illegal character '%s'\n",
              yylineno, yytext);
      lex_errors++; }

%%