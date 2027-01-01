# gran-turismo-decomp

Decompilation of **Gran Turismo for the PSP** (2009), European release **UCES-01245 v2.00**: rebuilding the
game's executable (`EBOOT.BIN`, module `PDIAPP`) as **readable C/C++ that compiles and runs on other
platforms** (PC first), so the game can be **modded** from its source code.

How: the whole executable is first translated to C++ with [PSPRecomp](https://github.com/jessicanataliagta/PSPRecomp)
so the game runs on PC from day one; then each translated function is replaced by hand-decompiled code,
checked to behave exactly like the original. A byte-identical binary is not the goal (Sony's exact
compilers are not public).

> **Status (2026-12-30)**
>
> - **🎮 The game is playable on PC:** `build/gt_play` (SDL window, keyboard or controller, sound and music,
>   saves): races, Time Trial, dealer and garage. It draws with the GPU (Vulkan) or in software. Controls and
>   settings: [`docs/COMPILAR.md`](docs/COMPILAR.md) §5b.
> - **🧩 Decompilation:** 36,044 of 36,051 functions (99.98 %; 99.90 % of the bytes) are C/C++ in `src/` (by hand or from a template); structured
>   rewrites: 7,663 of 7,764 bodies that kept values in PSP registers are structured C now, the rest follow. The
>   other 7 are the PSP's jumps and exceptions, which C++ of our own replaces (below). The rest were checked against the
>   original: on the test routes (race, dealer, garage, options, Trial Mountain…), on synthetic cases, or by proof. 109 have none of the
>   three yet: [`docs/UNVERIFIED.md`](docs/UNVERIFIED.md) lists them. Readable is not understood: 24,757 functions have a name, each
>   with its evidence in `config/names.tsv` or `config/symbol_addrs.txt`. Bars and map below; report: `.venv/bin/python -m tools.progress`.
>   The 306 Sony import stubs (`.sceStub.text`) are not counted: at run time they are the system's own functions.
>   The total grew from 22,902 on 2026-12-22: Ghidra's list had left out about 13,000 functions (10 % of the code), most of them two to
>   four instructions long. `config/function_list.txt` completes it (`tools.function_list`). Percentages given before that date are too high.
>   101 bodies are still written in terms of PSP registers. Nearly all of them already have a structured version that waits for its
>   checks: no scene, route or ten-minute fuzzing run exercises it enough yet.
> - **🔌 Direct calls:** 35,913 functions are ordinary C++ functions with parameters and a result now, and call each other directly instead of
>   through the emulated registers (2026-12-27). The other 96 are the 22 above, 53 that throw an exception, and 21 others, most of which work on the
>   console's stack or registers; they change when the emulated processor goes.
> - **🧱 Objects with fields:** the code says `car->f1BDC` instead of "the word at address `car + 0x1BDC`" (2026-12-28). 88,253 of 131,078 memory
>   accesses are fields of a structure now (67.3 %; 77.6 % without the functions' own stack). The structures come from what the code does, so many
>   classes are still in several pieces. About 19,900 of 47,800 fields have a name (`car->state->throttle_input`, 2026-12-31), and 3,411 variables of the program (`g_network_manager`); the others are called by their place. The game that is played has no emulated memory (`-DGT_PLAIN_MEMORY=ON -DGT_RECOMPILED=OFF`); the build that compares with the original keeps it on purpose.
> - **🔧 Native mods** in the style of Dusklight, without touching the game's code: in
>   [amt911/gt-mods](https://github.com/amt911/gt-mods) (analog pedals, orbit camera, draw distance, reset to
>   track, rollovers, cheats). In-game menu on F9. How to write one: [`docs/MODS.md`](docs/MODS.md).
> - **Next:** real names and types, no emulated memory, an in-game mod downloader, above 60 fps with interpolation, crash
>   deformation. Details in [`docs/ROADMAP.md`](docs/ROADMAP.md).

## Where the project is

| Phase | What it means | State |
| --- | --- | --- |
| 1. Runs on PC | the original code, translated by a program, runs natively | done |
| 2. Decompiled | every function has a C/C++ version in `src/` | 36,044 of 36,051 (99.98 %); the other 7 are replaced by C++ of our own |
| 3. Readable | bodies that copied the PSP's registers become ordinary C: `if`, loops, named variables | 7,663 of 7,764 (99 %), **in progress** |
| 4. No emulation | no emulated PSP memory, processor or system calls | **in progress**: 35,983 of 36,051 functions take real parameters and call each other directly; the game asks the system by name and draws without the PSP's lists of commands; the objects are out of the emulated memory in the game that is played; it plays its sounds by name (`sound::key_on`), and its threads are C++ functions that wait (`platform::wait_semaphore`), one after the other in the order of the PSP |
| 5. Understood | real names and types, so that anyone can change the game | **in progress**: 24,825 of 36,051 functions have a name (68.9 %): 1,255 of them given by the game itself, which also names 199 classes; about 16,000 written by a model from what the code does and checked in part by another; 4,105 say what they do for a class that nobody knows yet |

## Map of what is left

<!-- progress:start -->
```text
FUNCTIONS   ████████████████████████████████████████  99.98 %  36044 / 36051
BYTES       ████████████████████████████████████████  99.90 %  4674728 / 4679552
NAMED       ████████████████████████████░░░░░░░░░░░░  68.91 %  24843 / 36051
```
<!-- progress:end -->

[![Decompilation map — click for the interactive version](docs/progress_map.svg)](https://amt911.github.io/gran-turismo-decomp/progress/)

Each rectangle is a function of the executable, its area proportional to its bytes: green = decompiled by
hand, teal = decompiled from a template, grey = to do. Groups are 256 KiB slices of the game code by
address, plus the SDK and Sony libraries apart (approximate boundary). Every decompiled function is
verified against the original with the differential harness.

**Interactive version** (hover for name, address, size and state, or search a function):
**[online decompilation map](https://amt911.github.io/gran-turismo-decomp/progress/)**, or
[`docs/progress/index.html`](docs/progress/index.html) in a browser after cloning. Everything (map, page and
bars) is regenerated with `.venv/bin/python -m tools.progress_map`; it holds only addresses, sizes and the
project's own names.

### What is replaced instead of decompiled, and why

7 functions of 36,051 have no decompiled version, because C++ has its own way of doing their work
([design](docs/superpowers/specs/2026-12-31-last-22-design.md)). They are counted apart, never as decompiled, and the program that is played does not run them; the gate
does, and so does a game mixed with recompiled code:

| Functions | What they are | What takes their place |
| --- | --- | --- |
| `08B7470C` `08B754C4` `08B75710` `08B758A4` `08B75B04` | the PSP's exception unwinder: it rewrites `sp` and `ra` of another function | C++ exceptions ([`host/game_exception.hpp`](host/game_exception.hpp)) |
| `08B7B2E4` `08B7B34C` | `setjmp` and `longjmp`, which only the decompressor uses | a C++ exception ([`host/jump_out.hpp`](host/jump_out.hpp)) |

Three functions differ from the original in one known way, and the gate excuses only that ([`config/known_differences.txt`](config/known_differences.txt)): the
bits of a NaN in `08B57F2C`, and words of the stack that nobody wrote in `08B04D98` and `08B05084`. Four more (`08B35530`, `08B35EC4`, `08BB1534`,
`08BEFE30`) stop, hang or fail in the original, so they were read but cannot be compared.

Another 109 are written but not verified by anything yet: [docs/UNVERIFIED.md](docs/UNVERIFIED.md).

## What is here and what is not

- **This repo holds no game data** — no ISO, no executables (encrypted or not), no assets, no C++
  generated by the recompiler, no proprietary compilers. You need **your own dump** of the UMD.
- The dump is verified by hash. The expected ones are:

  | File | SHA1 |
  | --- | --- |
  | `Gran Turismo (v2.0) [UCES-01245].iso` | `c84473375e3cd000d8f14c5905e6514389fd6a40` |
  | Decrypted `EBOOT.BIN` (ELF) | `8746583fa8298f6447132988a01b236a8c5994b0` |

- **Out of scope**: the Adhoc scripts (already 100 % covered by
  [OpenAdhoc](https://github.com/Nenkai/OpenAdhoc)), the `GT.VOL` assets
  ([GTPSPVolTools](https://github.com/Nenkai/GTPSPVolTools)) and Sony's PRX modules.

## Getting started

Quick guide (Arch Linux; details and other uses in [`docs/COMPILAR.md`](docs/COMPILAR.md), in Spanish):

```bash
# 0. Once: system dependencies
sudo pacman -S --needed git curl unzip 7zip clang cmake ninja uv pkgconf ffmpeg openssl zlib \
                        sdl2 vulkan-icd-loader glslang

# 1. Your ISO (UCES-01245 v2.00) in game_files/ — checked by hash
cp "/path/Gran Turismo (v2.0) [UCES-01245].iso" game_files/

# 2. Pinned tools, extract the EBOOT and recompile it to C++ (all of it stays out of git)
tools/setup.sh
.venv/bin/python -m tools.extract --full     # --full: also GT.VOL, which the game needs
.venv/bin/python -m tools.recomp

# 3. Build (≈ 4 min the first time; with a memory cap)
systemd-run --user --scope -p MemoryHigh=5G -p MemoryMax=6G -p MemorySwapMax=0 -- \
  sh -c 'cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=clang++ && cmake --build build -j8'

# 4. Play from the repo root (window, keyboard or controller, sound; saves in build/savedata/)
build/gt_play
```

Default controls: W / Enter = accelerate and accept, S = brake, A / D = steer, arrows = menus,
Backspace = back, Escape = START, F10 = settings, F11 = fullscreen (controller: triggers + stick).
`build/gt_native` is the windowless build for tests and the differential harness.

**Native mods** (`gt_play` only): `.so` libraries with a `mod.toml` in `build/mods/<id>/` (or `GT_MODS_DIR`), loaded through
the SDK `include/gt_mod/gt_mod_api.h`; `GT_NO_MODS=1` turns them off. The mods live in the public repo
[amt911/gt-mods](https://github.com/amt911/gt-mods); F9 opens their in-game menu (also on the controller: Select + Start).
In-game checks: `tools/mod_*_check.sh`. How to write and install mods: [`docs/MODS.md`](docs/MODS.md).

## For agents (Claude Code / Codex)

- [`AGENTS.md`](AGENTS.md) is the canonical guide; [`CLAUDE.md`](CLAUDE.md) only imports it and adds what is
  specific to Claude Code (REA MCP with Ghidra).
- Detail per topic in [`docs/agents/`](docs/agents/): decompilation workflow, toolchain, reverse engineering,
  testing, runtime verification, debugging, orchestration, PR verification.
- Shared memory: [`docs/FACTS.md`](docs/FACTS.md) (verified facts) and
  [`docs/FINDINGS.md`](docs/FINDINGS.md) (non-obvious gotchas).

## Credits and references

Prior community work this builds on: PSPRecomp (jessicanataliagta) and lcs-recomp
(elmasas), Nenkai (GT Modding Hub, OpenAdhoc, GTAdhocToolchain, GTPSPVolTools), rabbitizer
(Decompollaborate), m2c, ghidra-allegrex (kotcrab), pspdecrypt (John-K), PPSSPP, decomp.me.

Non-profit research project, not affiliated with Sony Interactive Entertainment or Polyphony
Digital. *Gran Turismo* is a trademark of Sony Interactive Entertainment.

## Licencia

Nuestro código es [MIT](LICENSE). El juego no está aquí y no es nuestro: cada persona pone su propio disco. Lo que viene de otros proyectos conserva su licencia (`docs/agents/toolchain.md`).
