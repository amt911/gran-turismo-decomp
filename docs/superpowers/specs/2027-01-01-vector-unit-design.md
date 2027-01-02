# The vector unit, in plain C++

**Status:** approved on 2027-01-01: the user left the decision to the recommendation below. It covers the rewritten functions only, each after its measurement.

## What is left

After `chore/registers-left` (#1669) no function takes the console's registers. What still lives in them is the PSP's
vector unit: 97 functions and 12 helpers do 1,451 operations on numbered registers
(`vfpu::binary(game.ctx, Mul, 72u, 8u, 40u, 1u)`). Nobody can read that, and every port would have to carry it.

## What it becomes

Named vectors and matrices, as local variables: `const Vector4 moved = matrix * point;`. The types are those that the
drawing and the physics already have (`Vector4`, the matrices of `render::State`).

- **The same numbers, bit for bit.** The operators are plain C++ where the result is the same as the vector unit's, and a
  named function (`reciprocal`, `sine_of_quarter_turns`…) where it is not: those keep today's tables and roundings.
- **Same gate.** Memory, results and calls are compared as today.

## The one decision

The gate also compares the 128 vector registers that a function leaves behind. A body with local variables leaves none.

1. **Measure first.** A build that notes who wrote each register finds every function that reads a value left by another
   one. It runs the synthetic scenes and the played routes.
2. Those functions get that value as a parameter or as a field with a name, and it is compared as such.
3. **For a rewritten function, the gate stops comparing the vector registers left behind.** Only for the functions in a
   list in the repository, each with the measurement behind it.

**Recommended.** Without (3) every function would have to keep writing registers that nobody reads, only for the gate.

Other ways considered: keeping the registers as a local object per function (no change in the gate, still unreadable),
and leaving them until the ports (every port would pay for it).

## Measured (2027-01-01)

Every path of the original's code was followed, the tables of jumps and of functions included, not only what a route plays: which vector
registers a function reads before it writes them, and which of those that it writes can be read after it ends, by way of its
callers. It finds 102 functions:

| | leaves nothing that is read | leaves something |
|---|---|---|
| reads nothing left by another | 82 | 8 |
| reads something | 8 | 4 |

(Three earlier counts were wrong. 28/25/24/20 did not see the loads of a single number, so it took registers that had just been loaded
for registers left by another function; 55/26/10/9 did not follow the tables of jumps, so it missed callers; 49/34/10/9 took for reads
the comparisons that always or never hold and the registers that a function keeps on its stack and gives back.)

Of the 12 that read something, only six use it. `08B57DF4`, `08B57860`, `08B578E8`, `08B54104` and `08B55BC0` receive a colour, a position,
a direction, an offset and the two corners of a box in C000 (and C010), and `08B5661C` a matrix in M000: now they are parameters
(`math::Vector`, `math::Matrix`), which `host/direct_call.hpp` takes from those registers and puts in them when the call goes through
the dispatcher. The others, among them the four that draw points of the plane, copy what they find in a lane that no result depends on. So what the
12 of the second column leave is not used by anybody either.

## How it is done

The list of what the gate does not ask for is `config/vector_leftovers.txt`: one line per function, with its registers. It is stricter than
"do not compare": after our function the gate writes a mark in them, a "not a number" that signals, so a function that
does read one gives a mismatch of its own (`host/vector_leftovers.hpp`). The operations that take the place of the unit's are in
`include/gt/vector_math.hpp`; `vector_math_test` compares them with the unit's, bit by bit, on random numbers.

All 102 go in one batch: the gate and its sabotage decide, then the pictures' gate and `speed_check.sh`. If it is slower, it is not
merged.

## Done when

`include/gt/vfpu.hpp` is used only by the test that compares with it, and `game.ctx` only where a function of the original
starts or ends in one.

## Results (2027-01-02)

- **Speed:** a race takes 7.7 % less processor time (44.91 against 48.66 s, median of five runs of each, on the laptop). `tools/speed_check.sh`: no picture over 33.4 ms; the slowest takes 28.1.
- **The same numbers:** of the 102 functions only two differ from the original, each in one synthetic case, and both are a "not a number" on the two sides with other bits inside (`0x08B5A668`, `0x08B56C94`).
- **The same game:** race, garage and save_garage against main's build: the same calls to the system, turns of the threads, lists of commands, pictures, sound and files. In the memory 39 to 54 words differ at each of the 36 dumps, and all 1,597 are addresses of variables in the program's stack. Three of the pictures that the card got with other data were followed to the end: each has one of those addresses after the texture's or the palette's own bytes (FINDINGS).
- **The pictures' gate** at scale 1: 1,944 of 1,945 pairs; the other one is garage picture 004380, which fails on main too.
- The synthetic cases never compare `0x08B56270` and `0x08B567B0`. The played routes do.
- **Faults on purpose:** two lines taken out of the list: those two functions differ. A function that gives back a register that an inner one left gets the mark
  (`7F95C0DE`) and differs; for that the gate had to mark after the inner functions too, which are the originals in a case.
