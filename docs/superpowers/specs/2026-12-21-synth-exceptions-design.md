# Exceptions through decompiled frames: what a frame owes the unwinder, and how the gate can see it

Status: **draft, awaiting user approval** (2026-12-21). No code before it is approved. Part 3 of 3 of the "harness walls"
work (1 = `2026-12-21-synth-blocking-imports-design.md`, 2 = `2026-12-21-synth-small-gate-features-design.md`). Decision
already taken by the user: statically linked libstdc++/libsupc++/libc functions are decompilation targets like game code.
This spec is allowed to conclude that part of it is too risky; it does.

**2026-12-22:** stage 2 and the narrowed stage 1 (see Decisions) are implemented; stage 1 as designed below is not.

## Intent and why

About 32-37 of the 139 remaining functions are the C++ exception machinery or sit on it: throw helpers, the throw wrappers
of libstdc++, catch sites in the iostream family, and the libgcc unwinder itself. They are not decompiled because a throw
through a decompiled frame breaks, and the gate cannot tell when it does. Evidence: commit 6aade9ec dropped six drafts
(08B5A960, 08B5A9C8, 08B5A9FC, 08B75204, 08B6459C, 08B645B4) that "model no epilogue after a throw call as a fall-through
into the next function"; tools.equiv and the fuzzer passed them, the synthetic gate never compared them (docs/FINDINGS.md:4022-4050).

## What breaks today (read in the code and the asm)

- A decompiled body reaches guest code through `call_guest`, which sets `ra` to its own sentinel `0x0BADC0D8`
  (host/guest_call.cpp:13, :30-31) and runs the callee on a copy of the caller's context (:21). The sentinel is "never a
  guest code address" (:13).
- Recompiled code unwinds with the **guest** libgcc code, not a host one (inferred from FINDINGS 4025-4040 and the asm): a
  throw is `0x08B5A9FC` (allocate the exception) -> `0x08B62498` (`__cxa_throw`-like: fills the header, calls `0x08B758A4`
  at 08B624F4, then 08B62198 and 08B6459C when it returns) -> `0x08B758A4` (`_Unwind_RaiseException`: it calls `0x08B7470C`
  to build a context at 08B7591C and `0x08B7394C` to find the frame state at 08B75970, and ends with `addu $sp,$sp,$v1` after
  `jr $ra` at 08B75A64-08B75A68, i.e. it installs a context by adjusting `sp`).
- The walk goes frame by frame by the return address saved in each frame and looks the pc up in `.eh_frame`. **`.eh_frame`
  covers only 774 FDEs / 4.4 % of `.text`** (docs/FACTS.md:70-72; I re-parsed it for this spec: 0x478430, size 0x8FB8, first FDE
  of interest 0x08B5A960 = the throw helper). A pc with no FDE ends the walk, the search fails, and the runtime calls terminate,
  which prints through `StdioForUser`.
- With a sentinel ra in the throw's frame the walk reaches an address with no FDE, so a thrown exception that has a handler
  above is never caught: the symptom in FINDINGS 4033-4035 and in verdict 1486 (`the decompiled run called StdioForUser`).
  Same for a body that never writes the frame slots the unwinder restores from (sp+0x30..0x38 in 08C576B4).
- On main 89 decompiled functions have an FDE (my parse of `.eh_frame` against the registrations; **inferred**, to be
  re-checked by the tool below). Each is a frame an exception may have to cross. The two bugs of 2026-12-16 were found by
  verdicts, not by an audit.
- The harness cannot see it: with no handler above the case, the original also ends in terminate, so the case is `not
  comparable` (import stub `StdioForUser`); and the compare ignores the 64 KiB below the entry sp where every live frame sits
  (host/diff_harness.cpp:79, :389), so saved-register slots are never compared.

## Goals, non-goals, anti-goals

Goals
- Decide, per function, whether it can be decompiled safely; give the ones that can a check that fails when the frame is wrong.
- Find the latent cases among the 89 already decompiled FDE-bearing functions (stage 0).

Non-goals
- Re-implementing the unwinder natively: the guest libgcc stays the unwinder as long as it is recompiled.
- Verifying that a *catch* lands correctly in decompiled code (stage 3, deferred).

Anti-goals (firm): never widen the comparison or skip side effects: the new check compares *more* (frame slots); no decompiled
body may depend on recompiler internals (no `ctx.pc` poking to fake a landing, no emitter-style fall-through: that is the
bug being removed).

## Approaches

1. **Leave the exception runtime recompiled.** Zero risk, zero cost, ends at about 99.4 % with 32-37 functions (about 10 KB)
   permanently in `recomp/`. The README must say so.
2. **Faithful frames + real return addresses + the unwinder's input compared at the throw (pick, stage 1-2, throw sites only).**
   Make a decompiled frame look to the guest unwinder exactly as the original's does, and make the gate compare what the
   unwinder reads. Detailed below. Covers the throw side (about 22 functions); not catch sites, not the unwinder core.
