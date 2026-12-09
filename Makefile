CC     = gcc
CFLAGS = -Wall -Wextra -g -Wno-unused-function -Isrc/parser -Isrc/semantic -Isrc/ir -Isrc/optimiser -Isrc/codegen -Isrc/driver -Ibuild

.PHONY: all test clean scanner-test ast-test

all: compiler

# make test: build everything, then run every test (scripts/run_tests.sh)
test: compiler build/scanner_test
	bash scripts/run_tests.sh

# --- generated front end ---
build/parser.tab.c: src/parser/parser.y
	mkdir -p build
	bison -d -v -o build/parser.tab.c src/parser/parser.y

build/lex.yy.c: src/scanner/lexer.l build/parser.tab.c
	flex -o build/lex.yy.c src/scanner/lexer.l

# --- the compiler ---
SRC = src/parser/ast.c src/semantic/symtab.c src/semantic/typecheck.c \
      src/ir/tac.c src/ir/tac_gen.c \
      src/optimiser/basic_blocks.c src/optimiser/cfg.c src/optimiser/cfg_dot.c \
      src/optimiser/optimisations.c src/optimiser/peephole.c \
      src/codegen/sethi_ullman.c src/codegen/liveness.c src/codegen/interference.c \
      src/codegen/register_allocator.c src/codegen/codegen.c \
      src/driver/errors.c src/driver/main.c
HDR = src/parser/ast.h src/semantic/symtab.h src/semantic/typecheck.h \
      src/ir/tac.h src/optimiser/cfg.h src/optimiser/opt.h \
      src/codegen/sethi_ullman.h src/codegen/regalloc.h src/codegen/codegen.h \
      src/driver/errors.h

compiler: build/parser.tab.c build/lex.yy.c $(SRC) $(HDR)
	$(CC) $(CFLAGS) -o compiler build/parser.tab.c build/lex.yy.c $(SRC)

# --- small test programs ---
scanner-test: build/scanner_test
build/scanner_test: build/lex.yy.c src/scanner/scanner_test.c src/driver/errors.c
	$(CC) $(CFLAGS) -o build/scanner_test build/lex.yy.c src/scanner/scanner_test.c src/driver/errors.c

ast-test: build/ast_test
build/ast_test: src/parser/ast.c src/parser/ast.h src/parser/ast_test.c
	mkdir -p build
	$(CC) $(CFLAGS) -o build/ast_test src/parser/ast.c src/parser/ast_test.c

clean:
	rm -rf build compiler