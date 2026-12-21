# Synthetic gate: alloca frames, globals in corpus recipes, per-case timeout

Status: **draft, awaiting user approval** (2026-12-21). No code before it is approved. Part 2 of 3 of the "harness walls"
work (1 = `2026-12-21-synth-blocking-imports-design.md`, 3 = `2026-12-21-synth-exceptions-design.md`). Extends
`2026-11-19-synthetic-pointer-graphs-design.md` (shapes, `global:` holders) and
`2026-11-11-coverage-guided-synthetic-inputs-design.md` (corpus recipes).

## Intent and why

Three small walls keep about 30 functions out of the synthetic gate. None needs a new kind of evidence: each is a missing
capability of the harness or of the frame helper, and each has a narrow, testable fix.

| Wall | Functions | Today |
| --- | --- | --- |
| B1 alloca: a frame whose size is known only at run time | 10 confirmed (+ about 6 in the brief) | no way to write the body |
| B2 a global the case must set (manager/singleton/env table), restored after | 7 | only v2 shapes, only arena-pointer values |
| B3 one hanging case kills the whole function's run | 3 confirmed (+ up to 4) | whole function "hung" |

## B1. alloca (a GuestFrame whose size changes at run time)

### What exists

- `GuestFrame` (host/guest_call.hpp:42-57) lowers `ctx.gpr[29]` by `bytes` (16-aligned) in the constructor, restores it in
  the destructor, and `at(offset)` is `ctx.gpr[29] + offset` (:51), i.e. relative to the *live* sp, not to a base.
- `tools.frame_audit` (tools/frame_audit.py:1-48) compares the first `GuestFrame frame(ctx, 0xN)` of each one-line body with the
  first `addiu $sp,$sp,-N` of the original's prologue (`PROLOGUE_WORDS = 12`). It does not know variable frames.
- FINDINGS "A wrong `GuestFrame` size passes the gate and its sabotage" (docs/FINDINGS.md:2751): the gate cannot see where locals
  live (the compare ignores the 64 KiB dead stack window below the entry sp, host/diff_harness.cpp:79, `end_state`, :389), so an audit
  against the asm is the only check of a frame size.
- The pattern in the originals (read with `tools.disasm`): `08C64D48` sets `fp = sp` after its fixed frame (08C64D50), then
  `addiu v0,s1,0x1E; ins v0,zero,0,4; subu sp,sp,v0` (08C64E08-08C64E14) and ends with `addu sp,fp,zero` (08C64EE4);
  `08C66844` and `08C67F3C` do it four times. The alloca'd block is reached through `sp`/`s7` and the fixed frame through `fp`.

### Approaches

1. Extend `GuestFrame` in place (`alloca()`; `at()` stays sp-relative). Wrong: after `alloca` `at()` would move the whole fixed
   frame, and nested `GuestFrame`s in existing bodies already rely on the live-sp meaning.