3. **Catch sites in decompiled bodies (stage 3).** `call_guest` returns "landed at pad P in this frame" so a structured body
   can run its handler. Needs landing detection by sp, a native C++ exception to leave frames above, and destructors that do
   not clobber the context the unwinder installed (below). Highest cost; only after stage 2 is measured.

## Design (approach 2)

### Stage 0: `tools.eh_audit` (read-only, no host change)

New `tools/eh_frames.py` (parse `.eh_frame` and `.gcc_except_table` of the user's ELF; no data committed, output under
`recomp/analysis/`) and `tools/eh_audit.py`: for every decompiled function with an FDE, list its callees that can reach
`0x08B62498` (static call graph) and whether the body (a) writes each saved slot the FDE's CFI names (`ra`, `s0-s7`, `fp` at
CFA-relative offsets) and (b) calls with a sentinel ra. Output is a lint like `tools.call_audit` (docs: decomp workflow step
5b) and joins the per-batch checks. Tests: `tools/tests/test_eh_frames.py` (a synthetic `.eh_frame` blob: CIE/FDE,
`DW_CFA_def_cfa_offset`, `DW_CFA_offset`, `advance_loc`; pointer encodings), `tools/tests/test_eh_audit.py`. Sabotage: the audit
must flag the dropped 6aade9ec drafts (restore one from git history in a test fixture).

### Stage 1: real return addresses (host/guest_call.{hpp,cpp})

