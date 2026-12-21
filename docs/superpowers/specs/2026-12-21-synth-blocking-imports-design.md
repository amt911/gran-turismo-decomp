# Synthetic gate: blocking imports as scripted events

Status: **draft, awaiting user approval** (2026-12-21). No code before it is approved. Extends
`2026-10-13-import-record-replay-design.md` (record and replay of imports), `2026-10-25-synthetic-cases-design.md` and
`2026-11-11-coverage-guided-synthetic-inputs-design.md` (corpus recipes). Part 1 of 3 of the "harness walls" work
(2 = `2026-12-21-synth-small-gate-features-design.md`, 3 = `2026-12-21-synth-exceptions-design.md`).

## Intent and why

139 functions are left (22763 / 22902). About 38 of them cannot be compared because the original, run alone in a
synthetic case, reaches an import the harness refuses: a kernel wait (`sceKernelDelayThread`, `WaitSema`, LwMutex
contention, thread create/start), file I/O (`sceIoOpen/Read/Write`), `sceFont*`, `sceImpose`, Atrac, Adhoc network. The
case then ends `not comparable` with `kernel isolation (...)` or `import stub 0x... (name)`
(host/diff_harness.cpp:405-445). Those functions are decompilable; only the gate cannot judge them.

Idea: in synthetic mode only, each such call is **answered by the harness, not by the HLE**: the original's run records the
call (stub, argument registers, the guest memory the call reads) and receives a scripted reply; the decompiled run must make
the same calls in the same order with the same arguments and the same bytes behind its pointers, and receives the same
reply. Nothing blocks and no thread switches, because the HLE never runs.

## What exists (read in the code)

- Two NID lists, `replay_safe_nids()` and `recordable_nids()` (host/import_lists.hpp:15-111), checked by CTest `import_lists`
  (host/tests/import_lists_test.cpp). A recordable import runs once in the original's run and its effect (registers, RAM runs,
  kernel replay-state delta) is applied in the decompiled run (host/diff_harness.cpp:267-331, host/import_replay.hpp:26-37).
- The decompiled run must make "the same calls in the same order": `ImportLog::next(stub, args)` compares the stub and the
  registers in `arg_mask` (host/import_replay.hpp:56-60); a call the original did not make throws `ReplayMismatch`
  (host/diff_harness.cpp:361-363).
- The kernel refuses what would wait: `break_kernel_isolation("sleep would block" / "semaphore wait would block" / ...)`
  (host/gt_kernel.cpp:2763, 3550, 3771, 3903) and the case is dropped (`run_to_sentinel`, host/diff_harness.cpp:440).
- FINDINGS "Batch 103 unlocked 42 imports" (docs/FINDINGS.md:2014): reading the HLE moved 40 imports to recordable. What stayed
  out is exactly what blocks for real: LwMutex contention and sleeps "stay out", `scePowerSetClockFrequency` delays the caller
  150 ms "never". FINDINGS "A decompiled function that calls `sceRtcGetCurrentClockLocalTime` itself..." (docs/FINDINGS.md:1821)
  shows the cost of an unlisted import: `compared 0, not comparable 17`.

## Goals, non-goals, anti-goals

