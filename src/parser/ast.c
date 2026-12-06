#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

/* Make an empty node. calloc fills the memory with zeros, so every pointer
   starts as NULL (meaning "nothing there"). */
static Node *new_node(NodeKind kind, int line) {
    Node *n = calloc(1, sizeof(Node));
    if (n == NULL) {
        fprintf(stderr, "out of memory\n");
        exit(1);
    }
    n->kind = kind;
    n->type = T_UNKNOWN;
    n->line = line;
    return n;
}

Node *mk_int(int value, int line) {
    Node *n = new_node(N_INT, line);
    n->ival = value;
    return n;
}

Node *mk_float(double value, int line) {
    Node *n = new_node(N_FLOAT, line);
    n->fval = value;
    return n;
}

Node *mk_var(const char *name, int line) {
    Node *n = new_node(N_VAR, line);
    strncpy(n->name, name, sizeof(n->name) - 1);
    return n;
}

Node *mk_binop(char op, Node *left, Node *right, int line) {
    Node *n = new_node(N_BINOP, line);
    n->op = op;
    n->a = left;
    n->b = right;
    return n;
}

Node *mk_cond(RelOp rel, Node *left, Node *right, int line) {
    Node *n = new_node(N_COND, line);
    n->rel = rel;
    n->a = left;
    n->b = right;
    return n;
}

Node *mk_decl(Type type, const char *name, Node *init, int line) {
    Node *n = new_node(N_DECL, line);
    n->decl_type = type;
    strncpy(n->name, name, sizeof(n->name) - 1);
    n->a = init;
    return n;
}

Node *mk_assign(const char *name, Node *expr, int line) {
    Node *n = new_node(N_ASSIGN, line);
    strncpy(n->name, name, sizeof(n->name) - 1);
    n->a = expr;
    return n;
}

Node *mk_if(Node *cond, Node *then_part, Node *else_part, int line) {
    Node *n = new_node(N_IF, line);
    n->a = cond;
    n->b = then_part;
    n->c = else_part;
    return n;
}

Node *mk_while(Node *cond, Node *body, int line) {
    Node *n = new_node(N_WHILE, line);
    n->a = cond;
    n->b = body;
    return n;
}

Node *mk_print(Node *expr, int line) {
    Node *n = new_node(N_PRINT, line);
    n->a = expr;
    return n;
}

Node *mk_block(Node *statements, int line) {
    Node *n = new_node(N_BLOCK, line);
    n->a = statements;
    return n;
}
Node *mk_itof(Node *expr, int line){
    Node *n = new_node(N_ITOF, line);
    n->a = expr;
    n->type = T_FLOAT;
    return n;}

Node *append_stmt(Node *list, Node *stmt) {
    if (list == NULL) return stmt;
    Node *p = list;
    while (p->next != NULL) p = p->next;
    p->next = stmt;
    return list;
}

/* ---------- printing ---------- */

static const char *type_name(Type t) {
    switch (t) {
        case T_INT:   return "int";
        case T_FLOAT: return "float";
        case T_ERROR: return "error";
        default:      return "?";
    }
}

static const char *rel_name(RelOp r) {
    switch (r) {
        case REL_LT: return "<";
        case REL_GT: return ">";
        case REL_LE: return "<=";
        case REL_GE: return ">=";
        case REL_EQ: return "==";
        default:     return "!=";
    }
}

static void indent(int depth) {
    for (int i = 0; i < depth; i++) printf("  ");
}

/* After the type checker runs, show each expression's type, e.g. " : int". */
static void type_tag(const Node *n) {
    if (n->type != T_UNKNOWN) printf(" : %s", type_name(n->type));
    printf("\n");
}

/* Print a labelled child, e.g. "then:" followed by that subtree. */
static void print_child(const char *label, const Node *n, int depth) {
    indent(depth);
    printf("%s:\n", label);
    print_ast(n, depth + 1);
}

void print_ast(const Node *n, int depth) {
    /* The loop follows the "next" links, so a whole statement list prints. */
    for (; n != NULL; n = n->next) {
        indent(depth);
        switch (n->kind) {
        case N_INT:
            printf("INT %d", n->ival);
            type_tag(n);
            break;
        case N_FLOAT:
            printf("FLOAT %g", n->fval);
            type_tag(n);
            break;
        case N_VAR:
            printf("VAR %s", n->name);
            type_tag(n);
            break;
        case N_BINOP:
            printf("BINOP %c", n->op);
            type_tag(n);
            print_ast(n->a, depth + 1);
            print_ast(n->b, depth + 1);
            break;
        case N_COND:
            printf("COND %s\n", rel_name(n->rel));
            print_ast(n->a, depth + 1);
            print_ast(n->b, depth + 1);
            break;
        case N_ITOF:
            printf("ITOF");
            type_tag(n);
            print_ast(n->a, depth + 1);
            break;
        case N_DECL:
            printf("DECL %s %s\n", type_name(n->decl_type), n->name);
            print_ast(n->a, depth + 1);
            break;
        case N_ASSIGN:
            printf("ASSIGN %s\n", n->name);
            print_ast(n->a, depth + 1);
            break;
        case N_IF:
            printf("IF\n");
            print_child("cond", n->a, depth + 1);
            print_child("then", n->b, depth + 1);
            if (n->c != NULL) print_child("else", n->c, depth + 1);
            break;
        case N_WHILE:
            printf("WHILE\n");
            print_child("cond", n->a, depth + 1);
            print_child("body", n->b, depth + 1);
            break;
        case N_PRINT:
            printf("PRINT\n");
            print_ast(n->a, depth + 1);
            break;
        case N_BLOCK:
            printf("BLOCK\n");
            print_ast(n->a, depth + 1);
            break;
        }
    }
}