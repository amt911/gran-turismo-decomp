# Formal Equivalence Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** `python -m tools.equiv ADDRESS` proves a decompiled function equal to its recompiled original for all inputs
(PROVEN / DIFFERENT / UNKNOWN), so functions no route reaches can be verified.

**Architecture:** The original is extracted from the recompiler's labelled output and rewritten into a plain C++
function. The decompiled source is compiled unchanged against verification headers. A generated product harness runs
both on one symbolic entry state, with calls through a shared oracle, and asserts the gate's observables equal. A
bounded model checker (ESBMC or CBMC, chosen in Task 0) decides it.

**Tech Stack:** Python 3 (tools, pytest), C++20 (verification headers, harness), ESBMC or CBMC (pinned release binary
fetched by `tools/setup.sh`).

**Spec:** `docs/superpowers/specs/2026-12-03-formal-equivalence-design.md` (PR #1374; read it with this plan)

## Global Constraints

- The equivalence is the gate's (`host/diff_compare.hpp` `first_difference`): return registers by `ReturnKind`
  (Void none; Word v0; DoubleWord v0+v1; Float f0), callee-saved s0-s7 (gpr 16-23), sp (29), fp (30), ra (31), every
  RAM byte outside the dead stack below the entry sp. Caller-saved temporaries never count.
- The reference is the recompiler's output (`recomp/generated/generated_unit_*.cpp`), never a lifter of ours.
- A construct the tool does not support is UNKNOWN with a reason, never PROVEN.
- Defaults: loop unwind 8, timeout 300 s per function. Exit codes: 0 PROVEN, 1 DIFFERENT, 2 UNKNOWN.
- Verdict file: `recomp/analysis/equiv/<ADDR>.json` with keys `address, verdict, complete, unwind, tool, tool_version,
  seconds, reason, counterexample`.
- Tools pinned in `tools/setup.sh` (version + sha256), never vendored. Heavy runs inside `gt-heavy.slice`.
- Nothing game-derived committed: unit tests use synthetic fixtures; checks on real functions skip when `recomp/` is
  absent. Python reading game data runs with `-I`.
- `tools/` code is TDD with pytest, coverage ≥ 80 % (`.venv/bin/pytest --cov --cov-fail-under=80`).

## Review Focus

1. Entry ra equal to an address inside the function: the harness must assume ra outside [start, end), or a return
   would be mistaken for a jump. Test in Task 3.
2. A decompiled file that uses a helper from another file or header the verification headers do not provide: UNKNOWN
   with the compiler's message, not a crash. Test in Task 4.
3. Tool binary missing or not executable: UNKNOWN "tool not installed", not an exception. Test in Task 4.
4. A solver that runs past the timeout: the process group is killed and the verdict is UNKNOWN "timeout", with no
   process left behind. Test in Task 4.
5. A multi-megabyte counterexample trace: the JSON stays valid and the stored trace is truncated (64 KiB). Test in
   Task 4.

---

### Task 0: Spike — pick the model checker (throwaway, stop condition)

**Files:**
- Scratch only (`/tmp/claude-1000/equiv-spike/`), nothing committed except:
- Modify: `tools/setup.sh` (pin the chosen tool), `docs/FINDINGS.md` (the result)

- [ ] **Step 1:** Fetch pinned release binaries of ESBMC and CBMC into `tools/esbmc/` and `tools/cbmc/` (gitignored).
  Record the version and sha256 of each.
- [ ] **Step 2:** Pick 3 decompiled functions verified by routes:
  - one loop-free and without calls;
  - one with a loop;
  - one with a `call_guest`-family call.

  By hand, write their originals as plain C++ from the recompiled units: copy the labelled code, turn
  `ctx.pc = X; return;` into calls or exit, and keep the copies in scratch only. Write minimal verification headers
  and a product harness for each.
- [ ] **Step 3:** Run both tools with unwind 8 and timeout 300 s on each function. Run again with s0 flipped at the
  decompiled entry. Expected: equal → VERIFICATION SUCCESSFUL; sabotaged → FAILED.
- [ ] **Step 4:** Apply the decision rule. A tool passes when it decides ≥ 2 of the 3 within 300 s each and fails the
  sabotage. Pick the passing tool with the lower total time. If neither passes, stop: write FINDINGS and report to the
  user. Do not go on to Task 1.
- [ ] **Step 5:** Pin the chosen tool in `tools/setup.sh` (`--with-equiv` flag), add a FINDINGS entry (times, failures
  of the other tool, flags used), and commit `chore(tools): pin <tool> for formal equivalence (spike result)`.

### Task 1: Verification headers

**Files:**
- Create: `tools/equiv/__init__.py`, `tools/equiv/include/psprecomp/runtime.hpp`, `tools/equiv/include/guest_call.hpp`,
  `tools/equiv/include/decomp_registry.hpp`, `tools/equiv/include/equiv_oracle.hpp`
- Test: `tools/tests/test_equiv_headers.py`, fixture `tools/tests/fixtures/equiv/decomp_min.cpp`

**Interfaces:**
- Produces (C++):
  - `struct AllegrexContext { uint32_t gpr[32]; float fpr[32]; uint32_t hi, lo, pc; }`;
  - `class Runtime { Memory &memory(); }` with `load8/16/32`, `store8/16/32` over one unbounded symbolic byte array,
    using the runtime's address translation;
  - `gt::call_guest(...)` and `GuestResult`, routed to `equiv_oracle_call(Runtime&, AllegrexContext&, uint32_t target)`
    in `equiv_oracle.hpp`;
  - `gt::GuestFrame` exactly as in `host/guest_call.hpp`;
  - registration macros (`HOTnnn(...)`, `NEWnnn(...)`) expanding to nothing.
- Produces (Python): `tools.equiv.INCLUDE_DIR: Path`.

- [ ] **Step 1: Failing test** `test_decompiled_fixture_parses_with_verification_headers`. Compile
  `decomp_min.cpp`, which is synthetic, uses `word`, `put`, `call_set` and `GuestFrame`, and has one `HOT1(...)`
  registration. Use the chosen tool's parse-only mode with `-I INCLUDE_DIR`. Assert exit 0. Skip when the tool is
  absent.
- [ ] **Step 2:** Run it and see it fail (missing headers).
- [ ] **Step 3:** Write the headers. Copy the address translation from `psprecomp` Memory and cite it in a comment.
- [ ] **Step 4:** Run the test and see it pass. Commit
  `feat(tools): verification headers for formal equivalence`.

### Task 2: Extracting the original

**Files:**
- Create: `tools/equiv/extract.py`
- Test: `tools/tests/test_equiv_extract.py`, synthetic fixtures `tools/tests/fixtures/equiv/unit_*.cpp`

**Interfaces:**
- Produces:
  - `@dataclass Extracted: code: str; calls: list[int]; continuations: list[int]; unsupported: list[str]`;
  - `extract_function(unit_text: str, start: int, end: int) -> Extracted`;
  - `find_unit(generated_dir: Path, start: int) -> Path | None`.

  `code` is a C++ function `void original_<ADDR>(Runtime &rt, AllegrexContext &ctx, uint32_t entry_ra)` that
  calls `equiv_oracle_call` for calls and returns at the exit.

- [ ] **Step 1: Failing tests** (one per idiom, on synthetic units in the recompiler's style):
  - `test_straight_line_ends_at_jr_ra`: no calls, one exit.
  - `test_jal_becomes_oracle_call_and_resumes_at_continuation`: `calls == [0x0B000000]`, and the
    continuation label is reached through a `switch` on `ctx.gpr[31]`.
  - `test_tail_jump_out_is_call_then_exit`.
  - `test_jump_table_inside_becomes_switch`.
  - `test_register_jump_out_is_unsupported`: `unsupported` names the address.
  - `test_label_outside_range_is_unsupported`.
  - `test_unknown_runtime_helper_is_unsupported`.
- [ ] **Step 2:** Run them and see them fail.
- [ ] **Step 3:** Implement. First read the real generated idioms (`aot_*`, chained direct calls, local dispatch, delay
  slots) in a local `recomp/generated`. Then add a synthetic fixture for each idiom found before writing the rule that
  handles it.
- [ ] **Step 4:** Run the tests and see them pass. Commit `feat(tools): extract a function from the recompiler's
  output`.

### Task 3: The product harness

**Files:**
- Create: `tools/equiv/harness.py`
- Test: `tools/tests/test_equiv_harness.py`

**Interfaces:**
- Consumes: `Extracted` (Task 2); headers (Task 1).
- Produces:
  - `ReturnKind = Literal["Void", "Word", "DoubleWord", "Float"]`;
  - `make_harness(original: Extracted, decomp_symbol: str, decomp_namespace: str, kind: ReturnKind,
    start: int, end: int, sabotage: bool = False) -> str`, which is the C++ text of `int main()`.

- [ ] **Step 1: Failing tests** on the generated text:
  - `test_word_kind_compares_v0_not_v1`;
  - `test_doubleword_compares_v0_and_v1`;
  - `test_float_compares_f0_bits`;
  - `test_void_compares_no_return_register`;
  - `test_callee_saved_and_sp_fp_ra_always_compared`;
  - `test_ram_check_uses_one_symbolic_address_above_entry_sp`;
  - `test_entry_ra_assumed_outside_function` (Review Focus 1);
  - `test_oracle_shares_results_and_gives_each_run_its_own_temporaries`;
  - `test_sabotage_flips_s0_at_decompiled_entry`.
- [ ] **Step 2:** Run them and see them fail.
- [ ] **Step 3:** Implement, following spec § The harness and decisions 1-3. Before each call, assert the memory
  outside the dead stack below the current sp. At exit, assert outside the dead stack below the entry sp.
- [ ] **Step 4:** Run the tests and see them pass. Commit `feat(tools): product harness for formal equivalence`.

### Task 4: Running the checker and reading verdicts

**Files:**
- Create: `tools/equiv/run.py`
- Test: `tools/tests/test_equiv_run.py`, canned outputs `tools/tests/fixtures/equiv/out_*.txt`, and a fake tool script

**Interfaces:**
- Produces:
  - `@dataclass Verdict: verdict: Literal["PROVEN", "DIFFERENT", "UNKNOWN"]; complete: bool; unwind: int; seconds:
    float; reason: str; counterexample: str`;
  - `check(harness: str, sources: list[Path], tool: Path, unwind: int = 8, timeout: int = 300) -> Verdict`;
  - `parse_output(text: str, returncode: int, unwinding_ok: bool) -> Verdict`.

- [ ] **Step 1: Failing tests:**
  - `test_success_with_unwinding_assertions_is_complete_proof`;
  - `test_success_only_without_unwinding_assertions_is_bounded`;
  - `test_failure_is_different_with_counterexample`;
  - `test_parse_error_is_unknown_with_compiler_message` (Review Focus 2);
  - `test_missing_tool_is_unknown` (Review Focus 3);
  - `test_timeout_kills_process_group_and_is_unknown`, with a fake tool that sleeps; assert no child process is
    left behind (Review Focus 4);
  - `test_huge_trace_truncated_to_64KiB` (Review Focus 5).
- [ ] **Step 2:** Run them and see them fail.
- [ ] **Step 3:** Implement. Each verdict runs the tool twice: once with unwinding assertions, once without; the
  complete flag is set when the first passes. Run the process in its own session (`start_new_session=True`) and kill
  the group on timeout.
- [ ] **Step 4:** Run the tests and see them pass. Commit `feat(tools): run the model checker, read verdicts`.

### Task 5: The command

**Files:**
- Create: `tools/equiv/__main__.py`
- Test: `tools/tests/test_equiv_cli.py`

**Interfaces:**
- Consumes: Tasks 2-4.
- Produces:
  - the command `python -m tools.equiv ADDRESS [--file SRC] [--unwind N] [--timeout S] [--sabotage]
    [--batch LIST --summary TSV]`;
  - `locate(address: int, repo: Path) -> tuple[Path, str, str, ReturnKind]`, which returns the source file, the
    symbol, the namespace and the return kind from the registration macro, e.g.
    `HOT216(0x08873194u, func_08873194, Word);`;
  - `reduce_source(text: str, keep_symbol: str) -> str` (spec decision 1). It keeps the target function, the helpers
    that are not registered functions, and everything that is not a function. Every other registered `func_XXXXXXXX`
    definition becomes a stub that calls `equiv_oracle_call(rt, ctx, 0xXXXXXXXX)`.

- [ ] **Step 1: Failing tests:**
  - `test_locate_reads_registration_kind` (synthetic file);
  - `test_exit_codes_follow_verdict` (monkeypatched `check`: 0, 1, 2);
  - `test_verdict_json_written_with_all_keys`;
  - `test_batch_writes_summary_tsv_and_counts`;
  - `test_unregistered_address_is_unknown`;
  - `test_reduce_source_stubs_other_registered_functions`: a synthetic file where `func_A` calls `func_B` directly.
    After reducing, `func_B`'s body is gone, its stub calls the oracle with B's address, and a non-registered helper
    stays.
- [ ] **Step 2:** Run them and see them fail.
- [ ] **Step 3:** Implement. Ranges come from `recomp/analysis/functions.tsv` via `tools.progress.load_functions`
  (ELF vaddr + `LOAD_BASE`).
- [ ] **Step 4:** Run the tests and see them pass. Commit `feat(tools): python -m tools.equiv`.

### Task 6: Proving it fails — real functions (local)

**Files:**
- Test: `tools/tests/test_equiv_real.py` (skipped without `recomp/generated` and the tool)

- [ ] **Step 1:** Tests:
  - `test_route_verified_functions_are_proven`: 5 functions picked from the gate's equal list.
  - `test_old_08873194_body_is_different`: write the pre-#1361 body from `git show` into a temporary file and pass it
    with `--file`.
  - `test_sabotage_is_different_on_all_five`.
  - `test_unsupported_function_is_unknown`: one with a register jump out.
- [ ] **Step 2:** Run them inside the cgroup. If one fails, debug the cause (superpowers:systematic-debugging) before
  changing any test.
- [ ] **Step 3:** Commit `test(tools): formal equivalence on real functions, sabotage and a known bug`.

### Task 7: Phase 2 — run over the drafts, decide

- [ ] **Step 1:** Build the list of drafted functions no route compared, from the "nothing compared" draft branches.
  Run `python -m tools.equiv --batch LIST --summary recomp/analysis/equiv/summary.tsv` in `gt-heavy.slice`, with a
  parallelism cap measured from one run's RSS.
- [ ] **Step 2:** Report PROVEN (complete or bounded), DIFFERENT and UNKNOWN, with the top UNKNOWN reasons.
  - If PROVEN is below 10 % of those tried: stop and report to the user (spec decision 7).
  - Otherwise go on to Task 8.

### Task 8: Phase 3 — evidence, progress line, docs

**Files:**
- Create: `config/proven.txt` (format `ADDRESS<TAB>complete|bounded:N<TAB>tool version<TAB>date`)
- Modify: `tools/progress.py` (line "verified by proof: N (complete C, bounded B)"), `docs/agents/decomp-workflow.md`
  (how to use the tool), `docs/FINDINGS.md`, `docs/ROADMAP.md`, `CLAUDE.md` (the user asked to record it there once it
  works)
- Test: `tools/tests/test_progress.py` (new case)

- [ ] **Step 1: Failing test** `test_progress_reports_proven_apart`: a synthetic `proven.txt` with 3 rows (2 complete,
  1 bounded) produces the line `verified by proof: 3 (complete 2, bounded 1)`.
- [ ] **Step 2:** Run it, see it fail, implement, see it pass.
- [ ] **Step 3:** Docs. Add the CLAUDE.md entry ("User decisions, 2026-12-03"): proof verifies functions no route
  reaches, reported apart, and routes stay.
- [ ] **Step 4:** Full suite `.venv/bin/pytest --cov --cov-fail-under=80`. Commit. Then open the PR with "How to test
  manually".
