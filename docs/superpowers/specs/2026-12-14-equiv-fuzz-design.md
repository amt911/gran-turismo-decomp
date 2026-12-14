# Differential fuzzing: verifying functions the proof cannot finish

Status: approved by the user on 2026-12-14 (approach and acceptance bar chosen in the chat); the pilot numbers below
are the spike's.

## Why

On 2026-12-14, 720 functions were still recompiled (22182 / 22902 decompiled). For 452 of them, `tools.equiv` gives
no verdict:
- 360 runs are killed while ESBMC encodes or solves the formula (exit -9). They fail even at 24 GB: the formula grows
  exponentially, so more memory does not help (`finish-december` notes, 2026-12-11 pilot: 0 of 10 at 24 GB).
- 34 runs time out.
- 50 runs stop for other reasons.

Of these functions, 310 are also out of the synthetic gate's reach (`drafts/unreach_pool.txt`), and no route calls
them. They have no way to land, so the December goal (100 %) cannot be met with the current tools.

The harness `tools.equiv` builds is a plain C++ program. Its only links to ESBMC are `__VERIFIER_nondet_uint/float`,
`__VERIFIER_assume`, `__ESBMC_assert` and `assert`. Compiled natively with libFuzzer, the same program becomes a
coverage-guided differential test: the original and the draft run from the same entry state, and their observables
are compared.

Spike, 2026-12-14:
- `08805578` (OOM in ESBMC): a real difference after 1 s. The draft tests the u32 result of `call_set_value` with
  `<= 0`, while the original uses `blez`.
- `08911B80` (PROVEN): 0 mismatches in 7.3 M runs. The sabotage was caught. 14 of the 20 branches of the original were
  covered in 60 s:
  - 4 of the missed ones are the `sc` retry of an ll/sc loop, which cannot be taken;
  - 2 are deep compares.

## Goals

- A verdict for every census UNKNOWN that has a draft. The pilot shows the speed: minutes per function, at about
  150 MB each.
- Quality bar for the new verdict **FUZZED** (user, 2026-12-14). All of these must hold:
  1. 0 mismatches over the whole run.
  2. **Every feasible branch of the original covered.** Branches covered = original branches minus the infeasible
     ones, and that must equal the total. The infeasible branches are defined below.
  3. The s0 sabotage is caught. This is the same twin the proof uses: it shows that both ends are reached and
     compared.
  4. Then the normal PR verdict: build, gates, synthetic groups and boot, as for proven batches.
- A DIFFERENT comes with a reproducer: the input file plus the failed equality. Repairs (Haiku, DeepSeek) get a
  concrete case instead of an ESBMC trace.

## Non-goals and anti-goals

- **Not a proof.** FUZZED is reported apart from PROVEN, in `config/fuzzed.txt` and `tools.progress`, and the tool
  never calls a fuzzed function proven.
- The ESBMC harness and headers do not change. Their text feeds the proof digests, and changing it would invalidate
  every recorded verdict. The fuzz build transforms copies of them.
- No new model of the game. The entry state, the call oracle, the RAM model and the preconditions stay exactly those of
  `tools.equiv`. The anti-goal is a fuzzer that passes a draft the proof model would call DIFFERENT.

## Design

### The fuzz program

`tools/equiv/fuzz.py` builds the same harness `tools.equiv` writes (decompiled source, extracted original, harness
text). It then transforms a copy of it with anchored replacements. Each anchor must match exactly once, or the
function is UNKNOWN with "fuzz: harness format changed".

The transformations:
- **RAM.** The symbolic base arrays (`base_all`, `bases[n]`) are removed. A read of an unwritten word of epoch `e`
  draws a value from the input once, and that value is reused by both runs (a lazy map). This is the same "fresh
  symbolic RAM shared by both runs" the proof models.
- **Memory checks.** The proof compares memory at one symbolic address at each call and at the exit, with the same
  exclusions. The fuzz build compares every word that either run wrote, outside the dead stack and outside the
  original's spill slots (offsets taken from `new_epoch`). The words neither run wrote come from the same lazy base,
  so they are equal.
