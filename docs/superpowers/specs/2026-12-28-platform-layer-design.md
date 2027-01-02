# The platform layer: the game stops asking a PSP for things

Status: **approved by the user on 2026-12-28**, with a yes to the three questions below. Stage 4 of [no emulation](2026-10-19-no-emulation-design.md) (4c in the status reports). Comes after
[native memory](2026-12-28-native-memory-design.md).

## Intent and why

The game's code is C++, but it still talks to a console: it writes the command words of the PSP's graphics chip, and calls the PSP's system by number.
Our program answers as if it were one: it reads those words back and draws, and it keeps a table of 329 system functions.

- **To change how the game looks** a mod needs `draw_mesh`, `set_blend`, `set_fog`: not words with a command number in the top byte.
- **It is what is slow.** Taking the command lists apart is the largest cost of drawing (FINDINGS 2026-10-19).
- **It is what every port replaces**: PC and Android with Vulkan, a real PSP with its own chip.

Already decided by the user (2026-11-10): the renderer is a readable API with backends; each call stands for one command of the PSP's chip, or a few, and
nothing goes in that the chip cannot do.

## What was measured (2026-12-28)

**Drawing.** All the code that writes commands of the chip is one library that came with the game, at `08B52000`–`08B5A900`. (Counted again on 2026-12-29 from the jumps of the program: the first count, from the sources, missed some.)

| | |
| --- | --- |
| Functions of the library | 389, all decompiled |
| Its functions that the rest of the game calls | 174, from 962 places in 188 functions |
| The most used | `08B54FB8` and `08B58874`, switch a state on and off (175 places); one field of the texture's state (`08B55AAC`); the current matrix (`08B56A00`, `08B569A0`, `08B56940`) |
| Commands that are not written by code | the meshes in `GT.VOL` are themselves lists of commands, drawn with a jump into them |

**The system.** 329 functions of 36 libraries, called from 760 places in 351 functions.

| | Functions | Places |
| --- | --- | --- |
| Threads, locks, clocks, caches | 57 | 322 |
| Files, disc, memory, modules | 44 | 117 |
| Sound: mixer, output, music, films | 104 | 139 |
| Multiplayer over Wi-Fi | 48 | 67 |
| Dialogs, fonts, saves | 28 | 43 |
| Drawing: list queue, screen | 11 | 17 |
| The rest: buttons, battery, USB, licences | 37 | 55 |

## Approaches for the drawing

1. **Cut at the library's 174 functions** (recommended). They become `include/gt/render/`: names, types, one class that keeps the state. The game calls
   it, and behind it there are backends. It is the narrowest place there is, and the calls already are one command or a few.
2. **Cut higher**, at "draw this car", "draw this track". More speed and more freedom, but there is no way to compare with the original call by call, and a
   PSP backend would be written twice. The user's rule leaves it out. A mod can still build it on top.
3. **Leave the library, and make taking lists apart faster.** No change in what a person reads. That is where we are.

## The design

### Step 1: the system by name
- `call_address(game, 0x08C7A840u, {file})` becomes `platform::close(game, file)`. One header per area, `include/gt/platform/files.hpp`, `threads.hpp`,
  `sound.hpp`…, with the types of the arguments. The host implements those functions directly; the table by number goes when the 22 recompiled functions
  are gone.
- Mechanical, by a tool, as with the calls between functions. The two forms of the game do the same calls in the same order, and the traces already compare that.

### Step 2: the renderer by name
- The 174 functions get a name each **from the command they write**, which is the evidence: `0x21` is blending on or off, `0x3A` the world matrix.
- The state that the library keeps (`08D6CE00`) becomes a C++ class with named fields.
- **Backend 1, `PspLists`**: what the library does today, the same words in the same order. It is the reference, and it is what a PSP version uses.

### Step 3: drawing without lists
- **Backend 2, `Vulkan`**: `draw_mesh` goes to the graphics card with the state that the class holds. No list is written, none is read.
- The meshes of the disc are read once, when they are loaded, and become vertex buffers. The code that does it exists (it replays them today).
- The renderer in software stays with `PspLists`, as the exact reference of the picture.

