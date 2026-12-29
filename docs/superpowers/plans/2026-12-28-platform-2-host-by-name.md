# The host answers by name: implementation plan

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:executing-plans. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** the host's answers to the 329 system functions are C++ functions with names and types, and none of them is missing.

**Architecture:** `config/platform.tsv` (from [the first half](2026-12-28-platform-1-system-by-name.md)) already has the name, the arguments and the result of each function. From it the
tool writes what the host has to implement (`gt::host::close(s32 file) -> s32`) and the adapters that take the arguments out of the registers. The 249 lambdas of today become those
functions, one area at a time. In the form for playing the game calls them directly.

**Tech stack:** C++20, `tools/platform_names.py`, ctest, pytest.

**Spec:** `docs/superpowers/specs/2026-12-28-platform-layer-design.md`, step 1 ("the host implements those functions directly").

Status: **approved by the user on 2026-12-28, with yes to both questions below.** Task 1 has its own pull request (#1641); tasks 2 to 5 share another, after the
first half (#1643). **All done on 2026-12-29**; the results are in the spec.

## What was measured (2026-12-28)

*(Corrected on 2026-12-29: the first version said 122 missing. It searched in `host/` alone; 21 answers of the synthesizer, `sceSasCore`, are in lcs-recomp's `lcs_sas.cpp`.)*

| Area | Answered | Lines | Missing |
| --- | --- | --- | --- |
| Threads, locks, interrupts | 47 | 776 | 1 |
| Films | 39 | 545 | 0 |
| Files and disc | 19 | 384 | 9 |
| Sound | 48 | 329 here, 21 answers more in lcs-recomp | 17 |
| Fonts | 10 | 141 | 1 |
| Screen and the graphics chip's queue | 11 | 114 | 0 |
| Dialogs, saved games | 8 | 101 | 9 |
| Memory, clock, modules, buttons, the console itself | 43 | 296 | 19 |
| Network | 3 | 11 | 45 |
| **Total** | **228** | **2,697** | **101** |

- 42 more answers (354 lines) are for functions that this game does not import: they came with the host of another game.
- **A function without an answer stops the program** ("Missing HLE import"). The design says that the multiplayer answers "there is no network, as today": it does not answer. Nobody noticed
  because the Ad Hoc menu asks first for the wireless switch, we say it is off, and the game shows its notice and goes no further (played on 2026-12-28: 14 questions about the switch, no
  other function of the network). Whether play can reach the other 56 is not known.
- At most 33 of the answers can give the turn to another thread: 23 of the threads' and 10 of other areas (reading a file, sound that waits, waiting for the screen, reading the buttons).
  6 give back 64 bits.
- A route makes 10 to 13 million calls to the system. In the garage 96 % of the first four million are the light locks and switching the interrupts off and on.

## Global constraints

- The comparison with the original does not change: the checked form keeps calling by number, because the import gate of `host/diff_harness.cpp` sits on the numbers.
- An answer keeps its value, its order of effects and the time that it adds to the clock. Fixing one is a separate commit, with its evidence.
- The 22 functions that are not decompiled call by number until they are.
- Threads keep taking turns in the PSP's order (the user, 2026-12-28).

## Review focus

- A path of the game with a place in the file beyond 2 GB, or a negative one: `lseek` takes one `s64`, and its padding register is not an argument.
- An answer that writes to memory through an address of 0: today some check it and some do not. Each keeps what it does.
- A function called from a mod, outside any thread of the game.
- A name in the table and an answer with other types: it has to fail when it is built, not when it runs.
- The program ends while an answer waits.

## Task 1: none is missing

**Files:** create `tools/host_answers.py`, `tools/tests/test_host_answers.py`, `host/absent_answers.cpp`, `host/saves_folder.cpp`; modify `host/gt_kernel.cpp`, `docs/FACTS.md`.

- [x] Test first: `test_an_import_without_an_answer_is_said` gives the tool a host source without `sceIoRename` and expects
  `08C7A838 sceIoRename: the host does not answer it`. On the tree of today it lists 101. (A tool of its own, because `tools/platform_names.py` is in the first half.)
- [x] `mkdir`, `rename`, `remove`, `rmdir` for real, inside the folder of the saved games only. ctest: a file is renamed; a path that leaves the folder
  gives an error and touches nothing.
- [x] The network's 45, USB and the network dialog: the error that Sony's library gives when it was not started, from PPSSPP's source, with file and line next to each.
- [x] MP3, the rest of the sound and the dialogs: from the same source, each with its evidence. What cannot be answered well prints its name once and gives an error; it does not stop the program.
- [x] Three routes, before against now: equal (they reach none of them).

## Task 2: the interface, with the files as the pilot

**Files:** create `host/platform/answers.hpp` (generated), `host/platform/by_number.cpp` (generated), `host/platform/files.cpp`; modify `tools/platform_names.py`, `host/gt_kernel.cpp`, `CMakeLists.txt`.

**Produces:** `namespace gt::host { s32 close(s32 file); s64 lseek(s32 file, s64 offset, s32 whence); … }`, and `void register_by_number(psprecomp::Runtime &)`.

- [x] Test first: `test_the_adapter_takes_the_arguments_from_their_registers`, for `close`, `lseek` (a0, then a2 and a3, result in v0 and v1) and `devctl` (six arguments).
- [x] The 28 functions of the files move out of `gt_kernel.cpp` with no register in them. ctest calls them as a person would: open, write, go to a place, read, close.
- [x] `read` gives the turn to another thread after its work: the work is `host::read`, and the turn stays in an adapter written by hand. The same for the other nine outside the threads.
- [x] Three routes with every call to the system: equal. A fault on purpose (`lseek` adds one byte) has to be told apart.
  *(As done: the routes ran once, with all the areas together, and the fault was one voice step in the synthesizer, not `lseek`: every run reached its end and only the sound and its memory differed.)*

## Task 3: the other areas

- [x] One commit for each: films, sound, fonts, screen, dialogs, memory, clock, modules, controls, the console itself, network. The three routes after each one, on the laptop.
  *(As done: one run of four routes for all of them, race, garage, saved game and the first film. Had one differed, its commit would have been looked for by halves.)*
- [x] Threads: the 24 answers that never give the turn. **The other 23 stay as they are**, in `host/platform/threads.cpp`: they save the registers of the thread, and that goes away
  in step 5.
  *(As done: they are 24, and they stay in `gt_kernel.cpp`: they need its scheduler.)*
- [x] The 42 answers for functions that the game does not import go away. Three routes and a build of the 22 functions: equal.

## Task 4: the direct call

- [x] In the form for playing `platform::close` calls `host::close` and then does what follows every call: the list of calls, the time, and the turn of other threads. Test first: a thread
  that is ready runs after a call that does not wait, as today.
- [x] Three routes, both forms: equal, call by call. Measured: seconds of processor on the race, five runs each. Expected: little (about 13 million calls); it is written down whatever it is.

## Task 5: close

- [x] Results in the spec, `docs/agents/decomp-workflow.md`, FINDINGS. Self-review as a separate pass. Pull request with a manual test plan, full verdict.

## What a person sees at the end

- `host/platform/files.cpp` reads as a small library of files, not as registers.
- A menu that asks for something we do not have gives the game's own error and not the end of the program.
- `gt_kernel.cpp` goes from 6,081 lines to the threads and the clock.

## Questions for the user (both answered yes, 2026-12-28)

1. Task 1 is the one that can be noticed while playing. Is it done first, with its own pull request? (Recommended: yes.)
2. The 23 answers of the threads that give the turn to another one stay for step 5 (threads). Agreed? (Recommended: yes; moving them twice is work done twice.)
