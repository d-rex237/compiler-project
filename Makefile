.PHONY: all test clean scanner-test

all:
	@echo "Nothing to build yet (project setup phase)."

test:
	@echo "No tests yet."

scanner-test: build/scanner_test

build/scanner_test: src/scanner/lexer.l src/scanner/scanner_test.c src/scanner/tokens.h
	mkdir -p build
	flex -o build/lex.yy.c src/scanner/lexer.l
	gcc -Wall -Wextra -g -Wno-unused-function -Isrc/scanner -o build/scanner_test build/lex.yy.c src/scanner/scanner_test.c

clean:
	rm -rf build