Goals
- A scripted import never reaches the HLE in a synthetic case; the case compares the two runs' call logs and end states.
- The call log covers what the original *reads*: arguments in registers and the bytes behind pointer arguments (a path
  string, an output buffer's size, a write buffer).
- Replies come from a table with a per-recipe override, so both outcomes of a branch (success, error) can be compared.

Non-goals
- Proving anything about the HLE, the scheduler, or what another thread would do. A function that spins on a byte another
  thread writes (08A13BE0, 08A1D07C, 08A1E0BC, 08A1E4B4 poll a worker) is not helped by a reply: the byte never changes.
- Route cases (live gate): unchanged. Scripting is active only when `g_synth_mode && g_synthetic_call`.

Anti-goals (firm)
- Never widen a comparison or skip a side effect. A scripted call adds comparisons (arguments, read bytes, order); it removes
  none. Both runs must end with equal registers, equal RAM outside the dead stack window and equal kernel replay state.
- No dependence on recompiler internals in decompiled bodies: nothing changes in `src/`; bodies call imports as today
  (`call(rt, ctx, 0x08C7... , {...})`).
- A decompiled run that makes a call the original did not make, or skips one, stays a mismatch, never "not comparable".

## Constraints

- A reply must not leave host kernel state out of step with guest RAM in a way that makes the *same* reply inconsistent
  between the two runs. The HLE never runs, so the host tables do not change at all; the replies of imports that already are
  recordable (CreateSema, CreateEventFlag, CreateThread...) keep running for real, and a scripted `WaitSema` on a semaphore
  they created simply returns the scripted value. (Inferred: no existing code reads a semaphore's host state back except
  `ReferSemaStatus`, which is not in any list.)
- Budget: each record already costs two 32 MiB RAM snapshots (host/diff_harness.cpp:190, `kMaxRecordsPerCase = 64`). A scripted
  record has no RAM delta from the HLE, so it takes no snapshot: only the reply's own writes and the read bytes.

## Approaches

1. **Fixed reply per NID** (a table: `DelayThread -> 0`, `WaitSema -> 0`, `IoOpen -> fd 5`, ...). Smallest change, no corpus
   format change. Only the success path of each call is ever compared; error branches stay unreached.
2. **Reply from the corpus recipe only.** Most flexible, but every function needs a hand-built recipe before it compares at
   all, and the generator's own v1/v2 cases would still be not comparable.
3. **Table default, recipe override (pick).** v1/v2 generated cases use the table; a recipe may add
   `reply:K=imm:V` ("the K-th scripted call of this case returns V", counted from 0). Same text format family as
   `reg:`/`word:`/`block:` (host/synth_case.hpp:70-76); recipes without the new field replay unchanged, and the hash-pinned v1
   inputs (host/tests/synth_case_test.cpp) do not move.

Pick: 3. Cost over 1 is one mutation kind and the parser in `tools/synth_corpus.py`.

## Design

### Data

`host/import_lists.hpp` gains `scripted_nids()`: NID -> `ScriptedImport{arg_mask, default_reply, reads, writes}`.
- `reads`: up to 3 descriptors `{pointer arg, length}` with length = constant | argument register | NUL-terminated string.
  Examples (inferred from the stub signatures): `sceIoOpen(path, flags, mode)`: `{a0, cstring}`; `sceIoWrite(fd, buf, size)`:
  `{a1, a2}`; `sceIoRead(fd, buf, size)`: no read, one write; `sceFontFindOptimumFont`: already recordable.
- `writes`: bytes the reply stores through a pointer argument (e.g. `sceIoRead` -> zero-filled `min(size, 4096)` at `a1`, v0 =
  that count; `sceKernelReferThreadStatus`-like out structs stay on the recordable path).
- A NID is in at most one of `replay_safe`, `recordable`, `scripted`.

`ImportRecord` (host/import_replay.hpp:29) gets `bool scripted` and `std::vector<RamRun> reads` (bytes at call time, capped at
4 KiB per descriptor; larger ranges keep length + a 64-bit digest, to be fixed in planning). `ImportLog::next` additionally
takes the decompiled run's read ranges and returns an error `bytes at 0xADDR differ` if they are not equal.

### Flow

- `import_gate`, `Recording` (host/diff_harness.cpp:344): if the stub is scripted and `g_synthetic_call`, call a new
  `script_import(...)` instead of `break_kernel_isolation`: copy the read ranges, take the reply (recipe override K, else
  default), apply `writes` through `GuestMemory`, set v0/v1, `ctx.pc = ctx.gpr[31]`, append the record. No HLE, no snapshot.
- `Replaying` (:357): same as `replay_import`, plus the read-range comparison; applies the same registers and writes.
- `run_to_sentinel` (:408): `allowed_in_case` also accepts scripted stubs (only under `g_synthetic_call`).
- LwMutex contention (`sceKernelLockLwMutex` on a held mutex, host/gt_kernel.cpp:2884): the lock/unlock NIDs are replay-safe, i.e. they
  run for real in both runs. When contention is the only blocker, the harness treats `Lock/LockCB` as scripted for that case:
  reply 0, no write to the work area, and the matching `Unlock` is scripted too. Mixed real and scripted use of the same mutex
  is refused (not comparable, reason `scripted lock mixed with real lock`). See Risks.
- Clock: a scripted `DelayThread(us)` does not advance virtual time; the argument is compared. A function that re-reads the
  clock after the delay and loops is bounded by the case time limit and stays not comparable (never falsely equal).

### Reporting

The synthetic report adds `scripted imports: N calls in M cases` per function and counts such a function's evidence apart,
like `v2 global cases` (docs/agents/decomp-workflow.md:67-72): weaker than a route, because the replies are ours.
`GT_SYNTH_SCRIPTED=off` restores today's behaviour (used by the sabotage below).

### Files touched

host/import_lists.hpp, host/import_replay.{hpp,cpp}, host/diff_harness.cpp, host/synth_case.{hpp,cpp} (recipe mutation),
host/gt_kernel.cpp (only a query `would_block_in_case(...)` if the lock case is taken), tools/synth_corpus.py (parse/merge),
tools/decomp_gate.py (report line), docs/agents/decomp-workflow.md and docs/FINDINGS.md in the implementing PR.

## Verification

- CTest `import_lists`: scripted NIDs are disjoint from the other two lists; every scripted NID has an arg_mask, and a
  `reads` descriptor never names a register outside the mask. Seen failing with a NID added to two lists.
- CTest `import_replay` (host/tests/import_replay_test.cpp): a log with a scripted record: same call + same bytes matches;
  same call + one byte different -> `bytes at ... differ`; extra call -> mismatch; missing call -> `leftover()`.
- CTest `synth_case`: `reply:K=imm:V` round trip in `format_recipe`/`parse_recipe`; v1 hashes unchanged.
- pytest `tools/tests/test_synth_corpus.py`: the new field survives a corpus merge; `tools/tests/test_decomp_gate.py`: the
  `scripted imports:` line is parsed and counted apart.
- Sabotage that must fail (pinned by `tools.decomp_gate sabotage --synth`, plus these feature sabotages):
  (a) `GT_SYNTH_SCRIPTED=off`: the unlocked functions go back to `not comparable` (proves the feature is what compares them);
  (b) a decompiled body that passes a different delay or a different file name, or writes one other byte into the buffer given
  to `sceIoWrite`: mismatch; (c) a body that calls an import twice or not at all: mismatch.
- First pilot: 08B10EF0 (tail reaches `DelayThread`) and 08AEED10 (`WaitSema`), the two with no other wall in the census.

## Functions it should unlock (census: rem_walls_2026-12-21, latest skip reason)

Kernel waits and threads (about 20): 088E2F80, 088E379C, 08B10EF0, 08862C90, 088D81C4, 089B7574, 089AFA10, 089B14F0, 089ABDCC,
08AEAD38, 08AEC8C0, 08AEE144, 08AEED10, 08A5159C, 088FCCCC, 08B1A9E4, 089377C4, 088DD144, 08A13BE0, 08A1E0BC.
I/O and other imports (about 17): 089C9F24, 08A4F784, 08A511E0, 08AB7754, 08B0BCBC, 08B13388, 08B14A18, 08B33D3C, 08B4665C,
08A2BDF0, 08AED0AC, 08ACDEF0, 08B122C4, 08B137E0, 08B14188, 08B43014, 08AC8110.
Honest yield: the import is the *only* recorded wall for about 10 (08B10EF0, 08AEED10, 08AEC8C0, 08AEE144, 08AEAD38, 08B33D3C,
08B14A18, 08A4F784, 08A511E0, 08AB7754, 08B4665C); the others also name an object-graph, fault or poll wall (08A13BE0 is a
worker loop; 088E2F80/088E379C also fault on null). Expect 8-15, not 38.

## Risks and open questions

- A scripted reply makes code run past a wait the original would have blocked on: the compared path is real but the state is
  "as if the signal had come". Counted apart for that reason.
- Digest vs bytes for reads over 4 KiB (the `sceIoWrite` of a big buffer).
- LwMutex scripting (above) is the one place where scripting and real HLE can touch the same object. If it proves unsound in the
  pilot, drop it and keep contention functions (08862C90, 089B7574, 088D81C4) out.
- Imports whose output the *caller later reads back through another import* (`ReferThreadStatus` after a scripted
  `StartThread`) see the host state, not the scripted one. Both runs see the same, so it cannot mismatch, but it can hide a path.

## Decisions (user, 2026-12-21: "Me parece bien, sigue")

- **Approved as written.**
- **Evidence tier:** functions verified only through scripted imports count as a separate, weaker tier in the progress report, the same way synthetic-only evidence is counted apart.
- **Order:** this spec goes after the `.eh_frame` audit (stage 0 of the exceptions spec).
