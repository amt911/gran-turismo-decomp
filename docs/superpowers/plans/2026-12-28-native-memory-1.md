# Native memory, part 1: the memory at its real place

**Goal:** an address of the game is a real address of the program, with nothing to translate, in the form that is played.

**Spec:** [native memory](../specs/2026-12-28-native-memory-design.md), approved by the user on 2026-12-28 with a yes to its two questions.

**Read before writing this:**

- `GuestMemory` owns its 32 MB and its 2 MB of video memory in two vectors. Only `gt_native` and `gt_play` need them at a fixed place; the unit tests make
  many of them in one process, so owning stays possible.
- The plain form of `include/gt/memory.hpp` tests a range and adds a base on every pointer followed, and has a special space for the addresses without
  memory. With the PSP's whole 4 GB of addresses reserved, neither is needed: such an address simply has nothing there.
- The access without a type (`word(game, address)`, about 43,000 places) still goes through `GuestMemory`, also in the plain form.

**One design for every system.** The program works in a *window*: 4 GB of addresses where each game address `a` is at `window + a`. On Linux the window
starts at 0, so the pointer is the address itself. Where the low addresses cannot be had, `GT_POINTER_BASE` puts the window anywhere. Same code, same tests.

## Constraints

- The source of the game does not change in this part.
- The checked form behaves as today, down to the error of a wrong access: it is what the gate runs.
- A taken address is a message that says which, never a crash or a silent other place.
- Tests first; heavy builds on the helper machines.

## Tasks

### 1. The window (`host/game_window.hpp`, `host/game_window.cpp`)
- [x] `GameWindow(u32 ram_bytes)`: main memory at `0x08000000`, video memory at `0x04000000` with its three repeats, and the views that the PSP has of both
      with `0x40000000` and `0x80000000` added. `ram()`, `video()`, `base()`. It gives everything back when it is destroyed.
- [x] Tests: what is written through one view is read through the others; an address outside faults; a second window at the same place is refused with a message.

### 2. `GuestMemory` over memory that somebody else gives (patch `0075`)
- [x] `GuestMemory(std::span<std::uint8_t> ram, std::span<std::uint8_t> video)` and the same for `Runtime`; without them it owns its memory, as today.
- [x] Test: a store through `GuestMemory` is read through a pointer to the same address, and the other way round, in both memories.

### 3. The pointer (`include/gt/memory.hpp`)
- [x] In the plain form `Ptr<T>` follows `window + address`; the range, the search elsewhere and the space of nothing go away.
- [x] `GT_POINTER_BASE`: the window has a base. The unit tests of the typed memory run in three forms: checked, plain, and plain with a base.
- [x] `-fno-delete-null-pointer-checks` in the plain form: a field of a null pointer is an address that the game does compute.

### 4. The access without a type
- [x] `word`, `put`, `float_at`, `put_float`, `u8_at`… go straight to the memory in the plain form. Tests in the three forms.

### 5. The game
- [x] In the plain form `gt_native` and `gt_play` make the window before anything else and give it to the runtime. The checked form keeps its own memory:
  the comparison runs copies of the process (`fork`) and watches the writes with page protection, and copies of a process would share the window. So the
  plain form is for playing and refuses `--decomp diff`.
- [x] Both forms boot to the reference state.

### 6. Comparison
- [x] `tools/both_forms.sh` on the three routes: equal. Sabotage: a view that is not the same memory must be told apart (by the unit test: no code of the game uses those views, so no route can).
- [x] CPU time of the race route: plain form before, now, and with a base, three runs of each in turns.
- [x] Whether an Android app and a Windows program get the low addresses, or an honest "not tried".

### 7. Pull request
- [x] Results in the spec, FINDINGS, `docs/COMPILAR.md`; full verdict.
