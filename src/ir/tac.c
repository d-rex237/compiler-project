
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tac.h"

Instr code[MAX_INSTR];
int   ncode = 0;

static int next_temp  = 1;
static int next_label = 1;

void tac_reset(void) {
    ncode = 0;
    next_temp = 1;
    next_label = 1;
}

/* ---------- operands ---------- */

Operand opd_none(void) {
    Operand o;
    memset(&o, 0, sizeof o);      /* everything zero; kind is K_NONE */
    return o;
}

Operand opd_var(const char *name) {
    Operand o = opd_none();
    o.kind = K_VAR;
    strncpy(o.name, name, sizeof(o.name) - 1);
    return o;
}

Operand opd_temp(int id) {
    Operand o = opd_none();
    o.kind = K_TEMP;
    o.id = id;
    return o;
}

Operand opd_int(int value) {
    Operand o = opd_none();
    o.kind = K_INT;
    o.ival = value;
    return o;
}

Operand opd_float(double value) {
    Operand o = opd_none();
    o.kind = K_FLOAT;
    o.fval = value;
    return o;
}

Operand new_temp(void) { return opd_temp(next_temp++); }
int     new_label(void) { return next_label++; }

/* ---------- emitting ---------- */

static Instr *next_instr(void) {
    if (ncode >= MAX_INSTR) {
        fprintf(stderr, "tac: program too large (limit %d instructions)\n",
                MAX_INSTR);
        exit(1);
    }
    Instr *in = &code[ncode++];
    memset(in, 0, sizeof *in);
    return in;
}

void emit(Op op, Operand res, Operand a, Operand b) {
    Instr *in = next_instr();
    in->op = op;
    in->res = res;
    in->a = a;
    in->b = b;
}

void emit_label(int label) {
    Instr *in = next_instr();
    in->op = OP_LABEL;
    in->label = label;
}

void emit_goto(int label) {
    Instr *in = next_instr();
    in->op = OP_GOTO;
    in->label = label;
}

void emit_ifgoto(RelOp rel, Operand a, Operand b, int label) {
    Instr *in = next_instr();
    in->op = OP_IFGOTO;
    in->rel = rel;
    in->a = a;
    in->b = b;
    in->label = label;
}

/* ---------- printing ---------- */

static void print_float(double v) {
    char buf[64];
    snprintf(buf, sizeof buf, "%g", v);
    printf("%s", buf);
    /* Show 2.0 as "2.0", so a float constant never looks like an int. */
    if (!strchr(buf, '.') && !strchr(buf, 'e') && !strchr(buf, 'n')) printf(".0");
}

static void print_opd(const Operand *o) {
    switch (o->kind) {
    case K_VAR:   printf("%s", o->name);  break;
    case K_TEMP:  printf("t%d", o->id);   break;
    case K_INT:   printf("%d", o->ival);  break;
    case K_FLOAT: print_float(o->fval);   break;
    default:      break;
    }
}

static const char *op_symbol(Op op) {
    switch (op) {
    case OP_ADD: return "+";
    case OP_SUB: return "-";
    case OP_MUL: return "*";
    default:     return "/";
    }
}

static const char *rel_symbol(RelOp r) {
    switch (r) {
    case REL_LT: return "<";
    case REL_GT: return ">";
    case REL_LE: return "<=";
    case REL_GE: return ">=";
    case REL_EQ: return "==";
    default:     return "!=";
    }
}

void tac_print(void) {
    printf("Three-address code:\n");
    for (int i = 0; i < ncode; i++) {
        const Instr *in = &code[i];
        printf("%3d  ", i);
        switch (in->op) {
        case OP_LABEL:
            printf("L%d:\n", in->label);
            break;
        case OP_GOTO:
            printf("    goto L%d\n", in->label);
            break;
        case OP_IFGOTO:
            printf("    if ");
            print_opd(&in->a);
            printf(" %s ", rel_symbol(in->rel));
            print_opd(&in->b);
            printf(" goto L%d\n", in->label);
            break;
        case OP_PRINT:
            printf("    print ");
            print_opd(&in->a);
            printf("\n");
            break;
        case OP_COPY:
            printf("    ");
            print_opd(&in->res);
            printf(" = ");
            print_opd(&in->a);
            printf("\n");
            break;
        case OP_ITOF:
            printf("    ");
            print_opd(&in->res);
            printf(" = itof ");
            print_opd(&in->a);
            printf("\n");
            break;
        case OP_NOP:
            printf("    nop\n");
            break;
        default:   /* ADD, SUB, MUL, DIV */
            printf("    ");
            print_opd(&in->res);
            printf(" = ");
            print_opd(&in->a);
            printf(" %s ", op_symbol(in->op));
            print_opd(&in->b);
            printf("\n");
            break;
        }
    }
}