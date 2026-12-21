# Synthetic gate: blocking imports as scripted events — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax.

**Goal:** In synthetic cases only, imports that would block (DelayThread, IoRead/IoWrite, ...) are answered by the harness from a table; the decompiled run must make the same calls, in the same order, with the same registers and the same bytes behind pointers.

**Architecture:** `scripted_nids()` (host/import_lists.hpp) describes each scripted import (argument mask, default reply, read ranges, reply write). `ImportRecord` gains `scripted` and `reads`; a pure planner in host/import_replay.{hpp,cpp} turns a call into a record; `import_gate` (host/diff_harness.cpp) records it in the original's run (no HLE, no RAM snapshot) and replays/compares it in the decompiled run. A recipe may override replies (`reply:K=imm:V`).

**Tech Stack:** C++20 host (CTest plain executables), Python tools (pytest, coverage >= 80 %).

**Spec:** docs/superpowers/specs/2026-12-21-synth-blocking-imports-design.md (PR #1585; "Decisions": approved as written; scripted-only functions are a separate, weaker tier in the progress report).

## Global Constraints

- Scripting is active only when `g_synth_mode && g_synthetic_call`; `GT_SYNTH_SCRIPTED=off` restores today's behaviour.
- A NID is in at most one of replay_safe, recordable, scripted.
- A scripted call adds comparisons (registers in the mask, read bytes, order); it removes none. Never widen a comparison or skip a side effect.
- Nothing changes in `src/` bodies; no hand-set s-registers or ra before calls.
- v1 hash-pinned synthetic inputs and recipes without the new field replay unchanged.

## Review Focus

- A body that drops, reorders, repeats or changes the arguments of a scripted call must mismatch (Task 6 sabotage, Task 2 CTest).
- A pointer argument whose bytes differ by one byte must mismatch (Task 2).
- A read range larger than the cap or outside RAM: the original "faults", the case is not comparable, never equal (Task 2).
- More than 64 records: case ends not comparable, never partially compared (Task 4).
- `GT_SYNTH_SCRIPTED=off`: the pilots go back to not comparable (Task 6).

---

### Task 1: scripted import table
**Files:** Modify `host/import_lists.hpp`, `host/tests/import_lists_test.cpp`.
**Interfaces:** Produces `gt::ScriptedImport{arg_mask, default_reply, reply_from_reg (0xFF none), reads[3], read_count, write}`, `gt::scripted_nids() -> const unordered_map<uint32_t, ScriptedImport>&`.
- [ ] Test: scripted disjoint from replay_safe and recordable; mask <= 0xFF; every read/write register bit inside the mask; DelayThread (0xCEADEB47) and DelayThreadCB (0x68DA9E36) scripted with mask 0x01; IoWrite (0x42EC03AC) reads {a1, len a2}; IoRead (0x6A638D83) writes at a1 up to a2 (cap 4096). The old "never" list keeps its meaning for the real lists only.
- [ ] Implement the table; run `ctest -R import_lists`; commit.

### Task 2: record, plan and compare scripted calls
**Files:** Modify `host/import_replay.{hpp,cpp}`, `host/tests/import_replay_test.cpp`.
**Interfaces:** Produces `struct ReadRange{address,length,digest,bytes}`; `ImportRecord::{scripted, reads}`; `ImportRecord plan_scripted_call(stub, const ScriptedImport&, args, const ByteReader&, std::optional<uint32_t> reply_override)` (throws `std::runtime_error` for an unreadable or > 1 MiB range); `std::vector<ReadRange> read_ranges(const ScriptedImport&, args, const ByteReader&)`; `ImportLog::next(stub, args, const std::vector<ReadRange>* reads = nullptr)` returning `bytes at 0xADDR differ` when the bytes differ.
- [ ] Tests: same call + same bytes matches; one byte different -> `bytes at ... differ`; different argument -> mismatch; extra call -> mismatch; missing call -> `leftover()`; reply override; IoRead writes zero-filled min(size, 4096) bytes and replies the count; oversize range throws; CString read stops at NUL.
- [ ] Implement; `ctest -R import_replay`; commit.

### Task 3: recipe `reply:K=imm:V`
**Files:** Modify `host/synth_case.{hpp,cpp}`, `host/tests/synth_case_test.cpp`, `tools/synth_corpus.py`, `tools/tests/test_synth_corpus.py`.
**Interfaces:** `MutationKind::Reply` (`where` = K, `value` Imm V); `SynthInputs::replies : std::map<uint32_t,uint32_t>`.
- [ ] Tests: round trip in `format_recipe`/`parse_recipe`; `make_recipe_case` fills `replies`; v1 case hashes unchanged; Python `valid_recipe` accepts/rejects `reply:`; merge keeps it.
- [ ] Implement; ctest `synth_case`, pytest; commit.

### Task 4: harness wiring and report
**Files:** Modify `host/diff_harness.{hpp,cpp}`, `host/main.cpp`, `host/synth_report.{hpp,cpp}`, `host/tests/*synth_report*` (add if absent), `CMakeLists.txt`.
- [ ] `ImportStub::scripted` + pointer to its table entry; main.cpp fills it from `scripted_nids()`.
- [ ] `allowed_in_case` accepts a scripted stub only under `g_synthetic_call` and not `GT_SYNTH_SCRIPTED=off`; Recording calls `record_scripted`, Replaying calls `replay_import` with the read ranges; 64-record cap kept.
- [ ] Per-function counters `scripted_calls/cases/equal`; child sends `[scripted] calls cases equal`; parent report prints `[decomp]   scripted imports: N calls in M cases (equal E)`.
- [ ] CTest for the `[scripted]` line parse; build; commit.

### Task 5: tools and the weaker tier
**Files:** Modify `tools/decomp_gate.py`, `tools/progress.py`, `config/scripted.txt` (new), tests.
- [ ] `parse_report` reads the `scripted imports:` line into `Stats`; `combine` sums it; `scripted_only(stats)` = equal > 0, mismatched == 0, scripted_equal == equal.
- [ ] `tools.progress --scripted config/scripted.txt` prints `verified through scripted imports: N (weaker tier)`; pytest.

### Task 6: pilots and sabotage
- [ ] Structured bodies for 08B10EF0 and 08AEED10 checked line by line against `tools.disasm`; gate runs (default, 3 scene groups, 400 cases), `sabotage --synth`, frame_audit, call_audit, eh_audit.
- [ ] Feature sabotages (off switch; changed delay; dropped/duplicated call) recorded as tests.

### Task 7: docs, full tests, PR
- [ ] FACTS/FINDINGS, decomp-workflow note; full pytest + ctest; push; PR.
