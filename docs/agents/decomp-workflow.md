# Decomp workflow — from asm to readable C that behaves the same

> Part of `AGENTS.md`, kept in its own file so `AGENTS.md` fits the 32 KiB Codex reads by
> default. Its rules bind all the same: `AGENTS.md` lists the hard ones in *Rules by topic* and
> says when to read this file. Edit the rule here, not a copy of it.

**Status:** this loop becomes runnable once the recompiled baseline (Phase 2) and the differential
harness (Phase 3) exist. Until then it is the contract those phases have to satisfy, not a recipe that
works today. Commands marked *(planned)* don't exist yet.

## Why differential, not matching

Strategy B (user, 2026-10-09): the exact Sony GCC builds are not public, and the goal is source that
compiles on other platforms. So a decompiled function is proven by **behaving exactly like the
original** on the same inputs — the original being the PSPRecomp translation of the real code, which is
mechanical and therefore trusted. Byte-matching survives only as optional extra evidence (last section).

## The loop, per function

1. **Pick** — from the progress report *(planned)*: leaves first (no undecompiled callees needed),
   functions whose callers or callees are already done, library code identified by NID/string. Claim it
   in the branch name so two agents don't take the same function.
2. **Context** — collect what's known: `include/` types, `config/symbol_addrs.txt`, FACTS, REA/Ghidra
   pseudocode of the function and its callers ([reverse engineering](reverse-engineering.md)).
   Read the asm with `.venv/bin/python -m tools.disasm ADDR` (relocations applied, every branch printed as `-> ADDRESS`): a target counted by
   hand was once a word off (FINDINGS).
3. **Draft** — m2c (`-t mipsel-gcc-c`) and Ghidra pseudocode are **reading aids**. The C/C++ in `src/`
   is written by hand, with real names, types and structure. PSPRecomp's generated C++ is never the
   draft (`AGENTS.md` § Decompilation).
4. **Capture cases** *(planned)* — the harness records the function's inputs (argument registers, the
   guest memory it reads) and outputs (return value, memory it writes, calls it makes) from real runs
   of the recompiled game reaching the states that exercise it. Cases hold no game bytes beyond what
   the function touches, and live in `tests/differential/` only if they are free of copyrighted
   content; otherwise they are regenerated locally from the user's dump.
5. **Run differential** *(planned)* — recompiled original vs decompiled, same cases, everything
   compared. Iterate until equal.
6. **Boot check** — the full game with the function swapped reaches the reference states
   ([runtime verification](runtime-verification.md)).
