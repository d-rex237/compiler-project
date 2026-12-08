#include <stdio.h>
#include <stdlib.h>
#include "regalloc.h"
#include "cfg.h"

TempInfo temps[MAX_TEMPS];
int max_temp = 0;

/* Which operand fields does an instruction read, and does it write 'res'?
   (The same rules as in optimisations.c.) */
static int reads_a(Op op) {
    return op == OP_ADD || op == OP_SUB || op == OP_MUL || op == OP_DIV ||
           op == OP_ITOF || op == OP_COPY || op == OP_PRINT || op == OP_IFGOTO;
}
static int reads_b(Op op) {
    return op == OP_ADD || op == OP_SUB || op == OP_MUL || op == OP_DIV ||
           op == OP_IFGOTO;
}
static int writes_res(Op op) {
    return op == OP_ADD || op == OP_SUB || op == OP_MUL || op == OP_DIV ||
           op == OP_ITOF || op == OP_COPY;
}

/* Invariant A is broken: this is a bug in the compiler, not in the user's program. */
static void internal_error(const char *what, int temp, int instr) {
    fprintf(stderr, "internal error: t%d %s (instruction %d)\n", temp, what, instr);
    exit(1);
}

static void see_use(const Operand *o, int i, const int *block_of) {
    if (o->kind != K_TEMP) return;
    TempInfo *t = &temps[o->id];
    if (!t->used) internal_error("is used before it is defined", o->id, i);
    if (t->block != block_of[i])
        internal_error("is used outside the block that defines it", o->id, i);
    t->last_use = i;     /* we scan forward, so the last assignment wins */
}

void compute_liveness(void) {
    static int block_of[MAX_INSTR];

    max_temp = 0;
    for (int t = 0; t < MAX_TEMPS; t++) {
        temps[t].used = 0;
        temps[t].def = -1;
        temps[t].last_use = -1;
        temps[t].block = -1;
        temps[t].color = -1;
        temps[t].spill = -1;
    }

    for (int b = 0; b < nblocks; b++) {
        for (int i = blocks[b].first; i <= blocks[b].last; i++) block_of[i] = b;
    }

    for (int i = 0; i < ncode; i++) {
        const Instr *in = &code[i];

        /* An instruction reads its sources BEFORE it writes its result. */
        if (reads_a(in->op)) see_use(&in->a, i, block_of);
        if (reads_b(in->op)) see_use(&in->b, i, block_of);

        if (writes_res(in->op) && in->res.kind == K_TEMP) {
            TempInfo *t = &temps[in->res.id];
            if (t->used) internal_error("is defined twice", in->res.id, i);
            t->used = 1;
            t->def = i;
            t->last_use = i;          /* if nobody reads it, the range is a single point */
            t->block = block_of[i];
            if (in->res.id > max_temp) max_temp = in->res.id;
        }
    }
}

void print_liveness(void) {
    printf("Live ranges (a temporary is live from its definition to its last use):\n");
    int any = 0;
    for (int t = 1; t <= max_temp; t++) {
        if (!temps[t].used) continue;
        printf("  t%-3d defined at %3d, last used at %3d   (block B%d)\n",
               t, temps[t].def, temps[t].last_use, temps[t].block);
        any = 1;
    }
    if (!any) printf("  (no temporaries)\n");
}