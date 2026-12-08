#ifndef AST_H
#define AST_H

typedef enum {
    N_INT, N_FLOAT, N_VAR, N_BINOP, N_COND, N_ITOF,   
    N_DECL, N_ASSIGN, N_IF, N_WHILE, N_PRINT, N_BLOCK 
} NodeKind;

typedef enum { T_INT, T_FLOAT, T_ERROR, T_UNKNOWN } Type;

typedef enum { REL_LT, REL_GT, REL_LE, REL_GE, REL_EQ, REL_NE } RelOp;

typedef struct Node {
    NodeKind kind;
    Type type;            
    int line;             
    char op;              
    RelOp rel;            
    int ival;            
    double fval;      
    char name[32];        
    Type decl_type;       
    struct Node *a, *b, *c;  
    int su_label;         /* Sethi-Ullman label (phase P7)              */ 
    struct Node *next;    /* next statement when statements form a list */
} Node;

/* Constructors: each builds one node and returns it. */
Node *mk_int(int value, int line);
Node *mk_float(double value, int line);
Node *mk_var(const char *name, int line);
Node *mk_binop(char op, Node *left, Node *right, int line);
Node *mk_cond(RelOp rel, Node *left, Node *right, int line);
Node *mk_decl(Type type, const char *name, Node *init, int line);
Node *mk_assign(const char *name, Node *expr, int line);
Node *mk_if(Node *cond, Node *then_part, Node *else_part, int line);
Node *mk_while(Node *cond, Node *body, int line);
Node *mk_print(Node *expr, int line);
Node *mk_block(Node *statements, int line);
Node *mk_itof(Node *expr, int line);

/* Add a statement at the end of a statement list; returns the list head. */
Node *append_stmt(Node *list, Node *stmt);

/* Print the tree with indentation (the --ast flag). */
void print_ast(const Node *n, int depth);

#endif