# The renderer by name: implementation plan

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:executing-plans. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** the game draws by calling `render::…`, functions with names and types, instead of `func_08B54FB8`; and what those write is the same as today, word for word.

**Architecture:** the game's graphics library (`08B52000`–`08B5A900`) stays as the first backend, `PspLists`: it writes the lists of commands of the PSP's chip. In front of it goes
`include/gt/render/`, one inline function for each function of the library that the game calls. Its state becomes one struct with named fields, and its command numbers an enum.

**Tech stack:** C++20, Python (`tools/`), ctest, pytest.

**Spec:** [the platform layer](../specs/2026-12-28-platform-layer-design.md), step 2. Approved by the user on 2026-12-28.

**Status:** approved by the user on 2026-12-29. The code starts when the two halves of step 1 are on main (they change the same callers).

## What was measured (2026-12-29)

Who calls whom is read from the program itself (its jumps); the rest, from `src/`.

| | |
| --- | --- |
| Functions of the library | 389, all decompiled |
| Called by the rest of the game | 174, from 962 places in 188 functions |
| Only called from inside | 111, and 17 more only through tables, among them the writers of what is pending |
| Reached by nobody | 87 |
| How the 174 names can be proven (a search for patterns; Task 4 reads each one) | 37 write a command, directly or through another; 35 leave it in the state, marked as pending; 102 do neither: sizes, matrices, textures, getters |
| Structs that describe the same state today | 15, plus 140 accesses by number (`kGuState + 0x5C`) at 87 different places |
| Functions outside the library that touch its state, or write commands | none (four build a word that looks like one: colours, flags, and the multiplication of doubles) |

The spec said 166 functions and 857 places: it counted the calls written in the sources, up to `08B5A000`, and missed some. It is corrected there. It also gave `08B550A8` as called by the
game; only the library calls it.

How the library works, which the names have to show: most functions do not write. They store the value in the state and turn a bit on in `+0x6C`. Before a mesh is drawn, `08B59118`
goes through the bits that are on and calls one writer for each from a table (fog, light, texture, matrices, scissor…).

## Global constraints

- Structured C++, no register names. No guessed names: a function gets one from the command it writes, or from what its code computes, and the evidence is written in the table.
  **One that cannot be proven keeps its address**, and is listed.
- Each call of `render::` stands for one command of the chip or a few. Nothing goes in that the chip cannot do (user, 2026-11-10).
- A function whose instructions do not change skips the comparison with the original. `moved` and `different` go through random inputs (user, 2026-12-27).
- Facts about the chip (command numbers, bits) may come from PPSSPP with file and line; never its code (GPL).
- No game data in git: the logs of lists stay in the build directory.

## Review focus

1. A list that jumps before it sets its base: the log would read another place. It must count those, and the count must be 0 on every route.
2. A list that never ends or leaves the memory: the log stops at a limit and says so; it does not count as equal.
3. A field that two of the 15 structs read with different types (a float and a word at the same place): one type in the struct, `bits()` where the other is needed.
4. A name used twice, or a public function without a line in the table: the tool refuses to write.
5. A mod that hooks a library function by its address: it must still be called when the game goes through `render::`.

---

## Task 1: compare every list, word for word

**Files:** create `host/list_walk.hpp`, `host/list_log.{hpp,cpp}`, `host/tests/list_log_test.cpp`; modify `host/ge_trace.cpp`, `host/gt_kernel.cpp` (`lcs::draw`), `tools/both_forms.sh`.

**Interfaces, produced:**
- `template <class Visit> ListEnd walk_list(const GuestMemory &memory, u32 list, Visit visit)`; `visit(address, word)`; `enum class ListEnd { Finished, TooLong, OutsideMemory }`.
  It follows jumps, calls and returns. `ge_trace.cpp` uses it instead of its own copy.
