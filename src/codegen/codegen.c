#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tac.h"
#include "symtab.h"
#include "regalloc.h"
#include "codegen.h"

/* Write a float constant so that it never looks like an int: 2.0, not 2. */
static void format_float(char *buf, size_t size, double v) {
    snprintf(buf, size, "%g", v);
    if (!strchr(buf, '.') && !strchr(buf, 'e') && !strchr(buf, 'n')) {
        strncat(buf, ".0", size - strlen(buf) - 1);
    }
}

/* The text of one operand on the target machine. */
static void operand_text(char *buf, size_t size, const Operand *o) {
    switch (o->kind) {
    case K_VAR:
        snprintf(buf, size, "%s", o->name);
        break;
    case K_TEMP:
        if (temps[o->id].color >= 0) snprintf(buf, size, "R%d", temps[o->id].color);
        else                         snprintf(buf, size, "spill%d", temps[o->id].spill);
        break;
    case K_INT:
        snprintf(buf, size, "#%d", o->ival);
        break;
    case K_FLOAT: {
        char f[48];
        format_float(f, sizeof f, o->fval);
        snprintf(buf, size, "#%s", f);
        break;
    }
    default:
        buf[0] = '\0';
        break;
    }
}

static const char *arith_name(Op op) {
    switch (op) {
    case OP_ADD: return "ADD";
    case OP_SUB: return "SUB";
    case OP_MUL: return "MUL";
    default:     return "DIV";
    }
}

static const char *jump_name(RelOp r) {
    switch (r) {
    case REL_LT: return "JLT";
    case REL_GT: return "JGT";
    case REL_LE: return "JLE";
    case REL_GE: return "JGE";
    case REL_EQ: return "JEQ";
    default:     return "JNE";
    }
}

/* Print one assembly line followed by the TAC instruction it came from. */
static void print_line(FILE *out, const char *text, int i) {
    char *buf = NULL;
    size_t len = 0;
    FILE *m = open_memstream(&buf, &len);   /* a "file" that writes into memory */
    if (m == NULL) {
        fprintf(out, "    %s\n", text);
        return;
    }
    tac_fprint_instr(m, i);
    fclose(m);
    const char *tac = buf ? buf : "";
    while (*tac == ' ') tac++;             /* drop the indentation */
    fprintf(out, "    %-26s ; %s\n", text, tac);
    free(buf);
}

void generate_asm(FILE *out, int nregs) {
    fprintf(out, "; Topic 4 mini-compiler output\n");
    fprintf(out, "; target: %d register%s (R0-R%d), 3-address instructions\n",
            nregs, nregs == 1 ? "" : "s", nregs - 1);

    /* ----- data: every variable and every spill slot ----- */
    fprintf(out, ".data\n");
    for (int i = 0; i < sym_count(); i++) {
        const Symbol *s = sym_at(i);
        fprintf(out, "    %s: %s\n", s->name, s->type == T_INT ? "int" : "float");
    }
    for (int k = 0; k < nspills; k++) {
        fprintf(out, "    spill%d: slot\n", k);
    }

    /* ----- code: one machine instruction per TAC instruction ----- */
    fprintf(out, ".code\n");
    for (int i = 0; i < ncode; i++) {
        const Instr *in = &code[i];
        char d[64], a[64], b[64], line[256];

        operand_text(d, sizeof d, &in->res);
        operand_text(a, sizeof a, &in->a);
        operand_text(b, sizeof b, &in->b);

        switch (in->op) {
        case OP_LABEL:
            fprintf(out, "L%d:\n", in->label);
            continue;
        case OP_NOP:
            continue;
        case OP_COPY:
            snprintf(line, sizeof line, "MOV %s, %s", d, a);
            break;
        case OP_ITOF:
            snprintf(line, sizeof line, "ITOF %s, %s", d, a);
            break;
        case OP_PRINT:
            snprintf(line, sizeof line, "PRINT %s", a);
            break;
        case OP_GOTO:
            snprintf(line, sizeof line, "JMP L%d", in->label);
            break;
        case OP_IFGOTO:
            snprintf(line, sizeof line, "%s %s, %s, L%d",
                     jump_name(in->rel), a, b, in->label);
            break;
        default:   /* ADD, SUB, MUL, DIV */
            snprintf(line, sizeof line, "%s %s, %s, %s", arith_name(in->op), d, a, b);
            break;
        }
        print_line(out, line, i);
    }
    fprintf(out, "    HALT\n");
}