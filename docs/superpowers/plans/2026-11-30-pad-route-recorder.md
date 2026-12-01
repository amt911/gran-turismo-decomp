# Pad Route Recorder Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Record what the game reads from the pad while the user plays `gt_play`, turn it into a `config/pad_routes/*.pad`
route anchored on page loads, and check that the route replays the same in every mode the gates use.

**Architecture:** The host writes a plain event log (`GT_PAD_RECORD`), the pad script learns analog items, holds across
a wait, routes from a file (`GT_PAD_FILE`) and a fixed guest clock (`GT_FIXED_CLOCK`), and a tested Python tool
(`tools/pad_record.py`) converts, checks and measures the reach of a recording. `tools/record_route.sh` is the user's one
command.

**Tech Stack:** C++20 host (CTest plain executables, `check()` helper), Python 3 tools (pytest, coverage >= 80 %), bash.

**Spec:** `docs/superpowers/specs/2026-11-30-pad-route-recorder-design.md` (approved by the user 2026-11-30).

## Global Constraints

- Existing routes and existing runs behave exactly as before when none of `GT_PAD_RECORD`, `GT_PAD_FILE`,
  `GT_FIXED_CLOCK`, `ANALOG` items or `+` holds are used (every existing CTest and pytest stays green unchanged, except
  the gate command strings that move from `GT_PAD=` to `GT_PAD_FILE=`).
- Nothing written by the recorder or the tool contains game data: only pad values, vblank counts, disc offsets.
- Recordings live in `recomp/analysis/recordings/` (gitignored, under `recomp/`); only `.pad` routes are committed.
- Heavy runs (build, gt_native runs, probes) go through `systemd-run --user --scope --slice=gt-heavy.slice` like
  `tools/pad_route.sh` already does; builds with clang.
- Analog values are bytes 0..255, centre 128; buttons are the PSP bit values of `pad_button_bits`.
- Time in recordings and routes is `gt::pad_script_vblanks()` (vblank waits), never the display index.
- A route is wired into the gates only when `reach` reports >= 20 new functions against all gate routes (FINDINGS rule).
- Commits in English, Conventional Commits, trailers `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>` and the
  session line.

## Review Focus

- A recording whose session never reached any listed page (only boot): `convert` must fail with a clear message, not
  write an empty route. Test in Task 5.
- A button held across two consecutive anchors (throttle through race start and results): the hold must be split at each
  anchor, never lost. Test in Task 5.
- The window closed mid-press (last `P` line has buttons down, no release): the converter ends the press at the last
  recorded vblank. Test in Task 5.
- A truncated last line (crash while writing): the parser ignores an incomplete final line and says so. Test in Task 5.
- `GT_PAD_FILE` pointing at a missing file: the run fails loudly (non-zero exit, message), never runs with no script.
  Test in Task 1.

---

### Task 1: Routes from a file (`GT_PAD_FILE`)

**Files:**
- Modify: `host/pad_sequence.hpp`, `host/pad_sequence.cpp` (add `strip_pad_comments`)
- Modify: `host/pad_script.cpp:49-56` (read `GT_PAD_FILE` when set, else `GT_PAD`)
- Modify: `tools/pad_route.sh:15` (export `GT_PAD_FILE="$file"` instead of `GT_PAD="$(grep ...)"`)
- Modify: `tools/decomp_gate.py` (every `GT_PAD="$(grep -v '^#' config/pad_routes/{route}.pad)"` becomes
  `GT_PAD_FILE=config/pad_routes/{route}.pad`)
- Test: `host/tests/pad_sequence_test.cpp`, `tools/tests/test_decomp_gate.py`

**Interfaces:**
- Produces: `std::string gt::strip_pad_comments(const std::string &text)` — drops every line whose first non-blank
  character is `#`, keeps the rest verbatim.
- Produces: env `GT_PAD_FILE=<path>`; when both are set, `GT_PAD_FILE` wins; unreadable file → message on stderr and
  `std::exit(2)`.

- [ ] **Step 1: Failing tests.** CTest: `strip_pad_comments("# a\n3300:START,\n  # b\nWAIT:seek=0x1,")` equals
  `"3300:START,\nWAIT:seek=0x1,"` (newline handling: removed lines vanish entirely); pytest: `route_shell(..., "full", ...)`
  for `race` contains `GT_PAD_FILE=config/pad_routes/race.pad` and does not contain `GT_PAD="`; same for `synth` and `fast`.
