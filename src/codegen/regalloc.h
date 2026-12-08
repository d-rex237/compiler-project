#ifndef REGALLOC_H
#define REGALLOC_H

#include "tac.h"

#define MAX_TEMPS (MAX_INSTR + 1)
#define MAX_REGS  16

typedef struct {
    int used;        /* 1 if this temporary appears in the code              */
    int def;         /* index of the instruction that defines it             */
    int last_use;    /* index of the last instruction that reads it          */
    int block;       /* the basic block it lives in                          */
    int color;       /* register number, or -1 if it has none                */
    int spill;       /* spill slot number, or -1 if it has a register        */
} TempInfo;

extern TempInfo temps[MAX_TEMPS];   /* indexed by temporary number */
extern int max_temp;                /* the highest temporary number in use */
extern int nspills;                 /* how many temporaries were spilled   */

/* liveness.c */
void compute_liveness(void);
void print_liveness(void);

/* interference.c */
void build_interference(void);
int  interferes(int a, int b);
int  interference_degree(int t);
void print_interference(void);

/* register_allocator.c */
void allocate_registers(int nregs);
void print_allocation(int nregs);

#endif