#include <stdio.h>
#include <string.h>
#include "regalloc.h"

/* adj[i][j] = 1 if temporaries i and j are live at the same time. */
static char adj[MAX_TEMPS][MAX_TEMPS];

void build_interference(void) {
    memset(adj, 0, sizeof adj);
    for (int i = 1; i <= max_temp; i++) {
        if (!temps[i].used) continue;
        for (int j = i + 1; j <= max_temp; j++) {
            if (!temps[j].used) continue;
            /* The ranges overlap when each one starts before the other ends.
               (A range that ENDS at instruction k does not clash with one that
               STARTS at k: the instruction reads its sources before it writes.) */
            if (temps[i].def < temps[j].last_use && temps[j].def < temps[i].last_use) {
                adj[i][j] = 1;
                adj[j][i] = 1;
            }
        }
    }
}

int interferes(int a, int b) {
    return adj[a][b];
}

int interference_degree(int t) {
    int d = 0;
    for (int j = 1; j <= max_temp; j++) d += adj[t][j];
    return d;
}

void print_interference(void) {
    printf("Interference graph (temporaries that cannot share a register):\n");
    int any = 0;
    for (int i = 1; i <= max_temp; i++) {
        if (!temps[i].used) continue;
        printf("  t%-3d:", i);
        int n = 0;
        for (int j = 1; j <= max_temp; j++) {
            if (adj[i][j]) { printf(" t%d", j); n++; }
        }
        if (n == 0) printf(" (none)");
        printf("\n");
        any = 1;
    }
    if (!any) printf("  (no temporaries)\n");
}