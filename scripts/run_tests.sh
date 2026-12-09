#!/bin/bash
# Run every test of the compiler and print PASS or FAIL for each one.
# usage:  bash scripts/run_tests.sh        (or simply:  make test)

cd "$(dirname "$0")/.." || exit 2

if ! command -v python3 > /dev/null; then
    echo "python3 is needed to run the assembly (sudo apt install python3)"
    exit 2
fi

pass=0
fail=0
ok()  { echo "PASS  $1"; pass=$((pass + 1)); }
bad() { echo "FAIL  $1"; fail=$((fail + 1)); }

mkdir -p build

# ---- 1. the scanner on its own ----
if build/scanner_test tests/scanner/tokens.src > build/scanner.txt 2>&1; then
    ok "scanner: tests/scanner/tokens.src"
else
    bad "scanner: tests/scanner/tokens.src"
fi

# ---- 2. valid programs: must compile, and the assembly must print the expected answers ----
for src in tests/valid/*.src; do
    name=$(basename "$src" .src)
    expected="tests/expected/$name.out"
    if [ ! -f "$expected" ]; then
        bad "$src (missing $expected)"
        continue
    fi
    if ! ./compiler -o "build/$name.asm" "$src" > /dev/null 2> "build/$name.stderr"; then
        bad "$src (did not compile)"
        cat "build/$name.stderr"
        continue
    fi
    python3 scripts/simulate.py "build/$name.asm" > "build/$name.out"
    if diff -q "build/$name.out" "$expected" > /dev/null; then
        ok "$src"
    else
        bad "$src (wrong output)"
        diff "build/$name.out" "$expected" | head -5
    fi
done

# ---- 3. invalid programs: must fail with exit status 1 and the expected messages ----
for src in tests/invalid/*.src; do
    name=$(basename "$src" .src)
    expected="tests/expected/$name.err"
    if [ ! -f "$expected" ]; then
        bad "$src (missing $expected)"
        continue
    fi
    ./compiler "$src" > /dev/null 2> "build/$name.err"
    status=$?
    if [ "$status" -ne 1 ]; then
        bad "$src (exit status $status, expected 1)"
        continue
    fi
    if diff -q "build/$name.err" "$expected" > /dev/null; then
        ok "$src"
    else
        bad "$src (wrong error messages)"
        diff "build/$name.err" "$expected" | head -5
    fi
done

# ---- 4. the same programs under many compiler settings must print the same answers ----
out=$(python3 scripts/check_equivalence.py 2>&1)
if [ $? -eq 0 ]; then
    ok "equivalence: $(echo "$out" | tail -1)"
else
    bad "equivalence"
    echo "$out"
fi

echo
echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]