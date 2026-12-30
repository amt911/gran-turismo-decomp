# Sound by name (step 4 of the platform layer) Implementation Plan

**Goal:** the game plays its sounds with `sound::key_on(game, voice)`, and no longer with the calls of the PSP nor with `func_08B83DE8`.

**Architecture:** as the renderer (plan 3). The host already has the mixer as a class with 32 voices (`host/platform/voices.cpp`), the channels and the songs. The game reaches the mixer and the channels
by a library of its own, `08B82318`-`08B845E8`: about 45 functions, nearly all with one call of the PSP in each. That library is the interface: its functions get a name, move to `src/sound/`, and the
rest of the game calls them as `gt::sound::`. The songs (ATRAC3) and MP3 are called from the players themselves, around `08AC1000`-`08AED000`; those keep `platform::` and get names of their own.

**Spec:** `docs/superpowers/specs/2026-12-28-platform-layer-design.md` (step 4; approved 2026-12-28)

**Replaces** the first version of this plan (branch `feat/names-library`), which put one more layer between the library and the PSP: the library already is that layer.

## Global Constraints

- The same samples come out, one by one.
- Every function of `gt::sound` is one call of the PSP, or a few: a PSP version stays a direct translation (user, 2026-11-10).
- What waits (`08B83234`, `08B82F94`, the end of a song) keeps giving the turn to another thread: step 5.
- A function whose compiled instructions do not change needs no comparison with the original; any other one goes through the random inputs or the gate.
- One table for each library, one tool for both: `tools/render_names.py` learns to read a second library; it is not copied.

## Review Focus

- A call before the mixer has started (`g_08D740F8` is 0): 0x80420100, or nothing in the functions that give nothing.
- A pitch of 0: nothing is set.
- An address for the samples that is not a multiple of 64: 0x80420005.
- The echo when the output is separate (mode 1): left alone.
- The functions of MP3 that the host does not answer: the game takes the same way as today.

## Tasks

- [x] 1. `tools/render_names.py`: the table, the folder, the headers, the prefix and the namespace of a library come from one record (`Library`), with two of them: `render` and `sound`. Its tests run for
  both; `--check` of the drawing gives what it gives today, and its headers do not change in one byte.
- [x] 2. `config/sound.tsv`: the functions of the library that the rest of the game calls, with the evidence `calls sas_set_key_on` or `read: ...`. A test compares each `calls` with the source.
- [x] 3. The library moves to `src/sound/`, one source for each header (the tool takes the header from the source). `tools.same_code`: all `same`.
- [x] 4. `--write`: names, headers in `include/gt/sound/` (`voices.hpp`, `echo.hpp`, `channels.hpp`), and the calls of the game. `tools.same_code`: all `same`.
- [x] 5. **Ruling (2026-12-30): not needed.** Tasks 3 and 4 left the compiled instructions of the 534 functions of the 21 sources as they were (`tools.same_code`: 534 same), and such a
  function needs no comparison (global constraints); the verdict plays the routes anyway. What was planned: playing: garage, race, saved game and the first film, before against after: sound, memory and files equal. Sabotage: `key_on` one voice further changes the sound, and only what depends on it.
- [ ] 6. FACTS, ROADMAP, README; a verdict; the PR.

**Order:** tasks 1 and 2 now; from 3 on after the branches with names are merged, because they change the same files.
