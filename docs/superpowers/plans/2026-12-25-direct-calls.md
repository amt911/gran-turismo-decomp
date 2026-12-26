# Direct calls: implementation plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to
> implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** every decompiled function has typed parameters and a typed result, and calls between them are C++ calls in the game build.

**Architecture:** a table of signatures computed from the asm (`tools/signatures.py`) feeds a generated header and a conversion script. One
source serves two builds: in the gate build a public name still goes through `call_guest`, in the game build it is a plain function.

**Tech stack:** Python 3 (tools, pytest), C++20 (host, decompiled code), the existing differential gate.

**Spec:** `docs/superpowers/specs/2026-12-23-direct-calls-design.md` (approved 2026-12-25)

## Global constraints

- One source for both builds; never two versions of a body.
- The gate stops comparing `v0`/`v1` only for a function whose callers are all known and never read them (7,489 today), with that evidence in
  the table. Everything else keeps its comparison.
- Conversion starts when the structured rewrites are on `main`, so that a function changes once.
- Nothing from the game enters git: the table holds addresses and register counts, no instructions.
- Groups of about 250 functions per PR, leaves first, each with its verdict.

## Review focus

- A callee that reads a register its caller never set on purpose (passes through its own argument): the caller must take that parameter too.
- A function reached both by a direct call and through a table: its result stays compared, whatever the direct callers read.
- `f12` onwards next to integer arguments: EABI numbers both files apart, so argument order in C++ is integers first, then floats.
- A 64-bit argument starts at an even register, so one register before it can be unused.
- A body that sleeps inside a direct call: the fiber must resume in the C++ frame, with the thread switch at the same dispatch count.

## Tasks

### Task 1: measure (done 2026-12-25, results in the spec)

### Task 2: the signature table

**Files:** create `tools/signatures.py`, `tools/tests/test_signatures.py`, `config/signatures.tsv` (generated), `config/signatures_by_hand.tsv`.

**Produces:** `Signature(address: int, result: str, ints: int, floats: int, result_read: bool, callers_known: bool, source: str)`;
`read_table(path) -> dict[int, Signature]`; `python -m tools.signatures` writes the table, `--check` fails when it is out of date.
`result` is one of `void`, `u32`, `float`, `pair`.

- [x] Tests on small hand-written functions: an argument read directly; one only passed through to a callee; one killed before it is read; a register
  read in a branch delay slot; a tail call; a jump table; a recursive pair; a float argument; a caller that reads `v0` after a branch.
- [x] Liveness over the call graph to a fixed point, reading the ELF through `tools.family_members.TextImage` like `tools.disasm`.
- [x] `callers_known`: a direct caller exists, and the address is in no data word and in no `lui`/`addiu` pair.
- [x] A line of `signatures_by_hand.tsv` replaces the computed one and needs a reason; one that says what is computed anyway is an error.
- [x] `--check` runs in the verdict where the ELF is present. Expected: 35,987 lines.

### Task 3: both builds, on 20 functions

**Files:** create `tools/signature_header.py`, `include/gt/functions.hpp` (generated), `host/direct_call.hpp`, `host/tests/direct_call_test.cpp`; modify
`host/decomp_registry.hpp`, `CMakeLists.txt` (option `GT_DIRECT_CALLS`, off for the gate).

**Produces:** `GT_FUNCTION(address, result, name, parameters)`; `gt::Game` (the runtime and the guest stack pointer of the running thread); an adapter
per function that reads the registers, calls it and stores the result.

- [x] Host tests: an adapter with integers and floats; a pair; a function called directly and through its address gives the same result; the dispatch
  count is the same in both builds.
- [x] Convert 20 functions by hand: floats, a pair, a virtual one, a recursive one, one that sleeps, one that ends in a tail call.
- [x] Gate on the 20 in the gate build; the routes in the game build (done with the whole conversion: one build does both).
- [x] See each sabotage of the spec fail: a missing argument (seen 2026-12-26: `no matching function ... requires 6 arguments, but 5 were provided`), a wrong result
  kind in the table (seen the same day: `tools.signatures --check` exits 1), two arguments swapped (8 of 8 compared functions mismatched), the counter removed (the import
  trace of the race differs).

### Task 4: the conversion script

**Files:** create `tools/direct_calls.py`, `tools/tests/test_direct_calls.py`.

**Consumes:** `read_table`, `GT_FUNCTION`. **Produces:** `python -m tools.direct_calls FILE...` rewrites the files and prints what it left and why.

- [x] Tests, one per form found in `src/`: `argument(ctx, n)`, `give`, `call`, `call_float`, `call_wide`, `tail_call`, a call that passes more than the
  callee reads (drop it), one that passes fewer (the argument passes through: name it), `ctx` used in any other way (leave the function alone).
- [ ] First group: 250 leaves. Then by level of the call graph.

### Task 5: the game build of each group

- [ ] All routes with `GT_DIRECT_CALLS=ON`: same file reads, saves and frames as the gate build.
- [ ] The profile of task 1 again when half the functions are converted.
