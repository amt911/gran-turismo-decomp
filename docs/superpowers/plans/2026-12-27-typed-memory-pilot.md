# Typed memory, pilot on the car's physics: implementation plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to
> implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** the 595 functions of the car's physics (`0x08938000`–`0x0895F000`) reach their objects through structs, checked, with the numbers to decide the rest.

**Architecture:** a script computes the structs from the code and from what the running game shows, a generated header declares them, another script
rewrites the accesses. Both versions are compiled and compared by their instructions; what differs goes through random inputs and the gate.

**Tech stack:** Python 3 (tools, pytest), C++20 (host, decompiled code), clang, the existing differential gate and `tools.equiv`.

**Spec:** `docs/superpowers/specs/2026-12-27-typed-memory-design.md` (waiting for approval; **no task starts before it**)

## Global constraints

- One source for the checked and the plain form; never two versions of a body.
- The rewrite never changes the order or the width of an access.
- A field gets a name only with evidence, written next to it; otherwise `f` and its offset in hexadecimal.
- Tables hold addresses, offsets and names, nothing from the game. Memory dumps and logs stay out of git.
- A computed table and one by hand, as with the signatures; a line by hand that repeats what is computed is an error.
- `tools/` with tests first, coverage at least 80 %.
- Only the pilot's block is rewritten. A struct may describe an object that code outside also uses.

## Review focus

- A parameter reused for something else inside the function (`self = word(game, self)`): it is two pointers, not one.
- The same offset read as a float and as a word (copies, sign tests, comparisons with zero): one field, and the odd access keeps its conversion.
- A pointer to the middle of an object (`self + 0x360` passed on): a struct inside another, not a new object.
- A null or wild pointer in a synthetic case: the checked form must fault where the original does, not end the program.
- A field kept in an `auto` variable: in the checked form it is a reference and reads again.

## Tasks

### Task 1: pointers and structs

**Files:** create `include/gt/memory.hpp`, `host/tests/typed_memory_test.cpp`; modify `CMakeLists.txt` (option `GT_PLAIN_MEMORY`, off).

**Produces:** `gt::Ptr<T>` (4 bytes, `->`, `[i]`, to and from `u32`, `Ptr<U>` by explicit cast), field kinds `u8 s8 u16 s16 u32 s32 float be16 be32`,
`Ptr<T>`, struct and array, in both forms.

- [ ] Tests, run in both forms: each kind read and written at its offset; `p->a = p->b`; `p->n += 1`; a struct inside a struct; an array of structs; a pointer
  field followed twice; `be16` and `be32`; `Ptr` passed where a `u32` is expected; an address in video memory.
- [ ] In the checked form, a null pointer throws the same error as `word(rt, 0)`.
- [ ] `static_assert` on size and offset: a struct with a wrong size does not compile (`try_compile` in CMake).

### Task 2: compare instructions

**Files:** create `tools/same_code.py`, `tools/tests/test_same_code.py`.

**Produces:** `python -m tools.same_code --base REV [FILE...]` → per function `same`, `moved` or `different`, table on the output, exit 1 if a function is missing.

- [ ] Tests on two small sources: equal bodies → `same`; another constant → `different`; swapped stores → `different`; a renamed variable → `same`; a function
  that is only in one → error.
- [ ] Both sides compiled in the checked form, without exception tables if that raises the share of `same` (measured in the spec: 69 % with them).
- [ ] `moved` counts as `different` for every decision; it is only reported apart.
- [ ] Sabotage: one offset changed by 4 in a real file must come out `different`.
- [ ] Expected on 60 random files: at least 69 % `same`. Under a minute for the pilot's 97 files, 4 at a time.

### Task 3: the types from the code

**Files:** create `tools/types.py`, `tools/tests/test_types.py`, `config/types.tsv` (generated), `config/types_by_hand.tsv`.

**Consumes:** the parameters in `src/`, `tools.direct_calls.closing`, the method tables of the ELF (`tools.family_members.TextImage`).
**Produces:** `load_types() -> Types` with `classes`, `fields(class)`, `parameter(address, n)`, `returned(address)`; `--check` fails when the table is out of date.

- [ ] Tests on small functions: a field through a parameter; through a callee; through a returned pointer; a pointer field; a struct inside another; a reused
  parameter; a parameter that takes any object is not joined; a table's methods share a class; a method of two tables goes to a base class; two widths at one offset.
- [ ] A line by hand renames, joins or splits, and needs a reason.
- [ ] A report of the doubtful ones: two widths, overlapping fields, a class with more than 1,000 methods.
- [ ] Expected for the pilot's block: every parameter used as a pointer has a class.

### Task 4: the types from the running game

**Files:** create `host/type_notes.cpp`, `host/type_notes.hpp`, `host/tests/type_notes_test.cpp`; modify `host/diff_harness.cpp` (call it at the entry of a compared function), `tools/types.py`.

**Produces:** `GT_TYPE_NOTES=<file>` writes `address parameter table count` when the program ends. Off by default and without cost then.

- [ ] Test: two objects with different tables passed to one function give two lines; an argument that is no address gives none.
- [ ] One pass over the existing race routes, on a helper machine.
- [ ] `tools.types` joins pieces with it and reports every parameter whose class and seen table disagree. Expected: 0 left, or a line by hand for each.

### Task 5: headers and rewrite

**Files:** create `tools/types_header.py`, `tools/typed_memory.py`, their tests, `include/gt/types/*.hpp` (generated).

**Produces:** `python -m tools.typed_memory FILE...` rewrites the files and prints each access it left and why.

- [ ] Tests, one per form in `src/`: `word`, `put`, `float_at`, `put_float` and the narrow ones; an access inside another's argument; the object at offset 0; a
  method called through the table; a word used as a float; an address passed on (`&car->wheel[1]`); an access through a local pointer; `auto` never appears.
- [ ] Anything not recognised is left untouched and the file still compiles.
- [ ] Names from evidence: the fields of `host/game_state.cpp` (`position`, `basis`, `speed`, `velocity`, `rates`, `euler`, `throttle`, `brake`), once the object is
  confirmed to be the same.

### Task 6: the pilot

- [ ] The 97 files rewritten, compiled, and `tools.same_code` run. Everything not `same`: random inputs, old against new, and each difference read.
- [ ] What the script left: by family, then by hand, until 75 % of the block's accesses are fields. The time by hand is written down.
- [ ] Ten functions read whole against the asm, chosen at random, to see whether the structs tell the truth.
- [ ] Laptop: build, unit tests, routes and the 11 scenes with the block's functions, 0 differences.
- [ ] Plain form on: the same routes give the same file reads, saves and frames; CPU time of the race route in both forms, three runs each.
- [ ] PR with its verdict.

### Task 7: decide the rest

- [ ] A page in the spec with the results against its success criteria, and the estimate for the other 35,400 functions.
- [ ] The user decides. The plan for the whole game, and later the one for native memory, are separate documents.