7. **Land** — swap the function to the decompiled version in the default build, name what you can
   prove, commit with the case count. Stuck past the [debugging budget](debugging.md#the-loop-is-the-cost):
   leave it recompiled, keep the draft in a branch or behind a disabled switch with a one-line note.

## What "done" means here

- The differential cases pass **and** they cover the function's branches that real play reaches —
  a function tested only on its early-return path is not done. Record which branches the cases hit.
- **A function that writes memory needs at least one compared case that changed memory**
  (`cases that changed memory` in the `[decomp]` report). A memset of already-zero memory proves
  nothing about the writes: a sabotaged memset passed such cases (FINDINGS).
- **The gate is shown failing once per function**: sabotage the return value or a write, run
  `--decomp diff`, see `mismatched` > 0 and exit code 2, restore.
- The boot check is green with the function swapped in.
- **Functions no route reaches: synthetic cases** (spec `2026-10-25-synthetic-cases-design.md`).
  `tools.decomp_gate synth TAG [--only ...]` runs the `dealer` route, then generated cases of every installed function
  (arguments and a 64 KiB arena of pointers, small ints, floats and trivial real functions) through the same harness,
  each function in a forked child (a hang or crash ends only it). A function is **verified by synthetic cases** with
  ≥ 1 equal case, 0 mismatches and `tools.decomp_gate sabotage --synth` pinned on it. That is weaker than a route case
  (the inputs are not the game's) and is counted apart. An original that faults is "not comparable"; a decompiled run
  that faults or stops where the original returned is a mismatch: it read or called what the original did not.
  The report keeps only the first not-comparable reason; `GT_SYNTH_SKIP_LOG=1` prints every one
  (`[decomp] skip NAME call N: original|decompiled: REASON`), for a hand-built corpus that does not compare.
  `GT_SYNTH_ROUTE=<full route>` sets the scene with another route (its full-gate length + 1500 s): script natives whose
  holders reach race objects fault in the original after `dealer` and compare after `race` (FINDINGS). A batch
  verified that way is re-checked in its verdict with the same variable. The variable takes a comma-separated list
  (the routes run side by side). A verdict runs eleven scenes, every one some function was verified after (`GT_VERIFY_SYNTH_GROUPS`): the PR's
  own functions in three groups, or every function one scene at a time with a worker per CPU (`GT_SYNTH_JOBS`; ~36,000 functions need about
  1,000 s with 10 workers, and a hold of the CPU lock ends at 1,800 s).
  **Generator v2 (spec `2026-11-19-synthetic-pointer-graphs-design.md`):** after the 8 v1 cases each function gets `GT_SYNTH_V2` more (default 8, 0 = today's
  run exactly) whose arena words are only arena pointers, tables, zero, small ints and floats, so a chain of dereferences stays valid; optional
  `config/synth_shapes.txt` lays out a register's struct. A line may lay out up to four registers and hold objects inside objects
  (`obj:NAME=struct:SIZE`, `field:+OFF=obj:NAME`, `reg:aX=obj:NAME+OFF`, `rest=KIND`; spec 2026-12-23; grammar at the top of the file). For many functions
  without inputs, try the same generic layouts on all of them first (FINDINGS 2026-12-23). **Global holders (addendum 2026-11-20):** a shape line may also carry
  `global:0xADDR=struct:SIZE` (at most 4, ADDR in the ELF's `.data`/`.bss`) and its `field:` words; in that function's v2 cases the word at ADDR is
  poked to a fresh pointer-closed arena slot before both runs and restored after, so a function that first reads a null holder compares (v1 cases and
  every other function are untouched). The report prints `v2 cases: compared N, equal M` per function and, for a global-shaped one,
  `v2 global cases: compared N, equal M` too: that evidence is weaker than a scene and counted apart.
  `.venv/bin/python -m tools.synth_v2 OFF.log ON.log` gives the per-file before/after table. v1 inputs are hash-pinned in `host/tests/synth_case_test.cpp`.
  **Scripted imports (spec `2026-12-21-synth-blocking-imports-design.md`):** in a synthetic case a blocking import (DelayThread, IoRead/IoWrite, a
  semaphore wait or signal the kernel would refuse) is answered by the harness; the decompiled run must make the same calls in the same order with the
  same argument registers and the same bytes behind pointers. The report prints `scripted imports: N calls in M cases (equal E)`; a function whose
  every equal case used one is the **scripted tier**, weaker than a plain synthetic case, listed in `config/scripted.txt` and counted apart by
  `tools.progress`. `GT_SYNTH_SCRIPTED=off` restores today's behaviour; `reply:K=imm:V` in a recipe overrides the K-th scripted reply.
  **Corpus (spec `2026-11-11-coverage-guided-synthetic-inputs-design.md`):** `config/synth_corpus/<ADDRESS>.txt` holds recipes (a generated case plus
  mutations, no game bytes) that earlier searches found to reach new branches; the synthetic gate replays them after each function's
  normal cases (`GT_SYNTH_CORPUS=off` disables, another directory replaces). `tools.decomp_gate coverage TAG --only ... --synth --search N`
  searches (needs the coverage build; memory-bounded: 3 children, a child stops its search after 768 MB of growth) and merges the finds
  with `tools.synth_corpus`. A corpus case that mismatches is a finding, never dropped.
  **Small gate features (2026-12-21):** a case that outlives `GT_SYNTH_CASE_SECONDS` (3 s) is `hung`: a hang of the decompiled body
  is a mismatch. A recipe may carry `global:0xADDR=V`. A run-time-sized frame (`subu $sp,$sp,$reg`) uses `GuestVarFrame` and
  `frame.alloca_bytes(n, ADD, BITS)`; `frame_audit` checks ADD and BITS. FINDINGS, "Synthetic gate: per-case timeout...".
  Batches over the functions no gate verified: `tools.corpus_batch plan` (batch lists), `tools/corpus_batch.sh N LIST` (search, before/after, sabotage pair, verdict);
  one batch PR open at a time, numbers = verified before/after in the dealer scene.
  `tools.decomp_gate coverage TAG --only ... --synth` reports which branches synthetic cases took (a verified function can still
  have most of its branches untaken: FINDINGS, "How deep synthetic cases go"); read that list against the asm before claiming more.
- **Recorded routes below the gate's threshold are extra routes** (spec `2026-12-04-extra-routes-design.md`).
  `tools.pad_record reach NAME --write` keeps a route that replays but reaches fewer than 20 new functions in
  `config/extra_routes/NAME.txt`. A gate runs it only when it installs one of the functions it reaches (or every
  function), and prints `extra route: NAME`.
- **Functions neither a route nor a synthetic case reaches: a proof** (spec `2026-12-03-formal-equivalence-design.md`).
  `.venv/bin/python -m tools.equiv ADDRESS [--file SRC] [--unwind N] [--timeout S] [--why]` builds a harness that
  runs the decompiled body and its recompiled original from one symbolic state (all of RAM, every register) and asks
  ESBMC (`tools/setup.sh --with-equiv`) whether the gate's observables can differ. Verdicts:
  - **PROVEN** — equal for every input the model admits. *Complete*: every input. *Bounded:N/C*: every input whose
    loops run at most N times and that makes at most C calls (the complete run was skipped or did not pass); paths
    past the bounds were not checked. Both count as verified (spec), and the report keeps them apart. A PROVEN needs
    two twins to FAIL, or it is UNKNOWN: `-DEQUIV_REACH` (both ends reachable) and `-DEQUIV_SABOTAGE` (s0 flipped on
    the decompiled side). The original's preconditions (accesses in RAM, aligned, outside its spill slots, no read of
    free stack it never wrote) prune its inputs; on the decompiled run they are checked.
  - **What the proof does not see:** an argument the decompiled call omits when the original passes it (a register
    counts only when both runs set it): run `tools.call_audit` too. A path pruned by the original's preconditions is
    not compared (the twins catch a proof with no path left, not one with fewer paths).
  - **DIFFERENT** — some input separates them. `--why` names the equality that fails, by bisection.
  - **UNKNOWN** — timeout (CPU seconds, so load does not decide it), memory, or something the model leaves out
    (register jumps, the VFPU). A Sony import stub (`.sceStub.text`) is always UNKNOWN: on disk it is an empty leaf,
    at run time the HLE import, so it is never a target (`tools.import_stubs`).
  Batches: `--batch LIST --summary TSV [--resume] [--skip-complete]` (LIST lines: `ADDRESS FILE`). Each run is ~1 GB
  in `gt-heavy.slice`. A proven function is listed in `config/proven.txt` (address, `complete` or `bounded:N`, tool
  version, date), written when the function lands (`gt-ops/proven/landproven.py`; the record's `digest` ties the
verdict to the sources it proved and `--resume` reruns a changed one), and counted apart by `tools.progress`. Routes
still compare it when they reach it.
- **Functions the proof cannot finish (UNKNOWN: out of memory, time-out): differential fuzzing** (spec
  `2026-12-14-equiv-fuzz-design.md`, user decision 2026-12-14). `.venv/bin/python -m tools.equiv.fuzz ADDRESS [--file SRC]
  [--seconds 600]` (or `--batch LIST --summary TSV [--resume]`) compiles the proof's own harness natively with libFuzzer:
  same entry state, call oracle, RAM model and preconditions; every word either run writes is compared at each call and
  at the exit. **FUZZED** needs 0 mismatches, every feasible branch side of the original covered (`llvm-cov`; the only
  exempt side is the retry of an ll/sc loop) and the s0 sabotage caught; a **DIFFERENT** saves the input
  (`recomp/analysis/equiv/<ADDR>/fuzz-crash.bin`) and names the failed check. FUZZED is **not a proof**: it is listed
  in `config/fuzzed.txt` and reported apart by `tools.progress`; the PR verdict runs as for proven batches.
- The code compiles cleanly with the host compiler at the project's warning level — no new warnings.

## Working in batches — how the hot-leaf PRs are made

Most functions so far land in batches (`src/game/unsorted/hot_leaves.cpp`, one `// --- batch N ---`
marker each). The gate cost is fixed per run (build + three pad routes), so it is paid once per batch,
never per function. Settings measured and decided by the user on 2026-10-12:

- **Batch size: ~80 functions** (60–100). Fewer wastes gate time; many more makes a red gate slow to
  bisect. One branch `decomp/hot-leaves-N`, one PR per batch.
- **Hand-written singletons (`hot_batch_N.cpp`, `decomp/singletons-N`): 15–25 functions per PR**
  (user, 2026-11-03). These are 75+ instruction functions verified by synthetic cases, so ~80 is too
  many to draft per cycle, but 3–6 per PR let the fixed cost (build, synth, full gate, verdict gate)
  dominate and progress crawled. Draft several candidates while the previous PR's gate runs, then do
  one build/synth/gate/PR cycle for the whole batch.
- **Two gates.** The routes always run in parallel, in one memory scope (each `gt_native --decomp
  diff` is ~290 MB): race, dealer, garage, buy, options, drift, challenge, dirt, manual, circuit, challenge2, trialmtn, each
  `GT_PAD=$(grep -v '^#' config/pad_routes/<route>.pad) build/gt_native --max-seconds <s> --decomp diff`.
  - **Fast gate (while iterating on a batch):** `GT_DECOMP_ONLY=<the batch's addresses, comma-separated>
    LCS_UNCAPPED=1`, routes at race 200 s, dealer 100 s, garage 103 s, buy 110 s, options 230 s — ~5 min with the build. With
    only the batch installed the game isn't slowed by the other ~2,000 functions' cases, and a 200 s
    uncapped race compares the same batch functions with the same case count as the full 600 s run
    (measured 2026-10-12).
  - **Full gate (once, before the PR):** every function, real time, the 11 routes of `ROUTES["full"]`
    (`tools/decomp_gate.py`). Each one ends `GT_PAD_EXIT_AFTER` vblanks after its pad script is done (600; the race
    23,400, its 600 s of racing), with the wall clock only as a cap, and **fails if its script did not finish**: 11
    routes in parallel run slower than real time, and a wall-clock end cut 5 of them short (2026-10-20). ~20 min. It is the regression check for everything already landed. Since
    2026-10-14 a case copies and compares only the RAM pages its runs write (`host/dirty_pages.hpp`), so the
    game keeps real time with every function installed and the menu routes reach their menus again
    (before, they never left the title screen — FINDINGS).
    **It also fails when its compared total drops** below `config/decomp_gate_floor.txt` minus max(50, 1 %): an installed
    function can stop other code from running with 0 mismatches, and fewer compared functions is the only sign (batch
    100 re-registered `func_08A9DD14` and lost 286; the PR blamed load). Bisect with `GT_DECOMP_ONLY`; never blame
    load without an idle re-run. After a passing full gate on a PR, `full TAG --raise-floor` raises the floor
    (a ratchet: never lowered by hand without saying why in the commit).
- **The tool:** `.venv/bin/python -m tools.decomp_gate fast TAG --only <addresses or @file>`, `full TAG`,
  `sabotage TAG --file <source> --only ... [--full]` (bumps s0 and a RAM word in the listed functions, runs the fast
  gate - or with `--full` the full routes, for functions only they reach - restores the file, reports undetected ones) and `report TAG` (re-reads a run's logs, sums the routes).
  Before every gate it runs `tools.contract_audit`, which lists registrations whose callers read a return
  register the ReturnKind leaves uncompared (v0 of a "Void" function) and fails on a `GT_DECOMP_NESTED` one.
  It takes the shared heavy-job lock and the memory cgroup itself. Tooling the workflow needs lives in
  `tools/`, never only in a session's scratch directory (a reboot wiped those once, mid-PR).
- **When a function is registered (verified):** in this PR's validation it was reached — compared
  (> 0), or run nested in > 0 equal cases of a decompiled caller — with 0 mismatches in the fast **or**
  the full gate, and the tool pinned its sabotage on it. Inside a case, nested decompiled callees run
  decompiled in the decompiled run (spec `docs/superpowers/specs/2026-10-13-nested-verification-design.md`),
  so a helper reached only through its decompiled callers is verified through them — for callees
  registered with `GT_DECOMP_NESTED` (return contract audited: every register a caller reads after the
  call is set as the original sets it, v0 of a "Void" function included; the subsystem macros use it); `sabotage` pins a
  mismatch on a function only where it was the one sabotaged function in that case, and re-runs
  parents and callees that always mismatched together in separate rounds. The real-time full gate
  often doesn't reach script-driven functions that the uncapped fast gate does; "compared 0 in the full
  gate" alone is not a reason to unregister. A function compared 0 in every run stays unregistered.
  Two registrations of one address are refused at startup (`gt::duplicate_registration`): moving a
  function into a subsystem means deleting its old registration (`src/core/` generic helpers included).
- **Per batch, in order:**
  1. Write the batch from the asm / generated code as a *reading aid* (never copied); check that no
     `func_X`, `kX` constant or helper name already exists in the file.
  2. Fast gate: 0 mismatches on all the routes.
  3. **Unregister what the gate can't see**, with a comment saying why (the `GT_DECOMP` line stays,
     commented out): `compared 0` and `nested in 0 equal` (reached neither directly nor through a decompiled caller) or
     everything `not comparable` (reaches imports that block or switch threads; see below).
  4. **Sabotage, fast gate**: `tools.decomp_gate sabotage` inserts, as the **first** statement of every
     listed function, a bump of s0 (`ctx.gpr[16] += 1u;`) and of a kernel-region RAM word
     (`SABOTAGE_WORD`; a caller restoring s0 erases the s0 bump of a function reached only nested —
     FINDINGS), runs the fast gate and restores the file. s0 is callee-saved and always compared, and a
     bump at entry survives early returns, guest calls and tail calls — sabotaging the return value at the
     end missed functions whose routes only took an early return, and tail callees overwrite v0. Add,
     don't XOR: a function that calls another sabotaged one directly would flip s0 twice and pass
     (FINDINGS). Every function must be pinned by `tools.decomp_gate sabotage`; never land one whose
     sabotage was not detected.
     - **Template instances** (`GT_DECOMP_CONSTRUCT(0x..u, …)` and the like, no name of their own) are
       handled too: the tool finds the shared body their macro registers and sabotages it — so every
       installed registration of that body is sabotaged — and only credits a target with a case where it
       was the one sabotaged registration. Targets it can't resolve (a C++ template function such as
       `set_boost_param<N>`, a macro defined in a header) are listed: bump those by hand.
  5. **Frame audit**: `.venv/bin/python -m tools.frame_audit FILE.cpp` (no file: every `src/**/*.cpp`) must
     report 0 wrong. The gate does not see stack layout, so a `GuestFrame` size that differs from the
     original's `addiu $sp, $sp, -N` passes it and its sabotage (FINDINGS).
  5a. **EH audit** (stage 0 of the exceptions spec): `.venv/bin/python -m tools.eh_audit FILE.cpp` flags a body of a
     function with an `.eh_frame` FDE whose `GuestFrame` size or saved-register stores (`ra`, `s0-s7`, `fp` at the CFI's
     slots) differ from what the guest unwinder reads. A lint, 1816 known findings at its introduction: a batch must add
     none for its own functions that reach the throw (`[reaches throw]`).
  **Throwing functions** (exceptions spec, 2026-12-22): lay the frame out as the original (`put` every saved slot) and end with
  `gt::throw_call(frame, ctx, 0x08B62498, RETURN_ADDRESS, {exception, type_info, destructor})`, never `call` + return. In
  synthetic mode both runs stop at the unwinder's entry and the gate compares what it reads; a function verified only that
  way is in the **unwinder-stop tier** (weaker: no landing is run), listed apart. A case whose original could not be caught
  outside the function (its stack ends in a callee with no FDE) is not comparable. The gate writes `recomp/analysis/eh_rows.tsv`;
  `GT_SYNTH_UNWIND=off` turns the stop off. Calls before the throw stay ordinary ones.
  **Routines that never return** (last-functions spec, 2026-12-22): `config/terminal_routines.txt` lists them (`_exit`, `longjmp`,
  `sceKernelExitGame`, …) with how many argument registers each takes. In synthetic mode both runs stop at the entry of one and the gate
  compares the routine reached, its arguments, `sp` and memory; not `s0`-`s7` and `fp`, which a C++ body does not keep. A function verified
  only that way is in the **terminal-stop tier** (weaker), listed apart. `GT_SYNTH_TERMINAL=off` turns the stop off. A caller of `longjmp`
  ends with `gt::throw_call(...)` like a throwing function, so no host frame stays behind; a caller of `setjmp` cannot be decompiled (the
  jump comes back into its body) and stays recompiled.
  5b. **Call audit**: `.venv/bin/python -m tools.call_audit FILE.cpp` must report no new finding for the batch's
     functions. It flags a call that passes fewer argument registers than the original sets for a callee that reads
     them, and a read of v1 after a v0-only `call()`. Both are invisible to the gates: the callee runs on a copy of
     the caller's context, so it reads a stale register, and a callee that sleeps is never compared. Two such bugs
     broke play on 2026-11-26 (FINDINGS). It is a lint: each hit is checked against the asm.
  5c. **Routes with everything decompiled**: after a merge that installs many functions, every route with `--decomp on` next to
     `--decomp off`, uncapped (1-2 min each). In diff mode the original's result goes on, so a function that hangs or stops the game shows
     only here (FINDINGS 2026-12-22: the music feed, a `setjmp` caller). One synthetic scene with every function installed as well: `--only`
     runs replace a decompiled callee by the original and miss what a nested body leaves in `v0`.
  6. Restore, full gate, update README counts + ROADMAP, regenerate the progress map, commit
     (`feat(src/game): N more hot functions — … (diff T functions, 0 mismatches)`), PR, merge.
- **Branches the gate did not take** (`tools.decomp_gate coverage TAG --only ...`): the fast gate proves only the paths its
  compared cases take. The coverage run builds the sources that register those functions with LLVM source-based
  coverage (CMake `GT_COVERAGE_FILES`, reset afterwards), runs the fast gate and prints per function the branch outcomes no
  case took and the code regions that never ran. Compare each such path with the asm by hand and list it in the function's
  comment ("Branches the routes do not take (checked against the asm by hand): ..."). Read the branch **target** block, not
  only the delay slot: a value set in a delay slot is the result only if the target does not overwrite it.
- **Literals the gate cannot see** (`.venv/bin/python -m tools.literal_check src/game/unsorted/hot_batch_N.cpp`): every
  hexadecimal literal of every `void func_X(` must appear in that function's own `tools.disasm` output (immediates, resolved
  addresses, call targets, the 32-bit value of a `lui`/`ori` pair or of a bare `lui` float constant). Batch 90 shipped
  0x11111111 for the asm's 0x01111111 on a path no route runs; the tool finds that kind of typo (it exits 1). A literal built
  in two steps that are not an immediate pair (a displacement added to a register) is listed with `--allow 0xFUNC:0xVALUE`.
  Run it before the first gate and after every edit of the file, and put its result in the PR body.
