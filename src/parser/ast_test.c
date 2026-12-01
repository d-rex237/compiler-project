#include <stdio.h>
#include "ast.h"

int main(void) {
    /* Build the tree for:   int a;   a = 1 + 2 * 3; */
    Node *expr = mk_binop('+',
                          mk_int(1, 2),
                          mk_binop('*', mk_int(2, 2), mk_int(3, 2), 2),
                          2);

    Node *program = NULL;
    program = append_stmt(program, mk_decl(T_INT, "a", NULL, 1));
    program = append_stmt(program, mk_assign("a", expr, 2));

    print_ast(program, 0);
    return 0;
}