### Step 4: sound
- The mixer of the PSP (`sceSasCore`, 27 functions, already ours) becomes a class with voices, and the music players give it samples. Same samples out.

### Step 5: threads
- Recommended: **keep the threads taking turns in the PSP's order**, with C++ names (`Thread`, `Mutex`, `sleep_until`). The game was only ever tried in
  that order, and it is what makes two runs equal, on which every comparison rests. What goes away is the PSP's registers and stacks in it.

### What is not made
- **Multiplayer** over the PSP's Wi-Fi answers "there is no network". (Corrected on 2026-12-28: today the wireless switch says it is off and the game stops there; 45 functions behind it have
  no answer. Plan: `docs/superpowers/plans/2026-12-28-platform-2-host-by-name.md`, task 1.) Playing between two PCs is a feature of its own, with its own design.
- USB, licences, battery, headphones: a fixed answer each, in one file.

## How each step is checked

| | Each function against the original | The whole game |
| --- | --- | --- |
| 1 | same instructions, or random inputs | the calls to the system, in order, on three routes: equal |
| 2 | the same: `PspLists` writes what the original writes | every command list of three routes, word for word |
| 3 | nothing changes in the functions | the picture gate that exists (`tools/gpu_gate.sh`): Vulkan with lists against Vulkan without |
| 4 | the same | the sound that comes out, sample for sample |
| 5 | the same | memory, pictures, files and saves of three routes: equal |

Each check is seen failing first, with a fault put in on purpose.

## Cost, honestly

Steps 1 and 2 are like what was done this week with calls and memory: a day or two each, most of it machine time. Step 3 is new code and the one with
risk: several days. 4 and 5 are smaller. **It does not fit before the end of December**; step 1 may.

## Questions for the user (answered on 2026-12-28: yes to the three)

1. **Order.** The system by name first (mechanical, and it removes the last calls by number), then the renderer.
2. **Threads.** They keep taking turns.
3. **Multiplayer.** Left for a design of its own.

## Results: step 1, the names (2026-12-28)

| | |
| --- | --- |
| Functions of the system | 329, each with a name, its arguments and its result in `config/platform.tsv`; 13 headers in `include/gt/platform/` |
| Sony's names | 315 proven (the number is the start of the SHA-1 of the name), 6 from the table of PPSSPP, 8 that nobody published and keep their number |
| Calls in the game | 739 by name, 0 by number; `python -m tools.platform_names --check` fails if one comes back |
| Results | an error code has a sign (`if (platform::open(…) < 0)`); a size, an address, a time or a set of bits has none |
| Compared with the original | of 3,815 functions, 3,590 have the same instructions; the others by random inputs: no new difference. Eight that the tool cannot run were read side by side |
| Playing | race, garage and saved game, the form of before (checked) against the new one (plain): memory, pictures, files and saves are the same, and the 13.1, 10.3 and 11.5 million calls to the system come in the same order |
| Whether the comparison can fail | with `lock_lw_mutex` calling the stub of `lock_lw_mutex_cb` the garage plays the same and leaves the same 191 files; the order of the calls gives it away (line 219) |

- 14 functions that differed from the original since before were corrected on the way (FINDINGS, "as before").
- Not done here: the host still answers by number (`host/gt_kernel.cpp`), because the 22 functions that are not decompiled call it that way. It has its own plan.

## Results: step 1, the host's answers by name (2026-12-29)

