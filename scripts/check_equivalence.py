"""Compile every valid program under many settings and check that the assembly
always prints the same answers.  Run from the project root:
    python3 scripts/check_equivalence.py
"""
import glob
import itertools
import os
import subprocess
import sys

sys.path.insert(0, "scripts")
import simulate

os.makedirs("build", exist_ok=True)
ASM = "build/equivalence.asm"

fail = total = 0
for f in sorted(glob.glob("tests/valid/*.src")):
    base = None
    for opt, su, k in itertools.product(["", "--no-opt"], ["", "--no-su"], [1, 2, 3, 4, 8]):
        total += 1
        cmd = ["./compiler"] + [x for x in (opt, su) if x] + ["--regs", str(k), "-o", ASM, f]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode != 0:
            print("COMPILE FAIL", " ".join(cmd), r.stderr[:100])
            fail += 1
            continue
        res = simulate.run(ASM)
        if base is None:
            base = res
        elif res != base:
            print("MISMATCH", f, opt, su, "k=%d" % k)
            fail += 1
    print("%-34s %s" % (f, " ".join(base or [])[:70]))
print("configurations tested: %d   failures: %d" % (total, fail))
sys.exit(1 if fail else 0)