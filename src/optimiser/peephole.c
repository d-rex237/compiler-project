#include "tac.h"
#include "cfg.h"
#include "opt.h"

#define MAX_ROUNDS 100     /* safety net; the loop normally stops far sooner */

/* Remove the nop instructions and close the gaps. */
static void compact_code(void) {
    int j = 0;
    for (int i = 0; i < ncode; i++) {
        if (code[i].op != OP_NOP) code[j++] = code[i];
    }
    ncode = j;
}

void optimise(OptStats *stats) {
    stats->folded = stats->simplified = stats->propagated = stats->removed = 0;

    for (int b = 0; b < nblocks; b++) {
        for (int round = 0; round < MAX_ROUNDS; round++) {
            int f = constant_fold(b);
            int s = algebraic_simplify(b);
            int p = copy_propagate(b);
            int r = remove_dead_code(b);

            stats->folded     += f;
            stats->simplified += s;
            stats->propagated += p;
            stats->removed    += r;

            if (f + s + p + r == 0) break;      /* fixed point reached */
        }
    }

    compact_code();
    find_blocks();     /* instruction numbers moved, so cut into blocks again */
}