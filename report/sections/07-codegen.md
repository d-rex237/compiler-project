# 7. Code generation

## 7.1 Target machine

The target is a register machine with `nregs` general-purpose registers
`R0..R(nregs-1)` and 3-address instructions: `ADD d, a, b` computes
`d = a + b`; `MOV d, a` copies; `JMP L` and `JLT a, b, L` branch.
Variables live in `.data`; spill slots live in `.data` as `spillk: slot`.

## 7.2 Sethi-Ullman order

Expressions are evaluated in Sethi-Ullman order (Section 8.3), so the
subtree with the larger su number is evaluated first and its result is
kept in a register while the other subtree is evaluated. This minimises
the number of simultaneously-live temporaries.

## 7.3 Register allocation

Liveness (`liveness.c`) computes, for each temporary, the interval
`[def, last_use]`. `interference.c` builds the interference graph: two
temporaries interfere if their intervals overlap. `register_allocator.c`
colours the graph with `nregs` colours greedily; a temporary that cannot
be coloured is assigned a spill slot (`spillk`) and its uses are rewritten
to load/store from that slot.

## 7.4 Assembly emission

`codegen.c` walks the TAC and emits one assembly line per instruction,
annotated with the originating TAC line as a comment. Temporaries whose
colour is `c` print as `Rc`; spilled temporaries print as `spillk`.
