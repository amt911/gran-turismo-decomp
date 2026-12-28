# Typed memory: structs instead of addresses

Status: **approved by the user on 2026-12-27**, with a yes to the three questions below. Stage 3 of [no emulation](2026-10-19-no-emulation-design.md),
called 4b in the status reports. That spec, already approved, asks for a plan per stage; the pilot's plan is
[here](../plans/2026-12-27-typed-memory-pilot.md). 

## Intent and why

A decompiled function still reaches the game's objects by address:

```cpp
const float speed = float_at(game, self + 0x144u);
put_float(game, self + 0x118u, scaled);
```

After this stage it reaches them by field:

```cpp
const float speed = engine->f144;      // engine->speed once there is evidence for the name
engine->f118 = scaled;
```

- A person can read and change it. A mod gets `car->speed`, not `0x144`.
- The compiler knows what every pointer points to, so names and types (phase 5) are written once per field, not once per use.
- It is what has to happen before the emulated memory can go: while the code computes addresses, objects cannot live anywhere else.

## What was measured (2026-12-27, throwaway scripts, nothing kept)

**How the code uses memory:** 135,451 accesses in the 32,171 functions that the script could read.

| Kind of access | Share |
| --- | --- |
| a pointer plus a fixed offset: a field | 74.6 % |
| the function's own stack | 16.8 % |
| a field reached through another field | 2.1 % |
| an array element or a computed offset | 3.4 % |
| a global at a fixed address | 1.4 % |
| anything else | 1.7 % |

**The structs can be computed.** A script followed every pointer from function to function (4a gave the functions real parameters, so this is possible
now) and joined what must be the same object. The whole game takes about 4 seconds:

- 53,237 fields; 98 % of them are always used with one width and kind.
- 1,145 method tables, so at least that many classes with virtual functions; 3,091 of their 3,255 methods are in one table only, which says whose they are.
- 495 parameters take any object (freeing memory, counting references, script values). They join unrelated classes, so they are left out. Even so one
  mixed class keeps 16 % of the accesses, mostly around the script (Adhoc) helpers. It has to be split with more evidence.
- Many classes come out in pieces, because nothing in the code joins two methods that are only reached through a table. The game itself can say it: see
  "Evidence from a running game".

**The rewrite can be checked by the compiler.** 60 files taken at random, their simple accesses rewritten by script and both versions compiled: of 578
functions that changed, 400 (69 %) gave exactly the same instructions, 111 (19 %) the same instructions with some blocks in another place, and 67 (12 %)
something else. A function with the same instructions cannot behave differently, so it needs no other check.

## Approaches

1. **Type everything where it is, then move the memory (recommended).** The structs describe the objects at their PSP layout, in the memory they
   already use. Everything we verify with keeps working until the last function is typed. Then `Ptr<T>` becomes a plain pointer and the objects leave.
   Cost: the emulated memory is still there at the end of the first half.
2. **Move one subsystem at a time to native memory.** The emulated memory shrinks from the first day, but the comparison with the original stops working
   for each subsystem that moves (its objects are no longer at the same place), and every border between moved and unmoved code needs conversions both ways.
   An error would show up in a race, not in a test.
3. **Only names for the offsets** (`self + kSpeed`). Cheap and readable, but the compiler checks nothing and the memory can never go.

The recommended one is the only one where every step can be compared with the original game.

## Design

### Pointers and structs

- `Ptr<T>` is a pointer to a game object: four bytes, as on the PSP. `p->f144` reads or writes the field; it converts to `u32`, so typed and untyped
  code live together and a function can be converted in part.
- One struct per class, with only the fields the code uses. A field without evidence is called by its offset (`f144`); one with
  evidence gets its name, and the evidence goes next to it, as today.
