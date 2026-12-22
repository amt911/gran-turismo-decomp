# Terminal stop for functions that never return — Implementation Plan

> **For agentic workers:** executed natively (one session, low-token mode). Steps use checkbox (`- [ ]`) syntax.

**Goal:** the synthetic gate compares functions whose run ends in a routine that does not come back, and the function list stops
counting what is not a function.

**Architecture:** a hook on each address of `config/terminal_routines.txt`, installed in synthetic mode after the decompiled functions,
ends a case's run as `UnwindReached` does. What it captured is compared by a pure helper. A committed correction list feeds
`tools.progress`.

**Tech Stack:** C++20 (host), CTest, Python 3 + pytest.

**Spec:** `docs/superpowers/specs/2026-12-22-last-functions-design.md` (approved by the user on 2026-12-22 with its six recommendations;
the file is on `main` once PR #1595 is).

## Global Constraints

- Outside a synthetic case nothing changes: play, routes and `--decomp on` run the original routine.
- Compared at the stop: the routine's address, a0-a3, t0-t3, sp, s0-s7, fp, and RAM as in any case (the 64 KiB below the entry sp stay
  excluded). Nothing else is ignored to make a function pass.
- One run at a terminal routine and the other returning, throwing or at another routine is a mismatch.
- Counted in the weaker tier, next to the throw evidence.
- The compared counts of the other functions must not fall.

## What the asm changed after the spec

1. **`08C7A8B8` is `sceKernelExitGame`** (LoadExecForUser 0x05572A5F), not the sleep import the spec took it for: `08AD093C` ends the
   game in a loop. It is terminal at its first entry.
2. **`_exit` is not on the list, its imports are.** `08B77654` ends in `sceKernelExitThread` or `sceKernelStopUnloadSelfModuleWithStatus`
   and has an epilogue after them. Stopping at the imports compares `_exit`'s own work too, and hides nothing.
3. **No bound for group B.** `08B52A48` (calls itself for ever) is on the list itself: a case ends at its first call. The entry of the
   function under test is not a stop. `08BB1534` (`j` to itself) never leaves its unit in the recompiled code, and `08B35530` is the
   `break` itself: both stay with the spec's fallback, accepted by reading (8 bytes each of meaning, one possible reading).
4. **Two boundaries, not one.** `08B17104` ends at `0x08B17118` (the `lui` there belongs to the destructor; the spec said `0x08B1711C`),
   and `08B645CC` ends at `0x08B645E4`, where `set_terminate` starts.

## Review Focus

- A listed routine that is itself decompiled and nested in the case: the hook must win over its decompiled body in both runs.
- The function under test is itself on the list: its own entry must not end the case at once.
- A decompiled body that catches everything (`catch (const std::exception &)`) around a call: the stop is not a `std::exception`.
- Imports recorded before the stop and not replayed by the decompiled run: a mismatch, as for a throw.
- A malformed or missing list: the gate says so and runs without the stop, never with half a list.

---

### Task 1: the pure part — list and comparison

**Files:** create `host/terminal_stop.hpp`, `host/terminal_stop.cpp`, `host/tests/terminal_stop_test.cpp`; modify `CMakeLists.txt` (as
`unwind_input`).

**Interfaces — produces:**

```cpp
struct TerminalRoutine { std::uint32_t address{}; std::string name; };
std::vector<TerminalRoutine> parse_terminal_routines(std::string_view text);   // throws std::runtime_error with the line number
struct TerminalInput { std::uint32_t address{}; std::array<std::uint32_t, 32> gpr{}; };
std::optional<std::string> terminal_difference(const TerminalInput &original, const TerminalInput &decompiled);
```

- [ ] Tests: a comment and a blank line are skipped; `08B77654<TAB>_exit<TAB>evidence` parses; a missing field, a bad address and
      a repeated address each throw naming the line; equal inputs give no difference; a different address, a0, t3, sp, s0 or fp
      each give a text naming the register; v0, v1, t4 and ra are not compared.
- [ ] See them fail, implement, see them pass (`ctest -R terminal_stop`), commit.

### Task 2: the harness

**Files:** modify `host/diff_harness.cpp`; create `config/terminal_routines.txt`.

- [ ] `struct TerminalReached { TerminalInput input; }`, a hook over each address, the same check in the dispatch loop
      (`run_to_sentinel` calls gates and decompiled functions without the table), and `install_terminal_stops(runtime)` called after the decompiled functions are registered. `GT_SYNTH_TERMINAL=off` turns it off.
- [ ] The two `catch` sites next to `UnwindReached`, the difference next to `unwind_difference`, and the report line
      `[decomp]   terminal stop: N cases (equal E)`.
- [ ] The list: the three imports, `longjmp` 08B7B34C, `break` 08B35530, 08B52A48, each with its evidence.
- [ ] Build; the dealer scene over every function before and after: no function's compared count falls. New mismatches are read.

### Task 3: the gate's report

**Files:** modify `tools/decomp_gate.py`, `tools/tests/test_decomp_gate.py`.

- [ ] Tests: `terminal stop: 3 cases (equal 3)` fills `terminal_cases` / `terminal_equal`; `terminal_only` is true only when every equal case
      ended there; the tier line is printed. A function whose equal cases are part throw, part terminal counts as weaker too.
- [ ] Implement as `unwound_*`, commit.

### Task 4: the function list

**Files:** create `config/function_list_fixes.txt`; modify `tools/progress.py`, `tools/progress_map.py`, `tools/tests/test_progress.py`.

- [ ] Format `ADDRESS<TAB>size N|not a function<TAB>evidence` (runtime addresses). `load_functions(path, fixes)` applies it; a fix that
      changes nothing is an error (a stale line).
- [ ] Lines: `08B84938` not a function; `08B17104` size 20 and `08B17118` size 96; `08B645CC` size 24 and `08B645E4` size 16.
- [ ] README counts, commit.

### Task 5: the functions

**Files:** create `src/game/unsorted/terminal_1.cpp`, `config/synth_corpus/<ADDR>.txt` for those that need inputs.

- [ ] `08B6459C`, `08B645B4`, `08B645CC`, `08B645E4`, `08B77B04`, `08B77D5C`, `08B35530`, `08AD093C`, `08B17104`, `08B17118`, `08B52A48`, `08BB1534`.
- [ ] Synthetic gate over the 11 scenes, sabotage on each, one body with a wrong argument to a terminal routine (must mismatch), `frame_audit`,
      `call_audit`, boot check.
- [ ] README: what is left and why (groups C to G), ROADMAP, FINDINGS, decomp workflow § Throwing functions. PR.
