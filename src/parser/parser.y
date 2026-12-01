%code requires {
#include "ast.h"
}

%{
#include <stdio.h>
#include "ast.h"

int yylex(void);
void yyerror(const char *msg);

Node *program_root = NULL;   /* the finished tree */
int syntax_errors = 0;
%}

%locations
%define parse.error verbose

%union {
    int    ival;
    double fval;
    char   id[32];
    Node  *node;
    Type   type;
    RelOp  rel;
}

%token TOK_KW_INT TOK_KW_FLOAT TOK_KW_IF TOK_KW_ELSE TOK_KW_WHILE TOK_KW_PRINT
%token <id>   TOK_ID
%token <ival> TOK_INT_LIT
%token <fval> TOK_FLOAT_LIT
%token TOK_PLUS TOK_MINUS TOK_STAR TOK_SLASH TOK_ASSIGN
%token TOK_LT TOK_GT TOK_LE TOK_GE TOK_EQ TOK_NE
%token TOK_LPAREN TOK_RPAREN TOK_LBRACE TOK_RBRACE TOK_SEMI

/* Dangling else: "else" binds to the nearest "if". */
%nonassoc LOWER_THAN_ELSE
%nonassoc TOK_KW_ELSE

%type <node> stmt_list stmt cond expr term factor
%type <type> type
%type <rel>  relop

%%

program
    : stmt_list                         { program_root = $1; }
    ;

stmt_list
    : stmt_list stmt                    { $$ = append_stmt($1, $2); }
    | stmt                              { $$ = $1; }
    ;

stmt
    : type TOK_ID TOK_SEMI
        { $$ = mk_decl($1, $2, NULL, @2.first_line); }
    | type TOK_ID TOK_ASSIGN expr TOK_SEMI
        { $$ = mk_decl($1, $2, $4, @2.first_line); }
    | TOK_ID TOK_ASSIGN expr TOK_SEMI
        { $$ = mk_assign($1, $3, @1.first_line); }
    | TOK_KW_PRINT expr TOK_SEMI
        { $$ = mk_print($2, @1.first_line); }
    | TOK_KW_IF TOK_LPAREN cond TOK_RPAREN stmt %prec LOWER_THAN_ELSE
        { $$ = mk_if($3, $5, NULL, @1.first_line); }
    | TOK_KW_IF TOK_LPAREN cond TOK_RPAREN stmt TOK_KW_ELSE stmt
        { $$ = mk_if($3, $5, $7, @1.first_line); }
    | TOK_KW_WHILE TOK_LPAREN cond TOK_RPAREN stmt
        { $$ = mk_while($3, $5, @1.first_line); }
    | TOK_LBRACE stmt_list TOK_RBRACE
        { $$ = mk_block($2, @1.first_line); }
    ;

type
    : TOK_KW_INT                        { $$ = T_INT; }
    | TOK_KW_FLOAT                      { $$ = T_FLOAT; }
    ;

cond
    : expr relop expr                   { $$ = mk_cond($2, $1, $3, @2.first_line); }
    ;

relop
    : TOK_LT { $$ = REL_LT; }
    | TOK_GT { $$ = REL_GT; }
    | TOK_LE { $$ = REL_LE; }
    | TOK_GE { $$ = REL_GE; }
    | TOK_EQ { $$ = REL_EQ; }
    | TOK_NE { $$ = REL_NE; }
    ;

expr
    : expr TOK_PLUS term                { $$ = mk_binop('+', $1, $3, @2.first_line); }
    | expr TOK_MINUS term               { $$ = mk_binop('-', $1, $3, @2.first_line); }
    | term                              { $$ = $1; }
    ;

term
    : term TOK_STAR factor              { $$ = mk_binop('*', $1, $3, @2.first_line); }
    | term TOK_SLASH factor             { $$ = mk_binop('/', $1, $3, @2.first_line); }
    | factor                            { $$ = $1; }
    ;

factor
    : TOK_LPAREN expr TOK_RPAREN        { $$ = $2; }
    | TOK_INT_LIT                       { $$ = mk_int($1, @1.first_line); }
    | TOK_FLOAT_LIT                     { $$ = mk_float($1, @1.first_line); }
    | TOK_ID                            { $$ = mk_var($1, @1.first_line); }
    ;

%%

void yyerror(const char *msg) {
    fprintf(stderr, "syntax: line %d: %s\n", yylloc.first_line, msg);
    syntax_errors++;
}