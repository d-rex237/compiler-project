#ifndef TYPECHECK_H
#define TYPECHECK_H

#include "ast.h"

/* Checks the whole program. Returns the number of errors found. */
int typecheck(Node *program);

#endif