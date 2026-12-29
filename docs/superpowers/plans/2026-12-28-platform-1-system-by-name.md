# Platform layer, step 1: the system by name

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task (native execution, chosen by the
> user for this line of work). Steps use checkbox (`- [x]`) syntax for tracking.

**Goal:** the game's code calls `platform::close(game, file)`, never `call_address(game, 0x08C7A840u, {file})`: no address of a system function is left in `src/`.

**Architecture:** one table (`config/platform.tsv`) says what the 329 imported functions are; a tool writes one header per area from it and rewrites the calls.
Each function of those headers makes the same call as today, so the gate, the recording of system calls and the 22 recompiled functions go on as they are.

**Tech stack:** Python 3 (`tools/`, pytest), C++20, the existing `tools.same_code`, random inputs and `tools/both_forms.sh`.

**Spec:** [the platform layer](../specs/2026-12-28-platform-layer-design.md), approved by the user on 2026-12-28 with a yes to its three questions.

## What was measured before planning (2026-12-28, branch `feat/native-memory-stack`)

- **The name of 315 of the 329 functions can be proven**: the number of a PSP system function is the first four bytes of the SHA-1 of its name. Of the other
  14, 8 are Sony's `scesupPreAcc`, whose names nobody published, and 6 are kernel functions whose public names do not give their number.
- PPSSPP's public tables give the arguments and the result of 321.
- 730 calls are `call_address(game, NUMBER, {…})`; 30 more places have the number in another form: a constant, `call(rt, ctx, …)`, a value that is returned.
- Against those signatures: 616 calls pass the same number of arguments, 94 pass more (what they add nobody reads), 5 passed fewer. Three of the five were
  mistakes of ours, already corrected; typed functions make that mistake impossible to compile.

## Global constraints

- Starts when the native memory branch is on main. One pull request; its headers make the verdict the full one (about 5 h).
- Names only with evidence, in the table next to each name. An unproven name says where it comes from.
- `config/import_arguments.tsv` goes away: `tools.signatures` and `tools.call_audit` read `config/platform.tsv`.
- No change in which system functions are called, with what, or in what order.
- Only PPSSPP's facts are taken (names, numbers, arguments), none of its code.
- **Not in this plan:** the 226 answers in `host/gt_kernel.cpp` as functions of the same names. That is the second half of the step, area by area, with its own
  plan: until then the headers go through the table by number. Multiplayer keeps answering "there is no network".

## Review focus

1. A result compared with 0. `open(...) < 0` has to be true for an error: results that the prototype calls `int` are `s32`, and code that used the
   word as unsigned keeps doing so (Task 3).
2. A 64-bit argument starts in an even register: `sceIoLseek(file, offset, whence)` puts the offset in a2:a3 and whence in t0 (Task 2).
3. An argument that is dropped because nobody reads it, but that had a call inside: the call has to stay (Task 3).
4. Names that a C library has as macros (`stdin`, `printf`): the header has to compile after `<cstdio>` on any system (Task 2).
5. A function that makes its thread wait (`sceKernelWaitSema`): it goes on after the wait with its variables, as today (Task 4, the routes).

## Files

| File | What for |
| --- | --- |
| `config/platform.tsv` | the 329 functions, one line each |
| `tools/platform_table.py` | reads the table (also for `tools.signatures` and `tools.call_audit`) |
| `tools/platform_names.py`, `tools/tests/test_platform_names.py` | checks the table, writes the headers, rewrites the calls (`platform` is a module of Python) |
| `include/gt/platform/{threads,clock,memory,files,modules,sound,films,fonts,screen,controls,dialogs,network,machine}.hpp` | generated |
| `tools/both_forms.sh` | also compares the order of the system calls |

### Task 1: the table

**Produces:** `Import(stub: int, library: str, number: int, name: str, proof: str, area: str, result: str, arguments: tuple[tuple[str, str], ...], cxx: str)`;
`read_table(path) -> dict[int, Import]`; `imports_of(elf: bytes) -> list[tuple[int, str, int]]` (stub, library, number); `number_of(name) -> int`;
`problems(table, imports) -> list[str]`.

Columns: stub, library, number, Sony's name, proof (`sha1` or where it comes from), area, result (`void s32 u32 u64 float`), arguments (`s32 file, u64 offset`), C++ name.
The C++ name: without `__`, `sce`, and then `Kernel` or `Io`, in snake_case (`sceIoClose` → `close`, `__sceSasSetPitch` → `sas_set_pitch`). By hand where a C
library has it as a macro (`stdin` → `standard_input`, `printf` → `print`) and for the eight without a name (`preacc_049d3ece`).