- **Loads the disassembly view may hide** (`.venv/bin/python -m tools.sp_loads src/game/unsorted/hot_batch_N.cpp`): a view of
  `tools.disasm` with the callee-saved saves and reloads filtered out also drops a REAL `lw $s0, 4($sp)` (batch 94: `func_08A1F328`
  reloaded `s0` from the word a callee stored at sp + 4 and the first gate faulted). The tool lists, per function of a batch file, the
  `lw $sN/$fp/$ra, off($sp)` whose register was never saved to that offset; each one must be modelled in the C++ (`word(rt, frame.at(off))`).
- **Argument registers a call leaves unset** (`.venv/bin/python -m tools.arg_reads src/game/unsorted/hot_batch_N.cpp`): for every
  `call_set` / `call_keep` with a literal address it lists the argument registers (a0-a3, t0-t3) the callee reads before writing them
  that the call does not pass (a callee then sees whatever the C++ context holds from an earlier, different call: batch 93). The scan is
  by address order, not a flow analysis, so a line is a place to read the callee's head: batch 95 got six, all harmless (a variadic
  `sprintf` and a register spill read the unused argument registers, `func_08B36170` copies `t3` to `t2` only to compare them with each
  other, `func_089AAC8C` writes `a1` before its first use on the path that matters). A callee that is only a forwarder (a few instructions ending in `j target`) is followed to its target (batch 96: `func_08AD6A00` jumps to a three-argument partial sort, the call passed two and every case mismatched on the first gate). Exit 1 while there is one; put the verdicts in the PR.
