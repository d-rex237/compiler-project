#include <stdio.h>
#include "tac.h"
#include "cfg.h"

void write_cfg_dot(const char *path) {
    FILE *f = fopen(path, "w");
    if (f == NULL) {
        perror(path);
        return;
    }

    fprintf(f, "digraph cfg {\n");
    fprintf(f, "  node [shape=box, fontname=\"Courier\", fontsize=10];\n");

    /* One box per block, listing its instructions. "\l" = a left-aligned line break. */
    for (int b = 0; b < nblocks; b++) {
        fprintf(f, "  B%d [label=\"B%d\\l", b, b);
        for (int i = blocks[b].first; i <= blocks[b].last; i++) {
            fprintf(f, "%d: ", i);
            tac_fprint_instr(f, i);
            fprintf(f, "\\l");
        }
        fprintf(f, "\"];\n");
    }

    /* One arrow per edge; a block with two exits labels them jump / fall. */
    for (int b = 0; b < nblocks; b++) {
        for (int k = 0; k < blocks[b].nsucc; k++) {
            fprintf(f, "  B%d -> B%d", b, blocks[b].succ[k]);
            if (blocks[b].nsucc == 2) {
                fprintf(f, " [label=\"%s\"]", k == 0 ? "jump" : "fall");
            }
            fprintf(f, ";\n");
        }
    }

    fprintf(f, "}\n");
    fclose(f);
}