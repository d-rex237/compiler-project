#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tac.h"
#include "cfg.h"

Block blocks[MAX_BLOCKS];
int   nblocks = 0;

/* Split the TAC in code[] into basic blocks. */
void find_blocks(void) {
    static char leader[MAX_INSTR + 1];     /* leader[i] = 1 if instruction i starts a block */

    nblocks = 0;
    if (ncode == 0) return;

    memset(leader, 0, sizeof leader);
    leader[0] = 1;                                    /* rule 1: the first instruction */
    for (int i = 0; i < ncode; i++) {
        if (code[i].op == OP_LABEL) leader[i] = 1;    /* rule 2: a jump can land here  */
        if ((code[i].op == OP_GOTO || code[i].op == OP_IFGOTO) && i + 1 < ncode)
            leader[i + 1] = 1;                        /* rule 3: right after a jump    */
    }

    /* Each block runs from one leader to just before the next one. */
    int start = 0;
    for (int i = 1; i <= ncode; i++) {
        if (i == ncode || leader[i]) {
            if (nblocks >= MAX_BLOCKS) {
                fprintf(stderr, "cfg: too many basic blocks (limit %d)\n", MAX_BLOCKS);
                exit(1);
            }
            blocks[nblocks].first = start;
            blocks[nblocks].last  = i - 1;
            blocks[nblocks].nsucc = 0;
            nblocks++;
            start = i;
        }
    }
}