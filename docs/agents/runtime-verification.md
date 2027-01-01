# Runtime verification — what the harness can't prove

> Part of `AGENTS.md`, kept in its own file so `AGENTS.md` fits the 32 KiB Codex reads by
> default. Its rules bind all the same: `AGENTS.md` lists the hard ones in *Rules by topic* and
> says when to read this file. Edit the rule here, not a copy of it.

The differential harness proves one function at a time on the inputs it captured. It cannot see
timing, threads interleaving, the host layer, or an input nobody captured. The **boot check** covers
that: the whole game, built from this tree, reaches defined states and looks the same as the original.

## The check

1. Build the game in the variant under test (recompiled baseline + whatever is decompiled).
2. Run it, and run the **original** in PPSSPP from the user's dump (`game_files/` / `extracted/`,
   never copied into the repo).
3. Reach each **reference state** — title screen, a menu, a race start, a few seconds of a race with
   recorded input — and compare: screenshots, and key memory/register values at a breakpoint.
4. Record the command, the states and the result in the PR.

The reference states, their input recordings and how to reach them are defined in the Phase 2 spec
and listed here once they exist. Until then this is the contract.

## Rules

- **A check that has never failed is not proven.** Break the build on purpose once (e.g. change one
  constant in a decompiled function) and watch the check go red before trusting it.
- **Expected values are captured from the original game, by hand, once** — not recomputed from the
  build under test.
- **Emulator and recompiler are both claims about hardware.** PPSSPP is the reference for "what the
  original does" because it runs the real binary; a PPSSPP pass is strong evidence, not proof of
  real-PSP behaviour. Say which one you ran.
- **Determinism first** — fixed seeds, recorded input, no wall-clock dependence in the compared
  window; a flaky state is fixed in the harness, not retried until green.
- **A change of what draws also runs `tools/speed_check.sh BUILD_DIR OUT_DIR`** (two to three minutes, the played form, nothing heavy beside it): two routes
  in Seoul, and no picture over 33 ms that repeats between runs. The other checks compare what comes out, and a stall or a slow-down changes none of it
  (two reached a player on 2027-01-01). Say in the pull request on which graphics card it ran.
- **One agent per game instance / emulator / debugger port** — each is an exclusive resource.

## Recording a pad route by playing (pad route recorder, 2026-11-30)

Spec `docs/superpowers/specs/2026-11-30-pad-route-recorder-design.md`. For paths a hand-written route cannot drive (passing
a challenge, finishing a race, its results and replay, tuning):

```bash
tools/record_route.sh NAME [--save]               # play in gt_play (--decomp off, no mods, fixed clock), close the window
.venv/bin/python -m tools.pad_record convert RECORDING --name NAME [--save]   # recording -> config/pad_routes/NAME.pad
.venv/bin/python -m tools.pad_record check NAME   # replays it real time + uncapped, --decomp off + diff; any divergence fails
.venv/bin/python -m tools.pad_record reach NAME   # undecompiled functions only this route reaches: WIRE at >= 20
tools/tests/test_record_route_roundtrip.sh        # heavy self-test: record the challenge route headless, sabotage, check
```

- Recordings (`recomp/analysis/recordings/`, gitignored) hold pad values, vblank counts and disc offsets only; commit the
  converted `.pad`, with a comment saying what it plays.
- A route is anchored on the pages in `config/pad_pages.txt`. `convert` lists unlisted seeks near known pages as
  "unknown page?": name one from a frame dump before adding it.
- A recorded route carries `# pad-record clock=<seconds>`: every replay sets `GT_FIXED_CLOCK` to it (the game reads the
  wall clock through the libc time calls).
- Run `check` on a quiet machine. Real-time runs lose presses at the main menu when the desktop is saturated (load ~40+
  on 24 cores), with any route, the hand-written challenge route included (2026-11-30: the same build failed at load 38
  and passed at 14). A `FLAKE` under load is repeated, not believed; every mode passing is what counts.
