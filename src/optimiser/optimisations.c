#include <limits.h>
#include <math.h>
#include <string.h>
#include "tac.h"
#include "cfg.h"
#include "opt.h"

/* ---------- small helpers ---------- */

static int is_arith(Op op) {
    return op == OP_ADD || op == OP_SUB || op == OP_MUL || op == OP_DIV;
}
static int is_const(const Operand *o) {
    return o->kind == K_INT || o->kind == K_FLOAT;
}
static int is_int_zero(const Operand *o) {
    return o->kind == K_INT && o->ival == 0;
}
static int is_zero(const Operand *o) {
    return is_int_zero(o) || (o->kind == K_FLOAT && o->fval == 0.0);
}
static int is_one(const Operand *o) {
    return (o->kind == K_INT && o->ival == 1) || (o->kind == K_FLOAT && o->fval == 1.0);
}
static int is_two(const Operand *o) {
    return (o->kind == K_INT && o->ival == 2) || (o->kind == K_FLOAT && o->fval == 2.0);
}

/* Which operand fields does an instruction read, and does it write 'res'? */
static int uses_a(Op op) {
    return is_arith(op) || op == OP_ITOF || op == OP_COPY ||
           op == OP_PRINT || op == OP_IFGOTO;
}
static int uses_b(Op op) {
    return is_arith(op) || op == OP_IFGOTO;
}
static int defines_res(Op op) {
    return is_arith(op) || op == OP_ITOF || op == OP_COPY;
}

static int opd_equal(const Operand *x, const Operand *y) {
    if (x->kind != y->kind) return 0;
    switch (x->kind) {
    case K_VAR:   return strcmp(x->name, y->name) == 0;
    case K_TEMP:  return x->id == y->id;
    case K_INT:   return x->ival == y->ival;
    case K_FLOAT: return x->fval == y->fval;
    default:      return 1;
    }
}

/* Turn an instruction into "res = value", keeping its destination. */
static void make_copy(Instr *in, Operand value) {
    Operand res = in->res;
    memset(in, 0, sizeof *in);
    in->op  = OP_COPY;
    in->res = res;
    in->a   = value;
}

/* Turn an instruction into a "nop" with no leftover operands. */
static void make_nop(Instr *in) {
    memset(in, 0, sizeof *in);
    in->op = OP_NOP;
}

/* ---------- 1. constant folding ---------- */

int constant_fold(int b) {
    int changes = 0;
    for (int i = blocks[b].first; i <= blocks[b].last; i++) {
        Instr *in = &code[i];

        if (in->op == OP_ITOF && in->a.kind == K_INT) {
            make_copy(in, opd_float((double)in->a.ival));
            changes++;
        } else if (is_arith(in->op) && in->a.kind == K_INT && in->b.kind == K_INT) {
            long long x = in->a.ival, y = in->b.ival, r = 0;
            switch (in->op) {
            case OP_ADD: r = x + y; break;
            case OP_SUB: r = x - y; break;
            case OP_MUL: r = x * y; break;
            default:
                if (y == 0) continue;            /* never fold a division by zero */
                r = x / y;
                break;
            }
            if (r < INT_MIN || r > INT_MAX) continue;   /* would overflow an int */
            make_copy(in, opd_int((int)r));
            changes++;
        } else if (is_arith(in->op) && in->a.kind == K_FLOAT && in->b.kind == K_FLOAT) {
            double x = in->a.fval, y = in->b.fval, r = 0.0;
            switch (in->op) {
            case OP_ADD: r = x + y; break;
            case OP_SUB: r = x - y; break;
            case OP_MUL: r = x * y; break;
            default:
                if (y == 0.0) continue;
                r = x / y;
                break;
            }
            if (!isfinite(r)) continue;                 /* skip infinity and NaN */
            make_copy(in, opd_float(r));
            changes++;
        }
    }
    return changes;
}

/* ---------- 2. algebraic simplification ---------- */