- **Picking candidates**: hot functions (called on the routes) that are short and whose callees are
  either done or plain guest calls; the gate only checks what the routes call.
  **"Pending" means no `void func_XXXXXXXX(` definition and no registration line (`NAME(0xADDR, …`, commented ones included) in `src/`** — not "the address does not appear in `src/`": that also hides every function a decompiled caller merely calls (FINDINGS, batch 99: 463 reached functions found that way). `tools.decomp_gate probe` over `tools.family_members --write-probe-symbols` finds the reached ones. `.venv/bin/python -m tools.pool recomp/analysis/probe_TAG_*.log [--stubs]` then cuts the reached ones to the readable pool (done = defined or registered in `src/`, commented lines included; stores, VFPU and float counts; import stubs and `jalr` within five calls) — the static walk marks too much, so judge by the stub address (replay-safe lock/interrupt stubs compare, FINDINGS batch 102) and let the first fast gate decide.
- **Leaves first, bottom-up** (`.venv/bin/python -m tools.next_leaves [--ready] [--skip FILE]`): the emitted functions nothing has taken
  (no registration line, commented ones included, and no `void func_XXXXXXXX(` definition in `src/`) that call nothing; `--ready` adds the
  ones whose direct callees (`jal`, and `j` out of the function) are all taken, so a batch goes bottom-up. `jalr` / `jr`-through-a-register
  functions (virtual calls, jump tables) are left out. `--skip` takes the addresses other agents hold. 2026-11-14: 65 untaken leaves of
  4..400 instructions, 333 ready functions of 4..400.
