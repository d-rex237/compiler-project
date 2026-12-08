#ifndef SETHI_ULLMAN_H
#define SETHI_ULLMAN_H

#include "ast.h"

/* 1: evaluate the heavier subtree first (default); 0: always left first. */
extern int su_enabled;

/* Compute the label of every expression in the program (stored in su_label). */
void su_label_program(Node *program);

/* Print each expression with its label (the --su flag). */
void su_print(Node *program);

#endif