`call_guest_at(rt, ctx, target, args, real_ra)`: sets `ra = real_ra` (the address after the original's `jal`, which lies inside
the original function's FDE range) and ends the call when `ctx.pc == real_ra && ctx.gpr[29] == caller_sp`, instead of at the
sentinel; the sp test separates recursion into the same call site. `tail_call` for a throw ends with the same `ra`. Only
bodies of functions with an FDE use it; all others keep the sentinel. The callee still runs on a copy of the context. Open
point: `GuestFrame` and `Saved` restore sp and the s-registers in their destructors (host/guest_call.hpp:45-48); they must not
run during a native unwind (stage 3) and are harmless in stage 1-2 because the throw never returns into the body.

### Stage 2: compare the unwinder's input at the throw (host/diff_harness.cpp)

Treat entry to `_Unwind_RaiseException` (`0x08B758A4`) like a **terminal recorded import** in synthetic mode: both runs stop
there as if it were a sentinel. The original's run records, and the decompiled run must reproduce, (a) a0-a3, sp, ra and the
callee-saved registers, (b) for each frame on the `ra` chain up to the case's entry frame, the words the FDE's CFI says the
unwinder restores from (CFA, saved `ra`, saved s-registers), read through `.eh_frame` rows pre-computed by `tools/eh_frames.py`
into `recomp/analysis/eh_rows.tsv`, (c) the end-state RAM as today (the exception object lives in the heap and is compared).
Reuse `ImportRecord`/`ImportLog` (host/import_replay.hpp:29-37, :56-60): a new record kind `unwind_input` with the slot values.
Why this is sound for what it claims: the unwinder (guest code, recompiled, deterministic) reads registers, the slots above and
static tables; equal input gives equal output, so a body that agrees here cannot send the unwinder somewhere the original
would not. It does **not** show that the landing works end to end, nor that the pad code of a function runs right (below).

### Files touched

tools/eh_frames.py, tools/eh_audit.py, tools/tests/test_eh_frames.py, tools/tests/test_eh_audit.py, tools/decomp_gate.py (audit
in the pre-gate checks), host/guest_call.{hpp,cpp}, host/tests/guest_call_test.cpp, host/diff_harness.cpp,
host/import_replay.{hpp,cpp} + host/tests/import_replay_test.cpp, docs/agents/decomp-workflow.md, docs/FINDINGS.md.

### Verification and sabotage

- CTest `guest_call`: `call_guest_at` returns at the real ra with the right sp; a recursive call to the same site does not
  return early; the sentinel path is unchanged.
- CTest `import_replay`: an `unwind_input` record matches equal slots and mismatches on one differing word.
- Sabotages that must fail (each seen failing before the feature is relied on): (a) a throw-site body that omits the
  `s0` frame slot write: mismatch at the event (today: passes, FINDINGS 4042-4049); (b) a body with a wrong `ra` (the
  fall-through model of 6aade9ec): mismatch; (c) `GT_SYNTH_UNWIND=off`: the throw-path functions go back to `not comparable`.
- An end-to-end check is still needed that a handled exception crosses a decompiled frame: boot and one route under `--decomp on`
  with a known catch (see Risks); the verdict's boot check is the backstop.

## Functions (census: rem_walls_2026-12-21 + FDE membership from my `.eh_frame` parse)

45 of the 139 have an FDE. Exception-related, by group:
- **T, throw sites (22): approach 2 can reach them.** 08B5A960, 08B5A994, 08B5A9C8, 08B5A9FC (allocate/throw helpers), 08B6459C,
  08B645B4, 08B645CC (terminate/fatal paths), 08B62260, 08B62498 (`__cxa_throw`), 08B6250C, 08B63AF8, 08B75204, and the ten
  148-byte wrappers 08B5AA30, 08B5AADC, 08B5ABDC, 08B5ACDC, 08B5ADDC, 08B5AEDC, 08B5AFDC, 08B5B0DC, 08B5B1DC, 08B5B2DC
  (`operator new` + throw; their cleanup pad at 08B5AA88 and its loop run only when an exception passes through them, which no
  synthetic case reaches: that code stays checked against the asm by hand, like any path the gate does not run).
- **U, unwinder core (7): too risky, keep recompiled.** 08B7470C (2808 B), 08B754C4, 08B75710, 08B758A4, 08B75B04, 08B77B04,
  08B77D5C. They end by rewriting `sp`/`ra` (08B75A68; the b80 note "epilogue adds v1 to sp, overwrites saved ra (setjmp-like)"),
  the same wall as setjmp (FINDINGS 1459, 1883): inside a case `ra` is the case sentinel and the jump leaves the case.
- **K, catch sites (8): stage 3 only.** 08C71544, 08C717C8, 08C71A7C, 08C71D00 (ostream `operator<<` with `catch(...)`), 08C7125C
  (`_M_insert<long long>`, catch pad 0x08C7145C), 08C773A4, 08C65F04, 08B65728 (catch-all pad 0x08B658AC). The case completes in
  the original (it catches), so once a decompiled body can be unwound into, they compare like any function.
Not exception-related though FDE-bearing: 08C53ED0 (hang, spec 2), 08C6304C, 08C661C4, 08C64D48/08C6500C/08C66844/08C67154/
08C677D4/08C67BD8/08C67F3C/08C6F004 (alloca, spec 2).

## Stage 3 sketch (not designed here)

The call returns `Landed{pad, sp}` when, after a callee step, `ctx.pc` lies in the calling function's own range and
`ctx.gpr[29]` equals the body's frame base; a landing above that frame is a native `GuestUnwound` exception through the body to
the registry wrapper, which leaves `ctx.pc` for the dispatcher. `GuestFrame`/`Saved` destructors then must check
`std::uncaught_exceptions()` and not restore. A body gets structured `if (landed)` handler code. Cost estimate: a week of host
work plus a catch-planting synthetic scene (a host-built frame whose `ra` is a call site with a `catch(...)` pad in a real
FDE) so that cases have a handler to be caught by. **Not recommended before stage 2 results.**

## Risks and open questions

- Stage 2 proves equal *input* to the unwinder, not a working landing. The residue is code between the throw and the pad
  (cleanup pads, the pad's own code), unverified by any gate. This is a weaker claim than "verified"; it must be counted apart
  (like v2 global evidence) and say so in the report.
- The CFI row table assumes the CFA rule is constant at call sites after the prologue; a function with a variable frame (alloca,
  spec 2) has an `fp`-based CFA row; handle or exclude.
- `.eh_frame` parse and the 89 count are mine, not yet in a test; stage 0 turns them into one.
- 08B62498 and 08B6459C (terminate) mix "never returns" with "may be caught above": a terminal event is only right for the first.

## Decisions (user, 2026-12-21: "Me parece bien, sigue")

- **Stage 0 (`tools.eh_audit`) goes first, on its own,** before the other two specs.
- **The unwinder core (7 functions) is parked, not given up.** It stays recompiled for now. The goal is still 100 % with no emulation, so the README says "parked", not "permanent".
- **Stage-2 evidence** (comparing at `_Unwind_RaiseException`) counts as a separate, weaker tier in the progress report.
- **Stage 3 (catch sites, host-planted catch frame) waits** until the blocking-imports and small-gate-features specs are done.

### Narrowed by Claude, 2026-12-22, to be reviewed by the user

- **No `call_guest_at`.** Measured: a generated unit handles `jr $ra` with a local dispatch, so a real return address inside the
  callee's own unit is never seen by the host loop and the callee runs on into the original caller's code (FINDINGS, "A real
  return address runs past itself"). 20 of the 93 `jal` sites of the throw-site functions are same-unit.
- **`gt::throw_call` instead,** only for the last call of a throw path, whose callee never returns (`__cxa_throw`): `ra` is the
  address after the original's `jal`, the `GuestFrame` is released (sp stays lowered, the slots stay written) and control is
  handed over like `tail_call`, so no host frame of the body is left when the unwinder lands.
- **Every earlier call keeps `call_guest`'s sentinel.** An exception out of one of those callees does not get past the body,
  the limit every decompiled frame already has (`tools.eh_audit`). The gate reports such a case as not comparable.
- In scope: the four throw helpers and the ten 148-byte wrappers. Out: `__cxa_throw`, the terminate paths, the unwinder core,
  stage 3. Stage 2 is as above, in `host/unwind_input.*` (a capture and a verdict of its own, not an `ImportRecord`).
- **Only throws that can leave the function are compared** (added while implementing): when the original's walk does not reach
  the case's `ra`, the original terminates and the case stays not comparable, as before the stop. Otherwise the registers
  compared would be ones nothing ever reads.

