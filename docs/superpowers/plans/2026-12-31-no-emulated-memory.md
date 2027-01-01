# The Played Game Without `GuestMemory` — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (one session, no subagents). Steps use checkbox (`- [ ]`) syntax.

**Goal:** the program that is played does not contain PSPRecomp's `GuestMemory`: the host reads and writes the game's memory through the game's own pointers.

**Architecture:** one name, `gt::Memory`, for what the host and the few untyped accesses use. In the comparison build it *is* `psprecomp::GuestMemory`; in the
played build it is a class of ours over the real addresses (`gt/game_memory.hpp` has the accesses already: `PlainAccess`). The sources are the same for both.
The host's 42 files change type names, not logic. `Runtime` is the owner of the memory today, so the played build also gets its own small one.

**Spec:** `docs/superpowers/specs/2026-12-28-native-memory-design.md`, part 5 (approved 2026-12-28).

## Global Constraints

- The comparison build does not change: same instructions of every function (`tools.same_code`), same gate.
- The played build is `-DGT_PLAIN_MEMORY=ON -DGT_RECOMPILED=OFF`. The form with a base (`GT_POINTER_BASE`) keeps working.
- An address without memory is still an error with its address, never a silent read: `contains()` stays in the played build.
- No game data in git. Pictures, saves and the list of system calls of every route are the same as before each task.

## Review Focus

- A file that ends outside the game's memory: `copy_in` must refuse the whole of it, not write the first part.
- An address of video memory in its other views (`0x04200000`, `0x44000000`): the same bytes.
- `--memory 64`: `contains()` must follow the amount given at start.
- A mod that asks for memory of its own (`memory_take`): inside `contains()`.
- An address near the end plus a length that wraps around 32 bits: false, not true.

### Task 1: `gt::Memory`

**Files:** create `include/gt/memory_access.hpp`, `host/tests/memory_access_test.cpp`; modify `include/gt/game_memory.hpp`, `CMakeLists.txt`.

**Produces:** `gt::PlacedMemory` (task 2 gives it the name `gt::Memory` in the played build) with `load8/16/32`, `store8/16/32`, `contains(u32, size_t = 1)`, `raw_pointer(u32, size_t)`, `copy_in(u32, span<const u8>)`,
`copy_out(u32, span<u8>)`, `zero(u32, size_t)`, `read_c_string(u32, size_t = 256)`, `bytes()`, `vram_bytes()`, `size()`, `give(u32, span<u8>)`: the 14 operations
the host uses, with the names and errors of `GuestMemory`.

- [x] A test that runs the same cases on both classes (each operation; the five cases of *Review Focus*) and compares answers and errors. It fails: no class.
- [x] The class. The test passes in both forms.

### Task 2: the host and the untyped accesses say `gt::Memory`

**Files:** `include/gt/guest.hpp`, `include/gt/memory.hpp`, `host/{game_state,mesh_blob,gt_ge_exec,texture_dump,texture_extract,utility_dialog,list_log,import_lists,draw/direct}.*`, their tests.

- [x] Replace the type's name. In the comparison build it is an alias. `tools.same_code` over the sources that this branch changes: 28,039 functions, all *same*. The others were not run through it.
- [x] `grep -rn GuestMemory include host src` gives only `memory_access.hpp`, `game_memory.hpp` and `diff_harness.cpp`.

### Task 3: the played build's own runtime

**Changed on the way:** the plan said a `gt::Runtime` that 96 files would have to name. There is a shorter way: `host/own/psprecomp/runtime.hpp` and `guest_memory.hpp`
have the recompiler's names and come first in the played build (`gt_own_core`, `GT_OWN_RUNTIME`), so the host and the drawing library are written once and no patch is needed.

**Files:** `host/own/psprecomp/{guest_memory,runtime}.hpp`, `host/own/runtime.cpp`, `host/tests/runtime_test.cpp`, `CMakeLists.txt`.

- [x] Count first what is used: 20 members of the runtime and 6 functions about threads and the clock. What counted the depth of generated calls does nothing here.
- [x] One test, built with each of the two runtimes: the same expectations.
- [x] The played build links without `guest_memory.cpp` and `runtime.cpp` of the library.

### Task 4: checks

- [x] `nm -C` of the played program has no `psprecomp::GuestMemory`. Seen failing first, with the program from before.
- [x] `tools/both_forms.sh` over the 22 routes, the program from before against the new one: the same.
- [x] A fault on purpose (`copy_in` one byte short) is seen by a route.
- [x] The speed of the race route, four runs in turns, before and after: written in the spec's results.
- [x] `docs/COMPILAR.md`, ROADMAP (phase 4b: 5 of 5), FINDINGS if something cost time. One pull request, the full verdict.
