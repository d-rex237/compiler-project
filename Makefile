CC     = gcc
CFLAGS = -Wall -Wextra -g -Wno-unused-function -Isrc/parser -Ibuild

.PHONY: all test clean scanner-test ast-test

all: compiler

test:
	@echo "No tests yet."

# --- generated front end ---
build/parser.tab.c: src/parser/parser.y
	mkdir -p build
	bison -d -v -o build/parser.tab.c src/parser/parser.y

build/lex.yy.c: src/scanner/lexer.l build/parser.tab.c
	flex -o build/lex.yy.c src/scanner/lexer.l

# --- the compiler ---
compiler: build/parser.tab.c build/lex.yy.c src/parser/ast.c src/parser/ast.h src/driver/main.c
	$(CC) $(CFLAGS) -o compiler build/parser.tab.c build/lex.yy.c src/parser/ast.c src/driver/main.c

# --- small test programs ---
scanner-test: build/scanner_test
build/scanner_test: build/lex.yy.c src/scanner/scanner_test.c
	$(CC) $(CFLAGS) -o build/scanner_test build/lex.yy.c src/scanner/scanner_test.c

ast-test: build/ast_test
build/ast_test: src/parser/ast.c src/parser/ast.h src/parser/ast_test.c
	mkdir -p build
	$(CC) $(CFLAGS) -o build/ast_test src/parser/ast.c src/parser/ast_test.c

clean:
	rm -rf build compiler