# Turismo PC: the package — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** one file that a player downloads, opens and plays with their own ISO, on a Linux that is not ours and has nothing of this project.

**Architecture:** the program is built in a container with an old C library, so that it starts on any current distribution. What a system may lack goes beside it; what belongs to the system (the C library, the Vulkan loader and drivers, the window system) does not. The same folder becomes an AppImage (one file, double click) and a `.tar.gz`.

**Tech Stack:** Debian 12 container (glibc 2.36; the Steam Deck and every distribution since 2022 have it or a later one), clang, FFmpeg built with only its two decoders, appimagetool; podman or docker.

**Spec:** `docs/superpowers/specs/2026-11-11-standalone-app-design.md` §5 phase 4, with its note of 2026-12-31: nothing is compiled on the player's machine.

## Global Constraints

- Nothing of the game in the package: no ISO, executable, pictures, recompiled code. The script checks it and refuses.
- Everything pinned: the container's image by digest, FFmpeg and appimagetool by version and sha256.
- FFmpeg is built without its GPL parts (LGPL 2.1), as shared libraries beside the program. `pspdecrypt` is GPL-3.0: a program apart, with its licence and the address and commit of its source.
- **Publishing is the user's decision, every time.** This plan ends with a file on our disk.
- Heavy builds on a helper machine, inside `gt-heavy.slice`. A container has its own cgroup: `--cgroup-parent=gt-heavy.slice` puts it under the same limit.

## Decisions

| Question | Choice | Why |
| --- | --- | --- |
| What build | `-DGT_PLAIN_MEMORY=ON -DGT_RECOMPILED=OFF`, Release, no `-march` | The one that is played; any 64-bit PC |
| What goes inside | `turismo-pc`, `gt_play`, `pspdecrypt`, `gt_play.ini`, `fonts/` (Barlow), `psp-fonts/` (PPSSPP's), `lib/` (FFmpeg, SDL2, libcrypto, libcurl, libarchive, libdbus, libstdc++, and what they need), `licenses/` | What the game looks for at run time, read from its sources |
| How they are found | `$ORIGIN/lib` in the programs | No script before the program, and no variable that the game's own children would inherit |
| Certificates of the mod downloader | The system's, looked for in the usual places | They expire: a copy of ours would stop working |
| The version | `config/app_version.txt`, shown in About and in the file's name | One place |

## Review Focus

- A system without Vulkan, or without a driver: a window that says so, not a program that does nothing. *(2027-01-01: it plays, drawn by the processor.)*
- The package is on a disk that cannot be written, or in a folder with spaces and accents: it plays the same (the player's data is in another place). *(2027-01-01: the AppImage is such a disk, and its name had a space.)*
- A second start while the game is open: two games must not write the same saved game. *(2027-01-01: "Turismo PC is already open", also when only the game is left; the AppImage stays mounted for it.)*
- A newer version over the older data folder: settings, mods and saved games stay.
- A system whose own libraries are newer than ours (the graphics driver needs the system's `libstdc++`): ours must not take its place if it is older.

---

### Task 1: The program finds what comes beside it

**Files:** modify `host/app/tools.cpp`, `host/app/main.cpp`, `host/app/launcher.cpp` (About), `host/tests/app_tools_test.cpp`; create `config/app_version.txt`.

- [x] Test first: with `psp-fonts/` beside the program, `GT_FONT_DIR` names it; without it, it is not set.
- [x] Test first: a second `turismo-pc` with the same data folder says that it is already open (a lock on a file of the folder, which the system frees if the program dies; `gt_play` inherits it).
- [x] No Vulkan: what `gt_play` says today when it cannot draw, seen from the home screen; a text for the player if it is not clear.
- [x] The version in About.

### Task 2: The folder

**Files:** create `tools/package.sh`, `tools/package/Dockerfile`, `tools/package_check.py`, `tools/tests/test_package_check.py`; modify `docs/agents/toolchain.md`.

**Produces:** `tools/package.sh OUT` → `OUT/turismo-pc-VERSION-linux-x86_64.tar.gz`; `package_check.check(folder) -> list[str]` (what is wrong; empty is good).

- [x] Test first for `package_check`: a file of the list is missing; a file is there that is not in the list; a library that a program needs is neither inside nor in the list of the system's; a symbol of a C library later than 2.36; the sha1 of the game's executable, or its first bytes, in a file; a path of the builder's home in a file.
- [x] The container, FFmpeg with `atrac3p`, `h264` and what the movies need, and the build.
- [x] Each licence in `licenses/`, and a list of what is inside, with versions.

### Task 3: One file

- [x] The AppImage of the same folder, with its icon (drawn by us) and its `.desktop`.
- [x] `tools/package_check.py` over what is inside the AppImage.

### Task 4: Proof on systems that are not ours

- [x] Containers of Debian 12, Ubuntu 24.04 and Fedora 43, with only a virtual screen and Mesa's software Vulkan: open, give the ISO, Play, reach the opening film, picture of it, close, and the home screen is back. From a folder with a space and an accent in its name.
- [ ] The same route in the package and in the build of every day (`both_forms`, frame pattern): the same pictures and sound.
- [ ] Each point of Review Focus, written down here.
- [x] A fault on purpose in each check: a library left out, a file of the game put in. (2027-01-01, on the trial package: refused without
      `libavcodec.so.63` and with the game's program named `readme.dat`. Without `libswresample.so.7` it passes, rightly: nothing
      in the package asks for it, nor for `libavformat.so.63`, so both could be left out.)
- [ ] `docs/COMPILAR.md`, ROADMAP, and a text for the download page for the user to read.

## Decided by the user, 2027-01-01 ("lo que tú recomiendes")

1. The licence of our own code: MIT (`LICENSE`).
2. The package carries `pspdecrypt` and the key of the saved games, as PPSSPP has done for years with the same public keys. Nothing of the game goes with them.
3. Where: the releases of this repository, as `0.1.0`, a trial version. When: after the overlay, the home screen and the package are in `main` with a clean verdict, a whole race has been
   played with the package, and the user has tried it. The text and the files are shown to the user before they are public.