2. **New class `GuestVarFrame` (pick):** same constructor and destructor as `GuestFrame` (destructor restores the entry sp), a
   fixed `base()` (the sp after the fixed frame, i.e. the original's `fp`), `at(offset)` relative to `base()`, and
   `std::uint32_t alloca(std::uint32_t n, std::uint32_t add, unsigned align_bits)` that lowers `ctx.gpr[29]` by
   `(n + add) & ~((1 << align_bits) - 1)` and returns the new sp. The body keeps `ctx.gpr[30] = base()` as the original does.
3. A worst-case constant frame. Rejected: callees would see a different sp, which is exactly what the audit tries to protect.

### Design

- Files: host/guest_call.hpp (class), host/tests/guest_call_test.cpp, tools/frame_audit.py, tools/tests/test_frame_audit.py,
  docs/agents/decomp-workflow.md (one line).
- `tools.frame_audit`: a body with `GuestVarFrame frame(ctx, 0xN)` is checked against the same `addiu $sp,$sp,-N`; when the
  original contains `subu $sp,$sp,$reg`, the audit also reads the preceding `addiu rd,rs,ADD` and `ins rd,zero,0,BITS` (or
  `andi`/`srl/sll` forms) and requires each `frame.alloca(n, ADD, BITS)` in the body to match one site, in order. A body that
  allocates with `GuestFrame` but whose original has a `subu $sp,$sp,$reg` is an audit error: it is the one defect the gate misses.
- Compare: the exit `sp` is compared (it is in `EndState.gpr`), the alloca block lies in the dead stack window and is ignored;
  data in it shows only through escaping pointers and through callees' own saved registers. That is the same strength as the
  fixed frame today; the audit carries the rest.

### Verification

- CTest `guest_call` (host/tests/guest_call_test.cpp): `GuestVarFrame` restores sp after two allocas and after an exception;
  `at()` stays on `base()` after `alloca`; the rounding for `n = 0, 1, 0x11, 0x20` with `ADD=0x1E, BITS=4` equals the asm's.
- pytest `tools/tests/test_frame_audit.py`: a fixture body with `GuestFrame` for an alloca original is reported; a matching
  `GuestVarFrame` with the right `ADD/BITS` is not; a wrong `ADD` is reported. Each seen failing first.
- Sabotage that must fail: alloca size off by 16 in a verified function: the audit flags it (the gate may not; documented).
  The per-function s0 sabotage still pins each function through the normal synthetic cases.

### Functions

Confirmed by scanning the 139 for `subu $sp,$sp,$r` / `addu $sp,$sp,$r` in the epilogue-free part: 08A2BDF0, 08A4D0E8, 08C64D48,
08C6500C, 08C66844, 08C67154, 08C677D4, 08C67BD8, 08C67F3C, 08C6F004 (about 8.9 KB). The brief's "16 / 17 KB" also names
089C9F24, 08B122C4, 08B5A018 and others from older notes ("alloca" in b32/b41) that my scan did not show; **inferred**: those
use a different idiom or the note was wrong. Each of them also has a second wall (sceIo, heap, hang), so the unlock count
depends on specs 1 and B3: 08C64D48, 08C67154, 08C67BD8 (b80: only alloca) are the pilots.

## B2. Globals settable from a corpus recipe, restored after the case

### What exists

- v2 shapes: `global:0xADDR=struct:SIZE` points the word at ADDR to a fresh arena slot, in v2 cases only, at most 4 per function,
  ADDR inside `.data/.bss` (host/synth_case.hpp:100-123, host/diff_harness.cpp:63). The poke is applied before both runs and
  restored after, in reverse order (host/diff_harness.cpp:1074-1094).
- `scene_pokes` (host/synth_case.cpp:110): hard-coded, one function (`08945F6C`, flag `0x08CF2F08`), odd cases only.
- Recipes (host/synth_case.hpp:56-76): mutations `reg:`, `word:`, `block:` with values `imm|arena|live|class`. No global kind.
- Why the 7 miss: 0883976C needs `0x08CF2980` non-null (a manager); 08B7E8D8 (TZ parser) walks `getenv` over the table at
  `0x08CE1240`, which needs `char *` entries to ASCII text, not arena words; 08BB6D50 needs the live singleton `0x08D75F9C`
  (a pool); 08AA15C0 a scope singleton slot; 0892FDA0 `0x08CF298C`; 089645C4 flag `0x08CF3900`; 08990D6C `0x08CF68E8`.

### Approaches

1. Hard-code in `scene_pokes` per function. Rejected: C++ per function, invisible to the corpus tools.
2. **Recipe mutation `global:0xADDR=V` (pick)**, `V` as for `reg:` (`imm`, `arena`, `live`, `class`), range-checked against the
   data segment like shapes. Recipes stay "a generated case plus mutations, no game bytes". One address may appear once per
   recipe, at most 4 per recipe.
3. Extend shapes only. Kept as the second half of the pick: a new shape field kind `bytes:+OFFSET="TZ=UTC0"` (ASCII, at most
   64 bytes, zero-terminated) for the env table, since arena words cannot hold text.

### Design

- Files: host/synth_case.{hpp,cpp} (`MutationKind::Global`, `format_recipe`, `parse_recipe`, `make_recipe_case` fills
  `SynthInputs::pokes`), host/diff_harness.cpp (nothing: pokes already apply and restore for recipe cases because
  `inputs.pokes` is merged, :1075), tools/synth_corpus.py (parse/merge/dedupe), host/tests/synth_case_test.cpp.
- Format: `ADDRESS INDEX SEED [reg:..] [word:..] [global:0x08CF2980=live:2] ...` (hex address, same number parser as
  `parse_number`, host/synth_case.cpp:183).
- Compare unchanged: the poke is applied before the original's run, reapplied to the same memory for the decompiled run (RAM is
  restored between runs), compared as part of end-state RAM (a function that writes the global leaves it different in both runs
  or equal in both), and put back after the case. A global that the function writes is therefore *compared*, not hidden.
- Anti-goal check: the poke is a case input, never an exclusion from the comparison.

### Verification

- CTest `synth_case`: recipe round trip with `global:`; address outside `[globals_begin, globals_end)` is a parse error;
  more than 4 globals is an error; v1 hashes unchanged (recipes without `global:` replay as before).
- pytest `tools/tests/test_synth_corpus.py`: merge keeps two recipes that differ only in a global as two recipes.
- Sabotage that must fail: with the global recipe, a body that skips the read of the global (or reads another one) mismatches;
  without the recipe (`GT_SYNTH_CORPUS=off`) the function goes back to `not comparable` (proves the feature compares it).
- Pilot: 08B7E8D8 (needs `bytes:`) and 0883976C (needs `live:`).

## B3. A per-case timeout in the synthetic child

### What exists

- Every function's cases run in one forked child; the parent kills it after `kChildSeconds = 10` (+ search seconds) and the
  whole function becomes `synthetic: hung (killed after N s)` with all `g_cases` counted skipped
  (host/diff_harness.cpp:931, :1022-1026, :1051-1055).
- The child sends its v1 block only after all v1 and corpus cases (:1160-1165); a hang in v1 or the corpus loses everything,
  a hang in the v2 cases loses only v2 (`[v1-end]`, host/synth_report.hpp:5-8).