- **Phases.** Before the decompiled run the harness marks phase 2. If the original's run exceeds the time limit
  (200 ms) or the draw budget, the input is rejected. If the decompiled run exceeds the same limits after the original
  finished, that is a mismatch: "decompiled run does not end".
- **Preconditions.** `__VERIFIER_assume(false)` rejects the input (libFuzzer return -1). `__ESBMC_assert` and
  `assert` abort, and the abort is the mismatch. A SIGFPE on the original side rejects the input.
- **Value decoding.** Each nondet value reads a selector byte, then one of:
  - a raw 32-bit word;
  - a small value;
  - a RAM pointer from 0x08800000, word aligned;
  - a special value: 0, 1, -1, 0x80000000, 0x7FFFFFFF, 2, 0xFFFF, 0x10000;
  - a recently drawn pointer plus a small offset, so that linked objects are reachable.

  Floats: raw bits or small values.

`runtime.hpp` is copied the same way: reads of `bases[epoch][w]` go to the lazy map, and every store also records the
word as dirty. Dirty words are reset between inputs, so each input costs only what it touches.

### Coverage and infeasible branches

The corpus is replayed on a `-fprofile-instr-generate -fcoverage-mapping` build. `llvm-cov export` gives the branch
counts of the function `original_<ADDR>`.

A branch is infeasible only by a pattern the tool recognises. Today there is one: the `sc` retry. `sc` sets its
register to 1, and the branch tests that register against 0. Any other branch not covered makes the verdict UNKNOWN
with the source lines listed. Adding a pattern needs a test and its reason written in this file.

### Verdicts

| Verdict | When | Recorded |
| --- | --- | --- |
| FUZZED | 0 mismatches + every feasible branch covered + sabotage caught | `recomp/analysis/equiv/<ADDR>.fuzz.json` (execs, seconds, branches, tool versions) |
| DIFFERENT | a mismatch that reproduces on the saved input | the input saved beside the record, with the message |
| UNKNOWN | branches missed, sabotage not caught, build failure, format change | the reason |

A run is `--seconds N` of fuzzing with `-use_value_profile=1` and `-timeout=5`. It is followed by 60 s of sabotage
and the coverage replay.

### Integration

- CLI:
  ```
  python -m tools.equiv.fuzz ADDRESS [--file SRC] [--seconds N]
  python -m tools.equiv.fuzz --batch LIST --summary TSV
  ```
  The LIST format is the one `tools.equiv` uses. Jobs run in a cgroup slice, as `tools.equiv` does.
- `config/fuzzed.txt`: address, `fuzz:<execs>/<branches>`, clang version, date. `tools.progress` reports
  "verified by fuzzing" apart, and `tools/verdict_scope.py` skips the file, like `config/proven.txt`.
- The ops pipeline in gt-ops (census, autobatch, landing) treats FUZZED like PROVEN for cutting batches. That wiring
  lives outside this repo.

### Testing the tool (it must fail before it counts)

- pytest (TDD, coverage ≥ 80 %) for the transformations: every anchor, a format change becomes UNKNOWN, the spill
  offsets, the infeasible-branch pattern, the coverage parser and the summary.
- Real-dump tests, skipped without the dump:
  - a PROVEN function gives FUZZED, or UNKNOWN only for coverage, and never DIFFERENT;
  - `08805578`'s draft gives DIFFERENT;
  - the s0 sabotage is caught;
  - a draft with an off-by-one gives DIFFERENT.
- Before scaling: a pilot of 20 UNKNOWN functions, plus 20 PROVEN functions run as a control. Any DIFFERENT on a
  PROVEN function stops the rollout until it is explained.

## Constraints

- clang with libFuzzer is the system clang that already builds the project. Nothing is installed. When it is missing
  the tool says so, and the verdict is UNKNOWN.
- Memory: about 150 MB per job, about 100 MB of it static RAM arrays. Jobs run in their own slice.
- The VFPU, register jumps and import stubs stay UNKNOWN, as in `tools.equiv`.

## Left to the builder

- Run length per function: start at 600 s and measure in the pilot.
- Whether the decoding needs more classes: decide from the coverage the pilot misses.
