#include <stdio.h>
#ifndef TAC_H
#define TAC_H

#include "ast.h"

#define MAX_INSTR 2000

typedef enum {
    OP_ADD, OP_SUB, OP_MUL, OP_DIV,   /* res = a op b            */
    OP_ITOF,                          /* res = itof a            */
    OP_COPY,                          /* res = a                 */
    OP_PRINT,                         /* print a                 */
    OP_LABEL,                         /* L<label>:               */
    OP_GOTO,                          /* goto L<label>           */
    OP_IFGOTO,                        /* if a rel b goto L<label> */
    OP_NOP                            /* deleted by the optimiser */
} Op;

typedef enum { K_NONE, K_VAR, K_TEMP, K_INT, K_FLOAT } OKind;

typedef struct {
    OKind  kind;
    int    id;          /* K_TEMP: the temporary's number */
    int    ival;        /* K_INT: the value               */
    double fval;        /* K_FLOAT: the value             */
    char   name[32];    /* K_VAR: the variable's name     */
} Operand;

typedef struct {
    Op      op;
    RelOp   rel;        /* OP_IFGOTO only                 */
    Operand a, b;       /* the sources                    */
    Operand res;        /* the destination                */
    int     label;      /* OP_LABEL, OP_GOTO, OP_IFGOTO   */
} Instr;

/* The whole program's TAC lives in this array. */
extern Instr code[MAX_INSTR];
extern int   ncode;

/* Building operands. */
Operand opd_none(void);
Operand opd_var(const char *name);
Operand opd_temp(int id);
Operand opd_int(int value);
Operand opd_float(double value);

Operand new_temp(void);     /* a fresh temporary  */
int     new_label(void);    /* a fresh label number */

/* Adding instructions. */
void emit(Op op, Operand res, Operand a, Operand b);
void emit_label(int label);
void emit_goto(int label);
void emit_ifgoto(RelOp rel, Operand a, Operand b, int label);

void tac_reset(void);
void tac_generate(Node *program);   /* AST -> TAC   (in tac_gen.c) */
void tac_print(void);                       /* the --tac flag                  */
void tac_fprint_instr(FILE *f, int i);      /* text of instruction i, no index */              /* the --tac flag               */

#endif