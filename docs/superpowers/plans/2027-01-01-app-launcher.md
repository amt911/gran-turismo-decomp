# Home screen of Turismo PC (phase 2) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans (one session, no subagents). Steps use checkbox (`- [ ]`) syntax.

**Goal:** `turismo-pc` without arguments opens a window that asks for the ISO once, checks it, and from then on offers Play, Mods, Settings and About, with pad, keyboard and mouse.

**Architecture:** a model without a window (`gt::app::Launcher`) holds the pages and what can be chosen; a worker thread runs `first_start::ready`. `host/ui/home.cpp` draws the model with Dear ImGui on SDL's own renderer, all in one thread. Play starts `gt_play --game FILE.iso` as another process and hides the window; when the game ends, the window comes back.

**Tech Stack:** Dear ImGui v1.93.1 (already pinned) with its `sdl2` and `sdlrenderer2` backends; SDL2; `nativefiledialog-extended` (zlib, pinned by `tools/setup.sh`).

**Spec:** `docs/superpowers/specs/2026-11-11-standalone-app-design.md` §1, §2, §4, §5 phase 2 and Testing.

## Decisions of this plan

- **The game is another process, and another file of the package** (`gt_play`, beside `turismo-pc`; the player only starts the second). §1 asked for one process because "the runtime cannot be torn down and restarted today"; a process of its own gives a clean start each time and the return to the home screen (open question 1) at no cost. If the game fails, the home screen says so instead of disappearing.
- **SDL's renderer, not Vulkan**, for the home screen: it has nothing of the game to draw, and it opens on a computer whose card has no Vulkan, where it can say so.
- **New installs draw with the graphics card** (`NativeGE=true` in the settings the home screen writes). `config/gt_play.ini`, which the checks use, stays as it is.
- **No Cheats page at home.** The cheats belong to a mod that is loaded with the game; its switch is in Mods and its menu opens over the game (F7).
- Linux only for now, as the rest of the host; the paths and the start of the process are behind functions.

## Global Constraints

- The ISO is checked by its hash, SHA1 `c84473375e3cd000d8f14c5905e6514389fd6a40`, "with a progress bar". A different dump gets "which dump is supported, and that no other is".
- "The ISO path is remembered; if the file moves, the launcher asks again (hash checked again)."
- Data folder: `$XDG_DATA_HOME/turismo-pc` (`first_start::data_folder()`): ISO path, executable, `savedata/`, `mods/`, `bindings.toml`, `settings.ini`.
- The art of the home screen is the player's own, read from the ISO (`PSP_GAME/PIC1.PNG`), "never shipped", never in the repository.
- "UI logic kept out of draw code (view-models), tested without a window."
- `gt_play` and `gt_native` do not change: every route and check uses them.

## Review Focus

- The ISO is on a disk that is unplugged while it is checked, or the file cannot be read: a text that says so, and the page asks again; no crash, nothing half written.
- The window is closed while the ISO is checked: the program ends at once.
- The player drops a file that is not an ISO, or two files: the first one is tried, and the message names the file.
- A settings file with a comment, an unknown key or a broken value: what the home screen does not change stays as it was, byte for byte.
- The saved games of somebody who already plays from a build tree are not touched or moved.

---

### Task 1: Settings on disk

**Files:** create `host/app/settings.{hpp,cpp}`, `host/tests/app_settings_test.cpp`; modify `CMakeLists.txt`.

**Produces:** `class SettingsFile { explicit SettingsFile(std::string text); std::string get(std::string_view section, std::string_view key) const; void set(section, key, value); const std::string &text() const; }` (only the value's characters change; a missing key goes at the end of its section, a missing section at the end), `void save(path, text)` (writes beside it and renames), `struct Setting { std::string section, key, label; std::vector<std::pair<std::string, std::string>> choices; }` (value, text) and `const std::vector<Setting> &settings()`.

Settings: Graphics card (`Rendering/NativeGE`), Internal resolution (`InternalResolutionMode` PSP, Window, Desktop), Full screen, Vertical sync, FPS counter (`Display`), Frame rate (`Timing/FrameRate`), Volume (`Audio/Volume` 0 to 100 by 10).

- [x] Test first: a comment, CRLF ends, a key twice (the one that counts is the one lcs reads), a value with spaces, no section, an empty file; what is not set stays byte for byte; every choice is accepted by `load_lcs_render_configuration` without warnings.
- [x] Code; the tests pass.

### Task 2: The model

**Files:** create `host/app/launcher.{hpp,cpp}`, `host/tests/app_launcher_test.cpp`; modify `host/first_start.{hpp,cpp}` (stop in the middle).

**Produces:** `enum class Page { AskDisc, Checking, Home, Mods, Settings, About }`; `class Launcher` with `View view() const` (page, title, rows as `ui::Row`, selected, message, `message_is_error`, `progress` 0 to 1), `void press(MenuKey)`, `void choose(std::filesystem::path)`, `void tick()`, `void stop()`, `std::optional<Start> take_start()` (what to play) and `void ended(int code)`. The check, the list of mods and the files are given to it as functions, so that the tests need neither disc nor window.

- [x] Test first: no disc → AskDisc; choose → Checking with progress → Home; wrong dump → AskDisc with the text; the remembered disc is gone → AskDisc saying which file; stop while checking ends in less than 100 ms; Play gives a start once; `ended` with an error shows it; Back from each page; the selection stays in range when the mods' list gets shorter.
- [x] Code; the tests pass, also under the thread sanitizer.

### Task 3: The screen

**Files:** create `host/ui/home.{hpp,cpp}`, `host/tests/ui_home_test.cpp`; modify `host/ui/paint.{hpp,cpp}` (its rows, shared), `CMakeLists.txt` (`gt_imgui_sdl`).

**Produces:** `void paint_home(const app::View &, Clicks &, ImVec2 size, ImTextureID art, ImVec2 art_size)`.

- [x] Test first with the null backend, assertions on: each page at 640x360, 1280x720 and 3840x2160, with and without art, with a path of 400 letters; a click on each row gives its act; the bar at 0, 0.5 and 1.
- [x] Code. A picture of each page is looked at by hand.

### Task 4: The program

**Files:** create `host/app/main.cpp`, `host/app/process.{hpp,cpp}`, `host/app/tools.{hpp,cpp}` (the data folder, the settings' first file, the mods), `host/tests/app_process_test.cpp`, `host/tests/app_tools_test.cpp`; modify `CMakeLists.txt` (`turismo-pc`), `tools/setup.sh` (the file dialog), `docs/agents/toolchain.md`.

**Produces:** the executable `turismo-pc`: the home screen; with a file, as if it had been chosen.

- [x] Test first: the child gets its arguments as they are (spaces, quotes, no shell); its exit code and its death by a signal come back; its variables (`PSPRECOMP_CONFIG`, `GT_SAVEDATA_DIR`, `GT_MODS_DIR`) point to the data folder.
- [x] Window, events (pad, keys, mouse, a dropped file, the file dialog), art from the ISO, Play.

### Task 5: Proof and documents

- [ ] On the helper laptop in a virtual screen, with an empty data folder: drop the ISO, wait for the check, Play, reach the title, close the game, the home screen is back; start again: no check.
- [ ] A wrong file, a file that goes away, and a game that fails: each with its text.
- [ ] `gt_play` is unchanged: `tools/both_forms.sh race garage save_garage` of main against this branch.
- [ ] Each point of Review Focus by hand or in a test, written down here.
- [ ] `docs/COMPILAR.md`, ROADMAP. One pull request, full verdict.
