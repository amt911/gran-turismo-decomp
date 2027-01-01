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

Every path of the original's code was followed, not only what a route plays: which vector registers a function reads
before it writes them, and which of those that it writes can be read after it ends, by way of its callers. It finds 100
functions: 95 of the 97 that our source has (the other two, `08B57AB8` and `08B57C00`, go through these registers only in our version) and five that
in our source call a helper which has the vector operations.

| | leaves nothing that is read | leaves something |
|---|---|---|
| reads nothing left by another | 55 | 26 |
| reads something | 10 | 9 |

(The first count, 28/25/24/20, was wrong: it did not see the loads of a single number, so it took registers that had just been loaded for
registers left by another function.)

It counts too many rather than too few, with one exception: it does not follow a call through a pointer. Five of the readers
have no direct caller (`088F7D54 08AD4B78 08B53EFC 08B57860 08B578E8`), so who leaves their values has to be seen in the played routes. Until
then no function counts as one whose leftovers nobody reads.

Order: those five first; then the 55; then the others, each group with the values it receives as parameters.

## How it is done

About 20 functions per batch: CoralBricks drafts, the gate and its sabotage decide. Largest files first: `matrices.cpp`,
`shapes.cpp`, `fn_08B4C000.cpp`, `fn_08AD4000.cpp`. Each batch also runs the pictures' gate and `speed_check.sh`. If a batch is
slower, it is not merged.

## Done when

`include/gt/vfpu.hpp` is used only by the original's side of the gate, and `game.ctx` only where a function of the original
starts or ends in one.
