# Drawing without lists: implementation plan

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:executing-plans. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** when the game is played with the graphics card, it draws without writing one command of the PSP's chip in memory and without reading one back: a picture is a C++ object,
`render::Picture`, and a model of the disc is read once and not in every picture.

**Architecture:** the game's graphics library keeps its one state, `render::State`. What it does at the end of each change and each draw goes to an *output*, and there are two: `PspLists`,
the lists of today, word for word; and `Direct`, a `render::Picture` that the game's thread fills and the drawing thread gives to the graphics card. The part that talks to Vulkan
(textures, pipelines, the window) stays as it is.

**Tech stack:** C++20, Vulkan through the renderer that we have (`tools/patches/lcs-recomp`), ctest, pytest.

**Spec:** [the platform layer](../specs/2026-12-28-platform-layer-design.md), step 3. Approved by the user on 2026-12-28.

**Status:** approved by the user on 2026-12-29, both questions with yes. Step 2 (the renderer by name, #1646) is on main since the same day, so the code can start.

## What was measured

One list of each route, word for word (2026-12-29), and the census of 20,265 lists of a race (2026-10-20, FINDINGS).

| | Race, driving | Garage menu | Menus of a saved game |
| --- | --- | --- | --- |
| Words read for one picture | 76,976 | 6,657 | 14,998 |
| Draws written by the game's code | 62 | 116 | 267 |
| Draws inside the models of the disc | 15,496 | 0 | 0 |
| Models drawn (different ones) | 215 (171) | 0 | 0 |
| Vertices in them | 92,570 | 0 | 0 |
| **Parts of those models with one state each** | **1,305** | 0 | 0 |
| Small copies between textures (letters) | 0 | 1,220 | 2,720 |

- **The models do not change.** 2,480 of the 2,547 lists that a race calls had the same content from beginning to end. The others are textures, letters, and the copies in video memory, which only the PSP needs.
- **Draws of the same part differ in one number**, the level of detail (`0xC8`). The renderer joins the 12 of them into one draw for the graphics card already, with that number in each vertex, but only after it has worked out each one. That work is what goes away.
- The models have strips of triangles and nothing else, in six forms of vertex. 9 % of the draws have light. In this picture none has the box that hides it, and one form (`0x40112`) moves between two shapes.
- The game makes no list to keep, apart from four small kinds: textures (21 words), materials (7), the lights of a model, and the copies of letters.

What today's way costs: the game's thread writes the list and reads it once, to know how it ends. The drawing thread reads it again, and for each of the 15,000 draws of a picture it works out the state and turns the vertices into
the form of the graphics card. On the laptop that saves energy this is 540 to 690 ns for each draw, 74 to 83 % of one core. Two earlier attempts to make it faster kept what was worked out
*for each draw*, and gained nothing: looking for it costs as much as doing it. A model has 72 draws, so what is kept here is kept *for each model*: 215 searches in a picture and not 15,000.

How a model becomes ready: `08B53258` (`link_mesh`) goes through the table that comes with it and writes five kinds of address in its list: vertices, material, texture, lights, and the jump of a box that is
not on the screen. So a model changes in two moments only, when it is loaded and when it is linked, and both go through one function each.

## Approaches

1. **One place where commands go out** (recommended). The 61 functions of the library that write a command today do it through one function, `render::write(Command, value)`. With lists it writes the word; without
   them it changes the state of the `Picture`. The same function reads the models' lists, once. Little new code, and both outputs start from the same place, so what reaches the graphics card can be compared byte by byte.
2. **A second body for each of the 149 functions.** The new code would never name a command. But it is twice the code, the two have to be kept equal by hand, and the models of the disc need a reader of commands all the same.
3. **Keep the lists and remember the models.** Most of the speed, and the PSP's lists stay for ever. It is not where we go.

## Global constraints

- Each call of `render::` stands for one command of the chip or a few. Nothing goes in that the chip cannot do (user, 2026-11-10): a PSP output is still a direct translation.
- The renderer in software keeps the lists: it is the exact reference of the picture. The gate and the comparisons with the original keep them too.
- A library function whose instructions change goes through random inputs against the original (user, 2026-12-27).
- What is kept for each model must cost less than reading it. Each speed figure comes from five runs of each side by side, on the laptop.
- No game data in git: the records of what is drawn stay in the build directory.

## Review focus

1. **Memory used again**: a model is unloaded and another one is loaded at the same address. The old one must not be drawn.
2. **A mod that moves vertices** (`mesh_set_vertex` of the mods' interface, the dents): it must be seen in the next picture.
3. **A model linked again** with another texture or colour (a car in another paint): the new one is seen, and only where it was linked.
4. **Data written after the draw and before the picture is sent**: today it is seen, because the list is read when it is sent. It must be the same.
5. **A picture that is skipped** because the computer is late: draws into textures (mirror, reflections) are still made, and the state goes on right in the next one.
6. **A copy between two draws** (the letters of a menu are copied one by one into a texture): the draws before it use the texture of before.

---

## Task 1: compare what the graphics card receives

**Files:** create `host/draw_log.{hpp,cpp}`, `host/tests/draw_log_test.cpp`; a new patch of lcs-recomp in `ge_gpu_backend_finish_color_frame`; modify `tools/both_forms.sh`, `tools/gpu_gate.sh`.

**Produces:** `GT_DRAW_LOG=FILE`: one line for each picture: number, vblank, how many batches, vertices and indices, and an FNV-1a hash of 64 bits of each of the three. `GT_DRAW_WORDS=N` writes picture N in full,
one batch a line. `void gt::log_picture(std::span<const Batch>, std::span<const UploadVertex>, std::span<const u32>, u64 vblank)`. A batch is hashed field by field: its padding is not data.

- [x] Test first: one field of one batch, one vertex and one index changed, each changes its own hash and no other; a picture without draws has a line too.
- [x] See it fail, write it, see it pass.
- [x] The three routes twice with `NativeGE=true` and without dropping pictures: the two records are equal. If they are not, the cause is found before going on: every later task rests on this.
- [x] Sabotage: one bit of one vertex colour. The record says which picture differs first.
- [x] Commit.

## Task 2: commands go out through one place

**Files:** create `include/gt/render/output.hpp`; modify the 11 sources of `src/render/psp_lists/` that write commands.

**Produces:** `render::write(words…)` (gives where the first one is), `render::write_call(state, block)`, `render::write_draw(state, vertices, format, shape, count)`, and `render::Output` for
commands whose number is not known beforehand. A word already is a command and its value (`command(...)`, `draw(...)`), so they take words and not pairs. With lists each one writes the words of today in the same order.

- [x] Test first (`render_names_test` has the commands of 60 functions already): it passes before and after. A pytest fails if a source of the library writes `list->word` outside `output.hpp`.
- [x] The sources, one area at a time. `tools.same_code`: what is not `same` goes through random inputs.
- [x] The three routes, both forms: the lists are the same, word for word.
- [x] Commit for each area.

## Task 3: a picture is a C++ object

**Files:** create `include/gt/render/picture.hpp`, `host/draw/direct.{hpp,cpp}`, `host/tests/direct_draw_test.cpp`; modify `output.hpp`, `host/gt_kernel.cpp` (`draw`), `host/platform/screen.cpp`.

**Produces:** `struct render::Picture` (the changes of state, the draws, the copies and the calls, in order, in memory of the host); `render::Picture *render::picture()`, null with lists; `void gt::draw_picture(render::Picture &&, u64 vblank)`, for the
drawing thread; the option `Direct=true` in `[Rendering]`, with `NativeGE=true` only. `send_list` gives the picture, and the game hears that it was drawn at the same moment as today.

- [x] Test first: a scene of ten draws (a clear, a triangle with a texture, a rectangle, a model with its material, a copy) through both outputs leaves the same batches, vertices and indices.
- [x] See it fail, write it, see it pass. In this task the models are read from memory in every picture, with the reader of today.
- [x] The three routes and `perf_tt_newyork`, lists against direct: the records of Task 1 are equal, and so are memory, sound, files and saves, except the memory of the lists themselves.
- [x] A test for lines 4, 5 and 6 of the review focus.
- [x] Sabotage: the picture leaves out the last change of state before a draw. The record says so.
- [x] Commit.

## Task 4: a model is read once

**Changed while it was done (2026-12-29).** The profile of a race said where the time goes: the drawing thread has 70 % of the processor, about 5 of those 70 points are reading the lists, and
most of the rest is working out each strip again. So what is kept is a group of strips with one state, not a whole model, and it works with lists and without them (patch 0080,
`ge_renderer_following_strips`). Nobody has to say that a model changed: the words and the vertices are compared with the memory, byte by byte, each time they are used (about 1.5 MB a picture).
That covers memory used again, mods that move vertices and models that are linked again, with no notice to forget. `render::Mesh`, `meshes::changed` and `GT_MESH_VERIFY` are not needed for this.
The test is `host/tests/strip_groups_test.cpp`. The rule stays: if it is not faster, the plan stops here.

**Files:** create `include/gt/render/mesh.hpp`, `host/draw/meshes.{hpp,cpp}`, `host/tests/meshes_test.cpp`; modify `meshes.cpp` and `mesh_copies.cpp` of the library (with direct drawing the copies in video memory are not made), `host/mod_services.cpp`.

**Produces:** `struct render::Mesh`: its parts (the changes of state, the material and the texture *by reference*, the shape), and its vertices in the form of the graphics card, with the level of detail of each draw; `const Mesh &meshes::get(u32 address)`,
`void meshes::changed(u32 address, u32 bytes)`, called by `relocate_mesh`, `link_mesh` and the mods' services.

- [x] Test first: a model with two materials gives the same batches as the reader of today; the lines 1, 2 and 3 of the review focus, one test each.
- [x] See it fail, write it, see it pass. Models with light, and the ones that move between two shapes, keep being worked out in every picture: they depend on where they are, or on the moment.
- [x] `GT_MESH_VERIFY=1` compares each model with the memory it was read from every time it is drawn. The four routes, two more with other cars and tracks, and the dents mod: 0 differences. Sabotage: without the call in `link_mesh` it must complain.
- [x] The records of Task 1 are equal on every route.
- [x] Speed: seconds of processor of the drawing thread and of the game's thread, five runs of each. **If it is not faster, the plan stops here and the user hears it**, before Task 5.
- [x] Commit.

**Result** (a race on the laptop, not held to the speed of the PSP, five runs of each side by side, median). The pictures are the same on every route, also leaving out one of each three.

| | Drawing thread | The game's thread | The whole race |
| --- | --- | --- | --- |
| Before | 34.5 s | 27.7 s | 46.3 s |
| Groups of strips, with lists | 27.9 s (-19 %) | 27.2 s | 40.7 s (-12 %) |
| Groups of strips, without lists | 28.4 s (-18 %) | 26.9 s | 40.4 s (-13 %) |

## Task 5: the state of a draw has names

**After Task 6 (2026-12-29).** What the card gets for each draw has names already (`GeGpuDrawDescriptor`, `GeGpuHardwareTransform`, `PreparedLighting`); the numbers of the chip are only
where those are filled. A `DrawState` in between is a third copy of the same names, and keeping it up to date with each command costs part of what Task 4 gained. It makes sense when the
renderer stops taking the 256 numbers, which is when nothing reads lists any more. What the player gets, Task 6, goes first.

**Files:** create `include/gt/render/draw_state.hpp`; modify `host/draw/direct.cpp`, `picture.hpp`.

**Produces:** `struct render::DrawState` with the blending, the tests, the texture, the fog, the light and the target as fields with types, instead of the 256 numbers of the chip; `void apply(DrawState &, Command, u32)`, the only place where a number of the chip becomes a field.

- [ ] Test first: each command of the 89 changes the fields that it should and no others, against the state that today's reader works out from the same numbers (random values, 10,000 of each).
- [ ] See it fail, write it, see it pass.
- [ ] The records of Task 1 are equal on every route.
- [ ] Commit.

## Task 6: it is the way to play

- [x] `tools/gpu_gate.sh`: the same pictures pass as before on the race, the dealer and the garage. (445 of 445, 269 of 269 and 291 of 291, without lists.)
- [x] What reads the lists still works or says that it needs them. `GT_LIST_LOG` and `GT_GE_LOG` bring the lists back and the game says so (`docs/COMPILAR.md`). The mods that draw and the dents work without lists. The dump of textures works without lists, but not with groups of strips: it saw only the first strip of each group, so now it turns the groups off (`docs/TEXTURE_DUMP.md`).
- [x] `Direct` is on by default with the graphics card; `Direct=false` goes back to the lists.
- [x] Results in the spec, FINDINGS, ROADMAP. Pull request with its manual test plan and the full check.

## Cost, honestly

Tasks 1 and 2 are a day. Task 3 is the one with risk: a day or two. Task 4, a day, and it is where the speed comes from. 5 and 6, a day. **Four to six days, into January.** One pull request for tasks 1 and 2, and one for the rest.

## Questions for the user

1. **The way.** One place where commands go out, with two outputs (approach 1)?
2. **The default.** When it passes every check, playing with the graphics card uses it without asking, and the lists stay for the renderer in software and for the checks?
