#ifndef OPT_H
#define OPT_H

typedef struct {
    int folded, simplified, propagated, removed;
} OptStats;

/* The local passes (optimisations.c). Each works on basic block b and
   returns how many rewrites it made. */
int constant_fold(int b);
int algebraic_simplify(int b);
int copy_propagate(int b);
int remove_dead_code(int b);

/* Runs the passes on every block until nothing changes, deletes the removed
   instructions, and cuts the code into blocks again (peephole.c). */
void optimise(OptStats *stats);

#endif