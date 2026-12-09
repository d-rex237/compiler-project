#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "symtab.h"
#include "typecheck.h"
#include "tac.h"
#include "cfg.h"
#include "opt.h"
#include "sethi_ullman.h"
#include "regalloc.h"
#include "codegen.h"

extern FILE *yyin;
extern int yyparse(void);
extern Node *program_root;
extern int syntax_errors;
extern int lex_errors;

int main(int argc, char **argv) {
    int show_ast = 0, show_symtab = 0, show_tac = 0;
    int show_blocks = 0, show_cfg = 0, show_opt = 0;
    int do_opt = 1;
    int show_su = 0, show_live = 0, show_graph = 0, show_alloc = 0;
    int nregs = 4;
    int show_asm = 0;
    const char *out_path = NULL;
    const char *file = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--ast") == 0) show_ast = 1;
        else if (strcmp(argv[i], "--symtab") == 0) show_symtab = 1;
        else if (strcmp(argv[i], "--tac") == 0) show_tac = 1;
        else if (strcmp(argv[i], "--blocks") == 0) show_blocks = 1;
        else if (strcmp(argv[i], "--cfg") == 0) show_cfg = 1;
        else if (strcmp(argv[i], "--opt") == 0) show_opt = 1;
        else if (strcmp(argv[i], "--no-opt") == 0) do_opt = 0;
        else if (strcmp(argv[i], "--su") == 0) show_su = 1;
        else if (strcmp(argv[i], "--no-su") == 0) su_enabled = 0;
        else if (strcmp(argv[i], "--live") == 0) show_live = 1;
        else if (strcmp(argv[i], "--graph") == 0) show_graph = 1;
        else if (strcmp(argv[i], "--alloc") == 0) show_alloc = 1;
        else if (strcmp(argv[i], "--asm") == 0) show_asm = 1;
        else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "-o needs a file name\n");
                return 1;
            }
            out_path = argv[++i];
        }
        else if (strcmp(argv[i], "--regs") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "--regs needs a number\n");
                return 1;
            }
            nregs = atoi(argv[++i]);
        }
        else file = argv[i];
    }
    if (file == NULL) {
        fprintf(stderr,
                "usage: %s [--ast] [--symtab] [--tac] [--blocks] [--cfg] "
                "[--opt] [--no-opt] [--su] [--no-su] [--live] [--graph] [--alloc] "
                "[--regs N] [--asm] [-o out.asm] file.src\n", argv[0]);
        return 1;
    }
    if (nregs < 1 || nregs > MAX_REGS) {
        fprintf(stderr, "--regs must be between 1 and %d\n", MAX_REGS);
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

    su_label_program(program_root);
    if (show_su) su_print(program_root);

    tac_generate(program_root);
    if (show_tac) tac_print();

    find_blocks();
    if (do_opt) {
        OptStats st;
        optimise(&st);
        if (show_opt) {
            printf("Optimisation: %d folded, %d simplified, %d propagated, %d removed\n",
                   st.folded, st.simplified, st.propagated, st.removed);
            tac_print();
        }
    }
    build_cfg();

    compute_liveness();
    if (show_live) print_liveness();
    build_interference();
    if (show_graph) print_interference();
    allocate_registers(nregs);
    if (show_alloc) print_allocation(nregs);

    if (out_path != NULL) {
        FILE *out = fopen(out_path, "w");
        if (out == NULL) {
            perror(out_path);
            return 1;
        }
        generate_asm(out, nregs);
        fclose(out);
        printf("wrote %s\n", out_path);
    } else if (show_asm) {
        generate_asm(stdout, nregs);
    }

    if (show_blocks) print_blocks();
    if (show_cfg) {
        write_cfg_dot("build/cfg.dot");
        printf("wrote build/cfg.dot\n");
    }
    return 0;
}