int algebraic_simplify(int b) {
    int changes = 0;
    for (int i = blocks[b].first; i <= blocks[b].last; i++) {
        Instr *in = &code[i];
        if (!is_arith(in->op)) continue;

        Operand x = in->a, y = in->b;     /* copies, because make_copy overwrites 'in' */

        switch (in->op) {
        case OP_ADD:
            /* x + 0 and 0 + x: ints only (for floats, -0.0 + 0.0 is +0.0) */
            if (is_int_zero(&y))      { make_copy(in, x); changes++; }
            else if (is_int_zero(&x)) { make_copy(in, y); changes++; }
            break;
        case OP_SUB:
            if (is_zero(&y))          { make_copy(in, x); changes++; }
            break;
        case OP_MUL:
            if (is_one(&y))           { make_copy(in, x); changes++; }
            else if (is_one(&x))      { make_copy(in, y); changes++; }
            else if (is_int_zero(&y) || is_int_zero(&x)) {
                make_copy(in, opd_int(0)); changes++;       /* x * 0 = 0 for ints */
            }
            else if (is_two(&y) && !is_const(&x)) {         /* x * 2  ->  x + x   */
                in->op = OP_ADD; in->b = x; changes++;
            }
            else if (is_two(&x) && !is_const(&y)) {         /* 2 * y  ->  y + y   */
                in->op = OP_ADD; in->a = y; in->b = y; changes++;
            }
            break;
        case OP_DIV:
            if (is_one(&y))           { make_copy(in, x); changes++; }
            break;
        default:
            break;
        }
    }
    return changes;
}

/* ---------- 3. copy / constant propagation ---------- */

#define MAX_KNOWN 256

typedef struct { Operand key, val; } Known;    /* "key currently equals val" */

/* Forget every fact that mentions o, on either side. */
static void forget(Known *k, int *n, const Operand *o) {
    int j = 0;
    for (int i = 0; i < *n; i++) {
        if (opd_equal(&k[i].key, o) || opd_equal(&k[i].val, o)) continue;
        k[j++] = k[i];
    }
    *n = j;
}

/* What is o known to equal? NULL if nothing is known. */
static const Operand *lookup(const Known *k, int n, const Operand *o) {
    if (o->kind != K_VAR && o->kind != K_TEMP) return NULL;
    for (int i = 0; i < n; i++) {
        if (opd_equal(&k[i].key, o)) return &k[i].val;
    }
    return NULL;
}

int copy_propagate(int b) {
    Known known[MAX_KNOWN];
    int n = 0;                         /* the facts start empty in every block */
    int changes = 0;

    for (int i = blocks[b].first; i <= blocks[b].last; i++) {
        Instr *in = &code[i];

        /* 1. Replace the sources by what they are known to equal. */
        if (uses_a(in->op)) {
            const Operand *v = lookup(known, n, &in->a);
            if (v != NULL) { in->a = *v; changes++; }
        }
        if (uses_b(in->op)) {
            const Operand *v = lookup(known, n, &in->b);
            if (v != NULL) { in->b = *v; changes++; }
        }

        /* 2. The instruction writes 'res': old facts about it are now wrong. */
        if (defines_res(in->op)) {
            forget(known, &n, &in->res);
            /* 3. A copy "res = a" teaches us a new fact (unless it is "x = x"). */
            if (in->op == OP_COPY && !opd_equal(&in->a, &in->res) && n < MAX_KNOWN) {
                known[n].key = in->res;
                known[n].val = in->a;
                n++;
            }
        }
    }
    return changes;
}

/* ---------- 4. dead code removal ---------- */

int remove_dead_code(int b) {
    int changes = 0;
    for (int i = blocks[b].first; i <= blocks[b].last; i++) {
        Instr *in = &code[i];
        if (!defines_res(in->op)) continue;

        /* "x = x" does nothing. */
        if (in->op == OP_COPY && opd_equal(&in->a, &in->res)) {
            make_nop(in);
            changes++;
            continue;
        }

        /* Only temporaries: they are never used outside their block. */
        if (in->res.kind != K_TEMP) continue;

        /* Keep a division unless its divisor is a non-zero constant. */
        if (in->op == OP_DIV && !(is_const(&in->b) && !is_zero(&in->b))) continue;

        int used = 0;
        for (int j = i + 1; j <= blocks[b].last && !used; j++) {
            const Instr *later = &code[j];
            if (uses_a(later->op) && opd_equal(&later->a, &in->res)) used = 1;
            if (uses_b(later->op) && opd_equal(&later->b, &in->res)) used = 1;
        }
        if (!used) {
            make_nop(in);
            changes++;
        }
    }
    return changes;
}