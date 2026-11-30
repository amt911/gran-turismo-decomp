# Pad route recorder — design

Status: draft for approval (2026-11-30). Approach A chosen by the user the same day. Builder check done the same day;
its questions are settled in §§ 1b, 1c, 2, 3 and 4 (marked as the author's calls in the PR).

## Intent

About 2,970 functions are still not decompiled (87.2 % of functions on main, 2026-11-30), and most of the drafts written
for them never reach a verdict: neither the 11 verification scenes nor the synthetic cases call them ("never compared";
in the original their synthetic inputs fault). A static pass over the call graph (gt-ops `uncovered.py`, 2026-11-30) puts
the identifiable ones in game areas no route plays: finishing a race or passing a challenge (results, medals, rewards),
car tuning and parameters (`MCarParameter`, `MCarDriverParameter`), the race operator and replay info
(`MRaceOperator`, `MReplayInfo`), the organizer (`MOrganizer`). FINDINGS ("New routes: what each reaches", 2026-11-11)
already showed that menu variations are saturated; what is left needs *playing*: driving well enough to win.

Writing such a route by hand does not work: scripted presses cannot drive a car to a pass (2026-11-30: challenge A-1 stops
in the yellow zone and never ends; a little more throttle overshoots into the known failure). The user will play those
paths; this tool turns what they play into a pad route the gates can replay.

## Goals

- While the user plays `gt_play`, record what the game reads from the pad (buttons and the analog stick) and the
  disc pages it loads, with no effect on the game.
- Turn a recording into a `config/pad_routes/<name>.pad` that `gt_native` replays to the same screens, anchored on page
  loads like today's hand-written routes (`WAIT:seek=<offset>`), so load-time differences between machines do not
  shift the inputs.
- Check the converted route by replaying it headless and comparing the pages it reaches with the recording, and say
  plainly where it diverges.
- Both input styles work: a gamepad with its analog stick (the user's main one) and keyboard / d-pad.
- Measure what a new route adds (`tools.route_reach` against all gate routes) before wiring it into the gates.

## Non-goals

- Recording with mods loaded: gate routes run without mods, so a recording made with mods would not replay the same.
  The recorder refuses to start when mods are enabled.
- Network, Ad Hoc and USB features (two machines or a PC link; not reachable by a single-player route).
- A recording UI inside the game: a session is recorded from boot to exit; the tool trims what it does not need.
- Wiring routes into the gates automatically: a route enters the gates only after its reach is measured (existing rule:
  20 new functions against all gate routes).

## Anti-goals (a failure even if it "works")

- A route that passes the check once and flakes in the gates (exit 97 or a different screen in a later run): every
  gate failure it causes costs a verdict. The check runs the route more than once before it is accepted.
- Any game data in git: a recording and a route hold only pad values, vblank counts and disc offsets (like the existing
  `.pad` files), never RAM, frames or file contents.
- Changing the game's behaviour while recording (timing included): the recorder only observes values the kernel already
  computes.

## Constraints and facts the design rests on

- The pad reaches the game in the `sceCtrl` read HLE (`host/gt_kernel.cpp`, `0x1F803938`): host input, then
  `gt::scripted_buttons()` (GT_PAD) ORed in, then `gt::pad_filter()` (gt_play's mod pad menu); the result is what the
  game reads (`buttons`, `analog_x`, `analog_y`). Recording that final value is recording exactly the game's input.
- Pad routes count time in the pad script's vblank waits (`host/pad_script.cpp`, `gt::pad_script_vblanks()`), relative
  to the last satisfied `WAIT` (`host/pad_sequence.hpp`). The recorder must use the same clock, not the display index.
- `WAIT:seek=<offset>` is satisfied by the kernel's `sceIoLseek` on GT.VOL (GT_IO_LOG lists them with the vblank).
  Known page offsets are in FACTS § "Page loads as screen signals" and in the comments of the existing routes.
- The pad script language has digital buttons only today. Analog steering needs a new item kind.
- Two real-time runs of one route can be one game step apart for the rest of the run (FINDINGS, 2026-11-09): harmless in
  menus, a risk while driving. The check is the guard; anchors inside the drive (below) are the mitigation.
- Routes named `save_*` start from the user's finished save (a fresh copy of `game_files/UCES01245-GAMEDAT`, hash-checked);
  the others boot with an empty save directory. A recording must start from exactly the state its route will start from.
- The game reads the host's wall clock (`sceKernelLibcTime`, `gettimeofday`, and the other `system_clock::now()` uses in
  `host/gt_kernel.cpp`). Existing routes replay at any hour, but a driven race against AI cars has never been replayed, and
  the clock may seed randomness. A recorded route therefore runs on a fixed clock (design § 1b), from the recording on.
- Presses are timed in vblank waits, and a loaded machine can skip game frames (`PressLatch`): the same number of waits
  can be a different number of game steps between the real-time recording and a replay. This is the main risk for a
  driven route; the check measures it, and in-race anchors are the remedy when it shows (§ 3).
- `gt_play` runs the game the way the user plays it (NativeGE, decomp on by default), while the gates run routes in
  several modes (real time and `LCS_UNCAPPED`, `--decomp off` and `diff`). Page loads arrive at different vblanks with
  decomp on (FACTS); the anchors absorb that in menus, not inside a drive.
- The gates pass a route to `gt_native` as one environment string (`GT_PAD="$(grep -v '^#' ...)"`); Linux caps one
  environment string at about 128 KiB, and minutes of exact analog input can exceed it.

## Approaches considered

- **A. Raw recording in the host, conversion in a Python tool (chosen).** The host writes a plain event log; a tested
  tool builds and checks the route. The host part is small and the conversion can be fixed and re-run on an old
  recording without playing again.
- B. The host writes the `.pad` directly. One step less, but the conversion logic lives in C++ in gt_play, is harder to
  test, and any wrong anchor choice means playing again.
- C. Absolute frame-by-frame input from boot, no anchors. Load times differ between runs, so it desynchronises at the
  first page. Rejected.

## Design

### 1. Host: `GT_PAD_RECORD=<file>`

In `gt_play` and `gt_native` alike (gt_native makes the round trip testable without a human). When set:

- after the `sceCtrl` read computes `buttons`, `analog_x`, `analog_y` (post-filter, the values stored for the game), append
  one line whenever any of the three differs from the last line written:
  `P <vblank> <buttons hex> <x> <y>` (vblank = `gt::pad_script_vblanks()`).
- on every absolute `sceIoLseek` on GT.VOL, append `S <vblank> <offset hex>`.
- first line: a header with the format version, the build's git describe, whether a save directory was given and its
  path's basename, and whether mods are enabled. `gt_play` refuses `GT_PAD_RECORD` with mods enabled (exit with a message).
- the file is flushed often enough that a crash or a closed window keeps what was played.

### 1b. Host: `GT_FIXED_CLOCK=<unix seconds>`

When set, every guest-visible wall-clock read (`sceKernelLibcTime`, `gettimeofday`, the `sceRtc` reads and any other
`system_clock::now()` the game sees) starts at that time and advances with the emulated time instead of the host's.
`tools/record_route.sh` sets it for the recording, the route's header comment stores the value, and every replay of that
route (check, gates, probe) sets the same value. Without the variable nothing changes (existing routes and play).

### 1c. Host: `GT_PAD_FILE=<path>`

The pad script can be read from a file (same syntax, `#` comments allowed) instead of the `GT_PAD` string; `GT_PAD` keeps
working. `tools/pad_route.sh` and `tools.decomp_gate` pass routes as files, so a long recorded route has no size limit.

### 2. Pad script: analog items and holds across a wait

New item: `<vblank>:ANALOG=<x>/<y>[:<frames>]` — from `<vblank>` the stick reads (x, y) (0..255, 128 = centre) for
`<frames>` vblank waits, then returns to centre. Parsed in `pad_sequence` (CTest), applied in `pad_script` next to the
buttons; host input and GT_PAD analog combine the way buttons do (the script value wins while it is held, otherwise the
host's). Existing routes are unaffected (no analog items).

Holds across a wait: today a `WAIT` starts looking only when the presses before it have been released, and the times after
it count from the vblank where it was satisfied. A player often holds a button through a page load (the throttle through
the race start). A recorded route must replay that hold unbroken and still catch the load. The sequencer gains a way for
a press (button or analog) to stay held while the next `WAIT` looks for its signal, with a syntax only the converter
emits (the builder chooses it). Existing routes keep their exact behaviour; CTest covers both.

### 3. Tool: `tools/pad_record.py`

- `convert RECORDING --name NAME [--save]` writes `config/pad_routes/NAME.pad` (with `--save` the name gets the `save_`
  prefix the gates use to copy the user's save, and the recording's header must say it started from that save): boot
  preamble like the other routes, then
  for each anchor a `WAIT:seek=` line followed by the presses and analog items timed from that anchor. Button presses
  become `<t>:<BUTTON>:<frames>` from each down/up pair; analog becomes `ANALOG` items holding each value until the next
  change. Values are kept exact by default (determinism first); an option may merge near-identical analog runs, only if
  the check still passes with it.
- Anchors: the seeks whose offsets are in a page list (`config/pad_pages.txt`, built from FACTS and the existing routes,
  one offset per line with the page's name in a comment). Seeks not in the list are ignored (streaming and data reads
  depend on timing). The tool lists unknown offsets that look like page loads (a seek right before a pause in input)
  so new pages (a results screen) can be named and added.
- Long drives: when the gap between two anchors is long (a race), the tool reports it; adding an in-race anchor (a guest
  memory signal such as the race clock starting) is the builder's call if the check shows drift.
- Times after an anchor are computed the way the sequencer will run them: from the vblank where the `WAIT` is satisfied
  (with the hold semantics of § 2), not from the recorded seek's vblank.
- Trimming: the route keeps everything from boot to the last input that precedes the last anchor the user wants (by
  default the last anchor of the session), then a short tail; nothing in the middle of a session is ever dropped (a
  detour changes game state).
- `check NAME [--runs N]` replays the route headless with the same save setup and fixed clock as the gates, in the modes
  the gates use: real time and `LCS_UNCAPPED`, `--decomp off` and `--decomp diff` (default: each mode once, plus a second
  real-time run). Every run must reach the recording's anchored page sequence in order, run the script to its end, and
  stop without a timeout. Any run that differs from the recording fails the check, and a run that differs from another run
  is reported as a flake. The check prints the first divergence (which anchor, at what vblank, in which mode) or OK.
- `reach NAME` runs the probe (`GT_PROBE_SYMBOLS` over the undecompiled functions) on the route and prints what it adds
  against all gate routes (`tools.route_reach`), the number that decides wiring (>= 20 new).

### 4. Recording session: `tools/record_route.sh NAME [--save]`

One command for the user: prepares the save directory (a fresh copy of the user's save for `--save`, else an empty
directory), sets `GT_PAD_RECORD` and `GT_FIXED_CLOCK`, makes sure mods are off and `GT_PAD` is not set (the recorder
must see only the player's input), starts `gt_play` with `--decomp off` (the recorded run is the original's code, the
gates' reference); on exit runs `convert` and `check` and
prints the result and the next step (`reach`). The recording stays in a gitignored directory; only the `.pad` is
committed, with a comment saying what the route plays (written by whoever commits it).

### 5. Tests

- CTest: the `ANALOG` item (parse, hold, return to centre, mixed with buttons, rejected malformed values).
- pytest (TDD, >= 80 % coverage): conversion of synthetic recordings (anchors, button pairs, analog holds, unknown seeks,
  trimming), the check's comparison logic, the header refusals.
- Round trip without a human: record an existing route in `gt_native` (`GT_PAD` + `GT_PAD_RECORD`), convert it, replay
  it, and the page sequence matches. Sabotage: shift one press in the converted route and the check must fail.

## Left to the builder

- Exact names of the helpers, file layout inside `tools/` and `host/`, and the recording file's directory.
- How the host knows a seek is on GT.VOL (the same test `WAIT:seek` uses).
- The syntax of the hold-across-wait item, and the in-race anchor (a guest memory signal) if the check shows drift
  inside a drive.
- Whether `check` also compares RAM signals beyond pages (only if page anchors prove too coarse).
- The FACTS / FINDINGS entries and the AGENTS.md command line for the new tool.

## What the user does

Play 3-4 short sessions with `tools/record_route.sh`: pass a driving challenge, finish a race and watch its replay, tune a
car and race with it, anything else in the single-player game that the current routes do not reach. Each session ends
with the check's verdict; a session that does not replay is played again or dropped.