- Fields can be numbers, `Ptr<Other>`, other structs, arrays, and big-endian numbers (`be16`, `be32`, which the race settings use).
- Two forms of the same generated header, one source:
  - *checked*, for the gate and for comparing instructions: each access goes through `GuestMemory`, as `word(game, ...)` does today;
  - *plain*, for the game: an ordinary C++ struct laid over the memory. It does no bounds check per access, so it should also be faster; the pilot measures it.
- A field that does not fit in its struct, or is not aligned, does not compile; in the plain form, neither does code that
  follows a pointer to a struct of another size. Two fields may overlap:
  the game has such objects.

### Where the structs come from

As with the signatures of 4a: a computed table, and one by hand for what the computer cannot know.

- `config/types.tsv`, generated: class, field, offset, kind, and which class each parameter and pointer field is.
- `config/types_by_hand.tsv`: names, joins and splits, each with its reason. A line that says what is computed anyway is an error.
- `include/gt/types/*.hpp`, generated from both.
- They hold offsets and addresses, no game code or data.

### Evidence from a running game

Which class an object is can be read from its first word, the address of its method table. A new option of `gt_native`, off by default, notes for each
function and pointer parameter which tables it saw during the existing routes. (Synthetic cases do not count: the generator chooses their pointers, so what
they pass says nothing about the class.) The result is a table of addresses. It joins the pieces of a class and
splits the mixed one, and it is an independent check: a parameter that the code says is an `Engine` and that was seen as a `Wheel` is an error in the struct.

### The rewrite

