#ifndef CODEGEN_H
#define CODEGEN_H

#include <stdio.h>

/* Write the assembly for the whole program to 'out'.
   Run it after allocate_registers(). */
void generate_asm(FILE *out, int nregs);

#endif