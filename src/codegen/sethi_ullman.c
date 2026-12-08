#include <stdio.h>
#include "sethi_ullman.h"

int su_enabled = 1;

static const char *REL_TEXT[] = { "<", ">", "<=", ">=", "==", "!=" };

/* The label of a node = the number of registers needed to evaluate it.
   is_left says whether the node is the left operand of its parent. */
static int label_expr(Node *n, int is_left) {
    int l, r;
    switch (n->kind) {
    case N_INT:
    case N_FLOAT:
    case N_VAR:
        /* a leaf: a left operand must be loaded into a register (1),
           a right operand can be used straight from memory (0) */
        n->su_label = is_left ? 1 : 0;
        break;
    case N_ITOF:
        n->su_label = label_expr(n->a, 1);
        break;
    case N_BINOP:
    case N_COND:
        l = label_expr(n->a, 1);
        r = label_expr(n->b, 0);
        if (l == r) n->su_label = l + 1;
        else        n->su_label = (l > r) ? l : r;
        break;
    default:
        n->su_label = 0;
        break;
    }
    return n->su_label;
}

static void label_stmts(Node *n) {
    for (; n != NULL; n = n->next) {
        switch (n->kind) {
        case N_DECL:
        case N_ASSIGN:
        case N_PRINT:
            if (n->a != NULL) label_expr(n->a, 1);
            break;
        case N_IF:
            label_expr(n->a, 1);
            label_stmts(n->b);
            label_stmts(n->c);
            break;
        case N_WHILE:
            label_expr(n->a, 1);
            label_stmts(n->b);
            break;
        case N_BLOCK:
            label_stmts(n->a);
            break;
        default:
            break;
        }
    }
}

void su_label_program(Node *program) {
    label_stmts(program);
}

/* ---------- printing (--su) ---------- */

static void print_expr(const Node *n) {
    switch (n->kind) {
    case N_INT:   printf("%d", n->ival); break;
    case N_FLOAT: printf("%g", n->fval); break;
    case N_VAR:   printf("%s", n->name); break;
    case N_ITOF:
        printf("itof(");
        print_expr(n->a);
        printf(")");
        break;
    case N_BINOP:
        printf("(");
        print_expr(n->a);
        printf(" %c ", n->op);
        print_expr(n->b);
        printf(")");
        break;
    case N_COND:
        print_expr(n->a);
        printf(" %s ", REL_TEXT[n->rel]);
        print_expr(n->b);
        break;
    default:
        break;
    }
}

static void print_stmts(const Node *n) {
    for (; n != NULL; n = n->next) {
        const Node *e = NULL;
        switch (n->kind) {
        case N_DECL:
        case N_ASSIGN:
        case N_PRINT:
            e = n->a;
            break;
        case N_IF:
            e = n->a;
            break;
        case N_WHILE:
            e = n->a;
            break;
        default:
            break;
        }
        /* only expressions that contain an operation are interesting */
        if (e != NULL && (e->kind == N_BINOP || e->kind == N_COND || e->kind == N_ITOF)) {
            printf("  line %-3d label %d   ", n->line, e->su_label);
            print_expr(e);
            printf("\n");
        }
        if (n->kind == N_IF)    { print_stmts(n->b); print_stmts(n->c); }
        if (n->kind == N_WHILE) { print_stmts(n->b); }
        if (n->kind == N_BLOCK) { print_stmts(n->a); }
    }
}

void su_print(Node *program) {
    printf("Sethi-Ullman labels (registers needed to evaluate each expression):\n");
    print_stmts(program);
}