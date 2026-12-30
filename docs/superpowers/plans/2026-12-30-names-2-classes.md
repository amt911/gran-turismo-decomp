# The classes: implementation plan

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:executing-plans (native). Steps use checkboxes.

**Goal:** the classes that the game names itself have that name in the sources, with one struct each, and every function that belongs to a class says so.

**Architecture:** `config/classes.tsv` has one line for each method table. `tools/classes.py` reads the classes of the game from the program (name, size, table, parent), and a person or a later step adds ours. The names
reach the structs through `config/types_by_hand.tsv` (`name`, `join`), which `tools.types` already reads, and a renamer that puts the new names of the structs into the sources.

**Tech stack:** Python 3 (repo `.venv`), pytest, clang (`tools.same_code`).

**Spec:** `docs/superpowers/specs/2026-12-29-names-design.md`, step 2.

## What was measured first (2026-12-30), and what it changes

- **The game names 199 classes, not 190, and they fit completely.** Each is registered with its name as text and its size (`ClassRecord_enlist`); the class itself is kept 0x14 bytes after the record; the place `0x24` of its method table
  gives that class; and the function that fills the class asks for its parent. All 199 have one table, and all but `hObject` a parent with a name (`mRaceDisplayFace` < `mWidget` < … < `hObject`). Read from the
  program alone, the 198 parents are the ones that the running game has in memory. (The design said 190: nine are registered by code of another shape.)
- The tables of the 190 hold 2,184 functions; 1,872 are in only one of them. 835 functions write one of these tables into an object: constructors and destructors.
- In all, 1,678 tables are used by the sources; 9,139 functions are in only one table, so their class is known even when its name is not.
- **The design expected that joining the structs of a class would leave "a few thousand" of the 21,569. It does not.** The methods of one table already share their struct nearly always: joining them removes about 150.
  Joining the structs of functions with the same shape removes 1,300 more. The rest are what one single function knows of an object (14,158 structs are used by one function, and 12,558 have one field), and the
  code has no evidence of which class it is. So the number of structs is not the measure of this step; the measure is **how many functions belong to a class with a name**.

## Global constraints

- A name never changes the compiled instructions: `tools.same_code` says `same` for every function of every source that changed.
- Names of the game are written as the game writes them (`mWidget`, `hInt`, `stInt`): taking the prefix off would make `hInt` and `stInt` the same.
- The name, the size, the table and the parent of a class of the game are read from the program, never typed; a test compares the table with the program when the ELF is there.
- Two structs are joined only when no field of one contradicts the other. A contradiction is listed, not settled by the tool.
- Nothing about fields: their names are step 6.
- It starts from main after `feat/direct-drawing` is there where both touch the same sources. No line is added to `AGENTS.md`.

## Review focus

1. A function inherited by many classes is given to one of the children: it belongs to the highest class whose table has it, and a test says so.
2. A second table in the same object (a second base, as `08CB9788` at `0x38`): it is not a class of its own, and its methods receive a pointer inside the object.
3. A struct that is the `self` of two classes that are not related: refused, with both named.
4. `config/types.tsv` is computed again and another struct changes its name by accident: the renamer lists every change that no line of `classes.tsv` asked for, and stops.
5. The tool runs twice: the second time changes nothing.

## Task 1: the table and the classes of the game

**Files:** create `config/classes.tsv`, `tools/classes.py`, `tools/tests/test_classes.py`.

**Interfaces:** `GameClass(table: int, name: str, parent: str, size: int, kind: str, evidence: str)`; `read_table(text) -> dict[int, GameClass]`; `table_text(table) -> str`;
`of_the_game(program: Program) -> dict[int, GameClass]`, where `Program` gives the words of the code, the texts and the method tables.

- [x] Tests: six columns; a table twice, a name twice and an unknown kind are refused with the line; `table_text(read_table(t)) == t`; a small program made by hand with two classes, one the parent of the other.
- [x] See them fail, write it, see them pass.
- [x] `--write` puts the 199 in; `--check` compares. With the real ELF: 199 classes, only `hObject` without a parent. Commit.

## Task 2: whose is each function

**Interfaces:** `owners(tables: Mapping[int, Sequence[int]], classes) -> dict[int, str]`: the highest class of the game whose table has the function; nothing for one that classes without a common parent share.

- [x] Tests: own, inherited, overridden, shared by classes that are not related (review focus 1); a second table (2).
- [x] Also the constructors and destructors, which put the table in the object (`builders`). In 38 destructors the compiler took out the write of the own table and only the one of the parent is left: the method
  table is right there, and a function in no table that could be of either class gets none (`joined`).
- [x] `tools.progress` gets one line: `of a class with a name: 2789 / 36009 (7.7 %), 199 classes`. Commit.

## Task 3: one struct for each class

**Interfaces:** `hand_lines(classes, owners, types) -> tuple[list[str], list[str]]`: the lines for `types_by_hand.tsv`, and the contradictions. `renamed(before: Types, after: Types) -> dict[str, str]`: old name of a
struct to the new one, by the parameters that use it.

- [x] The line by hand is `class OBJECT NAME BYTES`. The pilot showed that a `name` line changed 33 other fields, because the structs are worked out in the order of their names; a `class` line keeps the place of the old name,
  and nothing else changes.
- [x] Tests: a contradiction (3); a change that nobody asked for (4).
- [x] 176 classes have their struct: the one that most of their methods receive. 12,433 functions compared, all `same`. (14 came out `different` first: an error of `tools.same_code`, corrected with a test.)
- [ ] Left for a pull request of its own, and listed by `tools.classes --structs`: 32 structs that a parent and a child share or that are bigger than the class, and about 80 that one single method of a class has for itself. Nearly
  all of these differ in the first field (`u32` or a pointer to the table), so joining them changes the sources and not only names.

## Task 4: the end

- [ ] Documents: the design (the number that was wrong, the measure instead), ROADMAP, FACTS (how the game registers a class), `docs/agents/decomp-workflow.md` (where the class of a function is looked up).
- [ ] All the tests of the tools, `names --check`, `render_names --check`, `types --check`, `types_header --check`, verdict, pull request.
