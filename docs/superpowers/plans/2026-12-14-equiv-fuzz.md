# Differential fuzzing (tools.equiv.fuzz) Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Give a FUZZED / DIFFERENT / UNKNOWN verdict to drafts whose ESBMC proof cannot finish. The verdict comes from
libFuzzer running natively over the same harness `tools.equiv` builds.

**Architecture:**
- A pure-text module turns the `tools.equiv` harness and `runtime.hpp` into fuzz copies, using anchored replacements.
- A C++ runtime supplies the nondet values, the lazy RAM, the full-memory compares and the libFuzzer entry.
- A driver module builds three binaries per function (plain, sabotage, coverage), runs them, reads the coverage with
  `llvm-cov export`, and records the verdict.
- ESBMC's harness text and headers are never changed.

**Tech Stack:** Python 3 (pytest), system clang++ with `-fsanitize=fuzzer`, `llvm-profdata` and `llvm-cov`.

**Spec:** `docs/superpowers/specs/2026-12-14-equiv-fuzz-design.md`

**Spike (reference, not committed):** `/tmp/claude-1000/s/778563016476/scratchpad/fz/`, files `fuzz_main.cpp`,
`fuzz_decl.hpp`, `patch.py`, `gen.py` and `spike.sh`. It worked on 08805578 (DIFFERENT) and 08911B80 (no mismatch,
sabotage caught).

## Global Constraints

- FUZZED bar:
  - 0 mismatches;
  - every feasible branch of `original_<ADDR>` covered;
  - sabotage (`-DEQUIV_SABOTAGE`) caught within 60 s.
- Infeasible branches: only the `sc` retry pattern, where the register is set to `1u` and the branch then tests it
  against `0u`.
- Each replacement anchor matches exactly once, or the function is UNKNOWN with the reason
  `fuzz: harness format changed (<anchor name>)`. The call anchors are optional only when the harness has no
  `new_epoch`.