- **Shape clusters** (`.venv/bin/python -m tools.shapes`): pending functions grouped by instruction shape
  (immediates and jump targets masked, branches kept). A cluster with a decompiled member is the cheapest
  batch: turn that member into a template (its constants in a table keyed by address, as `src/core/`
  does) and register it for the others — each still passes the gate and the sabotage on its own.
  `tools.shapes --skeleton` ignores the registers too (instruction kinds only): one function compiled into two
  register allocations is one cluster there and two in the masked view (batch 93: seven families of the 121-170 pool,
  among them the same 154-instruction parser four times and a vector fill-insert twelve times, were only found that way).
  A cluster means "same shape", not "same constants" (bounds, offsets, frame sizes and call targets are
  masked): decode each member's constants from its own instructions, compare raw words where a constant
  is the template's own (e.g. the shared empty holder of `as_class`), and let the gate prove each one.
  **`tools.family_members`** finds the members (same masked shape, not done, reached by the probe logs of
  `tools.decomp_gate probe`) and decodes each member's own constants from its words and the ELF relocations:
  `lui`/`addiu` addresses, `li`s, displacements and every `jal`/`j` target; `--list` shows the first 60 families (`--limit N` for more, `--limit 0` for all; the cut hid everything past 60 until batch 79); `--cpp WRAPPER` prints the row as
  the batch files write it, `--check REF:PATH` re-reads the rows of a batch file against the words, and a `!!` line flags a member whose
  other words differ from the template (not a table row).
  **What `--check` guarantees:** the rows of one wrapper are one family, and argument *i* of every row must equal the
  member's own decoded value at the same word position (the position most rows of that wrapper take argument *i* from),
  modulo 2^32. So a swapped, missing or extra argument, a value taken from another column, or a member whose words do
  not decode to the family's shape **fails** (exit 1). A row whose arguments are not plain hex/decimal literals (`-1`, a
  symbol, an expression) is printed as `UNPARSED`, counted, and fails unless `--allow-unparsed` — never skipped silently.
  **What it does not:** a wrapper with a single row has no sibling to say which word feeds which column, so its
  arguments are only checked as values in word order (reported as "alone in their wrapper"); a row with no arguments
  is not compared; the wrapper's body itself is not read (that is the gate's job).
  Usage in the module docstring; measured 2026-10-14 on batches 66/67/68/69 (positional check): 34, 34, 41 and 47
  numeric rows, all match.
  Template instances count as done; functions the recompiler never emitted (nothing reaches them) are
  left out. Measured 2026-10-13: 2611 pending functions in clusters of ≥ 3 share a shape with a decompiled
  one — but the routes reach few of them (61 constructors: 4 reached; 75 as_class: 4): coverage limits.

### Structured C only (user, 2026-11-10)

From batch 337 every decompiled body is structured C: `if`/`switch`/loops instead of a `goto` per branch, named locals typed
as the asm shows them (`s32`, `u16`, `float`), guest memory through the existing helpers. `G[n]` appears only at the call
boundary (reading arguments, writing results, `call_here` arguments). A register-level draft with one statement per instruction
(`tools/batch_emit.py`, Ghidra, m2c) is a reading aid, never the source. Batches may be smaller for it. About 1,100
emitter-style functions already in `src/game/unsorted/hot_batch_*.cpp` (and ~3,900 register-heavy bodies in all) are rewritten
in the typing phase; the gate then proves each rewrite.

