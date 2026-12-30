# Sound by name (step 4 of the platform layer) Implementation Plan

**Goal:** the game plays its sounds through voices, channels and songs with names, and no longer through the calls of the PSP.

**Architecture:** the host already has the mixer as a class with 32 voices (`host/platform/voices.cpp`), the channels and the songs. The game reaches them by the calls of the PSP, nearly all from one small
library of its own around `08B80000`, one call in each function. A layer `gt::sound` goes between them, inline, as `gt::render` for the drawing; then those functions move to `src/sound/`.

**Spec:** `docs/superpowers/specs/2026-12-28-platform-layer-design.md` (step 4; approved 2026-12-28)

## Global Constraints

- The same samples come out, one by one.
- Every call of `gt::sound` is one call of the PSP, or a few: a PSP version stays a direct translation (user, 2026-11-10).
- The waits (`audio_*_blocking`, the end of a song) keep giving the turn to another thread: step 5.
- A function whose compiled instructions do not change needs no comparison with the original; any other one goes through the random inputs or the gate.
- The names of the functions stay in `config/names.tsv`.

## Review Focus

- A voice outside 0 to 31, and a call before the mixer has started: the same error number as today.
- The two forms of the output (mixed and separate) and the mode that asks for it.
- A volume over 0x8000 in a channel: refused as today.
- A song whose data ends in the middle of a loop.
- The functions of MP3 that the host does not answer: the game takes the same way as today.

## Tasks

- [ ] 1. `include/gt/sound/mixer.hpp`: `Mixer` (address of its 64 bytes) with `start`, `mix`, `mix_over`, `pause`, `paused`, `ended`, `echo_*`, and `voice(n)` with `play`, `play_noise`, `key_on`, `key_off`,
  `pitch`, `volume`, `envelope*`, `height`. All inline over `platform::sas_*`. A unit test checks that each one makes the call it says with its arguments in their order.
- [ ] 2. `include/gt/sound/channels.hpp` (reserve, release, length, volume, play, play and wait) and `include/gt/sound/songs.hpp` (open, add data, decode, position, loops, close), with the same test.
- [ ] 3. The functions of the game that call `platform::sas_*`, `audio_*`, `atrac_*` and `mp3_*` use them. `tools.same_code` over the changed files: all `same`. A test of `tools/` refuses a new direct
  call outside `include/gt/sound/`.
- [ ] 4. The sound library of the game moves to `src/sound/` (`mixer.cpp`, `channels.cpp`, `songs.cpp`), each function with its name and evidence. `same_code` again.
- [ ] 5. Playing: garage, race, saved game and the first film, before against after: sound, memory and files equal. Sabotage: `key_on` one voice further must change the sound, and only what depends on it.
- [ ] 6. FACTS, ROADMAP, README; a verdict; the PR.

**Order:** after the branches with names are merged, because both change the same files.