- `void log_list(const GuestMemory &memory, u32 list, u64 vblank)`: with `GT_LIST_LOG=FILE`, one line for each list: number, vblank, address, how many words, their FNV-1a hash of 64 bits,
  how it ended. With `GT_LIST_WORDS=N` it also writes the words of list N, with their addresses.

- [x] Test first: a list with a jump, a call and a return gives its words in the order the chip reads them; one bit changed in the part that is called changes the hash; an endless list
  ends as `TooLong`; an address outside ends as `OutsideMemory`; a jump without a base is counted.
- [x] See it fail, write it, see it pass in both forms.
- [x] `both_forms.sh` sets `GT_LIST_LOG` and compares the two files; a difference names the first list that differs.
- [x] Sabotage: one bit of one command changed in `src/` (the alpha of the blending). The three routes must say which list differs first.
  *Done with bit 12 of the blending command: list 16, of vblank 33, in the three of them (8,506 of 8,530 lists differ in the race).*
- [x] Three routes, both forms, without the fault: equal. Written down: how many lists and words each route has.
  *Race 8,530 lists and 160,882,184 words; garage 9,467 and 84,257,086; saved game 11,658 and 124,657,776. All of them end at END.*
- [x] Commit.

## Task 2: the commands have names

**Files:** create `include/gt/render/commands.hpp`, `host/tests/render_commands_test.cpp`; modify the library's sources.

**Interfaces, produced:** `enum class Command : u8` with every command that the library writes, each with its evidence in a comment; `constexpr u32 command(Command which, u32 value)`, which
puts the number in the top byte and keeps 24 bits of the value.

- [x] Test first: `command(Command::Blend, 1u) == 0xDF000001u`, and one more for each group (matrix, light, fog, texture, transfer).
- [x] The library's bodies say `command(Command::X, …)`. No number of a command is left in them; a pytest reads the sources and fails if one appears.
- [x] `tools.same_code`: all `same`. What is not goes through random inputs.
  *14 were `different`: the same results in both modes. Two of them could not be compared before the correction of `tools/equiv` in the pull request of the host by name.*
- [x] Commit.

## Task 3: the state is one struct

**Files:** create `include/gt/render/state.hpp`; modify `config/globals.tsv` (the type of `08D6CE00`), the library's sources, `include/gt/game/hot_common.hpp` (its `kGu…` constants go).

**Interfaces, produced:** `struct render::State` (0x12F0 bytes) with `list` (+0x5C), `pending` (+0x6C) and the fields that Task 2's commands explain; `Pending`, one bit for each
writer of the table at `08CE0E54` (an enumeration inside a struct, so that the bits can be joined with `|`); `struct render::Matrices` for the block at `08D6D0E0`.

*Two things were not as written here. `08D6DE70` is not a second block of matrices: it is what the library keeps of the chip's own memory, in blocks of 8 KB (`render::VideoMemory`).
And 34 generated structs described the state, not 15. `render::List`, `Light`, `Matrix`, `OpenList`, `VideoPiece` and `PieceList` came out of it too.*

- [x] The structs become this one. A field gets its name from the command its writer sends. One that nobody explains stays `fXX`.
- [x] No `kGuState + 0x…` is left, checked by the same pytest. *It also refuses the address of anything inside the state.*
- [x] `tools.same_code`, and random inputs for what is not `same`.
  *898 functions: 859 `same`, 12 `moved`, 27 `different`. Of these 39, 38 gave the same results at the first try, in both modes. The other was a real fault of the change:
  `08B571F4` (the dither pattern) wrote its four commands and did not move the end of the list. It is corrected.*
- [x] Commit.
- Tasks 2 and 3 together, on the laptop (`e4d5c1b96` against the commit of Task 1): race 8,530 lists, garage 9,467, saved game 11,658, every one the same as before and the same in
  both forms of the memory, with 13.1, 10.3 and 11.5 million calls to the system.

## Task 4: `render::`