- There is a time bound inside a case, `kMaxSyntheticTime = 20 ms`, but it is tested once per 1024 dispatcher steps
  (host/diff_harness.cpp:76-77, :405-411), so a loop inside one recompiled function (or a decompiled loop that calls no guest
  code) never sees it; the comment at :910-912 says so.
- Evidence: 08AD2204 (b47: "original hangs on v1 generated case 4, kills child incl. corpus; needs per-case timeout"), 08C53ED0
  (b52: loops forever on node kind >= 4), 08B5A018 (b41: hangs on generated cases).

### Approaches

1. In-child `SIGALRM` + `siglongjmp` out of the case. Rejected: the case holds write-protected pages, `g_in_case`, kernel
   isolation, a sentinel and a half-run guest stack; resuming after a jump out of it risks wrong results that look like passes.
2. In-child watchdog thread that writes `[hung N]` and `_exit`s. Cheap, but the remaining cases are still lost.
3. **Parent-driven resume (pick).** The child sends a line before each case and a tally after it; the parent kills a child whose
   current case exceeds `GT_SYNTH_CASE_SECONDS` (default 3, normal cases take milliseconds), then forks a fresh child (the
   parent's state is pristine) that starts at the next case with the cumulative tally.

### Design

- Protocol (host/synth_report.{hpp,cpp}): extra lines prefixed `[p] `, ignored by today's parser path and stripped first:
  `[p] start ORD`, `[p] dec ORD` (sent when the decompiled run starts, from the harness at the point where the phase becomes
  Replaying), `[p] done ORD C E M S I` (the cumulative entry counters, plus the first mismatch/skip text once, like the v1 block).
  `ChildReport` gains `hung_ordinal`, `hung_in_decompiled`, `resume_tally`.
- Parent (host/diff_harness.cpp `poll_children`, `finish`): `Child` gets `case_started`, `ordinal`, `phase`. A case over its limit
  -> SIGKILL -> `finish` merges the tally, records the hung case, and spawns a continuation child with
  `{start = ORD + 1, tally}`; at most 4 continuations per function, then the rest are skipped with `synthetic: N cases hung`.
  The case ordinals are the same deterministic list the child already iterates (v1, corpus, v2); the continuation child skips
  the first `start` of them without running.
- **Hang in the original's run: the case is not comparable** (counted in `skipped`, reason `original hung (case ORD)`).
  **Hang in the decompiled run after the original returned: a mismatch** (`decompiled run hung where the original returned`),
  consistent with the rule that a decompiled fault where the original returned is a mismatch (docs/agents/decomp-workflow.md:58).
  This is why the `dec` heartbeat exists; without it the rule cannot be kept and the feature must not ship.
- Report line `hung cases: N (original K, decompiled D)` per function, parsed in `tools/decomp_gate.py`.

### Verification

- CTest `synth_case` (parse tests in host/synth_report): a killed output with `[p]` lines yields the last tally and the hung
  ordinal and phase; an output cut inside a line is ignored; old-format output parses as before.
- pytest `tools/tests/test_decomp_gate.py`: the `hung cases:` line and the counts.
- Sabotage that must fail: (a) a decompiled body with an infinite loop where the original returns -> reported mismatch, exit
  code 2; (b) `GT_SYNTH_CASE_SECONDS=0` or `GT_SYNTH_RESUME=off` -> 08AD2204 returns to `hung` for all cases; (c) a body whose
  original hangs on case 4 compares the other cases and `sabotage --synth` pins it.
- Unlocks: 08AD2204, 08C53ED0, 08B5A018 (confirmed by notes); 08A76330 ("every case hung") and 088FCCCC only if some case does
  not hang. Functions that never return (08AD093C, 08B52A48, 08BB1534, 08B645CC) stay out: no case can finish.

## Constraints common to the three

- No change to the comparison, to `EndState`, or to the sabotage tool beyond new report lines.
- No change to `src/` bodies' use of `call`/`call_set`; `GuestVarFrame` is an additive helper.
- Heavy jobs under the memory cgroup as always; the synthetic runs of the pilots use the usual `GT_SYNTH_ROUTE` groups.

## Risks and open questions

- B1: functions that both alloca and use `fp`-relative locals need the body to track `fp` as a local; if a callee reads `fp`
  as a saved register it must equal the original's value (it will: `base()`).
- B2: a recipe that points a manager global to a `live:K` object makes the function run real code on a real object; the
  global is restored but the object may be mutated. Mutations of live objects are compared like any RAM write.
- B3: slower machines: 3 s may be too short under load (six children). The limit is per case, measured on the child's wall
  time; to be tuned in the pilot, never raised for a single function.
- The 7 + 7 + 3 counts overlap with specs 1 and 3; the realistic first yield of all three B features is about 10.

## Decisions (user, 2026-12-21: "Me parece bien, sigue")

- **Approved as written.**
- **Per-case timeout:** default 3 s, tunable.
- **Order:** this spec goes after the blocking-imports spec.
