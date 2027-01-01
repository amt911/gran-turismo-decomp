# Native memory: the game's objects leave the emulated PSP

Status: **approved by the user on 2026-12-28**, with a yes to the two questions below. Second half of stage 3 of
[no emulation](2026-10-19-no-emulation-design.md) (4b in the status reports); the first half is [typed memory](2026-12-27-typed-memory-design.md).

## Intent and why

The code already says `car->engine`, but behind it there is still a pretend PSP: a block of 32 MB, with the PSP's addresses, that every pointer is
translated into. The aim is a program whose objects are in its own memory, like any other:

- A mod can make its own objects and hand them to the game, and the 32 MB stop being the limit.
- A debugger shows a car as a car, and the memory checkers of the PC work on the game.
- It is what a port needs. On a real PSP the memory *is* the memory.

It is not a speed stage: with the car's physics typed, dropping the check of each access saved 0.7 % of the CPU time of a race.

## What was measured (2026-12-28, throwaway scripts, nothing kept)

What in the game's source still depends on the emulated memory:

| | Amount |
| --- | --- |
| Functions that keep a piece of the PSP's stack | 15,898 of 35,873 |
| … and never use it (it is there so that the stack is as deep as the original's) | 9,861 |
| … and only read and write it in place | 171 |
| … and give its address to somebody | 5,866 |
| Uses of a fixed address of the game's data | 31,767, of 12,138 addresses |
| … text and tables that do not change | 19,031, of 8,944 |
| … variables | 12,736, of 3,194 |
| Requests of memory | 851, of which 648 of a constant size |
| Copies and fills of a block | 744, of which 270 of a constant size |
| Places where one struct is passed as another (`pointer_cast`) | 6,202 |
| Files of `host/` that reach the memory by address | 14 |

The game's fixed data are 350 KB of text and tables and 630 KB of variables, with 39,601 addresses inside. The executable's relocations say which words
are addresses, so none has to be guessed.

**A process can have its memory where the PSP has it.** A test program asked Linux for memory at `0x08000000`, and for two more views of the same memory
where the PSP has them (`0x48000000`, `0x88000000`, which the graphics code uses). It got the three. A pointer of the game is then a real pointer of the
program, with nothing to translate.

## Approaches

1. **Real pointers of four bytes (recommended).** The game's memory is ordinary memory of the process, placed below 4 GB, so an address of four bytes is
   the real address. What is left of the PSP (its stack, its fixed addresses, its limit of 32 MB) goes piece by piece.
   - Every struct keeps the size and the places it had, so the result is still compared with the original byte by byte until the last step.
   - The game's files and saves, which it reads in place, need no conversion.
   - It is exactly what a PSP port needs, where pointers are of four bytes.
   - Cost: the memory has to be in the low part of the address space. Linux, tested; Windows and Android let a program ask for it, to be tested in part 1.
     macOS and iOS on ARM do not: there `Ptr<T>` adds a base, as today.
2. **Ordinary pointers of eight bytes, class by class.** The usual form in a PC program. But every struct with a pointer changes its size:
   - Each class needs one single struct before it can move. Today there are 21,662 structs for far fewer classes: two pieces of one class would disagree.
   - 23,489 fields are "a word" and nobody has said yet which of them are pointers. One missed is a crash in some corner of the game.
   - The files that hold structs need a loader each, and nothing can be compared with the original's memory any more.
3. **Leave it as it is.** The game works. But mods and ports keep an emulated PSP under them, against the decision of 2026-10-15.

The first does not close the second. When the pieces of each class are joined (it goes with the names, phase 5), the same source can be compiled with four
or eight bytes: four to compare with the original, eight to play. Whether it is worth it is decided then, with numbers.

## Design

As in the first half, **one source and two forms**. The *checked* form keeps every thing where the PSP had it and is what the gate and the random inputs compare
with the original. The *native* form is what is played. Each part below ends merged and working, and the next one does not need to start at once.

### Part 1: the memory at its real place

- The host asks for the game's memory at `0x08000000` when it starts, with its other views, and the video memory at `0x04000000`. `GuestMemory` uses that
  same block, so the 22 functions that are still recompiled, the host and the graphics code work without changes.
- In the native form `Ptr<T>` becomes the address itself: no translation, no table.
- If the place is taken, the program says so and stops. `GT_POINTER_BASE` builds the form with a base, for the systems that need it.
- This is the pilot. It also answers with a small program whether Windows and Android give those addresses.

### Part 2: the stack

A function that needs a variable with an address uses a variable of C++:

```cpp
// now                                              // after
Frame frame(game, 0x20u);                           GT_FRAME(0x20u);
(void)func_08AA45F8(game, frame.at(4u));            GT_LOCAL(StringRef, text, 4u);
(void)func_08B855E0(game, target, frame.at(4u));    func_08AA45F8(game, &text);
release_string(game, word(game, frame.at(4u)));     func_08B855E0(game, target, &text);
                                                    release_string(game, text.characters);
```

- In the native form `GT_LOCAL` is a plain local variable and `GT_FRAME` is nothing, so the 9,861 frames that nobody uses vanish. In the checked form they
  are where the original has them, and each function is still compared with it.
- The game's threads already run on stacks that the host gives them (`host/fiber.cpp`). They are asked for below 4 GB, so the address of a local fits.
- A script writes them, from how each callee uses what it gets. What it cannot decide stays with `Frame` and is listed.

### Part 3: variables, text and tables

- Each variable gets one declaration, `GT_GLOBAL(Type, g_08CFFAAC, 0x08CFFAACu)`, with its evidence when it has a name, in generated headers. The code says
  `g_08CFFAAC->f0`, not `word(game, 0x08CFFAACu)`.
- Text and tables are declared the same way. **Their contents still come from the player's own copy of the game when it starts**, never from the repo.
- A pointer to a function inside a table stays a number of four bytes that is looked up, as today. C++ virtual methods come with the names (phase 5).

### Part 4: the heap

- The game keeps its own allocator, which is part of its code and already decompiled. What changes is how much it is given: `--memory MB`, with the PSP's
  amount by default, so that comparing stays possible.
- A mod asks for memory below 4 GB with one call, and the game can keep a pointer to it.
- A debugging option gives each request to the PC's own allocator, so that a memory checker sees every object by itself.

### Part 5: what is left

- The host's 14 files take pointers, not addresses.
- The game that is played no longer contains `GuestMemory`. It stays only in the comparison build, while there is something to compare with.
- This part needs the 22 recompiled functions to be gone, because they reach the memory through it. If they are not, it waits and the others do not.

### How each part is checked

| | Each function against the original | The whole game, checked form against native |
| --- | --- | --- |
| Part 1 | nothing changes in the source | all the memory, the pictures and the saves of three routes: equal |
| Part 2 | same instructions, or random inputs | the same, without the stacks and the words that hold an address in one |
| Part 3 | same instructions, or random inputs | the same |
| Part 4 | nothing changes in the functions | with the PSP's amount: the same. With more: routes to their end, pictures and saves |
| Part 5 | nothing changes in the functions | pictures and saves, and the list of system calls |

- A local that is read before it is written had on the PSP whatever was left there. The native form is run twice, with its locals filled with two different
  patterns: if the two runs differ, some function reads one, and it is corrected.
- Every new check is seen failing first, with a fault put in on purpose where the route does execute it. The first half taught this: two faults in fields
  that no route touched went unseen.
- A pull request with a header needs the full verdict, about five hours. So few and large ones: one or two for each part.

## Done when

- The game that is played has no `GuestMemory`, no PSP stack, and no fixed address of a variable written as a number in `src/`.
- The three routes leave the same in both forms, and the full verdict is clean.
- A mod can make an object of its own and the game uses it, shown with a small example in `gt-mods`.
- The amount of memory can be raised, and a race runs to its end with it.

## What it does not do

- Join the pieces of each class or give real names (phase 5).
- The graphics lists, the sound and the rest of the PSP's interfaces (4c), which has its own plan.
- The registers that the code still writes before some calls (`low_word_before`, 1,096 places). They exist to compare with the original, and go with it.

## Risks

- **Another system does not give the low addresses.** Then that system uses the form with a base: an addition per access, no change in the source.
- **A pointer kept after its local is gone.** On the PSP the value often survived there; in C++ it is not guaranteed. The two fillings and the PC's memory
  checker look for it.
- **A block copied by size** that includes a local or several variables. 270 have a constant size and a script can check them; the others are read.
- **A program that starts with something already at `0x08000000`.** The memory is asked for before anything else, and a failure is a message, not a crash.
- **Two variables that are really one.** A struct of globals read as separate words still works, but the code would lie. The size of each access and the
  code that walks through them say it, as with the structs.

## How long

The first half took about 20 hours from its approval to the merge, nearly all of it machine time, for changes in 2,535 files. By that measure, about
a day for each of parts 1 to 3 and less for part 4. Part 5 depends on the last 22 functions. **It does not all fit before the end of December.**

## Questions for the user

1. Real pointers of four bytes, and the eight-byte form left for later as an option? Recommended: yes.
2. From part 2 on, may the comparison of the whole memory leave out the stacks? A C++ variable cannot be at the PSP's address. Each function
   is still compared with the original, stack included, in the checked form. Recommended: yes.

## Results: parts 1, 2 and 4 (2026-12-28)

One pull request for the three, because each header costs a full verdict. Part 3 (variables, text and tables) is the next one.

| | |
| --- | --- |
| The memory at its place | main memory, video memory and their views at the PSP's addresses; `Ptr<T>` is the address, with nothing to add |
| Stack frames | 16,556 are an array of their function; 54 stay in the emulated stack with a reason that `tools.native_frames` prints; 356 are left as they were (the frame itself goes to a helper, or its size is worked out) |
| Local variables with a name and a type | 9,173, where the original has them; 19,795 places say `frame.at(offset)` still |
| Compared with the original by random inputs | the 4,230 functions whose instructions changed: 4,227 without a new difference, 3 that the tool cannot run |
| The two forms, playing | 22 routes, 4,191 files (copies of the memory, pictures, saves) and the order of the files they read: all equal. The race, the garage and the saved game with the final sources and both fillings; the others with the filling `0x5A`, before the last three corrected calls |
| More memory | `--memory 64`: the race and the saved game reach their end with the same screens. The pictures are not identical: the arrows that move and the texts that scroll are a few frames apart |
| Speed | CPU of the race route, mean of four runs in turns: 784.5 s before, 781.5 s now, 781.8 s with a base. That is 0.4 % less, in all four turns; with a base it is the same within the noise. This was never a speed stage |

- **What only playing showed.** Six mistakes passed every check of single functions, because those compare the checked form: `sprintf` with more arguments than
  registers, a function that asks which thread it is by the address of a local variable, the mods' camera that reads a frame, stacks that were never given back, a
  crash in the last report, and the game's `memset`, which takes some addresses for video memory (FINDINGS has them all). So `tools/both_forms.sh` is a check of
  every change to the memory or the stack from now on.
- **Variables that are read before they are written.** Both forms fill the frames with the same byte in a build of its own; then nothing differs. With a
  different number for each function, five copy a piece of their frame that they never wrote (`08B05DC4`, `08B32B5C`, `08B20DB0`, `08B14864`, `08804220`): elements of lists that are
  filled later. No other word of the memory changes with them, so they stay as the original has them.
- **Whether the comparison can fail.** With the script half a second late, 112 files of the race differ; with one variable of part 3 eight bytes away, exactly its two words do. Two
  sabotages did not serve: with the view without cache as a memory of its own nothing changes, because no code of the game makes an address of it (the unit
  test of the window does tell it apart); with the stacks at `0x0C000000` the game stops before its end.
- **Not tried:** Android and Windows. The code for Windows is written and has never run. `GT_POINTER_BASE`, for a system without those addresses, is built and played here: three routes, 594 files, all equal to the checked form's.
- **Not made:** the option that gives each request of memory to the PC's own allocator, and the example mod, which goes in `gt-mods` when this is on main.

## Results: part 3 (2026-12-28)

| | |
| --- | --- |
| Names | 12,898: 4,996 texts, 1,706 tables of methods, 4,759 variables with their type and 1,437 rows of data without a known length; about 30,000 uses |
| Compared with the original | 31,388 of 32,851 functions compile to the same instructions; of the other 1,463, 1,452 without a new difference by random inputs and 11 that the tool cannot run, read side by side |
| The two forms, playing | 19 routes, each in both forms: the memory, the pictures, the files and the saves are the same (110 to 313 files each) |
| Whether the comparison can fail | with one variable eight bytes away, exactly its two words differ in each of the ten copies of the memory |

- The variables stay at the addresses of the original in both forms: a saved game, the tables of the disc and the code that is not decompiled yet reach them there. The table
  (`config/globals.tsv`) has a place for a better name and type, which the tool keeps.
- A silent conversion between a word and a float does not compile any more in `src/`.

## Results: part 5 (2026-12-31)

| | |
| --- | --- |
| The played game | `-DGT_PLAIN_MEMORY=ON -DGT_RECOMPILED=OFF`: `nm -C` finds 0 names of `psprecomp::GuestMemory`, 46 before. Its memory is `gt::PlacedMemory` (`include/gt/memory_access.hpp`) and its runtime `host/own/` |
| Before against after, playing | 22 routes, each filled with `0x5A`: pictures, sound, saves and the calls to the system are equal. In the memory only addresses of local variables differ, by a multiple of 16 bytes up to 192 |
| Whether the comparison can fail | with `copy_in` one byte short the race differs in the memory and in one channel of the sound |
| Speed | CPU of the race route, four runs of each, the two at the same time and changing sides: 707.6 s before, 712.2 s now, 0.7 % more in all four turns; 0.25 % more on the clock. The first version cost 1.4 %: each value went through all the comparisons |

- **Not as the plan of this document said:** the host's files still take an address of the game, through `gt::Memory`, and not a pointer. The build that compares with the original shares those
  sources and has its memory elsewhere, so a pointer would need two versions of each file. It is a matter of when that build goes away.
- **A comparison without the filling decides nothing here.** The first runs differed in thousands of words, and so did two runs of the program from before.
