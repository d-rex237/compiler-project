#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "symtab.h"

static Symbol table[MAX_SYMS];
static int count = 0;

void symtab_init(void) {
    count = 0;
}

Symbol *sym_lookup(const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(table[i].name, name) == 0) return &table[i];
    }
    return NULL;
}

int sym_insert(const char *name, Type type, int line) {
    if (sym_lookup(name) != NULL) return 0;
    if (count >= MAX_SYMS) {
        fprintf(stderr, "semantic: too many variables (limit %d)\n", MAX_SYMS);
        exit(1);
    }
    strncpy(table[count].name, name, sizeof(table[count].name) - 1);
    table[count].type = type;
    table[count].line = line;
    count++;
    return 1;
}

void symtab_print(void) {
    printf("Symbol table:\n");
    printf("  %-12s %-6s %s\n", "name", "type", "line");
    for (int i = 0; i < count; i++) {
        printf("  %-12s %-6s %d\n", table[i].name,
               table[i].type == T_INT ? "int" : "float", table[i].line);
    }
}
int sym_count(void) {
    return count;
}

const Symbol *sym_at(int i) {
    return &table[i];
}