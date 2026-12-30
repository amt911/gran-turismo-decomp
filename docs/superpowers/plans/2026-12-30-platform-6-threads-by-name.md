# Threads by name (step 5 of the platform layer) Implementation Plan

**Goal:** a thread of the game that waits is a C++ function that has not returned yet: `host::wait_semaphore(semaphore, 1)`. No registers are kept for who waits, and nothing comes back "to an address".

**Architecture:** today who waits is a copy of the PSP's registers (`ThreadContinuation::context`), and giving the turn is to put another copy in the runtime. Decompiled code has its variables in C++, so
each of its calls runs on a stack of its own (`host/fiber.cpp`), found again by a private return address. From now on **each thread of the game has one C++ stack, from its start to its end**, and giving the
turn is to change stacks (`host/platform/turns.cpp`). The registers of a thread are in the frame of who uses them, on that stack, and nobody copies them. What the console calls in the game (the handler
of the vblank, the callback of the drawing, the packets of a film) is a normal call from C++, so the four kinds of `AsyncReturnFrame` go away. Threads still take turns, one at a time, in the same order.

**Spec:** `docs/superpowers/specs/2026-12-28-platform-layer-design.md` (step 5; approved 2026-12-28: they keep taking turns)

## Global Constraints

- The same thread at the same virtual time: the log of turns (`GT_SCHED_LOG`) of a route is the same line by line, but for the address.
- In a case of the harness an answer that would wait still breaks the case (`break_kernel_isolation`), at the same points: the gate is not weaker in anything.
- The recompiled code calls the same answers by number; an answer is written once.
- Only one thread runs at a time: no locks, no threads of the system.

## Review Focus

- A thread deleted by another one while it waits: its stack is free, and nobody goes back to it.
- A thread that ends or deletes itself: its stack is in use until the turn is given.
- The game stops (limit of time, an error) while threads wait: all ends, from the stack of who runs, and the error is said once.
- A handler of the vblank that asks for something that waits.
- A stack that overflows: it faults on its guard page, and does not write over another one.

## Files

- Create `host/platform/turns.hpp`, `turns.cpp`: the stacks and the turn. `host/tests/turns_test.cpp`.
- Modify `host/platform/threads.hpp`, `threads.cpp`: the records without registers, and the 24 answers that give the turn. `clock.cpp`, `channels.cpp`, `films.cpp`, `screen.cpp`: the other 10, each one with
  its subject. `host/gt_kernel.cpp` keeps the drawing thread and the measures.
- Modify `host/guest_call.cpp`, `direct_call.cpp`, `diff_harness.cpp`: no stack for each call. Delete `host/fiber.*` at the end.
- `tools/host_names.py`: `WAITS` is empty. `tools/turns_compare.py`: two logs of turns.

## Tasks

- [ ] 1. `tools/turns_compare.py` with its tests: two logs of `GT_SCHED_LOG`, equal but for the address, or the first line that is not. Before anything changes: the logs, the sound and the memory of six routes
  (boot, garage, race, saved game, film, dealer) with the build of `main`, kept outside the repo.
- [ ] 2. `turns.hpp`: `void start(s32 thread, std::function<void()> body)`, `void switch_to(s32 thread)`, `void ended(s32 thread)`, `void stacks_from(std::span<std::uint8_t>)`, `std::size_t in_use()`. Tests: two threads
  that take turns keep their variables; one deleted while it waits; one that ends itself; an exception does not leave its stack; the depth of a stack, and its overflow in a child process.
- [ ] 3. The scheduler without registers: `ready(thread, answer)`, `wait(reason) -> u32` (gives the turn and comes back with the answer that whoever woke it left), `give_turn_if_higher(reason)`. The 34 answers are C++
  functions with arguments and a result, in the file of their subject; those of the game's own handlers use `call_game(function, {…})`. Tests by name, in the ones there are (`platform_names_test.cpp`), for
  each one: it waits, it is woken, the time runs out, it is deleted meanwhile.
- [ ] 4. The threads run from their own loop (`run_thread`: the function at `pc` until the thread returns), the first one too. `call_guest`, a direct call and the harness lose their return addresses and their suspensions.
  `fiber.*` is deleted.
- [ ] 5. Against the logs of task 1: turns, sound, memory and files the same; `both_forms.sh`; the time of a race. Sabotage: `ready` that puts a thread one place further back changes the log.
- [ ] 6. FACTS, ROADMAP, README, the design's table; a verdict with every function; the PR.
