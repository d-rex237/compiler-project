#include <stdio.h>
#include <string.h>
#include "ast.h"

extern FILE *yyin;
extern int yyparse(void);
extern Node *program_root;
extern int syntax_errors;
extern int lex_errors;

int main(int argc, char **argv) {
    int show_ast = 0;
    const char *file = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--ast") == 0) show_ast = 1;
        else file = argv[i];
    }
    if (file == NULL) {
        fprintf(stderr, "usage: %s [--ast] file.src\n", argv[0]);
        return 1;
    }

    yyin = fopen(file, "r");
    if (yyin == NULL) {
        perror(file);
        return 1;
    }

    int status = yyparse();       /* 0 means the parse succeeded */
    fclose(yyin);

    if (status != 0 || syntax_errors > 0 || lex_errors > 0) return 1;
    if (show_ast) print_ast(program_root, 0);
    return 0;
}