| | |
| --- | --- |
| Answers | of the 329 functions, 222 are C++ functions with their arguments and their result (`s32 host::close(s32 file)`), in 16 sources of `host/platform/`, one for each subject; 74 give the error of what this host does not have (`absent_answers.cpp`); 33 stay in `gt_kernel.cpp` |
| The 33 | the 24 of the threads that can give the turn to another one and 9 that wait (a read of the disc, the next picture, the end of a sound): step 5 |
| `gt_kernel.cpp` | from 6,118 lines to 2,257: the threads, the clock and the drawing. The registers are read in 34 answers, before in 235 |
| By number | `host/platform/by_number.cpp` and `answers.hpp` are written by `tools/host_names.py` from `config/platform.tsv`; `--check` fails if they are not what the table says. The 26 answers that the game never asks for are gone, and `tools/host_answers.py` fails if one comes back |
| The direct call | in play the game calls 221 of them as C++ functions, with nothing in between but the list of calls, the time and the turn of the other threads |
| Speed | the race takes 432.0 s of processor, before 434.7: 0.6 % less (five runs of each, side by side, none further than 1.1 s from its mean) |
| Playing | race, garage, saved game and the first film, the host of before against the new one: memory, pictures, sound, files and saves are the same (172, 192, 229 and 86 files), and so are the 13.1, 10.3, 11.5 and 7.1 million calls to the system, in their order. With the direct call, the same three routes again: the two forms leave the same. Against the program of before, both in the form for playing, 1,022 words of the memory differ, and all are addresses in the program's own stacks, 16 or 32 bytes away: a frame grew |
| Whether the comparison can fail | with each voice of the synthesizer one step higher in each sample (of 32,768; `host/platform/voices.cpp`) the garage ends all the same, and exactly one channel of sound and the memory where the game mixes it differ |

