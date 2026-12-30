# The table of names and its tool: implementation plan

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:executing-plans (native). Steps use checkboxes.

**Goal:** one table says what each function is called and how that is known, and a tool puts those names in the sources.

**Architecture:** `config/names.tsv` is read by `tools/names.py`, a script of pure functions (table, rename, problems) with a thin `main`, as `tools/render_names.py` is. It changes the identifier
`func_XXXXXXXX` wherever it is and then runs `tools.signature_header`, which writes `include/gt/functions/` from the definitions. The first names it gets are few and already known, to prove the tool.

**Tech stack:** Python 3 (repo `.venv`), pytest, clang (`tools.same_code`).

**Spec:** `docs/superpowers/specs/2026-12-29-names-design.md`, step 1.

## Global constraints

- A name never changes the compiled instructions: `tools.same_code` says `same` for every function of every source that changed.
- `config/symbol_addrs.txt`, `config/render.tsv` and `config/platform.tsv` stay as they are; the tool reads them and refuses an address that one of them names already.
- The kinds are `game`, `library` and `ours`. A `guess` is not a name.
- The address stays in the first line of the definition (`GT_FUNCTION(0x08B64654u, …)`), and in the lists that go by address (`config/fuzzed.txt`, `proven.txt`, `synth_shapes.txt`, mods).
- It starts from main after `refactor/readable-locals` is there: both touch the same lines.
- Tests: ≥ 80 % coverage; no line is added to `AGENTS.md` (it is full).

## Review focus

1. A name that is also a local variable, a field, a macro or a word of C++ in a source that calls it: refused, naming the source and the line, before anything is written.
2. Two functions with the same name, also when one of them is in another table: refused.
3. The tool runs twice: the second time changes nothing.
4. A branch in conflict takes main's sources and runs the tool: same result as if it had never been in conflict.
5. A name is taken out of the table or changed in it: the source follows, and no old name is left behind in a comment.

## Task 1: the table

**Files:** create `config/names.tsv`, `tools/names.py`, `tools/tests/test_names.py`.

**Interfaces:** `Name(address: int, name: str, owner: str, kind: str, evidence: str)`; `read_table(text) -> dict[int, Name]`; `table_text(table) -> str`. The identifier in the sources is
`Name.identifier`: `owner_name` when there is a class (`FunctionBinding_get_class`), `name` alone when the owner is `-`.

- [x] Tests: a line has five columns; an address twice is refused with its line number; an unknown kind is refused; `table_text(read_table(t)) == t`; the identifier with and without a class.
- [x] See them fail, write it, see them pass, commit.

## Task 2: what is wrong with a table

**Interfaces:** `problems(table, defined: Mapping[int, str], others: Mapping[int, str], sources: Mapping[str, str]) -> list[str]`. `defined`: the name that each address has now in the sources; `others`: the
names of the three other tables.

- [x] Tests, one for each: an address that no source defines; a name without evidence; a name that is not `[a-z][a-z0-9_]*` or a class that is not `[A-Z]\w*`; two equal identifiers; an address or an identifier of
  another table; an identifier that a source already uses for something else (review focus 1: a local, a field, a macro, `new`).
- [x] See them fail, write it, see them pass, commit.

## Task 3: writing the names

**Interfaces:** `rename(text: str, changes: Mapping[str, str]) -> str`, whole identifiers in code and in comments; `changes_of(table, defined) -> dict[str, str]`, from the name that a source has now to the one of
the table, or back to `func_XXXXXXXX` for one that is named by nobody any more.

- [x] Tests: a definition, a call, `&func_…`, a comment; `func_08B64654_r04` and `0x08B64654u` are left alone; twice is the same as once (3); a name that changes and one that goes (5).
- [x] `main`: `--check` (exit 1 and one line for each difference) and `--write` (sources, then `tools.signature_header`). It writes nothing when `problems` says something.
- [x] See them fail, write it, see them pass, commit.

## Task 4: the first names

About 50 functions: those that 100 or more others call. Each one read by hand, and called when its code leaves a doubt (the spec asks for this from 20 calls on; the others come in steps 3 and 5).

- [x] The list, by number of callers; the names with their evidence in the table; `--write`; `--check` is clean.
- [x] `tools.same_code --base origin/main` over all the sources that changed: every function `same`.
- [x] Sabotage: one name written by hand in a source → `--check` fails; a call changed to another function → `same_code` says `different`.
- [x] The conflict (4): change a source on a branch from before, merge, take main's sources, run the tool, compare with a run without conflict.
- [x] Commit.

## Task 5: how much there is

**Files:** `tools/progress.py` and its test, `README.md`, `docs/agents/reverse-engineering.md` (the kinds, how to add a name), `docs/ROADMAP.md`.

- [x] Test: `tools.progress` gives the functions with a name, and apart those whose name comes from the game.
- [ ] See it fail, write it, see it pass; the documents; `tools/mods_together_check.sh` on the laptop; the pull request with its verdict.
