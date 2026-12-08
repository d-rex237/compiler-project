#include <stdio.h>
#include <stdlib.h>
#include "regalloc.h"

int nspills = 0;

/* Count pairs of interfering temporaries that were given the same register. */
static int count_conflicts(void) {
    int bad = 0;
    for (int i = 1; i <= max_temp; i++) {
        if (!temps[i].used || temps[i].color < 0) continue;
        for (int j = i + 1; j <= max_temp; j++) {
            if (!temps[j].used || temps[j].color < 0) continue;
            if (interferes(i, j) && temps[i].color == temps[j].color) bad++;
        }
    }
    return bad;
}

/* Colour the interference graph with nregs colours (Chaitin-style). */
void allocate_registers(int nregs) {
    static int stack[MAX_TEMPS];
    static char removed[MAX_TEMPS];
    static int deg[MAX_TEMPS];
    int sp = 0, remaining = 0;

    nspills = 0;
    for (int t = 1; t <= max_temp; t++) {
        temps[t].color = -1;
        temps[t].spill = -1;
        removed[t] = 0;
        if (temps[t].used) {
            deg[t] = interference_degree(t);
            remaining++;
        }
    }

    /* SIMPLIFY: take nodes off the graph one at a time and push them on a stack.
       A node with fewer than nregs neighbours is always safe to colour later.
       If there is none, push the node with the most neighbours: it is the best
       candidate to spill, but we still TRY to colour it later (it may work). */
    while (remaining > 0) {
        int pick = -1;
        for (int t = 1; t <= max_temp; t++) {
            if (temps[t].used && !removed[t] && deg[t] < nregs) { pick = t; break; }
        }
        if (pick < 0) {
            for (int t = 1; t <= max_temp; t++) {
                if (!temps[t].used || removed[t]) continue;
                if (pick < 0 || deg[t] > deg[pick]) pick = t;
            }
        }
        stack[sp++] = pick;
        removed[pick] = 1;
        remaining--;
        for (int j = 1; j <= max_temp; j++) {
            if (temps[j].used && !removed[j] && interferes(pick, j)) deg[j]--;
        }
    }

    /* SELECT: pop the nodes in reverse order; give each the lowest register not
       used by a neighbour that is already coloured. No free register: spill. */
    while (sp > 0) {
        int t = stack[--sp];
        char taken[MAX_REGS] = {0};
        for (int j = 1; j <= max_temp; j++) {
            if (temps[j].used && interferes(t, j) && temps[j].color >= 0)
                taken[temps[j].color] = 1;
        }
        int c = 0;
        while (c < nregs && taken[c]) c++;
        if (c < nregs) {
            temps[t].color = c;
        } else {
            temps[t].spill = nspills++;      /* lives in memory: spill0, spill1, ... */
        }
    }

    if (count_conflicts() != 0) {
        fprintf(stderr, "internal error: two interfering temporaries share a register\n");
        exit(1);
    }
}

void print_allocation(int nregs) {
    printf("Register allocation with %d register%s:\n", nregs, nregs == 1 ? "" : "s");
    int any = 0;
    for (int t = 1; t <= max_temp; t++) {
        if (!temps[t].used) continue;
        if (temps[t].color >= 0) printf("  t%-3d -> R%d\n", t, temps[t].color);
        else                     printf("  t%-3d -> spill%d   (memory)\n", t, temps[t].spill);
        any = 1;
    }
    if (!any) printf("  (no temporaries)\n");
    printf("Spilled: %d   Check: no two interfering temporaries share a register\n",
           nspills);
}