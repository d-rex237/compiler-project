#include <stdio.h>
#include <string.h>
#include "ast.h"
#include "symtab.h"
#include "typecheck.h"
#include "tac.h"
#include "cfg.h"
#include "opt.h"

extern FILE *yyin;
extern int yyparse(void);
extern Node *program_root;
extern int syntax_errors;
extern int lex_errors;

int main(int argc, char **argv) {
    int show_ast = 0, show_symtab = 0, show_tac = 0;
    int show_blocks = 0, show_cfg = 0, show_opt = 0;
    int do_opt = 1;
    const char *file = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--ast") == 0) show_ast = 1;
        else if (strcmp(argv[i], "--symtab") == 0) show_symtab = 1;
        else if (strcmp(argv[i], "--tac") == 0) show_tac = 1;
        else if (strcmp(argv[i], "--blocks") == 0) show_blocks = 1;
        else if (strcmp(argv[i], "--cfg") == 0) show_cfg = 1;
        else if (strcmp(argv[i], "--opt") == 0) show_opt = 1;
        else if (strcmp(argv[i], "--no-opt") == 0) do_opt = 0;
        else file = argv[i];
    }
    if (file == NULL) {
        fprintf(stderr,
                "usage: %s [--ast] [--symtab] [--tac] [--blocks] [--cfg] "
                "[--opt] [--no-opt] file.src\n", argv[0]);
        return 1;
    }

    yyin = fopen(file, "r");
    if (yyin == NULL) {
        perror(file);
        return 1;
    }

    int status = yyparse();
    fclose(yyin);
    if (status != 0 || syntax_errors > 0 || lex_errors > 0) return 1;

    int sem_errors = typecheck(program_root);
    if (show_symtab) symtab_print();
    if (show_ast) print_ast(program_root, 0);
    if (sem_errors > 0) return 1;

    tac_generate(program_root);
    if (show_tac) tac_print();                /* always the code BEFORE optimising */

    find_blocks();
    if (do_opt) {
        OptStats st;
        optimise(&st);
        if (show_opt) {
            printf("Optimisation: %d folded, %d simplified, %d propagated, %d removed\n",
                   st.folded, st.simplified, st.propagated, st.removed);
            tac_print();                      /* the code AFTER optimising */
        }
    }
    build_cfg();
    if (show_blocks) print_blocks();
    if (show_cfg) {
        write_cfg_dot("build/cfg.dot");
        printf("wrote build/cfg.dot\n");
    }
    return 0;
}