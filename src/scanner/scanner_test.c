#include <stdio.h>
#include "parser.tab.h"
#include "errors.h"

/* The parser normally defines these; the scanner test has no parser. */
YYSTYPE yylval;
YYLTYPE yylloc;

extern int yylex(void);
extern char *yytext;
extern int yylineno;
extern FILE *yyin;


static const char *token_name(int t) {
    switch (t) {
        case TOK_KW_INT:    return "KW_INT";
        case TOK_KW_FLOAT:  return "KW_FLOAT";
        case TOK_KW_IF:     return "KW_IF";
        case TOK_KW_ELSE:   return "KW_ELSE";
        case TOK_KW_WHILE:  return "KW_WHILE";
        case TOK_KW_PRINT:  return "KW_PRINT";
        case TOK_ID:        return "ID";
        case TOK_INT_LIT:   return "INT_LIT";
        case TOK_FLOAT_LIT: return "FLOAT_LIT";
        case TOK_PLUS:      return "PLUS";
        case TOK_MINUS:     return "MINUS";
        case TOK_STAR:      return "STAR";
        case TOK_SLASH:     return "SLASH";
        case TOK_ASSIGN:    return "ASSIGN";
        case TOK_LT:        return "LT";
        case TOK_GT:        return "GT";
        case TOK_LE:        return "LE";
        case TOK_GE:        return "GE";
        case TOK_EQ:        return "EQ";
        case TOK_NE:        return "NE";
        case TOK_LPAREN:    return "LPAREN";
        case TOK_RPAREN:    return "RPAREN";
        case TOK_LBRACE:    return "LBRACE";
        case TOK_RBRACE:    return "RBRACE";
        case TOK_SEMI:      return "SEMI";
        default:            return "UNKNOWN";
    }
}

int main(int argc, char **argv) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (yyin == NULL) {
            perror(argv[1]);
            return 1;
        }
    }
    int t;
    while ((t = yylex()) != 0) {      /* yylex returns 0 at the end of input */
        printf("line %-3d %-10s %s\n", yylineno, token_name(t), yytext);
    }
        printf("-- %d lexical error(s)\n", error_count());
    return error_count() ? 1 : 0;
}