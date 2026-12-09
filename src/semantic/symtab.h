#ifndef SYMTAB_H
#define SYMTAB_H

#include "ast.h"

#define MAX_SYMS 256

typedef struct {
    char name[32];
    Type type;
    int  line;        /* line where it was declared */
} Symbol;

void    symtab_init(void);
/* Returns 1 if added, 0 if the name already exists. */
int     sym_insert(const char *name, Type type, int line);
/* Returns the symbol, or NULL if the name is not declared. */
Symbol *sym_lookup(const char *name);
void    symtab_print(void);
int     sym_count(void);               /* how many variables are declared */
const Symbol *sym_at(int i);           /* the i-th one, in declaration order */

#endif