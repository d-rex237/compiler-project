%option noyywrap yylineno

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.tab.h"

int lex_errors = 0;

/* Run before every rule: remember which line the current token is on. */
#define YY_USER_ACTION yylloc.first_line = yylloc.last_line = yylineno;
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

{LETTER}({LETTER}|{DIGIT})*   { strncpy(yylval.id, yytext, sizeof(yylval.id) - 1);
                                yylval.id[sizeof(yylval.id) - 1] = '\0';
                                return TOK_ID; }
{DIGIT}+\.{DIGIT}+            { yylval.fval = atof(yytext); return TOK_FLOAT_LIT; }
{DIGIT}+                      { yylval.ival = atoi(yytext); return TOK_INT_LIT; }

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