- What is not the same as before, on purpose: `create_thread` with a negative size says that there is no room; a new start of the console forgets the locks of the one before;
  a piece of memory from the low end is refused when it would reach the stacks; the five orders for the data cache leave the result register alone; `devctl` always says
  that it does not know the order (before, it looked for its last two arguments in the caller's stack, and they come in registers).
- Found and left as it was: a module that the game loads is never remembered, so starting it says that there is no such module (its only caller, `08B2A634`, does not
  look at the result); deleting a lock that somebody waits for leaves them asleep.

## Results: step 2, the renderer by name (2026-12-29)

| | |
| --- | --- |
| The library | 377 functions in 16 sources of `src/render/psp_lists/` (`matrices.cpp`, `lights.cpp`, `textures.cpp`…). They were in 49 sources with other code. The other 12 of its addresses read a stream of characters and stay where they were |
| Commands | `render::command(Command::Blend, …)` with 89 names (`include/gt/render/commands.hpp`); a test fails if a number comes back |
| State | one struct, `render::State` (`include/gt/render/state.hpp`), instead of 34 generated ones and `kGuState + 0x5C` |
| Names | the game calls 166 of the functions: 149 by name (`render::set_scissor(game, …)`), from 77 sources; 14 do nothing, one returns its argument and two never end, and these 17 keep their address with the reason |
| How a name is known | 60 by the commands and 27 by the numbers that come out when a test calls them by their name; 62 by reading them |
| Compared with the original | of the 3,810 functions in the sources that changed their calls, 3,804 have the same instructions; five of the others are equal with random inputs, and one differs as it did before, with an input that the game cannot give |
| Playing | race, garage, saved game and the first film (172, 192, 229 and 86 files; 8,530, 9,467, 11,658 and 4,304 lists of commands), every frame filled with 0x5A: the two forms leave the same memory, pictures, sound, files and saves, the same calls to the system in their order, and every list is the same word for word. The program of before against the new one, both in the checked form: the same too, over the same four routes (the calls to the system were compared in the film only: the record of the other three was not kept) |
| Whether the comparison can fail | with the face to hide the other way round in its writer (`src/render/psp_lists/lists.cpp`, one bit) the garage ends all the same, and what differs is that: 9,443 of the 9,467 lists, six of the pictures, and in each of the 12 images of the memory two words, `9B000000` and `9B000001`, one in each buffer of lists. Two runs without the mistake do not differ in anything |
| Speed | the race takes 631.2 s of processor, before 632.2 (five runs of each, side by side, from 623 to 639 s): the same, as expected. The lists are still written and read; what makes it faster is step 3 |

- **Where the second backend goes:** `include/gt/render/*.hpp` has one inline function for each name, and today each calls `game::PspLists_…`. Step 3 changes what is inside.
- 48 of the 149 give a result that somebody reads. The other hundred are `void`, so a second backend does not have to give what the PSP's one leaves in the register.
- The numbers that the game passes (`enable(101)`, `set_light(…, 13, …)`) still have no names.

## Results: step 3, drawing without lists (2026-12-30)

| | |
| --- | --- |
| How | the library writes its commands in one place (`render::write`), and that place has two outputs: the list in memory, or a C++ object with the commands of the picture (`render::Picture`) that goes to the card as it is |
| By default | with the graphics card and our code (`--decomp on`) no list is written. `[Rendering] Direct=false`, `GT_LIST_LOG` and `GT_GE_LOG` bring the lists back |
| Models | the strips with one state go to the card in one group, kept while their bytes are the same; the ones with lights are worked out each time |
| Speed | a race on the laptop, not held to the speed of the PSP: the drawing thread 34.5 s before and 28.4 s now, the whole race 46.3 s and 40.4 s (median of five). Nearly all of it is the groups of strips; the lists cost little |
| Same picture | `race`, `garage`, `save_garage` and `perf_tt_newyork`: the card gets the same 45,277 pictures with lists and without, and before and after. Against the renderer in software, 1,005 of 1,005 pictures pass |
| Put off | names for the state of a draw (task 5 of the plan). The models are still read in the format of the disc: `render::Mesh` was not needed |

## Results: step 3, the drawing by name (2027-01-02)

What step 3 had put off. Decision and plan in `docs/superpowers/plans/2027-01-01-draw-by-name.md`.

| | |
| --- | --- |
| How | the library asks the card with one function for each thing (`render::gpu::…`, `include/gt/render/gpu.hpp`), and the renderer takes the state of a draw as a struct with named fields (`render::DrawState`). A command becomes a field in one place, `apply` |
| What stays | between the two, a picture is kept as one word for each request, in the format of the PSP's chip. The models of the disc have the same format |
| The library | 197 of its 210 functions compile to the same instructions; the other 13 put a word together in another order |
| Same picture | the played form, against main: the same in `race`, `garage` and `save_garage`. Against the renderer in software, 1,939 of 1,940 pictures; the other one (garage, 004380) fails on main too |
| Speed | a race (median of five): 48.67 s of processor before, 48.60 s now. The slowest picture takes 27.9 ms |
| Checked to fail | four mistakes put in the reader of commands and two in the functions that ask: the unit tests tell each of them. None was tried in the whole game |

## Results: step 5, the threads (2026-12-30)

| | |
| --- | --- |
| How | each thread of the game has a C++ stack (`host/platform/turns.cpp`). A function that waits has simply not returned yet; before, the registers of the PSP were put away and the dispatcher went on with another copy of them |
| Order | who runs, and when, is as it was: `host/platform/scheduler.cpp` keeps the queue of who is ready, and the clock that goes on with the calls |
| Names | `platform::wait_semaphore`, `platform::sleep_thread`… are C++ functions with parameters; the 34 answers that step 1 left with registers are gone |
| Gone | `host/fiber.cpp`, which gave a stack to a function only when it had to wait, and about 1,200 lines of `gt_kernel.cpp` |
| The same game | eight routes with the program of before and this one (`race`, `garage`, `save_garage`, `save_dealer`, `options`, `challenge`, `save_replay_tt` and the film of the start): the same pictures, sound, files, saves, lists, calls to the system and turns, more than 800,000 of them. In the memory only our own return addresses differ, which the PSP keeps in its stacks: 37,563 words, each `0x1xx` before and `0x0BAExxxx` now. The last turn, as the program ends, is not written any more. With the graphics card, the same draws in 20,190 pictures of two routes |
| The two forms | checked and with native memory, frames filled: five routes the same, after the frame of `open_movie_stream` went back to the emulated stack |
| Speed | a race without a limit of speed, drawn in software (median of five): 56.3 s before and 57.1 s now, 1.5 % more |
| Checked to fail | ten mistakes put in the scheduler, one at a time: the tests tell each of them. One, in the whole game, changes 139 of the 172 files that a race leaves |
