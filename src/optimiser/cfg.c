#include <stdio.h>
#include "tac.h"
#include "cfg.h"

/* Add an arrow from block 'from' to block 'to' (never twice). */
static void add_edge(int from, int to) {
    Block *b = &blocks[from];
    for (int k = 0; k < b->nsucc; k++) {
        if (b->succ[k] == to) return;
    }
    b->succ[b->nsucc++] = to;
}

void build_cfg(void) {
    /* label_block[L] = the block that starts with label L */
    static int label_block[MAX_INSTR + 1];
    for (int i = 0; i <= MAX_INSTR; i++) label_block[i] = -1;

    for (int b = 0; b < nblocks; b++) {
        const Instr *first = &code[blocks[b].first];
        if (first->op == OP_LABEL) label_block[first->label] = b;
    }

    for (int b = 0; b < nblocks; b++) {
        const Instr *last = &code[blocks[b].last];
        blocks[b].nsucc = 0;

        if (last->op == OP_GOTO) {
            add_edge(b, label_block[last->label]);
        } else if (last->op == OP_IFGOTO) {
            add_edge(b, label_block[last->label]);        /* jump: succ[0] */
            if (b + 1 < nblocks) add_edge(b, b + 1);      /* fall: succ[1] */
        } else if (b + 1 < nblocks) {
            add_edge(b, b + 1);                           /* plain fall-through */
        }
    }
}

void print_blocks(void) {
    printf("Basic blocks:\n");
    for (int b = 0; b < nblocks; b++) {
        printf("B%d (instructions %d-%d)\n", b, blocks[b].first, blocks[b].last);
        for (int i = blocks[b].first; i <= blocks[b].last; i++) {
            printf("  %3d  ", i);
            tac_fprint_instr(stdout, i);
            printf("\n");
        }
        printf("  -> ");
        if (blocks[b].nsucc == 0) printf("(exit)");
        for (int k = 0; k < blocks[b].nsucc; k++) {
            printf("%sB%d", k ? ", " : "", blocks[b].succ[k]);
        }
        printf("\n\n");
    }
}