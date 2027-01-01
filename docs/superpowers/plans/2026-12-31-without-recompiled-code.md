# The program without recompiled code: plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task.

**Goal:** a build of the game that contains none of the code that the recompiler generates, and that plays the routes like the build that does.

**Architecture:** the generated library gives the played game one symbol, `psprecomp::register_generated_functions`. An option of CMake leaves the
library out and puts a small file of ours in its place, which registers the import stubs and leaves room for our functions. The comparison build
does not change: it needs the original.

**Specs:** `docs/superpowers/specs/2026-12-31-last-22-design.md` (part 3) and `docs/superpowers/specs/2026-12-28-native-memory-design.md` (part 5).

## Global constraints

- The build that compares (`--decomp diff`, the gate) keeps the recompiled code and is not touched.
- With the option on, `--decomp off` and `--decomp diff` are refused with a message: there is nothing to run or to compare with.
- A function that nobody wrote stops the run and says its address and who called it. It never goes on.

## Review focus

- A call through a pointer to an address that is not a function: the same stop as in the other build, not a crash.
- An import called through a pointer (a stub's address in a table): it answers like a call by name.
- A mod that hooks an address: it finds our function, not an empty place.
- The first start of a released build with the player's EBOOT: nothing is generated or compiled.

### Task 1: the 42 functions that the list did not have

- [x] `tools/function_list.py` finds them: 36,051 functions in all.
- [x] Written, with names, signatures and types. Compared with the original on random inputs; `08BB88FC`, `08BF9F3C` and `08B35ED0`, which that tool
  cannot run, by synthetic cases.
- [x] Six of them were never generated (nothing in the original points at them): `config/extra_seeds.txt`.

### Task 2: the option

**Files:** `CMakeLists.txt`, `host/own_functions.cpp`, `host/own_functions.hpp`, `host/main.cpp`, `host/diff_harness.cpp`, `host/tests/own_functions_test.cpp`

**Interfaces:** `void gt::register_own_functions(psprecomp::Runtime &, std::span<const psprecomp::ImportStub>)`: our functions and the imports of the ELF.

- [x] Test: a registered address runs our function; an import's address answers and returns to `ra`; an address with nothing stops the run with both addresses.
- [x] `GT_RECOMPILED` (default ON). OFF: no `gt_generated`, `GT_WITHOUT_RECOMPILED` defined, `gt_native` and `gt_play` linked with the file of ours.
- [x] `--decomp off` and `diff` refused there. Test of both messages.
- [x] The boot, the garage, a race and the saved game reach the same screens as the other build. Memory, pictures and saves are compared with `tools/both_forms.sh`.
- [x] Fault on purpose: one function taken out of its file: the run stops and names it. `08A5176C` (`render_glyphs`): "no function at 0x08A5176C", exit 3.

### Task 3: every route

- [x] All the routes with both builds: the same pictures, saves and order of files (22 routes; one copy of the memory differed once, by a fault of the copy: FINDINGS). What stops, is a function that is missing: written and compared.
- [x] The start of a released build does not recompile (it checks the ISO and decrypts the executable: `2027-01-01-game-from-the-iso.md`). `docs/COMPILAR.md`, README, ROADMAP.

### Task 4: no `GuestMemory` in the played game

- [ ] The host's files take pointers. Its own plan, `2026-12-31-no-emulated-memory.md`: the comparison build still needs the emulated memory, and both must share the sources.
