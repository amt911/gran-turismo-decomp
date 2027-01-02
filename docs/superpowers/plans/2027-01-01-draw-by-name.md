# Drawing without the chip's numbers — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** in the program that is played, the drawing goes from the game's library to the graphics card with names and types, and no command of the PSP's chip is made or read on the way.

**Architecture:** the library's functions change a `render::DrawState` with typed fields and ask for draws; a picture is a list of those draws, not of words. The models of the disc, which are themselves lists of commands, are turned into the same form the first time they are drawn. The software renderer and the program that compares with the original keep the commands: they are the reference.

**Tech Stack:** C++20; lcs-recomp's renderer by patch (0083 on); `both_forms.sh` and `gpu_gate.sh` for the pictures.

**Spec:** `docs/superpowers/specs/2026-12-28-platform-layer-design.md`, step 3 (approved 2026-12-28). It takes up Task 5 of `2026-12-29-platform-4-drawing-without-lists.md`, which was put off until "the renderer stops taking the 256 numbers". The user asked for it on 2027-01-01: first what is left of the console, then the ports.

## What was measured (2027-01-01)

| | |
| --- | --- |
| Places of the library that write commands | 63, in 9 sources of `src/render/psp_lists/` |
| Places that read them by number | 220 in `ge_renderer.cpp` (73 different numbers) and 17 in `host/gt_ge_exec.cpp` |
| Places in the Vulkan code that read them | 0: it gets `GeGpuDrawDescriptor`, with names |

So the drawing of another system (Vita, 3DS) does not wait for this: it is another implementation of `ge_gpu_backend.hpp`. What this gives is no console in between, a place where a mod can change a draw by its name, and less work for the processor, which is what the slow systems lack. How much less is measured in Task 4, before the old way is taken out.

## Global Constraints

- The same pictures: every route of `both_forms.sh` and `gpu_gate.sh`, and the same records for the card (`GT_DRAW_LOG`), before and after each task.
- No slower. The median of five races, drawing thread and game's thread; if it is slower, the task is not merged and the user hears it.
- The comparison with the original does not change: the library's functions still write words when no picture is open.
- A rule of the user (2026-11-10): each call of the interface stands for one command of the PSP's chip, or a few. Nothing that the chip cannot do.

## Review Focus

- A model whose commands the game changes after the first draw (dents, paint, the mods' meshes): the kept form must not be used again.
- A list of the disc that leaves a state changed for the draws that come after it.
- A draw that the library asks for before the first state is set, at the start and after a film.
- The dump of textures and the mods' hooks on a mesh, which look at addresses and numbers today.
- Two lists open one inside the other.

---

### Task 1: The state has names

**Files:** create `include/gt/render/draw_state.hpp`, `host/draw/draw_state.cpp`, `host/tests/draw_state_test.cpp`.

**Produces:** `struct render::DrawState` (target, scissor, blending, alpha, stencil, depth, fog, texture with its levels, palette, light, material, matrices, vertex form); `void apply(DrawState &, Command, u32)`, the only place where a number of the chip becomes a field.

- [x] Test first: each of the 256 numbers with random values, 210,000 commands; after each one what the card gets is the same byte by byte as with the reader of before (kept in `host/tests/draw_numbers_before.inc`). Four faults on purpose are seen.
- [x] The renderer takes it (Task 4, done here).

**The order changed while doing it:** the renderer takes names first (Task 4), and then the library stops writing numbers (Tasks 2 and 3). Each step can be compared alone: until then the
executor of lists turns each command into its field. The software renderer reads the names too, so there is one reader and not two. The matrices stay in `GeTransformState`, where they always had a name.

### Decision of 2027-01-01 on tasks 2 and 3: names at the two ends, words between them

Done instead of a `Picture` made of structures: `include/gt/render/gpu.hpp` has one function for each thing that can be asked of the card (`fog_end(distance)`,
`scissor_start(x, y)`, `stencil_test(comparison, value, mask)`), the library calls those, and no source of the library packs bits any more. `Picture` keeps
what they give, one word for each request, and the renderer reads it into `DrawState`, which has names again.

- **Why:** the spec asks that every call maps one to one onto the PSP's GE, and this does by construction. The lists that come in the disc's models are made of
  the same words, so a second form of the same thing would need a second reader. Keeping a request in four bytes is also the fastest form measured: the first
  version with structures for the state alone cost 4 % of the drawing thread.
- **What it costs if it is wrong:** the played game still has the chip's numbers as the form in which a picture is kept. To change it later, only `gpu.hpp`,
  `output.hpp` and `execute_picture_rendered` change; the library does not.
- **Test:** `gpu_words` compares every function with the number written by hand, with arguments that do not fit. Watched fail with two faults on purpose.

The text of both tasks as they were planned:

### Task 2: A picture is made of draws

**Files:** modify `include/gt/render/picture.hpp`, `output.hpp`, the 9 sources of `src/render/psp_lists/`, `host/draw/direct.cpp`, `host/gt_ge_exec.cpp`.

**Produces:** `Picture::{draw, draw_model, copy_block, end}`; each holds which fields changed since the one before, so that the caches of the renderer (the revision) still hit.

- [ ] Test first: each function of the library leaves the same state and the same draws with words and without.
- [ ] `render::write` is only used when no picture is open; a check in the build of the played form fails if a word is made there.

### Task 3: The models

**Produces:** `render::Model`, what a list of the disc draws: its strips, its state, and what it leaves changed.

- [ ] Test first: a list with calls inside, one that changes a state and does not put it back, one whose words change between two draws.
- [ ] The models are read once. The same watch on the memory that the strips have today says when one has changed.

### Task 4: The renderer takes names

**Files:** patch `0083` of lcs-recomp: `render_ge_primitive` takes a `DrawState`. The software renderer fills one from its numbers.

- [ ] Every route gives the same pictures; speed measured against `main`.
- [ ] A fault on purpose: a field that is not copied, a model that is kept too long. The comparisons fail.
- [ ] The dump of textures and the mods' mesh hooks with names.
- [ ] Results in the spec, FINDINGS, ROADMAP. One pull request with its full verdict.

## Result (2027-01-02)

Done with the decision above; Tasks 2 and 3 were not done as they were planned, so their boxes stay empty. From Task 4: the renderer takes names, the pictures
and the speed were compared, and the faults on purpose are the ones of the unit tests. The numbers are in the spec, "Results: step 3, the drawing by name".

## After this

The places of `src/` that still pass values in the processor's registers (about 400) and the calls by address (138), with the gate of always. Then the design for Android.
