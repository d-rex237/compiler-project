#include <stddef.h>
#include "ast.h"
#include "tac.h"
#include "sethi_ullman.h"

static Operand gen_expr(Node *n);
static void    gen_stmts(Node *n);

/* The comparison that is true exactly when 'r' is false. */
static RelOp inverse(RelOp r) {
    switch (r) {
    case REL_LT: return REL_GE;
    case REL_GT: return REL_LE;
    case REL_LE: return REL_GT;
    case REL_GE: return REL_LT;
    case REL_EQ: return REL_NE;
    default:     return REL_EQ;   /* REL_NE */
    }
}

static Op binop_code(char c) {
    switch (c) {
    case '+': return OP_ADD;
    case '-': return OP_SUB;
    case '*': return OP_MUL;
    default:  return OP_DIV;
    }
}

/* Generate code for an expression and return the operand that holds its value.
   Constants and variables need no code: they return themselves. */
static Operand gen_expr(Node *n) {
    switch (n->kind) {
    case N_INT:   return opd_int(n->ival);
    case N_FLOAT: return opd_float(n->fval);
    case N_VAR:   return opd_var(n->name);
    case N_ITOF: {
        Operand x = gen_expr(n->a);
        Operand t = new_temp();
        emit(OP_ITOF, t, x, opd_none());
        return t;
    }
      case N_BINOP: {
        Operand l, r;
        if (su_enabled && n->b->su_label > n->a->su_label) {
            r = gen_expr(n->b);          /* the heavier side first (Sethi-Ullman) */
            l = gen_expr(n->a);
        } else {
            l = gen_expr(n->a);
            r = gen_expr(n->b);
        }
        Operand t = new_temp();
        emit(binop_code(n->op), t, l, r);
        return t;
    }
    default:
        return opd_none();
    }
}

/* Emit "if <inverse of cond> goto label": jump away when the condition is false. */
static void gen_jump_if_false(Node *cond, int label) {
    Operand l, r;
    if (su_enabled && cond->b->su_label > cond->a->su_label) {
        r = gen_expr(cond->b);
        l = gen_expr(cond->a);
    } else {
        l = gen_expr(cond->a);
        r = gen_expr(cond->b);
    }
    emit_ifgoto(inverse(cond->rel), l, r, label);
}

/* Generate code for a statement and every statement chained after it. */
static void gen_stmts(Node *n) {
    for (; n != NULL; n = n->next) {
        switch (n->kind) {
        case N_DECL:
            /* "int a;" needs no code; "int a = 5;" is just an assignment. */
            if (n->a != NULL) {
                Operand v = gen_expr(n->a);
                emit(OP_COPY, opd_var(n->name), v, opd_none());
            }
            break;
        case N_ASSIGN: {
            Operand v = gen_expr(n->a);
            emit(OP_COPY, opd_var(n->name), v, opd_none());
            break;
        }
        case N_PRINT: {
            Operand v = gen_expr(n->a);
            emit(OP_PRINT, opd_none(), v, opd_none());
            break;
        }
        case N_BLOCK:
            gen_stmts(n->a);
            break;
        case N_IF:
            if (n->c == NULL) {
                /*   if inv(c) goto Lend ; then ; Lend:   */
                int lend = new_label();
                gen_jump_if_false(n->a, lend);
                gen_stmts(n->b);
                emit_label(lend);
            } else {
                /*   if inv(c) goto Lelse ; then ; goto Lend ; Lelse: ; else ; Lend:   */
                int lelse = new_label();
                int lend  = new_label();
                gen_jump_if_false(n->a, lelse);
                gen_stmts(n->b);
                emit_goto(lend);
                emit_label(lelse);
                gen_stmts(n->c);
                emit_label(lend);
            }
            break;
        case N_WHILE: {
            /*   Ltop: ; if inv(c) goto Lend ; body ; goto Ltop ; Lend:   */
            int ltop = new_label();
            int lend = new_label();
            emit_label(ltop);
            gen_jump_if_false(n->a, lend);
            gen_stmts(n->b);
            emit_goto(ltop);
            emit_label(lend);
            break;
        }
        default:
            break;
        }
    }
}

void tac_generate(Node *program) {
    tac_reset();
    gen_stmts(program);
}