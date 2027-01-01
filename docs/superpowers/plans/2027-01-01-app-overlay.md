# Overlay with Dear ImGui (phase 1 of Turismo PC) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (one session, no subagents). Steps use checkbox (`- [ ]`) syntax.

**Goal:** the menus that open over the game (F7 / SELECT+START cheat device, F9 mods, F10 settings) are drawn by Dear ImGui in the window itself, and work with pad, keyboard and mouse.

**Architecture:** the models stay as they are (`Device::view`, the mods' list, the settings): only who draws them changes. The game thread leaves a copy of what is open (`ui::Screen`) once per vblank; the thread that presents draws that copy inside the present pass, and puts what the player did in a queue that the game thread empties. No model is touched by two threads, and a slow frame of the menu cannot stall the game's logic.

**Tech Stack:** Dear ImGui v1.93.1 (MIT) with its Vulkan backend; Barlow (OFL), already fetched.

**Changed while doing it:** the library's SDL2 backend is not used. The window's events come on the game's thread and the drawing is on another one, and the library is for a single thread: a queue of our own (`host/ui/menus.cpp`) carries the mouse.

**Spec:** `docs/superpowers/specs/2026-11-11-standalone-app-design.md` §3, §4, §5 phase 1 and Testing.

## Global Constraints

- "frames with the overlay closed byte-identical to today".
- Software path and runs without a window have no ImGui: "headless runs stay as they are".
- Dear ImGui is "pinned, fetched by `tools/setup.sh`", never committed. Its licence goes in `docs/agents/toolchain.md`.
- "UI logic kept out of draw code (view-models), tested without a window".
- "A custom theme (dark, rounded panels, accent colour, large type for TV distance)".
- The font is Barlow instead of the spec's "Inter or similar": it is pinned and checked already, and the menus use it today.
- No game picture in the repository.

## Review Focus

- The window changes size, or goes to full screen, with a menu open: it is drawn again at the new size, with no stale picture.
- The pad's CROSS that closes the menu does not reach the game as a press.
- The mouse clicks on the menu and the game does not see the click; with the menu closed the mouse is as today.
- A mod whose name or error is very long: cut with an ellipsis, and the rest of the row stays in its place.
- The font is missing: ImGui's own font is used and one line of the log says so.

---

### Task 1: The library

**Files:** modify `tools/setup.sh`, `CMakeLists.txt`, `docs/agents/toolchain.md`.

**Produces:** the CMake target `gt_imgui` (static; `imgui*.cpp` without the demo, `imgui_impl_vulkan`), built when `GT_PLAY` is on, warnings of its own sources off.

- [x] `tools/setup.sh` fetches the tag v1.93.1 into `tools/src/imgui` and checks the commit, like the other sources.
- [ ] `nice ninja -C build gt_imgui` ends with 0. A second `tools/setup.sh` downloads nothing.

### Task 2: What is shown, without a window

**Files:** create `host/ui/screen.{hpp,cpp}`, `host/tests/ui_screen_test.cpp`.

**Produces:**
- `struct Screen { enum class Page { None, Device, Mods, Settings } page; std::string title, crumb, message, binding; bool message_is_error, capturing; int selected, position, count; std::vector<Row> rows; }` (`Row` of `host/ui_row.hpp`).
- `struct Act { MenuKey key; int row; }` (`row` −1: the one selected; otherwise the cursor goes there first).
- `class Exchange { void show(Screen); Screen shown() const; void act(Act); std::vector<Act> take(); }`, safe between two threads.
- `std::vector<MenuKey> steps_to(int selected, int wanted, int count)`: the key presses that take the cursor there by the shorter way.

- [x] Test: what is shown is what was given last; the acts come out once and in order; `steps_to(1, 4, 6)` is three Down and `steps_to(0, 5, 6)` one Up; 100,000 exchanges between two threads under the thread sanitizer.
- [x] See it fail, write it, see it pass.

### Task 3: A place to draw in the presenter

**Files:** create `tools/patches/lcs-recomp/0082-draw-in-the-present-pass.patch`; modify `docs/agents/toolchain.md` (list of patches).

**Produces**, in `lcs_display_menu.hpp`:
- `struct PresentPainter { bool (*wanted)(); bool (*ready)(const PresentDevice &); void (*paint)(void *command, u32 width, u32 height); void (*gone)(); }` and `host_set_present_painter`.
- `struct HostPointer { void (*moved)(float x, float y); void (*button)(int, bool); void (*wheel)(float); bool (*wanted)(); }` and `host_set_pointer`.

`ready` comes again after a new swapchain, `gone` before the device ends. `paint` is the last thing of the present pass. Not wanted: not one command more than today.

- [ ] Without a painter, `race` and `garage` in the window (Vulkan, no display: `tools/gpu_gate.sh`) give the same pictures as main.

### Task 4: The painter

**Files:** create `host/ui/theme.{hpp,cpp}`, `host/ui/paint.{hpp,cpp}`, `host/ui/vulkan_layer.{hpp,cpp}`, `host/tests/ui_paint_test.cpp`; modify `host/play_backends.cpp`, `CMakeLists.txt`.

**Consumes:** `Screen`, `Exchange`, `PresentPainter`, the event filter.

**Produces:** `void ui::paint(const Screen &, Exchange &, ImVec2 size)`: plain ImGui calls, with nothing of Vulkan or SDL.

- [x] Test with a null renderer: each page with no row, one and 200; a name of 500 characters; 640×360 and 3840×2160; ImGui's assertions on; a click on row 4 leaves `Act{Activate, 4}`.
- [x] See it fail, write it, see it pass.
- [x] Theme: panel at the right, 40 % of the width, as high as its rows, dark at 92 %, corners of 12 px at 1080p, one accent colour, text of 26 px at 1080p; everything scales with the window's height.
- [ ] `host/play_backends.cpp`: F7, F9, F10 and the pad's combination open the same pages as today; the acts go to `Device::handle_key`, the mods' list and the settings on the game thread.

### Task 5: The old drawing goes away

**Files:** modify `host/play_backends.cpp`, `host/ui_view.{hpp,cpp}`, `tools/mod_cheats_check.sh`, `host/tests/ui_panel_dump.cpp`.

- [ ] With Vulkan the rasterized picture of the menu is not asked for any more. The SDL presenter (no Vulkan) keeps it.
- [ ] `tools/mod_cheats_check.sh --pad` and every `--sabotage*` of it end as on main.

### Task 6: Proof and documents

- [ ] Menu closed: the pictures of `race`, `garage` and `save_garage` are byte for byte main's.
- [ ] Menu open during a race for 60 s: no vblank lost against the same minute with it closed; with the old drawing as a reference (`[perf]` lines).
- [ ] Fault on purpose: a painter that adds one pixel with the menu closed is seen by the first check.
- [ ] Each point of Review Focus by hand or in a test, written down here.
- [ ] `docs/COMPILAR.md`, ROADMAP, `docs/MODS.md` (pictures of the menu are not kept in the repository). One pull request, full verdict.