From 2026-11-10 (user) the work is mostly **cleanup**: each PR rewrites 20-40 already-verified register-level functions as structured C, file by
file, at the same address and registration, keeping every quirk; the same gate (fast gate on the touched functions, a sabotage pinned on each,
the full gate, run by the PR verdict since 2026-11-20) proves the rewrite, and the README keeps a "structured rewrites: N of ~1,100" line instead of a new count.

Two traps of writing it by hand (each cost a mismatch in a synthetic gate, batches 337 and 339):
- **A `jal`'s delay slot runs before the callee.** `jal f; move s0, v0` stores the result of the call *before* `f`, not `f`'s result:
  a run of getters whose results are moved into registers in the delay slots gives each saved value the result of the previous
  call. Read every delay slot of a call as "before the call", and name such locals after the call order (`result_3`).
- **`v0` is compared, and a callee that never writes it returns what it was called with.** Keep `ctx.gpr[2]` current (the batch
  files' local `call()` stores each result there), set it where the asm loads `v0` itself before a call that may be void, and end the
  function with the register the asm ends with: the last call's result, a constant, or a `lui` leftover, never a local variable.

## Calling other guest functions from decompiled code

`gt::call_guest(rt, ctx, address, {args…})` (`host/guest_call.hpp`) runs a recompiled — or already
decompiled — guest function as a nested call and returns its `v0`. Rules:

- **The callee may block** (switch PSP threads): under `--decomp on` every decompiled call from the
  dispatcher runs on a **fiber** (`host/fiber.hpp`, its own native stack). `call_guest` suspends the
  fiber when its thread blocks and resumes it when that thread returns to the fiber's private return
  address (`0x100 + 8·id`). The report prints `fibers: N created, M suspensions`. Outside a fiber
  (the harness's isolated diff runs) a switch still stops the runtime with a message.
- Arguments go in `a0-a3, t0-t3`; the callee's frame goes below the caller's `sp`. The caller keeps
  its own state in C++ and gets only `v0` back.
- The harness still compares such functions. Every import goes through a gate in diff mode
  (`host/diff_harness.cpp`, the spec `docs/superpowers/specs/2026-10-13-import-record-replay-design.md`):
  - **Replay-safe imports** (`replay_safe_nids()` in `host/import_lists.hpp`, unit-tested by
    `host/tests/import_lists_test.cpp`: LwMutex, interrupts, data cache, system time, thread priorities,
    memory blocks, `sceKernelPrintf`, `sceWlanGetEtherAddr`) run in both runs. Their state is guest RAM or host
    kernel state the harness snapshots, restores and compares (`host/kernel_replay_state.hpp`).
  - **Recordable imports** (`recordable_nids()`, with the argument registers each reads: thread
    create/delete/start/wakeup/sleep/status/id, semaphore and event-flag create/signal/wait/poll,
    partition memory, sub-interrupts, `sceSasCore`, UMD, power, file open/close/seek, …) run once, in the
    original's run, and are recorded (registers, guest RAM, kernel state). The decompiled run must make
    the same calls with the same arguments, in order; it gets the recorded effect instead of a second
    execution. A different, missing or extra call is a mismatch: `import replay: …`.
  - Anything that would switch threads is refused inside a case (`host/kernel_isolation.hpp`, with a
    reason: LwMutex contention, `sleep would block`, `wakeup would preempt`, `start would preempt`, `semaphore wait would block`, `semaphore signal would wake or preempt`, `event flag wait would block`, `event flag set would wake or preempt`). The
    call then runs live, from just before the refused import.
  - The report names the reason of the first "not comparable" case and sums the cases per blocking
    import. Extend a list when an import keeps showing up there, after reading its HLE: it must never
    switch threads.
  - `GT_DECOMP_TRACE=1` logs each record and each case that continues live.
- A function the reached game states never call can't be compared, so it stays recompiled (e.g.
  `calloc`/`realloc`, `src/libc/malloc.cpp`).
- **Tail calls**: where the original ends with `j other` / `jr $t9`, end the decompiled function with
  `gt::tail_call(ctx, address, {args})` (`host/decomp_registry.hpp`), so the code shape matches the
  original and no native frame stays behind.
- **Coverage**: compared calls are spread geometrically over the run. When a branch is rare (an
  object's last release deletes it), compare every call of that function:
  `GT_DECOMP_DENSE=0xADDR … --decomp diff --decomp-cases 3000`, and prove the branch with a sabotage
  of it.
- **Re-run `tools.recomp` after adding or removing a `GT_DECOMP`**: it passes every active
  registration to psp_recomp as a boundary (patch 0014), so calls from the *same* generated unit go
  through the dispatcher and reach the decompiled version. Without that, those calls `goto` straight
  into the recompiled original and the function shows `calls 0` (FINDINGS). Only the units that
  change are rewritten.

## Functions with real parameters — `GT_FUNCTION` (stage 2 of no emulation)

Spec: `docs/superpowers/specs/2026-12-23-direct-calls-design.md`. A decompiled function is written with the parameters and the
result it has, and calls the others by name:

```cpp
#include "gt/functions/0890.hpp"  // the declarations of every function from 08900000 to 0890FFFF
#include "gt/game/typed.hpp"      // word, put, float_at, call_address, call_virtual...

GT_FUNCTION(0x08900200u, func_08900200, Word, (Game &game, u32 list, float scale)) {
    GT_FRAME(0x20u);
    func_08900300(game, word(game, list), frame.at(0u));
    return word(game, frame.at(0u));
}
```

- **`GT_FRAME(0x20u)`** (`include/gt/locals.hpp`) is the room that the original makes in the stack: in the emulated one in the checked form, an array of
  the function in the plain form. `GT_LOCAL(Type, name, offset)` gives a name to a variable in it; `frame.at(offset)` is the address of a place without
  one. `Frame frame(game, 0x20u)` stays in the emulated stack in both forms: only for a function that takes arguments from its caller's frame, whoever
  calls it, and one that hands its frame to the exception code. `tools.native_frames` says which those are.
  `tools.native_locals [--write] [FILE...]` names the places of a frame from what is read and written there and from what the called functions take, and
  counts, with the reason, the ones it leaves as `frame.at(offset)`.
- **The game's variables, texts and tables have names** (`include/gt/globals/`): `g_08D40A3C += 1u`, `g_08CDFB3C->f0`, `&g_08D77498` for the address of one,
  `text_08C9085C` for a text and `methods_08CDAE40` for a table of methods, which are addresses already. New code writes the number, `word(game, 0x08D40A3Cu)`;
  `tools.globals --write FILE...` gives it its name and type and adds the declaration. A type or a name that is better than the computed one is written in
  `config/globals.tsv`: what is there is kept. `tools.globals --check` says whether the headers are those of the table. The repo says where a text is, never
  what it says.
- **The PSP's system functions have names** (`include/gt/platform/`, one header for each area): `platform::close(game, file)`, never `call_address(game, 0x08C7A840u, …)`.
  They have the arguments and the result of Sony's function: an `s32` result is an error when it is negative, a place in a file is one `s64`. `config/platform.tsv`
  is the table (Sony's name, how it is proven, arguments); `tools.platform_names --headers` writes the headers from it, `--write FILE...` rewrites a draft that
  calls by number, and `--check` fails when a source has a number left. `platform::stub::close` is the address, for code that passes the function on.
- **What answers them is C++ too** (`host/platform/`, one source for each subject: `files.cpp`, `voices.cpp`, `threads.cpp`…): `s32 host::close(s32 file)`, declared in `answers.hpp`.
  That header and `by_number.cpp`, which takes the arguments out of the registers for the functions that are not decompiled, are written by `tools.host_names --write`.
  A new answer is a line in the table and a function here. The ones that give the turn to another thread are still in `gt_kernel.cpp` (`WAITS` in `tools/host_names.py`).
- **The game draws by name too** (`include/gt/render/`, one header for each source of its graphics library, which is in `src/render/psp_lists/`): `render::set_scissor(game, x, y, width, height)`,
  never `func_08B58978(game, …)`. `config/render.tsv` has the name of each function that the game calls, whether somebody reads its result, and how it is known: the commands that
  it writes or the numbers that it leaves (`host/tests/render_names_test.cpp` calls it and compares), or what a person read in it. `tools.render_names --write` writes the headers
  and the calls from it, and `--check` fails when something is not what the table says. Inside the library a command is `render::command(Command::Scissor…, value)`, not a word with a
  number, and the state is `render_state->scissor_x` (`include/gt/render/state.hpp`), not `word(game, 0x08D6CF40u)`.
- **And it plays its sounds by name** (`include/gt/sound/`: `voices.hpp`, `channels.hpp`, `echo.hpp`; the library is in `src/sound/`): `sound::key_on(game, voice)`. The table is `config/sound.tsv`, with
  the call to the PSP that each function makes; the same `tools.render_names` writes and checks it. The songs (ATRAC3 and MP3) are not of this library: their players call `platform::` themselves.
- **The signature comes from the asm**, not from the draft: `config/signatures.tsv` (written by `tools.signatures`: which argument
  registers the function reads before it sets them, which result registers a caller reads). Another parameter list does not link,
  another result kind does not compile. A wrong line is corrected in `config/signatures_by_hand.tsv`, with its reason, and
  `tools.signature_header` writes `include/gt/functions/` again. Run it too after adding a `GT_FUNCTION`.
- **`Void` also means "a result nobody can use"**: every caller is known and none reads it, or some path of the function never sets
  it (user, 2026-12-25). The gate does not compare `v0` there; memory and calls are compared as always.
- **One build.** Under `--decomp on` a call by name is a C++ call. In the gate (`--decomp diff`) it goes through the dispatcher, so
  each function is still compared alone with its original. A mod that hooks an address turns its direct calls off.
  `GT_DIRECT_CALLS=0` keeps every call on the dispatcher in play too: the first thing to try when something breaks only in play.
  The PSP's system functions are the same: in play `platform::close(game, file)` calls `host::close(file)`, and then does what follows every
  call: the time advances and another thread may run. A hook or a probe on one of them puts them all back.
- **A tail call** is `return other(game, ...)`; where the original gives its frame back before the jump, `frame.close()` goes first.
- **Conversion is mechanical**: `tools.direct_calls` (files `st_*.cpp`) and `tools.direct_calls_older` (the others) move a body into
  this form or say why they leave it. Both refuse a body when a call would get lost.
- **`tools.equiv` proves these functions too**; there a typed call passes all that its callee reads, by the signature table.

## Interop with guest memory — typed views (`include/gt/guest.hpp`)

Decompiled code runs next to recompiled code that keeps every game object in **guest memory** (32-bit
PSP addresses). Decided 2026-10-13 (`docs/superpowers/specs/2026-10-13-named-subsystem-race-parameter-design.md`):
a struct is declared once as a **layout**, and touched through a **view** of it:

```cpp
struct RaceParameter : gt::guest::Layout {
    GT_FIELD(gt::guest::be16, race_type, 0x04);          // evidence next to every named field
    GT_ARRAY(std::uint8_t, launch_speed, 0x61, 1, 5);
};
gt::guest::View<RaceParameter> race(rt.memory(), address);
race.race_type() = 3;   // big-endian store at address + 4
```

- Accesses go through `GuestMemory`, as the recompiled code's do: no host pointers, same on every
  platform. `be16`/`be32` fields are GT's big-endian ones; a field of a layout type is a nested view;
  `Pointer<T>` is a field holding a guest address (`*field` / `field->x` follow it).
- New decompiled code that belongs to a named subsystem uses layouts. Old offset code
  (`word(rt, x + 0x30)`) is rewritten when it moves into a subsystem, not before.

## Structs over the game's memory — `Ptr<T>` (stage 3 of no emulation)

Spec: `docs/superpowers/specs/2026-12-27-typed-memory-design.md`. The objects stay where the PSP has them; the code reads their fields:

```cpp
#include "gt/types/car_physics.hpp"
GT_FUNCTION(0x0894A600u, func_0894A600, Void, (Game &game, Ptr<Car> self)) {
    const Ptr<CarState> state = self->state;      // was: word(game, self + 8u)
    if (state->speed < 1.0f) state->f590 = 0.0f;  // was: float_at(game, state + 0x6C4u), put_float(game, state + 0x590u, ...)
```

- `Ptr<T>` is an address of four bytes and converts to and from `u32`, so typed and untyped code call each other. `p[i]` and `++p` count
  objects; **`p + n` still counts bytes**. `address_of(p->field)` is a pointer to a field, `bits(p->field)` the word that holds a float.
- In the default (checked) form a field is a reference, not a value: `auto x = p->load;` does not compile, write the type.
- **The structs are computed, not written**: `tools.types` reads the sources of the blocks listed in `config/types_by_hand.tsv` at the
  commit written there and leaves `config/types.tsv`; `tools.types_header` writes `include/gt/types/`. A name, a join or a correction goes
  in `types_by_hand.tsv` **with its evidence**. A field without evidence is called by its offset: `f590`.
- **The length of an array is a lower bound** when no loop shows it: an index may go past it.
- **Converting a block:** `tools.typed_memory FILE...` rewrites the accesses and prints each one it leaves, and why; `tools.signature_header`
  writes the pages of declarations again; `tools.same_code --base HEAD` says which functions compile to the same instructions. Those need no
  other comparison (user, 2026-12-27); every other one goes through random inputs (`tools.equiv`).
- `cmake -DGT_PLAIN_MEMORY=ON` builds the plain form, the one to play: the game's memory is at the PSP's addresses (`host/game_window.hpp`), so
  a `Ptr<T>` is a pointer of the program and a struct is a plain C++ struct there. An address without memory is a fault, not an error with a
  text. It is not for the comparisons (`--decomp diff` refuses to start): they run copies of the process, which would share that memory.
  `-DGT_POINTER_BASE=ON` as well puts the memory anywhere, for a system that does not give a program those addresses.
  A build with `-DGT_FRAME_PATTERN=ON` fills every new frame with the byte that the variable `GT_FRAME_PATTERN` has when the game starts: two runs with
  different ones that do not leave the same show a local that is read before it is written. `--memory 64` gives the game the memory that the later PSP models had; its heap takes what is free. Comparing with the original needs 32.
- **What the running game says of the classes** (`config/types_seen.txt`): a run with `GT_TYPE_NOTES=FILE --decomp diff` notes which method
  table the objects passed to each function have, and `tools.types --seen FILE...` adds the runs up. Functions that get objects of one table
  take the same class, and two classes that share a C++ helper stay apart.
- `tools.types --report` lists what to look at by hand, among it each parameter that joins two objects with no other field in common.

## Naming a subsystem — the recipe (done: RaceParameter, CarParameter)

1. **Find the evidence.** GT registers each Adhoc script class's methods (`0x08B87108`) and
   attributes (`0x08B878E8`) with their names: dump the name → handler table from the registration
   function (string address + handler per call), then decode each handler for the engine functions
   it calls. The engine accessor's offset names the field. Natives are already in
   `config/symbol_addrs.txt` (tools/adhoc_symbols.py); attribute handlers are added by hand.
2. **Write the layout** in `include/gt/game/<subsystem>.hpp`. Each named field carries its evidence
   chain (attribute/method → handler → engine function → offset). Fields without evidence keep `unk_XX`.
   Array lengths come from the gap to the next field, and the comment says so.
3. **Write the file** `src/game/<area>/<subsystem>.cpp`: one function per engine function, named after
   GT's attribute or method, written against the layout. Move the subsystem's functions out of
   `src/game/unsorted/` (their `GT_DECOMP` moves with them). In the comments of their callers, replace
   `func_X` with the new name.
4. **Name them** in `config/symbol_addrs.txt` (`RaceParameter::race_type = 0x088D62FC; // evidence`).
5. **Gate as usual:** fast gate, sabotage (a bump in the shared accessor reaches every function),
   full gate. Functions the routes never call stay written but unregistered, with that reason.

## GCC/Allegrex specifics to keep in mind

Expectations to confirm per function, not established facts about this binary:

- **`-G0`** is a fact (FACTS): globals are `lui`/`addiu` pairs, no `$gp` data.
- **EABI32 + `long32`** (FACTS: `e_flags`, `.gcc_compiled_long32`): EABI passes more arguments in
  registers than O32 (`$a0–$a3` plus `$t0–$t3`) — check m2c's assumptions against the asm.
- **Multiplication by constants can appear as shifts/adds** (seen once so far: `x * 148` in
  `func_00013DD0`, FACTS) — read such sequences back as `x * N` in C.
- **C++**: vtables live in `.rodata`; `.ctors` (334 entries) lists one static initializer per
  translation unit that has globals with constructors — evidence for **TU boundaries**.
- **VFPU** (0.18 % of instructions, concentrated in `0x300000–0x3fffff`): decompiled as portable math
  (plain C or the host's SIMD behind a helper in `include/`), never as inline VFPU. **The harness compares the VFPU
  register file** (no convention saves it; GT's graphics library passes matrices through it): a function must leave
  the registers the original leaves, through `include/gt/vfpu.hpp` (`load_column`, …), until stage 2 retypes them.
- **Statically linked SDK code** (libc, libstdc++, SGX) is identified first; much of it can be replaced
  by the host's own libc/libstdc++ instead of being decompiled — progress for it is reported
  separately.

## Optional: a matching check

`psp-gcc-1.7.1` (GCC 3.3.3 + Allegrex 2.2.2, on decomp.me and in `tools/compilers/`) reproduces some
game functions byte for byte with `-O2 -G0` (FACTS). When a decompiled function also matches with it,
say so in the commit — it is strong extra evidence. A non-match proves nothing (the real compiler
differs: different multiplication costs, for one) and never blocks a function.

## Progress is reported honestly

- Two numbers, never merged: **game code** and **SDK/library code**, each as decompiled-and-passing
  functions / total, and bytes of `.text` they cover.
- Functions that only run recompiled count as not decompiled, however well the game runs.
- Functions verified by a proof instead of a compared case are a line of their own (`verified by proof: N (complete C,
  bounded B)`), like the synthetic ones.
- Progress claims in a PR come with the report output that produced them.
