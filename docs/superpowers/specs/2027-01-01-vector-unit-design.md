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

## How it is done

About 20 functions per batch: CoralBricks drafts, the gate and its sabotage decide. Largest files first: `matrices.cpp`,
`shapes.cpp`, `fn_08B4C000.cpp`, `fn_08AD4000.cpp`. Each batch also runs the pictures' gate and `speed_check.sh`. If a batch is
slower, it is not merged.

## Done when

`include/gt/vfpu.hpp` is used only by the original's side of the gate, and `game.ctx` only where a function of the original
starts or ends in one.
