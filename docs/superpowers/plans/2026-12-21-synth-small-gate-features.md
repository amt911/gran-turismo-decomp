# Synthetic gate: per-case timeout, globals in recipes, alloca frames — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax.

**Goal:** Remove three small walls of the synthetic gate: a hanging case ends only itself (B3), a corpus recipe can set a global word (B2), a body can allocate a run-time-sized frame and the audit checks it (B1).

**Architecture:** B3: the child writes `[p]` heartbeat lines before/after each case; the parent kills a child whose case passes `GT_SYNTH_CASE_SECONDS` (default 3), merges the child's tally and forks a continuation child that starts at the next case ordinal. B2: new `MutationKind::Global` in recipes feeding the existing `SynthInputs::pokes`, plus shape field `bytes:+OFF="TEXT"`. B1: new `GuestVarFrame` (fixed `base()`, `alloca()`), and `tools.frame_audit` checks `subu $sp,$sp,$reg` sites.

**Tech Stack:** C++20 host (CTest plain executables), Python 3 (pytest, coverage >= 80 %), `tools.decomp_gate`.

**Spec:** docs/superpowers/specs/2026-12-21-synth-small-gate-features-design.md

## Global Constraints

- Order: per-case timeout, then globals, then alloca; one commit per feature when its tests pass.
- No change to the comparison, to `EndState`, or to the sabotage tool beyond new report lines (spec "Constraints").
- Per-case timeout default 3 s, tunable by `GT_SYNTH_CASE_SECONDS`; never raised for a single function.
- Hang in the original's run: case not comparable (`original hung (case ORD)`). Hang in the decompiled run after the original returned: a mismatch (`decompiled run hung where the original returned`).
- At most 4 continuation children per function; at most 4 `global:` per recipe; one address once per recipe; `bytes:` at most 64 bytes, zero-terminated.
- v1 case hashes and recipes without `global:` replay unchanged.
- Changes in host/synth_case.{hpp,cpp}, `MutationKind`, tools/synth_corpus.py stay small and separate (PR #1588 touches them).
- Heavy jobs in gt-heavy.slice; synthetic runs take no CPU lock; one gate job at a time in this worktree; AGENTS.md < 32 KiB, one-liners only.

## Review Focus

- An output cut inside a `[p]` line, or old-format output with no `[p]` lines, must parse as before.
- A function that hangs on every case must end with at most 4 continuations and the rest counted skipped, not loop forever.
- A hang before the first case (no `[p]` line) keeps today's `synthetic: hung` result.
- A `global:` address outside .data/.bss, a duplicate address, or a 5th global must be a parse error, not a silent poke.
- `GuestVarFrame` sp restored after an exception and after two allocas; `GuestFrame` body for an alloca original must be an audit error.

---

### Task 1: Per-case timeout (B3)

**Files:**
- Modify: `host/synth_report.hpp`, `host/synth_report.cpp` (progress parser), `host/diff_harness.cpp` (child heartbeats, parent resume, `Entry` hung counters, report line), `tools/decomp_gate.py` (`hung cases:` line)
- Test: `host/tests/synth_case_test.cpp`, `tools/tests/test_decomp_gate.py`; new `tools/synth_hang_check.sh` (sabotage via the fault-injection env)

**Interfaces:**
- Produces: `struct Progress { bool seen; bool in_flight; bool in_decompiled; unsigned ordinal; bool any_done; unsigned last_done; unsigned c,e,m,s,i,v2c,v2e; std::string first_mismatch, first_skip; std::vector<std::string> case_lines; }`; `std::string strip_progress(const std::string &output, Progress &progress)` (drops every complete line starting `[p] `, ignores a cut last line, returns the rest).
- Protocol lines: `[p] start ORD`, `[p] dec ORD`, `[p] done ORD C E M S I VC VE` (cumulative in this child), `[p] mm TEXT`, `[p] sk TEXT`, `[p] case TEXT` (first mismatch / first skip / a mismatch-case line, sent when new).
- Env: `GT_SYNTH_CASE_SECONDS` (default 3, `0` disables), `GT_SYNTH_RESUME=off` disables; `GT_SYNTH_FAULT=ADDR:orig|dec:ORD` (test-only fault injection: spins in that case's original/decompiled run).

- [ ] **Step 1: failing tests** in `synth_case_test.cpp`: `strip_progress` on `"[p] start 0\n[p] done 0 1 1 0 0 0 0 0\n[p] start 1\n[p] dec 1\n[p] sta"` gives `seen`, `in_flight`, `in_decompiled`, `ordinal==1`, `last_done==0`, tally c=1,e=1; the cut line ignored; the rest string equals the input minus `[p]` lines; old-format output returns unchanged with `seen==false`; `parse_child_report` of stripped output is identical to before.
- [ ] **Step 2:** build `synth_case_tests`, see it fail (missing symbols).
- [ ] **Step 3:** implement `strip_progress` in `synth_report.cpp`.
- [ ] **Step 4:** tests pass.
- [ ] **Step 5: harness.** In `run_synthetic_cases`: wrap the child body in a `spawn(entry, start, resumes)` lambda; child takes a baseline `Entry` and reports deltas; ordinals count v1, corpus, v2; ordinals `< start` are skipped; search runs only when `start == 0`; `run_case` sends `[p] start`/`[p] done`; `trampoline` sends `[p] dec ORD` when the Replaying phase begins (global `g_progress_fd`, `g_case_ordinal`). Parent: `Child` gets `case_started`, `start`, `resumes`; `poll_children` parses `[p]` lines as bytes arrive and kills a child whose case is older than the limit; `finish(kill reason)` merges the segment tally (progress tally if killed by case limit, else the normal block), records the hung case (original: `skipped+1`; decompiled: `compared+1, mismatched+1`, `first_mismatch = "decompiled run hung where the original returned (case ORD)"`), then `spawn(entry, ORD+1, resumes+1)` while `resumes < 4`, else the remaining ordinals are skipped with `synthetic: N cases hung`. A kill by the segment limit or with no `[p]` line keeps today's whole-function `hung`.
- [ ] **Step 6:** `decomp_report` prints `[decomp]   hung cases: N (original K, decompiled D)`; `tools/decomp_gate.py` parses it into `Stats` (new fields `hung_original`, `hung_decompiled`); pytest for the line (failing first).
- [ ] **Step 7: sabotage as a test** `tools/synth_hang_check.sh`: runs the synthetic gate on a pilot with `GT_SYNTH_FAULT=...:dec:3` and asserts `mismatched >= 1`, exit 2, `hung cases: 1 (original 0, decompiled 1)`; with `orig:3` asserts `compared >= 1`, `mismatched 0`, hung original 1; with `GT_SYNTH_RESUME=off` asserts `synthetic: hung`.
- [ ] **Step 8:** pilots 08AD2204 (and 08B5A018/08C53ED0 if they compare) in default run, 3 verdict groups, 400 cases, `sabotage --synth`, frame_audit, call_audit. Commit `feat(host): per-case timeout and resume in the synthetic child`.

### Task 2: Globals in corpus recipes (B2)

**Files:**
- Modify: `host/synth_case.hpp` (`MutationKind::Global`, `ShapeFieldKind::Bytes`, `ShapeField::text`), `host/synth_case.cpp` (format/parse/make_recipe_case, shape `bytes:`), `host/diff_harness.cpp` (pass the data range to `parse_recipe`), `tools/synth_corpus.py` (grammar), `docs/agents/decomp-workflow.md` (one line)
- Test: `host/tests/synth_case_test.cpp`, `tools/tests/test_synth_corpus.py`

**Interfaces:**
- `bool parse_recipe(const std::string &line, std::uint32_t &function, Recipe &recipe, std::uint32_t globals_begin = 0u, std::uint32_t globals_end = 0u);` — a `global:` with no range is an error.
- Recipe text: `ADDRESS INDEX SEED ... global:0x08CF2980=live:2` (`Mutation.where` = the global address; value as for `reg:`); `make_recipe_case` appends `{address, resolved value}` to `SynthInputs::pokes`.
- Shape field text: `bytes:+OFFSET="TZ=UTC0"` (<= 64 bytes ASCII, NUL-terminated in the slot).

- [ ] **Step 1: failing tests** (CTest): round trip with `global:`; address outside range, 5 globals, duplicate address, and no range all fail to parse; recipe without `global:` hashes/replays as before; `make_recipe_case` of a `global:0x08CF2980=imm:5` recipe yields a poke `{0x08CF2980, 5}`; `bytes:+8="TZ=UTC0"` writes those bytes plus NUL at slot offset 8 and rejects 65 bytes. pytest: `valid_recipe` accepts `global:0x08CF2980=live:2`, `merge` keeps two recipes differing only in a global.
- [ ] **Step 2:** see them fail.
- [ ] **Step 3:** implement; keep the diff to `synth_case.*` minimal and separate from #1588's `MutationKind` lines.
- [ ] **Step 4:** tests pass.
- [ ] **Step 5: sabotage check** for the pilot: recipe present -> compares; `GT_SYNTH_CORPUS=off` -> `not comparable`; body skipping the global read or reading another one -> mismatch (`sabotage --synth` pins it).
- [ ] **Step 6:** pilots from 0883976C / 08B7E8D8 (spec) with corpus file; same checks as Task 1 step 8. Commit `feat(host): global words in synthetic corpus recipes`.

### Task 3: alloca frames (B1)

**Files:**
- Modify: `host/guest_call.hpp` (`GuestVarFrame`), `tools/frame_audit.py`, `docs/agents/decomp-workflow.md` (one line), `docs/FINDINGS.md`/`FACTS.md` entries
- Test: `host/tests/guest_call_test.cpp`, `tools/tests/test_frame_audit.py`

**Interfaces:**
- `class GuestVarFrame { GuestVarFrame(AllegrexContext &ctx, std::uint32_t bytes); ~GuestVarFrame() /* restores entry sp */; std::uint32_t base() const; std::uint32_t at(std::uint32_t offset) const /* base()+offset */; std::uint32_t alloca(std::uint32_t n, std::uint32_t add, unsigned align_bits); /* lowers sp by (n+add) & ~((1<<align_bits)-1), returns the new sp */ };`
- `frame_audit`: a body with `GuestVarFrame frame(ctx, 0xN)` is checked as `GuestFrame`; when the original has `subu $sp,$sp,$reg` the preceding `addiu rd,rs,ADD` and `ins rd,zero,0,BITS` give (ADD, BITS) per site and each `frame.alloca(n, ADD, BITS)` must match one site in order; a `GuestFrame` body whose original has `subu $sp,$sp,$reg` is an audit error.

- [ ] **Step 1: failing tests.** CTest: sp restored after two allocas and after an exception; `at()` fixed after `alloca`; rounding for `n = 0,1,0x11,0x20` with `ADD=0x1E,BITS=4` gives sizes `0x10,0x10,0x20,0x30` (`(n+0x1E) & ~0xF`). pytest: fixture with `GuestFrame` for an alloca original is reported; matching `GuestVarFrame` with right ADD/BITS is clean; wrong ADD reported.
- [ ] **Step 2:** see them fail. **Step 3:** implement. **Step 4:** tests pass.
- [ ] **Step 5: pilots** 08C64D48, 08C67154, 08C67BD8 as structured C from `tools.disasm` (every line checked against the asm); gate checks as Task 1 step 8; frame_audit and call_audit clean. Sabotage: alloca size off by 16 is flagged by `frame_audit` (the gate may not see it; written in FINDINGS) and the s0 sabotage pins each function.
- [ ] **Step 6:** commit `feat(host): GuestVarFrame for run-time-sized frames and its audit`.

### Task 4: Docs, full suite, PR

- [ ] FACTS/FINDINGS entries for what was non-obvious; AGENTS.md one-liners (`wc -c AGENTS.md` < 32768).
- [ ] Full `pytest`, `ctest --test-dir build`; push; PR with Summary, pilot results, sabotage evidence, "How to test manually".
