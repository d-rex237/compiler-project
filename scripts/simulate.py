#!/usr/bin/env python3
"""Run an assembly file produced by the compiler and print what the program prints.

usage: python3 scripts/simulate.py file.asm
Values are tagged: an int stays an int, a float stays a float.
Variables start at 0 (of their declared type).
"""
import sys

MAX_STEPS = 200000


def parse_number(text):
    if "." in text or "e" in text:
        return float(text)
    return int(text)


def int_div(a, b):
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


def fmt(v):
    return str(v) if isinstance(v, int) else "%g" % v


def run(path):
    mem, regs = {}, {}
    code, labels, section = [], {}, None
    for raw in open(path):
        line = raw.split(";")[0].strip()
        if not line:
            continue
        if line in (".data", ".code"):
            section = line
        elif section == ".data":
            name, kind = [x.strip() for x in line.split(":")]
            mem[name] = 0.0 if kind == "float" else 0
        elif line.endswith(":") and " " not in line:
            labels[line[:-1]] = len(code)
        else:
            op, _, rest = line.partition(" ")
            args = [a.strip() for a in rest.split(",")] if rest.strip() else []
            code.append((op, args))

    def get(x):
        if x.startswith("#"):
            return parse_number(x[1:])
        if x in regs:
            return regs[x]
        if x[0] == "R" and x[1:].isdigit():
            return regs[x]
        return mem[x]

    def put(x, v):
        if x[0] == "R" and x[1:].isdigit():
            regs[x] = v
        else:
            mem[x] = v

    out, pc, steps = [], 0, 0
    while pc < len(code):
        steps += 1
        if steps > MAX_STEPS:
            out.append("ERROR: step limit")
            break
        op, a = code[pc]
        pc += 1
        if op == "HALT":
            break
        elif op == "MOV":
            put(a[0], get(a[1]))
        elif op == "ITOF":
            put(a[0], float(get(a[1])))
        elif op in ("ADD", "SUB", "MUL", "DIV"):
            x, y = get(a[1]), get(a[2])
            if op == "ADD": r = x + y
            elif op == "SUB": r = x - y
            elif op == "MUL": r = x * y
            else:
                if y == 0:
                    out.append("ERROR: division by zero")
                    break
                r = int_div(x, y) if isinstance(x, int) and isinstance(y, int) else x / y
            put(a[0], r)
        elif op == "PRINT":
            out.append(fmt(get(a[0])))
        elif op == "JMP":
            pc = labels[a[0]]
        elif op in ("JLT", "JGT", "JLE", "JGE", "JEQ", "JNE"):
            x, y = get(a[0]), get(a[1])
            taken = {"JLT": x < y, "JGT": x > y, "JLE": x <= y,
                     "JGE": x >= y, "JEQ": x == y, "JNE": x != y}[op]
            if taken:
                pc = labels[a[2]]
        else:
            out.append("ERROR: unknown instruction " + op)
            break
    return out


if __name__ == "__main__":
    for line in run(sys.argv[1]):
        print(line)