**Files:** create `config/render.tsv` (address, name, result, evidence), `tools/render_names.py`, `tools/tests/test_render_names.py`, and by the tool `include/gt/render/{state,matrix,light,texture,draw,transfer}.hpp`;
modify `config/symbol_addrs.txt`, the 188 callers. The library's sources move to `src/render/psp_lists/`.

**Interfaces, produced:** `render::NAME(Game &game, …)`, inline, with the parameters of the function that it calls, which is called `PspLists_NAME`. This is the place where step 3 puts the second backend.

- [x] The library in its own folder: its 377 functions (the other 12 of its addresses read a stream of characters and are not graphics) in 16 sources of `src/render/psp_lists/`,
  each one a stretch of addresses. `tools.same_code` now knows a function by its address, so it follows one that changes of source or of name (four tests more; a body cannot be put
  inside another of its source, or what comes out would depend on which others are beside it). 377 moved: 372 the same, 5 different (a helper with another namespace, other registers),
  the 5 equal to the original with random inputs in both modes. The 247 that stay in the sources they left: the same.
  Ruling: the struct has the name `state.hpp`, so the headers of the functions are called as the sources (`gt/render/matrices.hpp`, `gt/render/pixels.hpp`…).
- [x] Tool, test first: it refuses a name used twice, a function that the game calls and has no line, a line without evidence, and a name for a function that is not in the library.
  *166 functions are called by the rest of the game. 149 have a name; 17 keep their address with the reason next to it: 14 do nothing, one returns its last argument, and
  `08B52A48` calls itself without end, in the original too (`08B52D24` calls it).*
  Ruling: no `area` column. The area is the source where the function is, and the first line of that source says what it is.
  Ruling: a `result` column. `void` when no caller reads what the function leaves in v0, so that a second backend does not have to give it.
  Ruling: three forms of evidence. `writes COMMAND…` and `numbers: …` are checked by the ctest; `read: …` is what a person read in its code.
- [x] A ctest calls each function with fixed arguments, empties the pending bits and compares the numbers of the commands that come out with the table. **It is the
  evidence of the name**, and it fails if somebody swaps two.
  *`host/tests/render_names_test.cpp`, in both forms of the memory: 60 names by the commands and 27 by the numbers that they leave in a matrix or a point. It found two wrong names
  (`08B52A48`, `08B52D24`) and a parameter with its meaning the other way round (`transposed`). Where two names with the same parameters write the same command, the table gives the
  value too. Seven swaps were tried, one at a time: all of them fail the test (an eighth does not compile). The inverse of a matrix, `08B57F2C`, is one of the last 22 functions; the original's code was run apart to see
  that it is one, and the test puts its own there.*
- [x] The others are read one by one. Named with the reason, or left with their address and listed in the table (62 names).
- [x] The callers use `render::`. `tools.same_code`: all `same`.
  *3,810 functions of the sources that changed: 3,804 `same`, 6 `different`. The 6 differ only in which `render::` function the compiler left as a call; five are equal to the original with
  random inputs, and `08C437F8` differs from it before and after in the same way (its reading position inside the data that it reads, which only a random input can do).*
  Ruling: the numbers that go to `enable`, `disable` and `set_light` keep their value. Names for them are another step.
- [x] A hook put at the address of a library function is still called (test, in both forms).
- [x] Commit.

## Task 5: close

- [x] Race, garage, saved game and the first film: the three forms of comparison (before and after, both forms, sabotage), with every list equal.
- [x] Processor seconds of the race, five runs of each. Nothing is expected to change; it is written down.
- [x] Spec, `docs/agents/decomp-workflow.md`, FINDINGS, `docs/MODS.md` (a mod may call `render::`).
- [ ] Self-review as a separate pass (done). Pull request with a manual test plan and a full verdict (it changes headers, so it installs every function: about 5 hours of machine).

## Not in this plan

- Drawing without lists (step 3 of the spec): its own plan. It will not be faster until then.
- Names for the 215 functions of the library that the game does not call: they get commands and fields by name; the writers of what is pending are named after their bit; the others keep their address.
- The renderer in `host/`.