- [ ] **Step 2: Run** `cmake --build build -j4 --target pad_sequence_tests && ctest --test-dir build -R pad_sequence`
  and `.venv/bin/pytest tools/tests/test_decomp_gate.py -q` — both FAIL.
- [ ] **Step 3: Implement** the helper, the env read (file contents through `strip_pad_comments`, then the existing
  `parse_pad_script`), and the two command builders.
- [ ] **Step 4: Run** both test commands — PASS. Then `tools/pad_route.sh buy 300 recomp/analysis/rt_buy --decomp off`
  exits 0 with `script done` in `run.log` (the file path works end to end), and
  `GT_PAD_FILE=/nonexistent build/gt_native --max-seconds 5 --decomp off` exits 2 with a message naming `GT_PAD_FILE`.
- [ ] **Step 5: Commit** `feat(host): pad routes from a file (GT_PAD_FILE)`.

### Task 2: Analog items and holds across a wait

**Files:**
- Modify: `host/pad_sequence.hpp`, `host/pad_sequence.cpp`
- Modify: `host/pad_script.hpp`, `host/pad_script.cpp` (expose the analog value)
- Modify: `host/gt_kernel.cpp` (sceCtrl read, ~line 4440: scripted analog overrides the host's while held)
- Test: `host/tests/pad_sequence_test.cpp`

**Interfaces:**
- Syntax (fixed by this plan): `<vblank>:ANALOG=<x>/<y>[:<frames>]` and a trailing `+` on any press item
  (`<vblank>:CROSS:600+`, `<vblank>:ANALOG=200/128:30+`). `+` = the next `WAIT` looks for its signal while this press is
  still held (today a WAIT starts looking only after earlier presses are released); the press ends at its own absolute
  end (start + frames) regardless of when the WAIT is satisfied.
- Produces in `PadStep`: `bool analog{}; std::uint8_t ax{128}, ay{128}; bool through_wait{};`
- Produces in `PadSequencer`: `bool analog_held() const; std::uint8_t analog_x() const; std::uint8_t analog_y() const;`
  (the latest-starting active analog press wins when two overlap).
- Produces in `pad_script.hpp`: `bool scripted_analog(std::uint8_t &x, std::uint8_t &y);` — true and the values while a
  script analog press is held.
- Parse errors: x or y outside 0..255, missing `/`, `ANALOG` without `=` → `PadParse::error` names the item.

- [ ] **Step 1: Failing tests** (CTest, same `World` fake): `"100:ANALOG=200/64:10"` → at tick 105 `analog_held()` and
  (200, 64), at tick 111 not held; `"100:ANALOG=300/1"` → parse error mentioning `ANALOG`; with
  `"10:CROSS:50+,WAIT:seek=0x2"` and a seek of 0x2 at vblank 20, the wait is satisfied at 20 and CROSS is still pressed
  at 40 and released at 61; without `+` (`"10:CROSS:50,WAIT:seek=0x2"`, same seek) the wait is satisfied only after 60
  (existing behaviour, asserted unchanged); an analog press and a CROSS press overlapping both report.
- [ ] **Step 2: Run** `ctest --test-dir build -R pad_sequence` — FAIL.
- [ ] **Step 3: Implement** parsing (item kinds), the sequencer (`Active` carries analog values and `through_wait`;
  waiting begins when every active press not marked `through_wait` has ended), `scripted_analog`, and the kernel merge
  (`if (gt::scripted_analog(x, y)) { analog_x = x; analog_y = y; }` before the pad filter).
- [ ] **Step 4: Run** CTest — PASS; `tools/pad_route.sh challenge 300 recomp/analysis/rt_ch --decomp off` still exits 0
  (existing route unaffected).
- [ ] **Step 5: Commit** `feat(host): analog pad items and presses held through a wait`.

### Task 3: Fixed guest clock (`GT_FIXED_CLOCK`)

**Files:**
- Create: `host/guest_clock.hpp` (header-only)
- Modify: `host/gt_kernel.cpp:5907-5925` (UtilsForUser `0x27CC57F0` and `0x71EC4271`, the two host wall-clock reads)
- Test: `host/tests/guest_clock_test.cpp` (new CTest executable, registered in `CMakeLists.txt` like `pad_sequence_tests`)

**Interfaces:**
- Produces: `std::uint64_t gt::guest_unix_microseconds(std::optional<std::uint64_t> fixed_unix_seconds,
  std::uint64_t virtual_us, std::uint64_t host_unix_us)` — `fixed ? fixed * 1'000'000 + virtual_us : host_unix_us`.
- Produces: `std::optional<std::uint64_t> gt::fixed_clock_from_env()` — parses `GT_FIXED_CLOCK` (decimal unix seconds),
  empty/absent → nullopt, garbage → message on stderr and `std::exit(2)`.
- Note: sceRtc is already deterministic (2009-10-01 + virtual time, `rtc_now_ticks`), so only these two calls change.

- [ ] **Step 1: Failing test:** `guest_unix_microseconds(1700000000, 2500000, 9)` == `1700000002500000`;
  `guest_unix_microseconds(std::nullopt, 2500000, 9)` == `9`.
- [ ] **Step 2: Run** `ctest --test-dir build -R guest_clock` — FAIL (target missing).
- [ ] **Step 3: Implement** the header and use it in both HLEs (virtual time = the kernel's `virtual_time_us`).
- [ ] **Step 4: Run** CTest — PASS.
- [ ] **Step 5: Commit** `feat(host): fixed guest wall clock for recorded routes (GT_FIXED_CLOCK)`.

### Task 4: The recorder (`GT_PAD_RECORD`)

**Files:**
- Create: `host/pad_record.hpp`, `host/pad_record.cpp`
- Modify: `host/gt_kernel.cpp` (sceCtrl read: after the pad filter, `gt::pad_record_pad(gt::pad_script_vblanks(),
  buttons, analog_x, analog_y)`)
- Modify: `host/pad_script.cpp` (`pad_script_note_seek`: also `gt::pad_record_seek(pad_script_vblanks(), offset)`)
- Modify: `host/frontend.hpp`, `host/play_backends.cpp`, `host/headless_backends.cpp`, `host/main.cpp`
  (`frontend_load_mods` returns the number of mods loaded; `main` exits 2 with a message when `GT_PAD_RECORD` is set and
  that number is > 0; it also exits 2 when `GT_PAD`/`GT_PAD_FILE` is set unless `GT_PAD_RECORD_ALLOW_SCRIPT=1`)
- Modify: `CMakeLists.txt` (add `host/pad_record.cpp` to the game targets; `pad_record_tests` CTest executable)
- Test: `host/tests/pad_record_test.cpp`

**Interfaces:**
- Produces: `class gt::PadRecorder { explicit PadRecorder(std::ostream &out, const std::string &header);
  void pad(std::uint64_t vblank, std::uint32_t buttons, std::uint8_t x, std::uint8_t y); void seek(std::uint64_t vblank,
  std::uint64_t offset); };` — writes the header line `# gt-pad-record 1 <header>` once; `pad` writes
  `P <vblank> <buttons as 8 hex digits> <x> <y>` only when any value differs from the last written (first call always);
  `seek` writes `S <vblank> 0x<offset hex>`; flushes every line.
- Produces: `void gt::pad_record_pad(...)`, `void gt::pad_record_seek(...)` — no-ops unless `GT_PAD_RECORD` is set;
  the header carries `git describe` (compile-time `GT_GIT_DESCRIBE` if the build defines one, else `unknown`),
  `save=<basename of GT_SAVEDATA_DIR or none>`, `clock=<GT_FIXED_CLOCK or none>`, `decomp=<mode>`.

- [ ] **Step 1: Failing tests:** three `pad` calls with the same values then one change produce exactly two `P` lines;
  `seek(50, 0x1fa48900)` → `S 50 0x1fa48900`; header written once and first.
- [ ] **Step 2: Run** `ctest --test-dir build -R pad_record` — FAIL.
- [ ] **Step 3: Implement** the class, the env-gated globals and the hooks; the refusals in `main`.
- [ ] **Step 4: Run** CTest — PASS; `GT_PAD_RECORD=/tmp/claude-1000/r.txt GT_PAD_RECORD_ALLOW_SCRIPT=1
  tools/pad_route.sh buy 300 recomp/analysis/rt_rec --decomp off` writes a file starting with `# gt-pad-record 1` that
  contains `S` lines with the buy route's page offsets.
- [ ] **Step 5: Commit** `feat(host): record the pad input and page loads (GT_PAD_RECORD)`.

### Task 5: `tools/pad_record.py convert` and the page list

**Files:**
- Create: `config/pad_pages.txt` (one `0x<offset> <page name>` per line, from FACTS § "Page loads as screen signals" and
  the comments of `config/pad_routes/*.pad`)
- Create: `tools/pad_record.py`
- Test: `tools/tests/test_pad_record.py`

**Interfaces:**
- Produces: `@dataclass Recording: header: dict[str, str]; pads: list[tuple[int, int, int, int]];
  seeks: list[tuple[int, int]]; truncated: bool` and `parse_recording(text: str) -> Recording`.
- Produces: `load_pages(text: str) -> dict[int, str]`.
- Produces: `convert(rec: Recording, pages: dict[int, str], name: str, save: bool) -> ConvertResult` with
  `ConvertResult(route_name: str, text: str, anchors: list[int], unknown_pages: list[int])`; `route_name` is
  `save_<name>` when `save` (and `convert` raises `ValueError` if `save` and the header says `save=none`, or the reverse).
- CLI: `.venv/bin/python -m tools.pad_record convert RECORDING --name NAME [--save]` writes
  `config/pad_routes/<route_name>.pad` (header comment: what was recorded, clock value, anchors with page names) and prints
  the unknown pages.
- Conversion rules (from the spec):
  - Boot preamble: presses before the first anchor keep absolute vblanks.
  - After each anchor at recorded vblank `A`: `WAIT:seek=0x<offset>` then items timed `t = v - A`. The replay's WAIT is
    satisfied at the seek itself because presses that span it carry `+`.
  - A button down at `d` and up at `u` becomes `<t(d)>:<BUTTON>:<u-d>`. If an anchor `A` lies in `(d, u)`, emit
    `<t(d)>:<BUTTON>:<A-d>+` before the WAIT and `0:<BUTTON>:<u-A>` after it, repeated per anchor crossed.
  - Analog: each recorded (x, y) that is not centre becomes an `ANALOG=<x>/<y>:<n>` item held until the next analog change
    (n = vblanks to the next `P` line that changes x or y), split at anchors the same way.
  - Anchors are only seeks whose offset is in `pages`. Two seeks of the same page within 30 vblanks count once.
  - Unknown pages: offsets not in `pages` that are followed by >= 120 vblanks without a pad change.
  - Trimming: drop everything after the last anchor's last press + 600 vblanks.
  - Raises `ValueError("no listed page reached")` when there is no anchor.

- [ ] **Step 1: Failing tests** (synthetic recordings as strings):
  `test_simple_press` (`P 100 4000 128 128` / `P 106 0 128 128` before any seek → `100:CROSS:6`);
  `test_anchor_times` (seek of a listed page at 500, press at 520..530 → `WAIT:seek=0x...` then `20:CROSS:10`);
  `test_hold_split_across_anchor` (CROSS down 480..560, anchor 500 → `...:CROSS:20+`, WAIT, `0:CROSS:60`);
  `test_hold_across_two_anchors`; `test_analog_hold` (x=200 from 600 to 640 → `ANALOG=200/128:40`);
  `test_unclosed_press_at_end`; `test_truncated_last_line` (`truncated` true, parse continues);
  `test_no_anchor_raises`; `test_save_prefix_and_mismatch`; `test_unknown_page_reported`; `test_trim_tail`;
  `test_duplicate_seek_within_30_counts_once`.
- [ ] **Step 2: Run** `.venv/bin/pytest tools/tests/test_pad_record.py -q` — FAIL.
- [ ] **Step 3: Implement** the module and `config/pad_pages.txt`.
- [ ] **Step 4: Run** the tests — PASS; `--cov=tools.pad_record` >= 80 %.
- [ ] **Step 5: Commit** `feat(tools): convert a pad recording into a route (tools.pad_record convert)`.

### Task 6: `check` and `reach`

**Files:**
- Modify: `tools/pad_record.py`
- Test: `tools/tests/test_pad_record.py`

**Interfaces:**
- Consumes: `tools/pad_route.sh ROUTE SECONDS OUTDIR [gt_native args]` (writes `OUTDIR/run.log`, `OUTDIR/run.exit`),
  `tools.route_reach` (`--baseline LOG... --new NAME=LOG`).
- Produces: `MODES = (("rt_off", {}, "off"), ("uncapped_off", {"LCS_UNCAPPED": "1"}, "off"),
  ("rt_diff", {}, "diff"), ("rt_off_2", {}, "off"))` and
  `compare_run(log: str, exit_code: int, anchors: list[int]) -> str | None` (None = OK, else the first divergence:
  missing anchor and its index, a timeout, no `script done`).
- Produces: `check(route: str, anchors: list[int], fixed_clock: int, save: bool, runner=run_route) -> list[tuple[str, str | None]]`
  (one entry per mode; `runner` injectable for tests); CLI `check NAME` reads the anchors and clock from the route's
  header comment and exits non-zero on any divergence or flake.
- Produces: CLI `reach NAME`: writes the undecompiled-functions probe list (functions.tsv minus registered), makes any
  missing baseline probe log of the gate routes once (`recomp/analysis/probe_base_<route>.log`), runs the probe on NAME,
  prints `tools.route_reach`'s summary and `WIRE` when new >= 20 else `DO NOT WIRE`.
- Every run sets `GT_PAD_LOG=1`, `GT_FIXED_CLOCK` from the route header, a fresh save dir (copy for `save_*`, empty else).

- [ ] **Step 1: Failing tests:** `compare_run` OK on a log with the anchors in order and `script done`; reports
  `anchor 2 (0x...) not reached` when one is missing; reports exit 97 as a timeout; `check` with a fake runner returning
  one divergent mode returns that mode's message and the CLI exits 1.
- [ ] **Step 2: Run** the tests — FAIL.
- [ ] **Step 3: Implement** `compare_run`, `check`, `run_route`, `reach`.
- [ ] **Step 4: Run** the tests — PASS (coverage >= 80 %).
- [ ] **Step 5: Commit** `feat(tools): check a recorded route in every gate mode and measure its reach`.

### Task 7: The session script, the round trip and the docs

**Files:**
- Create: `tools/record_route.sh`
- Create: `tools/tests/test_record_route_roundtrip.sh` (manual/heavy, not in pytest; documented)
- Modify: `AGENTS.md` (Commands: the three new commands), `docs/agents/runtime-verification.md` (how to record a route),
  `docs/FINDINGS.md` (the "hold across a wait" and "GT_PAD size" facts), `.gitignore` if `recomp/analysis/recordings/`
  is not already covered by `recomp/`.

**Interfaces:**
- `tools/record_route.sh NAME [--save]`: fresh save dir (copy of `game_files/UCES01245-GAMEDAT` for `--save`, else
  empty), `GT_MODS_DIR` = an empty directory, `GT_PAD`/`GT_PAD_FILE` unset, `GT_FIXED_CLOCK=$(date +%s)`,
  `GT_PAD_RECORD=recomp/analysis/recordings/NAME-<timestamp>.txt`, runs `build/gt_play --decomp off`; on exit runs
  `convert` then `check`, prints the result and the `reach` command to run next.

- [ ] **Step 1: Round trip (sabotage first):** record the `challenge` route headless (`GT_PAD_FILE` + `GT_PAD_RECORD` +
  `GT_PAD_RECORD_ALLOW_SCRIPT=1`), convert it as `rt_challenge`, shift one press by 600 vblanks in the converted file
  and run `check` — it must FAIL; restore it and run `check` — it must pass in all four modes.
- [ ] **Step 2: Write** `record_route.sh` and the docs.
- [ ] **Step 3: Run** `.venv/bin/pytest --cov --cov-fail-under=80 -q` and `ctest --test-dir build` — all pass.
- [ ] **Step 4: Commit** `feat(tools): record_route.sh, a pad route recorded while playing`.
