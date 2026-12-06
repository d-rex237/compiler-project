#include <stdio.h>
#include <stdarg.h>
#include "ast.h"
#include "symtab.h"
#include "typecheck.h"

static int errors = 0;

/* Print "semantic: line N: message" and count the error. */
static void sem_error(int line, const char *fmt, ...) {
    va_list args;
    fprintf(stderr, "semantic: line %d: ", line);
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
    errors++;
}

/* Work out the type of an expression, and store it in the node.
   Where an int meets a float, the int operand is wrapped in an ITOF node. */
static Type check_expr(Node *n) {
    Type t;
    switch (n->kind) {
    case N_INT:
        t = T_INT;
        break;
    case N_FLOAT:
        t = T_FLOAT;
        break;
    case N_VAR: {
        Symbol *s = sym_lookup(n->name);
        if (s == NULL) {
            sem_error(n->line, "variable '%s' used before declaration", n->name);
            t = T_ERROR;
        } else {
            t = s->type;
        }
        break;
    }
    case N_BINOP: {
        Type lt = check_expr(n->a);
        Type rt = check_expr(n->b);
        if (n->op == '/' &&
            ((n->b->kind == N_INT && n->b->ival == 0) ||
             (n->b->kind == N_FLOAT && n->b->fval == 0.0))) {
            sem_error(n->line, "division by zero");
        }
        if (lt == T_ERROR || rt == T_ERROR) {
            t = T_ERROR;
        } else if (lt == T_FLOAT || rt == T_FLOAT) {
            if (lt == T_INT) n->a = mk_itof(n->a, n->line);
            if (rt == T_INT) n->b = mk_itof(n->b, n->line);
            t = T_FLOAT;
        } else {
            t = T_INT;
        }
        break;
    }
    default:
        t = T_ERROR;
        break;
    }
    n->type = t;
    return t;
}

/* Conditions compare two numbers; a mixed int/float pair is compared as float. */
static void check_cond(Node *n) {
    Type lt = check_expr(n->a);
    Type rt = check_expr(n->b);
    if (lt == T_ERROR || rt == T_ERROR) return;
    if (lt == T_INT && rt == T_FLOAT) n->a = mk_itof(n->a, n->line);
    if (lt == T_FLOAT && rt == T_INT) n->b = mk_itof(n->b, n->line);
}

/* Storing a value of type 'from' into a variable of type 'to'.
   int -> float is allowed (converted); float -> int is an error. */
static Node *convert_for_store(Node *expr, Type to, Type from, int line,
                               const char *name) {
    if (from == T_ERROR) return expr;
    if (to == T_FLOAT && from == T_INT) return mk_itof(expr, line);
    if (to == T_INT && from == T_FLOAT) {
        sem_error(line, "cannot assign float value to int variable '%s'", name);
    }
    return expr;
}

/* Check a statement and every statement chained after it with "next". */
static void check_stmts(Node *n) {
    for (; n != NULL; n = n->next) {
        switch (n->kind) {
        case N_DECL:
            /* Check the starting value first, so "int a = a;" is an error. */
            if (n->a != NULL) {
                Type it = check_expr(n->a);
                n->a = convert_for_store(n->a, n->decl_type, it, n->line, n->name);
            }
            if (!sym_insert(n->name, n->decl_type, n->line)) {
                Symbol *old = sym_lookup(n->name);
                sem_error(n->line, "variable '%s' already declared (line %d)",
                          n->name, old->line);
            }
            n->type = n->decl_type;
            break;
        case N_ASSIGN: {
            Type et = check_expr(n->a);
            Symbol *s = sym_lookup(n->name);
            if (s == NULL) {
                sem_error(n->line, "variable '%s' used before declaration", n->name);
                n->type = T_ERROR;
            } else {
                n->a = convert_for_store(n->a, s->type, et, n->line, n->name);
                n->type = s->type;
            }
            break;
        }
        case N_IF:
            check_cond(n->a);
            check_stmts(n->b);
            if (n->c != NULL) check_stmts(n->c);
            break;
        case N_WHILE:
            check_cond(n->a);
            check_stmts(n->b);
            break;
        case N_PRINT:
            check_expr(n->a);
            break;
        case N_BLOCK:
            check_stmts(n->a);
            break;
        default:
            break;
        }
    }
}

int typecheck(Node *program) {
    errors = 0;
    symtab_init();
    check_stmts(program);
    return errors;
}