- Time limits per input:
  - 200 ms wall clock, set with `setitimer`;
  - 200 000 draws.

  A hit in phase 1 (the original's run) rejects the input. A hit in phase 2 (the decompiled run) is the mismatch
  `decompiled run does not end`.
- Defaults: `--seconds 600`, `-use_value_profile=1`, `-timeout=5`, sabotage run 60 s.
- Records go to `recomp/analysis/equiv/<ADDR>.fuzz.json`. Reproducer: `recomp/analysis/equiv/<ADDR>/fuzz-crash.bin`.
- `config/fuzzed.txt` line format: `ADDRESS<TAB>fuzz:<execs>/<branches><TAB><clang version><TAB><date>`.
- Never write FUZZED into `config/proven.txt`. Never touch `tools/equiv/harness.py` output, nor the headers under
  `tools/equiv/include/`.

## Review Focus

1. **Leaf harness.** A function with no calls has no `new_epoch`, no `probe[k]` and no call check. The transform must
   accept it and keep the exit compare. Test: `test_transform_leaf_harness`.
2. **Hang on the decompiled side.** A draft that never ends while the original ends must be DIFFERENT, not a rejected
   input. Test: `test_decompiled_hang_is_different`.
3. **Long loop in the original on random memory.** Rejected inputs, never a mismatch, never a stuck fuzzer. Test:
   `test_original_long_loop_is_rejected`.
4. **The coverage parser and llvm-cov naming.** `llvm-cov export` names the function by its mangled or qualified
   name. The parser matches `original_<ADDR>` as a substring of the demangled name, and fails loudly when there is no
   match. Test: `test_branch_counts_by_substring` and `test_branch_counts_missing_function`.
5. **A mismatch that does not reproduce.** A crash file whose replay passes, for example a timer race, must be
   UNKNOWN, not DIFFERENT. Test: `test_unreproduced_crash_is_unknown`.

---

### Task 1: Share program building between prove() and the fuzzer

**Files:**
- Modify: `tools/equiv/__main__.py` (`prove`, lines ~235-288)
- Test: `tools/tests/test_equiv_cli.py` (the existing tests must stay green)

**Interfaces:**
- Produces: `build_program(address: int, repo: Path, recomp: Path, file: Path | None, sabotage: bool) -> Program | Verdict`
  in `tools/equiv/__main__.py`.
  - `Program` is a dataclass with these fields: `program: str`, `includes: list[Path]`, `work: Path`,
    `symbol: str`, `float_operations: bool`, `digest: str`, `falls_into: tuple[int, ...]`.
  - On the early UNKNOWN exits it returns a `Verdict`: import stub, locate error, not in functions.tsv, no unit, and
    unsupported.
  - `prove()` calls it, and keeps its resume, check and falls-into logic unchanged.

- [ ] **Step 1:** Run `.venv/bin/pytest tools/tests/test_equiv_cli.py tools/tests/test_equiv_real.py -q`. Note the
  pass count.
- [ ] **Step 2:** Extract `build_program`. Harness text and digest must stay byte-identical.
- [ ] **Step 3:** Rerun the same tests. Expected: same pass count, and no digest change in
  `test_equiv_cli` resume tests.
- [ ] **Step 4:** Commit `refactor(tools): share tools.equiv program building`.

### Task 2: Text transforms (harness and runtime.hpp)

**Files:**
- Create: `tools/equiv/fuzz_transform.py`
- Test: `tools/tests/test_equiv_fuzz_transform.py`

**Interfaces:**
- Produces:
  - `class FormatChanged(Exception)`;
  - `transform_harness(text: str) -> str`;
  - `transform_runtime(text: str) -> str`;
  - `spill_offsets(text: str) -> list[int]`;
  - `infeasible_branch_lines(code: str) -> set[int]`, which gives the 1-based line numbers of `sc`-retry `if`
    statements in the harness text.
- What `transform_harness` emits:
  - the spike's replacements (`patch.py`);
  - `const std::uint32_t equiv_fuzz_spill[] = {...}; const unsigned equiv_fuzz_nspill = N;`;
  - `equiv_fuzz_phase(2);` before the decompiled call (anchor: `psprecomp::AllegrexContext cd = c0;`);
  - a `void equiv_fuzz_reset_harness()` that zeroes `ko`, `kd`, `equiv_explicit_args`, `equiv_explicit_fargs`,
    `d_last` and `d_flast`.

- [ ] **Step 1: Failing tests.** Build harness text with `tools.equiv.harness.make_harness` on the small `Extracted`
  fixtures that `test_equiv_harness.py` uses: one with calls, one leaf.
  - `test_transform_removes_symbolic_bases`: no `base_all`, no `equiv::bases[` assignment, no `exit_probe`, no
    `raw_word(probe`.
  - `test_transform_call_compares`: `equiv_fuzz_snapshot(k, *rt.mem.ram, ctx.gpr[29]);` and
    `equiv_fuzz_compare(k, *rt.mem.ram, callee.gpr[29]);` are each present once.
  - `test_transform_leaf_harness`: no exception, and `equiv_fuzz_compare_exit(mo, md);` is present.
  - `test_spill_offsets`: `[16, 20, ...]` equals the `keepN` offsets of the fixture.
  - `test_format_change_raises`: remove the exit check line from the input, and `FormatChanged` names the anchor.
  - `test_transform_runtime`: on the real `tools/equiv/include/psprecomp/runtime.hpp`, `bases[epoch][w]` is replaced
    twice by `equiv_fuzz_base(epoch, w)`, and `equiv_fuzz_touch(stamp, w);` follows the stamp store once.
  - `test_infeasible_sc_pattern`: a code snippet with `gpr_2 = (1u);` followed by
    `{ const bool branch_taken = gpr_2 == 0u;` and then `if (branch_taken)` gives the `if` line. A snippet with
    `gpr_2 = (gpr_4);` gives an empty set.
- [ ] **Step 2:** Run `.venv/bin/pytest tools/tests/test_equiv_fuzz_transform.py -q`. Expected: ImportError, so FAIL.
- [ ] **Step 3:** Implement with `re` and per-anchor `count == 1` checks. Port the anchors from `patch.py`.
- [ ] **Step 4:** Run the tests. Expected: PASS.
- [ ] **Step 5:** Commit `feat(tools): fuzz transforms of the tools.equiv harness`.

### Task 3: The C++ fuzz runtime

**Files:**
- Create: `tools/equiv/fuzz_include/equiv_fuzz_decl.hpp` (forward declarations, force-included)
- Create: `tools/equiv/fuzz_include/equiv_fuzz_main.cpp`. It ports the spike's `fuzz_main.cpp` and adds:
  - `equiv_fuzz_phase(int)`;
  - a timeout or draw budget in phase 2 that prints `MISMATCH decompiled run does not end` and aborts;
  - a SIGFPE in phase 2 that is a mismatch, and in phase 1 a reject;
  - `equiv_fuzz_reset_harness()` called per input.
- Test: `tools/tests/test_equiv_fuzz_runtime.py`. It needs clang++, libFuzzer and lcs-recomp; otherwise skip.

**Interfaces:**
- Consumes: the Task 2 transform output.
- Produces: `fuzz.build(program_dir: Path, includes: list[Path], kind: Literal["plain", "sabotage", "coverage"]) -> Path`.
  It is defined in Task 4, and these tests call it through a small helper in the test file until Task 4 lands.
- Synthetic pairs, written like the `test_equiv_harness.py` fixtures, each built and fuzzed for 20 s:
  - `test_equal_pair_no_mismatch`: same body on both sides, no crash file;
  - `test_off_by_one_is_found`: the decompiled side stores `v + 1`, and the crash output contains `equiv:` or
    `MISMATCH`;
  - `test_decompiled_hang_is_different`: the decompiled side runs `for (;;) {}` behind an input-dependent branch, and
    the output contains `decompiled run does not end`;
  - `test_original_long_loop_is_rejected`: the original loops `word(rt, a0)` times with an equal draft, and there is
    no crash;
  - `test_sabotage_caught`: the equal pair built with `-DEQUIV_SABOTAGE` crashes.
- [ ] **Step 1:** Write the tests. Run them. Expected: FAIL, because the files do not exist.
- [ ] **Step 2:** Write the two runtime files.
- [ ] **Step 3:** Run the tests. Expected: PASS.
- [ ] **Step 4:** Commit `feat(tools): libFuzzer runtime for tools.equiv harnesses`.

### Task 4: Driver, verdict, records, CLI

**Files:**
- Create: `tools/equiv/fuzz.py` (module runnable as `python -m tools.equiv.fuzz`)
- Create: `config/fuzzed.txt`, a header comment only, in the same style as `config/proven.txt`.
- Test: `tools/tests/test_equiv_fuzz.py`

**Interfaces:**
- Consumes:
  - `build_program` (Task 1);
  - `transform_harness`, `transform_runtime`, `infeasible_branch_lines` and `FormatChanged` (Task 2);
  - the runtime files (Task 3).
- Produces:
  - `FuzzVerdict` is a dataclass with these fields: `verdict: Literal["FUZZED", "DIFFERENT", "UNKNOWN"]`,
    `reason: str`, `execs: int`, `seconds: float`, `branches: int`, `covered: int`, `missed_lines: list[int]`,
    `sabotage_caught: bool`.
  - `branch_counts(export_json: dict, address: int) -> list[tuple[int, int, int]]` returns
    `(line, true_count, false_count)` for each branch of the function whose name contains `original_<ADDR>`. It
    raises `LookupError` when no function matches.
  - `decide(mismatch: str | None, reproduced: bool, branches, infeasible: set[int], sabotage_caught: bool) -> FuzzVerdict`.
  - `fuzz_function(address, repo, recomp, file, seconds) -> FuzzVerdict`.
  - `main(argv) -> int` has the flags `ADDRESS`, `--file`, `--seconds`, `--batch LIST`, `--summary TSV`,
    `--resume` and `--slice` (default `gt-heavy.slice`). Exit code: 0 FUZZED, 1 DIFFERENT, 2 UNKNOWN; a batch
    exits 0.
  - Summary TSV columns: `ADDRESS VERDICT EXECS SECONDS reason`.
- [ ] **Step 1: Failing tests.**
  - `test_branch_counts_by_substring`: a fixture export JSON with the name `_ZN12_GLOBAL__N_117original_08911B80E...`
    and two branches gives two tuples.
  - `test_branch_counts_missing_function`: raises `LookupError`.
  - `test_decide_fuzzed`: no mismatch, all branches covered except the infeasible lines, sabotage caught, so
    FUZZED.
  - `test_decide_missed_branch_unknown`: one feasible branch with `false_count == 0` gives UNKNOWN whose reason has
    `branches` and the line.
  - `test_decide_sabotage_not_caught`: UNKNOWN with `sabotage not caught`.
  - `test_unreproduced_crash_is_unknown`: a mismatch with `reproduced=False` gives UNKNOWN.
  - `test_decide_different`: a reproduced mismatch gives DIFFERENT, with the message in the reason.
  - `test_cli_batch_summary`: monkeypatch `fuzz_function`. Two LIST lines give two TSV rows, and `--resume` skips a
    row already in the summary.
- [ ] **Step 2:** Run the tests. Expected: FAIL.
- [ ] **Step 3:** Implement.
  - Build the three binaries with clang++ inside `systemd-run --scope --slice`.
  - Fuzz in `<work>/fuzz-corpus`.
  - On a crash, replay `./fuzz <crash>` once to set `reproduced`.
  - Run the sabotage for 60 s.
  - Replay the coverage build with `-runs=0 corpus`, then `llvm-profdata merge` and `llvm-cov export -format=text`.
  - Write the record JSON and the crash file.
  - A missing clang or libFuzzer gives UNKNOWN `fuzz: clang++ -fsanitize=fuzzer unavailable`.
- [ ] **Step 4:** Run the tests. Expected: PASS. Then run `.venv/bin/pytest --cov=tools/equiv -q`. Expected:
  coverage ≥ 80 % for the new modules.
- [ ] **Step 5:** Commit `feat(tools): tools.equiv.fuzz verdicts (FUZZED/DIFFERENT/UNKNOWN)`.

### Task 5: Reporting, scope, docs, real-dump checks

**Files:**
- Modify:
  - `tools/progress.py`: `load_fuzzed`, `--fuzzed config/fuzzed.txt`, and the line `verified by fuzzing: N`;
  - `tools/verdict_scope.py`: SKIP gets `config/fuzzed.txt`;
  - `docs/agents/decomp-workflow.md`: one paragraph next to the proof paragraph;
  - `docs/FINDINGS.md`: the spike's 08805578 `blez` finding.
- Test:
  - `tools/tests/test_progress.py`: `test_report_fuzzed_apart`;
  - `tools/tests/test_verdict_scope.py`: `config/fuzzed.txt` is skipped;
  - `tools/tests/test_equiv_fuzz_real.py`, skipped without the dump and drafts:
    - 08911B80 (PROVEN) is never DIFFERENT;
    - the 08805578 draft (`GT_EQUIV_DRAFTS`) is DIFFERENT;
    - the sabotage is caught.
- [ ] **Step 1:** Write the tests. Run them. Expected: FAIL.
- [ ] **Step 2:** Implement.
- [ ] **Step 3:** Run the full `.venv/bin/pytest --cov --cov-fail-under=80 -q`. Expected: PASS.
- [ ] **Step 4:** Commit `feat(tools): report fuzzed functions apart; docs`.

### Task 6: Pilot and PR

- [ ] Run `tools.equiv.fuzz --batch` on 20 census UNKNOWN functions and on 20 PROVEN controls, `--seconds 600`, in
  `eqfz.slice`.
  - Any DIFFERENT on a control stops the rollout: explain it first.
- [ ] Put the pilot table in the PR body (verdicts, coverage, time). Open the PR with "How to test manually", then
  queue its verdict.