- [x] Failing tests: `number_of("sceIoClose") == 0x810C4BC3`; a line whose name does not give its number is a problem; one that says `sha1` and is wrong too; an import of the
  program that is not in the table, one that is not in the program, and two with the same C++ name are problems.
- [x] Implement; fill the table from the lists used for the measurements above. The names of the arguments come from the comments of `host/gt_kernel.cpp` where they
  exist and are `a0`, `a1`… where not.
- [x] `tools.signatures` and `tools.call_audit` read it; `config/import_arguments.tsv` deleted. Expected: `tools.signatures --check` clean, `tools.call_audit` the same 3 findings.
- [x] Commit.

### Task 2: the headers

**Produces:** `namespace gt::platform`, and for each function its number and a call:

```cpp
namespace stub { inline constexpr u32 close = 0x08C7A840u; }
// sceIoClose
inline s32 close(Game &game, s32 file) { return signed_of(call_address(game, stub::close, {static_cast<u32>(file)}).v0); }
```

- [x] Failing tests of `header(area, table) -> str`: the one above, word for word; `lseek(Game &game, s32 file, u64 offset, s32 whence)` passes
  `{file, 0u, low, high, whence}` and joins v0 and v1; a `void` one returns nothing; a ninth argument is refused (it goes on the stack: `sceNetAdhocMatchingCreate`, by hand).
- [x] `host/tests/platform_names_test.cpp`, in both forms, with `<cstdio>`, `<fcntl.h>` and `<unistd.h>` included first: each kind of result, `open` with an error is `< 0`.
- [x] Implement `python -m tools.platform_names --headers`; `--check` compares them with the files.
- [x] Commit.

### Task 3: the calls

**Produces:** `rewrite(source: str, table) -> tuple[str, list[str]]`, the new text and what it left with the reason; `python -m tools.platform_names --write`.

- [x] Failing tests, one for each rule:
  - `call_address(game, 0x08C7A840u, {handle});` → `platform::close(game, handle);` and the header of the area is included;
  - `const u32 id = call_address(…).v0;` → `const u32 id = platform::create_sema(…);`; `signed_of(call_address(…).v0)` → `platform::…(…)`; anywhere else the result of
    an `s32` function gets `static_cast<u32>(…)`;
  - arguments that nobody reads go; one with a call inside is left and listed;
  - too few arguments, `.v1` of a function that gives one word, a number that is not a call: left and listed.
- [x] Implement. Run over `src/`; write by hand what it lists (about 40 places; a number that is a value becomes `platform::stub::NAME`).
- [x] `--check` also fails when `src/` has a number between `0x08C7A7F8` and the end of the stubs. Expected: seen failing with one put back, then clean.
- [x] Comments that call a function by its number get the name (`// 0x08C7AE80(id)`), by the same tool.
- [x] Both forms compile (`-fsyntax-only`, whole game), commit.

### Task 4: it does the same

- [x] `tools.same_code` old against new. Every function that is not identical goes through random inputs, both modes. Expected: 0 new differences.
  Result: of 3,815 functions in the files that changed, 3,590 have the same instructions and 225 do not (three more after the error codes got their sign). 220 of the 228 are the
  same by random inputs; two of them (`08ACAE20`, `08B77524`) pass 0 in the register that `sceIoLseek` does not read, and are the same without it. Eight cannot run in the tool
  (`08AEEB08 08AED010 08AEEEF4 08AEEFD4 08AF0B78 08AEFFE0 08B58EE4 08B5908C`: an instruction it does not have) and were read side by side.
- [x] `tools/both_forms.sh` runs with `--trace` and compares the traces. Failing first: a build in which `platform::delay_thread` calls the stub of `delay_thread_cb` has to be told apart.
  Ruling: `lock_lw_mutex` for its `_cb` in its place, because the routes call it a million times and hardly wait with `delay_thread`. Told apart by the order of the calls alone.
- [x] Three routes in both forms, and the trace of the checked form against the one of main: equal, call by call.
  Result: the checked form of before against the plain form of now, so one comparison covers the names and the two forms. Equal: 13,133,480, 10,269,899 and 11,473,202 calls. The first
  time the list was cut at four million calls and only a third was compared; the tool now writes them all and says so when it does not. The checked form of now plays in the verdict.
- [x] Commit.

### Task 5: close

- [x] The spec's results, `docs/agents/decomp-workflow.md` (how to call the system in new code), FINDINGS; the wrong names that this corrects in comments
  (`0x08C7A8B0` is `sceKernelLockLwMutex`, not `sceKernelLockMutex`; `0x08C7B158` is `sceUsbStop`).
- [x] Self-review as a separate pass (no subagents: modo eficiente), pull request with a manual test plan, full verdict.
  The review found that `tools.host_answers`, on main since #1641, still read the table that this branch deletes: a merge without conflicts that did not work.