A script changes the simple accesses and leaves the rest as they are. It never changes the order of reads and writes. What it leaves is listed with its
reason (arrays with computed offsets, the function's own stack, pointers that change class), and is done by family or by hand afterwards.

### How each function is checked

1. Both versions are compiled in the checked form and their instructions compared. The same: done.
2. Otherwise, random inputs on the old and the new version, and the differential gate against the original as always.
3. The PR's verdict, as always.

### What this stage does not do

- The function's own stack (16.8 % of the accesses) stays as it is, except where its address goes nowhere and it can be a plain C++ variable.
- Real names beyond those with evidence today (phase 5).
- **The emulated memory stays.** It goes in a second half with a plan of its own, once everything is typed: `Ptr<T>` becomes `T *`, the game's allocator
  becomes the host's, and files and saves are read through explicit loaders. That half can no longer be compared address by address, so it is checked with
  the import trace, the saves, the frames and the cars' positions, as the approved design says.

## The pilot: the car's physics

`0x08938000`–`0x0895F000`: 595 functions in 97 files, 6,372 accesses, 79 % of them simple fields. It names only 25 functions outside in its calls, so it is nearly
closed. It is also what mods use most (rollover, damage, telemetry), and several fields already have researched names (`host/game_state.cpp`).

It is a success if:

- at least 75 % of the block's accesses are fields of a struct, all of them checked;
- the fields that `host/game_state.cpp` knows (position, orientation, speed, velocity, throttle, brake) have their names in the struct;
- no difference in the routes and scenes;
- it leaves the numbers to decide the rest: hours of machine, work by hand per 1,000 functions, share of identical instructions, and speed of the plain form.

If work by hand is more than a quarter of the functions, the approach is reviewed before going on.

### Results (2026-12-27)

| Criterion | Asked | Got |
| --- | --- | --- |
| Accesses that are fields, all checked | 75 % | 79.0 % (5,525 of 6,991) |
| Known fields by name | position, orientation, speed, velocity, throttle, brake | those, and roll rate, mass, wheel base, track, width, height |
| Differences in routes and scenes | none | none new: eleven scenes and twelve routes against the original |
| Functions needing work by hand | under a quarter | under 2 %: 3 of 595 prepared by hand, 5 lines that correct a type (28 more only give names) |

- **What is left plain** (1,466 accesses): the function's own stack 609, globals 494, an address computed in another way 142, an offset computed at run
  time 122, no field there 99. No access was converted by hand.
- **Identical instructions**: of the 1,377 functions in the files that changed, 1,115 (59 % of those in the block) compile to the same instructions, 83 to
  the same ones in another order and 179 to others. The last two groups were compared with the original by random inputs; the ones that differ do so in
  the old form too, or were corrected apart (#1631).
- **What the running game showed**: seven race routes gave the class of 78 parameters of the block. It joined pieces of one class (331 structs
  became 316) and kept apart two twin classes that a shared C++ helper had joined.
- **The plain form** gives the same memory, frames and saves as the checked one in three routes (514 files). That comparison found a fault that nothing else
  could see (`bits(a) = bits(b)` stored nothing, FINDINGS). It saves 0.7 % of the CPU time of a race: only the physics is typed, and its checks were cheap.

**The rest of the game**, from a trial conversion of everything: 153,552 accesses, 70.6 % of them become fields without help, and 670 places to look at by
hand. Machine time: the comparison of instructions 45 minutes, random inputs for the functions that change 5 to 9 hours, and a full verdict (about 5 hours) for each
PR, because the structs are headers. Few large PRs, then: four to six.

Before the rest, two checks of the pilot go into the tools: the place of every field in the plain form (2,070 assertions, made by a script here) and
the comparison of memory between both forms on three routes.

### Results: the rest of the game (2026-12-28)

| | |
| --- | --- |
| Accesses that are fields, all checked | 67.3 % (88,253 of 131,078); 77.6 % without the functions' own stack |
| Structs and fields | 21,662 and 48,151, in 74 headers of `include/gt/types/` |
| Sources converted | 2,535, by script; three were prepared by hand |
| Same instructions as before | 25,004 of 35,094 functions (71 %), counted before the last correction, which wrote 774 functions again |
| Compared with the original by random inputs | those whose instructions changed and those written again later, 10,482: 10,321 equal, 135 that already differed before the types (37 corrected later, the others only in impossible states: FINDINGS), 26 that the tool cannot run (read side by side with their old form) |

- **What is left plain** (42,825 accesses): the function's own stack 17,371, an address computed in another way 11,073, globals 6,810, no field there
  5,737, an offset computed at run time 1,838, others 19. The pilot's 79 % is not reached: general code (lists, copies, allocators) takes any object.
- **A class can still be in several pieces.** 21,662 structs are many more than the game has classes: without evidence two pointers stay apart, and the
  code says `pointer_cast` where it passes one for the other (6,200 places). The code does not lie, but it repeats itself; joining the pieces goes with the names.
- **What each check found.** Random inputs: an index read wrong (`a - n * size`), in 49 sources. A race played to its end: the same fault, as a crash. Both
  forms compared in play: the plain form stopped at the first empty list, and at the end of a race, where the index of a sum had been taken for its
  pointer (`mode + table`, 375 sources), and on the route with a saved game, which reads the element before the first of an array (an index of 32 bits
  goes around). Now the three routes leave the same in both forms: 558 files of memory,
  pictures and saved games, with memory taken during the race too. The first version of that comparison did not look there: a field put wrong on purpose
  went unseen, and three of three are seen since (each in code the race runs; what no route runs is not seen). Compiling both forms, the place of every field and the unit tests: nothing of this.

## Risks

- **A wrong struct that still works.** Two classes joined by mistake read the right addresses with the wrong names. The game behaves the same, but the code
  lies. The running-game evidence and the two-width check look for exactly this.
- **Inheritance.** A method of a base class serves several tables. The base class gets a struct of its own, and the derived ones start with it.
- **A field copied by size** (`memcpy` of 0x30 bytes) hides which fields it touches. Harmless now; it must be found before the second half. The pilot counts them.
- **`auto x = p->f144`** in the checked form keeps a reference, not the value. The script writes the type, and a test looks for `auto` with a field.

## Questions for the user

1. Type everything where it is first, and move the memory afterwards? Recommended: yes.
2. May a function whose compiled instructions do not change skip the comparison with the original? It is what makes 36,000 functions affordable. Recommended: yes.
3. Is the car's physics the right pilot? Recommended: yes.
