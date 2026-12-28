# Native memory, part 2: the stack

**Goal:** in the form that is played, a function's local variables are variables of C++, in the stack of the program.

**Spec:** [native memory](../specs/2026-12-28-native-memory-design.md), approved by the user on 2026-12-28, with the whole-game comparison without the stacks.

**Measured (2026-12-28, main at 9de18f030):** 16,911 functions make room in the stack (`Frame`), 7,603 use it. Of about 38,000 uses, 96 % are at an offset
that is written as a number. 104 older ones use `GuestFrame`, 34 a frame of variable size. The stack pointer itself is read in five places outside a frame.

## Decisions

- **The room keeps its layout.** `GT_FRAME(0x20u)` is, in the plain form, an array of 0x20 bytes in the function, and each variable is a name for a place in
  it. The compiler removes what nobody uses. Separate variables would be shorter to write, but the game's structs are known by their lowest size, and one
  that is really longer would write over another variable; here it writes where the original writes. With a type that is certain it can become separate later.
- **The stacks of the threads are at 0x00100000-0x04000000**, before the video memory. The graphics chip's commands have 28 bits of address, so a
  vertex list in the stack is still reachable. (They were first at 0x0C000000: the game's `memset` takes an address with bit 26 for video memory and does not
  clear its blocks of 64 bytes.) 63 stacks of 1 MB; the host's `GuestMemory` gets that range as one more region, so the 22 functions
  still recompiled and the host read a variable of a decompiled one.
- **A function that takes arguments from the stack** still gets them in the emulated one: whoever calls it keeps `Frame`.

## Constraints

- In the checked form nothing changes: same addresses, same comparison.
- What a function leaves in its dead stack for another one is a behaviour the plain form loses. Each case that shows is written down.

## Tasks

### 1. The stacks of the threads
- [x] `GuestMemory::give(address, span)`: one more region. Test: load, store, copy and `raw_pointer` there; outside it, the same error as today.
- [x] `GameWindow::stacks()`: the range, reserved; `host/fiber.cpp` takes its stacks from it in the plain form, with their guard page. Test: the address of a
      variable of a function on a fiber is in the range, and `GuestMemory` reads it. Running out is a message.

### 2. The frame
- [x] `GT_FRAME(bytes)` in `include/gt/locals.hpp`: checked, today's `Frame`; plain, the array. Same `at()`. Test in both forms: a callee writes through the
      address, nested calls and a thread switch keep it, the emulated stack pointer does not move in the plain form.
- [x] `-DGT_FRAME_PATTERN=ON`, a build option of both forms that fills each frame at its start with the byte of the environment: a variable read before it is
  written has the same value in both, and two bytes show who reads one.

### 3. The conversion (`tools/native_frames.py`)
- [x] Rewrites `Frame frame(game, N);`, leaves the ones that a callee reads beyond its own frame, prints each one it leaves and why. Tests first.
- [x] In the checked form every converted function compiles to the same instructions (`tools.same_code`).

### 4. The names
- [x] `GT_LOCAL(Type, name, offset)`: the variable, `&name` its address. Type from what is stored and read at the offset and from the parameter that gets it.
- [x] `tools/native_locals.py` writes them; what it cannot decide stays `frame.at(offset)` and is listed.

### 5. The comparison
- [x] `tools/both_forms.sh` without the stacks: in the dumps a word that points to a stack equals any word that points to one. A sabotage of its own: a changed
      word outside the stacks is told apart, and a run with two frame patterns is equal to itself.
- [x] Three routes, both patterns.

### 6. Pull request
- [x] Results in the spec, FINDINGS, the workflow document; full verdict.
