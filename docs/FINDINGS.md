# FINDINGS — gran-turismo-decomp

This is the repo's **non-obvious gotchas log**. `AGENTS.md` § *Start here* makes it mandatory reading
before debugging or touching the build, and mandatory writing whenever you discover something that cost
you time and **is not deducible from the code or the binary**.

## What goes here

An entry earns its place only if **all** of these hold:

- It cost real time to discover (a wrong path taken, a silent failure, a misleading error).
- It is **not** deducible by reading the code, the binary or the tests.
- It will bite again: it's a property of the toolchain, the binary format or the environment, not a
  one-off typo you already fixed.

Not here: verified-but-deducible facts about the binary (that's [`FACTS.md`](FACTS.md)), how the project
works (that's `AGENTS.md`), or a bug fixed in the same change (commit + regression test).

## Format

One `###` entry per finding, newest first.

```markdown
### <Short symptom, as you'd search for it>

**Symptom.** <What you actually saw.>
**Cause.** <The real mechanism, once known.>
**Fix / workaround.** <The command, flag or code change that resolves it.>
**Why it isn't obvious.** <Why the code doesn't tell you this.>

Found: <YYYY-MM-DD> · <area: extract | split | build | match | re | runtime | env>
```

---

## Findings

### Images 60/s, screen 30/s: KDE's Night Color made KWin compose every frame (and the 59.94/60.05 Hz beat)

**Symptom.** On the laptop (KWin 6.8, Renoir, power-saver) the menu ticker and passing cars stuttered with the game at
a perfect 59.9 images/s (intervals p99 17.5 ms). Screen-side times (`GT_FRAME_LOG` D rows, VK_KHR_present_wait) showed
one image every two refreshes, the other replaced unseen; in FIFO, every image held for two refreshes. Halving the GPU
work (scale ×2) changed nothing; the performance profile helped only partly, and then the losses came in bursts every
~9 s.
**Cause.** Two. (1) Night Color on: KWin went from 0.2 % to 33 % CPU with the game (10 % with it off), i.e. it
composed the fullscreen window every frame instead of scanning it out, and with power-saver clocks (GPU at 400 MHz,
CPU 1.9 GHz) that composition missed the refresh, so KWin ran at 30 Hz. Night Color off, same power-saver: 5091 of
5103 images exactly one refresh apart. (2) The guest's 59.94 Hz against the 60.05 Hz panel: every 9.2 s the present
slides across KWin's deadline and for a second or two images land late or get replaced (bursts at a 9 s period in the
per-second loss share).
**Fix / workaround.** (1) Not ours: switch Night Color off (or play in performance) — written in
`docs/PRUEBAS_PORTATIL.md`. (2) `gt::DisplayPhase` + `VblankPacer` lock guest vblanks to the screen's refreshes
(present_wait times; game 0.18 % faster on a 60.05 Hz panel, audio absorbs it, patch 0055): losses 64 → 12 per 85 s.
Present wait needs a Vulkan 1.1 instance (patch 0054): under 1.0, `vkGetPhysicalDeviceFeatures2` reports presentWait
absent on RADV.
**Why it isn't obvious.** Every client-side number (present cadence, GPU time, vblank lag) was clean; only the
screen-side times showed the loss, and a compositor setting decided it. `perf` cannot attach to kwin_wayland (it has
capabilities, so it is non-dumpable): compare its CPU in `top` with and without the game instead.

Found: 2026-10-22 · runtime

### A race never finishes loading: 10.5 MB free, a 6.6 MB block refused

**Symptom.** After the track's "Confirm" the GT logo stays on screen; the log shows
`sceKernelAllocMemoryBlock(PDI:ABLOCK, type 0, 0x006A0000) failed: … 1141 free ranges, 10500864 bytes
free, largest 196608`.
**Cause.** Our memory-block allocator bump-allocated from the bottom and never merged freed ranges.
The firmware's PSP_SMEM_High (type 1) — which GT uses for ~96 % of its blocks (PPSSPP log) — takes
from the top, keeping long-lived and transient blocks apart.
**Fix / workaround.** `host/gt_kernel.cpp`: sorted, merged free list; type 1 from the top (sharing
`next_stack_top` with thread stacks), type 0 from the bottom; a freed range touching a cursor
returns to it. The race loads and runs.
**Why it isn't obvious.** Plenty of memory was free; only the largest-piece figure tells.

Found: 2026-10-10 · runtime

### Menu text invisible: glyphs arrive by GE block transfer and are drawn as transformed sprites

**Symptom.** Boxes and icons render, every text is missing; `sceFontGetCharGlyphImage_Clip` writes
correct glyphs into GT's glyph cache.
**Cause.** Two renderer gaps (`GT_GE_LOG=<vblank>` traces a frame's GE lists): GT copies each glyph
from its cache into a 32×32 T4 texture with a GE block transfer (TRXKICK, 3,340 per frame) right
before drawing it, and the LCS executor ignored TRXKICK; and the glyph is a *transformed* sprite
(`through = 0`), which the software rasterizer skipped outright.
**Fix / workaround.** TRXKICK in `host/gt_ge_exec.cpp` (flushing deferred rasterization first);
transformed sprites project both corners and draw the rectangle (lcs-recomp patch 0013).
**Why it isn't obvious.** The atlas texture reads as all zeros when you inspect it at enqueue time —
it is filled by the list itself, one glyph at a time.

Found: 2026-10-10 · rendering

### White screen after the logo — a save GT wrote itself

**Symptom.** Every run suddenly showed a white layout instead of the title and menu, even on old
commits.
**Cause.** GT autosaves; our runs had written `PSP/SAVEDATA/UCES01245-GAMEDAT` into the game
directory, and loading that save ends on a white screen (save loading isn't right yet).
**Fix / workaround.** Saves go to `recomp/savedata`, emptied at every start (`GT_SAVEDATA_DIR` keeps
them). The faulty save is kept in `recomp/analysis/savedata_white_bug` for later.
**Why it isn't obvious.** Nothing in the code had changed; the state lived outside the repo.

Found: 2026-10-10 · runtime

### A harness case let the timer preempt the PSP thread — the game then crawled

**Symptom.** With `Module::clearStatic` decompiled, `--decomp diff` advanced 180 vblanks in 60 s
(normal: ~3,500); `--decomp-cases 0` and `--decomp on` were fine.
**Cause.** Isolated runs dispatch guest code directly, and the runtime's starvation tick still fired
inside them: it advanced the virtual clock, woke sleepers and preempted the current thread
(`timer-preempt`) — real scheduler changes the harness then "undid" only in guest RAM. Two more
holes of the same family: an LwMutex unlock inside a case could wake a waiter (host-side queue), and
a decompiled run's `call_guest` re-entered the harness's own trampolines (cases inside cases).
**Fix / workaround.** `gt::set_kernel_isolated` (`host/kernel_isolation.hpp`): while a case runs —
**both** the original and the decompiled run; isolating only the original later made
`Module.clearStatic` differ by 1,652 bytes, the tick firing inside the decompiled run's
`call_guest` — the starvation tick does nothing, LwMutex lock-with-contention / unlock-with-waiters refuse and mark the
case broken (dropped and replayed for real); nested decompiled calls run their originals; isolated
runs are also bounded to 250 ms.
**Why it isn't obvious.** Every comparison stayed green; only the game's progress showed it, and only
once a function with a long original (a module-wide clear) was sampled.

Found: 2026-10-10 · harness

### `--decomp on` stops: "the callee switched PSP threads" — disposing an object can block

**Symptom.** With the strong release decompiled, `--decomp on` stopped at
`call_guest(0x08A849CC): the callee switched PSP threads`.
**Cause.** The release calls the object's dispose function (vtable slot 2); some disposals wait in
the kernel (a semaphore, an LwMutex under contention). Recompiled code survives that by returning
to the dispatcher with everything in guest registers; a native C++ frame can't.
**Fix / workaround.** Fibers (`host/fiber.cpp`): each decompiled call from the dispatcher runs on its
own native stack; `call_guest` suspends it on a thread switch and resumes it when the thread
returns to the fiber's return address. To the menu: 3 fibers, 41 suspensions, no stop. (Until 2026-12-30: now each thread of the game has its own C++ stack, `host/platform/turns.cpp`.)
**Why it isn't obvious.** In `--decomp diff` the same function never blocked — the sampled calls
happened not to dispose anything that waits.

Found: 2026-10-10 · runtime

### The diff gate passed sabotaged smart-pointer code: all samples came from boot

**Symptom.** `holder_destroy` / `holder_reset` sabotaged (no release, wrong store) still showed
32/32 equal — with 0 "cases that changed memory" although they run 200,000 times to the menu.
**Cause.** Sampling 1 call in 64 with a 32-case budget spends the whole budget in the first ~2,000
calls, i.e. boot, where these calls were trivial (empty holders) — and a fixed stride can lock onto
one call site of a periodic loop.
**Fix / workaround.** Geometric spacing with jitter (each sample ~1.6× the previous call index):
cases now come from the whole run, both sabotages fail the gate. For rare branches,
`GT_DECOMP_DENSE=0xADDR` compares every call of one function (the weak release's delete branch
showed up once in 3,000).
**Why it isn't obvious.** The gate looked green and the case counts looked healthy; only the
"cases that changed memory" column gave it away.

Found: 2026-10-10 · harness

### Menu icons and the race HUD missing: sprites drawn before the triangles under them

**Symptom.** Single Player's mode panels empty (no helmet/car/track icons, no arrows, no OK
button), the main menu's "i" button and most of the race HUD (position, times, speed, gauges)
missing — while the frame-by-frame trace showed those sprites being drawn, with the right colours.
**Cause.** lcs-recomp's software renderer defers triangles (batched until the list ends or a
transfer) but rasterizes sprites (PRIM 6) at once, so a sprite lands *under* panels the list drew
before it. LCS rarely mixes the two; GT's UI does it everywhere.
**Fix / workaround.** Patch 0015: before a sprite, drain the HW draw queue and flush the deferred
triangles whose rows it overlaps. Costs ~3 % of speed.
**Why it isn't obvious.** Every individual draw is correct (texture, CLUT, blend); only the order is
wrong. A PPSSPP reference settled it: PPSSPPHeadless's websocket debugger never answered here, but
PPSSPPSDL under `xvfb-run`, driven with python-xlib's XTEST key presses (Space = START, Z = Cross)
and `import -window root` screenshots, gives the real frames.

Found: 2026-10-10 · renderer

### "Save data created on another system": the savedata `bind` field

**Symptom.** Loading any save GT wrote showed "Save data created on another system has been
detected…" (earlier, with another HLE state, a white screen).
**Cause.** After a secure load GT's loader (0x08A1CECC, called by `MSaveDataUtilPSP.autoLoad`)
returns 0xE unless `(param->bind & 3) == 1` — `bind` (offset 0x34 of SceUtilitySavedataParam) is
what the firmware sets to say the save belongs to this console. The HLE never wrote it.
**Fix / workaround.** `load_savedata_file` sets `bind = 1021` (as PPSSPP); the `sfoParam` is saved
next to the data (SFOPARAM.BIN) and given back on load like PARAM.SFO.
**Why it isn't obvious.** The MAC address (`sceWlanGetEtherAddr`) is read on that path and looks
like the identity check; it isn't — no import is called between the load and the refusal.

Found: 2026-10-10 · savedata

### GT's sound never reached the output: sceAudioOutput2 and GT.VOL music

**Symptom.** No audio at all (no `sceAudioOutput*` channel ever written), and the Atrac music
silent.
**Cause.** GT mixes everything (SAS) into `sceAudioOutput2OutputBlocking`, whose HLE only slept;
lcs-recomp's Atrac HLE decodes from a loose file found by header match on the disc — GT's music sits
inside GT.VOL, so no file matched and the context produced silence.
**Fix / workaround.** Output2 buffers go to `audio_output_submit` (channel 7) and `GT_AUDIO_DUMP`;
Atrac contexts without a file keep the bytes the game streams into its buffer (load +
`AddStreamData`, by file offset) and decode them frame by frame with FFmpeg's atrac3p decoder
(`host/atrac_decoder.cpp`). Menu RMS went from ~700 (effects only) to ~5,800.
**Why it isn't obvious.** Everything counted and timed correctly — samples, frames left, loops — so
the game behaved; only the output was empty.

Found: 2026-10-10 · audio

### Decompiled functions called only from their own generated unit never ran

**Symptom.** The page-heap helpers (`find_page`, `size_class`, …) showed `calls 0` in a race-path
diff although memalign and free call them about a million times.
**Cause.** psp_recomp lowers a fixed `jal`/`j`/branch whose target lies in the same generated unit to
a C++ `goto` to that label; only import stubs were sent back to the dispatcher. A decompiled function
replaces the original in the dispatcher's table, so every same-unit caller kept running the
recompiled original — in `--decomp on` too. Functions with callers in other units (most natives)
were unaffected, which hid it.
**Fix / workaround.** Patch 0014 (`codegen-extra-boundaries`) adds an optional boundaries file to
`psp_recomp --auto`; its addresses are treated like import stubs, before the same-unit label check.
`tools.recomp` writes the active `GT_DECOMP` addresses there and includes them in its input digest.
**Why it isn't obvious.** The gate stays green — it just never sees those calls; only the `calls`
column (or a sabotage that changes nothing) gives it away.

Found: 2026-10-10 · recomp

### A hot function's rare branch can pass the gate unexercised — even with every case changing memory

**Symptom.** `free` (1.1 million calls to the race) passed 28/28 with a sabotage in its page-relink
branch (taken when a full page gets its first free slot) — and all 28 cases had changed memory, so
the column above looked healthy.
**Cause.** Geometric sampling picks ~30 calls out of a million; a branch taken in a few percent of
calls is easily missed. Re-reading the asm then found a real bug the samples had missed too (the
page-release call lacked its class/page arguments).
**Fix / workaround.** Run hot functions with rare branches dense as well, with a big budget:
`GT_DECOMP_DENSE=0x08B35254 build/gt_native --max-seconds 120 --decomp diff --decomp-cases 2000`
caught the sabotage (7 of 2,000 cases). Sabotage the rare branch on purpose to prove it is covered.
**Why it isn't obvious.** Nothing in the report tells "branch exercised" from "branch never
reached"; only a targeted sabotage does.

Found: 2026-10-10 · harness

### Title screen crashes reading address 4 — no font glyphs, not a localisation problem

**Symptom.** ~10 s after the GT logo (with or without skipping the movie): `Guest memory access
outside PSP RAM/EDRAM at 0x00000004`, `dispatch=0x0898A6B4` (an `MLocalizedText` widget method).
**Cause.** The `dispatch`/`guest_pc` in the error are stale (direct calls bypass dispatch); the real
fault is in text layout: `FUN_0024ae1c` asks `FUN_0024c288(font, char)` for a glyph, gets NULL and
reads `*(short *)(glyph + 4)`. GT builds its glyph atlas at boot with `sceLibFont`, and the 2a stubs
returned no glyph metrics, so no glyphs existed. Red herrings on the way: `MLocalizedText` asserts
(`FUN_00257b7c` is an empty release-build assert), `rtext.rt2` loading (fine), memory exhaustion (no
`sceKernelAllocMemoryBlock` failed).
**Fix / workaround.** Real `sceLibFont` from the user's PGF fonts (`host/pgf.cpp`, `host/platform/fonts.cpp`).
**Why it isn't obvious.** The crash report names the wrong function; the NULL comes from a lookup
three calls down.

Found: 2026-10-10 · runtime

### Intro movie: FFmpeg can't open GT's movies from GT.VOL — the bytes there are scrambled

**Symptom.** `sceMpegAvcDecode` fails forever after the GT logo; `GT_MPEG_LOG=1` shows no source.
**Cause.** The LCS-derived sceMpeg decodes from a loose `.PMF` file matched by size. GT keeps its
movies inside GT.VOL, and the 2 KiB `sceIoRead` that loads the PSMF header returns scrambled bytes
(`38 4D 7B 81…`, not `PSMF`): the game descrambles them in guest memory before `scePsmfVerifyPsmf`.
Also, LCS never released ring-buffer packets, so the game stopped feeding the ring after 1,024.
**Fix / workaround.** Decode from what the game puts in the sceMpeg ring buffer: every packet the
ring callback writes is copied to a host queue (`host/movie_decoder.cpp`), demuxed (MPEG-PS,
`host/ps_demux.cpp`) and decoded with FFmpeg's H.264; packets are freed in the ring as they are used.
**Why it isn't obvious.** The header read looks like any other 2 KiB read, and `scePsmfVerifyPsmf`
then succeeds on the same buffer.

Found: 2026-10-10 · runtime

### Render thread spins forever on `sceDisplayWaitVblankStartCB`, no frame ever set

**Symptom.** Only one `sceGeListEnQueue`, then thread `PDI:00000005` calls
`sceDisplayWaitVblankStartCB` every frame and never reaches `sceDisplaySetFrameBuf`; no image.
**Cause.** `FUN_00355a24` (runtime `0x08B59A24`) waits until a frame counter (`0x08D6CE20`) has advanced
N frames. Only GT's VBlank sub-interrupt handler (`sceKernelRegisterSubIntrHandler(30, 0, 0x08B5A330,
0x08D6CE00)`) increments it. The LCS-derived kernel dispatched only sub-handler 15 (the one LCS uses).
**Fix / workaround.** Dispatch every enabled sub-handler of interrupt 30 in sub-number order, chained on
return (`next_vblank_sub_interrupt` in `host/gt_kernel.cpp`). The game then shows its boot screens.
**Why it isn't obvious.** Nothing fails: the thread is alive and waits politely; the trace only shows
"too many vblank waits". Found by Ghidra refs to the `sceDisplaySetFrameBuf` stub back to the loop.

Found: 2026-10-10 · runtime

### Boot crash on a NULL global: a zero-max semaphore was rejected

**Symptom.** `gt_native` died after ~82k import calls loading `0+8` at guest pc `0x08ADB53C`.
**Cause.** The global read there (bss `0x08D40648`) has one writer, an init step chained with `&&`
after GT's SGX sound init (`FUN_002e6d38`). That init creates `sgx-psp-freq-free-sema` with initial 0
and **maximum 0**; the LCS-derived kernel rejected `maximum <= 0`, PPSSPP returns a UID. The SGX init
failed, the chain stopped, the global stayed NULL.
**Fix / workaround.** Accept `maximum == 0` (reject only negative). Found by `GT_PROBE` entry probes +
Ghidra references (`tools/ghidra_scripts/RefsTo.java`) + comparing the SGX init calls with PPSSPP's.
**Why it isn't obvious.** The crash is far from the cause, in a different subsystem.

Found: 2026-10-10 · runtime

### GT's memset writes one byte past the buffer (and that is the behaviour to keep)

**Symptom.** The harness flagged `memset(dst, 0, 9)`: the original also wrote `dst + 9`.
**Cause.** For `count >= 9` the SDK memset stores its tail with `swl value, 0(dst + count)` instead of
`dst + count - 1`; little-endian `swl` covers up to and including `dst + count`.
**Fix / workaround.** `src/libc/memset.cpp` reproduces it (faithful first). Not a harness bug.
**Why it isn't obvious.** It looks like a textbook memset.

Found: 2026-10-10 · decomp

### Entry probes / overrides can be bypassed by direct cross-unit calls

**Symptom.** A `GT_PROBE` on the crashing function counted 0 entries although the crash happened
inside it.
**Cause.** Not fully investigated: generated code calling into another unit can use a direct chained
call that does not go through the dispatcher, so a `register_function` override is not consulted.
**Fix / workaround.** Probes and `--decomp diff` may see fewer calls than really happen (fine for
diff); `--decomp on` may not use the decompiled version on every call — check before relying on it.
**Why it isn't obvious.** The runtime documents that overrides disable chaining into their unit.

Found: 2026-10-10 · runtime

### The differential gate passed a sabotaged memset

**Symptom.** `memset` writing one byte too few: `compared 16, equal 16, mismatched 0`.
**Cause.** Every compared call filled memory that was already zero (boot-time memsets of freshly
allocated, zeroed blocks), so the missing write was invisible. The harness itself works: a sabotaged
return value gives 16/16 mismatches and exit code 2.
**Fix / workaround.** The report now counts `cases that changed memory`; compared cases are spread
over the run (first 4 calls, then 1 in 64). Rule in decomp-workflow.md: a memory-writing function
needs at least one such case before it counts as proven.
**Why it isn't obvious.** "16 equal" reads like strong evidence.

Found: 2026-10-10 · decomp

### PPSSPP's HLE log is not a complete call trace

**Symptom.** trace_compare reported divergences that were not real: calls missing on PPSSPP's side,
names that didn't match, calls the game never makes.
**Cause.** PPSSPP (1.20.4) (a) logs some calls only in some states (e.g. `sceKernelCheckCallback`),
(b) prints symbolic returns (`ILLEGAL_PRIORITY=sceKernel...`), (c) names some stubs with a suffix its
call lines omit (`Importing scePowerSetClockFrequency350` vs `scePowerSetClockFrequency(...)`), and
(d) logs internal pseudo-calls (`__KernelReturnFromMipsCall`).
**Fix / workaround.** `tools/trace_compare.py`: ordered match with bounded gaps (reorderings still fail),
symbolic returns accepted, numeric suffixes normalised, only functions the game imports counted.
**Why it isn't obvious.** The log looks like a call-by-call trace.

Found: 2026-10-09 · runtime

### A GT thread polls the pad 171 million times in 30 s

**Symptom.** 30 s run produced a 3.3 GB trace dominated by `sceCtrlReadBufferPositive` wrapped in
`sceKernelCpuSuspendIntr`/`ResumeIntr`.
**Cause.** The LCS HLE returns pad samples immediately; on hardware a second read in the same vblank
period blocks until the next sample. With a cooperative scheduler the poller starved every thread.
**Fix / workaround.** `host/gt_kernel.cpp`: a repeated read in the same sample period delays to the
next sample (+1 us, so vblank waiters resume first). The period must be the kernel's `kVblankPeriodUs`
(16,683 us, 59.94 Hz): with 1/60 s (16,667 us) samples arrived *before* each vblank and the pad thread
overtook the vblank waiters. `--trace-limit` (default 200k lines) caps trace size.
**Why it isn't obvious.** LCS never hits it; nothing crashes, the run just makes no progress.

Found: 2026-10-09 · runtime

### Generated GT units don't compile: `local_pc` / `entry_id` undeclared, VFPU register `188`

**Symptom.** clang on lcs-recomp's generated units: `use of undeclared identifier 'local_pc'` /
`'entry_id'`, and `static_assert(ScalarRegister < 144u)` failing with `188` and `255`.
**Cause.** (1) Units whose entries span more than 8,192 slots get the *sparse* dispatcher, which
declared neither variable and switched on the stale `ctx.pc`, while `jr` lowering writes both — LCS's
units all fit the dense path, GT's don't. (2) `mtv`/`mfv` take their register from imm8; GT has 3
instructions naming 188/255, which are no VFPU register (0–127 data, 128–143 control).
**Fix / workaround.** `tools/patches/lcs-recomp/0001` (sparse path declares both and dispatches on
`local_pc`), `0002` (out-of-range `mtv`/`mfv` emit `rt.unsupported`, like CFC1/CTC1). All 40 units
then pass `-fsyntax-only`.
**Why it isn't obvious.** The same framework builds LCS fine; the failures depend on how GT's code is
laid out.

Found: 2026-10-09 · build

### PSPRecomp's generic `psp_recomp --auto` hangs eating memory on GT

**Symptom.** No output files after 10 min, RSS climbing to the 6 GB cap; smaller unit spans don't help.
**Cause.** `tools/codegen_main.cpp`: on a `jal` whose target is an import stub, the emitter writes
`return;` and then `continue`s the per-instruction `while` **without advancing `pc`** — the same
instruction is emitted forever. Only the generic path has it; the VCS profile uses its own codegen.
**Fix / workaround.** Use lcs-recomp's framework (`break` there, plus `valid_units`). Diagnose such hangs
with `gdb -batch -ex run -ex bt` started under the cgroup (attaching with `gdb -p` is blocked here:
`ptrace_scope = 1`).
**Why it isn't obvious.** The analyzer on the same input finishes in 0.7 s; the hypothesis "big units +
libstdc++ `std::regex`" looked plausible and was wrong.

Found: 2026-10-09 · re

### Ghidra headless prints hundreds of "Error creating LSDA" lines

**Symptom.** Importing `EBOOT.elf` logs ~389 `ERROR Error creating LSDA @ 00000000 Unable to read bytes
at ram:1427bdff` with stack traces from `GccExceptionAnalyzer`; the import still reports success.
**Cause.** Not investigated in depth: the GCC exception analyzer follows LSDA pointers from `.eh_frame`
FDEs that resolve outside memory (likely an encoding/relocation the analyzer mis-reads on this PRX).
**Fix / workaround.** Ignore for now; it does not stop analysis (23,208 functions found). If exception
tables ever matter, disable "GCC Exception Handlers" in analysis options and parse `.gcc_except_table`
separately.
**Why it isn't obvious.** ERROR + stack traces look fatal and drown the useful output; grep for
`PROBE`/`REPORT` lines.

Found: 2026-10-09 · re

### REA refuses the PSP ELF: "unsupported ELF architecture"

**Symptom.** `rea analyze extracted/EBOOT.elf --provider ghidra` (and `open_binary` over MCP) fails in
~7 ms with `target_unavailable` / "unsupported ELF architecture", although `rea doctor --provider
ghidra` reports Ghidra 12.1.3 available. Patching `e_type` from `0xFFA0` to `EXEC` changes nothing.
**Cause.** REA 6.2.0 admits ELF only for `e_machine` 3/62/40/183 (x86, x86_64, ARM, ARM64) —
`dist/domain/binaryTarget.js`, `elfArchitecture()`. MIPS (8) is rejected before any provider runs.
**Fix / workaround.** Use the same engine directly: Ghidra 12.1.3 + ghidra-allegrex via
`analyzeHeadless` or the GUI (see reverse-engineering.md). REA stays useful for non-native artifacts
only. Re-check on each REA release (`grep -n -A12 "elfArchitecture = " …/binaryTarget.js`).
**Why it isn't obvious.** The error mentions architecture, not machine type; doctor says healthy; the
provider (Ghidra) supports MIPS fine.

Found: 2026-10-09 · re

### A test still fails after reverting a deliberate break

**Symptom.** Broke a test constant with `sed`, saw it fail, reverted it with `sed` — and the test kept
failing with the *old* value in the assertion message.
**Cause.** pytest caches assertion-rewritten bytecode in `__pycache__` keyed by source mtime and size;
a revert within the same second that keeps the size identical reuses the stale `.pyc`.
**Fix / workaround.** After a break-and-revert, `find tools -name __pycache__ -exec rm -rf {} +`
before rerunning (or touch the file a second later).
**Why it isn't obvious.** The file on disk is correct; `-p no:cacheprovider` does not help (that is a
different cache).

Found: 2026-10-09 · tests

### PSPRecomp seems to implement none of GT's imports (it implements 151)

**Symptom.** Searching PSPRecomp's sources for GT's 329 NIDs as 8-hex-digit literals found 0.
**Cause.** NIDs are written with an unsigned suffix (`0x42778A9Fu`), so a regex ending in `\b` after
the digits never matches.
**Fix / workaround.** Match `0[xX]([0-9A-Fa-f]{8})(?![0-9A-Fa-f])`, or better, parse the
`register_hle("<lib>", 0x…u, …)` calls (lib + NID pairs).
**Why it isn't obvious.** Zero coverage is a plausible answer for a project built for another game.

Found: 2026-10-09 · re

### "After `jr $ra`" is not where a function ends

**Symptom.** A function cut at its first `jr $ra` + delay slot had branches pointing past its end;
the "next function" was a two-instruction `return 0` tail.
**Cause.** GCC places early-return tails after the main epilogue (e.g. `func_00013DD0`'s `return 0` at
`0x13e1c`).
**Fix / workaround.** Extend a function to cover every branch target that falls after its first
`jr $ra`; use relocations and call targets (`jal`) for real starts.
**Why it isn't obvious.** For most small leaves the heuristic happens to be right.

Found: 2026-10-09 · re

### decomp.me's `psp-gcc-1.7.1` has no assembler or linker

**Symptom.** `psp/bin/as`, `ld`, `ar`, `g++` in the 1.7.1 tarball are 0-byte files; only `gcc`/`cc1`
work, so `gcc -c` fails.
**Cause.** decomp.me assembles with its own assembler; the tarball only ships what it needs.
**Fix / workaround.** `gcc -S`, then assemble with `psp-as` from the **1.3.1** tarball
(`GNU assembler 2.14+allegrex-vfpu-2.2.1-psp-1.3.1`): `psp-as -EL -G0 x.s -o x.o`.
**Why it isn't obvious.** The files exist and are executable.

Found: 2026-10-09 · build

### decomp.me compiler ids don't say which GCC they are

**Symptom.** `psp-gcc-1.3.1` / `psp-gcc-1.7.1` look like tool versions, not compiler versions.
**Cause.** They are Sony SDK `psp-gcc` release numbers; the GCC inside is 3.3.3 in both.
**Fix / workaround.** `strings <cc1> | grep allegrex`, or compile with `-S` and read `.ident`.
**Why it isn't obvious.** GT's `.comment` uses the same `psp-X.Y.Z` scheme (1.14.0, 1.15.3, 2.8.2), which
invites comparing release numbers instead of GCC versions.

Found: 2026-10-09 · build

### REA has no native engine although Ghidra is installed

**Symptom.** `binary_session` lists the Ghidra provider as `not_configured`: "Set GHIDRA_INSTALL_DIR to an
extracted Ghidra 12.1.x release directory." `open_binary` on the ELF would have no deep provider.
**Cause.** The user-scope REA registration (`npx -y rea-agents@latest mcp`) has an empty `env`; REA does
not discover `/opt/ghidra` on its own.
**Fix / workaround.** This repo's `.mcp.json` registers `rea` with `GHIDRA_INSTALL_DIR` (default
`/opt/ghidra`). Claude Code asks once to approve the project server; restart the session afterwards.
Allegrex/PRX support additionally needs the ghidra-allegrex extension — see
[toolchain](agents/toolchain.md#ghidra--ghidra-allegrex).
**Why it isn't obvious.** `ghidra` is on `PATH` and REA reports "Connected"; only the provider detail
says the engine is missing.

Found: 2026-10-09 · env

### readelf calls the Allegrex flags "gs464"

**Symptom.** `readelf -h` prints `Flags: 0x10a23001, noreorder, gs464, eabi32, mips2`.
**Cause.** Binutils maps machine value `0x00a20000` to Loongson GS464; on PSP that value is Allegrex.
**Fix / workaround.** Ignore the name. decomp.me's PSP assembler even passes `-march=gs464`.
**Why it isn't obvious.** It looks like a wrong-architecture binary.

Found: 2026-10-09 · re

### `.eh_frame` looks like a function-boundary oracle but covers 4.4 % of `.text`

**Symptom.** 774 FDEs for a binary with ~28k `jr $ra`.
**Cause.** Most of the code was compiled without exceptions; FDEs exist only for the parts built with
them (starting at `0x356960`, likely libraries / some C++ units).
**Fix / workaround.** Use splat's own function detection plus `jr $ra`/relocation evidence; treat FDEs
as exact boundaries only where they exist.
**Why it isn't obvious.** C++ binaries with `.gcc_except_table` usually have FDEs for most functions.

Found: 2026-10-09 · split

### `.comment` lists three compilers and you can't tell which built the game code from it

**Symptom.** `GCC 4.0.4 psp-2.8.2`, `GCC 3.3.6 psp-1.15.3.internal`, `GCC 3.3.6 psp-1.14.0`, once each.
**Cause.** The linker merges `.comment` (SHF_MERGE|SHF_STRINGS) and deduplicates identical strings, so
the per-object attribution is gone.
**Fix / workaround.** Attribute by test-compiling small game functions against candidate compilers —
done on 2026-10-09, see [toolchain](agents/toolchain.md#compiler--searched-not-found).
**Why it isn't obvious.** One string per compiler reads like "one object each".

Found: 2026-10-09 · build

### `BOOT.BIN` is a zero-filled decoy

**Symptom.** `PSP_GAME/SYSDIR/BOOT.BIN` has the exact size of the decrypted ELF (7,057,972 B) but every
byte is `0x00`.
**Cause.** Publishers blank the unencrypted boot image on retail discs.
**Fix / workaround.** Decrypt `EBOOT.BIN` with pspdecrypt instead.
**Why it isn't obvious.** On some PSP discs `BOOT.BIN` is the plain executable; the size match makes it
look valid.

Found: 2026-10-09 · extract

### `isoinfo -x` writes empty files for this ISO

**Symptom.** `isoinfo -i <iso> -x '/PSP_GAME/SYSDIR/EBOOT.BIN;1'` exits 0 and writes 0 bytes.
**Cause.** Not investigated (path/version-suffix handling).
**Fix / workaround.** Use `7z x` (see [FACTS](FACTS.md#commands-that-work-here)).
**Why it isn't obvious.** Exit code 0, no error message.

Found: 2026-10-09 · extract

### Import stubs look like empty functions

**Symptom.** Registering every `jr $ra; nop` function as `empty_function` gave mismatches (RAM,
kernel state) in 9 of them, all at `0x08C7A7F8`–`0x08C7B240`.
**Cause.** That range is `.sceStub.text`: the import stubs are `jr $ra; nop` in the file and the
loader patches them into syscalls. In the ELF they look empty, but at runtime they are not.
**Fix / workaround.** Templates found by scanning code shapes skip `.sceStub.text`.
**Why it isn't obvious.** Several of the stubs compared *equal* (calls with no visible effect), so
the stubs that passed would have been registered as empty functions too.

Found: 2026-10-10 · src/core

### A registration without a comma was invisible to progress and boundaries

**Symptom.** `tools.progress` counted 892 of 943 registrations; `decomp_boundaries.txt` had 896.
**Cause.** The registration regex required a `,` after the address. One-argument templates
(`GT_DECOMP_EMPTY(0x…u);`, `GT_DECOMP_ZERO`) end in `)`.
**Fix / workaround.** The regex accepts `,` or `)`. Re-run `tools.recomp` after the fix.
**Why it isn't obvious.** Without a boundary, a function is still compared when it is called from
another unit, so the diff run looked complete.

Found: 2026-10-10 · tools

### A local constant can silently shadow one from `value.hpp`

**Symptom.** None. The build was clean and the diff stayed green, but an existing native
(line ~742 of `game_natives.cpp`) began calling virtual slot 15 instead of 12.
**Cause.** A new `constexpr kToBoolSlot = 15` in the file's anonymous namespace shadowed
`gt::adhoc::kToBoolSlot = 12` from `value.hpp`. Slot 15 is `toInt`, not `toBool`. The function's
cases happened to return the same value either way.
**Fix / workaround.** Before declaring a constant, grep `src/` and `value.hpp` for the name *and* the
value (reuse first). The slots are `kToBoolSlot` 12, `kToIntSlot` 15, `kToStringSlot` 3, and so on.
**Why it isn't obvious.** C++ allows the shadowing with no warning, and a green gate does not prove
the right slot is called when both slots give the same answer.

Found: 2026-10-10 · src/game/adhoc

### A template name with a digit was invisible

**Symptom.** `GT_DECOMP_RETURN_ARG0(...)` registrations were not counted by `tools.progress`, were
missing from `decomp_boundaries.txt`, and were not filtered by the candidate scripts. All 30
candidates stayed registered, including the ones never compared.
**Cause.** Every registration regex used `GT_DECOMP(_[A-Z_]+)?`, which excludes digits.
**Fix / workaround.** The progress regex accepts `[A-Z0-9_]`, with a test. The macros were renamed to
`GT_DECOMP_RETURN_FIRST_ARG` / `_SECOND_ARG`.
**Why it isn't obvious.** The build compiles and the diff stays green: registration works through the
C macro, and only the tools that read the source with a regex miss it.

Found: 2026-10-11 · tools

### A diff run that stopped early still exited 0

**Symptom.** Every `--decomp diff` run after PR #50 printed
`Runtime stopped: call_guest(0x0893244C): no function at 0x0893244C or no return` and exited **0**.
Every function compared before the stop showed `mismatched 0`, so the gate looked green. The race
route stopped at car selection and never reached the race.
**Cause.** A typo in a decompiled native's callee (`kCarSpecDestroy` 0x0893244C instead of
0x08932448, the `jal 0x12e448` target). `call_guest` stops the runtime when the target isn't a
function, and `gt_native` returned only the harness's status.
**Fix / workaround.** The address is fixed. `gt_native` now exits **3** when the runtime stops for
anything other than the wall-clock bound or "All PSP threads completed"; a mismatch (2) still wins.
After every diff run, check the exit code and the `Runtime stopped:` line, not only the
`mismatched` counts.
**Why it isn't obvious.** The comparisons made before the stop are all real and equal, and nothing
says the run covered far less than usual. The only hint is that functions later in the route show
`calls 0`, which looks like flaky coverage.

Found: 2026-10-11 · host/main.cpp, src/game/adhoc

### The whole game ran at half speed (two vblank waiters, paced per call)

**Symptom.** In `gt_play` the game, its music and its effects were slow. `GT_PERF_LOG=1` showed
~60 `sceDisplayWaitVblankStart` calls per second, but guest time advancing at **0.50×** real time and
the audio mix arriving at ~22,050 frames/s instead of 44,100.
**Cause.** Two GT threads wait for every vblank. The host slept one real vblank period (16.7 ms) on
each **call**, so each guest vblank cost two real periods. `gt_native` had the same pacing; frame dumps
looked normal because they count presented images, not time.
**Fix / workaround.** `throttle_vblank_to_real_time` now ties guest time to the wall clock. The vblank
a caller waits for is due at `anchor + (its guest time − anchor's guest time)`. The anchor resets
after a stall longer than 6 vblanks. Result: guest time 1.00× and audio 44.1 kHz. `GT_PAD`'s vblank
counts are calls, so 120 is about 1 s now, and the pad routes reach the same states in half the wall
time.
**Why it isn't obvious.** Every per-call counter looked right: 60 vblanks/s, no skips, 85 % idle.
Only guest time per wall second showed it.

Found: 2026-10-11 · host/gt_kernel.cpp

### Idle rasterizer threads burned half the CPU

**Symptom.** `gt_play` used about 4.4 cores. On a power-limited laptop (Ryzen 7 5850U) it ran slower
than the work required.
**Cause.** lcs-recomp's software-rasterizer row workers spin 262,144 `pause`s before they park. GT
submits many small parallel jobs, so the 7 workers almost never parked. gprofng put about 60 % of all
CPU time in the worker loop itself.
**Fix / workaround.** Patch 0017 makes the spin configurable (`PSPRECOMP_RASTER_SPINS`), and
`host/main.cpp` defaults it to 2,048. Over 120 s of the race route, CPU went from 528 s to about
240 s with the same GE wait. On 4 cores / 8 threads, vblank skips went from 8.0/s to 3.5/s. The same
patch makes the window show 60 fps instead of a fixed 30 (`Timing.FrameRate`).
**Why it isn't obvious.** The time shows up as "work" in `top`, not as idle or waiting. A big desktop
CPU hides it completely, because spare cores absorb the spinning.

Found: 2026-10-11 · tools/patches/lcs-recomp

### `tools/setup.sh` refused its own patched tree

**Symptom.** A second `tools/setup.sh` run failed with
`patch does not apply: …/0002-codegen-trap-nonexistent-vfpu-register.patch`.
**Cause.** Each patch was tested alone with `git apply --reverse --check`. Once a later patch touches
the same lines, the reverse check of the earlier one fails.
**Fix / workaround.** The series is applied as a whole onto a clean checkout of the pinned tree. The
series hash is kept in `tools/src/lcs-recomp/.gt-patches`, and a run whose hash matches skips the step.

Found: 2026-10-11 · tools/setup.sh

### On a modest CPU the menus and sound still slowed down: vblank catch-up vs. a frame-locked game

**Symptom.** After the real-time pacing fix, a Ryzen 7 5850U laptop in "balanced" mode showed ~40 fps,
but the menus and the sound still ran slow. In "performance" mode they did not. On 2 cores / 4 threads
(`taskset`), `GT_PERF_LOG` showed 106 vblank waits/s instead of 120, audio at 36.7 kHz, 16 skipped
vblanks/s, and the guest blocked on the GE ~58 % of the time.
**Cause.** When the host fell one vblank behind, the pacing skipped vblanks to keep guest time on the
clock. GT advances its menus, its animation and its SAS mix per processed frame, so every skipped vblank
is game time that never runs, and it shows as slowness even though `guest time` reads 1.00×. The
lateness itself came from the software rasterizer: `sceGeListEnQueue` waits for the previous list.
Skipping every screen draw cut the CPU time from ~400 s to 45 s over a 120 s route.
**Fix / workaround.** A lag of up to 4 vblanks is caught up by not sleeping instead of by skipping. In
`gt_play` a frameskip (`GT_FRAMESKIP`, patch 0018) stops rasterizing draws into the two screen
framebuffers while the host is more than 1 ms late, for at most 4 waits in a row. Render-to-texture
draws are kept and vertices still advance the list state. The window keeps the last complete image.
On 2 cores this gives 121.8 waits/s, 44.0 kHz audio and 0.08 skipped vblanks/s.
**Why it isn't obvious.** `guest time 1.00x` looks like full speed. The number that matters for GT is
the vblank waits per second, about 120.

Found: 2026-10-11 · host/gt_kernel.cpp, tools/patches/lcs-recomp

### The diff gate is slow because of the harness, not the game

**Symptom.** Each `--decomp diff` route took its whole wall time (race 600 s), and `LCS_UNCAPPED=1`
(no real-time pacing) barely helped.
**Cause.** With every decompiled function installed, the harness snapshots and restores 32 MiB of RAM
several times per compared case, about 25,000 cases on the race route. The game then runs at ~0.7×
real time on average, so there is no pacing left for `LCS_UNCAPPED` to remove.
**Fix / workaround.** `GT_DECOMP_ONLY=0xADDR,...` installs only the listed functions. With one batch
installed the game runs at 1.0× capped and 1.4× uncapped. A 200 s uncapped race compares the same
batch functions with the same case count as the full 600 s run. Iterate on a batch with that, and run
the full gate once before the PR (`docs/agents/decomp-workflow.md` § Working in batches).
**Why it isn't obvious.** Each case looks cheap. The cost only shows as the guest-time factor in
`GT_PERF_LOG`, which never reaches 1.0× in a full diff run.

Found: 2026-10-12 · host/diff_harness.cpp

**Update 2026-10-14 — fixed.** With ~4,900 functions installed the full gate had become far worse than 0.7×:
the menu routes advanced 1–5 vblanks a second (120 at real time), so in 150–300 s dealer, garage, buy and
options never left the title screen and compared only boot functions — the full gate was no regression check
for the menus. The harness now write-protects guest RAM for each case (`host/dirty_pages.hpp`): the first
write to a page faults, the handler saves the page and lets the write through, and the case copies, restores
and compares only the pages either run wrote (`gt::first_page_difference`, same message as the whole-RAM
compare). The buy route in diff mode with every function: 1–5 → ~120 vblanks/s, 1,258 → 2,933 functions
compared in 90 s, 0 mismatched. Checks that it still sees what it must: the batch-63 sabotage (23/23
registered functions detected), a decompiled run that skips a store the original makes ("RAM at 0x09FCFBD8 …
4 bytes differ") and one that writes a page the original doesn't touch ("RAM at 0x08000F80").
A first version also saved every page before each import a case runs (an HLE writing guest RAM through a
system call would get EFAULT on a protected page instead of a fault); nearly every case calls a timer or
lock import, so that copied 32 MiB per case again and gained nothing. The imports allowed in a case write
through `GuestMemory`, so they fault like any store; `host/main.cpp` says so next to the lists.
The first full gate at real time compared 4,364 of 4,882 functions (2,474 before) and found a bug the old
gate never reached: `func_08A15D54` (dealer and options menus) called `func_08A15800` without the `a3 = 0` its
delay slot sets, and that callee reads `a3 & 0xFF` — fixed in the same change.

### A callee that leaves v0 alone returns the caller's v0

**Symptom.** A decompiled function mismatches only in v0. The original returns a value its own code
never computes: -1 in `func_0892FBE0`, `index << 6` in `func_08AD1A3C`, `this` in `func_08A77FF8`.
**Cause.** Some callees are void and never write v0, so the original returns whatever v0 held when
it made the call. That is often a temporary the compiler left there, such as a constant loaded for a
store or an address computation. `call_guest` starts the callee from the decompiled caller's context,
so the callee inherits a different v0.
**Fix / workaround.** Before the call, set `ctx.gpr[2]` to the value the original has in v0 at that
point, read from the generated code, and comment why. Then use the call's result as the return value.
The same applies to v1 and to a tail call's target.
**Why it isn't obvious.** The C++ looks complete. The leftover value only shows up in the
register-level diff, and only on the paths where the callee skips writing v0.

Found: 2026-10-12 · src/game/unsorted/hot_leaves.cpp

### A string property's local must start as the empty string

**Symptom.** Decompiled readers of string properties fault inside the visitor (`Guest memory access
outside PSP RAM/EDRAM` at 0xFFFFFFFF or a small address), on every case.
**Cause.** Property readers hand the visitor a stack descriptor `{vtable, empty name, -1, &value}`. For an
int or float the value slot can start uninitialised, because the visitor only stores into it. For a string
(vtable 0x08CCD9D8) the visitor *assigns* to it, which releases the old representation first, so the slot
must hold the empty string (0x08D74FDC) beforehand. The original sets it up before the call.
**Fix / workaround.** Read string properties with `visit_string`, which initialises the slot. Don't use
`read_property` for strings.
**Why it isn't obvious.** All property reads share one descriptor layout. The generic helper works for
every numeric type, and the extra store before the call looks like a register-allocation leftover.

Found: 2026-10-12 · src/game/unsorted/hot_leaves.cpp

### An XOR sabotage cancels in a function that calls another sabotaged one

**Symptom.** The batch sabotage reported one function undetected (`func_08A635E0`, 11 cases, all equal)
although its decompiled body is plain C++ like the rest.
**Cause.** The sabotage flipped s0 with `ctx.gpr[16] ^= 1u` at the entry of every function of the batch.
`func_08A635E0` is a thin wrapper that calls `func_08A63714` directly as C++, and that function was in the
same batch, so s0 was flipped twice and came back unchanged.
**Fix / workaround.** Bump instead of flip (`ctx.gpr[16] += 1u`): nested sabotaged calls add up and never
cancel. With that, `func_08A635E0` mismatched in 11/11 cases.
**Why it isn't obvious.** Each sabotage looks independent. The cancellation needs one function of the
batch to run another one's sabotaged body, as a thin wrapper does.

Found: 2026-10-12 · src/game/unsorted/hot_leaves.cpp

### A callee can read a stale stack slot that holds the original caller's saved s-register

**Symptom.** `func_0894D484` (place car i on the grid) mismatched in every case on one byte of the car's
state: the original wrote `FC` there in every case, the decompiled version a different byte each time.
This held even after fixing a real bug, a leftover `a1` from `func_0894CF40`.
**Cause (inferred, not traced).** The original keeps its `pos` argument (a stack address `0x09FCxxxx`)
in s1. The deep callee chain `func_08941510` → `func_0894106C` → `func_0893C3E4` copies locals that are
never written on the path taken. Those locals still hold whatever earlier frames saved there, which in
the original includes that s1. The decompiled caller keeps `pos` in C++, so the saved s1 at that stack
address is the harness caller's value, and it differs from run to run.
**Fix / workaround.** None that stays readable: we would have to reproduce the original's register
allocation. The function was dropped from batch 53 and added to the candidate skip list.
**Why it isn't obvious.** The decompiled function's own logic is correct. The divergence comes from
uninitialised stack two calls down. "Dead stack is ignored" holds for comparison only: a callee can
still read it and turn it into live memory.
**Seen again (2026-12-27).** It is compared only where its caller is not installed (`GT_DECOMP_ONLY` with the car physics: every
case differs in that one byte, `FC` against `3F` or `D0`: the high halves of a stack pointer and of other pointers). It was the
same before the car physics read its objects by field, so it says nothing about that change.

Found: 2026-10-12 · src/game/unsorted/hot_leaves.cpp

### What the Vulkan GE backend draws wrong on GT (phase 1 measurement)

**Symptom.** With `NativeGE=true` the GPU gate
(`tools/gpu_gate.sh`, ×1, pixel equality against the software rasterizer in the same run) passes only
61/841 race frames, 47/607 dealer frames and 62/637 garage frames.
**Cause.** Four distinct problems, read from the worst frames' difference images and `GT_GPU_STATS`:
1. **The 3D scene is not drawn.** In the race the track, sky and cars are black and only the HUD shows;
   in the dealer the car model is missing. The 2D/through-mode draws work.
2. **CPU-updated textures are stale.** Dealer text comes out as wrong glyphs ("1 1 1…"): GT rewrites
   its font atlas in RAM between frames and the backend keeps the old upload.
3. **Screens composed through a render target are black.** The whole garage page is black on the GPU.
   The backend never writes its pixels back to guest memory (spec § write-back).
4. **Three blend states are unsupported** and draw opaque. GT only uses the add equation. `src 2·α /
   dst 1−2·α` (factors 6/7) is ~40 M draws in a 600 s race, mainly HUD and effects; it makes the
   unlit digital-speed segments show. `fix 0x808080 / fix 0xFFFFFF` and `fix 0xFFFFFF / 1−α` are rare.
**Fix / workaround.** Phase 2 (3D geometry, texture invalidation, blending) and phase 3 (write-back) of
`docs/superpowers/specs/2026-10-12-gpu-ge-backend-design.md`. Until then `gt_play` keeps the software
rasterizer (`NativeGE=false`).
**Why it isn't obvious.** The backend renders LCS fine, and GT's menus look right at a glance. Only the
paired comparison shows that the 3D path and the dynamic textures are missing.

Found: 2026-10-12 · tools/src/lcs-recomp/lcs/host/ge_gpu_backend_vulkan.cpp, tools/gpu_gate.sh

### Vulkan never writes depth while its depth test is off; the GE does

**Symptom.** With the GPU GE backend, the dealer's 3D car was missing entirely. Turning the depth test
off made it appear (in the wrong order), and resetting depth to far every frame drew it correctly.
**Cause.** GT clears its z-buffer with clear-mode draws: full screen, z = 65535, depth *write* on, depth
*test* off. In Vulkan, `depthWriteEnable` has no effect unless `depthTestEnable` is true, so those clears
never reached the depth image, and the car's `LEQUAL` pass failed against stale depth. Two smaller
mismatches made it worse. The PSP has one z-buffer for both framebuffers, while the backend had one depth
image per target. The backend also cleared depth on its own at the start of each frame.
**Fix / workaround.** lcs-recomp patch 0021: draws that write depth without testing it use the test with
`ALWAYS`. One depth image is shared by every target, and depth is never cleared outside the game's own
draws.
**Why it isn't obvious.** The draw state looks right in every log (write on, test off), and the same
state works on the software rasterizer and on OpenGL-style APIs.

Found: 2026-10-12 · tools/patches/lcs-recomp/0021-gpu-ge-for-gt.patch

### The GPU backend hands back the previous frame, so a naive gate compares N with N−1

**Symptom.** In the GPU gate, the dealer's turntable car looked shifted or rotated against the software
frame, and the scrolling news line was offset by a few pixels. Static screens matched.
**Cause.** `ge_gpu_backend_finish_color_frame` first completes the previous submit, copying its readback
into `frame_rgba`, and then submits the current frame. The image it returns at present N is frame N−1.
The software rasterizer's framebuffer at present N is frame N.
**Fix / workaround.** `gpu_frame_dump` (host/frame_dump.cpp) runs on every present and pairs the GPU
image with the previous present's software frame. That raised the race from 257 to 299 equal frames out
of 307. With a window, the backend presents directly, so play is not one frame late.
**Why it isn't obvious.** Most of GT's screens are static, so the lag only shows on moving ones, and
there it looks like a transform or skinning bug.

Found: 2026-10-12 · host/frame_dump.cpp

### A render target sampled as a texture must keep a fixed guest-pixel space

**Symptom.** On the GPU, GT's menus came out magnified and cropped (about ×2 vertically), the garage page
was black, and the 3D scene was hidden behind a black layer with only the HUD visible.
**Cause.** GT draws its HUD and 2D layer into an offscreen buffer at 0x0CC000 (stride 512). It then draws
that buffer over the scene as a 512×512 texture with alpha blending, and samples part of it as a 128×128
texture for the car reflection. lcs-recomp's backend gave every target one image at screen size and
re-mapped it to each draw's stride and scissor, which only works for a game that draws to the screen.
Its shader also quantized colour and alpha to the framebuffer format before blending. A 5551 target
therefore blended with a 1-bit alpha, while reading the target back saw 8-bit alpha instead of the
packed value the PSP stores. The result was the alpha applied twice, about ×0.69 darker.
**Fix / workaround.** lcs-recomp patch 0021 makes these changes:
- Every target covers a fixed 512×512 guest-pixel space at the internal scale, and the display shows its
  480×272 crop.
- Sampling a target scales the UVs to the texture's size.
- The shader blends unquantized values.
- Reading a target back emulates the 16-bit pack and unpack (`storedFramebufferTexel`).
**Why it isn't obvious.** LCS, the game the backend was written for, never samples its render targets,
so none of this was exercised.

Found: 2026-10-12 · tools/patches/lcs-recomp/0021-gpu-ge-for-gt.patch

### GT copies every glyph into the same texture right before drawing it

**Symptom.** On the GPU, text came out as one repeated glyph ("1 1 1…" in the dealer, "NNNN" in the
garage).
**Cause.** GT uses a block transfer (6×1 to 6×n pixels into 0x08CF6930) to copy a glyph into a small
texture, draws it, then copies the next glyph to the same address. The backend computed texture
signatures once per frame and looked textures up by address when it executed the batches at the end of
the frame. Every glyph draw therefore used the last uploaded content.
**Fix / workaround.** lcs-recomp patch 0021:
- Textures are keyed by content once their signature is known (`ge_gpu_backend_finalize_texture_key`).
- `gt_ge_exec.cpp` reports the bytes a block transfer rewrote (`ge_gpu_backend_note_guest_write`), so
  the next draw re-checks them.
- Textures of 32 K texels or fewer are re-checked on every draw.
**Why it isn't obvious.** Per-frame texture caching works for nearly every game. The transfers are tiny,
and the counts only show up in `GT_GPU_STATS`.

Found: 2026-10-12 · host/gt_ge_exec.cpp, tools/patches/lcs-recomp/0021-gpu-ge-for-gt.patch

### A FIFO present on the GE thread halves GT's speed

**Symptom.** With the GPU GE backend in a real window, the race ran at about 52 vblank waits/s (120
expected), with 38 skipped per second, audio at 17 kHz and `present 28 ms avg` in `GT_PERF_LOG`. Turning VSync
off brought it to 120/s at once.
**Cause.** The backend presents from the thread that executes the GE lists, so the game waits on it.
VSync selected `VK_PRESENT_MODE_FIFO_KHR`, which blocks every present until the monitor's vblank. In
headless runs the CPU readback plus SDL's software present cost a similar stall, about 30 waits/s.
**Fix / workaround.** lcs-recomp patch 0021 uses MAILBOX whenever the driver offers it, with VSync on or
off: no tearing and no blocking. FIFO remains the last resort. Race at ×2 and ×4: 120 waits/s, 0 skipped,
44.1 kHz.
**Why it isn't obvious.** The CPU profile shows idle threads, with the game asleep in its vblank pacing
and the GE worker waiting for work, so nothing looks busy. Only the per-present time gives the stall away.
Measure performance in a window, not headless.

Found: 2026-10-12 · tools/patches/lcs-recomp/0021-gpu-ge-for-gt.patch


### Without MAILBOX, a FIFO present still stalls the GE thread

**Symptom.** On X11 with NVIDIA (FIFO and IMMEDIATE only) the stall above came back even after the
MAILBOX fix. SDL2 picks x11 unless told otherwise.
**Cause.** `vkAcquireNextImageKHR` waits up to 1 s for a free image. Under FIFO no image is free until
the monitor's next vblank.
**Fix / workaround.** lcs-recomp patch 0021: under FIFO the acquire does not wait. When no image is
free, that frame is not shown (`present_skipped_no_image`) and the game carries on. It looks like
MAILBOX, without tearing, on any platform where only FIFO is guaranteed (Android, X11, older Mesa).
**Why it isn't obvious.** FIFO is the one mode Vulkan guarantees, so it looks like the safe default.

Found: 2026-10-13 · tools/patches/lcs-recomp/0021-gpu-ge-for-gt.patch

### GT waits for vblank from two threads: presenting on every wait made the pacing uneven

**Symptom.** With `GT_PRESENT_TRACE=1`, the guest time between new frames had 6 % of intervals
under 8 ms, and the host time was spread from 8 to 30 ms. The game ran at 60 fps, but it looked jerky.
**Cause.** The HLE treated each `sceDisplayWaitVblankStart*` call as a vblank and presented on each
one: 120 presents/s for 60 fps. A flip between the two threads' waits reached the window a few ms
after the previous frame. The present was also queued when the game thread *reached* the wait, which
varies with each frame's CPU work, not at the vblank instant. With the GPU, a present without a flip
also closed a half-drawn frame.
**Fix / workaround.** `host/gt_kernel.cpp`:
- The window is updated once per guest vblank period (`virtual_time_us / kVblankPeriodUs`), like the
  PSP latching its frame buffer.
- The present runs after the real-time vblank sleep, not before it.
- With the GPU, a frame is closed only after `sceDisplaySetFrameBuf` (`g_display_flips`).

Measured result: guest intervals are 100 % in 15–18 ms, and host intervals 96 % (was 68 %).
**Why it isn't obvious.** Guest time ran at 1.00×, with 60 frames/s and 0 skipped, so every counter
was fine. Only a histogram of the intervals shows it.

Found: 2026-10-13 · host/gt_kernel.cpp

### The intro movie's sound never played: GT streams PSMF from memory

**Symptom.** The intro video played without sound.
**Cause.** `sceMpegAtracDecode` decoded audio only from the movie's file (`source_path`). GT reads its
movies out of GT.VOL and feeds them through the sceMpeg ring buffer, so there is no file and the HLE
wrote silence. The video worked because `MovieDecoder` already decoded from the ring buffer.
**Fix / workaround.** The same ring-buffer packets are demuxed for private stream 1 (`demux_audio_packet`,
dropping PSMF's 4-byte substream header). `Atrac3pFramer` then splits the ATRAC3plus frames (sync `0F D0`,
8-byte header, size measured between the first two syncs), and `AtracFrameDecoder` decodes one frame
(2048 stereo samples) per `sceMpegAtracDecode`.
**Why it isn't obvious.** The HLE comes from LCS, whose movies are plain files, and it returns success
with zeroed PCM, so nothing logs an error.

Found: 2026-10-13 · host/ps_demux.cpp, host/gt_kernel.cpp

### Two host-side costs dominated the CPU, not the game

**Symptom.** The game ran at full speed on the GPU, but it used far more CPU than its recompiled code
needs. That matters for phones and small boards.
**Cause.** Measured with gperftools (`LD_PRELOAD=libprofiler.so CPUPROFILE=...`, parsed with nm
because pprof is not installed):
- 35 % went to the rasterizer's draw-preparation workers spinning idle (`HwDrawQueue`, 2000 spins
  per wakeup, 4 threads on a 24-core box).
- 23 % went to `ge_gpu_backend_note_guest_write`, which walked every cached texture under a mutex on
  each block transfer. GT copies glyphs one transfer at a time, and the content-keyed cache holds
  thousands of textures.
- The recompiled game itself was about 15 %.

**Fix / workaround.** lcs-recomp patch 0021:
- No worker threads by default (`PSPRECOMP_GE_DECODE_THREADS` still opts in). The GE thread alone
  measured the same GE wait.
- Guest writes stamp 64 KiB pages with a running clock. A texture is re-checked when one of its pages
  carries a newer stamp, at O(pages) per write.
- Uploaded textures drop their CPU copy.

For 60 s of a race: 17.9 → 7.6 CPU-seconds, and GE wait 43 % → 7 %.
**Why it isn't obvious.** `GT_PERF_LOG` showed "GE wait" but not why. Both costs are host
bookkeeping that grows with core count and cache size, not with what the game draws.

Found: 2026-10-13 · tools/patches/lcs-recomp/0021-gpu-ge-for-gt.patch

### The GPU gate is flaky in the dealer route's intro (frames ~1320–1560)

**Symptom.** The same build passes the dealer route 100 % in one run and fails 3–12 frames between
1320 and 1560 in the next. `main` behaves the same: 106/106 in one run, 6 failures in the next.
**Cause.** Not fully known yet. Ruled out:
- The pairing. `gpu_frame_dump` assumed a fixed one-frame readback lag; each GPU image now carries
  the vblank it was closed at (`game_frame_rgba_vblank`).
- A stale texture or lag. With `GT_FRAME_EVERY=2`, every failing GPU frame matches its *own* software
  frame best, not a neighbour.
- Reporting the MPEG HLE's picture writes (`ge_gpu_backend_note_guest_write`), and folding the write
  stamp into the texture key. Neither changed the failures; the second added new ones at 2220–2400 and
  was reverted.
- The palette. The GE copies its CLUT at the load command (`0xC4`), while this emulation reads it at
  draw time and the software rasterizer only at its deferred flush. A temporary checksum instrument
  found that 0 of 32142 CLUT loads in the dealer route changed before the flush (2026-10-13).

What is left: a real rendering difference that depends on timing. The worst frames show purple light
where the software rasterizer shows white, which suggests a CLUT or a render-to-texture read at a
different moment.
**Fix / workaround.** None yet. Compare the gate's dealer counts across two runs before calling a
change a regression.
**Why it isn't obvious.** One run per build looks like a regression or a fix. Only repeated runs, and
the same check on `main`, show it is noise.

Found: 2026-10-13 · host/frame_dump.cpp, tools/gpu_gate.sh

### "Pixelated" GPU output: the internal resolution did not follow the window

**Symptom.** With `NativeGE=true` the picture still looked pixelated after maximizing or going
fullscreen.
**Cause.** The internal resolution was fixed at start: a scale, or the desktop size. A window
enlarged later was upscaled from that picture.
**Fix / workaround.** lcs-recomp patch 0021 adds `InternalResolutionMode=Window`, now the default in
`config/gt_play.ini`. The PSP picture is rendered at the smallest whole scale that covers the window's
drawable pixels (`uniform_internal_resolution`), with `MaxInternalScale` as a cap for weak GPUs. Between
frames, when the window changes size, the render targets are rebuilt at the new size. The terminal
prints `[vulkan] internal resolution WxH` on each change.
**Why it isn't obvious.** A capture of a 960×544 window looks sharp. Only a resize shows the problem.

Found: 2026-10-13 · tools/patches/lcs-recomp/0021-gpu-ge-for-gt.patch, config/gt_play.ini

### Leaving a harness case clears the "kernel refused" flag

**Symptom.** With import record & replay, every route stopped in boot: "No recompiled function
registered at 0x08D70000". The trace showed cases continuing live from game code right after an LwMutex
lock, not from the lock's stub.
**Cause.** `set_kernel_isolated(false)` (the `InCase` destructor) also resets
`kernel_isolation_broken()`. The harness read the flag after leaving the case, saw "not refused", and
resumed from the point after the refused call. The game then believed it held a mutex it never got.
**Fix / workaround.** `host/diff_harness.cpp` reads the flag inside the case (`original_refused`). The
continuation uses the registers saved before the refused import.
**Why it isn't obvious.** The flag's comment says "since set_kernel_isolated(true)". Until then no code
needed it after the case ended.

Found: 2026-10-13 · host/kernel_isolation.cpp, host/diff_harness.cpp

### One shared continuation slot silenced the whole harness

**Symptom.** The first full gate with import replay had 0 mismatches, but 3869 functions were never
compared, the same number on all three routes (1683 before).
**Cause.** A case that continues live waits for the original to return to its sentinel. The
first version had a single slot and started no new case while it was pending. One sampled thread loop
never returns, so from then on no case started anywhere.
**Fix / workaround.** Each case takes its own sentinel address from a pool of 1024, and the handler
frees it when the original returns there. The compared volume went back to normal (24141 cases in the
race, 24881 before).
**Why it isn't obvious.** "0 mismatches" looks like a pass. Only the never-compared count shows that
nothing was compared.

Found: 2026-10-13 · host/diff_harness.cpp

## An s0 sabotage is invisible in a function reached only nested

**Symptom.** With nested callees running decompiled, a sabotage (s0 += 1 at entry) of
`race_operator::set_organizer` went undetected, although the function ran inside an equal case.
**Cause.** s0 is callee-saved: the decompiled caller saves it on entry and restores it before it returns,
erasing the bump, and the saved copy sits in the stack window below the case's entry sp, which the
comparison ignores. A top-level case sees the bump because no caller restores it inside the case.
**Fix / workaround.** `tools.decomp_gate sabotage` also bumps a guest word in the kernel region
(`SABOTAGE_WORD`, 0x08000F00): the whole RAM is compared and GT's user-mode code never touches it, so the
bump survives any caller.
**Why it isn't obvious.** The function did run (nested in 1 equal case) — the sabotage was there and the
gate stayed green.

Found: 2026-10-13 · tools/decomp_gate.py

## A "Void" registration that loses v0 passes the gate

**Symptom.** With every decompiled callee running decompiled inside its callers' cases, the full gate
reported 1131 mismatching functions that all passed on their own.
**Cause.** Return contracts. `func_08987A74` was registered `Void` and its decompiled version left v0 as
the caller had it; the original returns the value it stores, and `func_08987A9C` reads it as the token.
A top-level case doesn't compare v0 of a `Void` function, so the bug only shows through a caller. Parents
that pass a `Void` callee's leftover v0 on as their own result mismatch the same way.
**Fix / workaround.** `func_08987A74` sets v0 and is registered `Word`. Nested execution is opt-in per
callee (`GT_DECOMP_NESTED`) until the generic registrations' contracts are audited.
`tools.contract_audit` then listed 80 registrations whose callers read an uncompared return register.
Registering each with the contract its callers need and gating it: 49 already set the register right
(now `Word`/`DoubleWord`, so the gate checks it); 30 really lose it — under `--decomp on` their callers
get the wrong value — and 1 was never reached. Those 31 kept their old kind until the next change fixed them:
each now leaves v0 (and v1 for `func_088D9C70`) as the original does on every exit — often a leftover, such as the end
of a copied record, the vtable loaded for a tail call, an ll/sc success flag, or the last call's result — and is
registered `Word`/`DoubleWord`. `memset` was listed too: the caller at `0x08B2FCF0` begins with an lwl/lwr pair
into v1, which overwrites all four bytes; the audit now treats such a pair as a write and lists nothing. `func_0892C8B8` (a tail call nobody reaches on its own) is unregistered.
**Why it isn't obvious.** "Void" is our claim, not the original's: GCC leaves whatever the last call
returned in v0, and callers compiled against a non-void prototype read it.

Found: 2026-10-13 · host/diff_harness.cpp, src/game/unsorted/hot_leaves.cpp

## Purple videos and fades on the GPU: the first draw of a new texture got LCS's debug colour

**Symptom.** With `NativeGE=true` the intro movies and the logo fades came out violet or pink, the race sky
was flat cyan, and the first frame of a new screen was tinted. Not every run: the GPU gate failed different
frames each time.
**Cause.** `ge_gpu_backend_texture_available` required the texture's Vulkan image to exist, but a texture
decoded for this draw only gets its image when the frame is recorded. The draw counted as "texture not
ready", and `ge_renderer.cpp` then paints it with `gpu_texture_debug_color` — a colour hashed from the
texture's address, a debugging aid from LCS. Every movie frame is a new texture — sceMpeg's HLE writes
8888 to the decode buffer and GT draws a 5650 texture from another address (`GT_GE_LOG` at vblank 3145:
`tex @097df980 fmt 0`), so GT converts each frame — and every movie frame was tinted.
**Fix / workaround.** lcs-recomp patch 0024: a texture with decoded data waiting for upload is available.
If its upload then fails, the draw binds the white texture (untextured) instead of the debug colour.
**Why it isn't obvious.** The tint looks like a colour-format bug (a 5650/5551 mix-up, a blend constant), and
it varies between runs. A forced re-check of the texture contents changed nothing; `GT_GE_LOG` on the
failing frame's vblank (`[gpu-dump] frame N vblank V` in the dump log) showed a plain textured draw.

Found: 2026-10-14 · tools/patches/lcs-recomp/0024-gpu-new-texture-not-debug-colour.patch

## A slow GPU slowed the whole game down, not just the picture

**Symptom.** On a laptop with an integrated GPU (`NativeGE=true`), the car slowed down, frame pacing was bad and
the sound lagged; on a desktop GPU everything was fine.
**Cause.** At the end of each frame the Vulkan backend waited for the GPU to finish the previous one
(`vkQueueWaitIdle`, one frame in flight), and the game thread waits for the GE thread at its list syncs. GT
advances its logic and produces its sound per frame, so GPU time turned into game time. With
`GT_SIM_GPU_MS=20` (the GPU taken to need 20 ms per frame; race, averages over a minute) the game thread was
blocked 87.7 % of the time and the sound came out at 30.1 kHz instead of 44.1.
**Fix / workaround.** lcs-recomp patch 0026: the pending submit has a fence. A frame that only draws into the
two framebuffers shown last (GT's front and back buffer) waits at most 4 ms for the GPU and is dropped
otherwise, at most twice in a row; a frame that draws anywhere else (a reflection, an effect, an old display
buffer reused offscreen) still waits, since later frames may read it. The software path's present no longer
waits for the queue. At 20 ms per frame: blocked 33.4 %, sound at 42.6 kHz (without the 4 ms grace and the
safety rules it would be 1.8 % / 44.0 kHz, at the cost of needless drops on fast GPUs and of risking a render
later frames need). A fast GPU drops almost none; `GT_GPU_NO_DROP=1` turns dropping off (the GPU gate uses it,
so its runs don't depend on the machine's speed).
**Why it isn't obvious.** `guest time 1.00x` in `GT_PERF_LOG` still holds — the vblank clock keeps time — while
the game itself runs slow; the tell is `GE wait` and the audio rate. A fast GPU hides it entirely.

Found: 2026-10-14 · tools/patches/lcs-recomp/0026-gpu-drop-frames-not-game-speed.patch

## The software renderer's cost is its per-fragment pipeline, not decoding texels

**Symptom.** With `NativeGE=false` the software rasterizer uses about 2 cores at 480x272 (profile: per-pixel
loop, `sample_texture`, `read_clut_fast`, blending, writes).
**Cause.** Measured, not assumed: a cache of decoded RGBA textures (exact: 3.7 billion texels checked against
guest memory) removed the CLUT lookups (`read_clut_fast` 12.6 % → 1.6 % of samples) but saved only ~5-10 % of
CPU; the bilinear arithmetic, blending and writes dominate.
**Fix / workaround.** Not merged. A real gain needs a SIMD span rasterizer; the GPU path is the one to use.
**Why it isn't obvious.** The profile's top frames are texture functions; most of their time is the
filtering arithmetic, not the decode.

Found: 2026-10-14 · lcs/host/ge_renderer.cpp (lcs-recomp)

## Dealer car on the GPU: brighter and glossier, floor ring missing — what it is not

**Symptom.** With `NativeGE=true` the dealer's car looks brighter and glossier than on the software rasterizer,
the floor shows a bright glow beside the car instead of the turntable ring and shadow, and the plate text is
missing (GPU gate ×1, dealer route: 515/1763 frames equal; race ~93 %, garage 1776/1813).
**Cause.** Not found yet. Ruled out by experiment: the GPU hardware transform (`PSPRECOMP_GE_GPU_HW_TRANSFORM=0`:
514/1762), the GPU lighting (`PSPRECOMP_GE_GPU_HW_LIT=0`: 510/1762), the blend states the dealer uses
(`GT_GPU_STATS` on the route: only add with `As / 1−As`, `As / fix FFFFFF` and `min(1, 2As) / min(1, 2(1−As))` —
the last computed in `ge.frag blendFactor` with the same formula as `ge_renderer.cpp blend_factor`), stencil
(neither path implements it) and render-target aliasing (`find_target` keys on the address masked to
`0x001FFFF0`; no target sits at the environment map's address). Followed up
with `GT_GE_LOG_DETAIL=1`: the 257 reflection draws per frame use environment mapping (`texmap 000202`: mode 2,
UVs from the normalized normals and the lights `texshade` names), blend As / fix FFFFFF and color doubling, sampling a DXT1 map whose address
moves (`0x040D4000`, `0x040CC000` — the latter where a display buffer once was, so the GPU took it for that
render target); both paths compute the env-map UVs with the same formula, and refusing DXT/CLUT textures as
render targets changed nothing measurable (517/1758) — not merged. Every draw of that frame targets the shown
buffer (no offscreen render-to-texture). Still to find: the turntable ring, the plate text and a glow beside the
car.
**Fix / workaround.** None yet; documented as the GPU path's known difference.
**Why it isn't obvious.** Everything else in the dealer frame matches; only the reflective surfaces differ.

Found: 2026-10-14 · tools/src/lcs-recomp/lcs/host/ge_gpu_backend_vulkan.cpp, ge_renderer.cpp


## GPU: the menu's "Single Player" label drawn on the kerbs, an old track map in the race

**Symptom.** With `NativeGE=true` a track's kerbs showed the main menu's "Single Player" label, and the race's
track map was another picture (a "T").
**Cause.** The GPU backend keys render targets by their 21-bit VRAM offset (the GE framebuffer pointer is one),
and looked up a texture's target with its address masked to 21 bits. A texture in main RAM (0x09xxxxxx) whose low
bits matched a target's offset was drawn from that target's image instead — whatever the menu had rendered
there. Only VRAM (0x04xxxxxx and mirrors) can hold a render target.
**Fix / workaround.** lcs-recomp patch 0029: `texture_target` refuses non-VRAM addresses. GPU gate, race route,
fresh save: the track map matches the software rasterizer.
**Why it isn't obvious.** Patch 0027 (#163) first blamed the texture cache's sampled content hash and was
"verified" with a GPU gate run that never reached the race: `gt_play` keeps its save in `build/savedata/`, and
earlier Options-route runs had changed it, so the race route's presses landed in the Options menu. The gate
now gives every run a fresh save (`GT_SAVEDATA_DIR`). 0027 (hashing whole textures) stays as a cheap
safeguard, but it did not fix this.

Found: 2026-10-14 · tools/patches/lcs-recomp/0029-gpu-only-vram-textures-are-targets.patch, tools/gpu_gate.sh

## GT_PAD times are vblank waits, not presented frames

**Symptom.** A new pad route that worked step by step went astray when extended: presses landed in a loading
screen or in the wrong menu, and the frame-dump numbers didn't line up with the times in `GT_PAD`.
**Cause.** `GT_PAD` counts vblank waits (`pad_script_tick`); `GT_FRAME_DUMP` numbers presented frames. The menus
present one frame per two vblank waits, and loads run thousands of waits with few presents, so the two clocks
drift apart (in the Options route, frame 6500 was vblank 13 448). A press timed by frame number fires early.
**Fix / workaround.** Frame dumps now print `[frame-dump] frame N vblank V` on stderr: time presses by `V`.
Also in the Options menu, a second DOWN from the last row selects *Reset to default* and then *Cancel*, and
leaving asks "Save changes?" (one more CROSS).
**Why it isn't obvious.** In the first minute (logos, title) the two counts are close, so early routes worked.

Found: 2026-10-14 · host/pad_script.cpp, host/frame_dump.cpp, config/pad_routes/options.pad
## Movies broke up: the decoder dropped every picture it was handed while still holding one

**Symptom.** The intro movie (and the others) showed smeared, blocky pictures, and the log filled with
`[h264] deblocking filter parameters … out of range` / `no frame!` / `concealing … errors` (78 lines in 90 s).
**Cause.** `MovieDecoder` feeds each 2048-byte ring packet through the H.264 parser and `avcodec_send_packet`.
GT's movies have small pictures, so one packet often completes several; while the decoder still holds an
undelivered picture, `avcodec_send_packet` answers `EAGAIN`, and the return value was ignored — that picture was
lost, and every picture predicted from it decoded from the wrong reference. The bytes were right: the same
elementary stream, dumped and decoded by the `ffmpeg` CLI, has no errors.
**Fix / workaround.** On `EAGAIN` the decoder takes the waiting picture out (kept in a queue `next_frame` serves
first) and sends the packet again. `host/tests/movie_decoder_test.cpp` (synthetic libx264 stream, several
pictures per packet): 4/60 → 59/60 pictures. In the game: 0 decoder errors.
**Why it isn't obvious.** The demuxer was the suspect, and a stream dump decodes cleanly; only the send/receive
contract of libavcodec explains why the same bytes fail inside the game.

Found: 2026-10-14 · host/movie_decoder.cpp

## The GPU path's race ran at half speed because of the GE thread, not the GPU

**Symptom.** With `NativeGE=true` a race ran at ~30 presented frames/s with audio at 13–22 kHz (the laptop:
~27 fps plugged in, ~10 on battery), at any internal resolution — x1 as slow as x8 on an RTX 3080 Ti.
**Cause.** Profiled (gperftools, `-g` on the lcs host sources, race 170–210 s, fresh save): the GE worker thread
was ~92 % busy and the guest waited on it. A fifth of it was hashing: per draw, the palette checksum (byte by
byte) and the content hash of every small texture, both a serial mix per 8 bytes; and lcs's static vertex cache
hashed every cached draw's vertex bytes each frame, costing more than decoding them again.
**Fix / workaround.** lcs-recomp patch 0030: a four-lane hash (`fast_hash_bytes`), and texture/palette hashes
remembered within one display list until a block transfer writes memory (`ge_renderer_forget_content_hashes`,
called by GT's list executor). `host/main.cpp` turns the static vertex cache off (`PSPRECOMP_GE_VERTEX_CACHE=0`,
`=1` restores it). Race at x1 (`tools/gpu_perf.sh`): 43 → 57.5 presented frames/s, audio 29 → 42 kHz, skipped
vblanks 22 → 2.8/s; at x4 54 frames/s, 39 kHz. GPU gate, same counts before and after (race 339/744 ≈ 340/772,
dealer 174/586 ≈ 175/585, garage 12 failing frames in both).
**Why it isn't obvious.** The GPU's own time (`GT_PERF_LOG`'s GPU line) was small; the GE wait looked like
waiting for the GPU, and the internal resolution changed nothing. Only a profile of the GE thread showed host
bookkeeping per draw.

Found: 2026-10-14 · tools/patches/lcs-recomp/0030-ge-thread-cheaper-content-hashes.patch, host/main.cpp

## A `lui`/`addiu` pair in the ELF is relative to a segment, not to the load base

**Symptom.** Decoding the static addresses of a function from its raw words gave values 0x4D8500 below the ones the
generated code and the game use (`tools.family_members`, 2026-10-14).

**Cause.** The `.rel.text` entries (type 0x700000a0 section, 8-byte Elf32_Rel) carry the segment an address is relative
to in bits 16-23 of `r_info` (`0x10005` = R_MIPS_HI16 against segment 1). Segment 1 (data/bss) has `p_vaddr` 0x4D8500, so the
runtime address is `(hi << 16) + signed(lo) + p_vaddr[segment] + 0x08804000`. Calls (`R_MIPS_26`) are segment 0.
A pair without a HI16/LO16 relocation is a plain constant (a float bit pattern, a mask), not an address.

**Fix / workaround.** Read the relocation's segment and the program headers (`tools/family_members.py`).

Found: 2026-10-14 · tools/family_members.py

## Where the GPU's time goes in a race: ten fragments per pixel, a third of them clears

**Symptom.** At x4 the laptop's Vega 8 spent ~14 ms per race frame; a PSP scene should cost far less.
**Cause.** Measured with Vulkan pipeline statistics (`GT_PERF_LOG`'s GPU line, `GT_GPU_OVERDRAW=1` by kind of
draw): ~10.5 fragments per pixel of the frame, ~40,000 primitives. Per frame, GT clears depth (and some colour)
with clear-mode rectangles over the whole screen several times, and draws a few full-screen 3D quads without
texture or depth test (the backdrop). Each clear went through the full fragment shader. `gl_FragDepth` (patch
0025, 16-bit depth) was suspected and measured: 3 %, not the cause (and it is what makes depth match the PSP).
**Fix / workaround.** lcs-recomp patch 0031: a clear-mode rectangle that is one axis-aligned rectangle with one
colour and one z, writing all colour channels or none, becomes `vkCmdClearAttachments` (same pixels by the
rasterizer's coverage rule; the depth ge.frag would write). Race x4: 10.5 → 8.85 fragments per pixel, GPU
4.3 → 4.06 ms on an RTX 3080 Ti (fixed-function clears are relatively cheaper on AMD). GPU gate on the frames
both runs captured: race 340 vs 339 equal, dealer 175 → 174, garage 12 failing frames in both.
Clears of RGB only or alpha only stay draws (vkCmdClearAttachments can't mask channels).
**Why it isn't obvious.** The GPU timestamps alone said "slow"; only counting fragments by kind showed that a
third of the work was clears.

Found: 2026-10-14 · tools/patches/lcs-recomp/0031-gpu-overdraw-counters-and-clear-rectangles.patch

## A race records ~10,000 draws a frame: the driver's per-draw calls were 13 % of the CPU

**Symptom.** After the GE thread's own costs were cut, a profile of a race (gperftools, race 170–210 s) still
showed 13 % of all samples inside the Vulkan driver (libnvidia-glcore) and 16 % in libc.
**Cause.** GT issues ~10,000 small draws a frame (~4 triangles each); the backend recorded for every one of them
a pipeline bind, the vertex and index buffer binds, a scissor, blend constants and a descriptor-set bind with a
fresh uniform slot — mostly the same state as the draw before.
**Fix / workaround.** lcs-recomp patch 0032: the geometry buffer is bound once a frame; pipeline, scissor and
blend constants only when they change; a draw with the same uniforms and texture as the one before reuses its
slot and binding. Race at x1, same profile window: process CPU samples 41,382 → 37,306 (−10 %), driver
5,380 → 2,163 (−60 %). GPU gate race: 341 vs 339 frames equal on the 864 both runs captured.
**Why it isn't obvious.** The driver's time is outside the game's binary and shows only as a library in a
whole-process profile; per-draw state is cheap per call and expensive at 10,000 calls a frame.

Found: 2026-10-14 · tools/patches/lcs-recomp/0032-gpu-record-only-state-changes.patch

## The kerbs' "Single Player" again: a stale render target, not only the address mask

**Symptom.** After 0029 (only VRAM textures can be targets) the track map was right but the user still saw the
menu's "Single Player" label on the kerbs of the first race (not on the gate's race route, which never shows those
kerbs close).
**Cause.** The kerbs' texture is in VRAM, where the menu once rendered that label. The game loads the texture over
those bytes with the CPU — which the GPU backend never sees — so the backend still took the address for the
menu's render target and sampled its old image.
**Fix / workaround.** lcs-recomp patch 0033: a texture reads a render target only if the GE drew into it within
the last 60 frames (one second; the menu's targets are long stale after the loading screen). Effects that sample
a target (mirror, environment maps) draw into it every frame or every few. GPU gate, frames both runs captured: dealer mean difference
0.0311 → 0.0157, garage 0.0036 → 0.0025, race unchanged (341 equal) — stale targets were also some of the
dealer's differences.
**Why it isn't obvious.** The same symptom had two causes (the masked address, then the stale target), and the
gate's routes only exercised the first.

Found: 2026-10-14 · tools/patches/lcs-recomp/0033-gpu-stale-render-targets.patch

## An integrated GPU on battery needs a lower internal scale, chosen at run time

**Symptom.** On the laptop (Vega 8), x4 at 1080p cost 14–18 ms of GPU per race frame on battery: the GE thread
waited in present and the race ran at ~27 fps with audio at 14 kHz, while the menus ran at 60.
**Cause.** Pixel cost: ~9 fragments per pixel at 1920x1088. The CPU side was no longer the limit there.
**Fix / workaround.** lcs-recomp patch 0033 (second part), `Rendering.GpuBudgetMs` (default 10, 0 = off): in Window mode the
whole scale steps down while the measured GPU time per frame exceeds the budget and back up when the next scale
would fit in 70 % of it (`budget_scale_cap`, unit-tested in host/tests/internal_resolution_test.cpp). Headless
runs have no swapchain (no Window mode), so this one is checked on a real window — the laptop.

Found: 2026-10-14 · tools/patches/lcs-recomp/0033-gpu-stale-render-targets.patch, config/gt_play.ini

## The GPU path cleared the shown framebuffer every frame; the PSP never does

**Symptom.** With `NativeGE=true`: a black frame between menus (only the cursor drawn), "the picture flickers"
and pieces flicker (laptop report); in the GPU gate, isolated frames 0.71–0.73 different from the software
rasterizer at menu transitions.
**Cause.** lcs-recomp's backend (written for GTA, which redraws the whole screen) cleared the display target at
the start of every frame. The PSP keeps a framebuffer's contents until something draws over them; GT redraws only
part of the screen in some frames (a cursor over the last menu picture).
**Fix / workaround.** lcs-recomp patch 0034: only a new target starts cleared (`GT_GPU_CLEAR_DISPLAY=1` restores
the old clear). GPU gate: race isolated spikes 3 → 0 and mean difference 0.0445 → 0.0429; dealer unchanged; one
garage fade frame differs in its darkening (0.33), where the previous run matched.
Also patch 0035: the present shader clamps its bilinear filter to the shown crop — the last row blended in what
lay outside the picture in the larger target, a thin line of changing colour at the bottom of the window.

Found: 2026-10-14 · tools/patches/lcs-recomp/0034-gpu-keep-display-contents.patch, 0035-present-filter-inside-crop.patch

## The frameskip only skipped software rasterizing; with the GPU on, a slow CPU never caught up

**Symptom.** Laptop on battery, `NativeGE=true`: the race at ~27 shown fps with uneven pacing, audio produced at
13–14 kHz instead of 44.1 kHz (it stutters and cuts out), `GE wait` 74 % and `frameskip 26/s` in the perf log —
the frameskip was on most frames yet nothing got faster. Reproduced on the desktop by pinning gt_play to two
cores (`taskset -c 0,1`): race audio 32–35 kHz with `GT_FRAMESKIP=0`.
**Cause.** `g_frameskip` was read only by the software rasterizer. On the GPU path every draw of a skipped frame
was still decoded, accumulated and recorded, so the GE worker (the bottleneck: the game thread waits for it before
each list) did the same work whether the frame was skipped or not.
**Fix / workaround.** lcs-recomp patch 0036: when the frameskip is on, a draw into one of the two shown screens
only advances the GE's vertex/index pointer (render-to-texture draws still run). The backend presents only frames
that drew into the display target, so the window keeps the last picture. Two cores, race: audio 44 kHz, GE wait
27–37 % (was 59–62 %), GE frames 75–78/s (was 53–64). The same patch cuts per-draw CPU: a job prepared and
committed at once points at the caller's state instead of copying several KB, and a triangle list with the same
descriptor and transform as the previous batch joins it, unless it samples a render target (each such batch
snapshots its target first) (gperftools race samples 36,677 → 35,323, `tools/ge_profile.sh`). The host decides the
skip once per frame (between two flips), so a frame whose lists straddle a vblank wait is never shown half drawn.
The GPU gate runs with `GT_FRAMESKIP=0`, so the frameskip is checked on the laptop; the batch merging is in the gate.

Found: 2026-10-14 · tools/patches/lcs-recomp/0036-gpu-frameskip-and-cheaper-draws.patch

## Distant textures shimmered at high internal scales: the mip level was measured in the wrong pixels

**Symptom.** Laptop screenshot at x3/x4: distant signboards and barriers aliased ("se renderizan mal en la
distancia"). At x4 the race's GPU frames, box-downsampled to 480x272, differed more from the x1 GPU frames than they
should.
**Cause.** In the automatic mip mode the PSP picks the level from the texels per pixel of its own 480x272 screen
(PPSSPP's software GPU: `log2(max(ds/dx * width, dt/dy * height))` + the level offset). Vulkan measures that slope
in internal-resolution pixels, N times smaller at xN, so it sampled log2(N) levels finer than the PSP.
**Fix / workaround.** lcs-recomp patch 0037: in the automatic mode the sampler's LOD bias adds log2(N) (the bias is
part of the sampler key, so a scale change makes new samplers). x1 is unchanged, so the pixel gate is unchanged;
race at x4: closer to the x1 picture in 399 of 418 frames (mean |x4 - x1| 13.06 → 11.63).
**Also found.** lcs-recomp's software rasterizer (the gate's reference and `NativeGE=false`) always samples
level 0 in the automatic mode (`selected_texture_level` returns 0 unless the mode is constant), which the PSP does
not do: part of the race's GPU-vs-software differences are the GPU being closer to the PSP. Not fixed yet.

Found: 2026-10-15 · tools/patches/lcs-recomp/0037-mip-level-at-psp-resolution.patch

## A race frame was ~8,800 draws because each object's LOD offset made its own texture

**Symptom.** After merging draws with equal state (0036) a race frame still recorded ~8,800 batches of ~4
triangles, and recording took 1.8 ms of the GE thread per frame on the desktop (2 cores pinned) — 8.4 ms on the
laptop, measured as "present". Counting what changed between consecutive batches: the texture binding changed
on 8,700 of them, the uniforms on 250, the pipeline on 113.
**Cause.** A race frame samples ~300 images (address + content + palette), but the texture key and the sampler
also held the draw's mip level selection (the PSP's LOD offset, which GT sets per object, the level mode and the
fixed level): ~1,500 textures, so almost every draw switched texture and none could merge.
**Fix / workaround.** lcs-recomp patch 0039: the level selection is a vertex value (`UploadVertex::lod`, 36 → 40
bytes) that `ge.frag` applies (`texture(..., bias)`, or `textureLod` for the fixed level a render target sampled
as a texture pins). Vulkan adds the shader bias to the sampler's and clamps the sum the same way. The samplers keep
no bias, the keys no level selection, and the merge ignores those fields. Two cores, race: finish 1.85 → 0.47 ms
per frame (record 1.75 → 0.37), GPU 3.1 → 2.5 ms per frame, GE wait ~28 → 20 %. GPU gate vs the run before on common frames: race 339/857 passing (341), mean 0.0430 → 0.0434, no frame over 0.3; dealer 174/587 (174); garage 594/605 (594). The frames that changed moved both ways (run-to-run timing).
`GT_PERF_LOG` now also splits the GE thread (patch 0038): `lists` (decoding and accumulating draws) vs `finishes`
(record, submit, present).

Found: 2026-10-15 · tools/patches/lcs-recomp/0038-ge-thread-time-breakdown.patch, 0039-lod-selection-in-vertices.patch

## A tail call to an import stub leaves v0 as the last load set it: func_08B34C1C mismatched on every case

**Symptom.** A hand-written function ended with `tail_call(ctx, 0x08C7A8A8, {flags})` (the resume-interrupts import) and the
diff harness reported `v0: original 0x0, decompiled 0x1` on all of its cases, although the call sequence matched.
**Cause.** The HLE of `sceKernelCpuResumeIntr` (`host/gt_kernel.cpp`) does not write v0, so the function's result is
whatever v0 held when the original jumped to the stub: the word its last `lw v0` loaded on that path (a field
tested, or compared, just before). The decompiled code left the case's entry v0.
**Fix / workaround.** Set `ctx.gpr[2]` before the tail call to what the original's last load leaves on each path (this
function: `this[8]`, then `this[6]`, then the old tail). The same holds for any import whose HLE returns void.

Found: 2026-10-15 · src/game/unsorted/hot_batch_76.cpp (func_08B34C1C)

## Two GPU gate runs don't race the same frames: compare a run's GPU against its own software frames

**Symptom.** Patch 0040 (two memos, provably equivalent) seemed to cost the race 30 passing frames (339 → 309,
30 worse, 0 better than the run before).
**Cause.** The run's software frames differ from the previous run's at the same index just as much as its GPU
frames (mean |diff| ~29 per byte averaged over 88 sampled frames, up to ~97 on single frames; 4 of 88 identical): loading took a different time, so the race started ~900
frames earlier and 30 pre-race frames (which pass) became race frames (which never pass: the software reference
samples mip level 0 in the automatic mode — see "Distant textures shimmered"). Pass counts across runs measure
when the race started as much as the renderer.
**Fix / workaround.** Judge a renderer change by windows of the same content (pre-race frames, race frames) and
by each run's GPU-vs-software agreement, not by the pass count difference between runs; a CPU-side memo is
checked by reading it for equivalence. Patch 0040 itself: the texture key (~50 hash mixes a draw) is reused when
the descriptor equals the previous draw's, and the two 4x4 matrix products when world, view and projection are
unchanged; the race profile lost `multiply_mat4` and half of `hash_mix` (process samples over the same 40 s:
28,411 → 25,903), the GE thread's `lists` on two cores did not move beyond noise.

Found: 2026-10-15 · tools/patches/lcs-recomp/0040-per-draw-memos.patch

## `tools.family_members --list --any-template` lists families that earlier batches wrote and left unregistered

**Symptom.** Batch 77 wrote the "clamp" family (func_08C401C4 and four instances) and "release a vector" (func_08C4B740 and three more) from scratch, and
only afterwards found them in batches 65 / 68 / 73 / 74, written and commented out because no compared case changes memory.
**Cause.** The tool counts as done only the *active* registrations (and `--exclude-ref` branches), so a function written but left unregistered is
pending again, and a family with no registered member shows up as new.
**Fix / workaround.** Before reading a family, `grep -rn <address> src/` for its members: a hit in a commented-out `HOTnn(...)` line is a function that
was already tried. The decision made there (no case changes memory: stays recompiled) holds until a route reaches the non-empty case.

Found: 2026-10-15 · src/game/unsorted/hot_batch_77.cpp

## The race fails the GPU gate mostly on mip levels: GPU_GATE_LOD0=1 makes it a check again

**Symptom.** Every race frame failed the GPU gate in every run (0 of 100 per 3,000-frame window, mean
difference 0.05-0.09), so the race could not show a regression; only the pre-race frames passed.
**Cause.** Mostly the reference, not the GPU: the software rasterizer samples level 0 in the automatic mip mode
(`selected_texture_level`), while the GPU picks the level as the PSP does. Forcing the GPU to level 0
(`TextureLodBias=-8`): race windows 0.05-0.09 → 0.016-0.043 mean difference and 11-22 of 100 frames passing
where none did. The rest (0.016-0.043, alternating by window) has other causes, not investigated yet.
**Fix / workaround.** `GPU_GATE_LOD0=1 tools/gpu_gate.sh ...` writes `TextureLodBias=-8` into the run's ini: use it
to check a renderer change in the race (everything but the level choice). The real fix is the automatic level in
the software rasterizer (per-pixel derivatives in every raster path), which also is what `NativeGE=false` shows.

**Update 2026-10-19.** The race now samples level 0 by default in `tools/gpu_gate.sh` (923/923 frames pass on a 600 s run). The dealer and garage keep the real levels, which they pass since patch 0043. `GPU_GATE_LOD0=1` forces level 0 on every route and `GPU_GATE_LOD0=0` on none.

Found: 2026-10-15 · tools/gpu_gate.sh

## A callee that sets no v0 hands the caller's v0 on: a decompiled function must keep the previous call's results in the registers

**Symptom.** Batch 80's first gate run: `func_089FE57C` ended with `v0: original 0x0, decompiled 0x089FE57C` and `func_088B46A8` with `v0: original 0x093D6EF4, decompiled 0x088B46A8`
(the decompiled value is the function's own address, the v0 it was entered with), although every call and every store matched.
**Cause.** The last guest call of both is a void leaf that never writes v0. In the original, v0 at that point is whatever the call before it returned, and the function leaves
with it. `call_guest` starts the callee from the caller's `ctx`, and a decompiled function that only keeps the previous result in a C++ variable leaves `ctx.gpr[2]` at the entry value.
**Fix / workaround.** Every call goes through a wrapper that copies the callee's v0, v1 and f0 into `ctx` right after it (`call_keep` in `src/game/unsorted/hot_batch_80.cpp`), so the next callee
and the epilogue see what the original's registers held. Where the original overwrites v0 itself between two calls (a load, a constant), set `ctx.gpr[2]` there by hand.

Found: 2026-10-15 · src/game/unsorted/hot_batch_80.cpp (func_089FE57C, func_088B46A8)

## The call probe does not count a call made from inside the same generated unit: a hot function can be missing from it

**Symptom.** `func_08B8705C` (43 instructions) never appeared in any `probe_*` log, although its only caller `func_08B87108` ran 4,855 times; in the fast gate, once registered,
it was compared 13 times with 13 equal.
**Cause.** The probe counts entries through the dispatcher; a `jal` between two functions of the same generated unit is a direct jump (the reason `tools.recomp` has to be rerun after
every registration), so a callee that only its own unit's functions call has `hits=0`.
**Fix / workaround.** When a family member that was read has a hot caller, look at the caller's `jal` targets: the callee may be a sibling the probe never saw. A sibling is the same
family only if the tool says so: `func_08B8705C` moves a3 where the family of `func_08B86FB0` moves a2 (the first gate run mismatched on RAM in all 11 cases of the wrong reading).

Found: 2026-10-15 · src/game/unsorted/hot_batch_80.cpp (func_08B8705C, func_08B86FB0)

## A branch target counted by hand was one word off, and a delay slot reused a register: read the asm with `tools.disasm`

**Symptom.** Batch 81's first gate run: `func_08B54FB8` mismatched on RAM (`0x08D6CE71: original 02, decompiled 06`, state 0x8002: the original set bit 10 of the graphics state's flag word, the
decompiled code bit 7) and `func_08C436F4` answered 1 where the original answered 0 (21 of 29 cases). The coverage review of the untaken states then found a third: the states 0 and 1 leave with v0 = 0, not 1.
**Cause.** Three reading errors, none visible in the C: (1) for `beq $a0,$v0, . + 4 + (0x4 << 2)` I counted the target as `0x08B55034`, the instruction before the real `0x08B55038`; the skipped word is
`addiu $v1,$zero,7`, so the delay slot's `addiu $v1,$zero,0xA` stays the shift. (2) `lbu $v1,0x13($a0)` overwrote the handle `lw $v1,0x18($a0)` had put in v1, and the `addu $a0,$v1,$zero` in a later `jal` delay slot
passed the byte, not the handle. (3) The delay slot of `bnez` ran (`sltiu $v0,$v1,7`) before the return, so v0 was already that value, not the `sltiu` before the branch.
**Fix / workaround.** `.venv/bin/python -m tools.disasm ADDR [ADDR:N ...]` prints every branch as `-> ADDRESS` (resolved from the delay slot), the relocated `lui`/`addiu`/load addresses and the `jal` targets: take
targets from it, never count `pc + 4 + (N << 2)` by hand. When a register is reused between a load and a delay-slot use, follow the register, not the name in the comment; the delay slot of every branch is part of the
branch's path, taken or not (a likely branch skips it when not taken). The gate only catches the paths its cases take: read the untaken ones in the coverage list against the asm again.
Batch 87 added a fourth form: a `move s0, v0` in the delay slot of the `jal` that follows a call captures the PREVIOUS call's `v0` (`func_0880D478` kept the allocation of the next `jal` instead of the earlier answer and
faulted on all 6 compared cases), so a register written in a delay slot is read as of before the call it sits in.

Found: 2026-10-15 · src/game/unsorted/hot_batch_81.cpp (func_08B54FB8, func_08C436F4)

## A function that stores `ra` or `sp` (setjmp) cannot be registered: inside a harness case `ra` is the case sentinel

**Symptom.** Batch 82's first fast gates stopped every route after about a dozen compared functions with `Unsupported Allegrex instruction 0x00000000 at 0x0BAD0000: diff harness sentinel reached
without a pending continuation` (exit 2 or 3, 52 of 62 functions never compared). The one mismatch the first run did show (`func_08B34CA0`, a `v0` left by a load before a tail call) was not the cause;
dropping the functions whose cases stop at blocking imports (vblank wait, `sceIoRead`) changed nothing.
**Cause.** `func_08B7B2E4` is `setjmp`: it writes `s0-s7`, `sp`, `fp` and `ra` into the buffer it is given. A case runs the original and the decompiled version with `ra` = the case's sentinel
(`0x0BAD00xx`), so the buffer written into the live memory holds the sentinel as the return address; the game's later `longjmp` through that buffer returned to a sentinel that no case is waiting on. The
case itself compared equal (both runs stored the same sentinel), so the gate looked green for the function.
**Fix / workaround.** `setjmp`-like functions (anything that stores `ra` or `sp` to memory, or hands them out) stay recompiled; the batch file keeps the written version unregistered with this reason.
Found by dropping suspects in the order "stops at an import" then "stores `ra`" — read the buffer-writing functions of a batch before the first gate when the run dies at the sentinel.

Found: 2026-10-15 · src/game/unsorted/hot_batch_82.cpp (func_08B7B2E4)

## An import that is `replay_safe` still leaves the register that a tail call hands on: the stub sets no `v0`

**Symptom.** `func_08B34CA0` (the twin of batch 76's `func_08B34C1C`) mismatched all 4 first cases on `v0` (original 0, decompiled 1).
**Cause.** The function ends with `j sceKernelCpuResumeIntr`; the HLE of that import does not write `v0`, so the value the caller sees is the last load before the jump (the word `+0x20`, then `+0x18`,
then `+0x14` on the paths that go further). The decompiled version left the `v0` of the earlier `sceKernelCpuSuspendIntr` call.
**Fix / workaround.** Before the `tail_call` into an import stub set `ctx.gpr[2]` to the last value the original's instructions load into `v0` (as `func_08B34C1C` does).

Found: 2026-10-15 · src/game/unsorted/hot_batch_82.cpp (func_08B34CA0)

## `tools.decomp_gate coverage`: "never false at X" means the condition was always true

**Symptom.** Reading batch 82's coverage list, three comments were first written with the branches reversed (`func_08B18088`: "the routes take the answer 0 with a non-zero counter" when the counter was always non-zero and
the answer always 0 was not what the list said; `func_08C21C84`, `func_08B34CA0` likewise).
**Cause.** The list names the *outcome that never occurred*: "branches never false at 845:9" for `if (object != 0u)` is a condition that was true in every compared case, not a branch that was not reached.
**Fix / workaround.** Turn each entry into "the routes always take X; Y is not taken" before writing the comment and check the Y path against the asm; a `true`/`false` pair at the same column with a
`regions never run` entry means the operand was never even evaluated.

Found: 2026-10-15 · src/game/unsorted/hot_batch_82.cpp

## A decompiled function can switch off code the gate never sees: watch the compared count between full gates

**Symptom.** Batch 83's full gate: 0 mismatches, but 4,761 functions compared against 5,034 the batch before, the
same on a rerun at low load. 328 functions that ran exactly once on every route (start-up code, not called
directly: through a table) now ran 0 times; the routes' total call volume was unchanged.
**Cause.** Installing `func_08A9DD14` alone reproduces it (bisected in 25 s runs of `gt_native --decomp diff` with
`GT_DECOMP_ONLY`, counting the calls of one of the lost functions, `func_0880A500`). Its body matches the asm word for
word (`tools/disasm`); what differs is that its calls run nested through `call_guest`, and one of them
(`func_08A9C340`, through a virtual-call chain) evidently does not behave as when the original jumps to it.
The gate compares each call's result, not what never runs afterwards, so it stayed green.
**Fix / workaround.** `func_08A9DD14` stays written but not registered. A batch's full gate is also judged by its
compared count against the previous main: a drop of hundreds is a behaviour change to bisect (`GT_DECOMP_ONLY` with
halves of the batch), not noise. Root cause of the nested-call difference not established yet.

Found: 2026-10-15 · src/game/unsorted/hot_batch_83.cpp

## Noise on distant signboards: GT's small mip levels are not the bigger one halved

**Symptom.** Laptop at 1080p after 0037: lettering on distant banners (TRD, elf) with black lines; at x4 the Gran
Turismo logo banners came out as red/blue noise, correct with `TextureLodBias=-8` (level 0 only).
**Cause.** A PSP mip level has its own size registers, and GT keeps the small levels 32 texels wide (128x128 →
64x64 → 32x32 → **32x16 → 32x8**, CLUT4/CLUT8). The decoder packed each level at its own size, while the upload
copies level n as level 0 halved n times: every level after the first odd one was read at the wrong stride and
offset. 0037 made the game pick those levels as the PSP does, which put the noise on screen.
**Fix / workaround.** lcs-recomp patch 0041: a level of another size is box-resampled to the halved size (assuming the
PSP samples a level with normalised coordinates, not verified on hardware). GPU gate x1: every race window closer to the software reference
(mean 0.086 → 0.076, 0.057 → 0.044, 0.087 → 0.075, 0.061 → 0.047, 0.091 → 0.074), dealer windows 0.022 → 0.016,
garage unchanged.

Found: 2026-10-15 · tools/patches/lcs-recomp/0041-mip-chain-own-level-sizes.patch

## The laptop spent 3 ms per frame recording even in menus: measure the windowed path, not only headless

**Symptom.** Laptop log with 0038's split: `record 3.0 ms` per frame in menus with 6 primitives, where a headless
race on the desktop records in 0.35 ms. The headless gate and `tools/gpu_perf.sh` never present to a window,
so the present path (swapchain checks, overlay, acquire) and the window-only per-frame work were never timed.
**Cause (being narrowed).** Per frame the backend asked the driver and SDL for the surface capabilities, formats and
window size (`ensure_swapchain`, round trips to the display server on X11), and every texture upload allocated, mapped
and later freed its own staging buffer (a kernel call each on an integrated GPU's driver). On the desktop with a
window those cost little; on the laptop they are suspects, not yet proven.
**Fix / workaround.** lcs-recomp patch 0042: one persistent 8 MB upload buffer reused every frame (the previous
frame's fence is waited before recording), the swapchain checks skipped while the window size is unchanged and
nothing marked it out of date (`VK_SUBOPTIMAL_KHR` sends the next present back to the full check), and
`GT_PERF_LOG` splits `record` into uploads, draws and the present pass (the three don't add up to all of it), so the
next laptop log names what is left. GPU gate x1: identical windows and pass counts to 0041.

Found: 2026-10-15 · tools/patches/lcs-recomp/0042-fixed-frame-costs.patch

## Caching decoded geometry made the GE thread slower: GT's draws are tiny, the cost is per draw

**Symptom.** 99.8 % of a race frame's vertices are byte-identical to the previous frame's, so a cache of each draw's
converted vertices and indices (keyed by a hash of its inputs, `docs/superpowers/specs/2026-10-15-gpu-geometry-cache-
design.md`) looked like half of `lists`. Built and exact (verify mode: 0 mismatches over ~1M hits/s), it measured
**slower**: two cores, race, `lists` 404 → 556 ms/s, GE wait 20 → 34 %.
**Cause.** A race draw has ~14 vertices. Decoding reads 10-14 compact bytes per vertex; a hit copies 40-byte
converted vertices out of a ~30 MB scattered table and adds a lookup. The cost is the fixed work of each of ~660,000
draws per second (~600 ns each on the desktop), not the vertices.
**Fix / workaround.** Not merged. Cut the per-draw overhead instead (descriptor copies and comparisons, per-draw
allocations, backend queries); measure any cache against `lists` on two cores before keeping it.

Found: 2026-10-15 · docs/superpowers/specs/2026-10-15-gpu-geometry-cache-design.md

## A callee can read the caller's `s0`: a decompiled constructor that leaves the entry `s0` in place mismatches on RAM

**Symptom.** Batch 84's first fast gate: `func_0880BF70` (a constructor: `func_08B28DCC(this)`, `func_089BD4DC(a1)`, `func_08869988(this + 0x30)`, tail `func_08A76AA0`) mismatched on both cases and a single-function run
(`GT_DECOMP_ONLY`) reproduced it: `RAM at 0x09C96964: original 00, decompiled A0 (306 bytes differ)`, 20,000 differing bytes in the dirty-page list, although the sequence of guest calls and their `a0-a3` were identical (a debug trace of every dispatch in both runs).
With the nested `func_08869988` installed the same bug showed as `D0` (`this + 0x30`) against `A0` (`this`).
**Cause.** The original keeps `this` in `s0` (and `a1` in `s1`) across the calls; a callee under `func_08B28DCC` (the lock created through the `0x08C7AAB0` stub) stores the caller's `s0` into a table. The decompiled function kept `this` in a C++ variable
and left `ctx.gpr[16]` at the case's entry value, so the stored word was a different one. `call_guest` starts the callee from the caller's context, so every register the original holds live across a call is part of what the callee sees.
**Fix / workaround.** Set `ctx.gpr[16]` / `ctx.gpr[17]` to the values the original keeps in `s0` / `s1` before the calls and restore the entry values before returning or tail-calling (the original restores them from its frame): `func_0880BF70`,
`func_08869988`, `func_08B1BC98`. When a mismatch has an identical call sequence, trace the dispatches of both runs (`rt.function_at` loop in `host/guest_call.cpp` and the harness loop) before reading more asm.

Found: 2026-10-15 · src/game/unsorted/hot_batch_84.cpp (func_0880BF70, func_08869988)

## A tail call into a `Void`-registered nested function leaks its `v0`: the caller mismatches on `v0` only in the full gate

**Symptom.** `func_08881C38` (tail call through a vtable slot to `func_088A599C`, `CarParameter::set_color`) was equal in all fast-gate cases and mismatched on `v0` in 3 routes of the full gate
(`original 0x1, decompiled 0x09D0B700`, case "nested 0x088A599C").
**Cause.** `set_color` is registered `GT_DECOMP_NESTED(..., Void)`: its `v0` is never compared, and in the decompiled run it leaves the entry `v0` (the object) where the original leaves 1, the `v0` of its last callee. A function that ends
with a tail call to it returns that `v0` to its own caller. `tools.contract_audit` does not follow tail calls through a vtable.
**Fix / workaround.** `func_08881C38` stays unregistered. A function that tail-calls through a vtable slot is only as exact as the callee it reaches in that case; check the nested callee named in `mismatch case: ... nested ...` before touching the caller.

Found: 2026-10-15 · src/game/unsorted/hot_batch_84.cpp (func_08881C38)

## The shared-body compare of a string release leaves its sentinel in `v0`: a function that ends with the release mismatches on `v0`

**Symptom.** Batch 86's first fast gate: `func_0899CD50` mismatched on every case with `v0: original 0x08D74FD0, decompiled 0x00000001` although every call, store and the RAM matched; the same bug hid behind
`func_08AF464C` (`v0: original 0x08CD72C0, decompiled 0x08CBF908`: a constant loaded into `v0` before a callee that sets no `v0`).
**Cause.** The copy-on-write string release `p - 0xC == D_08D74FD0 ? skip : refcount call` compares against the shared empty body with `lui v0 / addiu v0` and a `beq`; when the body is the shared one the function leaves
that address in `v0`, when it is not, `v0` holds the refcount call's answer. A decompiled function that ends with the release and only keeps the constant in a C++ variable returns the callee's `v0` or the entry one. The same goes for a
constant the original parks in `v0` before a call to a callee that never writes `v0` (`call_keep` hands the context's `v0` on, so set `ctx.gpr[2]` first).
**Fix / workaround.** `release_string` sets `ctx.gpr[2]` to the sentinel before the compare (`src/game/unsorted/hot_batch_86.cpp`); the variants that keep the sentinel in an `s` register (`release_body`) do not.
Read the register the compare uses, not only the branch.

Found: 2026-10-15 · src/game/unsorted/hot_batch_86.cpp (func_0899CD50, func_08AF464C)

## `tools.family_members --check` takes every one-line `void func_X(...) { name(rt, ctx, N); }` for a table row: a bit position in an `ext`/`ins` is not a value of the words

**Symptom.** `--check` reported `BAD func_089E18BC: argument 0 is no value of the member's words` for two accessors that differ only in the bit number (`ext a1, a1, 3, 1` / `ext a1, a1, 2, 1`).
**Cause.** The checker decodes `lui`/`li`/displacements/call targets of a member; a field of `ext`/`ins` (position, size) is not one of them, so a wrapper argument that carries it can never match.
**Fix / workaround.** A parameter that lives in an instruction field is a template argument (`flag_accessor<3u>(rt, ctx)`, not matched by the row regex), the rest (call targets, constants) stays a wrapper argument and is checked.
Also: `GT_DECOMP_DENSE=0xADDR` is inherited by `tools.decomp_gate fast/coverage` (the harness reads it), so a hot function whose compared sample misses a path can be run dense through the tool; the case budget stays 32.

Found: 2026-10-15 · src/game/unsorted/hot_batch_86.cpp (func_089E18BC)

## A registered parent swallows the compared calls of its decompiled descendants: the full gate's "compared" total falls without any behaviour change

**Symptom.** Batch 86's first full gate (46 functions registered then, `func_0880BEF8` among them): 5,012 reached with 28 of the 46 among them, i.e. 4,984 without the batch against 5,039 for main (a run of the same tree with the batch's file moved away): 56 functions
that main reaches (the destructor tree of a menu object: `func_0886A858`, `func_0886BF44`, `stride_walk` instances, `member_forward`, ...) showed `calls 0`. Bisected with `GT_DECOMP_ONLY` (the lost function plus halves of the
batch, counting its `calls` on the four menu routes: 3 per route in main) down to one function: `func_0880BEF8`, the destructor of the menu object, called once per route, installed alone made all of them 0.
**Cause.** Not a behaviour change: the destructor's single call per route is compared as a case (equal, 4/4), and everything it calls runs inside that case; a callee that is registered but not `GT_DECOMP_NESTED` is not
counted there (only the dispatcher's own calls are), so its `calls` and `compared` drop to 0 although it ran. The same shadowing hid eight destructors of the batch itself in the first fast gate (`compared 0`) until the parent was
left recompiled. With it unregistered the final tree (51 functions, merged with batch 85) reaches 5,055 in the full gate, 0 mismatches.
**Fix / workaround.** `func_0880BEF8` stays written but unregistered (its descendants stay compared, and six of the batch's destructors went from 0 to 4-8 cases). A drop of the full gate's compared total is a behaviour change
only when the lost functions are not callees of a registered function whose cases ran: list them (`main` vs the branch, per address) and bisect with `GT_DECOMP_ONLY` before suspecting the code. Possibly the same cause as
batch 83's `func_08A9DD14` (not re-checked).

Found: 2026-10-15 · src/game/unsorted/hot_batch_86.cpp (func_0880BEF8)

## A fast gate on a loaded machine "never compares" what the routes reach on a quiet one: read `uptime` before reading `never compared`

**Symptom.** Batch 87's first fast gate: 48 functions installed, 17 compared, 31 `never compared` (`calls 0`), although the batch-78 probe had reached every one of them 1-5 times on the same routes.
**Cause.** The routes are wall-clock bound (`--max-seconds`, uncapped but not unlimited): the host ran at a load average of 57 on 24 cores (an Android emulator at 1,000 % CPU beside another agent's GPU gate), so each route
reached fewer game states in the same seconds and never got to the late, rarely called functions. Nothing in the gate's output says so.
**Fix / workaround.** Check `uptime` first; when the machine is loaded run the same gate with the route times doubled (`ROUTES["fast"]` scaled in a wrapper script, race 400 / dealer 200 / garage 206 / buy 220 / options 460):
43 of 60 compared then (every function written for the batch installed), 47 of 47 after the parents were left out (next entry; one more was unregistered afterwards, so the final batch registers 46), and the sabotage needed the same doubling. Re-run at the usual times once the load is gone. A heavy job of another agent
holding `gt-heavy.lock` also delays `tools.recomp` (it takes both slots) by the length of that job: the gate waits silently (it showed no output for 40 minutes).

Found: 2026-10-16 · src/game/unsorted/hot_batch_87.cpp (the whole batch)

## Descendants swallowed by a registered parent can be registered NESTED instead of being left behind: the gate then counts them in the parent's equal cases

**Symptom.** Batch 87's first complete gate: nine destructors (`func_0886DE00`, `func_0887ED48`, `func_0889A4F0`, `func_088A11F8`, `func_088AF1D0`, `func_08BD67B8`, `func_08ABF590`, `func_08B9355C`, `func_088A23EC`) compared 0 although
the probe reaches each once per menu route. Two functions of the batch, `func_0880D564` and `func_0880D478`, destroy the same member object (a virtual slot-0 call): their cases swallow everything below, as in the batch 86 entry.
**Cause.** Same as that entry (`call_guest` into a registered function that is not `GT_DECOMP_NESTED` runs and counts nothing); here the chain is two levels deep, so leaving the two parents out made four of the nine compared
but the other five were still swallowed, now by those four.
**Fix / workaround.** The two parents stay written but unregistered; the five that only run inside their parents' cases are registered `GT_DECOMP_NESTED` (`tools.contract_audit` 0): the gate reports them as `nested in 4 equal / 0 mismatched cases`
and `sabotage` pins them, but not within its 4 rounds: 43 of 46 were detected, and the last three (all nested) were pinned by a second run that sabotaged only them with the other 43 installed (`--also`).

Found: 2026-10-16 · src/game/unsorted/hot_batch_87.cpp (func_0880D564, func_0880D478)

## A wrapper whose memory effects live in its callees shows "cases that changed memory 0" from the sample, not from the code: run it dense before unregistering

**Symptom.** Batch 88's `func_08BFA640` (the recursion of a stable sort: it only calls `func_08BFA07C` on both halves and tail-calls the merge `func_08BFA3E0`) came out of two fast gates with `compared 23, equal 23, cases that changed memory 0`
(58 calls on the routes), which the rule "a function that writes memory needs a compared case that changed memory" reads as unverified.
**Cause.** The compared calls are a geometric sample of the 58 (23 of them); the few calls whose merge actually moves elements were not in it. The function writes nothing itself, but a wrong argument of its tail call only shows when the merged data changes.
**Fix / workaround.** `GT_DECOMP_DENSE=0x08BFA640 .venv/bin/python -m tools.decomp_gate fast TAG --only ...` (the tool inherits it) compared all 58 calls: 3 changed memory, 0 mismatches, and the function stayed registered. Before unregistering a function
for "no case changed memory", check `calls` against `compared`: when they differ, run it dense first (the nine unregistered getters/setters of batch 88 had `calls` = `compared`, so dense could not help them).

Found: 2026-10-16 · src/game/unsorted/hot_batch_88.cpp (func_08BFA640)

## `tools.decomp_gate` writes to a redirected log in 8 KB blocks: a sabotage run's round summaries can show up long after the round

**Symptom.** `nohup .venv/bin/python -m tools.decomp_gate sabotage ... > out &` (batch 88: three rounds of ~7 minutes) left the output file empty for the first ~10 minutes and then showed the mismatch lines of a round whose summary line
(`sabotage round N: ...`) was still missing, although the per-route logs under `recomp/analysis/gt_diff_<TAG>*_<route>.log` were filling.
**Cause.** Python block-buffers stdout when it is not a terminal; the tool's `print`s (route lines, mismatch lines, round summaries) reach the file only when 8 KB have accumulated or the process exits.
**Fix / workaround.** Follow a long run through its route logs (`ls recomp/analysis/gt_diff_<TAG>*`, `.venv/bin/python -m tools.decomp_gate report <TAG>`), or start it with `python -u`; the summary is complete once the process ends.

Found: 2026-10-16 · tools/decomp_gate.py

## Mode 1 (constant mip level) was sampled with the automatic level on decoded textures: GT draws millions of race draws that way

**Symptom.** The GPU gate's dealer route failed 413 of 588 frame pairs (most menus with 3D cars); distant objects in the race picked smaller mip levels than the console shows.
**Cause.** A histogram of the draws' texture level mode (4 minutes of the race route) gave ~8.2 M draws in mode 1 (constant level) with offset 0, ~5.5 M of them with mipmaps on. Patch 0039 turned mode 1 into a
fixed level (`textureLod`) only for render targets sampled as textures; a decoded texture kept the automatic level plus the offset as a bias. On the PSP (and in PPSSPP and our DX12 backend) mode 1 is that level, with no
slope term: level 0 for these draws.
**Fix / workaround.** lcs-recomp patch 0043: mode 1 returns 256 + the selected level for every texture. GPU gate x1: dealer 591/591 (was 175/588); race and garage unchanged.
Not the cause of the white streaks on distant signboards (they remain with the level forced to 0): see the culling entry below.

Found: 2026-10-15 · tools/patches/lcs-recomp/0043-constant-mip-level-for-textures.patch

## The line along the bottom of the screen: a full-screen picture's next texture row is its palette

**Symptom.** At an internal scale a 1-2 px line of changing colour along the bottom edge of the black notice screens, the intro video and menus (x4: the last two rows at 24 and 72 grey on a black screen; x1 clean).
**Cause.** GT draws these pictures as a transformed 4-vertex strip from the top 480x272 of a 512x512 CLUT8 texture (`0x096AE050`, CLUT at `0x096D0060`, 16 bytes after row 272). At 1x every pixel centre samples a
texel centre, so the bilinear filter never reads row 272; at x4 the pixel centres of the last PSP row sit at v = 271.625/271.875 and blend 12.5 %/37.5 % of row 272, i.e. the palette bytes read as indices.
PPSSPP has no special case for this (its 272-row logic only limits texture hashing). Not a present-pass problem (0035 already clamps that), and not the sprite path: the draw is hardware-transformed.
**Fix / workaround.** lcs-recomp patch 0044: each batch carries the range of the texture coordinates its vertices span (affine ones only), and ge.frag clamps the sample to half a texel inside it; a side that reaches the
texture edge stays open so repeating textures still wrap. It applies only at an internal scale: at 1x a magnified draw's edge pixels sample less than half a texel inside its range and
the PSP blends its neighbours there, so 1x stays exact. x4 dumps of the dealer route: the last rows equal the rows above in every frame.

Found: 2026-10-15 · tools/patches/lcs-recomp/0044-texture-sample-inside-draw-uv-range.patch

## White streaks on distant black signboards: the hardware path never culled back faces

**Symptom.** At an internal scale GT's distant signboards (the black "GRAN TURISMO" boards along the first race) showed thin vertical white dashes on the black, and the lower panel was an opaque white
board where the software renderer shows it see-through. Forcing mip level 0 did not change it; forcing nearest filtering seemed to (a coincidence of distance: the dashes come and go with it).
**Cause.** Recolouring every texture by address left the dashes white, so no texture drew them. The hardware-transformed path (`build_gpu_hardware_transform`) only culls with `PSPRECOMP_GE_GPU_HW_CULL=1`,
off by default upstream, so the board's back face (white, in the same plane as the black front) was drawn and won the depth test along vertical lines of equal truncated depth. With the variable set, the
winding was also inverted: every front face was culled (the race showed the insides of the objects). The CPU path (`prepare_screen_triangle`) culls correctly.
**Fix / workaround.** lcs-recomp patch 0045: culling on by default (`PSPRECOMP_GE_GPU_HW_CULL=0` turns it off) with `frontFace` swapped to the winding the GE accepts. x4 dumps of the race: the
board's black is clean and the lower panel is see-through as in the software frame.

Found: 2026-10-15 · tools/patches/lcs-recomp/0045-hardware-back-face-culling.patch

## The 10-70 instruction pool of the batch-78 probe ran dry at batch 89: a probe over 71-120 instructions found two families of 56 functions that the first one could not list

**Symptom.** Batch 89's selection (the batch-78 probe of reached functions, 10-70 instructions, no VFPU, no import-stub calls) left 25 candidates: of the 1,177 functions that probe reached, 48 of 10-70 instructions were
still absent from `src/`, and 9 had VFPU and 14 called stubs from 0x08C70000. So the pool could not supply another batch of about fifty.
**Cause.** Not a tooling fault: batches 78-88 had taken the pool, and the probe only ever listed functions of up to 70 instructions (`tools.family_members --write-probe-symbols PATH --max-insns` defaults to 70).
**Fix / workaround.** A new probe (`tools.decomp_gate probe b89p`) over the 1,403 not-yet-done functions of 71-120 instructions (a scratch script made the symbol list with the same filter; the tool's `--max-insns 120` was not
run) reached 281, 264 without VFPU, stubs or register jumps, and their masked-shape clusters (`tools.shapes` signature) held two families of the SAME 75-instruction function in two register allocations (46 + 10 members, one
call per route, a table-driven registration function): one template with the table in each row, and every member compared once per route in the fast gate (`cases that changed memory 1`), but 61 of the 67 functions of the
batch are `compared 0` in the real-time full gate (all 56 members among them), so their proof is the uncapped fast gate and the sabotage. Next time probe 71-120 (or 1-120) from the start and cluster before reading by hand.

Found: 2026-10-16 · src/game/unsorted/hot_batch_89.cpp (register_table)

## A hot function that never writes in its sampled cases may never write at all: the fast gate's DENSE stays at 32 cases per route, so run the binary by hand with `--decomp-cases` before judging

**Symptom.** Batch 90's `func_08BA9498` (a vector erase, 86,623 calls over the five routes of the fast gate) and `func_08C070FC` (a vector assignment, 74 calls) came out of the fast gate with `cases that changed memory 0` (160 and 24 compared cases,
all equal). `GT_DECOMP_DENSE=0x08BA9498 .venv/bin/python -m tools.decomp_gate fast ...` (the tool inherits it, FINDINGS batch 88) still compared only 32 cases per route (160 in all) and none wrote, so it could not tell "never writes" from "the sample missed it".
**Cause.** `route_shell` runs `build/gt_native --decomp diff` with the default case budget (32 per function per route) and has no way to pass `--decomp-cases`: DENSE only chooses which calls fill that budget, which is enough for a function with 58 calls (batch 88) and not for one with tens of thousands.
**Fix / workaround.** Run the binary by hand with the same environment and a larger budget, inside the slice:
`GT_DECOMP_ONLY=0xADDR GT_DECOMP_DENSE=0xADDR LCS_UNCAPPED=1 GT_PAD="$(grep -v '^#' config/pad_routes/race.pad)" systemd-run --user --scope --slice=gt-heavy.slice -- build/gt_native --max-seconds 200 --decomp diff --decomp-cases 3000`
(about 5 minutes per route). The race route compared 3,000 cases of `func_08BA9498` (12,231 calls) and every call of `func_08C070FC` (58 on race, 4 on dealer, 4 on garage); none changed memory, so both stay written but unregistered (a registered function needs a compared case that writes).
Also: `tools.decomp_gate coverage` prints the line numbers of the file as the build compiled it; comments edited while the run is going shift them, so map each report line by function (or by the offset of the lines added above) before editing the comments.

Found: 2026-10-16 · src/game/unsorted/hot_batch_90.cpp (func_08BA9498, func_08C070FC)

## A typo in a constant on an unexercised path is invisible to the gate: `tools.literal_check` compares every literal of a batch with the function's own disassembly

**Symptom.** Batch 90's review found `func_08C4A6B0` written with the limit 0x11111111 where the asm builds 0x01111111 (`lui 0x111` / `ori 0x1111`) on a path no route runs; the fast gate, the sabotage and the coverage run were all green.
**Cause.** The gate proves what its cases execute; the coverage report lists the untaken paths but nothing forces the constants on them to be re-read, and `tools.family_members --check` reads only one-line wrapper rows (template arguments and arguments of an inner call are not rows).
**Fix / workaround.** `.venv/bin/python -m tools.literal_check src/game/unsorted/hot_batch_N.cpp` (batch 91): each `void func_X(` body's hexadecimal literals (comments stripped, values below 5 skipped) must be a value of that function's `tools.disasm` output: immediates, displacements, resolved addresses, call targets, the 32-bit value of a `lui`/`ori` pair
or of a bare `lui`. Batch 91: 52 functions, 0 missing with one manual `--allow` (a displacement 8 + 0x34 of a store through `s1 + 0x34`); two literals mutated by hand (`0x3E8E38E4` to `...E5`, `0x08C99738` to `...39`) are reported. It does not check which register or which call a value goes to: that is still the reading.
Also seen in batch 91: a function can be sampled with `calls 0` on all five routes of the fast gate although the batch-89 probe counted hits for it (`func_08B666E8`, 12 hits): a probe hit is not a promise that the dispatcher sees the call.

Found: 2026-10-16 · src/game/unsorted/hot_batch_91.cpp, tools/literal_check.py

## The delay slot of a `jal` sees the register BEFORE the call: `addu s1, v0, zero` there is the previous result

**Symptom.** Batch 91's first fast gate: `func_0899CE20` mismatched on all 11 of its cases with `Guest memory access outside PSP RAM/EDRAM at 0x00000005`, not at its own code.
**Cause.** `jal func_08A5BA08` has `addu $s1, $v0, $zero` in its delay slot (it runs before the call), so s1 is the word the function loaded into v0 earlier, not what the call returns; written as `s1 = call_set(...)` the function stored the callee's result at `u[0x20]` and a later callee dereferenced it.
**Fix / workaround.** Set the register before the call (`ctx.gpr[17] = pending;`). It was visible only because the stored word was used by a callee in the same case; a stored word nothing reads in the case would have passed. Re-read every `addu rX, v0, zero` that sits in a delay slot, the `bnel`/`beql`/`bgtzl` ones (executed only when taken) included.

Found: 2026-10-16 · src/game/unsorted/hot_batch_91.cpp (func_0899CE20)

## The side-to-side wobble: GT jitters its 3D projection by half a pixel on alternate frames

**Symptom.** On the laptop (a 15 s screen recording, 60 fps, time trial with the car stopped) the whole 3D scene jumped back and forth between two positions frame after frame (±1-2 px horizontally and 2 px vertically at 1080p) while the HUD stayed still.
**Cause.** Not the presentation and not the viewport (both framebuffers use the same viewports and the same present size). Logging the projection of the first perspective draw of each list on the race route: the lists drawing into the framebuffer at VRAM 0 carry `P[8] = 1/480 = 0.0020833` and `P[9] = 1/272 = 0.0036764`, the ones drawing at 0x44000 carry 0 — half a pixel in both axes, every other frame. GT's temporal anti-aliasing: the PSP's slow LCD blended the two pictures into one. The software renderer draws it too (it is in the game's matrices).
**Fix / workaround.** lcs-recomp patch 0048: the hardware transform and the CPU vertex decoders drop exactly that offset (`projection_without_temporal_jitter`, only `|P[8]| = 1/480`, `|P[9]| = 1/272` on a perspective projection) unless `[Rendering] KeepTemporalJitter=true` (`gt_native` always keeps it, so the differential gate is unaffected); `tools/gpu_gate.sh` keeps it, to stay comparable with the software reference (GPU gate x1 unchanged: race 344/943, dealer 488/488, garage 476/476). x4 dumps of the start grid (camera almost still): consecutive-frame differences alternate high/low with the jitter (5.1 2.8 2.7 6.3 2.9 4.7 …) and grow smoothly without it (1.8 1.8 1.9 1.9 …).

Found: 2026-10-16 · tools/patches/lcs-recomp/0048-drop-temporal-jitter.patch

## The 71-120 pool ran dry at batch 93: a probe over 121-170 instructions reached 192 more functions, and `tools.shapes --skeleton` joined the register allocations the masked shape kept apart

**Symptom.** After batch 92 the batch-89 probe had 80 reached functions left without an active registration; the ones not yet written are VFPU, call the import stubs or jump through a register, are float-heavy, write no memory of their own or are tangled (the head comments of batches 89-92 say which, function by function), so only `func_08B0ACDC` could be written. `tools.family_members --list --any-template` over a probe of the next size class found one family (3 members).
**Cause.** Not a tooling fault: batches 89-92 took the pool (the same thing the batch-89 entry says for 10-70). The masked shape (`tools.shapes`) keeps registers, so one function compiled into two register allocations is two clusters.
**Fix / workaround.** `tools.family_members --write-probe-symbols FILE --max-insns 170` (filtered to 121-170: 557 not-done functions) + `tools.decomp_gate probe b93p --symbols FILE` reached 192 (all five routes, about 10 minutes of routes). Comparing instruction kinds only (new `tools.shapes --skeleton`, 3 tests: registers, immediates and branch offsets ignored; R-type function field, REGIMM rt and COP1 format kept) found seven families of two or more reached functions
(`tools.family_members --list --any-template` had found one): 26 of the batch's 44 registered functions are instances of nine templates (the same 154-instruction parser four times, a 134-instruction flag handler in two shapes with two more variants each, a counted-holder assignment twice, and a vector fill-insert twelve times with different element sizes and allocators, sharing `fill_insert_grow`). Next time probe 121-170 (or everything up to 170) from the start and cluster with `--skeleton` before reading by hand.

Found: 2026-10-16 · src/game/unsorted/hot_batch_93.cpp, tools/shapes.py

## A callee reads an argument register the C++ never passes: it sees the value the C++ context holds, not the one the original had

**Symptom.** Batch 93's first fast gate: the four members of `scan_block` faulted on every case (`Guest memory access outside PSP RAM/EDRAM at 0x0000000E`, 0x11, 0xD) and `func_08896780` on 0x105. The faults were not in the function: the virtual slot called after the loop's `bne` read `a1` = the stream (set in the `bne`'s delay slot, `addu a1, s2`), and `func_0892BB10` / `func_0892B968` return `[a0 + 0x260] + k` with `a0` = `this[0x6C]`, loaded 30 instructions earlier and never written again.
**Cause.** `call_set(rt, ctx, addr, {a0})` passes what the call site's own instructions set; a register the original left set by an earlier instruction (a delay slot, a load, an earlier call) is whatever the C++ `ctx` holds, which is the value of a different earlier `call_set`. Only the paths the routes take show it.
**Fix / workaround.** For every call that passes fewer than four arguments (and every virtual call), read the head of the callee (`tools.disasm CALLEE | head -20`) for reads of `a1`-`a3`/`t0`-`t3` before they are written, and pass them. A scratch script that compared the number of arguments of each literal call with the callee's reads found one more on a path no route runs (`func_08BF9B6C` takes the end of the range as `a2`; the caller of a never-compared native passed two arguments) and flagged two false positives that were correct (a callee that spills `a1`-`t3`
to the stack).
Also seen: a function that ends with a void callee returns the `v0` the original had at that call, which can be an unrelated `sll v0, s3, 2` between the previous call and it (`func_08BFB68C` returned the destination of the previous call, the original `tail << 2`): the first gate caught it as `v0: original 0x0, decompiled 0x094AD1D4`.

Found: 2026-10-16 · src/game/unsorted/hot_batch_93.cpp (scan_block, func_08896780, args_to_vector, fill_insert_scalar)

## A disassembly view with the callee-saved reloads hidden also hides a real `lw $s0, 4($sp)`: `tools.sp_loads` lists the ones to read

**Symptom.** Batch 94's first fast gate with `func_08A1F328`: both compared cases of each menu route ended `decompiled run faulted: Guest memory access outside PSP RAM/EDRAM at 0x13990043` (0x1398F983 in the next run), not inside the function's own code; the other 34 functions of the batch passed the first time.
**Cause.** The functions were read through a scratch view of `tools.disasm` that dropped every `lw $sN/$fp/$ra, off($sp)` and `sw` of them to skip the prologue and the epilogues. At 0x08A1F3E0 `lw $s0, 4($sp)` is not a restore: `func_08A1EC18(.., sp + 4, ..)` stores a new object there and the next calls (func_08AF771C, func_08AF7B0C, func_08A44D9C) work on it, while the C++ kept the argument object in `s0`.
**Fix / workaround.** `tools.sp_loads` (new, 3 tests) lists the `lw $sN/$fp/$ra, off($sp)` of each function of a batch file whose register was not saved to that offset; on the 35 functions of batch 94 it found this one and 11 loads the C++ already models (the string data pointers re-read after a call in `parse_floats` and `func_089AF6A0`). Run it with `literal_check` before the first gate. A gate would not have found a hidden load on a path no route runs.

Found: 2026-10-16 · src/game/unsorted/hot_batch_94.cpp (func_08A1F328), tools/sp_loads.py

## The GE's per-draw cost was mostly redone state: a revision and a quad-strip fast path cut it by half

**Symptom.** On two cores the GE thread spent ~730 ns per draw (~420 ms/s in a race), and the game thread waited for it 28 % of the time; on the laptop, 30-50 frames/s skipped and audio dips.
**Cause.** GT's executor passed no state revision, so the renderer's revision-keyed caches never hit: every draw rebuilt the 352-byte descriptor, the lighting, the hardware transform, ran 3-4 texture-map lookups and 7-9 backend locks — while before 97 % of race draws only the texture level 0xC8 (or nothing) changed, and 94 % of the draws are textured quad strips of at most 8 vertices.
**Fix / workaround.** Two steps (spec `docs/superpowers/specs/2026-10-16-ge-fast-path-design.md`): `host/ge_state_revision.cpp` + lcs-recomp patch 0046 (the caches hit; ns per draw 730 → 574), and patch 0049, a fast path for the quad strips on a revision hit (→ 372 ns, lists 252 ms/s, GE wait 12 %). Both have byte-for-byte verify modes (`GT_GE_REVISION_VERIFY`, `GT_GE_FASTPATH_VERIFY`) and sabotage runs that the verify caught. Pitfalls met on the way: struct copies do not keep padding (compare member-wise, build into zeroed bytes); a matrix data register is a stream (bump on every write); the content signature is set only on the draws that re-check a texture, so the verify compares the texture keys it produces, not the signature itself; A/B runs of the same route drift to different scenes, so compare ns per draw, not ms/s. What the fast path assumes (review of #225): a texture's content does not change during a list without a noted write (GT rewrites its glyphs through 0xEA, which notes the write and bumps the revision; a CPU write to a texture a running list samples would need a GE sync), and it only runs where the software raster is skipped unconditionally. Fast draws are not counted in `GT_GPU_STATS`'s per-draw report (draw_calls, blend stats); `game_draw_calls` and the perf log's ns per draw do count them. The verify ran on the race, dealer and garage routes only.

Found: 2026-10-16 · tools/patches/lcs-recomp/0046-draw-state-revision-caches.patch, 0049-ge-fast-path-quad-strips.patch

## A backend entry of its own for the fast path was slower: measured and dropped

**Symptom.** After 0049 the backend's general accumulate call was still the top function of the GE thread (11.5 % of samples, two cores, race). A dedicated entry for the fast draws (one lock, strip indices written directly, the render-target lookup once per revision, merging by revision instead of comparing 352 + 180 bytes) measured slower: 300-334 vs 286-290 ns per draw, two interleaved runs each.
**Cause.** Merging by revision alone made more batches (the general path's first draw of each revision could not be joined: recording +11 %); with the general merge test as fallback it was still no faster: the compares and the lock it removed are not where the time goes.
**Fix / workaround.** Not merged (2026-10-16). Measure first: `tools.thread_cpu --name gt_play` shows the CPU per thread (the GE thread is named `gt-ge`; the game thread keeps the process name): on two desktop cores in a race the GE thread is ~47 % and the game thread ~35 % of a core.

Found: 2026-10-16 · tools/thread_cpu.py

## A string release that finds the shared empty cell leaves the `v0` the asm held, and a `lui v0` / `addiu s1, v0` pair leaves only the high half there

**Symptom.** Batch 95: eight functions end, or run to a point with no call after it, with the string-cell release sequence (`beq data - 0xC, D_08D74FD0` skips `func_08B60804` / `func_08B8542C`). When it skips nothing is called, so the function returns the `v0` the instructions before it left, and `v0` is compared (`ReturnKind::Word`). Nothing in `tools.disasm` says which constant that is.
**Cause.** The asm builds the shared cell's address in `v0` before the compare: `lui v0, 0xA` then either `addiu v0, v0, -0x7530` (v0 = 0x08D74FD0: `func_08A233B0`, `func_08A31244`, `func_08A26744`, `func_08A26940`) or `addiu s1, v0, -0x7530` (`func_08A6E974`: v0 keeps only the high half). `tools.disasm` prints the pair with its resolved address ([HI] / [LO] = 0x08D74FD0), so the half is invisible; the recompiled unit shows it (`recomp/generated`, label L_08A6EA24: `ctx.gpr[2] = (2263u << 16u)`, 0x08D70000). The vector writers (`func_08BEFA18` and its two siblings) leave 0x08CCD990 in `v0` after the single element for the same reason.
**Fix / workaround.** Set `ctx.gpr[2]` to what the asm holds before `release_cell` (a call inside it overwrites it, so only the skip path keeps it) and read the constant from the generated unit (`grep -n "^L_<address>:"`), not from the annotated pair; `tools.literal_check` reports 0x8D70000 as missing, so it is an `--allow` entry. The gate confirmed the constants: `release_cell`'s skip and release arms both ran in the compared cases of the batch with `v0` equal.

Found: 2026-10-16 · src/game/unsorted/hot_batch_95.cpp (func_08A6E974, func_08A233B0, release_cell)

## The 121-170 pool ran dry at batch 95: 27 of the 111 left were writable, and a 171-230 probe reached 104 functions and one family of five

**Symptom.** After batch 94 the b93p probe still had 111 reached functions without a `func_X` in `src/`; `tools.shapes --skeleton` finds no cluster among them and what is left is jump tables, recursion, tangled likely-branch code, float code, imports that block and units made of several tail-called blocks. Batch 95 wrote 31 of them (27 registered) by reading, one by one.
**Cause.** Not a tooling fault: batches 89-94 took the cheap part of the pool (the same thing the batch-89 and batch-93 entries say for 10-70 and 71-120).
**Fix / workaround.** `tools.family_members --write-probe-symbols FILE --max-insns 230`, filtered to 171-230 (348 not-done functions), `tools.decomp_gate probe b95p --symbols FILE` reached 104; `tools.shapes --skeleton` found one family with reached members: five copies of a 182-instruction hinted insertion into a string-keyed red-black tree, equal except for two callees (their own unique-position search and node insertion), so one body and five table rows, `tools.family_members --check` reading the rows. Its (word, string)-keyed sibling (`func_08C34C58`, 45,104 calls) shares no skeleton and was read separately. Next time probe 231-300 from the start, or everything above 170, and cluster with `--skeleton` before reading by hand.
Also new: `tools.arg_reads` (5 tests) lists the calls that pass fewer argument registers than their callee reads (the batch-93 stale-argument bug, found by a scratch script then): six in this batch, all harmless; the scan is by address order, so each line is a place to read the callee's head.

Found: 2026-10-16 · src/game/unsorted/hot_batch_95.cpp (hinted_insert), tools/arg_reads.py

## A `j` forwarder hides the argument registers of its target: `tools.arg_reads` read only the stub and printed nothing

**Symptom.** Batch 96's `func_08AD6EBC` came out of its first fast gate with `compared 98, equal 0, mismatched 98` (`RAM at 0x093EDF00: original 00, decompiled 55 (60 bytes differ)`), although the C++ matched the asm line by line and `tools.arg_reads` was clean. The 60 bytes were the first elements of the array the function fills (`0xFFF85555` over them).
**Cause.** Its last call, `func_08AD6A00(begin, end)`, is a two-instruction forwarder (`j func_08C3E4E8`) of a partial sort `(first, middle, last)`; the original still held `last` (the cursor) in a2 when it made the call, the C++ passed two arguments and the sort saw whatever a2 held in the context (a stack address), writing its heap bookkeeping into the vector. `tools.arg_reads` scanned only the forwarder's own two instructions, which read no register.
**Fix.** The call passes `{begin, end, cursor}`; `tools.arg_reads` now follows a callee of at most 8 instructions that ends in `j target` to the target (minus the registers the forwarder writes first; 3 tests) and flags the old two-argument call. The other forwarders of the file (`func_08A06E94`, `func_08A06EC8`, `func_08AD5EC8`, `func_08AD5ED0`, `func_08B344E0`, `func_08B4E9D4`) read nothing past the arguments the calls pass. A function whose first gate mismatches on every case and whose C++ looks right: read the callees' callees.

Found: 2026-10-16 · src/game/unsorted/hot_batch_96.cpp (func_08AD6EBC), tools/arg_reads.py

## The v0 a function returns can be the constant of a test, not of a computation: `andi v0, v1, 0x20` before a last `jal`, `addiu v0, zero, 2` in a loop bound

**Symptom.** Two of the 24 functions of batch 96's second fast gate mismatched on v0 only: `func_089230A4` (original 0, decompiled the previous call's v0) and `func_0895C140` (original 2, decompiled a stack address), both registered as Word.
**Cause.** Neither v0 is a result. `func_089230A4` ends with `jal func_08B4E9D4`, a forwarder that sets no v0, so its v0 is whatever the instruction before the last branch left: `andi v0, v1, 0x20` (zero, because the branch around the 0x20 block was taken). `func_0895C140` ends with a loop that tests `bne s2, v0, ...` after `addiu v0, zero, 2`, so every exit leaves v0 = 2. The C++ left the v0 of the last guest call.
**Fix.** The C++ sets `ctx.gpr[2]` to the constant the test leaves (`= 0` in the not-taken arm, `= 2` after the loop). A Void registration would not have seen it; a Word one saw it on the first gate. For every Word function read the last three instructions of each exit for a `slti/sltiu/andi/xori/addiu v0` before the last `jal` or the final `bne`.

Found: 2026-10-16 · src/game/unsorted/hot_batch_96.cpp (func_089230A4, func_0895C140)

## `--decomp on` froze at ~20 s of the race route: call_guest could not resume mid-function, and a stopped runtime answered 0 forever

**Symptom.** With every decompiled function installed (`gt_native --decomp on`, race pad route), the run stopped printing `[perf]` lines after ~20 s and never reached its `--max-seconds`; the main thread sat at 100 % inside `func_08A63F1C`'s loop (batch 83), which calls the script interpreter step `func_08A63C5C` until the stack shrinks. Bisecting with `GT_DECOMP_ONLY` (13 runs) isolated `func_08A63F1C` alone; its C++ matches the asm, and the gate passed it (only 10 of its 624 calls are comparable: it is reentrant, and 2 block on an LwMutex).
**Cause.** Two faults in `gt::call_guest`, the loop that runs guest code for decompiled callers. (1) A callee that blocked (LwMutex contention in `func_08ACB1BC`) resumes at its return address `0x08A1CFD4`, mid-function: the dispatcher finds that pc through the generated unit that holds it, `call_guest` only through `function_at` (function starts), so it stopped the runtime with "no function at 0x08A1CFD4". It also ran no scheduler boundary, so virtual time never advanced and a guest loop polling another PSP thread (`jal func_08ACB1BC; bnez v0` → 50 M steps, "or no return") never saw it progress. (2) After the stop every `call_guest` returned 0 at once; a decompiled loop that waits for its callee's progress spun forever, and the stop reason (printed only when the dispatcher returns) never appeared — an error disguised as a hang.
**Fix.** lcs-recomp patch 0050 exposes `Runtime::dispatch_function_at` (unit first, as the dispatcher) and `Runtime::dispatch_boundary` (the per-dispatch scheduler boundary); `call_guest` uses both. A `call_guest` on an already stopped runtime throws `gt::GuestStopped`, which the decomp trampoline and `fiber_main` absorb, so the dispatcher ends the run with the real reason. Tests: `guest_call_tests` (a pc inside a generated unit, the boundary per dispatch, the throw) and `fiber_tests` (the fiber absorbs it), each seen failing first. The race route with all functions then runs its 60 s and stops on the wall clock.
**Open (resolved 2026-10-19: see the two entries at the end of this file).** With `--decomp on` the import trace leaves `--decomp off`'s at import 4,406 (two `off` runs are identical over 200,000 imports) and the route no longer reaches the race in 60 s. Not shown to be a decompilation fault: `call_guest` counts its steps as dispatches while the recompiled code chains calls inside a unit without counting them, so preemption lands elsewhere and the thread order changes. The differential gate (`--decomp diff`) is unaffected; `--decomp on` fidelity is its own question.

Found: 2026-10-16 · host/guest_call.cpp, host/fiber.cpp, host/diff_harness.cpp, tools/patches/lcs-recomp/0050-dispatch-entry-points-for-host-loops.patch

## A decompiled function that calls `sceRtcGetCurrentClockLocalTime` itself was "not comparable" in every case until the import was recordable

**Symptom.** Batch 97's `func_08812CEC` (a clock window that calls the import stub `0x08C7B018` on its own stack buffer) came out of the first fast gate with `compared 0, not comparable 17` and `first not comparable: original: import stub 0x08C7B018 (sceRtc::0xE7C27D1B)`.
**Cause.** The harness runs an import twice only when it is replay-safe (`kReplaySafeNids`) and records it once otherwise (`kRecordableNids`); a third kind is refused inside a case. It was in neither list. (`rtc_now_ticks` is a fixed start date plus the virtual time, deterministic and read-only, so replay-safe would have worked too, like `GetSystemTimeLow`; recording is also valid.)
**Fix.** `{0xE7C27D1B, 0x01}` in `kRecordableNids` (host/main.cpp): reads a0, writes the 16-byte date through `GuestMemory`, never switches threads. `func_08812CEC` then compared 17 of 17 equal. The other imports that block (`sceKernelWaitSema` 0x08C7AA20, `sceKernelWaitEventFlag` 0x08C7AA10) are still refused: `func_08AF0B78` (a ring-buffer read that waits on a semaphore every call) is not comparable in 89 of 89 cases and `func_08AEB4CC` in 88 of 99, so both stay unregistered.

Found: 2026-10-16 · host/main.cpp, src/game/unsorted/hot_batch_97.cpp (func_08812CEC, func_08AF0B78, func_08AEB4CC)

## A once-only initialiser that runs inside another decompiled function's case shows `calls 0`: register it `GT_DECOMP_NESTED`

**Symptom.** `func_08B610C0` (called once, from a static-constructor chain) was compared 1 of 1 equal when it was the only installed function (`GT_DECOMP_ONLY=0x08B610C0`) and `calls 0` as soon as `func_08B5BB0C` (the function whose static initialisation reaches it) was installed too, in all five routes.
**Cause.** With `func_08B5BB0C` installed the call happens inside one of its cases; a nested call is not counted in `calls`/`compared` unless the callee is registered nested, in which case it runs decompiled in the decompiled run and is counted in `nested in N equal cases`.
**Fix.** `HOT97N` (= `GT_DECOMP_NESTED`) for `func_08B610C0`: the run reports `nested in 1 equal / 0 mismatched cases`. The return contract is fine for nesting: `tools.contract_audit` lists no caller that reads a register the function leaves differently (it sets v0 / v1 like the original). Before unregistering a function for `calls 0`, install it alone once: `GT_DECOMP_ONLY` shows whether another installed function swallows its calls.

Found: 2026-10-16 · src/game/unsorted/hot_batch_97.cpp (func_08B610C0)

## A function whose tail callee reads uninitialised stack cannot be proven: the new elements of a vector were filled with the dead stack of earlier calls

**Symptom.** Batch 97's `func_08B04D98` (builds an object of seven vectors and tail-calls `func_08B039F8` → `func_08B05DC4`) mismatched on all 11 compared cases of every route, `RAM at 0x093FDC08: original A0, decompiled 00 (3876 bytes differ)`, with or without the tail call replaced by a `call_set`. Every store, call and argument of the C++ matches the asm; the allocator's bookkeeping words (`0x08D69338`) also differ, and the differing bytes are records of 0x70 bytes that contain the `out` pointer and return addresses (`0x08C4A630`).
**Cause (inferred).** `func_08B05DC4` grows the vector at `object + 0xC8` with `func_08C4C0A0(vector, position, count, sp + 0x20)`, where `sp + 0x20` is an element of the callee's own frame that nothing initialises: the new records are copies of whatever the earlier calls left there (saved registers, return addresses). The decompiled function does not reproduce dead-stack spills (`docs/agents/decomp-workflow.md`), so the two runs fill the records differently.
**Fix.** None: the function stays written and unregistered (commented `HOT97` line). A function whose callee builds elements from an uninitialised temporary has no deterministic result to compare; before reading such a function look for a `jal` whose last argument is `sp + N` in a callee that never stored it.

Found: 2026-10-16 · src/game/unsorted/hot_batch_97.cpp (func_08B04D98)

## A callee that reads a float argument register is not covered by `tools.arg_reads` or `tools.literal_check`: draft code passed the wrong f12 and a hex-less float constant (25.0f) as 100.0f

**Symptom.** Batch 98's first gate: `func_0894A15C` mismatched 16 of 20 cases (`RAM at 0x093E1D90: original DF, decompiled CD`, a float at A + 0x38) and `func_0880E6EC` 8 bytes of a window cell (`original 41, decompiled 42`). Both came from a draft that had never been gated.
**Cause.** (1) `func_08949B04(index; f12)` reads `f12` (a clamp of the float `A[0x30]` that the caller loaded into f12 earlier); the C++ called it with `call_set`, so the callee saw whatever f12 the context held. `call_guest` runs the callee on a copy of the context, so nothing carries over but v0/v1/f0. `tools.arg_reads` follows only the integer argument registers (a0-a3, t0-t3). (2) The cell width constant is `0x41C80000` = **25.0f**, written as `100.0f`; `tools.literal_check` checks only hexadecimal literals, and decimal float literals are invisible to it.
**Fix.** `call_setf(..., {f12})` for the callee and 25.0f. Rule: for every guest call in a float function read the callee's head for `$f12`-`$f19` uses and pass them; check each decimal float literal against the asm constant by hand (`0x41C80000` = 25.0f, `0x42C80000` = 100.0f, `0x41A80000` = 21.0f, `0x41B00000` = 22.0f).

Found: 2026-10-19 · src/game/unsorted/hot_batch_98.cpp (func_0894A15C, func_0880E6EC)

## Pool: reached functions of 22-120 instructions that no batch had registered (batch 98 probe `b98s`)

Probing every unregistered function of 20-120 instructions (7,866, `tools.decomp_gate probe b98s --symbols FILE`, 4 minutes) found 43 that the five routes call, among them hot float and table-search functions (`func_088C4BB0` 16,086 calls, `func_088C50D4` 23,102, `func_08977904` 46,257, `func_089C54B8` 60,047). The ones left out are VFPU (`func_08B53D2C` 7.2 million calls, `func_08B54D28`, `func_08B55218`, `func_08B565F8`, `func_089A900C`), reach `sce*` imports (`func_08ACB3B4`, `func_08B31AB4`, the `func_08B8443C` / `func_08B84564` family) or work on 64-bit values (`func_08B6728C`, `func_08B66E88`). Earlier probes covered only 121-230 and 231-300 instructions; probe the lower band again when the larger pools run dry.

Found: 2026-10-19 · batch 98

## "The address does not appear in src/" is the wrong filter for the pending pool: it hides every function that is only called by decompiled code (batch 99 found 463 reached functions of 20+ instructions that way)

**Symptom.** Batch 98's probe listed 43 reached unregistered functions of 20-120 instructions. Batch 99's probe (`b99p`: `tools.family_members --write-probe-symbols FILE --max-insns 420`, then `tools.decomp_gate probe b99p --symbols FILE`, 14,157 recompiled functions, about 6 minutes for five routes) found 668 reached, 463 of them of 20 or more instructions, many of them hot: `func_08B58874` (9.7 million calls over the five fast routes), `func_08B5596C` (8.1 million), `func_08B52578` (1.7 million), `func_089A932C` (0.9 million), `func_08B6D564`, `func_08C20B4C`, `func_089DA5C0`, `func_08B49D98`. None of them was registered, but several had been skipped by earlier batches only because their address already appeared in `src/` (as a `call_set` target or in a comment).
**Cause.** "grep the address in `src/` first" also matches the functions a decompiled caller merely CALLS; those still run recompiled. The test that means "already decompiled" is a `void func_XXXXXXXX(` definition or a registration line (`NAME(0xADDR, …`, commented ones included, they were read and left on purpose).
**Fix.** Filter with those two patterns (see `decomp-workflow.md` § Picking candidates). What is left after batch 99 (reached, 20 or more instructions, not written): about 430 functions; the hottest ones are VFPU code (`func_08B53D2C` 8.4 million calls, `func_08B54D28`, `func_08B55218`, `func_08B565F8`, `func_089A900C`), copy-on-write string code (`func_08B8634C` 1.4 million, `func_08B8A4C0`, `func_08AACAF8`, `func_08A32F9C`), soft-float / 64-bit code (`func_08B6EF68`, `func_08B66E88`, `func_08B6728C`), lock-and-import code (`func_08AEFFE0`, `func_08AEC210`, `func_08AF0508`, `func_08B14A18`, `func_08B2BFDC`, `func_08B2BF20`) and a 0x6C0-byte-frame decoder (`func_08B20DB0`).

Found: 2026-10-19 · batch 99

## A virtual call whose callee leaves `v0` alone hands the vtable (or the function address) on as the caller's return value

**Symptom.** Batch 99's second gate: `func_0886AAA4` mismatched `v0: original 0x08CBFA00, decompiled 0x09DB0450`.
**Cause.** The function ends with a loop of `lw v0, 0(s0); lw v1, 0x14(v0); jalr v1`: at the call `v0` holds the vtable and `v1` the slot's function. The slot's callee is a setter that returns without writing `v0`, so the original returns the vtable address. `call_guest` starts the callee from the context, so a `call_set` on the slot's function left whatever `v0` the earlier call had produced.
**Fix.** `call_virtual(object, offset, args)` sets `v1 = vtable`, `v0 = function` (the `lw v1, 0(obj); lw v0, off(v1); jalr v0` shape; other register shapes are set by hand: `jalr t2` leaves `v0 = vtable`) before the call. Rule: when an indirect call can be the last thing that writes `v0` (the function's return value, or a branch condition that tests it), give `v0`/`v1` the values the compiler's address computation left there.

Found: 2026-10-19 · src/game/unsorted/hot_batch_99.cpp (func_0886AAA4; applied to every virtual call of the batch)

## The laptop's slow GE was its power profile: power-saver caps the 5850U at 1.9 GHz

**Symptom.** On the laptop (Ryzen 7 PRO 5850U) the race skipped 7-9 frames/s, the GE thread ran at 78-83 % of a core (~690 ns per draw) and the game waited for it 29 % of the time. The GPU spent only ~2.1 ms per frame.
**Cause.** The `low-power` / `power-saver` platform profile caps the CPU at 1.9 GHz (`lscpu`: max 1901 MHz). In `performance` (max 4.5 GHz) the same build runs ~290 ns per draw, waits 5 % and skips 0.3 frames/s. The GPU was never the limit.
**Fix / workaround.** None in code: lcs-recomp patch 0051 cut the per-draw cost a further 3-5 % (spec 2026-10-19). When a laptop report says the GE is slow, check `cat /sys/firmware/acpi/platform_profile` and `lscpu | grep MHz` first. A race measured in power-saver and one in performance are different machines.

Found: 2026-10-19 · laptop measurements over SSH (docs/superpowers/specs/2026-10-19-ge-backend-per-draw-cost-design.md)

## A setjmp cannot be diff-tested: it saves the harness's sentinel as the return address, and the later longjmp jumps to it outside the case

**Symptom.** Batch 100's first fast gate stopped every route after 3 compared cases: `Unsupported Allegrex instruction 0x00000000 at 0x0BAD0004: diff harness sentinel reached without a pending continuation`.
**Cause.** `func_08B7B2E4` stores s0-s7, sp, fp, ra and f20-f31 in the caller's buffer. Inside a case `ra` is the case's sentinel, so the buffer keeps the sentinel; the game's later `longjmp` (`func_08B7B34C`) restores it and returns into a sentinel whose case is long over. Bisected by running the batch halves with `GT_DECOMP_ONLY` (one function alone: clean).
**Fix / workaround.** Leave setjmp-style functions recompiled (the HOT100 line is commented with this reason). A route-level stop with an "Unsupported instruction at 0x0BAD…" is a registered function that leaks the sentinel into guest memory: bisect the registrations, do not look at the arithmetic.

Found: 2026-10-19 · src/game/unsorted/hot_batch_100.cpp (func_08B7B2E4)

## Reached by the probe is not verifiable: of 40 written functions of the b100p pool only 11 had a compared case that changed memory

**Symptom.** Batch 100 wrote 40 reached functions (probe `b100p` over the 14,121 unregistered recompiled functions: 638 of 20 or more instructions reached) and could register 11. Ten reach `sce*` imports in every case (compared 0, all not comparable: the `func_08B100D0` family that builds a 0x3C-byte object, `func_089C5BB8`, `func_08ACEB40`, ...). Eighteen were compared (up to 3,000 cases with `GT_DECOMP_DENSE`) but only on their empty paths: the array fills `func_08BE6D44` / `func_08BE6674` / `func_08BE834C` (805 / 352 / 192 dense cases, no dest or count 0), the range copies `func_08C2B76C` (3,000 cases), `func_08C15E8C`, `func_08C4B3C0`, the vector assignments `func_08C07E24` / `func_08C070FC`, `func_08AF2D20`, `func_08872E18`.
**Cause.** The routes call the container helpers with empty containers (a probe hit count says a function runs, not that its body does).
**Fix / workaround.** Read the coverage output (`tools.decomp_gate coverage`) before registering: "regions never run" over the whole body means the compared cases prove nothing. More routes (a race with several cars, the replay and photo modes) are what these need, not more code.

Found: 2026-10-19 · batch 100

## After 100 batches the hottest unwritten reached functions are 2-instruction tail jumps and getters, and a size cut-off hid them

**Symptom.** Batches 99-100 took reached functions of 20 or more instructions and kept running into pools that only ran empty paths. Batch 101's probe (`b101p`, 13,968 unregistered recompiled functions of at most 300 instructions) ranked by calls shows the real leftovers: `func_08B4B864` (134,690 probed calls, `j func_08B4B7B4` with a delay-slot move), `func_08B77BF4` (97,882), `func_08B4BAA8` (86,154), `func_08C31304` / `func_08C3131C` (the same with a sign extension of `a1`), plus getters and setters. All of them compared in the first fast gate.
**Cause.** The earlier pools were cut by size (20+ instructions) and by "stores to memory", which drops forwarders and pure getters. A function with no stores of its own is fine for the gate: the rule is a memory-changing case only for functions that write memory.
**Fix / workaround.** Rank the probe by hits and a static filter instead of by size: a `jal` or `j` target at or past the end of `.text` (0x4767DC in ELF terms) is an import stub, and walking the callees three to five levels marks the wrappers that reach one. In batch 101 the walk marked three of the five functions that compared 0 (`func_08AC3308`, `func_08AD08A4`, `func_08AD0974`); the other two (`func_08ABC9D0`, `func_08ABCC1C`) end in `jr t9` through a vtable slot, which a static walk cannot see, so those still need the gate. Allocator wrappers (`func_0892BF7C` calls `func_08B6461C`) are marked too but compared fine: the lock imports are replay-safe. Where the tail stub's callee returns a pair, register it as `DoubleWord` (`tools.contract_audit` lists the callers that read `v1`: `func_08B6E268`, `func_08B77BF4`, `func_08BBC08C`).

Found: 2026-10-19 · batch 101

## `tools.family_members --check` calls two sibling wrappers BAD when one loads its constant with `addiu` and the other with `addu $zero, $zero`

**Symptom.** `func_0885E794` and `func_0885E7B8` differ only in a1 = 1 versus a1 = 0. Written as `void func_0885E7B8(...) { forward_flag_to_child(rt, ctx, 0u); }` the check printed `BAD func_0885E7B8: its words do not decode to the same sequence of values as the other rows of the wrapper` (the 0 comes from a register move, the 1 from an immediate).
**Cause.** A wrapper row is any function whose body is one call with literal arguments; the check decodes the argument values from the member's own immediates, and a move from `$zero` has none.
**Fix / workaround.** Set the register in the function (`ctx.gpr[5] = 0u;`) and let the shared helper read it, so the body is no longer a one-call row. Not a bug in the decompiled code: the gate compared both.

Found: 2026-10-19 · src/game/unsorted/hot_batch_101.cpp (func_0885E794 / func_0885E7B8)

## `--decomp on` does not always reach the race on the race route: the outcome is not deterministic, so it cannot be bisected yet

**Symptom.** With every decompiled function installed (`gt_native --decomp on`, race pad route), the run stayed in a menu (guest thread ~90 % asleep) for 200 s, where `--decomp off` reaches the race at ~45 s. The full list reproduced it three times in a row.
**Cause (not found).** Bisecting with `GT_DECOMP_ONLY` (criterion: some 5 s window under 40 % vblank sleep within 120 s) gave no single culprit. Each half of the list ran fine alone, the halves together got stuck, and a minimal-set search wandered. Re-running two sets with known outcomes then flipped one: the half that got stuck reached the race twice in a row. Whether the route reaches the race with many functions installed depends on timing. `call_guest` counts every guest step as a dispatch, which moves the preemption points and changes the PSP threads' order (see the `--decomp on` freeze entry). The pad route presses buttons at fixed vblanks, so a menu that opens a few frames later misses a press.
**Fix / next step.** Done 2026-10-19: the routes wait for the game (`WAIT:seek`, host/pad_sequence.hpp), and the real causes were three decompiled functions that dropped `$f0` / `$v1` (see "`--decomp on` showed black screens and then died ..."); the trace divergence is the scheduler's dispatch clock, not a fault. The differential gate (`--decomp diff`) was never affected.

Found: 2026-10-19 · scratch bisection scripts over host/gt_native (`--decomp on`, `GT_DECOMP_ONLY`)

## Frames skipped with the game 80 % idle on a slow CPU: GT's second vblank wait counted as "host late"

**Symptom.** On the laptop in power-saver (1.9 GHz), gt_play skipped 7-14 frames/s in menu and race windows where the guest thread slept 75-80 % of the time and barely waited for the GE (2.5 %).
**Cause.** GT waits for each vblank from two threads in the same guest instant. The first wait sleeps until the vblank's real time; the second targets the same vblank, already past, so it always arrives "late" by the work between the two waits. A probe over the race route on the laptop: ~300 of every 600 waits arrived 2-4 ms (or more) late, and every sleep woke < 0.25 ms after its due time. The frameskip took any wait more than 1 ms late as "the host cannot keep up". On a fast CPU the second wait came < 1 ms late and even cleared a first wait's real lag, so it never showed there.
**Fix.** `gt::VblankPacer` (host/vblank_pacer.{hpp,cpp}, CTest `vblank_pacer`): only the first wait of each vblank measures the lag (keyed on the target vblank, not on the thread: any repeated wait for the same vblank is skipped), and late means more than 4 ms (a quarter vblank). Measured on the desktop with two cores, race route: first waits arrive 1-2 ms late only a few times per 5 s with the game 60 % idle, which the next frame catches up without skipping, plus isolated 10-50 ms stalls. Result there: frameskip 0.10/s on average (max 1.2), guest time 1.00x. On the laptop in power-saver (A/B, two rounds each, race route, binaries run from /tmp): frameskip 3.3-3.6/s (max 18.8) before, 0.12-0.15/s (max 2.4) after; GE wait 14-15 % before, 8.3 % after. The perf log has a new `vblank lag` line: first waits, how many were late by more than 1 / 4 / 8 ms, and the maximum.

Found: 2026-10-19 · host/vblank_pacer.cpp, host/gt_kernel.cpp (laptop probe over SSH, binary run from /tmp)

## Profile-guided optimisation cuts the game thread by a third on the laptop

**Symptom.** In power-saver (1.9 GHz) the laptop's game thread ran at ~59 % of a core in the race and the GE at ~71 %. The generated code is compiled at `-O1` (memory: ~372 MB per unit at higher levels) and is full of branches.
**Cause.** Without a profile clang has to guess which code is hot, and `-O1` does little inlining or block layout. A profile from one run of the game tells it.
**Fix.** `tools/pgo.sh`: an instrumented build (`-DGT_PGO_GENERATE=ON`), a 220 s run of the race route, `llvm-profdata merge`, then `build/` built with `-DGT_PGO_PROFILE=...`; about 14 minutes. Laptop in power-saver, race route, A/B with two rounds each, binaries run from /tmp: game thread 59 % → 39 % of a core, GE 71 % → 63 %, 508 → 470 ns per draw, frameskip 0.13 → 0.06/s. The "GE wait" rose from 7 to 13 % because the game now reaches its draw sync sooner. The desktop agrees (GE ns per draw −10 to −18 %, noisy under load). Opt-in: the default build is unchanged. The profile comes from the user's own run of the game and stays out of git.

Found: 2026-10-19 · CMakeLists.txt (GT_PGO_GENERATE / GT_PGO_PROFILE), tools/pgo.sh

## The b101p pool was dry at batch 102: 62 of the 225 reached functions had neither VFPU nor an import within five calls, and the static import walk errs both ways

**Symptom.** After batch 101 the probe (`b101p`, reached by the five routes, up to 300 instructions, no `src/` definition) listed 225 functions. The hottest are VFPU matrix helpers (`func_08B53D2C` 10,089,553 calls, `func_089A9064`, `func_08B5A7F0`: `mtv`/`lv.q`/`vtfm4.q`, kept out of the decomp), the 62 without VFPU or an import stub within five calls (`jal`/`j` targets past `.text`) held the libm wrappers with 64-bit soft-float helpers (`func_08B6EF68`, `func_08B67418`), sorts, a handful of 100-300 instruction parsers and float code, so about 40 were writable.
**Cause.** The walk is an over-approximation: it marks any function that reaches an import stub, and of the 16 written functions it marked, 8 compared fine (`func_08A92588` 744,457 calls in the fast gate, `func_08B31AB4`, `func_08C0A8A0`, `func_0896264C`, `func_08BC6550`, `func_0880BBF4`, `func_08825B74`, `func_08820C0C`) and 8 were "not comparable" in every case (`func_08B35418`, `func_08AEB850`, `func_08B2DBF0`, `func_08B7771C`, `func_08B098A8`, `func_0897BB68`, `func_08825AE8`, `func_0885E940`). Most of the ones that compared reach only the stubs `0x08C7A888`, `0x08C7A898`, `0x08C7A8A8`, `0x08C7A8B0` (I did not map them to NIDs; they look like the replay-safe interrupt / lock imports of `host/main.cpp`; `func_0897BB68` reaches only those within five calls and was still not comparable, so the address is a hint, not a rule) or `0x08C7AF30` / `0x08C7AEF0` (`func_08B31AB4`: 94 cases compared of 72,135 calls); the ones that did not reach `0x08C7A948`, `0x08C7A998`, `0x08C7AF70`, `0x08C7A968` / `0x08C7A970` or whatever sits behind a virtual slot the walk cannot follow (`func_08825AE8` and its twin `func_08825B74` differ only in one callee, and only the twin compared).
**Fix / workaround.** Do not drop a function for an import in its walk: list the stubs it reaches (`.venv/bin/python -m tools.pool recomp/analysis/probe_TAG_*.log --stubs` prints the pool with the import stub addresses each function reaches) and check them against `kReplaySafeNids` / `kRecordableNids`; write the short ones and let the first fast gate decide. A sampled function with a compared case but no memory change needs a dense run before it is unregistered (`func_0888879C` and `func_08B00E90`: 3,000 equal dense cases, none changing memory, so both stay unregistered). The next batch needs the VFPU decision first (a portable `vtfm4`/`vmmul` helper) or the 300+ instruction functions.

Found: 2026-10-19 · src/game/unsorted/hot_batch_102.cpp

## A function reached by one case per run can be missing from a sabotage round: run it alone

**Symptom.** `func_08891C54` (a 2-instruction forwarder) compared one case in two of four 42-function fast runs and none in the others, so `tools.decomp_gate sabotage` reported it undetected (41 of 42).
**Cause.** The routes are real-time scripts; which one-off calls fall inside the 200 s uncapped window changes from run to run with the other installed functions' timing.
**Fix / workaround.** `sabotage s2 --only 0xADDR` with the one function installed reached it and pinned its s0 bump. Check `calls` before reading a missing detection as a hole in the sabotage.

Found: 2026-10-19 · src/game/unsorted/hot_batch_102.cpp (func_08891C54)

## Streaming GT's fast draws past the backend handshake saved only 1-3 %: the GE thread's cost is spread, not concentrated

**Symptom.** After #236 and PGO, the laptop in power-saver spends ~500 ns per GE draw. The backend handshake per fast draw looked like the next target: a mutex, a 352-byte descriptor compare, a texture-map lookup and the LOD. It is the same answer for every draw of a run.
**Cause.** Removing it (patch 0052, streamed draws: verified identical on 31.4 M draws, 85 % of fast draws streamed) moved the laptop's ns per draw from 507-508 to 493-504. A profile of the streamed build shows the remaining cost spread over many small pieces: `render_ge_primitive_pass` 5.4 %, the command loop 4.9 %, `hw_job_prepare` (non-strip draws) 4.8 %, the stream itself 6.6 %, the prescan 2.6 %.
**Fix / lesson.** Not merged (spec `2026-10-19-ge-streamed-fast-draws-design.md`, result section); the code is on branch `perf/ge-streamed-fast-draws`. Before another per-draw micro-optimisation of the GE, profile the target machine: the next gains need structure, such as more than one core decoding lists or the renderer leaving the PSP command lists behind.

Found: 2026-10-19 · laptop A/B and profile over SSH (binaries from /tmp)

## `--decomp on` showed black screens and then died: three decompiled functions dropped the register their callers read ($f0, $v1)

**Symptom.** `gt_native --decomp on` on the race route (the "does not always reach the race" and "froze" entries above): every frame black from the title movie on (mean brightness exactly 0.0 in all dumped frames, while the page loads kept coming), and once the screens drew, `terminate called ... Guest memory access outside PSP RAM at 0x2C6C6E4C` (ASCII "Lnl,") when the race loaded. The differential gate was green throughout.
**Cause.** Not timing. `tools.trace_bisect --black-after 3300` (ddmin over the 6,622 registered functions, 16 runs) isolated `func_08B71EC8`; `--crash` (21 runs) isolated `func_08A6C134`. `func_08B71EC8` is the double-to-float narrowing: the original ends every path with `mtc1 $a2, $f0`, so the float comes back in **$f0**, and the C++ set only `v0`. Its caller `func_08A6C158` (and the decompiled parser in `hot_batch_94`, `put_float(.., ctx.fpr[0])`) read `$f0`: every float parsed from a layout string was 0, so nothing was drawn. `func_08A6C134` calls `func_08A9F9CC`, a 64-bit integer parse (v0 low, v1 high), and returned only `v0` while registered `Word`. The gate compares what the `ReturnKind` says (`Word` = v0, `DoubleWord` = v0:v1, `Float` = f0): the three were registered with a kind that never looked at the register their callers read, so they passed their cases and the bug lived only where a decompiled caller met a decompiled callee.
**Fix.** The three return what the original returns (`Float`, `Float`, `DoubleWord`). With the `Float` kind and no fix, the fast gate on `func_08B71EC8` fails (`f0: original 0x3F800000, decompiled 0x00000000`); with both, 0 mismatches. `--decomp on` then draws the same frames as `off` and reaches the race (`race.pad`, `script done at vblank 12365`, exit 0).
**Why it isn't obvious.** A `Word` function whose callee returns a float or a 64-bit value passes the gate by construction. The first suspect for "a decompiled leaf makes on differ from off" is the callee's other result registers: read the callee's last instructions (`mtc1 .., $f0`, a write to `$v1`) before the C++. Other `Word`-kind functions that forward a float or 64-bit callee are not audited yet.

Found: 2026-10-19 · src/game/unsorted/hot_batch_76.cpp, src/game/unsorted/hot_leaves.cpp (func_08B71EC8, func_08A6C158, func_08A6C134), tools/trace_bisect.py

## `--decomp on` and `off` can never share an import trace: the scheduler's clock counts dispatches, and a decompiled function changes the count

**Symptom.** With the three fixes above `on` and `off` follow the same route to the same race screens, but their import traces leave each other at import 4,344 (`cmp` of two `--trace` files, first 200,000 lines; two `off` runs are identical, two `on` runs are identical). It is the same point as the 4,406 of the freeze entry: it never depended on the pad route (the first press is at vblank 3300; the divergence is in the first seconds).
**Cause.** `tools.trace_bisect` (trace criterion) finds `func_08B35ED0`, `strchrnul`, a pure leaf the gate verified, alone: with only that function installed the trace leaves `off`'s at the same place. The lcs-recomp runtime advances virtual time and preempts threads every `PSPRECOMP_TIME_TICK_DISPATCHES` (256) dispatches since the last import (`dispatches_since_import_`, `lcs_starvation_tick`), and a decompiled function replaces a stretch of guest dispatches by one host call, so the tick lands elsewhere, the thread order changes (the first difference is a `sceKernelChangeThreadPriority` that `off` makes twice in a row and `on` does not) and virtual time drifts. Consistent with that: with the tick every 100,000 dispatches and only `strchrnul` installed, the first difference moves from import 4,345 to 5,209. Setting the tick to 0 (no preemption) hangs the game in a busy-wait, so the equality could not be tested directly.
**Fix / lesson.** None, and none wanted: import-trace identity between `on` and `off` is the wrong criterion for the decomp (it would fail with any function installed). `on` is correct when it reaches the same states: the `WAIT:seek` route finishes in both (the 12 page loads in the same order) and the race frames agree (position, lap, speeds within a few mph). Use that, plus `tools.trace_bisect --black-after / --crash`, when `on` misbehaves; do not bisect on trace equality.

Found: 2026-10-19 · host/main.cpp (`--trace` writes `<trace>.names`), tools/trace_bisect.py

## GT_PAD routes that wait for the game: times inside a segment are offsets from the last wait, not a sequence

**Symptom.** A route written as `WAIT:seek=X,300:RIGHT,100:RIGHT,200:CROSS` pressed CROSS first. Written three times in a row while exploring (the old syntax is a list of absolute vblanks, and the habit stays).
**Cause.** `WAIT` starts a new segment whose presses are offsets from the vblank where the wait was satisfied, exactly as the old syntax's vblanks are offsets from 0; the presses of a segment are scheduled together, not one after the other.
**Fix / workaround.** Write increasing offsets inside a segment (`300:RIGHT,400:RIGHT,500:CROSS`) or put a `WAIT` between presses. A wait looks only once the segment's presses are released, and counts only events from the segment's start (events caused by the segment's own presses count).
**Also:** the vblank rate is ~120 per second of wall time whether `LCS_UNCAPPED` is set or not, so a route's length in seconds is its last vblank / 120; a page is loaded 110-190 vblanks after the press that opened it, the race itself ~1250; some screens leave nothing to wait on (returning to the resident main menu loads no page; the Trade Cars notice is built in memory): those keep a time, after a wait.

Found: 2026-10-19 · host/pad_sequence.cpp, config/pad_routes/*.pad

## 97 % of a race frame's GE draws are replays of static model blobs; GT's own list code writes only ~3 %

**Symptom.** ~1 M GE draws per second in a race (about 12-15k per frame), while the functions that write GE command words in code run only ~10k times per second.
**Cause.** A census over 20,265 enqueued lists (race route, `gt_native --decomp off`, a scratch `GT_GE_CENSUS` hook in the `sceGeListEnQueue` HLE, 2026-10-20):
- **Lists are complete at enqueue.** GT enqueues one list per frame, alternating `0x08D00490` / `0x08D20490`, with stall 0 every time. GT does not import `sceGeListUpdateStallAddr`. Re-walking a list at the next enqueue and at DrawSync differed 0 times in 20,264.
- **A race list:** on average 12,432 PRIMs, 73.9k vertices, 57.6k executed words and ~300 depth-0 CALLs. 99.5 % of the CALL targets are the same as in the previous frame.
- **Where the PRIMs come from:** 97.2 % from CALLed sublists ("model blobs"), 2.8 % from code (in the race, ~62 per list: the HUD).
  - Blob memory: heap `0x096-0x099` 69 %, upper VRAM `0x041b-0x041f` 25-26 % (a model cache that copies and relocates heap blobs: `0x08B54D28`), static `0x08F-0x091` 2-5 %.
- **Blobs are static.** 2,480 of 2,547 targets kept one content hash for the whole run (84.1 M of 90.7 M PRIMs), and the vertex bytes behind 1.49 M draws were unchanged. What does change:
  - the 21-word texture-binding blocks (texture registers only);
  - the glyph sublists;
  - VRAM cache slots, refilled at race start and in two later bursts.
- **A blob** is a command list followed by its own vertices (absolute VADR): ATEST, BASE, VADR, BLEND, a CALL to a texture block, then repeated `0xC8` (texture level, once per PRIM), VTYPE `0x112`, PRIM, and RET. A model blob has 70 PRIMs on average; strips average 5.8 vertices.
- **GT's graphics library context** is at `0x08D6CE00` (`+0x5C` list cursor, `+0x60` downward vertex pool). Its hot functions:
  - `0x08B53D2C` / `0x08B53978`: immediate 2D quads (UI, text);
  - `0x08B54694` / `0x08B544B0`: glyph transfers;
  - `0x08B52578`: texture binding through prebuilt sublists;
  - `0x08B59508`: lazy matrix flush, ~150 world matrices per race list;
  - `0x08B550A8`: `callList` (BASE + CALL);
  - `0x08B54D28`: the model-blob cache lookup and relocation.
- **Corrections:** `GT_GE_LOG` agreed with the census on the list checked (14,680 PRIMs both ways); an earlier remark that lists are streamed was wrong. `GT_PROBE` does not count calls made inside one recompiled unit.
**Consequence.** Decompiling the list-writing code reaches ~3 % of the draws. The draw cost is re-decoding the same static blobs every frame, so the lever is to decode a blob once and replay it (spec `2026-10-20-ge-blob-replay-design.md`).

Found: 2026-10-20 · research run over `gt_native` race route (run logs kept out of git)

## Batch 103 unlocked 42 imports (40 recordable, 2 replay-safe) by reading their HLE: 13 functions that had been parked as "not comparable" compared at once, and the static import walk was the wrong measure

**Symptom.** After batch 102 the pool of reached, easy functions was dry and the written-but-unregistered ones (about 70 commented `HOTnn` lines with "not comparable", "reaches sce* imports that block", "the import … is not recordable") stayed out. `tools.pool --stubs` over a fresh probe (`b103p`) said `sceKernelDelayThread` blocked 140 of the 277 non-VFPU candidates (106 of them had no other blocker) — but that is the static walk, which marks a function for any import within five calls, however rare the path.
**Measure.** Uncommenting all 74 candidate registrations and running one fast gate counted the *dynamic* blockers (`first not comparable`): `kernel isolation (LwMutex contention)` and `(sleep would block)` dominate (about 45 functions; those are real contention and sleeps and stay out), then `sceIoRead`, `sceDisplay` vblank waits, `sceUtility` and `scePowerSetClockFrequency` (the last one delays the caller 150 ms in the GT HLE: never). The imports with a non-blocking HLE that blocked the most functions were semaphores (`sceKernelWaitSema` / `SignalSema`: `func_08AEB4CC`, `func_08AEB908`, `func_08AEB930`, `func_08AD96A0`), `sceSasCore` (`func_08B83C84`, `func_08B84270`, `func_08A235F8` and the four reverb setters), `sceKernelMaxFreeMemSize`, `sceKernelCreateSema`, the partition-memory calls and `sceIoClose`.
**Evidence per import (host/gt_kernel.cpp, tools/src/lcs-recomp/lcs/host/lcs_sas.cpp).** Recordable (run once in the original's run, replayed in the decompiled one; the state they change lives in host tables the replay state does not hold, which is exactly why a second execution would be wrong): `sceKernelMaxFreeMemSize` (reads the partition and stack cursors), `sceKernelAllocPartitionMemory` / `GetBlockHeadAddr` / `FreePartitionMemory` (bump allocator and a uid table; the block is zeroed through `GuestMemory`), `sceKernelCreateSema` / `CreateEventFlag` (a new table entry), `sceKernelDeleteThread` (only a Created / Completed thread), `sceIoClose` (file table erase), the sub-interrupt register / enable / release calls (table only; the handler is not called), and every `sceSasCore` call the HLE implements (voice table and mixer on the host; the mix writes its output buffer through `GuestMemory`; none waits). Replay-safe: `sceKernelPrintf` (returns 0, prints nothing) and `sceWlanGetEtherAddr` (a constant MAC). The six that can switch threads are recordable only because the kernel now refuses the blocking case inside a case, like sleep and wakeup already did: `sceKernelWaitSema` / `WaitSemaCB` when the count is below the request, `SignalSema` when it would satisfy a waiter or when a ready thread outranks the caller, `sceKernelWaitEventFlag(CB)` when the pattern is not set, `SetEventFlag` when it would satisfy a waiter or a ready thread outranks the caller (`semaphore wait would block`, `semaphore signal would wake or preempt`, `event flag wait would block`, `event flag set would wake or preempt`); `ClearEventFlag` and `PollEventFlag` never wait. Outside a case (`--decomp off` / `on`) the guards are not active. `sceKernelCreateMutex` was tried and reverted: mutexes are in the replay state (owner, count per uid), and recording its creation made the already registered `func_08B6441C` fail the full gate with `kernel state the import changes differs from the original's`; the same holds for anything whose table is snapshotted. Never: `DeleteSema` / `DeleteEventFlag` (wake the waiters, may preempt), `DelayThread`, `sceIoRead` (writes its buffer with a system call and defers the thread), `sceDisplay*`, `sceGeDrawSync`, `scePowerSetClockFrequency`, `sceUtilityLoadModule`.
**Fix.** The two NID lists moved from `main()` into `host/import_lists.hpp` and are checked by `host/tests/import_lists_test.cpp` (CTest `import_lists`; seen failing with `DelayThread` added). Result: 13 parked functions re-registered with their original code (`func_08B35418`, `func_08AEB850`, `func_08B7771C`, `func_08AEB908`, `func_08AEB930`, `func_08B84270`, `func_08B83C84`, `func_08AD96A0`, `func_08B33A24`, `func_08B59A24`, `func_08A235F8`, `func_08AEB4CC`, `func_08AF0B78`), each compared in the fast gate with 0 mismatches and its sabotage pinned. `func_08B34B2C` (a recursive-lock entry written in this batch) stays out: in 101 of 101 cases the caller owns the lock and the thread sleeps. Two further lessons: the sabotage tool inserts its bump after a `void func_X(` line, so a `[[maybe_unused]]` prefix hid `func_08A235F8` from it (0 of 1 pinned until the attribute went), and a function whose only cases are the first calls of a one-off initialiser is pinned only when installed alone.

Found: 2026-10-20 · host/import_lists.hpp, host/gt_kernel.cpp, host/tests/import_lists_test.cpp, src/game/unsorted/hot_batch_103.cpp

## Keeping GT's static strips on the GPU did not make the GE thread faster: its cost is not vertex work

**Symptom.** The blob census showed 97 % of race PRIMs replaying static models, which suggested that decoding and
appending ~74k vertices a frame was the GE thread's big cost. A vertex arena removed that work: each strip is decoded
once and drawn from GPU memory afterwards (patch 0053, ~99.9 % hits, 0 mismatches under `GT_GE_ARENA_VERIFY`, both
sabotages caught). The laptop in power-saver still spent 660 ns per draw, and the arena build was 3-5 % slower in
later windows.
**Cause.** Validating a hit costs a hash lookup over ~30k strips and a compare with a signature on the heap. Those are
random cache misses (12 % of profile samples), and they cost more than decoding bytes that are already in cache.
**Fix / lesson.** Not merged: spec `2026-10-20-ge-static-strip-arena-design.md` (result section), branch
`perf/ge-static-arena`. This is the second per-draw GE optimisation that measured flat (after the streamed draws of
2026-10-19). Do not start a third without a profile of the target machine that shows the cost it removes. On the GE
thread, a cache that is checked per draw must cost less than a sequential decode. The laptop already holds 60 new
images/s on the race route in power-saver.

Found: 2026-10-20 · laptop A/B over SSH (binaries from /tmp) and gperftools profile on the desktop
## The laptop in power-saver holds 60 new images a second on every route, windowed too; decode threads make it worse

**Symptom.** The user finds the game "malillo" on the laptop (Ryzen 7 PRO 5850U in power-saver, CPU capped at
1.9 GHz). Every earlier measurement ran offscreen, so the window, the compositor or the present path could have been
the cause.
**Cause.** It is none of them, at least on the five pad routes. The main build was run over SSH from /tmp with the
user's ini (fullscreen 1920x1080, VSync, mailbox swapchain, internal scale following the window, GPU budget 10 ms),
shown on the laptop's KDE Wayland session. Results:
- **Race:** 59.9 new images/s in every 5 s window (every image held 1 vblank), 0 late vblank waits, GPU 5.8 ms a frame,
  510-630 ns per GE draw.
- **Dealer, garage, buy, options:** 59.9/s in every window but the first one. The load at start holds one image for 4+
  vblanks. Late waits were 0 in most windows and 1-4 in a few, and the GPU needed 2.8-3.9 ms a frame.
- **`PSPRECOMP_GE_DECODE_THREADS=2`** (offscreen race) is much worse. Queued draws turn the quad-strip fast path off,
  so a draw costs 2,200-2,500 ns instead of 510-630, late waits climb to 254 in 5 s (max 83 ms), and 52-59 images/s
  are shown. Keep the default of 0.
**Fix / lesson.** No pad route reproduces a slowdown on the laptop. What the user notices must be outside these
routes (replays, other races, longer sessions, loading) or something they see but `[perf]` does not measure. A
`GT_PERF_LOG=1` log from their own play, or the moment they name, is the next input.

Found: 2026-10-20 · laptop over SSH, windowed on its display, binaries and data from /tmp (all removed afterwards)

## A route that waits for the game can wait forever under `--decomp diff`, and a wall-clock end cuts routes short

**Symptom.** With `--decomp diff` the race route timed out at Mode Selection, waiting for the Race Options seek (exit
97), although the frames showed Race Options on screen. In the full gate, 5 of 11 routes stopped before their last
press.
**Cause.** First cause: the `WAIT:seek` signal was noted only outside harness cases (`!kernel_isolated()`). That seek ran
inside a compared case, and sceIoLseek is recordable, so the original's call is the live one. Second cause: 11
parallel routes run slower than real time, so a `--max-seconds` end lands earlier in the game than it does alone.
**Fix / workaround.**
- Seeks are noted inside cases too. The decompiled run replays the call without reaching the HLE, so a seek is never
  noted twice from one case.
- Full routes end `GT_PAD_EXIT_AFTER` vblanks after their script is done ("Runtime stopped: Pad script done"), with
  the wall clock only as a cap.
- The newly reached paths found one bug: `func_08888988`'s v0 on an empty pair (drift).

Found: 2026-10-20 · full gate of feat/pad-routes-2

## Batch 104: a stopped agent's commit can carry sabotage lines; parked functions come back when their blocker is gone

**Symptom.** Batch 104's agent was stopped mid-run, and its work was saved as a WIP commit. That commit held 4
`ctx.gpr[16] += 1u; … 0x08000F00u …` lines: a sabotage round's edits, captured before the tool restored the file.
**Cause.** `tools.decomp_gate sabotage` edits the sources in place while it runs, so a commit taken mid-run keeps them.
**Fix / lesson.**
- Before committing someone else's interrupted work, `git grep 0x08000F00u -- src` must return nothing.
- The 18 re-registered functions were parked as "compared 0", or because every case reached a `sceSasCore` import the
  harness could not record. Batch 103 lifted those blockers. All 18 now compare with 0 mismatches and each has its
  sabotage pinned.
- Ten of the 33 functions compared without a case that changed memory. They write through one store followed by an
  import call, and the value they store is already there.
- `func_0887B2EC` is the weakest: 2 cases.

Found: 2026-10-20 · decomp/hot-batch-104 (taken over from the stopped agent)

## Decompiled callers dropped the VFPU state their callees left, and the harness never compared the VFPU

**Symptom.** Comparing the VFPU registers in the harness (`EndState::vfpu_bits`/`vfpu_ctrl`) turned the full gate from
0 mismatches into 258. The mismatching functions included ones with no VFPU instruction of their own: `func_08888988`
only makes virtual calls.
**Cause.**
- `call_guest` ran a callee on a copy of the caller's context and handed back only v0, f0 and v1. Whatever the callee
  left in the VFPU was lost. GT's graphics library leaves vectors and matrices there for later calls, and no calling
  convention saves the VFPU.
- Separately, two hand-written leaves (`func_0896418C` and `func_089641C4`, `lv.q`/`sv.q` copies) did not leave the
  vector in C000.
**Fix / workaround.**
- `call_guest` copies the callee's VFPU state back to the caller (`host/tests/guest_call_test.cpp`; red, then green).
- The two leaves load C000 through `gt::vfpu::load_column` (`include/gt/vfpu.hpp`).
- The full gate is back to 0 mismatches. The 258 mismatches the comparison found before the fix show that it detects
  VFPU differences end to end.
- Decompiled code that touches the VFPU must leave the same register file while it runs next to recompiled code.

Found: 2026-10-20 · feat/harness-vfpu (before batch 105, which targets the VFPU-heavy graphics library)

## Full-gate routes stalled on a WAIT about one run in two, on main too: pad presses lost under load

**Symptom.** With 11 routes in parallel, one route (usually options, once challenge2) sometimes waited 12,000 vblanks
for a page load that never came (exit 97). The same route alone, or in 11 parallel copies of itself, always passed.
main had it too, so it was not the VFPU change.
**Cause (most likely).** Under the gate's load the game skips frames and counts several vblanks per frame, so a
6-vblank scripted press can fall between two pad reads. Every stall happened right after a page where the route
presses buttons on fixed timings.
**Fix / workaround.**
- `PressLatch` (`host/pad_sequence.hpp`, tested) holds a scripted press until the game has read the pad twice.
- Since the fix, 4 of 5 full gates were clean. The one stall that remained (options, latch1) is unexplained, but any
  WAIT timeout now prints the PSP thread table (`[threads]`), so a deadlock would show.
- A gdb SIGSEGV inside a harness case is not a crash: the dirty-page tracker write-protects pages and handles the
  fault. Use `coredumpctl` for real crashes. One run hit a real SIGSEGV in the software rasterizer
  (`rasterize_rectangle`, worker thread), which has not been reproduced since.

Found: 2026-10-21 · feat/harness-vfpu

## VFPU code decompiles bit-exactly when each VFPU operation is the recompiler's own semantics

**Symptom.** Every batch until 104 skipped VFPU functions. That left out GT's graphics library core (matrices,
transforms, sin/cos, visibility tests), the hottest code the routes reach.
**Cause.** A decompiled VFPU function must leave the same VFPU registers, control registers included, as its original,
and the harness now compares them (#258). The recompiler's VFPU semantics have quirks a plain rewrite would miss: source
and destination prefixes, `vtfm` rewriting the destination prefix, `vf2i*` rounding through double, and `vfim`'s
half-float decode.
**Fix / workaround.** `include/gt/vfpu.hpp` gives one helper per VFPU operation (`transform`, `matrix_multiply`,
`binary`, `unary`, `float_to_int`, `pack_ints`, `rotation`, `compare3`, `prefix`, …). Each is lcs-recomp's codegen for
that operation (MIT), written once as a function over the context's own accessors. Batch 105 wrote 29 VFPU functions on
these helpers, and all were bit-exact on the first fast gate, the polynomial sin/cos included. Register numbers are the
instruction's 7-bit fields; decode them from the word as `tools/src/lcs-recomp/tools/codegen_main.cpp` does, and note the
VFPU mnemonic next to each call. Stage 2 of the no-emulation plan retypes this state; until then a function's VFPU body
stays one helper per instruction.
- A function list entry can run past a tail jump: `func_08B56790` and `func_08B5606C` are 8 instructions, and the rest
  of their listed size is the next functions.
- `tools.pool` and the probe symbol list missed registrations by address alone (`GT_DECOMP_EMPTY(0x…u)`) and offered 8
  done functions again. `done_addresses` now reads them (test).

Found: 2026-10-21 · decomp/hot-batch-105

## The software rasterizer's row pool counted one worker twice, and a worker then crashed on a dead stack frame

**Symptom.** Now and then a gate route exited 139: about one full gate in five, later a fast gate's drift route. The
core dumps all stopped in `rasterize_rectangle`, on a `RowWorkerPool` thread. The same route alone did not crash.
Earlier a gdb run seemed to reproduce it, but those SIGSEGVs were the harness's dirty-page tracker (handled faults).
**Cause.** `RowWorkerPool::run` waited only for the participating workers. A worker that took no part and woke late
could still read generation N while the next `run()` had already written `active_participants_` for N+1, which happens
before N+1 is published. That worker then ran N+1's chunks as if they were N's, ran them again once N+1 was published,
and decremented `pending_` twice. `run()` returned while another worker was still inside the body, a lambda whose
captures live on the caller's stack. The rows it wrote went through dangling references.
**Fix / workaround.** lcs-recomp patch 0052: every worker acknowledges every generation, whether it took part or not.
`run()` returns only when all of them have seen it, so none is still inside the old generation when the next one's
fields are written. The fast gate that had crashed passed twice after the fix. The race needs a late wake, so it is
rare by nature.

Found: 2026-10-21 · core dumps via `coredumpctl debug`, fix/row-pool-race

## Batch 106: the 11 routes reached trivial accessors nobody had registered, and menu presses spaced 100 vblanks apart could be lost

**Symptom.** A probe over all 16,024 pending functions on the 11 full routes turned up about 40 one- and two-instruction
accessors, all reached for the first time by the new routes. Separately, `challenge2` and `options` still stalled in an
occasional full gate. The thread table showed a live game that had loaded a different page.
**Cause.**
- The accessors were simply new coverage.
- The stalls came from menus that take presses every 100 vblanks. Under the gate's load the game runs fewer frames per
  vblank, so the cursor's animation swallowed a press and the next CROSS opened the wrong page.
**Fix / workaround.**
- Accessors are registered by shape, each matched instruction for instruction from `tools.disasm`, reusing
  `src/core/leaves.cpp` and `accessors.cpp`. New shapes: `field_plus`, `deref_float`, `set_byte`.
- 15 of them only the full routes reach. The sabotage runs on the fast gate, so they stay parked until a fast route
  reaches them.
- The main-menu presses of the challenge routes and the options-page presses are now 200 vblanks apart.
- Before adding a template shape, grep `src/core` for its body: `float_getter`, `set_field` and `byte_getter` already
  existed in `leaves.cpp`, and the duplicates failed to link.

Found: 2026-10-21 · decomp/hot-batch-106

## `decomp_gate coverage` with a full gate's tag overwrites that gate's route logs

**Symptom.** Right after a clean full gate (batch 109, 5618 compared), adding up its `[decomp]` lines per function gave
80 of 83 functions "never compared", and 7 of the 11 route logs had no `[decomp]` lines at all.
**Cause.** `coverage TAG` runs a fast gate that writes `recomp/analysis/gt_diff_TAG_<route>.log`: the same files the full
gate wrote. Given the full gate's tag, it rewrote the logs route by route while they were being read.
**Fix / workaround.** Give `coverage` its own tag (`b109cov`, never the full gate's). The full gate had to run again.
Its per-function counts live only in those logs.

Found: 2026-10-21 · decomp/hot-batch-109

## A `Word` return compares v0 even where the function returns nothing: early exits leave the value their test read

**Symptom.** Batches 110 and 111 had 8 mismatches, all `v0: original X, decompiled Y`, in functions whose body was
correct (memory and the other registers matched).
**Cause.** `ReturnKind::Word` compares v0 on every case. A `void` function's early exit in the asm leaves v0 = the value
its last test loaded (`lbu v0, 0x25(v1); bnez v0, exit`), or an address the code computed (`addu v0, a1, s2` before a
load). The C++ returned with v0 = the previous callee's result.
**Fix / workaround.** On each early exit, set `ctx.gpr[2]` to what the asm's last v0 write left: walk the exit's path back
to the last instruction that writes v0. A table of tests becomes a loop that stores each value read in `ctx.gpr[2]`
before testing it.

Found: 2026-10-21 · decomp/hot-batch-110, decomp/hot-batch-111

## Eleven full-gate routes outgrew the slice: the options route stalled at `MemoryHigh`

**Symptom.** The options route of three full gates in a row (batches 110 and 111) ended `WAIT seek=722883648 timed
out` with exit 97, also on an idle machine, while every other route passed with 0 mismatches. Alone, in real time or
uncapped, with all functions, only the batch's or `--decomp off`, it passed every time.
**Cause.** A route's peak RSS grew with the build to ~0.5 GB (506 MB measured); the full gate started all 11 at once,
~5.6 GB, past the slice's `MemoryHigh` (5 GB; `MemoryPeak` read 5.37 GB). The kernel throttles the slice there, and a
real-time route that falls behind stops seeing the seek its pad script waits for.
**Fix / workaround.** `route_shell` keeps at most `MAX_PARALLEL_ROUTES` (8) full-gate routes alive, longest first
(bash `wait -n`), so the race still sets the gate's length. When a real-time route stalls only inside the gate, read
`systemctl --user show gt-heavy.slice -p MemoryPeak` before bisecting functions.

Found: 2026-10-21 · decomp/hot-batch-111

## `tools.disasm` pairs a `lui` with the next low half in address order, not on the path that reaches it

**Symptom.** In `func_08AEE144` the log call at 0x08AEE2E4 printed `lw a0, 0x3640(v0) [LO] = 0x08D3FB40`, while the
other log sites of the function load 0x08CDFB40.
**Cause.** 0x08AEE2E4 is reached only by the branch at 0x08AEE210, whose delay slot sets `lui v0` (the HI half that
gives 0x08CDFB40). The tool annotates each LO with the latest `lui` of the register in address order, here the
`lui v0, 6` at 0x08AEE218 that the branch skips.
**Fix / workaround.** At a LO that is a branch target (or right after a branch whose delay slot loads the same
register), take the HI from the `lui` on the path that reaches it; the relocation table pairs them correctly. The
tool itself is not fixed yet.

Found: 2026-10-21 · src/game/unsorted/hot_batch_115.cpp (func_08AEE144), independent review of the draft

## Another session's niced jobs still stall real-time routes: give the gate slice a high CPU weight

**Symptom.** With the shared CPU lock held (no other timing job running), full gates still lost a route to `WAIT seek
… timed out` while another agent session ran its builds and tests at `nice 19` (load 27-36 on 24 cores).
**Cause.** `nice` only orders threads inside one cgroup; between cgroups the kernel shares CPU by `CPUWeight`, and the
gate's slice had the default (100), the same as the other session's.
**Fix / workaround.** `tools.decomp_gate` sets `CPUWeight=10000` on `gt-heavy.slice` with its memory limits (runtime,
no root). The next final gate passed every route at load 27-36.
**Not the whole story** (batches 121-122). The weight did not stop it under a mutation-testing run (4 workers, ~11 of 24
cores, `nice 19`): two finals in a row lost a route (`buy` seek wait, then `manual` / `circuit` past `--max-seconds`).
With that run frozen while the lock is held (the other session now `systemctl --user freeze`s its cgroup whenever
`cpu-heavy.owner` names a live holder), one more final still lost `challenge`: 9 seeks after the last satisfied wait, none
to the awaited offset, so the game took another path, not merely a slower one. The rerun passed. Every loss is on a
different route, so it looks like route flakiness that load makes likelier; untested yet whether `--decomp off` loses
routes too. Rerun the final gate; a route problem is never counted as a pass.
**Then measured** (batch 123, other session frozen): each route keeps 2.6-3.1 cores busy in `top` (game, GE worker,
audio threads), so the gate's own 8 routes filled the 24 cores; `options` lost three finals in a row, twice at the same
menu step (the game alive, waiting where a press should have taken it). `MAX_PARALLEL_ROUTES` is now 6 (18 cores, a test
keeps it under 80 % of the machine); the full gate grows from ~600 s to ~705 s.

Found: 2026-10-22 · decomp/hot-batch-119; 2026-10-22 · decomp/hot-batch-122

## Uneven frame pacing comes from the game thread missing vblanks while it waits for the GE thread, not from presenting

**Symptom.** On the laptop the user saw irregular pacing and drops below 60 fps, while every `GT_PERF_LOG` average said
"presented 59.9/s": 5-second averages cannot show an uneven interval.
**Measured** (`GT_FRAME_LOG`, desktop, real Wayland window, Vulkan mailbox, race route 60–220 s, `python -m
tools.frame_pacing`): even on the fast desktop, 4.4 % of new-frame intervals exceed 17.5 ms (p99 33.3 ms, max 66 ms;
125 intervals of 30–36 ms, plus short 5–12 ms intervals right after late ones). `present_frame` itself is short (p99
1.5 ms). Of 152 intervals longer than 25 ms, 136 are long in guest time too: the game thread flipped a vblank late. The
vblank waits show why: 84 arrived more than 2 ms late (max 43 ms), and the game thread spends 7–13 % of its time in
`sceGeDrawSync` waiting for the GE worker.
**Cause.** A frame whose CPU work plus its wait for the GE thread exceeds one vblank flips a vblank later (a 33 ms
interval), and the catch-up after it gives short ones. On the laptop in power-saver the GE thread runs near saturation
(~660 ns per draw, ~1.2 M draws/s in a race), so those waits and late vblanks are far more frequent there.
**Fix / workaround.** Measure the laptop with `GT_FRAME_LOG` before choosing a fix; the levers are the GE thread's
throughput and how long the game thread blocks in `sceGeDrawSync`. `VK_KHR_present_wait` (patch 0053) adds the
screen-side times (`D` rows) where the driver offers it; it reported off on the desktop's NVIDIA/Wayland surface.

Found: 2026-10-22 · branch perf/frame-pacing-measure (GT_FRAME_LOG, tools/frame_pacing.py)

## A callee reads argument registers the asm set long before the call

**Symptom.** Batch 123: `func_0894DD9C` wrote a gear request one higher than the original (constants+0x732) on two
routes; `func_089193B8` intermittently faulted at guest address 0x23 in the decompiled run only.
**Cause.** Both called a function with fewer arguments than it reads. `func_0895DD80` compares the speed against f12,
which the original sets (`mov.s $f12, $f0`, the controller's limit) a few instructions before the `jal`;
`func_08918C84` starts with `lw $a2, 0x20($a1)`, and the original's a1 is the timer it loaded for an earlier test,
not set next to the call at all. `call_set` / `call_setf` leave unlisted registers as the previous callee left them,
so the decompiled call saw garbage there.
**Fix / workaround.** Before writing a call, read the callee's first instructions for every a0-a3 / t0-t3 / f12-f15
it uses, and pass each one with the value the asm holds at the `jal`, wherever that value was loaded. The shape that
hides it: the caller's own cases pass while the callee's garbage happens to match (here 2 of 18 cases, and a fault
seen in one gate of three).

Found: 2026-10-22 · decomp/hot-batch-123

## A loop the compiler entered with `j` into its middle calls the producer once more than the C reads: the first token is dropped

**Symptom.** Batch 124's first full gate: `func_08A0B264` (a style colour parser) left `RAM at 0x09FB15E2: original 80, decompiled 00 (3 bytes differ)` — one colour channel off.
**Cause.** After `jal func_08987A74` (next token) the asm copies the defaults and `j`umps to the loop's *own* `jal func_08987A74` before the first test, so the first token is read and dropped and the loop starts on the second; written as "kind = next(); while (kind != -1) …" the C used the dropped token as the first value. In the same batch `func_08811684` faulted at 0x4 because `beq $s0, $v0` right after `jal func_089DDC94` was read as a test of the slot count against a constant: it compares the callee's answer with the wanted count, and the layout setup runs only when they differ.
**Fix / workaround.** Follow the `j` target of a loop head before writing the loop, and read the operand of a `beq`/`bne` after a `jal` as the callee's `v0` unless an instruction in between redefines it.

Found: 2026-10-22 · src/game/unsorted/hot_batch_124.cpp (func_08A0B264, func_08811684)

## GT drew ~80 frames per second for a 60 Hz screen: the vblank handler ran on every vblank wait

**Symptom.** On the laptop, Time Trial on the start straight lost ~5 images per second (55 new images/s, 684 repeats in 140 s, 611 intervals of 30–36 ms), the scrolling text under the menus moved in jerks, the intro video ran at ~16 fps (PPSSPP: 30), and the GE thread had ~25 % more work than needed. The GE was not the cause: in the frames that missed a refresh the game waited 0.7 ms for it and its lists took 1.8 ms (`GT_FRAME_LOG` S rows, `tools.frame_pacing` "missed refreshes").
**Cause.** GT's render thread (uid 6) paces itself by a frame counter (0x08D6CE20) that only its vblank sub-interrupt handler (0x08B5A330) advances. Two threads wait for each vblank, and `wait_vblank` ran the handler on every wait: ~100 times per second. The render thread flipped ~80 times per second (one or two flips per vblank period), so the 60 presents per second sampled them unevenly. PPSSPP's trace has 10,469 flips for 21,169 vblank waits: one flip per vblank.
**Fix / workaround.** The handler runs once per vblank, on the first wait that wakes at a boundary not yet dispatched (`dispatch_vblank_interrupt_if_due`). A first attempt also let a long `sceKernelDelayThread` book the handler for its own wake-up; every vblank before it then went without one and the game froze — a wait now takes the handler only when it ends at the next boundary. Capping flips at one per vblank in `sceDisplaySetFrameBuf` instead (holding the render thread) was tried and dropped: it treated the symptom and made the menus' loading ~1.6x slower. Result on the laptop in power-saver, Time Trial: 59.9 new images/s, 4 repeats, 0.9 % of intervals over 17.5 ms, p99 17.5 ms; the intro video decodes at ~30 fps.

**Also gone, probably:** a crash at the start of a Time Trial (guest memory access at 0x0A000000 in func_089467AC, a curve table at car state+0x448 not built yet) hit 2 of 5 laptop runs before the fix and 0 of 6 after it. With the frame counter ~1.7x fast, frame-counted waits ended before the car's set-up did. Not proven; recorded so a recurrence is recognised.

Found: 2026-10-22 · host/gt_kernel.cpp (wait_vblank, dispatch_vblank_interrupt_if_due)

## `decomp_gate sabotage` restores the batch file from a snapshot: edits made while it runs are lost

**Symptom.** During batch 134 a new function (func_08BD7974) and its helpers, added to the batch file while a sabotage run of the same file was in progress, were gone when the run ended; the build then had no trace of them.
**Cause.** `sabotage --file F` copies F before flipping s0 at each function's entry and writes that copy back at the end. Anything written to F in between is overwritten with the snapshot.
**Fix / workaround.** Never edit a batch file while a sabotage of it runs; work on the next function in another file or wait for the run to end.

Found: 2026-10-23 · tools/decomp_gate.py (sabotage)
## Trial Mountain's hills were see-through: the GE's doubled blend factors are 2A and 1 - min(2A, 1)

**Symptom.** In a race on Trial Mountain the rock walls and hills behind the track looked washed out and see-through, white where they cross the sky; the same in the GPU renderer and in the software rasterizer, so the GPU gate (GPU against software) could not see it.
**Cause.** GT draws those layers (CLUT4 textures whose CLUT alpha is 0x80, PS2-style "opaque") with blend mode 0x76: source x DOUBLE_SRC_ALPHA + destination x DOUBLE_INV_SRC_ALPHA. lcs-recomp's rasterizer (`ge_renderer.cpp` `blend_factor`) and our shader (`ge.frag`, patch 0021) took the inverse as min(1, 2(1 - A)), which for A = 0x80 keeps 99.6 % of the destination: the layer was added on top of the sky. The GE (PPSSPP's software GPU, `GPU/Software/DrawPixel.cpp`) computes 1 - min(2A, 1) = 0 here, and 2A without clamping it to 1 (the sum is clamped). Same for the destination-alpha pair (8, 9).
**Fix / workaround.** Patch 0056 in both renderers; `host/tests/ge_blend_test.cpp` pins the four factors. Found with `GT_GE_LOG` + `GT_GE_LOG_DETAIL` on one race frame: the layer's blend mode and CLUT alpha were the clue; the textures themselves decoded correctly.
**Why it isn't obvious.** Both renderers shared the wrong formula, so every GPU-against-software comparison passed. A visual bug both renderers agree on needs PPSSPP's source (or PPSSPP itself) as the reference.

Found: 2026-10-23 · tools/patches/lcs-recomp/0056-ge-doubled-blend-factors.patch

## Exit 97 at the main menu: the routes pressed before the Welcome screen was over

**Symptom.** Full gates failed now and then on one route (manual, challenge2, options — a different one each time) with exit 97: `WAIT seek=… timed out after 12000 vblanks (N seeks since vblank ~5270, none to …)`, always the wait right after the main menu.
**Cause.** The main menu's page load (`0x1FA48900`) comes ~800 vblanks before the menu shows (the Welcome screen runs first) and every route pressed 1700 after it. With six routes in parallel and another session's jobs, the Welcome screen took longer than that, the first press went to it, and the route never reached its next page. The wait is in vblanks, which keep wall-clock pace while the starved game thread does less per vblank.
**Fix / workaround.** 2300 instead of 1700 in all twelve routes (every press of that line moved by 600). A route that fails this way is a gate failure (`route_problem`), never a pass; rerun, and if the same wait times out again, look at the frames before raising the margin again.

Found: 2026-10-23 · config/pad_routes/*.pad

## Twelve fast-gate routes at once: every route stalled to its timeout (exit 124, no report)

**Symptom.** With the twelfth route (trialmtn) every fast gate failed: all routes `exit 124` after 1000 s, logs ending at `Running from entry`, the same with one verified function (`--only 0x088DDB6C`) as with fifteen. Each route run by hand in a bare shell passed.
**Cause.** The fast gate (and the probe) started every route at once in one scope of `gt-heavy.slice` (MemoryHigh 5 GB). Eleven routes at ~0.5 GB fit just below it; twelve passed it, the kernel throttled the whole scope and nothing progressed. The full gate already ran at most `MAX_PARALLEL_ROUTES` at a time for the same reason (entry above: "Eleven full-gate routes outgrew the slice").
**Fix / workaround.** `route_shell` and `probe_shell` cap both gates and the probe at `MAX_PARALLEL_ROUTES`, longest first (tests run the generated line with a stand-in binary). Adding a route means checking it against this cap, not against the slice.

Found: 2026-10-23 · tools/decomp_gate.py (route_shell, probe_shell)

## A sabotage run stopped by `timeout` left its sabotage in the source

**Symptom.** After a run of the sabotage loop came back with no result line, `git status` showed `src/game/adhoc/mrandom.cpp` modified: `GetValue` still began with the sabotage (`ctx.gpr[16] += 1u; …0x08000F00…`). The next file's run was built with it.
**Cause.** Each run is capped by `timeout 1800`, which sends SIGTERM. Python's default for SIGTERM ends the process at once, without running `finally`, so `_sabotage`'s restore of the snapshot never happened.
**Fix / workaround.** `tools.decomp_gate` turns SIGTERM into `SystemExit` (`exit_on_sigterm`) so the restore runs; the test kills a child with SIGTERM mid-`try`. After any interrupted sabotage, check `git status src` before trusting the next run, and redo the runs built after it.

Found: 2026-10-24 · tools/decomp_gate.py (exit_on_sigterm)

## The first save route found a wrong branch in a function the gate had passed for days

**Symptom.** With the save routes, `func_0895C394` (the drivetrain step, batch 123) mismatched on `save_trialmtn` only: the
engine speed `settings + 0x590` differed by a few ulps, then everything after it. Isolated (`--only`), the same.
**Cause.** After `bnel $v1, 7, …` with `lbu $v1, 0x12($s7)` in its delay slot (a branch-likely: the delay slot runs only
when the branch is taken), the next test `== 4` reads the drivetrain's byte `+0x12`, not the layout `+0`. The C tested the
layout. The empty-save routes only drive layouts 0 and 1, so neither the C nor the original ever took that branch there;
the save's car has layout 4, and the C added `func_089479EC`'s torque the original does not.
**Fix / workaround.** Read `+0x12` there. Two lessons: a branch-likely's delay slot that reloads the compared register
changes what the next test reads (read the asm, not the shape); and a function "verified" by the gate is verified on the
paths its routes drive — a route with other cars, tracks or modes is how such a branch shows up (the lessons file:
"the gate only proves the paths it runs").

Found: 2026-10-24 · src/game/unsorted/hot_batch_123.cpp (func_0895C394)

## Every gate route stalled (exit 124, empty logs) with nothing else running: tmpfs files charged to the slice

**Symptom.** Three fast gates in a row: every route exit 124, logs empty or stopped at `[decomp] mode=diff`; the orphaned
routes sat in state R at ~50 % CPU, one thread, 70-300 MB, far past `--max-seconds`. One route alone ran fine; six in
parallel stalled, with any function set installed (even one that had passed that morning). The other session's load was
a red herring (it was pinned to six cores and the stall stayed).
**Cause.** `gt-heavy.slice` had 4.1 GB charged while idle: `memory.stat` said `shmem 4106944512`. Frame dumps
(`GT_FRAME_DUMP`) and save copies written to `/tmp` (tmpfs) by runs inside the slice stay charged to it as shmem, and with
`MemorySwapMax=0` they cannot be reclaimed. Six routes on top crossed `MemoryHigh`, and a throttled route makes no
progress.
**Fix / workaround.** Delete exploration frames when done, and check
`grep -E '^(shmem|file) ' /sys/fs/cgroup/user.slice/user-1000.slice/user@1000.service/gt.slice/gt-heavy.slice/memory.stat`
before blaming code or load: idle, shmem should be near zero. Write large dumps to a disk directory (`recomp/analysis/`),
not tmpfs.

Found: 2026-10-25 · gt-heavy.slice, GT_FRAME_DUMP

## Synthetic cases: the first sweep found a real bug and three kinds of drift on paths no route takes

**Symptom.** The first `GT_SYNTH` sweep over all 7368 decompiled functions (4 generated cases each, 70 s): 4001 with
comparable cases, 20 with mismatches, although every one of them passes the route gate.
**Causes, by kind.**
- A real bug: the race-parameter flag getters used `> 0` on the signed byte; the original is `sltu v0, zero, v0`
  (non-zero). Routes only store 0 / 1, so -1 never showed. Two callers (`func_088DE9CC`, `func_088D6310`) mismatched
  only through it.
- Leftover registers a `Word` function returns: v0 = the empty string rep on `release_string`'s early return (hot
  batches 110 and 112), v0 = a `lui` on `func_088B1550`'s early return, v0 = 1 on `object.defined`'s.
- Eager reads: `tree_find` / `tree_lower_bound` read the key and `object.defined` read `*self` before the checks the
  original makes first (an empty tree, argc); with a bad pointer only the C++ faulted.
- The harness itself: trivial "return" functions in the arena that leave v0 alone made a caller's v0 the jump target
  in the original and 0 in the C++ (`call_guest` does not load the target into v0) — the arena now only uses
  `jr ra; li v0, K`. The arena also must not depend on which functions are installed (GT_DECOMP_ONLY), or a
  single-function rerun sees other inputs.
**Fix / workaround.** All of the above fixed, and later sweeps found more of the same: the six CarDriverParameter flag
getters (`> 0` again), `over_entry_max` (the raw `online_on` byte instead of its getter's non-zero test),
`func_08B212B4` (a signed `< 2` where the original has `sltiu`), and leftover / eager-read cases in `func_0882AA38`
and `func_08957B30`. Still open (8 cases, 2026-10-25): `func_088FB970` (s0 at exit), `func_089687D8`, `func_08968850`,
`func_0896B4D4` (bytes written), `func_08AD1990` (one VFPU bit), `func_08AFD484`, `func_08C18650` (only the C++ faults)
— not explained yet; one may be the time bound (the decompiled loops have none). Also: a case can loop inside one
recompiled function where the dispatcher's step / time bounds never run, and a stop inside a case stopped the whole
sweep — hence one forked child per function, killed after 10 s.

Found: 2026-10-25 · host/diff_harness.cpp (synthetic cases), src/game/race/race_parameter.cpp

## Pure byte setters escape the automatic sabotage

**Symptom.** `tools.decomp_gate sabotage` left `set_boost_param<0..2>` (race_parameter.cpp) undetected, alone or not,
although each was compared 20 times.
**Cause.** The tool bumps s0 and a RAM word; these setters use no s0, and their one store overwrites the bumped word.
**Fix / workaround.** Sabotage the store by hand (`value + 1`): 20 of 20 cases mismatched for each, file restored.

Found: 2026-10-25 · src/game/race/race_parameter.cpp

## Synthetic inputs must not depend on what is registered

**Symptom.** After batches 138-139 the synthetic sweep showed two "new" mismatches in functions decompiled long before
(`physics_pro`, `over_entry_max`) and lost one old one.
**Cause.** The arena's trivial "return" functions left out every registered function; each batch registered some of
them, so every function's generated inputs changed with each batch.
**Fix / workaround.** The trivial functions are chosen from the code alone (a decompiled one runs its decompiled
version in the decompiled run, which its own cases already compare). The two "new" ones were real bugs anyway.

Found: 2026-10-25 · host/diff_harness.cpp (run_synthetic_cases)

## A family's rows with the wrong wrapper: `--check` flags the old rows, not the new ones

**Symptom.** Rows generated with `tools.family_members TEMPLATE --cpp WRAPPER` for `pair_call_b`,
`guarded_static_object`, `target_setting_row` and `ptmf_chain_fill` made `--check` report BAD on rows that were
already in the file (37 in hot_batch_70), and ptmf_chain_fill's came out without arguments.
**Cause.** The family whose template I took is not the family that wrapper's rows belong to (another shape uses the same
wrapper, or the wrapper takes other columns); the new rows outnumbered the old ones and moved the column map.
**Fix / workaround.** Run `--check` on the file before and after adding rows; any new BAD (old rows included) means
the family / wrapper pairing is wrong — revert those rows. register_names and handle_wrapper paired cleanly.

Found: 2026-10-25 · tools.family_members, src/game/unsorted/hot_batch_70/73/74/79.cpp (rows reverted)

## Family rows that would have been wrong: three guards in tools.family_rows

**Symptom.** Generating batch 141, `tools.family_rows` produced rows that looked fine and compiled: 81 rows that all
registered the template's own C++ function at the members' addresses; RACE_OPERATOR / ORGANIZER rows copying the
template's named function; and argument-less wrapper rows (`ptmf_tail_arg(rt, ctx)`) for members that differ from the
template in a constant the row cannot carry.
**Cause.** A registration that names a function (`GT_DECOMP(0x...u, gt::game::func_X, ...)`, `HOT104(.., func_X, ..)`,
`RACE_OPERATOR(.., set_with_ghost, ..)`) is one C++ body with its own constants, not a family macro; and a row passes
only the template's arguments, so any other value position where a member differs runs the template's value.
**Fix / workaround.** The tool now (1) tries the template's wrapper row before its registration, (2) refuses a macro
row with any argument that is not a literal or true/false, (3) refuses a member that differs from the template at a value
position no argument carries, and (4) refuses a member whose words differ with no value explaining them
(`family_members.uncovered`). Batch 139's merged rows were re-checked against (3): all pass. Also: filter generated
rows against `src/` (definitions and commented registrations) before inserting them — a cleanup script that edited
"from the batch marker on" deleted existing rows further down the file (caught by the build, reverted).

Found: 2026-10-25 · tools/family_rows.py

## Live objects as synthetic inputs: +182 compared functions, an empty virtual's v0, and new open mismatches

**Symptom.** With pointer inputs drawn from the game's own objects (spec addendum 2026-10-26), the full synthetic sweep
compared 5993 functions instead of 5811, and 15 mismatches appeared in route-verified code.
**Cause.** Real objects reach paths the invented arena never did. Four were one pattern: a virtual call
(`lw v0, slot(vt); jalr v0`) into an empty virtual (`jr ra; nop`, e.g. 0x08C1F880) leaves v0 = its own address,
which a Word function then returns; `call_guest` does not load the target into v0.
**Fix / workaround.** `gt::game::hot::call_indirect` (include/gt/game/hot_common.hpp) loads v0 = target before the call;
used in func_088A3718, func_088FBB70, func_08A0F514 and func_08AD5ED8. Still open (edge paths, route-verified code):
func_08896780, func_0889E01C, func_089170E0, func_0893D9AC, func_08972594, func_08972938, func_089D7DB8,
func_08A0A398, MProductInformation.GetParentalLevel (0x08A27F20), func_08BD2D00 (the last three, and two of the race
route, were VRAM false positives: see "A synthetic pointer into VRAM" below). Later (batch 147) the 181 inline
virtual calls `call_guest(rt, ctx, word(rt, word(rt, ...) + SLOT), ...)` in functions whose asm has only `jalr v0`
became `call_indirect` (103 sites in functions with another jalr register left alone), which also fixed
func_08965CE8 and func_08A52824. The set of live objects
depends on the route's timing; two sweeps on the same build found the same 5993.

Found: 2026-10-26 · host/diff_harness.cpp, host/synth_case.cpp

## synth_batch read a run that never started as "everything compared"

**Symptom.** Re-enabling old commented rows, `tools.synth_batch` reported "275 of 275 compared", then every sabotage
"0/N detected", and commented the whole batch as undetected.
**Cause.** Two of the addresses were commented in other files too (old batches); re-enabled together they were
registered twice, so gt_native refused to start: an empty report has no "compared 0" lines, which the tool took as
"none never compared", and the sabotaged builds failed the same way.
**Fix / workaround.** The tool stops without editing when the run did not finish ("Synthetic cases done" and a
per-function report) or a sabotage printed no summary, and it never counts a function with a mismatching case as
verified. Re-enable only addresses that appear once in `src/`.

Found: 2026-10-26 · tools/synth_batch.py

## Six routes on the cores another session leaves free: full gates lost seeks

**Symptom.** On 2026-10-26 four full gates in a row each lost one to five real-time routes to `exit 97`. Each time a
pad `WAIT seek=…` timed out after 12000 vblanks: `save_drift`, `save_trialmtn`, `options`, `challenge2`. Run on their own
right after, the same routes finished with 0 mismatches.

**Cause.** The engine-sim session's mutation and profiling jobs are pinned to CPUs 0-5, so 18 cores were left.
`MAX_PARALLEL_ROUTES` was a fixed 6, and six routes at ~3 cores each filled all 18. The check
"routes × 3 ≤ 0.8 × cores" counted `os.cpu_count()` (24), not the cores the gate could actually use.

**Fix / workaround.** `tools.decomp_gate` now counts the process's CPU affinity: `MACHINE_CORES` is
`len(os.sched_getaffinity(0))`, and `max_parallel_routes(cores)` keeps a fifth of those cores free, up to 6 routes. While
another session holds CPUs 0-5, run gates as `taskset -c 6-11,18-23 .venv/bin/python -m tools.decomp_gate …` (2026-11-05: 12-17 are SMT twins of 0-5, see below). That gave 4
routes and about 22 min per full gate.

Found: 2026-10-26 · tools/decomp_gate.py

## Script natives "not comparable" after the dealer route: their objects only exist in a race

**Symptom.** Of 431 family rows commented as "no comparable synthetic case yet", the synthetic run after `dealer`
compared 1. Every case of the others was "not comparable". The first reason logged was always
`original: faulted: Guest memory access outside PSP RAM/EDRAM at 0x00000014`.

**Cause.** These natives read their game object through a holder (a getter of the race operator, the organizer or a
car parameter). After the `dealer` route those objects do not exist yet, so the holder is null and the original reads
`0x14`. The generated inputs cannot help, because the null comes from game state, not from the arguments.

**Fix / workaround.** `GT_SYNTH_ROUTE=race` sets the scene with the race route instead (`tools.decomp_gate.synth_routes`;
`synth_batch` reads the log of whichever route ran). The same 431 rows compared 49, all equal, sabotage 49/49, and those
49 are re-enabled. The rest still fault, or reach objects of other scenes. Four more routes (2026-10-27) verified 36 more
of the remaining 382: `save_garage` 16, `circuit` 10, `buy` 6, `options` 4. A synthetic run after a `save_*` route needs
the route's save copy, as in a full gate (`route_shell` gave it none: exit 97).

Found: 2026-10-26 · tools/decomp_gate.py, tools/synth_batch.py

## A synthetic pointer into VRAM: the decompiled run saw the original's VRAM writes

**Symptom.** In the first full synthetic run after the race route (PR #318), `func_08BED8C8`'s old string count came out
one lower in the decompiled run (`0x42EE6C33` / `0x42EE6C32`) and `func_08AD1A3C` left `vfpu[12]` different. Both were
repeatable. Two guesses failed: the function's own logic, and the saved-register slots of its frame.

**Cause.** A probe printed the string pointer: `0x447A0000`, the bits of the float 1000.0 found in a live object, which
is an uncached mirror of VRAM. The dirty-page tracker (`host/dirty_pages.hpp`) covers RAM only, so the original's
`__exchange_and_add` on VRAM was never restored, and the decompiled run started from the decremented count.

**Fix / workaround.** A synthetic case keeps VRAM's entry bytes (2 MiB), restores them after the original's run and at
the end, and compares VRAM after the decompiled run (`host/diff_harness.cpp`). A sabotage that only writes `0x44012345`
in the decompiled run is reported as `RAM at 0x04012345`. The synthetic runs take 126 s after `dealer` (was 111 s) and
140 s after `race` (was 114 s). The fix also cleared three long-open mismatches of the dealer run (`func_08896780`,
`func_08A27F20`, `func_08BD2D00`). Still open: 7 after `dealer` (0889E01C, 089170E0, 0893D9AC, 08972594, 08972938,
089D7DB8, 08A0A398) and 3 after `race` (089170E0, 0893D9AC, 08A0A398).

Found: 2026-10-26 · host/diff_harness.cpp

## Race-scene inputs found two real bugs in route-verified functions

- `func_08AF8EB4` left v0 unset. The asm returns its `slt`: `index < limit` when no part runs, and 0 after the loop.
- `func_089BE32C` read its byte property through `read_property` with a 0x30-byte frame, where the original uses 0x40.
  The visitor stores the descriptor's address, so its memory differed by 0x10 (`64` / `74`). `read_property` now takes
  the frame size. The 72 other functions on it, direct callers and family rows, were checked against their prologues
  and all use 0x30.

Found: 2026-10-26 · src/game/unsorted/hot_batch_111.cpp, src/game/unsorted/hot_leaves.cpp

## Scene inputs after four more routes: six old functions fixed, one open

The synthetic runs after `save_garage`, `circuit`, `buy` and `options` (PR #320) showed six route-verified functions
mismatching. Five came from register leftovers the original leaves for its callees, and one from a sign bug:

- **Visitor calls through `jalr v0` with the vtable in an argument register.** `read_property` (73 users),
  `visit_property` (119), `read_vec4_then`, `read_color_into` and `visit_string` called the visitor's slot +8 with
  `call_guest`. The original leaves the visitor's vtable in a2 (or a3, or v1), and the slot's code reads it:
  `func_089852EC`'s decompiled run faulted at 0x6, the caller's a2. Each helper now sets the registers its users' asm
  leaves, checked against every user's asm, and calls through `call_indirect`. Two `visit_string` users
  (`func_089A5F94`, `func_089BE0AC`) keep the vtable in a3 and pass `vtable_in_a3`.
- **`method_of` virtual calls in functions whose asm calls only through `jalr v0`:** 104 sites now use
  `call_indirect`, the batch 147 rule (`func_089BD608`'s empty virtual returned its own address in the original).
  This also fixed `func_089D4068` and `func_08BAE2B0`.
- **`signed_percent` / `signed_permille` (batch 133).** They subtracted the sign as a 0/1 bit. The asm
  (`sra t, p, 31; subu v, v, t`) subtracts 0/−1, so every negative product came out 2 off (`func_0892D47C`,
  7C / 7A).
- **Still open:** `func_088A657C` (after `buy`): 8 bytes of the object it creates differ at +0x1BC. Its tail target
  `func_0892F0A8` copies stack locals that `func_08936584` does not always fill. The working hypothesis is that those
  locals are stale saved return addresses, which differ because `call_guest` gives callees a sentinel `ra`. Writing the
  caller's saved registers into the frame did not change it.

- **`call_indirect` left v0 = the target in the caller's context after the call.** A caller that later returned its
  v0 untouched answered the target's address: `func_08AB9EF0` and `func_08ABC844`, after their sites became
  `call_indirect`. It now writes back v0 / v1 / f0 as after the `jalr`. With that, the runs after `dealer` and `race`
  lost three more long-open mismatches (`func_08972594`, `func_08972938`, `func_089D7DB8`). Separately,
  `func_088C7474` now answers 0 on its early exits (the asm returns v1).
- **Open after this:** 4 after `dealer` / `race` (`0889E01C`, `089170E0`, `0893D9AC`, `08A0A398`). After the other four
  routes, those and three more: `088A657C` (above), `08C18650` (an import replay), and `08BAE2B0`, a cross product
  whose y differs in one byte (00 / FF). It differs only for invented NaN inputs. The recompiled original also uses
  plain host `*` and `-`, and which NaN payload survives depends on the operand order the compiler picks for a
  commutative operation. That is a hypothesis, not yet measured.

Found: 2026-10-27 · src/game/unsorted/hot_leaves.cpp, src/game/unsorted/hot_batch_133.cpp, include/gt/game/hot_common.hpp

## The oldest synthetic mismatches: v0 the original leaves for a callee, and `jalr v0` in the batch 92-98 helpers

- `func_08A0A398` returned the visitor's v0 on its early exit. The asm leaves the base vtable it just stored
  (0x08CCD990) in v0.
- `func_089170E0` returned 0 where the original returns 1. Its callee `func_08BDC338` (recompiled) returns without
  writing v0 when the count is 0, so it hands back the caller's v0: the 1 the caller loaded for its `sb`. The decompiled
  caller now loads it too.
- In batches 92-98, `call_set(rt, ctx, slot_of(...))` runs a `jalr v0` virtual without v0 = the target. A new
  `call_set_v0` does it at every site of a function whose asm calls only through `jalr v0` (the batch 147 rule), and
  at `func_0889E01C`'s six `v0` sites (its slot 0x10 call goes through `jalr v1`). `release_counted` (batch 95) calls
  its two virtuals through `call_indirect`.
- **Still open:**
  - After `dealer` / `race`: `func_0889E01C` (3 bytes at b+5) and `func_0893D9AC` (a NaN's sign: FF / 7F).
  - After the other four routes, also: `088A657C` (stale stack words), `08BAE2B0` (NaN payload) and `08C18650`
    (an import replay).

Found: 2026-10-27 · src/game/unsorted/hot_batch_92.cpp..98, 109

## New routes: what each reaches (Part 2 of the recorded-arguments plan, 2026-11-11)

Method: `GT_PROBE_SYMBOLS` over the 6,358 functions not decompiled (`c_ADDR = 0xADDR;` lines), `--decomp off`, `LCS_UNCAPPED=1`,
a fresh empty `GT_SAVEDATA_DIR` per run (two runs sharing the default save dir stalled at the title's save, exit 97 on the first
WAIT), at most two runs at once; "new" = hit count > 0 and not reached by any of the 12 gate routes' probe logs (`probe_pbase_*`).
Never overlap these runs with a gate: four of them starved a verdict's routes into exit 124.

| route (not in the gates) | what it does | undecompiled functions reached | new vs the 12 gate routes |
| --- | --- | --- | --- |
| `challenge` (gate route, check) | A-1, fails it | 337 | 0 |
| `challenge_a2` | A-2 (cursor one right) | 532 | **52** |
| A-3 (two right) | | 513 | 38 (1 beyond A-2) |
| A-5 (four right) | | 537 | 48 (+9 beyond the above) |
| `challenge_a8` | A-8 (seven right) | 545 | **55** (+4) |
| Block B / Block C (map cursor right / down) | | WAIT on the block page times out: blocks locked on a fresh save | - |
| dealer, another maker's cars (two variants) | | 441 | 0 and 1 |
| Single Player Mode Selection | a carousel of two modes (Race, Drift Trial), both already routed | - | - |

The four challenge variants together reach 66 functions no gate route does (1.1 % of the 5,828 unreached): any challenge after
the first takes paths A-1's failure does not (the 52 are spread over the address space, no cluster). Other menus tried add
nothing. Not tried yet: Options sub-pages not in `options.pad`, the garage's tuning, replays after a finished race, Ad Hoc
screens beyond `manual.pad`, challenge blocks unlocked by the user's save (`save_challenge` is the starting point).

**Correction (2026-11-11, same day): the table above counts against the 12 non-save routes only.** The five `save_*` gate routes
(probed the same way) reach 92 more undecompiled functions between them (save_trialmtn 45, save_challenge 54, save_drift 53,
save_dealer 0, save_garage 6, overlapping). Against all 17 gate routes the challenge variants add only **3** (A-2), 3 (A-3),
2 (A-5) and **4** (A-8), 7 in all: below the 20-function bar for wiring a route into the gates, so `challenge_a2` / `challenge_a8` are not wired.
Always measure a candidate against all 17 routes.

**Bounded second pass (all against the 17 gate routes; none reaches the 20 new functions that would justify wiring a route):**
| candidate | result |
| --- | --- |
| save-unlocked challenge blocks from `save_challenge`: Block B / one down (C) / A-2 | 2 / 3 / 3 new; Blocks E and H: the block page's WAIT times out (not reachable by that many RIGHTs) |
| challenge A-1 with the accelerator held 360-720 frames (looking for a pass and the result screen's Replay) | 3 new; the car stops in the yellow zone at 720 but no result screen came up within the route, so no replay was reached |
| Options tabs 2-4 (cursor RIGHT + CROSS on the tab icons, one item each; `R` does not switch tabs) | 1 new |
| garage "tuning" | not found: a Garage car page offers the 3D view and Specifications only (frames of `save_garage`) |
| replays after a finished race | not reached: finishing a race (or passing a challenge) needs driving the route does not do |
The routes are saturated for menu variation; what is left unreached is mostly code no menu path calls (FINDINGS "Recorded arguments" static
numbers: 2,818 of 5,829 have no caller at all).

Found: 2026-11-11 · config/pad_routes/challenge_a2.pad, challenge_a8.pad

## How deep synthetic cases go: about a third of a function's branch outcomes

Measured 2026-11-10 with `tools.decomp_gate coverage TAG --only ... --synth` (LLVM branch coverage of the decompiled
sources while the synthetic run's case children execute; each child dumps its own profile, because the runtime keeps the
parent's `LLVM_PROFILE_FILE` name after fork and `__llvm_profile_set_filename` does not override the environment).
Sample: 120 random decompiled functions of 300-1000 B that no route reaches; dealer scene, 8 cases, seed 1, no class-matched a0 (PR 537 not merged).
- 67 of 120 are verified by synthetic cases (>= 1 equal, 0 mismatch); 53 are not comparable (the original faults).
- Of the 67: **mean 30 % (median 25 %) of branch outcomes are taken**; 19 reach >= 50 %, 1 reaches >= 75 %, and only 4 take every branch and
  run every region (3 have no branch at all). 25 changed memory in some case, none of them complete.
- So "verified by synthetic cases" mostly means the entry paths agree; the decomp workflow's rule that the cases cover the
  branches real play reaches is not met by them. The share is a lower bound on what the *original* does with those inputs
  (the denominator counts macro/helper branches of the file too). Option E of the 2026-11-10 spec (inputs steered by the
  original's executed branches) targets exactly this; it is not built.

Found: 2026-11-10 · tools/decomp_gate.py coverage --synth

## A class-matched `a0` exposes mismatches the invented arena never reached

With `a0` a live object of the function's own class (spec 2026-11-10-recorded-arguments-design.md, option B) the
synthetic gate reaches paths of decompiled virtual-call forwarders and destructors it could not before. First verdict
(2026-11-10): `func_089660A0` (a leaf `lw v0, 0(a0); lw t9, 0x20C(v0); jr t9` whose C left v0 = 0 where the original
leaves the vtable: **fixed** — v0 = vtable, t9 = target before the tail call) and, **still open**:
- `func_089BBF8C` (after `dealer`): first differing case `v0: original 0x089BBF8C, decompiled 0x00000000` (a0=0x0918EBB0
  a1=0 a2=0x092A3C64): the path that returns after an empty child list leaves the entry v0. The slot 0x150 of a child of
  the same class is `func_089BBF8C` itself (recursive), so setting v0 at entry plus `call_set_v0` at the loop's `jalr v0`
  fixed that case and broke the recursive one (v0 original 0 vs decompiled 0x089BBF8C, a0=0x09164BC0, 6 of 8 cases).
- `func_08A63B5C` (deleting destructor, after `dealer`): `decompiled run faulted: Guest memory access outside PSP
  RAM/EDRAM at 0x00000004` (a0=0x09645660 a1=0x09DE5E00 a2=0x09EDF740), 8 of 8 cases; with only it and its callees
  installed the original faults instead, so a decompiled callee is the likely source.
- `func_08A77020` (after `save_garage,circuit,buy,options`): `import replay: the decompiled run called
  StdioForUser::0xF78BA90A, which the original's run didn't` (a0=0x09106B80 a1=0x09C5B144 a2=1).
- `func_08AD5AC4` (same group): `v0: original 0x095C7028, decompiled 0x00000000` (a0=0x095C7028 a1=0 a2=0x09ED121C).
They sit with the older open list above (`0889E01C`, `0893D9AC`, `08BAE2B0`, `08C18650`).

Found: 2026-11-10 · host/synth_case.cpp

## The synthetic sabotage needs each body's literal signature

**Symptom.** Batch 167's first `synth_batch` reported sabotage 0/81 and commented the whole file as undetected, though
every function compared equal.
**Cause.** The file declared its bodies as `void func_X(R) {` with `#define R psprecomp::Runtime &rt, ...`. The
sabotage finds a body by its written signature, so it found none to flip.
**Fix / workaround.** Write each body's signature in full (no macro). A sabotage reported as `0/N` for a whole file is
a parse miss, not N weak checks.

Found: 2026-10-27 · src/game/unsorted/hot_batch_167.cpp

## `jalr v0` virtual calls in functions that also call through other registers: converted per slot

**Symptom.** `func_089DA070`'s decompiled run faulted at 0xC after the `circuit` route. Its empty virtual (slot 0x1D4)
returned the caller's v0 (0) instead of its own address.
**Cause.** Batch 147 converted `call_guest(word(word(x) + SLOT))` to `call_indirect` only in functions whose asm calls
nothing but `jalr v0`. Functions that also call through `jalr s0` / `jalr v1` kept the old form for every site.
**Fix / workaround.** A per-slot pass: a site becomes `call_indirect` when the asm loads that slot only into $v0 and
calls it through `jalr v0`. That converted 25 more sites in `hot_leaves.cpp`, plus `func_089DA070`'s two by hand
(its third call, through `jalr s0`, keeps v0 = the previous result). The script lives with the batch drafts; its
rule is this entry.

Found: 2026-10-28 · src/game/unsorted/hot_leaves.cpp

## `div` by zero does not trap on Allegrex: hi = the dividend, lo = -1 or 1

**Symptom.** `func_08944388` (batch 178) mismatched in synthetic cases; it divides by an argument that random inputs
set to 0.
**Cause.** The batch's `divide` helper assumed callers had ruled out a zero divisor. On Allegrex (and in the
recompiler's codegen, `codegen_main.cpp`) `div x, 0` leaves `hi = x` and `lo = x >= 0 ? 0xFFFFFFFF : 1`; the caller
then read `hi`.
**Fix / workaround.** `divide` handles a zero divisor the same way (batch 178 on). A function that guards its own
`div` with `break` (a trap) still returns early in the decompiled code.

Found: 2026-10-28 · src/game/unsorted/hot_batch_178.cpp

## A tail call through a vtable leaves the vtable in v0, not the caller's value

**Symptom.** `func_089A8C40` mismatched in a synthetic case on PR #332: v0 original 0x08CD6C70 (a vtable), decompiled
the object itself.
**Cause.** `forward_to_delegate` (hot_leaves.cpp) set v0 = self and tail-called the delegate's virtual. The asm loads
the delegate's vtable into v0 (`lw v0, 0(v1)`) right before `jr t9`, so a callee that never writes v0 (an empty
virtual) returns the vtable. Same class as the `call_indirect` v0 entry above, on a tail call instead of a `jalr`.
**Fix / workaround.** `forward_to_delegate` leaves v0 = the vtable and t9 = the target when it jumps, and v1 = the
delegate on both paths. Covers `func_089A8C40` and `func_089A8D0C`.

Found: 2026-10-28 · src/game/unsorted/hot_leaves.cpp

## A callee that overruns its buffer rewrites the caller's saved s-registers

**Symptom.** `func_08AEA204` mismatched in a synthetic case: s0 original 0x980886AC, decompiled the caller's s0.
**Cause.** It passes a 0x20-byte stack buffer at sp to `func_08AEA178`; with synthetic inputs the callee writes past
it into sp+0x20, the slot where the prologue saved s0. The original restores the overwritten value; a decompiled body
that keeps s0..s2 in C++ locals restores the clean one.
**Fix / workaround.** For a function whose stack buffer sits right below its save slots, spill the s-registers to the
guest frame (`put(rt, frame.at(off), G[n])`) and reload them from there before the frame closes, as the asm does.

Found: 2026-10-28 · src/game/unsorted/hot_batch_195.cpp

## A wrong `GuestFrame` size passes the gate and its sabotage

**Symptom.** Batch 200 reached its full gate with four bodies declaring `GuestFrame frame(ctx, 0x8u)`, `0x4u`,
`0x2u` and `0x1u`. The original functions allocate `0x10`. All four were "verified": synthetic cases equal, and
their sabotage detected.
**Cause.** The bodies came from one template by substituting the constants that differ between family members. In
those members a field offset equalled the template's frame size, so the frame size was substituted too. The gate
compares results, saved registers and memory side effects. Where a function keeps its locals on the stack is not
one of them, and neither is how deep its callees see the stack.
**Fix / workaround.** `tools.frame_audit` reads each body's first `GuestFrame` size and the original's prologue
`addiu $sp, $sp, -N` from the ELF. It reports any difference, and it is now step 5 of a batch. When generating
bodies by substitution, leave the frame size out of the substitution.

Found: 2026-10-29 · src/game/unsorted/hot_batch_200.cpp

## The libc `memcmp` treats its count as signed

**Symptom.** The verdict sweep of #352 found a new synthetic mismatch: `gt::libc::memcmp` (0x08B36170) with
a2 = 0xFDFFB1D2. The original answered 0; the decompiled version answered 0x0F.
**Cause.** The asm subtracts 5 from the count and branches on the sign. A count of 1..4, or one with the top bit set,
goes straight to a tail that compares at most four bytes. The decompiled loop treated the count as unsigned and
compared bytes until the first difference, far away.
**Fix / workaround.** `memcmp` now follows the asm: the signed main loop, four bytes per iteration, then the
four-byte tail. The same sweep (dealer, race) now reports memcmp 3/3 equal.

Found: 2026-10-29 · src/libc/memcmp.cpp

## A garbage object's virtual call reads the caller's frame and registers

**Symptom.** The #356 verdict sweep (circuit) found a mismatch in `MUnit_SetUnitOfVelocity` (0x08A252E8). The
original stored 0x...A0 in the unit; the decompiled version stored 0.
**Cause.** The synthetic argv[0] pointed at garbage, so its vtable slot 0x3C pointed at some unrelated function.
That function read state the original sets before the `jalr`: s0 = the object, v1 = the vtable, v0 = the slot, and
the caller's 0x10 frame. The decompiled setter called a `to_int` helper instead, with none of that state.
**Fix / workaround.** Each setter now makes the call the way its asm does: the same frame, the null check through
`func_08A5BB7C`, and the same registers. The same sweep now reports 1/1 equal. A helper that "just calls the virtual"
is equivalent only for valid objects; the gate compares garbage inputs too, so keep the asm's call setup.

Found: 2026-10-29 · src/game/unit/unit_system.cpp

## Constant substitution between same-shape functions can be wrong and still pass

**Symptom.** Batch 223 registered three members of a same-shape group (`func_08BC9F18`, `func_08BCA078`,
`func_08C4E6B0`) that differ from their template in one place: the template returns `word(object) + 4`, the members
return `+ 8`. The generated bodies kept `+ 4`. They also moved a register save slot from `frame.at(4)` to `frame.at(8)`.
All three still passed the synthetic cases and their sabotage. Batch 228 had the same kind of error in two call
targets.
**Cause.** Member bodies were derived by mapping each differing token of the template's asm to the member's token,
then replacing every occurrence of that value in the template's C++. A value that changes in one instruction and
stays the same in another, such as offset 4 used both as a field and as a save slot, was replaced everywhere. The
drafting script skipped identical pairs, so it never saw the conflict.
**Fix / workaround.** The drafting script now records identical pairs too and refuses a member whose mapping is
ambiguous. The three rows were rewritten from the asm. Synthetic cases do not reach every path, so a row generated
by substitution needs the same review as a hand-written one.

Found: 2026-10-30 · src/game/unsorted/hot_batch_223.cpp

## Palette-animated textures made a new Vulkan image every frame and pinned the texture cache at its limit

**Symptom.** On the laptop in power-saver, Time Trial at New York in the Ferrari F2007 dropped below 40 fps, and its
60 fps stretches did not look smooth (user, 2026-10-31). On the desktop the same standing view
(`config/pad_routes/perf_tt_newyork.pad`) presented 59.9/s, but `GT_PERF_LOG` showed the GE thread spending 5.1 ms of
every frame in its finish, 4.8 ms of it in "uploads", for only ~96 KB of texels a frame. The game thread waited 31 % of
its time in `sceGeDrawSync`, and 15.8 % of the frame intervals were longer than 17.5 ms.
**Cause.** The scene's screens animate their palettes: nine textures keep the same address and the same texels, and only
their CLUT changes every frame. A texture's key includes the CLUT checksum, so each frame made nine new keys, and each
new key got a new `VkImage`, memory and descriptor set. The cache filled up to the 4096-set limit. After that, every new
texture called `evict_stale_textures`, which sorted all ~4100 entries to evict one. A gperftools profile put 39 % of the
process in `allocate_combined_set` (eviction and its sort), 15 % in `create_image` and 14 % in `destroy_image`. Power-saver
caps the laptop's CPU at 1.9 GHz, so those 5 ms grow several times over there, and frames miss the refresh (not
measured on the laptop yet).
**Fix / workaround.** Patch 0058 (lcs-recomp). A texture now has a slot: its key without the CLUT checksum and the
content signature. On a cache miss, the new key takes over the image of the slot's previous texture if no draw of the
frame sampled it. The new texels are uploaded into it, and the old image, memory and descriptor set are kept. A full
cache now evicts down to 512 free sets in one pass, so the sort runs once per batch. Measured on the same view
(desktop, Vulkan, NativeGE, InternalScale 2): GE finish 5.1 → 0.28 ms (uploads 4.8 → 0.03 ms), `sceGeDrawSync` wait
31 → 2.2 %, intervals over 17.5 ms 15.8 → 0.1 %, p99 20.3 → 16.8 ms.
Diagnose such a case with `GT_PERF_LOG` (the finish breakdown), then count images created per frame. A stable cache
size together with steady image creation means keys are churning.

Found: 2026-10-31 · tools/patches/lcs-recomp/0058-texture-slot-reuses-image.patch

## A lone `lui` holds high_half(address), not the address minus the immediate the disassembly shows

**Symptom.** Batch 251's full gate failed on `func_08B32DA0`: v0 was 0x08D70000 in the original and 0x08D6C500 in the
decompiled body. Twelve rows of batches 249–250 and two of batch 83 had the same wrong constants. They passed every
gate, because the register was overwritten or caller-saved and nothing read it.
**Cause.** When a `lui` is paired with an `addiu` or a load in another register, the body has to write the `lui`'s own
value. `tools.disasm` prints `lui $v0, 0x9 [HI]` and the paired `-0x335C [LO] = 0x08D691A4`. Both immediates are the
pre-relocation ones, and relocation adds the load base 0x08804000 to the pair. The register really holds
`high_half(0x08D691A4)` = `(0x08D691A4 + 0x8000) & 0xFFFF0000` = 0x08D70000. "Address minus the shown immediate" is off
by the base's 0x4000.
**Fix / workaround.** Write `high_half(address)` with the relocated address the `[LO]` annotation prints; the helper
is already in every batch header. The bad values were corrected in place.

Found: 2026-10-31 · src/game/unsorted/hot_batch_251.cpp (func_08B32DA0)

## Registering a one-shot boot function can silently un-verify what it calls

**Symptom.** Batch 289's full gate stayed at 0 mismatches, yet `compared` fell from about 6925 to 6538: each route lost
about 370 functions. The function count rose as usual and nothing in the gate failed.

**Cause.** `0x08805578` runs once during boot and calls a large set of functions that were previously compared on their
own. Registered, it reported `compared=1`; 373 of its former callees then showed `compared=0` and `nested in 0 equal`
in the race route, so they had no evidence left in that route.

**Fix / workaround.** Leave that function unregistered until its callees have other routes or cases, and compare the
`all routes: ... compared` line against the previous batch before opening a PR: a drop of more than a few dozen needs a
per-function diff of two route reports (`tools.decomp_gate.parse_report`), not a shrug.

Second case, batch 310: `0x08A9C340` (a setup guarded by a one-time flag at `+0x7C`) is reached by the routes 17
times; registered, `compared` fell from about 6900 to 6572 and 394 functions lost their evidence. The tell for both: a
"no route reaches" candidate that does have `calls > 0` in a route report once registered.

**Same symptom from a hot function (batch 291).** `0x08A4F5C0` runs about 21.7 million times across the routes.
Registering it was correct (compared 484, 0 mismatches), but it slowed the diff runs enough that 57 functions reached
late in the routes were no longer compared. Hot functions trade route coverage for their own; leave them out of the
mass batches until the gate can afford them.

## A mod hook (or probe) on a function never fires when the caller reaches it by an in-unit jump

**Symptom.** `GT_PROBE=0x08952B68` printed `hits=0` in a race whose cars were clearly driven by it; a mod hook on it would never
have run. In the same build `0x08948B78` (hits 11 334) and `0x0894DD9C` (11 334) fired. `0x0894E9C0` was 0 with `--decomp off` and
44 287 with `--decomp on`.

**Cause.** Hooks and probes replace the function in the runtime's address table. Recompiled code consults that table only for
calls that leave its recompiled unit; a call the recompiler could keep inside one unit became a `goto` / direct jump
(`recomp/generated/generated_unit_0041.cpp:5338` jumps to the body of `0x08952B68` from `0x0894DD9C`), so the table is never read.
Decompiled functions (`--decomp on`) call through the table, hence the different hit counts between the two modes.

**How to check a hook point.** Run `GT_PROBE=<addr>[,...]` (with `GT_NO_MODS=1`) on the route in **both** `--decomp off` and
`--decomp on` and require `hits > 0` in both before hooking. In `on` mode a probe on a *decompiled* address reads 0 (the decompiled
function replaces the probe); mods install after the decompiled registrations, so a mod hook there works. If no point after the
function you want exists, work on its input instead (see the next entry). The same caveat is in `include/gt_mod/gt_mod_api.h`.

Found: 2026-11-04 · docs/FACTS.md § Player car and the per-car input record

## The game answers an analog pedal record with its own response curve (inverted by the mod); a replay does not keep it

**What the analog-pedals mod does.** After `0x08948B78` it writes values into the player's input record (accelerator: s16 `+8` plus
flag `0x02` in byte 0; brake: s16 `+0xA` plus flag `0x04`); mapping and disasm in docs/FACTS.md. It injects only into the record
buffer of `0x0894DD9C` (`sp_entry - 0x50`) on the first call of a step. Works in `--decomp off` and `on`, live player car only
(`tools/mod_pedals_check.sh`).

**Observed (2026-11-04, `race` and `circuit` routes).**
- The game turns the record into pedals through its own response, not the identity: writing 0.5 / 0.3 straight as records gave
  accelerator `0x530` = 0.1035 (`x^8`, then a 10 % floor) and brake `0x538` = 0.37 (`x + (1 - x) * 0.1`). The mod therefore writes the
  inverse (FACTS has the formulas and addresses) and the pedals settle at 0.4999 / 0.3000. A pedal below 0.1 cannot be produced (any
  non-zero record gives at least 0.1): the mod injects nothing below 0.05 and the smallest press (0.1) for 0.05-0.1. No
  mode-dependent hook is needed (`0x0894E9C0` is dispatched only with `--decomp on`).
- **Replay** (measured with the first mod version, records written straight; the result is about what the recorder keeps): the `circuit` route (race with the fake brake 0.3 injected on every live step, then the replay): live brake pedal 0.37
  on every sampled step; the replay of the same session shows brake 0.0000 on all 23 sampled steps, and the accelerator 0.0 where
  the live one was the injected 0.1035 and 1.0 only where CROSS (a button) was held. So the replay keeps button presses but **not the
  mod's injected analog values** (the recorder stores each car's position, velocity and angles per the decompiled `0x0894DD9C`, so the replayed
  motion is the recorded one; the pedal state shown in the replay is the replayed record's). `+0xA8` = 1 in those steps, so the mod does not inject then.

- **HUD / aids** (`race` route, fake 0.5 / 0.3, frames at vblanks 15 599-24 000 of a 240 s run, compared by eye with a run without the
  mod): the bottom-left pedal indicator shows a short red (brake) bar with the mod and nothing without it; the car stays at 0 mph
  (brake 0.37 beats accelerator 0.10); no ABS / traction-control light appeared (the car never moves, so this says nothing about
  the aids under real driving - the user's manual test).

Found: 2026-11-04 · analog-pedals in the gt-mods repo

## The host also binds the analog triggers to buttons, so a half-pressed trigger reached full throttle

**Symptom.** With the analog-pedals mod and an Xbox One pad, in a race: with the trigger barely touched the pedal sat at ~1/3,
and a little more press jumped to full (user, 2026-11-04). In Time Trial the mod did nothing at all.

**Cause.** (1) `gt_play.ini` binds `PadRightTrigger=Sprint` (Cross, accelerate) and `PadLeftTrigger=Jump` (Square, brake); the
SDL frontend turns a trigger into that button past 8192/32767 (~25 %). The game then filled the record with its own digital full
press, and the mod kept `max(injected, existing)`. (2) Time Trial has two human-class driver entries (FACTS § analog pedals),
so the player predicate matched two cars and the mod, by design, injected into none.

**Fix / workaround.** gt-mods `fix/time-trial-trigger`: when the pad trigger is physically pressed the mod's value overrides the
record (keyboard keeps `max`, so a digital key still works); the predicate requires a pad device (`entry+0x6C != 0`).
`tools/mod_pedals_check.sh --route perf_tt_newyork` copies the user's save like `gpu_gate.sh`. Users can also set
`PadRightTrigger=None` / `PadLeftTrigger=None` in `build/gt_play.ini`.

Found: 2026-11-04 · tools/mod_pedals_check.sh, gt-mods analog-pedals


## Full gates held the CPU lock through their recomp and build, and ran 4 routes at a time

**Symptom.** 2026-11-05: full gates (batch 328 three times, the verdict of #482) ended with routes missing or every route
`exit 124`: they were stopped by `tools/cpu_lock.sh` (its own `timeout 1800`, or a waiter after 30 min).

**Cause.** Two things. (1) Callers (`tools/verdict.sh`, `tools/synth_batch.py`, the batch pipeline's commit script) wrapped the
whole `tools.decomp_gate` run in `cpu_lock.sh`, so the lock was held through ~18 min of `tools.recomp` and the build, which
need no lock. (2) Under `taskset -c 6-23` the route cap came out at 4 (it assumed ~3 cores per route; a full-gate route uses
0.61-0.67 since the vblank pacing fix), so the race's 1200 s lane and three other capped routes held every lane and the 13
short ones queued: ~35 min of routes alone.

**Fix / workaround.** `GT_GATE_CPU_LOCK=<what>` makes the gate take the lock around its routes only (`route_command`); callers
no longer wrap it. The cap is memory-bound at 7 routes (`MAX_ROUTES_BY_MEMORY`). Expected full gate ~20 min of routes.

Found: 2026-11-05 · tools/decomp_gate.py, tools/verdict.sh, tools/synth_batch.py

## Frame dumps in /tmp count against the heavy slice and throttle every gate

**Symptom.** 2026-11-05: a full gate's routes logged only their start-up lines for 15 min and timed out (`exit 124`); the
slice sat above `MemoryHigh` (5.45 GB, memory pressure ~70 %) with only six routes of ~0.4 GB each.

**Cause.** `memory.stat` of gt-heavy.slice: `shmem` 3.5 GB. `/tmp` is a tmpfs, and 3 GB of PPM frames written there by
camera-research runs started in the slice (`GT_FRAME_DUMP=/tmp/...`) stay charged to it as shared memory, which cannot be
reclaimed, so the kernel throttled the routes instead.

**Fix / workaround.** Never write frame dumps (or any bulk output of a slice job) under `/tmp`: use `recomp/analysis/`
(disk). Deleting the PPMs brought `shmem` down to 0.7 GB. Check with
`grep -E '^(anon|file|shmem) ' /sys/fs/cgroup/.../gt-heavy.slice/memory.stat`.

Found: 2026-11-05 · camera mod research

## CPUs 6-23 are not free of a job pinned to 0-5: logical CPUs 12-17 share physical cores with 0-5 (SMT)

**Symptom.** 2026-11-05: full gates under `taskset -c 6-23` lost one to three routes to `exit 97` (a pad WAIT timed out: the
press meant to start a load was lost) whenever the engine-sim session's jobs ran, although those were pinned to CPUs 0-5 at
nice 19 (confirmed with `taskset -p` by that session). With engine-sim idle the same gates passed.

**Cause.** `thread_siblings_list`: cpu0 = 0,12 ... cpu5 = 5,17; cpu6 = 6,18 ... cpu11 = 11,23. CPUs 12-17 are the SMT twins
of 0-5, so a busy 0-5 halves the routes that land on 12-17 and their screens lag the wall-clock vblanks.

**Fix / workaround.** Gates run under `taskset -c 6-11,18-23` (six whole physical cores no other pinned job shares;
`tools/verdict.sh`); 12 logical CPUs still allow the 7-route cap. Pin other sessions' jobs to whole cores too
(0-5,12-17) when they must share the machine.

Also: builds and the recomp in another worktree run in the same slice and, unpinned, on the gate's cores; a route's scope now
has `CPUWeight=10000` against their default 100 (`heavy(..., realtime=True)`, `tools/pad_route.sh`, `tools/mod_pedals_check.sh`): a
fix gate overlapping a verdict's build lost six routes to exit 97 on 6-11,18-23 without it.

Found: 2026-11-05 · tools/verdict.sh, tools/decomp_gate.py

## Exit 97 under load: the vblank skip let the game's timers outrun the script's waits

**Symptom.** Routes died now and then with `[pad] WAIT seek=X timed out after 12000 vblanks`, a different route each
time and mostly right after the main menu (`... (2 seeks since vblank 5174, none to 0x1cdb3240)`), only when other
sessions loaded the machine. Pinning gates to whole cores 6-11,18-23 and `CPUWeight=10000` did not remove them.
**Measured** (`tools/pad_load_probe.sh`, six routes side by side, 12 busy loops + a cat loop over `extracted/` on the
same cores): 4 of 6 routes failed with exit 97 in one run, 5 of 6 in another; the failures had one thing in common: the
press after the load went to the wrong item (dealer: RIGHT,RIGHT,CROSS opened Ad Hoc Mode, whose page load came 50 waits
after the CROSS), never a late load - after the main menu's load there were 2 seeks in 2000 waits. `GT_PAD_TRACE=1` showed
why: **the script counts vblank waits, the game's timers count guest virtual time, and under load they part**. When the
host is late `throttle_vblank_to_real_time` skips vblanks, adding them to the guest's virtual time without a wait, so 200
waits took 2.0-4.0 s of guest time while the machine was free and 5.4-5.6 s (3.3x) when loaded. The game's idle and
animation timers then ran out between two presses 100 waits apart, and the menu was not where the route thought.
**Ruled out.** (1) *A settle time after a seek WAIT* (the first idea: a slow load eats the offset): the loads were short -
the last read of a page came 14 waits after its seek - and nothing was loading between the main menu and the first
press; a quiet-disc wait cannot see a timer. (2) *Counting guest virtual time instead of waits*: failed 6 of 6 under the
same load, the game computes fewer frames in the same virtual time. Both were implemented and measured, then dropped.
**Fix.** A scripted run (`GT_PAD` set, so every gate route) never advances guest time over skipped vblanks
(`scripted_run_keeps_logical_time`, host/gt_kernel.cpp; `GT_PAD_SKIP_VBLANKS=1` restores the old skipping). Guest time =
vblanks waited, as with `LCS_UNCAPPED=1`, which already made the fast gate flake-free, but it still sleeps when the host
is ahead, so a free machine keeps real-time pace. A loaded run just takes longer in wall time (the `--max-seconds` cap of
the full gate is 2x the route). Same load as above after the fix: 6 of 6 routes exit 0.
**Tooling.** `tools/pad_load_probe.sh <tag> <routes> [busy_workers]` (with `IO_LOAD=1`) reproduces the load;
`GT_PAD_TRACE=1` prints waits against pad reads and guest time every 200 waits, and each change of the buttons the game
reads (what the game saw of a press).
**Also found.** `tools/cpu_lock.sh`: a waiter past its 30 minutes kills "the holders" of the lock file, which includes
the job that took it a moment ago (three of my probes were `Terminated` within seconds of starting).

Found: 2026-11-05 · host/gt_kernel.cpp, host/pad_script.cpp, tools/pad_load_probe.sh

### func_08BBAA74 reads a frame slot nobody writes (suspected stale-stack read)

**Symptom.** Once batch 329 was installed, the synthetic gate (`dealer,race`) faulted the decompiled `func_08BBAA74` at `0x0002594C` in one case where the original returned normally (deterministic: a rerun printed the same line). The route cases were equal (15 per route) and the function passed standalone synthetic runs, so only the new layout of live objects exposed it.
**Cause (inferred, not traced).** The original reads `lw v0, 0x20($sp)` at 08BBAC24 and copies four words from that pointer; neither the function nor `func_08B55140` (writes only frame +0xC..+0x1C) writes +0x20, so it is stale stack, as in the `func_0894D484` entry above. The fault address is `word(box + 0)` with `box = 0x2594C`.
**Fix / workaround.** Unregistered (the same precedent); the function stays as a reading aid in `hot_batch_115.cpp`.

Found: 2026-11-05 · src/game/unsorted/hot_batch_115.cpp (func_08BBAA74)

## `--decomp on` cost a third of the frame budget on the laptop: byte-wise memory accessors and a hash per call

**Symptom.** Laptop (Ryzen 5850U, power-saver), Time Trial New York: `--decomp off` slept 42 % of each vblank, `--decomp on` 15 %;
`on` frameskipped 338 frames in 210 s (`off`: 5) and was late on 1,493 vblanks (`GT_FRAME_LOG`, `tools.frame_pacing`).
**Cause (measured).** A SIGPROF leaf sampler (`perf` is not allowed on this machine: `perf_event_paranoid` 2, and `strace` is
not installed) over 170 s of the same route showed the extra samples of `on`: `GuestMemory::resolve`/`load32`/`store32`
+5,400 (the decompiled code calls `rt.memory().load32/store32`, ~6,000 call sites, and those resolved every byte on its own;
a store also read the old value for the write watch), the decomp trampoline's `unordered_map::find` +1,100, `call_guest` +
`dispatch_function_at` +1,250. The fibers' `getcontext`/`swapcontext` (two `rt_sigprocmask` syscalls each) were only ~200:
1.45 M fiber runs in 120 s, ~200 a frame, ~1.4 µs each.
**Fix.** Patch 0060 gives `GuestMemory::load8..32`/`store8..32` the same inline main-RAM fast path as the generated code's
`aot_*` (everything else, write watch included, goes to the unchanged `*_checked` bodies); the trampoline indexes entries in a
dense table. Desktop A/B, same load, real time: vblank sleep `off` 21.8 %, `on` before 11.4 %, after 16.9 %; the sampled
memory accessor cost fell from ~5,600 to ~60 samples and the trampoline's from 1,141 to 202.
**Left:** `call_guest` copies the whole `AllegrexContext` (VFPU included) per call; measure before changing it.

Found: 2026-11-05 · tools/patches/lcs-recomp/0060-memory-load-store-inline-fast-path.patch, host/diff_harness.cpp

### func_0899CB44 mismatched in three routes of one loaded verdict and never again

**Symptom.** The verdict of #486 (machine load 26-31, other sessions' gates running) showed, in race, dirt and trialmtn, the same case of the decompiled `func_0899CB44` (batch 95) mismatching: `RAM at 0x09C7AC97: original F8, decompiled 9C (3 bytes differ) (a0=0x09C7A7D0)`, one case more compared than in quiet runs (the case is "not comparable: original step bound" there).
**Cause.** Unknown. Not reproduced: a fast gate with only this function, a full gate on the same commit with the new mismatch detail, and the clean verdict of #486 afterwards all compared it 5-8 times with 0 mismatches. The C was re-read against `tools.disasm` (frame layout, delay slots, the copy loop, the virtual slot 0xCC call): no difference found.
**Fix / workaround.** Unregistered (a byte difference is a fidelity bug until shown otherwise). To bring it back: reproduce under load with the detail the harness now prints (entry sp + the first eight differing bytes), then fix or document.

Found: 2026-11-05 · src/game/unsorted/hot_batch_95.cpp (func_0899CB44)

## A decompiled tail call to the function's own entry is lost (the black cars of `--decomp on`)

**Symptom.** With `--decomp on` every car raced black (the user's laptop: Chaparral 2J at Seattle, Bugatti Veyron; the
desktop chase route: the Peugeot 206 and the AI cars), only the environment-map reflection showing. The GE received light
colours 0 (commands 0x8F–0x9A): `func_08B577D0` got colour 0 from `func_08B57E68` because the source floats at the
lighting object's +0x4C were never written — an Adhoc script setter (VM in generated unit 0120, the virtual call after
`08BC6E18`) never ran.
**Cause.** A decompiled function returns with `ctx.pc == entry`; a tail call leaves `ctx.pc` at its target. A tail call to
the function's **own** entry therefore looks like a return to the trampoline, the fibers and `call_here`, and the
recursion never runs. `func_08B1928C` (the Adhoc symbol lookup) does its parent-scope lookup as `j 0x08B1928C`: with it and
its decompiled callers (`func_08B19590` → `08B1935C` → `08B19354`, the same generated unit, so a recompiled caller jumps
straight into the recompiled body and never reaches the decompiled one) the lookup stopped at the first scope, the
script did not find the light colours and left them 0. Needing all four at once made it look cumulative: a ddmin over
16,680 functions (`tools.trace_bisect --dark-box --jobs 8`) ended on exactly these four. The gate never saw it: no case
compares the whole chain, and a single function compared alone runs its tail target itself.
**Fix.** The three self tail calls in `src/` (`func_08B1928C`, `func_08968850`, `func_089687D8`) are loops;
`tools/self_tail_audit.py` and its tree test keep new ones out. Write the original's `j <own entry>` as a loop.

Found: 2026-11-06 · src/game/unsorted/hot_batch_215.cpp, src/game/unsorted/hot_leaves.cpp, tools/self_tail_audit.py

## Two mods that each passed their check alone could not be enabled together (one hook per address)

**Symptom.** With `analog-pedals` and `orbit-camera` installed, F9 showed one of them as `ERROR (hook conflict)`; both enabled
in `mod.toml` stopped gt_play at startup (exit 3). Both hook the race step `0x0894DD9C`; the host kept one hook per address,
and each mod's in-game check installed only that mod, so nothing ever ran them together.
**Fix.** Hooks on one address chain (`host/mod_hooks.cpp`): load order, outermost first; `call_original` runs the next active
link, the last link runs the game's function; an inactive mod is skipped. `tools/mods_together_check.sh` installs every mod
enabled and requires all loaded, the route finished and each mod's "acted" log line. Run it for every new mod.

Found: 2026-11-07 · host/mod_hooks.cpp, tools/mods_together_check.sh

## Setting the dormant rollover flag makes the car sink through the road, and `ra` names no caller under `--decomp on`

**Symptom.** Forcing the word `0x08CF2F08` (what the tilt clamp reads) to 1 and kicking the roll rate rolled the car, but the car then fell
~4 m *below* the road, was pushed back up 6.5 m in one step and did it three times before settling; `K+0x74B` went `00 -> 06 -> 02`.
The flag also wakes the "flipped car" state machine of `0x08956930`, which skips the car's force/contact pipeline while the car is on its
side (`docs/FACTS.md`, "Rollovers"). **Fix (mod).** The reader hook answers 1 only to the readers inside the body step `0x08956DC8` (tilt clamp, angle wrap) and the game's real 0
to the rest, flip machine included. A first version answered 1 to everyone but `0x08956930`, named by `ra` (call site + 8): that works only in
`--decomp off`; under `--decomp on` the callers are C++ and `ra` is a small site number (`0x140`, `0x150`, ...), so the machine stayed live there
(`+0x74B` = 6 in the log). A hook on the function that sets a flag for its extent works in `--decomp on` but not in `--decomp off` (no reader sees it
set there), so the final mod uses `ra` for off and the extent for on. The check asserts the flag byte stays 0, the car never jumps in height and
no reader but the clamp's and the wrap's got 1 (`ROLLOVER_SABOTAGE=4` lifts the flag for the flip machine and must fail in both modes).

**Also learned.** (1) Lifting the flag for *every* reader made the mod-on car differ from stock by a few pixels on the grid before any hit; that
is the contact-normal reset and the angle wrap taking their flag-1 paths (the tilt clamp cannot matter below 35 degrees), not the clamp as
this entry first said; narrowing the flag made a mod-on run with no hit frame-identical to no mod, `--decomp off` and `on`. (2) `up . lat` of
the car's *own* basis is always 0: the side a car tips toward must be read against the lateral axis it had before the hit (the IMPULSE line logs
it). (3) Do not edit a shell script that a batch is running (bash reads it by offset): kill the batch, edit, restart.

Found: 2026-11-08 · docs/FACTS.md (Rollovers), tools/mod_rollover_check.sh, gt-mods `rollover/src/mod.cpp`

## "The active mod slows `--decomp on`" was wrong: the frame differences were the flag's, not the hooks' (rollover mod)

**Symptom.** In the first rollover check the `--decomp on` toggle run differed from stock in whole frames from the race start on (a few pixels earlier),
while the `disabled` run was byte-identical; the cause written down was "the active hooks make the decomposed build slow, so the game runs behind the
pad script". **Measured 2026-11-08** (`gt_play --decomp on`, rollover route, frame dump every 30, vblank/s between vblank 14000 and the end of the
route, one run each, ±5 % noise between identical configurations): no mod 166.1, mod disabled 153.9, mod on without log 163.7, mod on with
`GT_MOD_ROLLOVER_LOG` 150.8, step hook only 163.5, log-only observer build 163.6. `--decomp off`: 163.8, 163.1, 162.2, 160.3, 150.1, 162.7. No
slowdown beyond noise. The player-car step at a given vblank is the same with the mod acting and with the log-only observer (`--decomp on`: step 750,
1260, 1770, 2250 at vblank 14502, 15522, 16542, 17502 in both). **Cause.** Lifting the flag for every reader (first version), then for the whole body
step, changed the game before any hit; in `--decomp on` the flag-1 path of `func_08945F6C` differs from the original (FACTS, "`0x08945F6C` is not
inert"). With the flag lifted only for the tilt clamp and the angle wrap, a mod-on run with no hit is byte-identical to stock in both modes and the
toggle check compares every frame.

Found: 2026-11-08 · tools/mod_rollover_check.sh, gt-mods `rollover/src/mod.cpp`

## `--decomp on` aborts in `func_08BD4270` ~100 s after the route's end when the car has been rolled by the rollover mod

**Symptom.** `tools/mod_rollover_check.sh --decomp on` (200 s of wall time, no frame dump) exited 134 in about 2 of 5 roll runs, always at the same
game time (player-car step ~14150, ~12000 steps after the barrier hit, well after `script done`): `terminate called after throwing an instance of
'psprecomp::Error'`, `Guest memory access outside PSP RAM/EDRAM at 0x3EEE1474`. The core's backtrace (`coredumpctl gdb`): `GuestMemory::load32_checked`
<- `gt::game::hot_batch_95::func_08BD4270` (decompiled) <- a `call_guest` chain through `hot_batch_63::walk_nodes_virtual` (a scene-node walk) <- `func_08AF23C0`
<- `func_08AF24B0`; no frame of the mod. **Not reproduced:** `--decomp off` (5+ roll runs), `--decomp on` with no mod (4 runs, same duration, no frames), `on`
with the mod's non-rolling sabotage builds (6 runs). So a decompiled function reads a stale pointer in a scene state that only the rolled car leaves
behind (or only at that game time). **Mitigation:** the check's default is 150 s (the route ends at vblank ~17980, ~110 s with frames), which ends
before the abort. The mod's own reads are wrapped in try/catch (an unreadable car = no player car), which is not what stopped this. **Follow-up for
the decomp:** find which node `func_08BD4270` dereferences (`0x3EEE1474` looks like a float, 0.4664, read as a pointer) and compare with the original.

Found: 2026-11-08 · build/gt_play --decomp on, tools/mod_rollover_check.sh

## A mod hook cannot see the result of the world step (2026-11-08)

**Symptom.** The cheats mod's "freeze AI" did nothing: reading a car's position after `call_original` of the `0x0894DD9C` hook gave the pre-step value, so writing the
pre-step value back changed nothing, while the AI cars kept moving.
**Cause.** With `--decomp off` the recompiled unit finishes the hook's `call_original` before the body runs; the body's calls are dispatched after the hook has
returned (probe, FACTS "Cheats"). The same goes for the mod docs' "hook before and after" for any function the recompiler reaches by a tail jump.
**Fix / rule.** Do post-step work at the next call's entry (keep what you wrote as the base), which works in `--decomp off` and `on`; check a "post" hook with a probe
in both modes before building on it.

## The pad menu's hold-back makes "mod installed" frames differ from "no mod" frames (2026-11-08)

**Symptom.** After the pad menu held a lone Select/Start back for 8 vblanks (review fix M1), the cheats mod installed but idle no longer gave frames byte-identical to a run without it
(165 of 271 frames from the title screen on: the route presses START there, and the game saw it 8 vblanks later).
**Cause.** Not the mod: with an API-2 mod installed the host delays every lone Select/Start by the window. Identity checks compare a run with the pad menu against one without it.
**Fix.** The identity runs of `tools/mod_cheats_check.sh` set `GT_PAD_MENU_HOLD_BACK=0` (host/play_backends.cpp); `--pad` and `--pad-reset` run with the real 8. Any new identity check with an API-2 mod must do the same.

## Identity baselines with an API-4 mod: the mod installed and disabled, not an empty mods dir (2026-11-13)

**Symptom.** reset-to-track migrated to API 4 failed `tools/mod_reset_check.sh`'s quiet run ("frame 111 differs from the run without the mod", every pad WAIT 6 vblanks later)
while the API-1 mod passed; `--tap` failed the camera-view comparison (99 > 90).
**Cause.** Not the mod: any mod of API >= 2 registers with the cheat device, whose SELECT+START chord (and the mod's own `SELECT@30` binding) holds a lone Select/Start
back; the route's START in the menus reached the game later than in the baseline with no mods.
**Fix.** The baselines run the same mods dir with reset-to-track `enabled = false` (`$OUT/mods_off`): its actions are still declared, so the device and its hold-back
are the same and only the mod's own work differs (the alternative, `GT_PAD_MENU_HOLD_BACK=0` as in the cheats identity runs, would also turn off the `SELECT@30` hold
under test). `tools/mod_camera_check.sh` had the same problem with orbit-camera on API 4 (the mod runs 12 vblanks behind an empty-dir baseline, more than the
lap-timer pairing window of 4: "0/23869 frames show the baseline's same game frame") and the same fix. A sabotage that rebuilds gt_play must run after the baseline, or the baseline carries the sabotage too (the `--tap --sabotage-notap` frames matched, 0 difference).

## reset-to-track check with the pad menu installed, `--decomp on`: wobble 0.41 rad/s (2026-11-08)

`WITH_CHEATS=1 tools/mod_reset_check.sh --decomp on --reset-only` (cheats installed, so Select reaches reset-to-track 8 vblanks late) fails "an angular rate of 0.41 rad/s in the first 10 steps (max 0.3)";
the same run with `GT_PAD_MENU_HOLD_BACK=0` passes, and `--decomp off` passes either way. The restore zeroes the rates; with the later Select it lands at another moment of the crash tumble and the
springs still oscillate (cf. the rollover `--recover` note). A timing sensitivity of the check's calm criterion, not a restore bug; not investigated further.

### func_08945F6C: a host multiply where the asm has `mul.s` (inf * 0 gives the host's NaN)

**Symptom.** With the flag word at `0x08CF2F08` set, the rollover mod saw `--decomp on` frames differ from `--decomp off`. No route or synthetic case ever ran the function with the flag set.
**Cause.** The decompiled C wrote `a * b` for the asm's `mul.s`; `inf * 0` (and NaN operands through it) is `0xFFC00000` on the host, `0x7FC00000` on the PSP: `psp_mul` exists for that. 1 of 46 comparable cases of 256 with the flag set showed `RAM at 0x09ED830B: original FF, decompiled 7F` (body + 0x708, the atan2 argument's NaN sign).
**Fix / workaround.** `psp_mul` on every multiply of the function. The synthetic generator now has per-function scene pokes (`host/synth_case.cpp: scene_pokes`; odd cases set the flag word, restored after each case) and edge floats (NaNs of both signs, -0, denormals, infinities) for the two atan2/sine helpers it calls. 256 cases: 46/46 equal after the fix. The default 8 cases per function do not reach the NaN: use `tools.decomp_gate synth --only 0x08945F6C --cases 256` to see it. **Other decompiled floats:** any `*` on floats the asm does with `mul.s` can do the same; `tools.progress`-style audit of `src/` for plain float multiplies is open.

Found: 2026-11-08 · host/synth_case.cpp, src/game/unsorted/hot_batch_112.cpp

### `--decomp on` and `--decomp off` follow different timelines on a pad route (reset check "failed" in `on` only)

**Symptom.** `tools/mod_reset_check.sh --decomp on` failed (rate 0.37 rad/s in the first 10 steps, max 0.3) on main after batch 333 while `off` passed; subsets of batch 333's registrations passed or failed in combinations (A+C fails, A+B, A1+C, A2+C, C alone pass).
**Cause.** Not a decompiled function: all 11 candidate functions are never called on the reset route (`GT_DECOMP_DENSE`, `--decomp diff`: calls 0). The two modes follow different timelines before the reset: at game step 30, with the car at rest, the pad counter reads 6230 (`on`) vs 6642 (`off`) and the rates differ in the sign of ~0.00; the restore picks another pose (x = -297 vs -305). The springs' transient after a zeroed restore is 0.25 (`off`) to 0.37 (`on`), above the old 0.3 limit.
**Fix / workaround.** `tools/mod_reset_check.py` judges what the mod promises: no rate at 0.6 (the crash's spin) in the window, every rate below 0.1 from t=60 to t=120 (0.04 at most in the runs), the first 10 steps below 0.45 (clean runs peak at 0.25-0.37, the rates-not-zeroed sabotage at 0.50 in `on`). The restore step's own line cannot be judged alone: `--decomp on` logs the first integration step at t=0. A check whose margin is this small is a smell: judge what a mod promises, not one run's transient.

Found: 2026-11-08 · tools/mod_reset_check.py

## `call_guest` of the road query from a mod tick is not frame-neutral (2026-11-09, reset-to-track research)

**Symptom.** A reset-to-track build that called the game's road query from the API v2 tick (~30 queries per candidate pose, never pressing the button) diverged from the
stock game in the check's byte-identity run, at a different vblank in each run (3630, 5100, 5580, 8220 off; 9540 on). With the same tick and a block allocated but **no query** the 691
frames were identical.
**What it is not (measured).** The query writes nothing in guest RAM outside the callee's own stack: a full diff of RAM (`0x08800000..0x0A000000`, 6.3 M words) around 6 queries found 0
changed words outside `[sp - 0x8000, sp + 0x100)` (17-230 stack words), the 14-word record excluded.
**Suspects (not tested).** `gt::call_guest` (`host/guest_call.cpp`) runs `dispatch_boundary` after every callee function, so virtual time advances and a poll runs; and it copies the callee's VFPU
state back into the thread (`host/mod_services.cpp:110`), which the interrupted thread may still use. Either perturbs a run chaotically. **Rule:** a mod whose frames must stay identical to the stock game must
not call guest code from the tick; the shipped reset-to-track therefore decides from the car's own path (API 1) and never calls the game. Reviving the query needs a host-side time/VFPU-neutral `call_guest`.

## Same-build runs diverge after the route and, under load, mid-run (2026-11-09)

Two runs of the same build and route (`tools/mod_reset_check.sh`, baseline against a toggle run) have identical frames until the route ends and then differ from vblank 21654 vs 21656 (route end 18825:
the first difference is 2829 vblanks after it, in the idle phase). On a loaded machine (other sessions on the CPU) two baselines also diverged mid-run (frame 5100 of 700; 402 instead of 700 frames dumped),
so the identity verdict is not reproducible then. Not investigated. The reset check therefore compares frames up to `POST_ROUTE_VBLANKS` = 2500 after `script done` (just before the measured divergence) and
fails by itself when the log has no `script done`; re-run on a quiet machine when a baseline-vs-mod difference shows mid-route.

## Frame dumps of two runs on the same pad route drift apart after one dropped present (2026-11-09)

The orbit-camera and draw-distance checks failed with gt-mods main too: HUD digits "changed", frames after the F9 toggle
"differed", draw-distance 2.5 changed "38 % of the picture". The game was not at fault: tick counts, virtual time, the game's
frame counter and flip counts match exactly between two runs (25k vblanks, scale 1.0 vs 2.5). The dumps were. `frame_dump`
numbers *presented* frames, and a present is dropped when the GE worker is still busy, so one drop in one run shifts every later
dump number by one: frame N of the two runs is no longer the same game frame (the lap timer shows it, 0'58.300 vs 0'58.316). The
`vblank` label on the `[frame-dump]` line does not help either: it is read when the GE worker dumps, which lags under load. Which presents
are dumped is now decided by the vblank too: the first present of each bucket of `GT_FRAME_EVERY` vblanks (`host/dump_bucket.hpp`, ctest
`dump_bucket`), not every Nth present (a drop would shift the count and two runs would dump disjoint vblanks) and not `vblank % N == 0`
(the game presents every 2 vblanks, on odd vblanks for whole stretches, and the modulo would never fire). The
dump line now also carries `present_vblank` (the vblank the present was requested at) and the checkers pair frames by it, and as a
second guard compare pixels only where the lap-timer pixels match, with a floor on how many frames were compared. Related: once
the orbit is applied to the layer view the game draws the trackside wall on the camera's side at yaw 90 and it can hide the car,
so the car-centring check only holds from yaw 135 up.

Follow-up (same day, review of the checkers): the pairing key is exact, so two runs only pair where both dumped the same present vblank. The bucket rule makes
that the normal case, but a run that presents on odd vblanks where the other presents on even ones (a 30 fps phase shifted by one vblank) shares almost no key:
the verdict is then "only N common frames", a false FAIL and not a weakening of any gate. The lap timer is the identifier of a game frame
(`tools/lap_timer.py`): its mask is the digit STROKES only (short horizontal and vertical runs of white), so the scene behind it, which has no backing, does not
change it (on real frames the pairs with different masks differ only in the last digits, a game step); an empty or frozen timer identifies nothing and never counts
toward a floor. After the toggle the residual differences were explained, not absorbed: for ~500 vblanks the picture still holds pixels of the orbited frames (nothing clears the colour buffer,
blended draws keep it), hence `TOGGLE_MARGIN = 600`; after that every pair is byte-identical outside the car window except a few at four moments (vblanks 22156, 29352, 36544, 43736: 7 200 apart), where the
only differing pixels are the HUD clock (bottom right), whose digit flips at an instant that moves by one frame between runs (the clock is not locked to the game frame: probably guest virtual time,
which the dispatch-count starvation tick moves with the game's CPU work); inside the car window the rear sprite flickers by up to 2 % of the window (cause not identified).

## The GE stencil is the framebuffer alpha, and GT uses it (Time Trial ghost)

The software GE renderer ignored the stencil (0x24 enable, 0xDC func/ref/mask, 0xDD fail/zfail/zpass ops) until patch 0063, so
every stencil-tested draw covered every pixel. GT's Time Trial ghost is screen-door translucency: a through-mode sprite with a
4x2 8888 texture, alpha test > 0x7F and colour masked off (0xE8 = 0xFFFFFF) writes 0xFF into the alpha of every other pixel
(stencil ALWAYS, zpass REPLACE ref 0xFF); the ghost is then drawn with stencil EQUAL ref 0x80 mask 0x80, so it lands on half
the pixels. **Only the stencil writes the framebuffer alpha** (PPSSPP `GPU/Software/DrawPixel.cpp`): outside clear mode a
draw with the stencil test off keeps the old alpha (blending reads it, never writes it); only clear mode (0xD3 alpha bit)
and stencil ops change it. Writing the fragment alpha there instead (as both of our renderers did) left alpha bit 7 set on
~100 % of the pixels before the pattern (user's `GT_STENCIL_PROBE` log, 2026-11-10), so the ghost stayed opaque. Found with the F8 trace's per-prim `set` line (the fixed detail fields showed nothing). Races also use the stencil
(an ALWAYS/REPLACE 0x80 pass and an EQUAL 0x80 pass every frame). NativeGE (patch 0064) does the stencil in `ge.frag`
against a snapshot of the target's alpha (the PSP stencil already lives in the GPU colour alpha); the colour alpha is written only by
stencil draws and alpha clears, as on the PSP.

## Menu music cut one buffer in four with `--decomp on`: an emitter body had dropped a `madd` (2026-11-11)

**Symptom.** On the user's laptop, windowed, the menu music cut regularly with `--decomp on` and never with `off`. The 5 s perf
averages were the same in both modes: guest time 1.00x, 44.1 kHz, 80 % of the time asleep. The new per-cut counters
(`GT_PERF_LOG` "audio cuts") showed no late buffers and no host-mixer underruns, but about 106 silent buffers every 5 s inside
the game's own mix, each one buffer long. Not reproduced on the desktop: headless, windowed under Xvfb, with the user's save, all
mods, a CPU quota, or the laptop headless.
**Cause.** `func_08AC7A98`, the music stream thread's decode loop, emitter-drafted in batch 336 before `tools/batch_emit.py`
learned `madd` (603001e). At `08AC7B94` the asm sets `lo = w(+0x10)` (`mtlo`), adds `w(+4) * w(+0x14)` (`madd`) and takes
`mflo $s4`: the address where the next block is decoded. The C kept the `mtlo` and the `mflo` and lost the `madd`, so every block
was decoded at the ring's base and the voice mixer (`func_08AEFFE0`) found a block short and mixed silence. The product is zero for
the first block, so how often it showed depended on how far the stream ran ahead: hence one machine and not another.
**How it was found.** By bisection on the laptop (`GT_DECOMP_ONLY` halves, 60 s windowed runs, judged on the silent-buffer
count; 21 runs). Measure the onset, not a sum over the run: a subset that starts the silence late gives a small sum, and a
threshold above zero threw a real positive away in the first pass.
**Fix and check.** The `madd` is now in the body. Laptop, windowed, `--decomp on`, 60 s: 0 silent buffers (106 per 5 s before).
A scan of all 16,854 registered functions for `madd` / `maddu` / `msub` / `msubu` in the asm (53 functions) found no other body
that goes through `ctx.lo` without the accumulation.

Found: 2026-11-11 · gt_play --decomp on (user's laptop), GT_PERF_LOG audio cuts, GT_DECOMP_ONLY bisection
The gate cannot see it: no route returns from the loop, and the synthetic cases pass with and without the `madd` (1 compared,
0 mismatched, both bodies). The evidence is the laptop measurement above; the old body is its sabotage (106 silent buffers per 5 s).

## Hook crash with `--decomp on`: rare, load-dependent, not reproduced on demand (2026-11-11/12)

"Guest memory access outside PSP RAM/EDRAM at 0x3EEE1474 / 0x00000000", seen only with a mod hook on the world step
`0x0894DD9C` and `--decomp on`. Measured on the `route_nosel` route (900 s, 6 runs at once, `tools/trace_bisect --crash
--repeat 6 --keep-mods` with a pass-through probe mod): **3 crashes in the first 12 runs, then 0 in the next 42** on the same
source (clean main, instrumented builds, `-ftrivial-auto-var-init=pattern`, 12 CPU burners, the slice at MemoryHigh).
The 3 crashes came while another agent's builds and gates ran in the same slice.
- **What the crash is:** `dispatch_function_at` (noexcept) of a guest pc that is 0 or garbage, inside `gt::call_guest`
  (backtraces: an indirect call from `func_089F25E0` and from `func_08866DF8`, two unrelated vtable calls). So a guest code
  pointer was already corrupt: those functions are victims.
- **Ruled out:** fiber stack overflow (deepest fiber stack 120 KiB of 2 MiB; fibers now have a guard page and report the
  deepest stack), a thread switch inside the hooked call (never happened in 6 runs: the trampoline's pc fix-up never runs on
  another thread's context there), uninitialised native locals (pattern init: no crash; clang `-Wconditional-uninitialized`
  over host/ and src/: one false positive).
- **Open:** whatever made the first 12 runs differ (the concurrent load of that moment is the only known difference).
  Retry with `tools/trace_bisect --crash` next to a running full gate before bisecting; a 1-in-6 rate needs 6+ runs a level.
- Note for hooks in general: after `call_original`, a hook's own code sees `ctx` of the **next** thread if the original
  blocked (`--decomp on` at dispatcher level: `fiber::run` returns with the next thread's context). Post-call code that
  reads guest registers must not assume its own thread (none of the current mods does; the world-step hook never blocked).

## The cheat device as an F9 overlay page could not be driven from a real controller (2026-11-13)

**Symptom.** On the user's laptop (Xbox One pad over Bluetooth) SELECT+START opened the cheat device but the menu could not be
navigated or closed; every in-game check (`mod_cheats_check.sh --pad`, `--hotkey`, `--rebind-conflict`) had passed.
**Cause.** lcs's `display_window_input` returns an empty input state while the host settings overlay (F9 / F10) is open, so the
real pad never reaches the host's pad filter; phase 1 drew the device as a page of that overlay. The checks inject the pad with
`GT_PAD` below lcs, which the overlay does not gate.
**Fix.** The device is its own overlay, the host panel (lcs patch 0068), which leaves the input alone (only the keyboard's game
bindings are held back so the panel can read the keys). `mod_cheats_check.py` requires every `menu opened` to be `panel`;
`--sabotage-overlay` (phase 1's behaviour) must FAIL. The real-controller path itself (SDL GameController) has no headless route:
check it by hand.

## Host UI: the panel is translucent, so the compositing and the 5x7 fallback have rules (2026-11-13)

**Straight alpha everywhere.** The overlay texture holds straight (non-premultiplied) RGBA, as the 5x7 look always did; every
present path blends it with source-alpha (SDL `BLENDMODE_BLEND`, Vulkan/DX12 present pipelines). `lcs_host_style.cpp` composites its
own layers with the "over" operator on straight alpha, so a pixel inside the panel is `(r, g, b, 255)` only where an opaque layer
(the pills, the blue bar, the underline) covers it; tests sample those boxes. The Vulkan overlay got a linear sampler of its own
(`settings_sampler`): the 2x raster is shown at 40 % of the window width, and nearest filtering made the glyphs jagged.
**Missing font is not an error.** `tools/setup.sh` fetches Barlow and stb_truetype (`config/ui_assets.sha256`); a checkout that never
ran it draws the old 5x7 look (doubled to fit the 2x texture) and logs `[lcs] host UI font not found` once.

## Synthetic cases miss compares against magic constants; the route gate catches them (2026-11-13)

PR #602's shared helper `register_module_once` registered its module when `a1 == 1`; the asm loads `0xFFFF` into `v0` and branches
`bne v1, v0` (0x0898DB00, 0x089BE9BC), so the real condition is `a1 == 0xFFFF`. Its synthetic gate passed (random arguments almost
never equal 0xFFFF), and only the verdict's route gate saw it: both callers mismatched on every route and the boot aborted.
**Rule:** check every branch condition of a rewrite against `tools.disasm`, above all compares against a register just loaded with
a constant; a synthetic pass does not cover the rare-value side of a branch.

## Two verdicts at once can lose the git ref lock (2026-11-14)

Verdict trees are worktrees of one repository, so they share `refs/remotes/origin/*`. Two `tools/verdict.sh` starting together
fetched at the same moment and one failed with `cannot lock ref 'refs/remotes/origin/main'`, printed `no branch …` and stopped
(verdict 615). `verdict.sh` now retries the fetch (5 tries, `GT_FETCH_RETRY_S`, default 20 s) and stops with `fetch failed` rather
than verdict a stale `origin/<branch>`.

## The real GE blob layout, and why a draw hook cannot tell the player's car from the matrix (2026-11-14, deformation SDK probe)

**Blob layout (measured with a probe mod on the `rollover` race route, 5 blobs dumped, 300+ logged).** The spike's "BASE, VADR, VTYPE, PRIM, RET" is the short form. Real blobs
(`0x08B550A8` argument) look like `ATEST 22000001, 17000000, 1E000001, BASE 10090000, VADR 019CDCCC, 21000000, BASE 10090000, CALL 0A9CD40C (texture block), C8FA0000, VTYPE 12000112, PRIM
04040012, C8F90000, PRIM 04040012, ... , RET 0B000000`, then one padding word and the vertices at the VADR (absolute through the BASE before it). The vertex count is the **sum of the PRIM counts**
(strips continue through the same array); vertices are 12 bytes (format `0x112`, s16 position at +6, values normalised to the full s16 range: the scale is in the world matrix). Some blobs begin with
other commands (`DBFF0006 E7000001 DF00003A ...`). `host/mesh_blob.cpp` parses this; the two-PRIM test blob and a real-shaped one are in `host/tests/mesh_blob_test.cpp`.

**Not solved: which blobs are the player's body.** A hook on `0x08B550A8` fires (3175 draws logged in 70 s, `--decomp off`); the display list's latest WORLDN/WORLDD matrix read after `call_original` does
*not* behave like a world position of the model (columns do not form a scaled rotation; positions of blobs near the player do not track the player's physics position under any of four axis maps, nor stay
constant under the chase camera). The matrix is probably composed with the view or flushed later than the call. So "the blobs drawn at the player's position" cannot be found this way; the deformation mod
needs another link between the car and its model (a pointer search from the car object to blob addresses, or the draw call's caller). Probe: scratch mod, not committed.

## The real GE blob layout, and why a draw hook cannot tell the player's car from the matrix (2026-11-14, deformation SDK probe)

**Blob layout (measured with a probe mod on the `rollover` race route, 12 blobs dumped, 300+ logged).** The spike's "BASE, VADR, VTYPE, PRIM, RET" is the short form. Real blobs
(the `0x08B550A8` argument) look like `ATEST 22000001, 17000000, 1E000001, BASE 10090000, VADR 019CDCCC, 21000000, BASE 10090000, CALL 0A9CD40C (texture block), C8FA0000, VTYPE 12000112, PRIM
04040012, C8F90000, PRIM 04040012, ... , RET 0B000000`, then one padding word and the vertices at the VADR (absolute through the BASE before it). The vertex count is the **sum of the PRIM counts**
(strips continue through the same array); vertices are 12 bytes (format `0x112`, s16 position at +6, values normalised to the full s16 range: the scale is in the world matrix). Some blobs begin with
other commands (`DBFF0006 E7000001 DF00003A ...`). `host/mesh_blob.cpp` parses this; a short-form and a real-shaped blob are tested in `host/tests/mesh_blob_test.cpp`.

**Not solved: which blobs are the player's body.** A hook on `0x08B550A8` fires (3175 draws in 70 s, `--decomp off`). The latest WORLDN/WORLDD matrix of the display list, read after `call_original`, does
*not* behave like the model's world position: positions of blobs near the player do not track the player's physics position under any of four axis maps, nor stay constant under the chase camera (the
matrix is probably composed with the view, or flushed at another point). So the draws at the player's position cannot be found this way; the deformation mod needs another link between the car and its
model (a pointer search from the car object to blob addresses, or the caller of the draw). The probe was a scratch mod, not committed; the matrix accessor was removed again for that reason.

### Crash deformation: the dent is not visible yet (2026-11-14) — SOLVED the same day, see FACTS "Container per car, parts with several vertex arrays"

Kept for the path: the copy-on-write redirect on `0x08B550A8` fired but the frames did not change, because the visible body parts are entries whose blob has
**several VADRs** (one run per material/format), which `parse_blob` refused: they were never copied, so never redirected. A non-empty mods dir (even all disabled)
also shifts the race against real time versus an empty one from vblank ~3330, and the mod's own work shifts it again after the hit, so the frame check compares
runs with the same mods dir layout and, after the hit, a zero-strength run of the same mod.


### Crash deformation in place: the game draws copies of some parts from VRAM (2026-11-15)

Not a cache. Logging every blob the `0x08B550A8` leaf draws after the hit (60 distinct) and the vertex arrays its command list reads: the big body entries of the
player's container (`0x090EB4D0`, `0x090F3490`, `0x090F1700`) are drawn from RAM, but other entries (`0x090FADD0`, `0x090FB250`, `0x090EFEB0`, `0x090F08B0`,
`0x090F1700` again, `0x090F2BD0`, `0x090FAC60/0x090FAD10`, `0x090F0C20/0x090F1020`) are ALSO drawn from blobs in VRAM (`0x041xxxxx`) whose vertex arrays are
bytes-for-bytes the container's (same first vertex, same count, same VTYPE; both the command list and the vertices live in VRAM). A dent written only to the
container never reaches those draws. The mod now watches the VRAM blobs drawn (`GT_HOOK_MESH_DRAW`), finds the runs that equal a part's original bytes (`blob_runs`) and
writes the same dented vertices to them (and restores them). Who copies container -> VRAM was not found (not looked for in the guest code: the copies
exist before the first hit and are recognised by content). The earlier "memory stays dented, screen shows ~1 s" was this plus a dent too small to see.
Visibility at 1920x1088 (GPU x4), 17 m/s hit, rear quarter: depth 0.02/radius 0.45/cap 0.15: ~0 px; 0.04/0.5/0.3: ~550 px (roof only); 0.05/0.8/0.25: ~5000 px;
radius 2.0 / cap 0.4: the whole body collapses and the wheels show (proves the vertices drawn are the ones written). The dent lands on the ROOF edge, not the
rear bumper: each part is normalised in its own frame and the body-frame to model-axis mapping (forward z, right x, up y, signs flipped in the check) is not verified.

Roof stripes (2026-11-15, open): the dented roof shows streaky, saw-toothed shading at 1920x1088 (`dent_hires_r6_*`). Denting the 0x118 / 0x11A runs too (formats added) did not change it
(5116 vs 5138 differing pixels), the VRAM copies get the same displacement as their container run, and normals are not recomputed. Likely cause (not proven): overlapping layers
that are each dented in their OWN normalised frame (different displacement for the same world point). A displacement from world position needs each part's transform,
which is not in the entry (FACTS "Part entries of the model container"; the `.data` pointer at `+0x10` is unread).

Roof stripes: SOLVED (2026-11-15). The cause was the assumption that each part is normalised in its own frame: all parts share the car's box (FACTS "Car draw matrix"), so a per-part
frame displaced overlapping layers by different amounts. The dent is now computed in metres in the common frame, the same point moves the same in every part and VRAM copy, and the normals
are tilted with the surface. Seen from behind, a dent along the car's z (into the rear face) is only a depth change: the demonstration aims the hit at the rear-right flank
(`tools/mod_deformation_check.sh` sets the mod's forward axis to x and its right axis to z).

## A vtable-driven "collision" hook that is not one (2026-11-14)

**Symptom.** The world step `0x0894DD9C` copies every car's position, velocity and angles into a record, calls a virtual `+0x1C` on the object at `world+0x18` and copies the
result back: it reads exactly like an external collision solver. **It is a 0x24-byte buffer class (vtable `0x08CC2F18`) whose update just advances positions by velocity x time**
(FACTS "Collision code ... NOT FOUND"). **Check before trusting a "solver" by its call shape:** read the class's slot functions (vtable words in `.data` hold the ELF vaddr; add
`0x08804000`; the world step is reached through a `j` thunk at `0x088A194C` that loads `a0 = [a0+0x54]`, which is why a plain search for the step's address in `.data` finds nothing) and the
constructor's size. Also: `Decompile.java` takes its vaddrs as separate arguments, so build the argument list in `bash -c` (zsh does not word-split).

## `sabotage --synth` silently skipped functions spelled with type aliases (2026-11-15)

Batch 341 declared `using psprecomp::Runtime; using psprecomp::AllegrexContext;` and defined `void func_X(Runtime &rt, AllegrexContext &ctx)`.
`tools.decomp_gate sabotage` only patched `void NAME(psprecomp::Runtime &…, psprecomp::AllegrexContext &…) {`; it printed one
`not found in …` line, ran the whole sabotaged gate (about an hour) and reported `1/15 detected`, the one body that happened to match.
**Now:** the signature may omit `psprecomp::`, and a requested address whose body cannot be found or patched (including a template
body the tool cannot resolve) makes the run refuse before building, naming each function (`unsabotageable_message`). **Rule:** a
sabotage count below the number of functions is never "the others are fine": read the lines above it.

## Two main functions mismatch in the synthetic gate once more functions are registered (2026-11-15)

- **Seen:** the verdicts of #641, #642, #643 and #644 (new decompilation batches 341–344, disjoint function sets, 15 more
  registrations each) all show `@0x088A657C` and `@0x08C70D64` in the first synthetic route group. Every verdict of a tree
  with main's 16,854 registrations before them did not. Neither function is in those batches, and neither is a direct
  caller or callee of any of them; both are on main (`func_088A657C`: open since 2026-10-27, "stale stack words";
  `func_08C70D64`: hot_batch_336, emitter body).
- **Hypothesis, not measured:** synthetic inputs are deterministic per (function, index, seed) (`host/synth_case.cpp`),
  but the runs start from route state, which shifts when the registration set changes. These two functions have latent
  state-dependent mismatches that the new state exposes. To test it: run `tools.decomp_gate synth` for just these two on
  main and on a tree with batch 342, from the same route snapshot.
- **What was done:** #642–#644 were merged with this written in their verdict comments; the two functions stay open.

## The styled host menu stalled the game on every cursor move (2026-11-16)

The user reported the cheat device "va lento al moverse por las opciones". The styled UI (lcs patch 0069) rasterized its whole
1040 x 1024 picture **on the thread that presents** (the one running the GE lists) whenever the view changed: 11-13 ms per move
on the desktop at -O2 (more on the laptop), 98 % of it in `Canvas::rrect` / `Canvas::blend` (callgrind) — and even an unchanged
view cost a 4 MB copy and a 4 MB GPU upload every frame. Patch 0070: the picture comes from a worker thread (newest request wins),
is uploaded only when its version changes, is rasterized at the size it is shown at, and the blend has exact fast paths (opaque
source, transparent or opaque destination, fully covered rows): 6 ms, pixel-identical (hash of 20 frames). Measure with a
standalone bench linking `lcs_host_style.cpp` (perf was not usable here; valgrind/callgrind was).


## A hook that draws a part twice must give the leaf its blob back (2026-11-18)

Re-issuing a car part's draw (the Step 0 probe of the mod draw API, the Step 0 car-replay probe (removed after use)) in a `GT_HOOK_MESH_DRAW` hook: `call_original` runs the leaf `0x08B550A8` (14
instructions: it writes `BASE` + `CALL blob` at the list cursor `word(0x08D6CE00 + 0x5C)` and advances the cursor by 8) **with the context the hook holds, and leaves that context changed**: a0 ends holding the
new cursor (the leaf returns it in v0 as well). A second `call_original` in the same hook therefore drew a "blob" that was the old list cursor: the `CALL` went into the list itself and the rest of the
frame's list was never executed (a race frame with no cars, no HUD; the GE trace stopped after the first replayed part). Fix: save a0 before the first call and restore it before the second, and hand the
caller the cursor after the commands the hook appended (`set_gpr(2, cursor)`). Confirmed: the first fix (v0 only) still stopped the list after the same 4182 prims; with a0 restored the list ran to 7286 prims (6725 without the probe) and the race frame shows both cars.
**Rule for any hook that calls the original twice:** the callee may rewrite its argument registers; copy the arguments first and put them back before every call after the first.
## Why 2,368 functions are never emitted (2026-11-19, `new-functions` research)

Of the 23,208 functions in `recomp/analysis/functions.tsv`, 306 lie outside `.text` (the 2-instruction import stubs of the Sony
libraries: `import_wrappers` in `auto_codegen_report.json`, never registrable and never counted) and 22,902 lie inside it, of which
2,368 have no `runtime.register_function(...)` in `recomp/generated/`. `psp_recomp --auto` is a global CFG discovery: it seeds from the ELF
entry, every `j`/`jal` target found in code it reached, relocated data words that hold code addresses (`relocated_data_code_pointer`,
`relocated_r_mips32_code_pointer`) and `lui`/`addiu` pairs (`materialized_code_pointer`, `relocated_hi16_lo16_code_pointer`, patch 0008),
then emits each reached instruction once (41,467 seeds, 258,051 block entries, 884,604 instructions). A function nothing reaches is not emitted.
Classification of the 2,368 (a static scan of `.text` words, `jal`/`j` targets, `lui`+load/store/addiu pairs within 10 instructions, and
raw 32-bit words anywhere in the ELF; script not kept, numbers reproducible with `tools.shapes` + that scan):

| class | functions |
| --- | ---: |
| no reference of any kind (no `jal`, no `lui` pair, no data word): dead code the linker kept (unused template instances, destructors, copies) | 1,998 |
| a raw data word equals the address (vtable or table slot) but the recompiler did not seed it (no relocation entry for that word, or a word that merely looks like an address) | 246 |
| called (`jal`/`j`) only from other unemitted code | 80 |
| called from a function that is emitted, but from a block the CFG never reached (dead path after a noreturn call, for instance) | 34 |
| `lui`/`addiu` address of it appears only in such an unreached block | 10 |
| padding (all nops) or data that does not decode as instructions | 0 |

Sizes: 867 are under 20 instructions, 960 are 20-39, the rest larger. All of them decode as valid Allegrex instructions, so none is data
misdetected as code.
What it would take to make them gate-able: a patch to `psp_recomp` (next to 0014, which already takes extra boundaries) that reads a list of
extra function seeds (`functions.tsv` entries without a registration) and emits them. The generated code grows by their instructions (about
20 % more functions, mostly small) and `tools.recomp` / the build get slower accordingly. Emission alone proves nothing about reachability:
a gate can only compare such a function with synthetic cases (`tools.decomp_gate synth`), and the 1,998 dead ones have no real callers at all,
so they would be verified synthetically only. Not done: it changes the generated baseline every gate compares against.
## Extra seeds: what the recompiler's discovery scans, and two traps (2026-11-19)

- `collect_initial_seeds` scans every instruction of `.text` for `jal` (not `j`) targets plus data pointers and `lui`/`addiu` pairs, so a function reached only by a `j` tail call, or only by a vtable word without a relocation, is never seeded. Extra seeds (patch 0073, `tools.extra_seeds`) add them; a seed also stops the linear scan of a block that runs over it (`known_seeds.contains(pc)` in `analyze_function`), which is why the generated units that contain them change shape (`tools.extra_seeds verify` proves no entry or block label of the baseline disappears).
- Ghidra sizes can overlap: `0x08ACC93C` is an 8-byte `j`+delay-slot thunk listed with the size of the function after it, so a seed at `0x08ACC944` looked like a split. `effective_sizes` cuts a function at its first unconditional return that no branch jumps over.
- Installing regenerated files with `cp -p` keeps their old mtimes, older than the objects built from the previous content: ninja then rebuilds nothing. `touch` the files whose content differs (`cmp`), or let `tools.recomp` write into the build's own `recomp/generated`.
- The synthetic gate over every registration has 5 mismatches on `main` before this change (`0x0889E01C`, `0x088A657C`, `0x0893D9AC`, `0x08C18650`, `0x08C70D64`): a before/after comparison must expect the same five, not zero.
- **What `tools.extra_seeds verify` proves about bodies (2026-11-19):** besides the superset of function entries and block labels and the identical `functions.tsv`, every baseline block (the code between two `L_xxxxxxxx:` labels, up to the function's closing brace) must be unchanged after the seeds, once the dispatch tables, the `case N: goto` lines and the numeric ids of `invoke_chained_direct<..., id, ...>` (they renumber when a unit gains labels) are left out. The only change a new label may cause is a split: the block then reads as a prefix plus `goto L_new;` and the rest under the new label; following the added labels must reproduce the baseline body exactly. Measured with the 370 Phase A seeds: 258,051 baseline blocks, 0 changed, 0 split (the seeds are function starts, none lands inside a baseline block). Not covered: a change in the unit's trailing text (dispatch scaffolding, registration tables), which the trace, gate and synthetic comparisons cover.


## 2026-11-20: a hook that read `a0` after `call_original` worked with `--decomp off` and silently did nothing with `--decomp on`

**Symptom.** extra-cameras (API v9) set no camera pose with `--decomp on`: 0 `CAM` lines in the check, while the host's own view-load hook counted 64 359 qualifying loads and the SELECT-cycle hook followed every press.
**Wrong guesses.** That the caller of `0x08B568DC` is decompiled and bypasses the dispatcher (it does not: `call_guest` goes through `rt.dispatch_function_at`, the hook table), and the 16-byte rounding of `GuestFrame` against the loop scratch (the
counters show `scratch == aligned`).
**Cause.** The mod's world-step hook did `call_original(ctx); world = gpr(ctx, 4);`. Recompiled (`--decomp off`) `call_original` returns before the body has run, so `a0` was still the world; the decompiled step runs inside `call_original` and leaves another
value in `a0`, `race_cars` found no human car, the snapshot never became valid (`CAMDBG invalid=28799 of 28800`, `snap_vb=0`) and the camera function returned at once.
**Fix.** The host restores `a0`-`a3` when `call_original` returns (test `call_original_restores_a0_to_a3`); mods read their arguments first. **Lesson:** a mod check must run with `--decomp on` too, and diagnostics that count *why* a function returned early (`GT_MOD_CAMERA_DEBUG`, `CAMDBG`) find this in one run.
- **A decompiled setjmp breaks every diff route; the synthetic gate does not notice (2026-11-21).** `0x08B7B2E4` stores
  s0–s7, sp, fp, ra and f20–f31 into a record and returns 0. Its body compared equal in its synthetic cases, but
  installed in `--decomp diff` every route stopped: "diff harness sentinel reached without a pending continuation"
  (exit 3), or locally a guest access outside RAM at `0x08B12CCC`, and the fast gate compared 387 of a 5711 floor.
  Before drafting, leave setjmp/longjmp-like functions (register save/restore into a record) as recompiled code. A
  verdict with any route exiting 3+ or a `FLOOR:` line is a failure even when "0 mismatched" is printed.

### Leaving the Starting Grid hung on the GT logo: `call()` hands back v0 only

**Symptom.** With `--decomp on`, race -> pause -> Exit -> Starting Grid -> Exit stayed on the black GT-logo screen forever
(user report 2026-11-26, ThinkPad); `--decomp off` returned to the Single Player hub.
**Cause.** `func_088D8918` (src/game/unsorted/new_batch_main_21.cpp) arms a deadline with the 64-bit helper `func_088D9C24`
(`now + 5`, v0 low / v1 high) and then waits for it one `func_08B2E2B8` (sleep) at a time. The decompiled body stored a
constant 1 as the high word instead of the helper's v1, so the deadline sat ~71 minutes ahead; it also called the sleep
without its argument (`a0 = 10000` in the asm's delay slot). A first fix read `ctx.gpr[3]` after `call()`, which is still
garbage: `call_guest` runs the callee on a copy of the context and `call()` returns only v0. A 64-bit result needs the
`GuestResult` (`call_guest(..., {}).v1`) or a helper that copies it (`call_keep`, `call_g`, `callf`, `call_virtual`).
**Why the gates missed it.** The function sleeps, so every call is `not comparable` (diff and synthetic), and no route left
a race's Starting Grid. **Found by** bisecting the 1,400 functions merged since 2026-11-24 with a local
`GT_DECOMP_SKIP_FILE` (12 runs of the new `config/pad_routes/race_exit.pad`). A scan of every `call(` followed by a read
of `ctx.gpr[3]` found no other case.

Found: 2026-11-26 · decomp

### Brand logos missing in Car Selection > By Manufacturer: a call lost its second argument

**Symptom.** With `--decomp on` the maker folders of Car Selection > By Manufacturer were empty (no brand logo; user
report 2026-11-26); `--decomp off` showed them. **Cause.** `func_08A17818` (src/game/unsorted/new_batch_main_21.cpp) copies
the selected maker's entry into the global at `0x08CF6244` with `func_08B855E0(0x08CF6244, node + 8)`; the asm sets
`a1 = node + 8` before the branch that guards the call, and the decompiled body passed only `a0`, so the copy read a stale
`a1`. (It also read `0x08CF6244` after the allocation instead of in the call's delay slot, before it.) **Why the gates
missed it.** No route opened that view, and synthetic cases do not check what a callee does with a register the caller
leaves stale. **Found by** bisecting the functions merged since 2026-11-24 with `config/pad_routes/car_maker.pad` and a
pixel check of the folder (11 runs). The same file held the race-exit hang (`func_088D8918`, entry above).
### Missing argument registers: the synthetic gate passes the bug and its fix alike

**What.** The first `tools.call_audit` run found 3 more decompiled calls that drop an argument the original sets, and
the callee reads:
- `func_0888D20C` passes the race index `a1 = b` to `func_088DA788` (it was dropped);
- `func_08A6C528` passes `end, 0` to the reserve `func_08B86674`;
- `func_088ACFD8` passes the source matrix `a1 = a3` to the copy `func_08B4D080`.

Two more passed a stale register that happened to hold the right value (`func_0888B748`, `func_08A641F4`).
**Why it isn't obvious.** With the fixes reverted, the synthetic cases of the three still compare equal
(`decomp_gate synth --only`, dealer: 2, 1 and 2 cases equal): the stale register and the right one point at data the
generated inputs make alike (zeroed arenas, equal shapes), and a copy into the dead stack is not compared. So a dropped
argument is invisible to the gate. Only reading the asm finds it, which is what the call audit automates
(decomp workflow step 5b).

Found: 2026-11-26 · decomp

### 924 dead functions were never seeded: the "entered by a branch" rule counted the function's own branches

**Symptom.** After Phase B2, `tools.extra_seeds select --phase B` refused 925 of the 1,998 unreferenced functions, 924 of
them as `entered-by-branch`, and no more seeds seemed to exist: the functions stayed "not installed", so nothing could
register or verify them.

**Cause.** The rule built one set of conditional-branch targets over the whole `.text`, the candidate's own instructions
included, and refused any function with a target strictly inside it. Every function with an `if` or a loop has such a
target. The spec (emit-unreferenced design, § 4) refuses only an entry that another function's branch enters. All 924
had only their own branches landing inside them.

**Fix.** The rule now keeps, for each target, the sites that branch there, and refuses a candidate only when a site
outside `[start, start + size)` lands inside it. Phase B3 seeds the 924 (`verify: ok`: 924 of 924 emitted, no block of
the baseline lost). The one refusal left, `0x00380938`, has no prologue and no reference.

**Why it isn't obvious.** The rejection report read like the boundary risk the spec warned about (code entered
mid-function), so the 924 looked like a design limit, not a bug. Splitting the rejections by where the branch comes
from showed all 924 were self-branches.

Found: 2026-11-27 · tools

## Pad routes: a press held through a page load, and routes longer than one environment string

A WAIT in a pad route starts looking for its signal only when the presses before it are released (host/pad_sequence.hpp).
A player holds buttons through loads (the throttle through a race start), so a recorded hold would stall the next WAIT;
a trailing `+` on a press now lets the WAIT look while it is held (the converter emits it for holds that span an anchor).
Routes reached gt_native as one environment string (`GT_PAD="$(grep ...)"`); Linux caps one at about 128 KiB, and minutes of
recorded analog input exceed it, so routes are passed as files (`GT_PAD_FILE`). Found while writing the pad route recorder.

Found: 2026-11-30 · host/pad_sequence.cpp, host/pad_script.cpp, tools/pad_record.py

## Routes passed as GT_PAD_FILE lost logical time: dealer timed out under load again

**Symptom.** From the pad route recorder (#1333, 2026-12-01 12:07) on, `dealer` (then `garage`, `challenge`) timed out
(exit 97) in most verdicts: 5 of 5 on the 12-thread helpers and 3 of 5 on the desktop, always after a main-menu WAIT
(`2 seeks since vblank N, none to 0x1cdb3240`); before it, 0 of the last 60 verdicts. Alone, every run passed. **Cause.**
The logical-time fix of 2026-11-05 (above: a scripted run never skips vblanks) detected a scripted run by `GT_PAD`, and
#1333 made the gate pass routes as `GT_PAD_FILE` with `GT_PAD` unset, so every gate route skipped vblanks under load
again. A/B tests between builds with and without the recorder showed nothing, because both ran with `GT_PAD_FILE` and
so both had the bug. **Fix.** `gt::keeps_logical_time` (host/scripted_run.hpp, CTest `scripted_run`) counts `GT_PAD`,
`GT_PAD_FILE` and `GT_PAD_RECORD` (a recording keeps logical time too, or its vblanks would not match its replay).
**Lesson.** When an input moves to another variable or file, grep for every reader of the old one, not just the parser.

Found: 2026-12-01 · host/gt_kernel.cpp, host/scripted_run.hpp, tools/decomp_gate.py

## Formal equivalence spike: ESBMC works, CBMC cannot parse our C++; three ways to get a vacuous PROVEN

**Spike (2026-12-03, plan `docs/superpowers/plans/2026-12-03-formal-equivalence.md` Task 0).** The 3 functions were
`func_08908098` (no calls; a loop on the decompiled side), `func_08975FDC` (4 calls, one through a vtable) and
`func_08973898` (calls through a helper; not run).

- ESBMC 8.8 proved the first two equal to their recompiled originals in 77 s and 100 s, with the whole RAM
  symbolic.
- With s0 flipped at the decompiled entry (the gate's sabotage), both came out DIFFERENT in under 15 s.
- CBMC 6.11.0 cannot parse `<initializer_list>`/`<type_traits>` from libstdc++ 16: its C++ front end stops at
  C++11.

**What made it work.**
- *Memory.* A 32 MB RAM copied per run never finishes converting: a struct copy is materialised, and `memcpy` is
  unrolled byte by byte. The working model is one symbolic entry array shared by both runs. Each run keeps an
  overlay (value plus a store stamp per byte), and a call starts a new epoch on a fresh symbolic base. All of these
  are O(1) array operations.
- *Counterexample traces.* A trace over 32 MB arrays takes minutes to print, so runs use `--result-only` for the
  verdict.

**How a run can say "VERIFICATION SUCCESSFUL" and check nothing.**
1. `--no-unwinding-assertions` silently drops every path past the bound, including a harness setup loop. The
   result is 0 VCCs. The harness now has no loops.
2. A precondition (`__VERIFIER_assume`) placed on the harness's own reads pruned every decompiled path. Harness
   reads now bypass the preconditions.
3. Too small a RAM for the dead-stack window made every probe assumption false.

In each case the sabotaged twin also passed, and that is what caught it. Every verdict now needs three runs:
- the sabotaged twin must FAIL;
- an `assert(0)` after each run must FAIL, to show both runs' ends are reachable;
- otherwise the verdict is UNKNOWN.

**Two false DIFFERENTs and their fixes (model, not code).**
- *Objects in the free stack.* An input pointer aliasing the dead stack below the entry sp, where the original
  spills, is not a real game state. The fix is a precondition: neither run reads the dead stack at entry before
  writing it. It applies only before the first call, because after a call a callee may have written there.
- *Spill slots.* The original's callee-saved spill slots are private to the caller. A decompiled body without
  `SavedRegisters` does not write them, so the memory check at calls excludes them.

Found: 2026-12-03 · tools/equiv (spike), tools/setup.sh

**On real functions (sample of 15, same day), more of the model had to follow the game, not the C++:**
- `SavedRegisters` copies f20-f31 in a 12-trip loop, so at unwind 8 every function using it is vacuous. A proof
  whose end is unreachable is retried at unwind 32, then 128.
- Argument registers carry scratch:
  - GCC takes $t0-$t3 first;
  - a delay slot fills $a1 for a call that is then skipped (func_089CC4C0);
  - `call_set` writes its list into the context.
  A register counts at a call only when both runs set it since their previous call.
- The solver picks inputs no game state has: an object pointer, or a global with the stack laid over it, landing on
  the original's spill slots. The original then restores a clobbered s0 (func_08A29268, func_08A2DC28). The
  original's accesses other than its own spill/restore are kept out of its spill area, and a misaligned lw in the
  original is a precondition (the PSP faults).
- GCC puts a prologue spill in the first branch's delay slot (func_08A29268's s0). The extractor reads that slot.
- Cost:
  - Byte-level RAM was the bottleneck. RAM in 32-bit words took func_08975FDC from 348-492 s to 170 s and
    func_089CC4C0 from over 900 s to 1,284 s, with the machine at load ~100.
  - The VFPU is left out when neither side touches it.
  - Boolector and Z3 were no faster than Bitwuzla.
- Diagnosis: a DIFFERENT run is fast (the solver finds a model), but a counterexample trace over the 32 MiB arrays
  takes longer than the proof. A 1 MiB model prunes every path that touches a global (0x08Dxxxxx lies outside
  it). `--why` bisects over numbered checks instead.
- First real finding: func_08A29268 (registered `Word`) leaves another v0 than the original on the path where the
  string is the static sentinel. No route takes that path. The body that #1361 replaced in func_08873194 is DIFFERENT
  in 24 s.

## Formal equivalence over the drafts no route reaches: a third proven, and the timeout must be CPU time (2026-12-04)

**Phase 2 run (plan Task 7).** 2,097 drafted functions that no route or synthetic case compared, in 9 lists over the
desktop and the two helpers, 2 batches per machine, `--timeout 600 --skip-complete`. The first 773 decided:
- PROVEN 257 (33 %): 8 complete, 249 bounded (unwind 8 or 32; the complete run skipped for speed).
- DIFFERENT 129: drafts that differ from the original for some input, or a gap in the model; not triaged yet.
- UNKNOWN 387: 326 timeouts, 8 out of memory, 5 register or computed jumps, 3 solver or parse errors.

**Timeouts were load, not difficulty.** On a helper, two ESBMC runs beside a verdict's full gate put the load at 43
on 12 threads; verdict routes timed out (1379, 1380) and proofs ran out of wall clock. ESBMC now runs under
`SCHED_IDLE` on the helpers (`gt-ops/hidle.sh`), so routes always win the CPU, and the per-run timeout is the model
checker's CPU time (`RLIMIT_CPU`; the clock bound is six timeouts, a safety only). A wall-clock timeout made a verdict
depend on what else the machine ran.

Found: 2026-12-04 · tools/equiv/run.py

## Helper verdicts lost their last routes to the CPU lock's 30 minutes, and landed anyway (2026-12-04)

`tools/cpu_lock.sh` runs its command under `timeout 1800`. A verdict's full gate held the lock for all its routes at
once. On the helper laptop the routes ran about 1.7 times their nominal length (verdict 1380: the hold started 08:50:47,
was cut at 09:20:47). The routes still running then (buy, challenge, challenge2, save_challenge, save_dealer: the shortest,
started last) were killed with no exit code. The gate printed `exit ?` and "no report" for them and summed the rest.
`landpr.sh` checked `exit 124` and `exit [1-9]` but not "no report", so every helper verdict merged with those five
routes unverified (1338, 1362, 1374 and others).

Fixed in two places:
- `tools.decomp_gate` splits a gate's real-time routes under the lock into holds (`lock_holds`). Each hold is planned with
  longest-first scheduling on the machine's route slots to fit 30 min with the routes `GT_GATE_SLOWDOWN` (default 2)
  times slower than nominal. A route longer than that on its own gets a hold of its own. Without the lock nothing
  changes; synthetic routes stay in one command.
- `landpr.sh` (gt-ops) fails a verdict with any "no report" or `exit ?` route.

Found: 2026-12-04 · tools/decomp_gate.py, tools/cpu_lock.sh

## tools.equiv: register tail calls, the "no tail call" mark and jump tables without a relocated load (2026-12-04)

82 of the 83 undecompiled functions with a `jr` not via `$ra` are virtual tail calls (`lw $t9, slot($vtable); jr $t9`
after the epilogue), not jump tables; they were all UNKNOWN. Modelling them as a call to the dynamic target, then exit,
hit two traps:
- The harness marks "the decompiled side made no tail call" with `ctx.pc == 1` (`SENTINEL_PC`). With the vtable in
  symbolic memory, ESBMC picked a slot holding 1: the original called it, the decompiled side's `tail_call(1)` looked
  like no tail call, and every such function came out DIFFERENT ("same number of calls"). The original side now assumes
  the target word-aligned, as every code address is (a `jr` anywhere else faults).
- A jump table does not always load its target through a relocated `lw` (`lw $a0, %lo(table)($v0)`): GCC also builds
  the address with `lui`/`addiu` (relocated), adds the scaled index and loads with a plain `lw $a0, 0($v0)` (08820DF8,
  088C12B0). Checking only the load's relocation took those for tail calls. `register_jumps_are_tail_calls` now also
  traces the load's address registers back: any relocated value there makes it a table (UNKNOWN). Over the whole EBOOT,
  433 functions with register jumps pass and 236 do not; every pass that has a relocation near its `jr` reads the
  target through two loads (a global object, then its vtable), which a jump table never does.

Found: 2026-12-04 · tools/equiv/extract.py

## Import stubs look like empty leaves on disk; a "decompiled" stub replaces a Sony import with nothing (2026-12-04)

`.sceStub.text` (ELF `0x4767F8`, `0xA48` bytes, runtime `0x08C7A7F8`–`0x08C7B240`) holds one 8-byte stub per imported
function. In the ELF each stub reads `jr $ra; nop`. At run time the generated registry binds the stub address to its
HLE import (`runtime.register_function(0x08C7ACB8u, &import_18, "sceLibFont::0xEE232411")`).

The drafters took 28 of these stubs for empty leaf functions and wrote bodies that do nothing. `tools.equiv` proved each
one PROVEN, because it reads the same unlinked bytes. A `GT_DECOMP` registration at a stub address replaces the import:
- **#1387 merged 7.** The boot check still passed: save_garage never needed those imports.
- **#1391 failed its boot check with 21 more.** The pad script waited for a GT.VOL seek that never came
  (`WAIT seek=609789632 timed out after 12000 vblanks`). Bisected with `GT_DECOMP_ONLY` subsets of the PR's 189
  functions on one build: all 189 fail, one quarter fails, then one group of 8 stubs.

The diff gate cannot see it: both sides of a case run the same no-op when nothing calls the import, and a stub is not
game code.

Fixed: the 7 registrations are gone from main. `tools.import_stubs` (also a real-dump test in
`tools/tests/test_import_stubs.py`, so every verdict's pytest runs it) fails on any registration in `.sceStub.text`.
Stub addresses are not decompilation targets; keep them out of draft pools and proof lists. `tools.progress` and
`tools.progress_map` leave them out of their totals (22,902 functions to decompile, not 23,208) and print them on an
`imports:` line.

Found: 2026-12-04 · tools/import_stubs.py

## tools.equiv does not see an argument the decompiled call omits, and call_audit skipped helpers (2026-12-05)

Proven batch 5 (PR #1401) failed its boot check at once under `--decomp on`: `Guest memory access outside PSP RAM/EDRAM
at 0x00000027`. A `GT_DECOMP_ONLY` bisection over its 245 functions named 0x0893769C alone. Its install path calls
0x089372C8 with `a1 = sp` (the name buffer, set in the delay slot of the `beqz`) and `a2 = 0x08CA21C8`; the C passed only
`{self}`, so the callee read the caller's stale `a1`, the loop index 0x27, as a string. gdb with `catch throw` and a
breakpoint on `gt::call_guest` printing `$rdx` (the target) and the argument list showed the last call before the fault.

Two checks missed it:
- **tools.equiv** proved it, complete. The harness counts a decompiled-side argument register only when the decompiled
  code set it since its previous call (`d_unset`): it cannot know a callee's arity, so the original's scratch writes are
  no difference. The price is that an argument the C omits is never compared, whatever the callee reads. A proof says
  nothing about a missing argument; `tools.call_audit` is the check for that class.
- **tools.call_audit** read only `void func_XXXXXXXX` bodies. 0x0893769C's body is one call to a local helper
  (`register_indexed_object`) that makes every call. It now appends the body of each local helper a function calls,
  with literal arguments in place of the parameters (a helper's `call(rt, ctx, install, ...)` is checked against the
  address passed as `install`). Unpaired calls of an expanded helper are compared with the C call passing the most
  arguments: `report_value` (proven2/4) switches on an enum parameter and its dead cases pass fewer.

Over main the expansion found one more real omission, older than the proofs: 0x089B2014 erased a vector range through
0x08BF9B6C without its `a2` (the range end), at two sites; both pass it now. The 244 other functions of batch 5 are clean.

Found: 2026-12-05 · tools/call_audit.py

## call_audit missed arguments set before a branch to the call (2026-12-05)

Batch 5's second verdict (PR #1401) mismatched 0x089AB6D8 in every synthetic scene: it called 0x089A6A68 with no
arguments, where the original sets `a0 = self` before a `bnez` and `a1 = sp` in its delay slot, then branches to the
`jal`. `tools.call_audit` restarted its window at every branch target, so a register set before the branch never
counted. `call_sites` now joins that window with a must-dataflow over the function (`flow_sites`): a register counts at
a `jal` when every path since the previous call writes it, delay slots included (a branch-likely's only when taken), and
a `j` inside the function is followed. A register set on one path only still does not count.

Over batch 5 it found three more (0x088DF180, 0x08A9C594, 0x089B8C18: an index, a stack buffer and a list node), over
batch 6 one (the `optional_value_test` helper's 0x08A2AA84 call without its `a1 = 0`), over main 23 new hits.
tools.equiv proved all of them: an omitted argument is invisible to it (entry above).

Found: 2026-12-05 · tools/call_audit.py

## tools.equiv: the solver's NaN bits are free per evaluation, so a float that only passed through was DIFFERENT (2026-12-07)

Five repair sessions left their draft unchanged (08B7B2E4, 0889A01C, 08927B84, 0889968C, 08B56960): "the C already
matches the asm, the proof model must be wrong". They were right. The tool said `equiv: memory at exit` / `memory at
call` for functions that store a callee's `$f0`, save `f20`-`f31` (a setjmp), or copy a VFPU quad.

**Cause (reproduced).** ESBMC's float theory has one NaN and leaves its bits free per evaluation: with
`x = nondet_float()`, `bit_cast<uint32_t>(x) == bit_cast<uint32_t>(f(x))` fails (`0xFFFFFFFE` against `0xFFFFFFFF`, both
NaN patterns) and so does the same `x + y` evaluated twice; only the identical SSA term gives the same bits. The harness
makes the callee's `$f0` one nondet float and each run copies it into its own context, so the two `bit_cast`s of the same
value are different terms. `same_float` papered over it for registers (two NaNs equal, which also hid real payload
differences); memory words have no such clause.

**Fix.** `--fp2bv` on every run (floats as bit vectors: a NaN keeps its bits through copies; `-x` and `fabs` are
exact), `same_float` compares bits, and a PROVEN of a float program must pass the hazard run (`--nan-check`, plus the
header's check on sqrt/rounding/min/max arguments): a NaN that can reach a float operation is UNKNOWN, because the
model's NaN for an operation is not the hardware's (`x + y` equals `y + x` in the model). The five functions are PROVEN
in 10-33 s (they were DIFFERENT after 40 s). Spec: "Floats and NaN payloads".

**Re-proved (2026-12-07/08, 3 GB slice, `--timeout 300 --skip-complete`).** Of the 172 DIFFERENT functions of the census
that use the FPU, the 48 smallest (52 to about 300 bytes) were proved again: 29 PROVEN (0 before), 10 DIFFERENT (real:
calls, `a0`/`a1` at a call, `s0`; nothing about NaNs), 3 UNKNOWN by the hazard run, 6 UNKNOWN by the 300 s timeout.
Of the 37 FPU functions the census had PROVEN under the old model (a draft known): 33 stay PROVEN (28 only move floats),
2 arithmetic ones become UNKNOWN (hazard), 1 is killed at 3 GB (`088CF168`; the verdict machines have 12 GB).

**Cost.** A function that computes on symbolic floats is no longer PROVEN on the model alone (UNKNOWN: its input can be
a NaN). Before, its float result registers compared NaNs as equal, so such a proof ignored the payload.

Found: 2026-12-07 · tools/equiv/run.py, tools/equiv/harness.py, tools/equiv/include/psprecomp/runtime.hpp

## tools.equiv: units split across files, overlapping sizes, jump tables and calls into the next function (2026-12-07)

90 of the 1,152 functions still missing from main got no verdict because the extractor reported them unsupported. Over
those 90, before: 0 PROVEN, 0 DIFFERENT, 90 UNKNOWN. After: **28 PROVEN, 8 DIFFERENT, 54 UNKNOWN** (22 of them killed
at the 3 GB slice, 27 a DIFFERENT that may only be a callee that never returns, 5 unsupported by design). What was in
the way:
- **A unit holds a fixed span of code (0x8000 bytes).** A function crossing a boundary has its last blocks in the next
  `generated_unit_NNNN.cpp`: "call continuation L_X outside the function" (0880BFC8, 089426C4, 08B3B900). The extractor
  now carries on at the next unit's first label inside the range, skipping the dispatcher that precedes it.
- **`functions.tsv` has overlapping entries** (08864A74 has size 128 but the function at 08864AC8 starts inside it).
  The body then ran into the next function's blocks. The end is now cut at the next function's start.
- **A `j` into the middle of another function** (`j 0x0886309C` with `lw $a0, 0($a0)` in the delay slot: 08863340, 12
  more) is a tail call to that address; the decompiled side writes `tail_call(ctx, 0x0886309C, ...)` for it, so the
  oracle compares the same call. Before, only a jump to a function's entry was a tail call.
- **A call whose return address is the next function's start** (a call that never returns, a throw helper; 27
  functions) is the call, then a tail call there. A decompiled side that stops after the call differs from that model, so
  its DIFFERENT is reported UNKNOWN: the difference may be only that the callee does return. Modelled as such it can be
  PROVEN when the draft tail-calls the next function (08ACCD54).
- **Jump tables.** The table's words are in `.rodata` as R_MIPS_32-relocated words, the file value plus the load base. A
  table is the run of them the function's own relocated `lui`/`addiu`/load pairs point at, **cut at the first entry
  outside the function**: the run goes on into the next table's data (088D13E0's reached 20 entries for a 7-case
  switch, and a vtable store is a run of code pointers too). Both runs read those words as constants through a hook of
  `Ram::read_word`, not through a lookup that replaces the original's load: 08AD9CD4's draft reads the table from memory,
  which a constant lookup only on the original's side made DIFFERENT. An index outside the table fails `equiv: jump
  table`; a DIFFERENT that disappears when those lookups are pruned is UNKNOWN (08B5C154's draft assumes an assert never
  returns, while the original then indexes past its table).
- **Virtual tail calls with a join** (`lw $s3, 0x88($v0)` before an `if`, `jr $t9` after: about a dozen functions). The old check
  stopped at any branch target. A register written on several paths now counts when every write is a load from memory
  with no relocated address, a move or an incoming argument (a0-a3, t0-t3); a call's `$v0`/`$v1` are a value it
  produced. A relocated value or a constant among the writes still makes it a table.
- **Still unsupported:** `rt.unsupported` (an instruction the recompiler did not lower: 4), and a `jr` through a pointer
  stored in a global (08B1A9E4: `lw $t9, 0x08D68A28`, a relocated address in writable data).

Found: 2026-12-07 · tools/equiv/extract.py, tools/equiv/tables.py


## tools.equiv: a callee modelled as always writing v0/v1/a1/f0 hid a draft that never loaded them (2026-12-08)

0x088E6E14 was PROVEN, then mismatched the synthetic gate. Its original loads `v0 = word(this)` before a call to
`0x088EF438`, `0x088EF430` and `0x088EF440`, which are `jr $ra; nop` stubs: they leave `v0` alone, so the function returns
the loaded word. The draft never loaded it and returned the result of its last `call_guest`. The oracle gave both runs the
same fresh `v0`/`v1`/`a1`/`f0` after every call, so the two returns were equal in the model and different in the game.

**Fix.** After a call the oracle draws `r_keep` (4 bits) but only for a call target known from its asm
(`tools/equiv/callees.py`): a straight-line leaf ending in `jr $ra` may leave exactly the registers among v0, v1, a1, f0
it never writes. Every other call (dynamic targets such as `lw $v0, 0x18($v1); jalr $v0`, normal callees, import stubs,
whose HLE writes v0) keeps the fresh shared value, so a normal callee's result is not compared against a pre-call v0 on
a path no callee takes (the first version allowed it for every call: 7 of 20 sampled PROVEN functions became DIFFERENT;
the narrowed one, 0). Where a callee may leave the register alone, the original keeps its own value and the decompiled
side's `GuestResult` carries the callee-copy's entry value; a draft that does not load what the original loads before
the call is then DIFFERENT. 0x088E6E14 is DIFFERENT again (`equiv: v0`: its stub callees leave the loaded `v0`, which it returns). Argument and temporary registers (a0, a2, a3, t0-t3) still get fresh garbage in the original and keep the
caller's value in the decompiled run (blind spot, see the entry of 2026-12-05).

`$f20`-`$f31` are now compared at exit with the other callee-saved registers (a draft that left one changed was PROVEN).

**Not a hole of the NaN model (#1421).** The 2026-12-08 verdict of PR #1422 mismatched 0x0880B938 and 0x088C066C, which
the proof hosts had PROVEN after #1421 and DIFFERENT before. The proven texts (`rep2-0880B938-1.cpp`,
`rep2-088C066C-1.cpp`: float loaded before the call, `0x08CFFAAC` dereferenced) are PROVEN, complete, with the fixed tool
and equal the asm. The texts that shipped (`proven15_new_batch_main_11.cpp` reads `0x08CFFAAC + 0xF0` without the
dereference; `proven15_new_batch_main_56.cpp` reads the float after the call) are another draft: `tools.equiv` says
DIFFERENT for both. A float read after a call is DIFFERENT too (checked on a copy of the proven text with the load
moved). The proven address was matched to a different draft file when the PR was assembled
(`gt-ops/proven/landproven.py` maps an address to the last `list_*.txt` entry that names it: "last one wins"); the
verdicts hold per text, `config/proven.txt` has no digest of it. **Search pattern for already merged functions:** compare
each `config/proven.txt` address's registered function text with the draft file its PROVEN record was made on.

Found: 2026-12-08 · tools/equiv/harness.py

## tools.equiv: a callee-saved float's spill slot was no spill slot (2026-12-08)

After #1423 added the exit check on `$f20`-`$f31`, a function that saves `$f20` (`swc1 $f20, 0x10($sp)`) and reloads it
after a call came out DIFFERENT (`equiv: fpr 20`, 0880BAD8) though its draft was right. `extract._spill_offsets` knew
only the gpr stores, so the swc1 slot was ordinary RAM: each call's `new_epoch` gave it fresh symbolic content and the
original reloaded garbage, while the decompiled `SavedFloat` keeps the value in a C++ local. A false DIFFERENT of the model,
not of the draft. A `swc1` of `$f20`-`$f31` after the `sp` adjustment (before the float is written) is now a spill slot.
Re-run of the rows that were DIFFERENT: 0880BAD8 and 08927B84 PROVEN; 08B28FDC UNKNOWN (a NaN reaches a float op).

## GT draws its 2D menus in transform mode, not through mode (2026-12-11)

The texture dump first followed only through-mode (2D) texture coordinates, to leave the texels no draw shows
transparent, and masked nothing: GT's menu icons and logos are drawn with vertex type 0x19F (float UVs, colour 8888,
float positions, transform mode), the UVs scaled by the GE's UV scale and offset (commands 0x48-0x4B) and multiplied by
the texture size. Through-mode draws in a boot are few (sprites without texture coordinates). Code that wants "what
part of a texture the game shows" has to follow transform-mode UVs too (`ge_texel_rects`, lcs-recomp patch 0074).

Found: 2026-12-11 · host/texture_dump.cpp

## Garage car view: leaving it takes more than 80 vblanks, and presses meanwhile are lost (2026-12-11)

A pad route through the garage (all-cars save) pressed CIRCLE to leave a car's view and CIRCLE again 80 vblanks later
to leave the maker's folder: the second press fell into the view's fade-out and was lost, so every later press acted one
screen off (a CROSS on a car view presses its Return button). A car's model is read 45-140 vblanks after the CROSS
(GT_IO_LOG). `tools/texture_dump_route.py` waits 260 / 150 vblanks and checks every car's view on the frames.
A maker's folder has one row of cars up to 4 and two rows (column by column) from 5: UP from a one-row folder reaches
its header, which put the first full tour out of step at the first 4-car maker (Amuse).

Found: 2026-12-11 · tools/texture_dump_route.py

## A sabotage restored within the same second runs the sabotaged bytecode (2026-12-11)

Sabotaging a tools/ module (one character changed), running pytest, then copying the original back and running pytest
again in the same second kept failing: Python's `.pyc` check compares the source's mtime in whole seconds and its size,
both unchanged, so the cached sabotaged bytecode ran. Delete `tools/__pycache__/<module>*.pyc` after restoring.

Found: 2026-12-11 · tools/tests/test_texture_dump_route.py

## GT.VOL: integers are bijective base 128, table fields little-endian (2026-12-11)

Reading GT.VOL after GTPSPVolTools' source went wrong twice. The 12-bit page header and entry offsets are packed
little-endian (bit 0 of the page's first byte is the index flag), not MSB-first as its bit reader suggests; and the
entry integers are bijective base 128: each continuation group adds one before the shift (0x80 0x1C is 156, not 28).
With the plain varint, every file offset past the first 127 × 0x40 bytes was off and no compressed header was found.
`tools/tests/test_gtvol.py` pins both.

## Course packs keep their models' pixels elsewhere (2026-12-11)

In `crs/cNNNx` (PACL) a model's texture pixels and palettes are not after the model: the model's size field (+4)
counts them, but they sit in a later section of the pack (the game puts them in video memory). Reading them at the
model's own offsets decodes noise with plausible names. Each model or set whose size exceeds its room in section 0
takes the next unused section of exactly the missing size (`host/txs3.cpp` `pack_objects`). Only a contact sheet
showed it: the garage comparison has no course textures.

## tools.equiv: a branch into the function's own blocks in the next unit was modelled as a call (2026-12-11)

The recompiler cuts its units at fixed addresses (0x08834000, 0x089A4000...), so a function can start in one unit and go
on in the next. `_gather_body` already followed it there, but a branch from the first unit into a block of the second
comes out of the recompiler as `(void)rt.invoke_chained_direct<..., 0x08834008u>(...); return;` or `ctx.pc = X; return;`,
and `extract.tail` turned it into `equiv_orig_call(rt, ctx, X); return;`: a call to an unknown callee with free results,
which then skipped every real call of the rest of the function. 08833FCC's model made 2 calls instead of 8, and every
draft of it was DIFFERENT. A jump to a label of the function's own range is now a `goto`. 20 census functions had such a
jump (11 DIFFERENT, 9 UNKNOWN); 08833FCC's draft is now PROVEN (complete), sabotage DIFFERENT. Found by a Sonnet repair
session that reported the draft already matched the asm.

Found: 2026-12-11 · tools/equiv/extract.py

## tools.equiv: one array per call epoch made every RAM read a choice among 65 objects (2026-12-12)

413 of the 562 UNKNOWN census functions died at the memory cap (exit -9), many of them small (0888ACDC: 184 bytes, 33
calls in four counted loops). More memory barely helped: 12 GB instead of 6 GB took the ten cross-unit ones a few loop
iterations further and no more. The harness gave the entry RAM and the RAM after each modelled call one array each
(`base0` ... `base64`) and pointed `equiv::bases[n]` at them; `Ram::read_word` reads `bases[epoch][w]`. For the model
checker the elements of a pointer array share their targets, so that pointer could be any of the 65 arrays and every
read of an unstored word became a choice over all of them, in symbolic execution and again in the solver. The arrays are
now rows of one uninitialised object (`base_all[EQUIV_MAX_CALLS + 1][kRamWords]`), so the epoch is an index into it.
Same model, same verdicts: 0888ACDC at unwind 32 / 64 calls went from a 6.0 GB peak and 369 s to 1.7 GB and 204 s
(PROVEN both ways; its s0 sabotage is still DIFFERENT and its end still reachable), 08AC6B24 at unwind 4 from 7.4 GB and
541 s to 2.4 GB and 186 s.

Found: 2026-12-12 · tools/equiv/harness.py

## tools.equiv: the original's loops never ended in symbolic execution: registers in ctx.gpr[] and `branch_taken` (2026-12-12)

After the RAM fix above, the census functions that died at the memory cap mostly timed out instead (re-proof of 508:
0 PROVEN in the first 29). 08C4AD04, a 92-byte copy of 0x70-byte records in two nested counted loops, finished symbolic
execution in about a second and then sat in the solver for the whole 1800 s, past 5 GB with Bitwuzla and Z3 alike
(Boolector and CVC5: timeouts at 15 min). Only the original's inner loop was reported "Not unwinding" at the bound;
the decompiled one stopped at its seven iterations. ESBMC's symbolic execution decides a loop exit only when the
condition simplifies on plain variables. It does not see through an array element: `if (g[6] != g[8])` on
`unsigned g[32]` runs to the bound where the same test on two scalars stops at the trip count. It also does not see
through a temporary: `{ const bool t = a != b; if (t) goto L; }` runs to the bound on scalars too. The recompiled
original keeps every register in `ctx.gpr[]` and writes every branch as `{ const bool branch_taken = COND; <delay slot>;
if (branch_taken) ... }`, so each of its loops ran to the unwind bound. Every extra iteration was an infeasible path the
solver had to rule out, through the memory state of every store before it. `extract.registers_as_locals` now gives the
original its registers as locals (`gpr_N`), copied back to ctx before every call and exit (the oracle reads them there)
and reloaded after the call. It also moves the condition into the `if` when the delay slot writes none of its
registers. 08C4AD04 at unwind 8 / 16 calls: PROVEN in 42 s at a 2.6 GB peak. Both changes are needed: either one alone
still runs the loop to the bound.

Found: 2026-12-12 · tools/equiv/extract.py

## tools.equiv: a helper's fixed 8-trip loop sent every loop to unwind 32 (2026-12-12)

After the two fixes above, most census functions were still UNKNOWN. Of the first 22 re-proved on the desktop, 7 ended
at unwind 32: timeouts or the memory cap. A loop with a call per trip costs about 3 times the solver time per trip
(08C30A6C: 10, 38, 116, 178 s for 1 to 4 trips, over 900 s for 8). Their drafts declare a `SavedRegisters` helper whose
constructor and destructor copy s0–s7 in a `for (i = 0; i < 8; ++i)` loop. At `--unwind 8` ESBMC cuts that loop in a
called function (the same loop written in `main` is not cut: not understood). So the decompiled side never reached its
end, the REACH twin passed, the proof was vacuous, and `check()` tried again with every loop at 32, the data loops too.
Now `check()` reads the loops a vacuous REACH run cut ("Not unwinding loop N", on stderr, printed under `--result-only`
too) and unwinds only those, with `--unwindset`: one pass past the bound first, 4 times the bound when cut again. Going
straight to 4 times raised 08C30DAC's data loop with the helper's, and that REACH run alone took 5 GB in 114 s. It
repeats this for the loops cut once those pass (the destructor's after the constructor's) until the end is reached.
Then it lowers back to the bound each raised loop the end does not need. These steps use REACH runs only, which find a
path and are fast. Only when the end is still not reached does the whole procedure escalate as before. The verdict and its record carry the raised loops
(`unwindset`). No `EQUIV_*` define adds or removes a loop, so the loop ids of a REACH run hold for the proof and its
twins. Measured by hand with only the `SavedRegisters` loops at 9: 08C30DAC PROVEN in 492 s, 08B0D510 in 292 s,
08BF8B64 in 683 s (all three UNKNOWN at 32); 08C30A6C still past 1800 s.

Found: 2026-12-12 · tools/equiv/run.py

## tools.equiv.fuzz: what the fuzz build needed that the proof did not (2026-12-14)

The proof's harness compiles natively with libFuzzer almost as is, but eight things had to change before it found
anything:
- **The entry sp.** sp is drawn like any register, so a random word is almost never a 16-aligned RAM address, and
  every input died at `equiv::valid(entry_sp - 4)`. 08805578 hid this by luck. Now sp comes from `0x09FF0000 - 16 * byte`.
- **Rejected inputs and seeds.** From an empty corpus, every input of 0889A5BC and 08BC9A34 was rejected before the
  first branch: 108 M runs, 0 branches. The runtime returned -1 for a rejected input, so libFuzzer never kept one,
  not even a seed that got further than any other: the corpus never left the empty input. A rejected input now
  returns 0 and is kept when it reaches new code; 08911B80's corpus went from 1 input to 1381 in 20 s. The inputs
  start from 64 random seeds of 4096 bytes, and past the end of an input every value is one heap address, so a short
  input runs further than its first load.
- **Coverage of rejected inputs.** A rejected input may take a branch of the original and then stop, with no
  comparison behind it. The coverage build rolls back the counters such an input changed (a fixture whose branch
  only rejected inputs take showed it covered before).
- **The memory checks.** The proof compares memory at one symbolic address. A random address almost never hits a
  written word, so the fuzz build compares every word either run wrote, with the same exclusions: the dead stack and
  the original's spill slots.
- **The timer during aborts.** A failed `assert` aborts while the 200 ms timer is still armed. The timer then fired
  inside libFuzzer's crash handler, before it saved the input. Every abort path now stops the timer first, and
  `__assert_fail` is interposed for the harness's `assert`.
- **A budget the two runs shared.** The draw counter (200 000 values) ran across both runs, and the decompiled run
  had the same 200 ms as the original. A correct draft of 08BA9498 that read a few words the original had not was
  reported as "decompiled run does not end". The same input now ends in 38 ms. Each run gets the whole draw budget,
  and the decompiled run gets 2 s of CPU time (wall time at nice 19 on a loaded machine made a correct run look like a
  hang). The words the memory comparisons read that neither run had read are fresh draws too; they no longer count
  against the run's budget (another input of 08BA9498 hit it inside the exit comparison).
- **Harness reads outside RAM.** ESBMC reads past the end of its RAM array without complaint, so the harness's own
  spill-slot reads carry no precondition. Natively they crashed the fuzz binary when 08C67F3C moved sp out of RAM by an
  amount taken from its arguments. Such an input is now rejected for the original, and is a difference for the
  decompiled run.
- **Unreachable branches.** The recompiler writes `sc` as `gpr_N = (1u)`, followed by a `beqz` back to the `ll`. No
  input takes that retry. 4 of the 20 branches of 08911B80 (PROVEN) are such retries, and they are the only ones a
  coverage bar may exempt.

First results:
- 08805578 (ESBMC out of memory) is DIFFERENT in 1 s. The draft tests the u32 result of `call_set_value` with
  `<= 0`, while the original uses `blez`.
- 08BDDC68 (96 bytes, ESBMC out of memory) is DIFFERENT. Its v0 at the exit is the callee's, where the original's is
  the reloaded 0.

Found: 2026-12-14 · tools/equiv/fuzz.py, tools/equiv/fuzz_include/

## tools.equiv.fuzz: a tail jr beside a jump table, a hung replay, and NaN payloads that depend on the compiler (2026-12-16)

- **Fault (fixed): `jr $t9` loaded from a vtable, in a function that also has a real switch (08B114CC).** The asm-side
  test `register_jumps_are_tail_calls` is all-or-nothing, so the function counted as "has a table" and `_table_jump`
  turned the tail `jr` into a table dispatch: every input then tripped `equiv: jump table` and a correct draft was
  DIFFERENT after 5 s. `register_jump_kinds` now gives one answer per `jr` (in address order) and `extract_function`
  takes it as `tail_jumps` when the function holds both; the recompiled code must have as many such jumps as the asm,
  else the function is unsupported.
- **Fault (fixed): the coverage replay** (`llvm -runs=0` over the corpus) ran with a 1800 s limit and without
  `-timeout=120`; one hung 20 min in a futex wait. It now has both the flag and a 900 s bound. A killed replay leaves
  no profile, so the verdict is UNKNOWN (coverage unreadable), never FUZZED.
- **Not a fuzzer fault: NaN payloads (088BDEE0, 088C686C).** The recompiled original and the draft are plain host
  `+ - *`, and x86 SSE returns the payload of the destination operand, which the compiler picks for a commutative
  operation (a register operand beats a memory one). 088BDEE0-3 differs at `-O1` and at `-O3` (`FFFFFFFF` against
  `FFFFFF89` in f0) and is equal at `-O0`, where the first operand is always the destination. The real build compiles
  the generated units at `-O1` and the decompiled sources at `-O3`, so no single setting of the fuzzer is "the real
  one", and treating payloads as equal would be more lenient. A draft cannot match by a helper: `fmul_o` and friends
  model one operand order, the original's is the compiler's. The inputs are invented NaNs the game never produces.

## A throw's catch landing pad is not a fall-through, and tools.equiv cannot see the difference

Some functions have no epilogue after a call to a throw helper (0x08B5A9FC, which allocates the exception and calls
0x08B62498, the throw, which calls 0x08B758A4, `_Unwind_RaiseException`). The code after their end is not the next
function: it is the catch landing pad of the calling function (0x08C5779C for 08C576B4). The guest unwinder walks the
guest stack by the return addresses saved in each frame, finds the call-site entry covering the `jal`, restores the
s-registers and ra from the frame slots, and sets `ctx.pc` to the pad.

The drafts that modelled this as "falls into the next function" (an extra call to the address after the end, or `ctx.pc`
set by hand) are wrong:
- They call the throw helper with `call`/`call_set`. Those go through `call_guest`, which sets ra to its own sentinel
  (host/guest_call.cpp), so the throw's frame holds the sentinel. The unwinder finds no handler and runs terminate,
  which prints through StdioForUser. That is the synthetic gate's "import replay: the decompiled run called
  StdioForUser::0xF78BA90A, which the original's run didn't" for 08C576B4 and 08C585C4 (verdict 1486).
- They never write the frame slots the unwinder restores from (sp+0x30..0x38 in 08C576B4).
- The extra call runs the handler a second time.

A faithful draft writes the frame slots as the original does, keeps the frame live, sets ra to the original's return
address (the landing pad's call site) and ends with `tail_call` to the throw helper. A corrected 08C576B4 built that
way compared equal in the synthetic gate.

tools.equiv (ESBMC) and tools.equiv.fuzz both treat the call as abstract and model the continuation past the end as an
extra call plus return (`falls_into`, tools/equiv/extract.py), so the draft and the original look identical to them;
`__main__.py` also turns DIFFERENT into UNKNOWN for a function with `falls_into`. PROVEN or FUZZED says nothing about
this pattern. 08B5A960, 08B5A9C8, 08B5A9FC, 08B75204, 08B6459C and 08B645B4 shipped that way (PRs #1483, #1484; the
gate never compared them, because the original also stops when called with no handler above it) and were dropped.

Found: 2026-12-16 · src/game drafts of the throw helpers and the stream-insert family, tools/equiv/extract.py

## Synthetic corpus: an unaligned `arena:` value dropped its whole recipe without a message (2026-12-18)

`host/synth_case.cpp` (`parse_value`) rejected an `arena:OFFSET` value that was not a multiple of 4, and
`host/diff_harness.cpp` skips a corpus line that does not parse without printing anything, so the case never ran.
`tools/synth_corpus.py` (`valid_recipe`) had the same rule. Hand-written cases for halfword and byte scans need such
pointers (`reg:1=arena:0x10A` is the end of a halfword string), and agents only saw fewer cases than recipes.

On main, 8 of the hand-built recipes of 08B8D5D8 and 3 of 08C55DF0 never ran. Batch b35 lost 14 of 21 recipes of
08B5FB4C the same way before it rewrote them as absolute `imm:` addresses, which only point into the arena in the
scene whose stack placed it there (`arena_base` is 1 MiB below the scene thread's stack).

An arena value may now have any byte offset; word offsets (`word:OFFSET=`) stay 4-aligned, because the host writes
whole words. `tools/tests/test_synth_corpus.py::test_every_committed_corpus_line_is_valid` fails on any committed
corpus line the reader rejects, so a dropped recipe now stops the verdict instead of vanishing. Two other dead lines
went: an unaligned word offset in 08AE4BB0 (never ran; removed) and a double space in 08B8D5D8 (the host accepted it,
the reader did not; normalised).

Found: 2026-12-18 · batch b35 report, host/synth_case.cpp, tools/synth_corpus.py

## Synthetic scene: `operator new` works; agents skipped allocating functions for a wall that was not there (2026-12-19)

Agent briefs since batch b17 said that `operator new` (0x08B62344) and the allocators return null in the synthetic scene
("its heap is empty"), and agents skipped every function whose main body allocates: 126 functions carry an allocation
reason in the skip notes, 125 of them still undecompiled (about 40 % of what was left).

Measured on the registered forwarder `func_08B6461C` (a call to `operator new` and a return), with hand-built cases
`reg:0=imm:SIZE` for sizes 0x10 to 0x40000 (`config/synth_corpus/08B6461C.txt`): all 8 compared equal in each of the
six scenes tried (dealer, race, save_garage, circuit, buy, options). The scene heap serves real sizes. What fails is a generated size: the generator gives a size or
a count a pointer-sized value, malloc (0x08B35840) asks `sceKernelAllocMemoryBlock` for hundreds of MB (the log shows
`[mem] sceKernelAllocMemoryBlock(PDI:ABLOCK, type 0, 0x09ED7D00) failed`), the original prints through
`StdioForUser` (import stub 0x08C7A920), and the case ends `not comparable`. Seen from the report, this looks like an
allocator that always fails.

So a function that allocates is reachable when its sizes, counts, capacities and lengths get small values, from shape
lines or from corpus recipes (`imm:` values). The pool allocators (0x08B2CB18, 0x08B2BFDC) take the pool as a0: give
them the real pool object the caller uses, not a synthetic struct. Briefs now say so.

## Synthetic scene: Adhoc natives compare when `self` is a fake object with a real class vtable (2026-12-19)

Agent briefs since batch b40 said to skip every function that reaches 0x08CF6ED8 (called "the Adhoc singleton holder"):
in the synthetic scene the original never completed them. About 70 of the 288 functions left were skipped for it.

What happens, from the asm (natives such as `func_08A22210`):
- A script native is called as `(a0 = result slot, a1 = &Ref self, a2 = argc, a3 = argv)`, argv being an array of Refs.
  It first casts `self` to its class: `func_08A22050` -> `func_08A21FA4`, which takes the class from a static getter
  (`func_08A21E28`: the global *0x08CF64BC, set at boot) and calls isKindOf `func_08A76F20(obj, class)`.
- isKindOf calls the object's vtable slot +0x24 (getClass) and walks the class's parent at +0x38. An Adhoc object's
  getClass is `lw v0,0xC(a0); bnez v0; j STATIC_GETTER`: the class pointer at +0xC, else the class's static getter.
- If the cast fails, the result is a copy of *0x08CF6ED8 (`func_08A5BAB8`, a Ref copy with add-ref), which is 0 in the
  dealer scene (RAM dump at the synthetic start), and the native reports an error through `func_08A5BB7C`: the case is
  `not comparable`. Generated words never pass the cast, so every case of every native failed this way.

So a corpus recipe that builds `self` (and each object argument) as an arena object whose word 0 is a real vtable of the
class and whose +0xC is 0 passes the cast in every scene, without any heap address. Value arguments (Int, Float) use a
vtable whose value slot reads the number from a field (+0x14). Batch b49 landed 7 of 7 natives this way (#1556).

Two more notes:
- `func_08A76AB4` (and `func_08A2A218`, a jump to it) is a generic Ref copy, `dst = *src` plus add-ref, used with any
  source; only the callers that pass the literal 0x08CF6ED8 touch the nil/holder word. A wall scan that counts every
  call to 0x08A76AB4 as "Adhoc" over-counts.
- The vtable for a class comes from a RAM dump (`GT_RAM_DUMP=DIR:VBLANK` at the vblank where the route's pad script
  ends): scan the data section for vtables whose slot +0x24 is `lw v0,0xC(a0); bnez v0; nop; j GETTER`, grouped by
  GETTER. The dump is game data and stays out of the repo; so does the table built from it.

Found: 2026-12-19 · main session, RAM dump of the dealer scene, batch b49

## Scripted imports in synthetic cases: what a blocking import costs the gate, and what it can and cannot prove

A function whose original reaches `sceKernelDelayThread`, a held semaphore or a refused signal cannot be compared by the synthetic gate: the
kernel refuses the call (`break_kernel_isolation`) and the case ends `not comparable`. Since this change, only inside a synthetic case
(`g_synth_mode && g_synthetic_call`, off with `GT_SYNTH_SCRIPTED=off`) the harness answers such an import itself
(spec `2026-12-21-synth-blocking-imports-design.md`):

- `scripted_nids()` (host/import_lists.hpp): DelayThread(CB), sceIoWrite, sceIoRead. Registers in the mask, the bytes behind pointer
  arguments (4 KiB kept, FNV-1a digest of up to 1 MiB, longer ranges make the original "fault" = not comparable) and the order of the calls are
  compared; the reply is the table's or a recipe's `reply:K=imm:V`.
- `scripted_fallback_nids()`: sceKernelWaitSema(CB) and SignalSema stay recordable (a satisfiable call still runs the HLE); when the kernel
  refuses one *for blocking* (`semaphore wait would block`, `semaphore signal would wake or preempt`, both refused before any state changes), the harness clears the
  break (`clear_kernel_isolation_break`) and answers it. LwMutex contention was not scripted: its lock/unlock are replay-safe (run for real in both runs), so
  mixing real and scripted use of one mutex is the unsound case the spec warned about.
- Report: `[decomp]   scripted imports: N calls in M cases (equal E)`; `tools.decomp_gate` prints the functions whose every equal case used one
  (`scripted_only`), and `config/scripted.txt` + `tools.progress` count them as a separate, weaker tier ("the reply is ours: the code ran past a wait
  the original would have blocked on").
- What the pilots show: **a scripted import proves the function's own calls, not its callees'.** `func_08B10EF0` tail-jumps to original guest code that
  reaches the DelayThread; the decompiled body can only drop or add that jump, and the gate catches both, but a changed delay argument lives in guest code
  that runs identically in both runs. `func_08AEED10` calls the semaphore imports itself, so reordering, repeating, dropping or changing their arguments is
  a mismatch (CTest `import_replay`, and the sabotage runs in the PR).
- A function can also be unreachable for an unrelated reason: `func_08AEED10`'s record ring has length 0 in every scene (no route initialises it), so the
  original hit `break 0, 7` (a divide by zero) and the runtime stopped. `scene_pokes` now sets the length for its odd cases and
  `config/synth_shapes.txt` points the ring word at an arena slot: weaker evidence again, and written next to the shape.

Found: 2026-12-21 · synthetic blocking imports pilot

## Synthetic gate: per-case timeout, `global:` recipes, alloca frames, and the frame_audit blind spot

- **A hang is a mismatch, not "not comparable".** Each case has a time limit (`GT_SYNTH_CASE_SECONDS`, default 3). When the
  original returns and the decompiled body hangs, the case counts as `hung_decompiled` and mismatches; when only the original
  hangs the case is `not comparable`. The child reports `[p]` progress lines and the parent resumes the rest of the cases in a
  continuation child (`GT_SYNTH_RESUME=off` turns that off: then one hang ends the whole function, which is how functions
  such as 08AD2204 and 08C53ED0 stayed uncomparable). `tools/synth_hang_check.sh` is the sabotage: a body that hangs must fail.
- **`global:0xADDR=V` in a recipe** pokes a .data/.bss word before both runs and restores it (once per address, at most 4,
  range-checked at parse time). Shape fields `bytes:"TEXT"` and `self:+OFF` let a holder carry text or a pointer to itself.
  Pilot 0883976C (Adhoc table walker) still cannot compare: it needs an object of the right class in a1's holder at +0x14 and
  the manager at 0x08CF2980; a sweep of 4096 `live:K` objects gave only faults at 0x14/0x64 and "runtime stopped". It waits for
  a recipe built from a RAM dump of a scene that has the object. 08B7E8D8 (353 insns, a parser) was not attempted.
- **`alloca` is a glibc macro** (`alloca.h`): a method named `alloca` fails with "too many arguments provided to
  function-like macro". `GuestVarFrame` calls it `alloca_bytes`.
- **`GuestVarFrame`** (host/guest_call.hpp) is for functions whose original does `addiu rd,rs,ADD; ins rd,zero,0,BITS;
  subu sp,sp,rd` and ends `addu sp,fp,zero`. `base()` is the original's fp. The gate ignores the dead stack window, so a wrong
  ADD/BITS passes it; only `tools.frame_audit` sees it (it compares each `frame.alloca_bytes(n, ADD, BITS)` with the asm, in order).
- **frame_audit was vacuous for structured bodies.** Its regex wanted `psprecomp::` qualifiers and everything on one line, so
  multi-line `GuestFrame frame(ctx, N);` bodies were never checked. Fixed; 30 pre-existing hits appeared and need triage.

- **The timeout is relative for the decompiled run.** The original's run is held to `GT_SYNTH_CASE_SECONDS` (3 s). The decompiled
  run starts its own clock when the original returns and may take `max(3 s, 20 x the original's time on that case)`, at most 8 s, and a function's hung cases together cost at most 12 s;
  the 10 s segment limit does not cut it while it is inside that allowance. A slow body that finishes is equal (`synth_hang_check.sh`
  case d: original 0.4 s, decompiled 4 s). The mismatch text says how long the original took and when the run was stopped.
- **A crash read as a hang where core dumps are slow** (2026-12-21, two verdicts of #1589). `0x0895C394` indexes a two-float local
  with the drivetrain's axle byte, unchecked; the original reads its own stack for a byte above 1, a host array faults (SIGBUS). On the
  tower `systemd-coredump` took over 3 s to write the dump, the dead child's pipe stayed open meanwhile, and the timeout counted a hang;
  on the desktop the same case was "ended without a report", so it did not reproduce. The pair now lives in the guest frame at its
  original offset (compared in 8 scenes, all equal), the children do not dump core (`PR_SET_DUMPABLE`), and a crash is reported as
  one: in the decompiled run it is a mismatch, and the function's other cases still run. **A local array indexed by a guest value
  belongs in the guest frame.**
- **Most "hangs" the timeout found were real bugs, not slowness** (2026-12-21, found by the merged all-function run). The old harness
  killed the whole child after 10 s and kept the tally, so a body that loops forever on one case passed as "compared 1, equal 1":
  - 08968770: the loop re-called `0x08965BCC` with the original a0 instead of the previous answer (`addu $a0,$v0,$zero`).
  - 08907E44: the backward walk tested and stored `a0<<4` instead of the cell pointer (fault at 0x34), and the forward walk
    never refreshed `a1 = s2 + a2` (`addu` in the delay slot of the exit branch), so it spun.
  - 0885BF5C: `0x0885E4DC` takes a1 = the index (`addu $a1,$s1,$zero` in the `bnez` delay slot); without it the loop ran forever.
  `GT_SYNTH_CASE_SECONDS=30` "fixing" 08968770 was the 10 s segment limit ending the child and keeping its first case.

Found: 2026-12-21 · synth-small-gate-features

## `tools.eh_audit`: 584 of the 648 judged decompiled functions with an FDE do not lay out the frame the unwinder reads (2026-12-21)

`.eh_frame` has 774 FDEs; 726 of the registered decompiled functions have one (the spec's "89" was an early estimate). The audit
(`python -m tools.eh_audit`, ~1 s) judges the 648 with a `func_ADDR` body and an sp-based frame and reports 1816 findings in
584 of them: the frame size always agrees (0 `frame-size`), but 1592 saved-register slots (`ra`, `s0-s7`, `fp`) are never
written (`unsaved`) and 224 bodies have no `GuestFrame` (`no-frame`). Structured rewrites keep registers in C locals, which is
fine for the gate (it ignores the stack below the entry sp) and wrong for an unwinder. 341 of these functions reach the throw
routine `0x08B62498` through direct calls. Notes:
- The CFI slots agree with the prologue stores in the asm (`sw $s0, N($sp)`): 722 of 753 checked FDEs match a plain scan; the rest
  are scan artifacts (the same register stored twice), not parser errors.
- The call graph is direct `jal`/`j` only: a virtual call (`jalr`) that throws is not seen, so "not in a throw path" is a lower bound.
- The FDE start is an ELF vaddr already (absptr encoding, `.rel.eh_frame` is applied by the loader): runtime = start + `0x08804000`.

Found: 2026-12-21 · stage 0 of `docs/superpowers/specs/2026-12-21-synth-exceptions-design.md`

## A real return address runs past itself in a generated unit (2026-12-21, exceptions spec stage 1)

A generated unit (about 32 KiB of guest code) handles `jr $ra` itself: `local_pc = ra; goto LOCAL_DISPATCH`, and it only
returns to the host loop when the target lies outside the unit. `call_guest` never sees this: its sentinel is in no unit. A
call that sets `ra` to the real return address and waits for `ctx.pc == ra` (the spec's `call_guest_at`) therefore never
stops when callee and call site share a unit: the callee returns into the **original** caller's code, which runs to its own
epilogue. Measured against `libgt_generated.a`, leaf `0x08B54720` dispatched once: `ra` = sentinel or `0x08B624FC` (other
unit) ends at `pc == ra`; `ra` = `0x08B544A4` (same unit) ends at the value popped from the stack, `sp` + 16. Of the 93
`jal` sites of the spec's 22 throw-site functions, 20 (in 9 of them) are same-unit, among them `08B5AA30 -> 08B5B4F4`.
The same applies through a callee that tail-jumps into the caller's unit. `gt::throw_call` avoids it: only the throw, which
never returns, gets the real `ra`.

## The stop at a throw: what made it work (2026-12-22)

- `__cxa_throw` reaches `_Unwind_RaiseException` through a direct chained call inside the generated code, which the host loop
  never sees. Registering a function at `0x08B758A4` disables chaining into its unit, so the call comes back to the loop.
- A throw out of a nested `call_guest` would leave the loop waiting for its own sentinel: the stop is a C++ exception (not a
  `std::exception`), like `GuestStopped`.
- `GuestFrame` restores sp in its destructor, before a tail call's target runs: `__cxa_throw` would lay its frame over the
  slots the unwinder reads. `throw_call` releases the frame.
- A return address is just past its `jal`, which for a throw is often the next function's entry: look the FDE up at `ra - 1`.
- `0x08B75B04` (rethrow) calls the unwinder from inside its own unit, so the hook does not see it: a rethrow is still not
  comparable.
- **A throw that cannot leave the function is not comparable** (decided from the original alone, before the decompiled run).
  A chain often ends in a callee with no FDE: the original terminates there, no register is ever restored, and comparing the
  callee-saved registers reported 47 false mismatches in the dealer scene on bodies that keep their values in C++ locals.
- **The stop found three real bugs on main** that no gate could see (the throwing cases were never compared): `08B62344` and
  `08B643A8` threw with an ordinary call and wrote none of their saved slots, so no handler could ever be reached through them;
  `08C769D8` did the same and also read its string through one dereference too many (`word(word(slot))` for the asm's one
  `lw`), which its few comparable cases never noticed.


## "Verified by cases" is only as good as the branches the cases reach (2026-12-22)

A differential fuzz with loosened rules (below), run over functions already on main, found that about 1 to 2 in 100 of them did
something else than the original on a branch no route and no synthetic case reaches. 57 were fixed in the first pass (68 with siblings that share a helper). Every
one had passed the synthetic gate with 0 mismatches and its sabotage was pinned: a function that returns early in every case passes both.
What the bugs have in common, and what to look at when a draft is reviewed:

- **The value kept is the previous call's.** `jal T; addu $s0,$v0,$zero`: the delay slot runs before `T`, so `$s0` is the result of
  the call before it (`08B3A710`, `08840A0C`, `08B40FD4`).
- **An argument the C does not pass.** The callee then runs on whatever the register held. `ctx.gpr[12] = x` is `$t4`, not the fifth
  argument (`$t0` is register 8, `08932688`). A float argument (`$f12`..`$f19`) is not covered by `tools.call_audit` at all.
- **v1 after a helper that returns only v0** (`088DA288`, `08931D04`): the comparison of a 64-bit result saw 0 for its high word.
- **`GuestFrame::at()` is relative to the live sp.** After `ctx.gpr[29] -= n` (an alloca) it points into the new block. Keep
  `const u32 fp = frame.at(0u)`, or use `GuestVarFrame`. A buffer opened as a nested `GuestFrame` is gone when its scope ends, before
  the call that reads it (`08C6F818`).
- **A shared helper written for one member of a family** and used for all: the second virtual slot at `+offset` instead of `+0xC`
  (`08BC7138`), a length picked with the condition the other way round (`08BF7448`).
- **Signedness:** `slt` against `sltu`, `sra` against `srl` (`0886CB54`, `08C18650`, `08A8EF38`).
- **A number replaced by search and replace:** 38 batch files copied from batch 214 held `2147483648.0f` with their own number in place of the
  `214` (fixed in #1593).

**What the fuzz has to loosen to be useful here.** `tools.equiv.fuzz` compares the whole RAM and every argument register at every call, so most
functions with a changed order of independent stores fail it. For a bug hunt: compare RAM only at the exit; compare an argument register only when the
callee reads it before writing it (and then also when the C leaves it stale, which the strict tool accepts as "unset"); let a call leave
RAM alone; give `.rodata` its real contents; take NaN as equal to NaN. After a call the function's own frame must be readable, or every function
with an out-parameter on its stack is rejected on every input and looks fine: count the inputs that reach the comparison. The script lives
outside the repo for now.

---

## Functions behind Sony imports: what it took to compare the last ones

The scripted table held four imports, so a function that reached the font, movie, sound, network or directory imports stopped at
the stub. It now holds 78 (`scripted_nids()`), one constant reply each, and `sceKernelStartThread` scripts itself when the kernel
refuses it ("start would preempt": the new thread outranks the caller). What the constant replies cannot give, the cases have to:

- **An invalid line in `config/synth_shapes.txt` stops the whole scene** and the report then says "compared 0" for every function,
  as if nothing had been reached. The reason is in the log (`gt_native error: ... shapes line N`). Limits: one `reg:` a line,
  an `int:` range of at most 65535.
- **`GT_SYNTH_SKIP_LOG=1` prints why each case was skipped.** The report shows only the first reason, which hid the one that mattered
  in 4 of the 15 functions.
- **A loop that waits for another thread can end itself**: `func_08AED0AC` runs while `player +0x10` is set. Its first copy goes to an
  address the player holds, so the case points it at the player and the copied bytes clear the flag and choose the path after it.
- **A fake object graph is cheap when its vtable slots are real code**: getters and return-0 / return-1 / return-a0 stubs
  (`0x0880B638`, `0x088D7F94`, `0x0885E51C`, `0x088CEF60` = `lw v0, 0xBC(a0)`). With a mount list built that way (one `global:`)
  the movie open `func_08ACDEF0` runs 17 imports deep instead of stopping at a held lock.
- **A sleep and a wake-up the kernel refuses are scripted too** (`sceKernelSleepThread(CB)` as if woken at once, `WakeupThread` when it
  would preempt), so a function that waits once goes on; one that waits in a loop still ends as "more than 64 recorded imports".
- **libstdc++ number writers need no real locale**: every slot of the facet cache points at one hand-built block (digits, separator,
  "true" / "false") and the stream buffer's `xsputn` slot is a real return-a2 stub (`0x0885D240`), which says "all written".
- **`reply:K=imm:V` with K from 0 up** fails each import in turn: the cheapest way to every error path.
- **Answering a sleep has to be limited (`kMaxScriptedSleeps`, 2 a case).** A guest lock that another thread holds wakes, finds it
  taken and sleeps again. Without the limit each such case ran to 64 records, and a record costs two copies of RAM: about 200
  functions went from 0.3 s to 7-10 s, the all-function dealer scene from 883 s to 1189 s on the slowest machine (its cap is 1500 s), and
  `func_08B114CC` lost its 104 compared cases to the 10 s kill. Found by timing every function on two commits, not by guessing.
- **Dead spill slots can reach the result.** `func_08A4D0E8` (text layout) reads past a line cut inside a multi-byte character, into
  words where its callees had spilled the caller's s-registers. A C body has no s-registers, so the bytes differ. The body sets the
  original's live s0-s7 and fp before those calls (`LiveRegisters`). Look for it when a few bytes differ only for odd inputs.
- **`v1` before a virtual call can be a result**: `func_08B14188` stores the pair v0:v1 of a method that may return 32 bits; the
  original's v1 at the `jalr` is the vtable, so that is what the high half gets. Seen in one case of one scene out of eleven.
- **`GuestFrame::at(offset)` follows the live sp.** After an alloca (`ctx.gpr[29] -= n`) every frame slot moves; functions that take
  blocks from the stack need `GuestVarFrame`. The symptom was "decompiled run faulted" in every case that reached the alloca.
- **The skip messages now say who called**: "more than 64 recorded imports, last sceKernelDelayThread a0=... from RA RA ...", "faulted: ... from
  RA RA ...", "LwMutex contention, work 0x...". The addresses are the return addresses found on the guest stack, nearest first.
- **Words of a fake object that stop a case most often**: an LwMutex work area that is taken twice needs attribute 0x200 (recursive) at
  +8; an empty lock-free queue needs head and tail pointing at its own sentinel node, not zero; a type check needs the object's class
  getter and the class global to agree; and no field of a fake object may overlap another object's lock words.
- Weaker evidence, listed in `config/scripted.txt`: the replies are constants and output arguments are not written, so code that
  reads what an import would have written sees the caller's old stack bytes, the same in both runs.

Found: 2026-12-22 · host/import_lists.hpp, config/synth_corpus/08ACDEF0.txt, 08AED0AC.txt

## `tools.disasm` paired a `[LO]` with the last `lui` in the text, not with the one that runs before it (2026-12-22)

The note after a relocated load or `addiu` (`[LO] = 0x08D3FB40`) used the last `lui` into that register above it in the text. When a branch or a
`j` jumps past another `lui`, that is the wrong one: 41 of the 37,668 low halves of the EBOOT were paired wrongly or not at all, usually 0x60000 off
(one segment base for the other). Three decompiled functions had copied such an address (`08AE3158`, `08AE70C0`, `08AEE934`: they read the
handle of a log file from a wrong global). The pairing now follows the control flow; two halves that reach one load print as `A or B`. The
recompiled code was always right, because the recompiler takes the relocated half from each `lui`. The immediate printed on the `lui` line itself is still the
raw one (`lui $v0, 0xA  [HI]`): the real half is (the `[LO]` address + 0x8000) >> 16.
### The function list came from Ghidra and lacked a third of the functions

**Symptom.** The project stood at 99.7 % (63 functions left). A boundary check of one of them showed code after it that no listed
function covered.

**Cause.** `recomp/analysis/functions.tsv` is what Ghidra's analysis found. A function that only a virtual table points at, or that
nothing points at, was often not made: 13,053 of 35,954 (485 KB of 4.68 MB). `tools.progress` divided by the short list, and every tool
that picks candidates read it too, so nobody ever saw them as pending. The hint was in FACTS from the first day: 28,218 `jr $ra` for
23,208 functions.

**Fix.** `tools.function_list` walks the code of each listed function (branches, jump tables through the relocations, calls that never
return, `.eh_frame` ranges); what no walk covers is a part of the function before it (it goes back into it, or uses a saved register it
never set: a landing pad) or a function of its own. The differences are committed in `config/function_list.txt`, and `load_functions`
applies them, so all the tools agree. Checks: every `.eh_frame` range gives the same size; one of the new entries restores a register it
did not save (of 13,053), 29 read a temporary first (of the ones Ghidra lists, 101 do).

**Lesson.** Check the denominator against the bytes, not only the numerator: "what is in `.text` and in no function" takes one minute.

Found: 2026-12-22 · tools/function_list.py, tools/progress.py

## Three ways to find wrong C that the gate accepts (2026-12-22)

The second pass of the hunt described above fixed about 100 more functions whose result was wrong, and about 60 that only left a wrong address half in a register.
Of the last 116 differences of the fuzz read against the asm, 69 were real. All of these functions had counted as verified.
Besides the fuzz, two cheap checks found bugs no other one had:

- **Constants the asm cannot produce.** A script lists every hexadecimal and float constant of a body that no instruction of the original can
  give. It takes minutes for all of `src/`. Found: `1000.0` written as `100.0` (`088DECFC`), `0.2` as `0.1` (`08950438`), vtables of another class
  (`089931C0`, `08B0AE94`), and address halves copied from the raw `lui` (`0x000A0000` for `0x08D70000`) or rounded down although the low half is
  negative (`0x08C90000` for `0x08C99264`, whose `lui` gives `0x08CA0000`).
- **The route gate over a subset of the functions.** With every function installed, a decompiled caller runs its callees inside its own
  comparison, so the 18 routes compare about 7,000 of the 22,800 on their own. With 4,238 installed they compared 3,018. `08BE191C` failed in every route the
  first time it was compared: the store of a list's tail sits in the delay slot of a `beqz`, so it also runs for an empty list. In the C the second
  insertion replaced the first. `GT_DECOMP_ONLY` (or `decomp_gate full --only @list`) with other subsets is a different test, not a smaller one.

More patterns, each seen several times: a call's v1 passed on as the next call's argument, where the C passes the vtable or 0 (`0883EB00`, `0882B31C`,
`0886D3AC`); `blez` / `slti` / `sra` written unsigned (`0883F8E8`, `08ACCFF8`, `08BF6B98`); a jump into the middle of another block, which skips or
adds the call at the join (`08AEE934`, `0894A600`, `08C78E68`); an address passed where the asm loads the word at it (`08A30594`);
the smaller of two values where the asm takes the larger, or the reverse (`movz` / `movn` after an `slt`: `08BB35FC`, `08987DC0`, `08C73B40`); a call the asm
makes twice and the C once (`08927ED8`, `0891ABC4`); a loop with 4 entries instead of 18 (`0888329C`); a virtual call whose argument list lost one
entry (`08C557CC`, `08C70444`); `GuestFrame::at` used after sp was lowered (`08C66844`).

**The list of known mismatches hid real bugs.** Ten of the 35 functions excused as "state-dependent" in the synthetic gate were simply wrong
(`0883B848` `08946130` `08A26C38` `08A5ED84` `08A969C8` `08AA28DC` `08AD8094` `08B0C5C0` `08C18650` `08C70A50`). Before a function goes on such a list,
show what state it depends on.
---

## A real return address runs past itself in a generated unit (2026-12-21, exceptions spec stage 1)

A generated unit (about 32 KiB of guest code) handles `jr $ra` itself: `local_pc = ra; goto LOCAL_DISPATCH`, and it only
returns to the host loop when the target lies outside the unit. `call_guest` never sees this: its sentinel is in no unit. A
call that sets `ra` to the real return address and waits for `ctx.pc == ra` (the spec's `call_guest_at`) therefore never
stops when callee and call site share a unit: the callee returns into the **original** caller's code, which runs to its own
epilogue. Measured against `libgt_generated.a`, leaf `0x08B54720` dispatched once: `ra` = sentinel or `0x08B624FC` (other
unit) ends at `pc == ra`; `ra` = `0x08B544A4` (same unit) ends at the value popped from the stack, `sp` + 16. Of the 93
`jal` sites of the spec's 22 throw-site functions, 20 (in 9 of them) are same-unit, among them `08B5AA30 -> 08B5B4F4`.
The same applies through a callee that tail-jumps into the caller's unit. `gt::throw_call` avoids it: only the throw, which
never returns, gets the real `ra`.

## The stop at a throw: what made it work (2026-12-22)

- `__cxa_throw` reaches `_Unwind_RaiseException` through a direct chained call inside the generated code, which the host loop
  never sees. Registering a function at `0x08B758A4` disables chaining into its unit, so the call comes back to the loop.
- A throw out of a nested `call_guest` would leave the loop waiting for its own sentinel: the stop is a C++ exception (not a
  `std::exception`), like `GuestStopped`.
- `GuestFrame` restores sp in its destructor, before a tail call's target runs: `__cxa_throw` would lay its frame over the
  slots the unwinder reads. `throw_call` releases the frame.
- A return address is just past its `jal`, which for a throw is often the next function's entry: look the FDE up at `ra - 1`.
- `0x08B75B04` (rethrow) calls the unwinder from inside its own unit, so the hook does not see it: a rethrow is still not
  comparable.
- **A throw that cannot leave the function is not comparable** (decided from the original alone, before the decompiled run).
  A chain often ends in a callee with no FDE: the original terminates there, no register is ever restored, and comparing the
  callee-saved registers reported 47 false mismatches in the dealer scene on bodies that keep their values in C++ locals.
- **The stop found three real bugs on main** that no gate could see (the throwing cases were never compared): `08B62344` and
  `08B643A8` threw with an ordinary call and wrote none of their saved slots, so no handler could ever be reached through them;
  `08C769D8` did the same and also read its string through one dereference too many (`word(word(slot))` for the asm's one
  `lw`), which its few comparable cases never noticed.


## The synthetic arena lies on live heap in every scene (2026-12-22)

`run_synthetic_cases` puts its 64 KiB arena 1 MiB below the scene thread's stack (0x09ED0000). A probe that counted what was there
before the first case found 7,069 to 13,325 non-zero words out of 16,384 and 443 to 10,157 words elsewhere in RAM that point into it, in all
11 scenes. The arena is put back after the cases and both runs see the same bytes, so no comparison is wrong; but a case that walks the
real heap can meet the arena's random words and fault. 08813284 (the scene load) fits that: its 13 cases fault in dealer, garage, options
and buy (0 compared, addresses like 0x42C80014, which is a float used as a pointer) and compare 12-13 of 13 in the other seven.

**Use.** A function that faults in one scene on addresses that look like floats: run it in the others before touching its cases. Moving the arena
to memory nobody uses would change the inputs of every function; it is not done.

## `call_audit` does not see float arguments (2026-12-22)

088DD144 dropped the `f12` of a virtual call (`lwc1 $f12, 0x3C($sp)` in the delay slot of the branch before it, 0x088DD418). Every static audit
passed, no synthetic case reached the call, and the reader who compared body and asm noted it as "probably an integer getter". A compiler loads an
argument register before a call for one reason: the callee's prototype has it.

**Rule.** For each `jal`/`jalr`, list the writes to f12..f19 since the previous call and look for them in the C. A survey of all of `src/`
did that (102 calls in 43 functions with no float passed at all, then 67 direct and 9 virtual calls one by one): every other case was a helper that
sets the register, a value still live in `ctx.fpr[12]`, or a dead one. `call_audit` stays integer-only.

## The function list, second round: four shapes the walk read wrong (2026-12-22)

Drafting the last functions showed 55 places where `config/function_list.txt` cut the code in the wrong place:
- **`_Unwind_Resume` never returns.** The code behind a landing pad's call of it was counted as the pad's own; 17 functions had no entry and
  no generated code.
- **VFPU words name no saved register.** `vzero.q`, `vmov` and the like have bits where a MIPS word has `rs`/`rt`, so a leaf looked like it used
  `s0`-`s7` without setting them, which is the mark of a landing pad. 14 functions had been merged with the one before them.
- **A thunk that adjusts `this` is not the function behind it.** `j ADDRESS+8; addiu a0, a0, -N` is a secondary base's entry: that base's table points at
  the `j`, the primary table at ADDRESS+8. 38 pairs were one function each. One of them (08BAE6A4) had been drafted without the adjustment.
- **A branch target is not a function.** The head of a loop that Ghidra took for a function leaves its body behind as "code after a
  function's end"; if only that head branches to it, it is the loop.

**Rule.** A drafter that says "this is not a function" or "this body jumps to its own middle" is reporting the list, not the code: read the asm.

## A generated copy repeats its template's mistake, and can undo a fix (2026-12-22)

`tools.family_clone` writes the siblings of a function from its body. Three things went wrong with that:
- a mistake in one body became a mistake in all its copies: 216 were derived again after two fixes. Compare the template first, then derive;
- a body fixed by hand was overwritten by its template's version on the next run (08B86708, whose original releases a string inline where the
  template calls a helper). A body that stops being a copy leaves the list of copies in the same change;
- the copies of a parked function come back: 08B05084 was written again from 08B04D98. Park the whole family.

## `synth` builds first, so an edit during a multi-scene run can cost a scene (2026-12-22)

Every `tools.decomp_gate synth` run starts with an incremental build. A loop over the 11 scenes therefore picks up edits made while it runs: one
scene ended at once on a half-made edit, and the scenes before and after a fix compared different code. Edit copies, check them with
`clang++ -fsyntax-only`, put them in place together, and compare again in every scene what was fixed. A tree without
`game_files/UCES01245-GAMEDAT` skips the `save_*` scenes with one line in the log and no failure in the loop.

## What the gate found in 6,571 new bodies (2026-12-22)

27 mismatches in the first scene: 16 did not leave in `v0` what the original leaves there (the page of a `lui`, a stored constant); 2 read `wsbw` (all four bytes)
as `wsbh` (each half word); 4 had a wrong address, one of them printed by our own disassembler (`tools.disasm` paired a `lui` with the
wrong block, #1597); 1 had a clamp's two limits exchanged, 1 a quaternion's terms, 2 the sign or payload of a NaN, and 1 is parked.

## 5,900 functions passed eleven synthetic scenes; ninety seconds of the live game found two wrong ones (2026-12-22)
- `08C221B0` (a multiple assignment of a script list) had its first call's two arguments swapped and ignored the flag that gives the last
  target the rest of the list. No synthetic case ever completed for it, so it was "never compared", which is not "correct".
- `08AEB734` (decrements a counter and signals at 0) was compared and equal in every scene: no generated case held a counter of 1. On the path
  it missed, the original's v0 keeps the high half of an address (`lui`) because the import it calls returns nothing.
- The 90 s `--decomp diff` run compared both on real data and said so. Run it, and the routes of the full gate with `--only` the new
  functions, before a large PR: a verdict that finds the same costs two hours.

## Of two NaNs, the product keeps the first operand's (2026-12-22)
- `0889FFDC` and `0889FEF8` (weighted sums) looked like the known NaN noise: three bytes of payload. They were not. Reading the compiled
  original (`objdump`) showed every `addss` keeps its first operand, so the difference came from the products: the original keeps `fs`, the
  weight, and plain `a * b` in the draft kept the value's NaN. `mul_keeping_nan` keeps it.
- So look before filing a payload mismatch under noise: the same bytes in every scene mean a rule, not chance.
- The other way round exists too: `0894A520` (a sum of products; dirt, 1 of 7 cases, both results NaN) differs because the compiler turned the *baseline's*
  `f20 + f0` into `addss f20, f0`, which keeps the product's NaN. Writing the FPU's order in the C changes nothing there. Read the compiled baseline
  before "fixing" a payload.

## A caller of setjmp cannot be decompiled either, and only `--decomp on` says so (2026-12-22)
- **Superseded on 2026-12-31:** they are written now, with a C++ exception (last entry of this file). What it says about diff mode still holds.
- With every function decompiled the game stopped before the main menu: "fiber return address reached with no suspended fiber" (exit 3) or a pad
  wait that timed out (exit 97). Eleven synthetic scenes, 18 live routes in diff mode and the 90 s diff run were clean: in diff mode the
  original's result is the one that goes on, so a body that breaks what happens *after* it is never seen.
- Cause: `08B181E0` calls `setjmp` (`08B7B2E4`) and `08B17374` `longjmp` (`08B7B34C`). Called from C++, setjmp saves the return address of
  `call_guest`, and the later longjmp jumps there when no such call is waiting. Each body alone was harmless in the boot; the pair was not.
- `08B181E0` and `08B17848` (on main since batch 2076, with the return address written into the record by hand) stay recompiled. The three callers of longjmp end with
  `gt::throw_call`, so nothing of theirs is left on the host's stack.
- Finding it took ten minutes: `GT_DECOMP_ONLY` with a third of the functions, `LCS_UNCAPPED=1`, a pad script of one wait (13 s for six runs side
  by side), then delta debugging, because it needed two functions at once. Boot with `--decomp on` before anything else is measured.

## A list of "known mismatches" hides real bugs, and batches miss what only shows with everything installed (2026-12-22)
- The landing script let 27 functions differ because they had always differed. Nine of them still do in the scenes `dealer` and `dirt`, and seven of the nine were wrong C: an
  unsigned compare for `slt` (`088E1808`), a `v0` set in the delay slot of a branch that is not likely (`088C38AC`: `beqz v0, X` + `mv v0, v1`
  gives `v1` on both ways), an early return with another `v0` (`08AFEC54`, `0898DC1C`), a `v0` that goes through an empty callee (`08C41514` and
  its four siblings), saved registers copied out by a list that overruns the frame (`08B22E94`), and the conversion below (`088A5C18`). Only the sign or payload of a NaN is left:
  `0893D9AC`, `08B56C94`. In other scenes: `089727C0`, `088A657C`, `089DA468` and
  `08A051A4` handed a callee another `v0` or other saved registers (fixed); `088FC45C` and `08A56CD8` differ in one case where a random pointer
  enters the thread library; `0893CF04` and `08946130` differ in mantissa bytes of a car structure placed in VRAM, probably a NaN's payload
  (not proven). The rest did not differ and have not been read. A function goes on such a list with its cause written, or not at all.
- **trunc.w.s saturates on both sides**: below -2^31 it gives 0x80000000. A helper that gave 0x7FFFFFFF there had been copied into 365 files, and
  40 casts had no guard at all. Use `gt::trunc_word` (`include/gt/fpu.hpp`). `clang-query` with `hasCastKind("CK_FloatingToIntegral")` lists every
  conversion in three minutes. It also found two classes that saved `f20`-`f31` in integers, so they came back without their fraction; no gate
  compares the saved registers when a function returns.
- A setter registered as nested and `Void` must still leave the original's `v0` (here the data pointer): a caller that ends in a tail call hands it
  on. `--only` runs do not show it, because the callee is then the original.
- `func_08AC8110` (the music feed) stopped the tuning route under `--decomp on`: its read size is set in a delay slot (`lui v0, 0x2` after
  `bltz v0`). It was in the scripted-imports tier, whose note said that path was not reached. A weaker tier is a list of places to look first.
- After a merge that installs many functions, run every route with `--decomp on`, uncapped, next to `--decomp off` (24 routes in 25 minutes).
- **A run-time stack block has to move `sp`**: `func_08C5C4B4` (matches a word of the input against a list of names, for the C++ locale code) kept its
  index array at `frame - size` without lowering `sp`, so the frames of the routines it calls lay on top of it. Its two equal cases did not show it, and the
  frame audit did name it, among 14 findings about bodies that were right. The audit now accepts a second `GuestFrame` of computed size
  and reports nothing else on the whole tree. An audit with known false positives is not read: fix the audit first.

## A rewrite lost the fifth argument, and only the boot saw it (2026-12-22)

`func_08938B0C` sets `t0 = 1` for `0x08B10170`; its structured rewrite passed four arguments. 11 synthetic scenes, the full gate and the sabotage were
clean: none of the cases they ran depended on that argument. The game with everything decompiled stopped in the Garage (`save_garage`, vblank ~10,000:
"Guest memory access outside PSP RAM/EDRAM"), in `func_08938684`, which nobody had changed: the table it searches was built wrong earlier.

- `tools.call_audit` looks for exactly this and said nothing: it knew a call helper only when its signature was written `Runtime &rt`, and the file writes
  `psprecomp::Runtime &rt`. It audited none of the calls of those files. Fixed (#1607), it found nine more bodies on main with a dropped argument, all
  "verified": `08A781D4` and `08A783B4` (a tree copied without its source: a1, a2), `0881B820` (t0), `0897BC08` (a0), `08B8D750` (t0, the comparison a
  search calls), `08AC8110` (a1, the bytes just read, for the sound decoder), `08B46ED8` (three arguments of an import), `08BE476C` (a1, on a dead path),
  `08B4173C` (a2; its table search also compared with t2 instead of the record's halfword).
- A backtrace names the victim, not the culprit. What found it in three rounds was running everything decompiled *except* a group of the changed functions.
- Before a PR of rewrites is queued: run the routes with `--decomp on`, not only the comparisons.

## The harness gave the wrong reason for a case nobody could compare (2026-12-23)

Shapes for 331 functions were being corrected, by hand and by a model, from the line "first not comparable: ... from 08B33300". Both halves misled:

- **"from"** was a scan of the stack starting at `sp`. A function without a frame of its own shows there what an earlier call left: 203 of about 310 faults
  named `08B33300`, which none of the ones read by hand calls. The line now says `in X ra Y` (function entered last, last return address), then `stack`.
- **"first"** was the first case of all, a random one of generator v1. Two runs with different shapes gave the same reasons for the same 245 functions.
  A function with a shape now reports the first case its shape makes.
- Both looked plausible one at a time. Counting them (one address in two thirds of the faults; two runs identical) is what gave them away.

## The same layout for every function beats one layout per function, to begin with (2026-12-23)

Before a person or a model reads the asm of N functions without inputs, give all of them the same simple layouts by script. "`a0` points at an object of
zeros" compared 69 of 329 in one minute with no mismatch; the model's last round had given 67 in hours. Alternating null members and members that point into
a block of zeros (a C++ string whose text pointer is null reads the header 4 bytes before it) added 21. What these prove is thin (a null member is often the
short path), so the comment of each line says that nobody read the asm for it.

## A mismatch that was the shape's: a table slot that returns nothing (2026-12-23)

`func_08A582D0` mismatched in 6 of 6 cases of a new shape, and its C matches the asm line by line. The shape's table (`0x08CC1C58`) holds functions that return at
once without setting v0, and the function stores the v0 of its virtual call in a list node: the original keeps the slot's address there, the C an older
value. With a table whose slot returns 0 it compares 8/8. When the result of a virtual call is used, give the object a table of its own whose slots return
a value: `obj:v=struct:512 rest=word:0x0880B638`.

## The list of unverified functions was a subtraction, not a measurement (2026-12-23)

`docs/UNVERIFIED.md` said 140 functions had no evidence. Ten old sabotages that nothing detected led to two functions that no scene or route compared and that
were not on the list. Counted from the logs of a full verdict, 1,196 functions were compared nowhere, and only 368 of them had a clean comparison of today's
code in an older log: 828 without evidence, not 140. The first list was incomplete and each later number was the previous one minus the new shapes.
- **Count what is left from the gate's own logs, never by subtracting from the previous count.** `compared 0` is printed for every installed function.
- **The generic layouts had only been tried on the listed functions.** On the 688 missing ones, twelve layouts compared 287 in eight minutes.
- **An object whose virtuals return nothing gives false mismatches** in every function that hands back the virtual's v0 (`08B9A4C4`, `08AA2AB8`, `08A582D0`):
  the original leaves the slot's address in v0. A table whose slots return a value compares them all.

## An unverified function was wrong: `std::string::insert` (2026-12-23)

`08BAFD74` (insert `n` characters of `s` at a position) replaces through the safe path when `s` lies outside the string's own buffer, and in place when it points
into it. The C had the second half of that test inverted: a source at a higher address than the string's end went through the in-place path, which moves the
source pointer along with the reallocated buffer and copies from the wrong place. It was registered and played for weeks with no compared case.
- **Input shapes can be inferred from the asm by a script.** Follow what each argument leads to, through the calls too: a loaded word used as a base is an
  object, one whose words are called is a table, one moved back 0xC is a libstdc++ string (the shared empty one is `0x08D74FDC`), one compared with an address
  inside its own block is a list head, two words compared with each other are a range. It compared 254 of the 538 functions left in a few minutes; the model had
  compared 9 % to 26 % of the lines it wrote.
- **A null string member faults at -4 in `08B60824`**: 49 functions stopped there for that one reason.

## Comparing every function again, with inputs read from its asm, found wrong ones among the "verified" (2026-12-23)

A function counted as verified once any case compared equal, and its first shapes often took only one path. Every registered function was compared again in `dealer`
with a layout worked out from its asm. The first two layouts gave 34 differences: 3 wrong functions (`08BF95F0`, `08B4235C`, `08C51360`) and 31 leftover registers.
- **Delay slots of `blez`/`beqz` are where the wrong ones hide**: the store in the slot also runs on the path that skips the body.
- **A stack word nobody wrote is an input too**: `0896A09C` reads a slot that holds `s2` as another function saved it, so a C that does not set `s2` stores something else.
- **`call_audit` over all of `src/` found one more**: `08875DB0` (runs the commands in a text) called `08875AD8` without `a1`, the cursor, and the old `a1` pointed at other
  text. The other 46 hits were read one by one and are false: imports with fewer arguments than assumed, registers that still hold the caller's own argument, and helpers
  that pass a list.

## Empty lists hid a wrong insert (2026-12-23)

`08C2B298` and `08C3548C` insert one element in a vector of counted pointers. The C moved nothing (the first copy had the same source and destination, and every later one was off by
one element), so inserting before the end lost one element and repeated another; when the vector grew it destroyed the tail instead of copying it. All their compared cases had an empty
vector or inserted at the end. With three elements the old code compares equal in 0 of 8 cases, the fixed one in 8 of 8.
- **A container needs a layout with several elements**, once with room and once full; a pointer to zeros is an empty container and tests nothing.
- `08B437C0` scanned its table when the count was 0: the original tests the count before the first load (`bnel`).
- `08AC524C` (ID3 tags) multiplied the volume by 1.0 where the original uses the last replay gain (`mul.s $f20, $f21, $f22`). No input reaches it; read from the asm.
- **A language model as a reviewer did not work**: DeepSeek V4.1 Flash read 265 functions no input reaches and reported 19 differences, all false. Given 8 functions with bugs already
  known, in their old version, it found none. Its "OK" is not evidence, so those functions stay in `UNVERIFIED.md`.


## Inputs computed from the asm found about fifty wrong functions among the "verified" (2026-12-23)

"Compared, 0 mismatches" said that one or two paths were equal. Measured over the 27,402 functions with a branch, the committed inputs took about half of the branch outcomes. A script now runs the
original asm from a RAM dump of the `dealer` scene, remembers which input word each value comes from, and at every branch computes the input that takes the other side (a pointer that is missing gets a new
block, a method pointer gets a small real function). It wrote 90,000 inputs in half an hour, without a language model; they take 65 % of the 155,196 branch sides, and the harness compares them in 8 minutes.
- **What they found:** about 50 functions with a logic error, all "verified" before (and some 25 more that only left another value in `v1`, a saved register or a dead stack word, which the game may never read): a missing call (`089DC564`), a missing loop (`088DC974`), an inverted clamp (`08C437F8`, `08C7759C`), a sum not
  reset per row (`08AB8DFC`), `pow` and `floor` (`08B685B0`, `08B6E290`), `memset` to video memory (`08B36018`), exponents after decimals in the number parser (`089868A8`), a byte stored at the wrong offset (`089905CC`).
- **The commonest one: `v1` before a virtual call.** `lw v1, 0(object); lw v0, N(v1); jalr v0` leaves the vtable in `v1`. A method that returns one word leaves `v1` alone, so code that uses the pair as a 64-bit value
  reads the vtable. Set `ctx.gpr[3]` to the vtable before such a call.
- **Saved registers matter too.** Callees spill `s0`-`s7` in their frames and later callees read those stack words uninitialised (an empty stream, an unknown node type). Where that showed, the C now holds the same values.
- **False alarms to expect:** an argument that points inside the callee's own frame; a method that returns a float used as an integer (its `v0` is whatever was there); the sign of a NaN; words nobody wrote.
- **What helped the fix:** a trace of the original on the exact failing input, with every value it writes. With only "this function differs", half of the answers were "the C matches on reading".
- DeepSeek V4.1 Flash fixed 17 of 48 leftover `v0` values and broke or missed the other 31. The harness decided which to keep.

## A rewrite can equal the original in one scene and differ in the next (2026-12-23)

3,000 rewritten bodies passed every computed input in the dealer scene; nine of the 777 that had race inputs differed there. A function needs the inputs of
more than one scene before its new body counts as equal.
- **Computed inputs are not enough: fuzz every new body.** 3,389 rewrites had passed those inputs in two scenes, the static audits and the sabotage. The
  gate's own generated inputs over the eleven scenes then found 12 that differ, and five seconds of `tools.equiv.fuzz` per function found 296 (8.7 %;
  the two lists share five). About half of the 296 differ only in a word of the stack a callee gets to see; nobody sorted them: all 303 have their old body back.
- **The routes still find what both miss.** The first full verdict of those rewrites found three more in 22 routes. `08B10598` ends with a jump
  through a table: when the function it jumps to returns nothing, the original's v0 is still the table (`lw $v0, 0($s0)` before the `jr`); the
  fuzz had passed it with every branch covered. `0899CB44` and `08818F28` have callees that read argument registers (a1, a2) nobody sets for them,
  as the callee before left them. All three have their old body back.
- **A dropped argument stays invisible** while the register still holds the right value from before. Two aids showed them: garbage in every register the
  function does not take, and `tools.call_audit` (it found a reference count that was not given its `-1`, which every comparison had passed).
- **A new body loses its proof.** The lines of `config/proven.txt`, `fuzzed.txt` and `scripted.txt` speak of the text they were made for: take them out when
  the body is replaced and give the function inputs or a new fuzzing run.
- **Reading C++ with a regular expression:** the digit separator in `0xC334'0000u` looks like the start of a character literal; a script that did not know it
  deleted half a file.

## Rewriting 7,000 bodies: what the checks missed and what they reported wrongly (2026-12-24)

- **A left-over `v0` is a difference.** The comparison reads `v0` of a function that returns nothing too: the drafter leaves the value that makes sense, the original
  leaves whatever its last instruction wrote. Of the 696 rewrites that ever differed under fuzzing it was the first difference in 39 (6 %); memory was it in 324. What `v0`
  holds at the `jr` can be computed from the asm, so the task for the second attempt now says it.
- **A NaN is not a difference when only its bits differ.** The original (recompiled) and the C both produce a NaN, but x86 keeps the operand that comes first, and the host compiler
  picks the order. Such a function never compares equal, whatever the C says. A second fuzzing pass that takes any NaN for any other separates them. Control for that pass: of 185
  functions with a real difference 183 still differed; of 40 that seemed to differ only in a NaN, 4 had a real fault behind it. So the pass is needed: do not wave NaNs through by eye.
- **Fuzzing for five seconds is not the scenes, and the scenes are not the routes.** 4,455 rewrites had passed five seconds of fuzzing each; the eleven scenes then showed ten that
  differ and the 22 routes two (both among the ten). Run all three before opening the PR, not in the verdict.
- **Count what nobody compared.** 325 of the 4,455 had passed "0 mismatched" because no scene and no route ever got to compare them. `compared 0` is not a pass; list them and hold them back.
- **The dynamic checks still cannot see a dropped argument.** `tools.call_audit` and a float version of it found four in these rewrites (a loop index twice, a comparison function in
  `t0`, a 0.0 in `f12`), after every comparison had passed. One of the four also passed 0 for 1 on a path no input takes.
- **Giving a body back needs its surroundings.** The old file had lost its helpers, its `using`, or the `#undef` its place depended on. A script that puts a body back must
  compile the file before the commit; 21 of 486 files failed the first time here.

- **A scene that installs only the changed functions misses what they do to decompiled callees.** `0x08B41F70` was equal in all eleven
  scenes with the 4,455 functions of the batch installed, and differed in one scene (`race`) of the verdict of #1621, which installs all 35,987.
  The original holds two values in `s0` and `s1` across a call and the rewrite does not, so a decompiled callee sees other values there.
  Before a PR that touches thousands of functions, run the scenes with everything installed.

## A verdict of "build failed" hid a wrong body (2026-12-25)

`func_0891352C` ended with `frame.release(); tail_call(...)`: the frame stayed open, while the original gives it back in the
delay slot of its jump. The fuzzer and the prover never said so. Their copy of `GuestFrame` has no `release`, so the body did not
compile and its verdict was UNKNOWN, one line among 97 others with that word. `release` and `leave_by_throw` are only for a body
that ends in a throw, and such a body is not provable (the original runs on past its last call), so the copies keep them out on
purpose. `GuestVarFrame` was missing for no reason and is there now.

**Rule:** read the UNKNOWN verdicts that say "build failed" one by one. A body that uses `release` must have, in the asm, a path
that ends in a `jal` without `addiu $sp, $sp, +N`.

Found: 2026-12-25 · tools/equiv/include/guest_call.hpp, src/game/unsorted/st_0890A78C.cpp
## A dropped argument passed the fuzzer, the scenes and the sabotage (2026-12-24)

Six functions already on main called another one without an argument the original passes: `0x08918BB8`, `0x08949128`, `0x0894E9B4` and `0x08AC6C48` floats in `f12`..`f14`
before a tail call, `0x08BA42D0` and `0x08B8F2B4` an integer in `a3`. Every check had passed.

- **Why nothing saw it.** The callee runs on a copy of the caller's registers, so it reads whatever is left there, on both sides alike. The fuzzer compares the arguments
  of a call as the C declares them: a register the C does not set is not compared. Sabotage flips `s0`, which proves that a function is compared, not that each argument is.
- **What does see it: reading the asm.** An argument register that the original writes before a call, and that nothing reads before that call, is an argument. If the C passes fewer
  at every call to that address, one is missing. Over all of `src/` that rule left 36 harmless hits, all read by hand, and those six.
- **A tail call hides better than a call.** `tail_call(ctx, address)` took no floats at all, so a drafter could not even write the argument. It takes them now
  (`tail_call(ctx, address, {integers}, {floats})` in `structured.hpp`).
- **Let the drafter run the test itself.** A session that writes a body, compiles it, fuzzes it for 20 s and reads the difference solved about two thirds of the functions
  that up to seven blind attempts had left wrong.

## Signed products and sums overflow in decompiled code: build with `-fwrapv` (2026-12-26)

MIPS `addu`, `subu` and `mult` wrap. C++ says that a signed number never overflows, so clang may drop the loop test or the range check that
follows. Two bodies already on main did something else than the original because of it: `0x08BAAD9C` (`(distance >> 2) * 0x2FA0BE83`, a division by 172
written as a signed product) handled one element too many, and `0x089275B0` took the wrong branch. Both had passed the scenes, where the numbers are small.

- The build now has `-fwrapv` for the code written by hand (not for the generated code, which only uses unsigned numbers).
- `tools.equiv.fuzz` compiles without it on purpose: it then still reports such a body. **Write the products of the compiler's divisions with unsigned numbers** (`* 0x2FA0BE83u`).

Found: 2026-12-26 · CMakeLists.txt, src/game/unsorted/proven43_new_batch_21.cpp

## `lwl` does not read its destination, `lwr` does (2026-12-25)

A pair `lwl` / `lwr` loads an unaligned word. The first one overwrites the high bytes and keeps whatever the low ones held, which the second replaces: together
they read nothing old. Taken alone, `lwl rt` looks like a read of `rt`, and the signature analysis then saw an argument (or a second result word) that does not exist, in 38
functions (`strcmp`, `memset`, the copies of unaligned blocks). The rule in `tools/signatures.py`: `lwl` reads only its base register, `lwr` its base and its destination.

Found: 2026-12-25 · tools/signatures.py

## Ninja compiled everything again before each comparison (2026-12-26)

On a helper machine each `tools.decomp_gate` run began with a full build of 50 minutes, although the tree had just been built. `build/.ninja_deps` had a broken record (a build killed in the
middle, days before). Ninja reads that file up to the broken record, says `premature end of file; recovering` in a line that nobody sees, and appends after it, so nothing recorded later is
ever read: every object looks out of date, for ever.

- **How to see it:** a second `cmake --build build` right after a build must compile nothing. If it does, `ninja -C build -n -d explain | head` gives the reason per object.
- **Remedy:** move `build/.ninja_deps` and `build/.ninja_log` away and build once.

Found: 2026-12-26 · build/ of the verdict tree on the tower

## What random inputs find in functions that no scene compares (2026-12-26)

2,968 converted functions are never called by the eleven synthetic scenes. Random inputs (`tools.equiv.fuzz`) ran on all of them. Most differences are not errors, and it pays to sort them by kind first:

- **Not errors:** a word of the function's own frame that nothing reads later; `sp at call` when the frame opens after a first call; a register that the callee does not read (check its asm);
  a difference only when source and destination overlap; everything after a call that never returns (a throw, `abort`): the original's next instruction belongs to another function; a NaN with another payload.
- **Errors, all old, all found because the original reads something twice:** a flag or a count read again after each call (`0x08AFD0EC`, `0x089B06B0`, `0x0888B360`, `0x08876850`, `0x088C85E4`), kept in a local by the C.
  Also an inverted condition (`0x0888B748`), a block copied from an odd address with aligned loads (`0x08B40514`, `0x088ED0D4`), a read made after a call that the original makes before it (`0x0890640C`).

**Rule:** a value that the original loads again after a call is loaded again in the C, even when the callee "cannot" change it.

Found: 2026-12-26 · docs/superpowers/plans/2026-12-25-direct-calls.md

## The comparisons cannot see what a call leaves in the registers: play with everything decompiled (2026-12-26)

With every function converted to real parameters, eleven scenes and 31,000 compared functions were clean but for a few known ones, and yet three of five routes stopped with
`--decomp on`, after about 70 s of play (`Guest memory access outside PSP RAM/EDRAM`). Two causes, both a value that travels in a register and that no declaration names:

- **A lost result.** `0x08B86DB8` ends with a jump to a method (`jr $t9`) which returns the name of a type. Its registration says `Void`, so the comparison never looked at `v0`; the converted
  body dropped the name, and `0x08AAAB6C` looked up an address of code in the table of types and read through the null it got. 250 functions registered `Void` end with a callee that sets `v0`.
- **A lost argument.** `aim_through_virtuals` (`0x0889AB88`) calls a method with the object alone, while the original still has the index of the wheel in `a1`. Through the dispatcher
  the callee gets a copy of the caller's registers, with `a1` in it; a direct call only passed the declared parameters.

**Remedy, in `host/direct_call.hpp`:** a call leaves its arguments in `a0`…/`f12`… and its result in `v0`/`v1`/`f0`, directly or through the dispatcher.

**How the crash was found:** each quarter of the functions alone did not fail, nor did the whole set without any one twelfth, because the fault needs both the function that drops the name and
the caller that would otherwise have left it there. Halving a set only finds a fault that one function makes. The core dump gave it in minutes: the guest memory is the mapping whose word at
`0x08AAAB6C - 0x08800000 + 0x10` is that function's first instruction, and the key that the table had been asked for was not a string.

**Rule:** before a PR that changes how functions call each other, play every route with `--decomp on`, not only the comparison.

Found: 2026-12-26 · host/direct_call.hpp, include/gt/game/typed.hpp

## The dispatcher charged one step more for every call around a wait (2026-12-26)

With and without direct calls the game must make the same host calls in the same order. It did not, from line 4242 of the race on: a tick of the clock fell on another call, and with it a
thread switch. When a function waited for another thread, `call_guest` saw afterwards that the threads had switched during the call and suspended its own fiber again, although its thread was
already back; so did every caller above it, and each cost one dispatch. A direct call does not do that.

- **Fix, in `host/guest_call.cpp`:** a callee that is back at the return address has finished its wait; only a switch at the boundary itself suspends.
- **How it was found:** a copy of the game, linked from the objects of the build plus two changed files, wrote the address and the step counter at each of the first million dispatches. The two
  lists had the same calls and parted in the counter, at the first call around a wait.
- **What it gives:** the import trace, the frames and the saves of a route are now equal with `GT_DIRECT_CALLS=0` and `1`, so that comparison checks every direct call that a route makes.

Two functions mismatch in one case of one scene for reasons that are not theirs, and are on the known list of the landing script: `0x08B060E8` (the sum of two NaNs has another payload) and
`0x08AB5F54` (a stack word that nobody wrote reaches a vector register).

Found: 2026-12-26 · host/guest_call.cpp, host/tests/direct_call_test.cpp

## A method that returns nothing hands back what v0 held at the call (2026-12-26)

Many methods of the game's tables are empty (`jr $ra`), and some callers return or test the value of such a call. On the console that value is whatever `v0` / `v1` / `f0` held at the `jalr`, and
the way GCC loaded the method decides what it is:

| The original | v0 at the call | In `src/` |
| --- | --- | --- |
| `lw $v1, 0(obj)`; `lw $v0, K($v1)`; `jalr $v0` | the method (v1: its table) | `call_virtual` |
| `lw $v0, 0(obj)`; `lw $t9, K($v0)`; `jr $t9` | the table | `call_slot`, `call_table` |
| target loaded before another call, `jalr $s1` | the result of that last call | `call_address` |
| `lw $v0, K(ptr)`; `jalr $v0` with no table | the method | `call_pointer` |

`low_word_before`, `high_word_before` and `float_before` set the register for the other cases.

**No scene sees it**, because the objects of a scene have methods that return something. The random inputs do when an unknown call leaves the registers alone. That run, over the 3,000 functions that
call through a table, also found wrong bodies that main had carried for weeks, in branches that no scene and no route enters:

- 089C5D80 unloaded the second argument's object, not the project's; 088DC804 passed the kind where the listener expects the value.
- 08A6E5B0 compared a reference count without its sign, so a count below zero kept the object alive.
- 08B0A744 returned the method table as the high half of a 64-bit value; 08B82420 cleared 511 of 512 bytes.
- 08840C7C, 0892FA50, 08B66D54 and 08A72AF4 differed in a value or an argument.

**Rule:** "compared in the scenes, 0 mismatches" speaks for the branches the scenes enter. For the rest, run random inputs with unknown calls that return nothing, and read each difference
against the asm: about one in ten is an error, the others are states the game cannot reach (overlapping objects, a getter that returns nothing, stack words nobody wrote).

Found: 2026-12-26 · include/gt/game/typed.hpp

## The random-input tool compiled without `-fwrapv`: a right function read outside memory (2026-12-27)

**Symptom.** `08907874` (a table search) failed its first input with "decompiled access outside RAM", so random inputs had never tested it, although its C is the asm line by line.
**Cause.** The game is built with `-fwrapv`; `tools/equiv/fuzz.py` was not. A signed sum that overflows (a table of 2^31 entries) then means whatever clang likes.
**Fix.** The tool compiles with `-fwrapv` too, with a test. **Rule:** a function whose first input fails has not been tested: read it, do not file it as noise. `0895C394` (the drivetrain) was filed so for days, and it had two reads in the wrong place.

## A proxy object copies itself, not what it stands for (`bits(a) = bits(b)` stored nothing)

In the plain form of `include/gt/memory.hpp`, `gt::bits(field)` is a small object with a pointer to the field. It had `operator=(u32)`, but for
`bits(a) = bits(b)` C++ takes the copy assignment that every class has, which copied the pointer into a temporary: no store, no warning. Fifteen
places of the car physics lost that store, only in the plain form. The gate and the unit tests did not see it (they build the checked form, and
the header's own test only assigned a number). Two runs of a route with their memory written at the same vblanks did: same form twice, 0
bytes apart; one form against the other, different from the first vblank with a car on.
To find the function: link the game with half of the files from the other form's objects and compare the memory at the first vblank that differs
(three rounds of 5 min for 98 files), then lines of the function in the old form.
Rule: a class that stands for something in memory defines its copy assignment.

Found: 2026-12-27 · include/gt/memory.hpp, host/tests/typed_memory_test.cpp

## A script that splits an expression by one operator must know which operators bind less

The converter to structs read `self + 0x1A0u - i * 0x2Cu` as element `0x1A0 - i` of an array of 0x2C bytes: it split the term `0x1A0u - i * 0x2Cu` at
` * ` and took all of the left side for the index. The result compiled in both forms, every field was in its place and the source looked right. The
check of instructions only said "different", as it does for thousands of functions whose registers change. Random inputs against the original found it
(`08BDD140`, `088A48C8`), and it had spoilt the structs of 49 sources.
Rule: an operand ends at any operator that binds less (`_LOOSER` in `tools/types.py`), unless it is in parentheses. And a converted function whose
instructions change is run against the original, however obvious the change looks.

Found: 2026-12-27 · tools/types.py, tools/tests/test_typed_memory.py

## The address of a field of nothing is a number, not an access

`address_of(list->first)` with an empty list is address 0: the game works out such addresses all the time (a `std::vector` without elements) and never
reads them. The plain form of `include/gt/memory.hpp` turns the pointer into a host address before the field is named, found no memory there and
stopped the game at start-up (`08C3D298`). The checked form only adds numbers, so the gate, the random inputs and the unit tests saw nothing; the
first run of `tools/both_forms.sh` over the whole game did.
Fix: an address without memory is still a pointer, to a place where nothing is mapped (`host/game_window.hpp`); `address_of` turns it back into the same
number, and a read or a write there stops the program.

Found: 2026-12-28 · include/gt/memory.hpp, host/tests/typed_memory_test.cpp

## In a sum of two names, the first one is not always the pointer

`u8_at(game, mode + table + 0x20u)` became `mode->f20[table]`: the converter to structs took the first name for the pointer. `mode` is 1 and `table` is
the address of a table. The sum is the same number, so the checked form, the random inputs and the gate saw nothing; the plain form follows `mode`,
finds nothing at address 1 and stops (at the end of a race, `088BAE08`). There were 166 such sums among 5,339 of two names.
Fix (`tools/types.py`): a first pass learns which variables are pointers (something is read through them) and which are numbers (multiplied, shifted,
compared with small numbers, counted from zero), following them through calls; the pointer of a sum is the one that is known to be one. About 800 sums of
which nothing says it stay plain addresses, which is right in both forms.
Rule: what only one of the two forms can get wrong needs a run in that form. `tools/both_forms.sh` is that run.

## An index of 32 bits goes around; a pointer of 64 bits does not

The game reads element -1 of an array inside an object (`self + 0x13C + i * 4` with `i` = 0xFFFFFFFF, `08936544`): the sum goes around at 32 bits and
gives the word before the array. In the plain form `self->f13C[i]` was C++'s own array, and `i` a number of 32 bits without sign: 16 GB further on. The
route with a saved game found it; the race and the garage do not get there.
Fix: an array inside a struct is a `Row` (`include/gt/memory.hpp`), whose index goes around like the address. For the same reason a pointer near the end
of the memory is good even if its struct would end after it: what is there can be smaller than the struct says.

## Dumps in /tmp are memory of the job that writes them

Three runs of the game stopped advancing at the same picture, in both forms, with one thread at 65 % of a CPU: it looked like a hang of the game.
`/tmp` is a tmpfs, so 5.4 GB of old dumps of `tools/both_forms.sh` counted in the memory of `gt-heavy.slice`, which was at `MemoryHigh` and slowed down
everything in it (`memory.pressure`: 50 % of the time). With the dumps deleted the same runs went on.
Fix: the script writes to `build-plain/`, on the disk. When a run stops advancing, read the slice's `memory.pressure` before its stack.

## Memory seen at two addresses is shared, and the comparisons fork

The plain form maps the game's memory at the PSP's addresses, three times (cached, `0x4...`, `0x8...`), and that takes a shared mapping. The gate and
the synthetic cases run each function in a copy of the process (`fork`, `host/diff_harness.cpp`) and count on the copy not touching the original: with
a shared mapping every copy would write in the same memory. So the checked form, which is what the gate builds, keeps its own memory, and the plain
one refuses `--decomp diff`.
Rule: before giving memory another place, look for who copies the process, and who writes there with a write watch (`host/dirty_pages.cpp`).

Found: 2026-12-28 · host/game_window.cpp, host/main.cpp

## A named local has one address; `frame.at` asked for it at every use

`frame.at(n)` read the emulated stack pointer again at each use, and `GT_LOCAL` keeps the address from its declaration. The compiler does not know that
the calls in between give the stack pointer back as it was, so about 8 % of the functions with a named local compile to other instructions although
they do the same. They cannot pass as "the same instructions": they go through random inputs, all of them.

Found: 2026-12-28 · include/gt/locals.hpp, tools/same_code.py

## A word where a float is wanted is converted without a word

`float_at(game, frame.at(8u))` became `local_8`, and `local_8` was a `u32` because the function that fills it takes a `Ptr<u32>`. C++ turns the number
into a float instead of keeping its bits. The game's own comparison would have needed that very path; random inputs saw it in half a second
(`08C32210`), and it was in 53 places of 35 functions, nearly all of them coordinates. Fields that a later change made floats had 22 more, the other way round.
Fix: `tools.native_locals` writes `float_of(...)` and `bits_of(...)` there, and the decompiled sources are compiled with
`-Werror=implicit-int-float-conversion -Werror=float-conversion` (clang), which finds exactly those places and nothing else in the whole game.
They say nothing of a constant that converts exactly (`p->width = std::bit_cast<u32>(16.0f)` stores 1.1e9) nor of `p->speed == 0u`, which -0.0 passes: 17 more
places. The checked form of a field deletes those operators, so they do not compile either.
Rule: a mistake that a tool can make in a thousand files needs a check that reads all of them, not one that runs some.

Found: 2026-12-28 · tools/native_locals.py, CMakeLists.txt

## Nine tenths of the compile time were headers, and the usual precompiled header saves little

A source of ten lines took 5.5 s, 5.1 of them in headers: the declarations of the game's functions are inline functions, and the fields are templates. A
precompiled header with all of them only took it to 3.3 s, because every source still instantiated and checked all the inline functions. With
`-fpch-instantiate-templates` that is done once: 0.2 to 0.9 s, and the objects are the same byte for byte (52 of 52 compared). All the sources of the
game check in 2 minutes with four processes; it was over an hour.
`GT_PRECOMPILED_HEADERS` is on by default with clang. ccache needs `CCACHE_SLOPPINESS=pch_defines,time_macros` and `CCACHE_DEPEND=1`
(without it, it preprocesses the whole header for each source: 8 s instead of 1.3); the build passes `-fno-pch-timestamp` so
that a header that is only newer does not count as changed. A header that does change compiles the whole game again.
`tools.same_code` does the same for each side: ten times faster. Watch out: with it, a source that forgets an include compiles; the random inputs compile without it.

Found: 2026-12-28 · CMakeLists.txt

## A comparison that says "different" for the wrong reason has not been proved

`tools/both_forms.sh --sabotage` gave the plain form another start time and said "different" twice, so it looked proved. The plain form was crashing in
those two runs. Once it no longer crashed, the sabotage gave "the same": the start time changes nothing in those routes. Two real faults put in fields of
the car went unseen too: no route turned a turbo on, and the last picture of the memory (vblank 12,000) came before the race started (12,844).
Fix: the sabotage is the first press half a second later; a run that does not reach its end is "not compared", never "different"; the memory is written
every 1,500 vblanks and the car drives in the race. With that, three faults in fields that the race does use are seen, and a fault in the turbo is not.
Rule: a sabotage counts only if every run reached its end and the difference is the one that was put in. What no route runs, this comparison does not see.

## A random input finds the reads on the wrong side of a call

137 functions differed from the original on random inputs since before they had types. 98 of them only in states that the game cannot have: an output on
top of its input, a comparison that answers nothing. 37 were corrected and two left as they are, because only a method that answers nothing would show it.
The usual fault was a value read after a call and not before it (the load is in the delay slot of the `jal`), or the other way round. Two were worse:
`08B31600` (games over the network) passed its arguments one place off, and `08B3FB80`/`08B3FBF0` read with `lw` what the original reads with
`lwl`/`lwr`, so from any address.
Rule: in a correction, read which side of the call each load is on in the asm. The gate only sees it when the callee changes that very word.

## `sprintf` found rubbish in the plain form: the arguments that go on the stack (2026-12-28)

The first run of the plain form with the stack frames as C++ arrays stopped at once: a block of 2 GB asked for, from `sgx-psp-at3-nmax=202347264`
in a configuration text that `08AC864C` writes with `sprintf` and nineteen values. Six go in registers, the rest at the start of the caller's frame. A variadic
function keeps the registers in the last words of its own frame and reads on from there **through a pointer**, so looking for loads past the end of the
frame (`tools.native_frames`) does not see it; what does is `sw t3, size-4(sp)`. 51 frames stay in the emulated stack for that (`GT_SHARED_FRAME`).
Two more stay for another reason: `08B2E55C` and `08B2E6DC` ask which thread is running by looking for the address of a local variable in the game's table of
stacks (`08B2E13C`, table at `0x08D68DC0`); with the local elsewhere the index came out negative and the first one overwrote the variables before the table.
Variables that the original copies without having written them (`-DGT_FRAME_PATTERN=ON`, with a number of its own in each function's frame, showed whose they are):
`08B05DC4`, `08B32B5C`, `08B20DB0`, `08B14864` and `08804220`, which fill lists with an element nobody has set up yet. No other word of the memory changes with them.
In a normal plain build those words are garbage of the host, so compare the forms with the pattern builds (`GT_FORMS_CHECKED`, `GT_FORMS_PLAIN`).
**The place of the native stacks matters**: `memset` (`08B36018`) and `memcpy` look at bit 26 of the address, and with it set (video memory, `0x04000000`)
they leave the blocks of 64 bytes out. At `0x0C000000` local variables of 0x80 bytes or more were not cleared; coordinates changed in their last bits. They are
at `0x00100000`. Neither the random inputs nor `tools.same_code` can see this kind of mistake, because both compare the checked form, where all frames are in the emulated
stack. Only `tools/both_forms.sh` does.
Nineteen more routes showed two differences that are not of the game: the last thread stacks to be given back are free memory, no longer in the kernel's list; and the
tuning menu's texts ("0.5") are copied with more length than they have, so what follows the end is what was in the frame, an address of a variable among it, which is
not at a multiple of four. `tools/compare_memory.py` knows both now.

## A PSP thread that ends does not come back to its fiber (2026-12-28)

A decompiled function that waits keeps its native stack (a fiber, `host/fiber.cpp`) until its thread returns to it. A thread that calls
`sceKernelExitDeleteThread`, or that another one deletes, never does, and its fibers stayed taken for good: 112 after the start of the game, one more for each
loader thread. Nothing showed it while each stack came from the system on demand; in the plain form they come from the 63 MB where the game's addresses
reach, and the one after the last stopped the program. The kernel now tells the fibers when it deletes a thread (`gt::fiber::thread_ended`).

The larger part were not threads: `08B25968` (gzip) leaves with `longjmp` at the end of each file, over its own frame into that of `08B181E0`, and so never
returns either: 41 in the thread that loads files. When a call is made again from the same place (ra) at the same depth (sp) of the same thread, the
one before it is over, and its fiber is taken back. A lower sp alone says nothing: a callback may run on another stack.

## The audit of missing arguments read nothing for two days, and two calls to the sound had lost one (2026-12-28)

`sceAudioSetChannelDataLen(channel, samples)` got the channel alone (`08B82E54`), `sceAudioChangeChannelVolume` the channel without its two volumes (`08B82EC4`), and
`sceNetAdhocMatchingSelectTarget` the id alone (`08B2FE44`, whose three other parameters were lost with it). The original never writes those registers: the
argument arrives in one and goes on in it. While every function ran on the registers of its caller that was right; since the direct calls pass
C++ parameters (2026-12-27) what was there is whatever some earlier call left. The random inputs and the synthetic cases put the arguments in the registers
themselves, so they cannot see it. The first two only run when the music has no output channel of its own.
`tools.call_audit` should have said it and said "0 findings": it looked for `void func_…(` and `call(rt, ctx, …)`, and since that day the functions start with
`GT_FUNCTION(` and call with `call_address(game, …)`. It now reads both forms, and `config/import_arguments.tsv` (since then `config/platform.tsv`) has the arguments of 321 of the 329 system
functions (it had 144), so a call that passes less than its function reads is a finding by itself.
Rule: a check that finds nothing must be seen finding something again after the code it reads changes its shape.

Found: 2026-12-28 · tools/call_audit.py, src/game/unsorted/fn_08B80000.cpp

It happened again on the same day: the calls of the system got names (`platform::close(game, file)`) and the audit went from its 3 known findings to 0. It reads the
named calls now. The number of known findings is worth more than "no findings": write it down next to the check.

---

## A function that differs from the original "as before" is still wrong

The random inputs of a rewrite answer SAME, NEW (only the new form differs) or BEFORE (the old form differs too). A rewrite only has to look at NEW, so 68 functions
stayed with BEFORE for days. On 2026-12-28 each got its cause:

| | |
| --- | --- |
| 22 | a result register that nobody reads (`v1` after a guard of the compiler, `v0` of a constructor) |
| 12 | an argument that the callee does not read (`a2` of `08C0AF24`, `08C1984C`, `08C19A58`) |
| 16 | only when a method called through a pointer is supposed to return nothing, and here its result is used |
| 2 | data that would lie on top of itself or in the function's own frame (`088979C8`, `089F6F74`) |
| 2 | the same today: corrected since (`089DBFC8`, `08AFD7B0`) |
| 14 | a mistake of ours |

**The fourteen mistakes**, all fixed:

- `08B67C70` went on working with the mode word `08C96698` at -1, where the original returns at once. The game has 1 there, so it never happened.
- `08B7721C` stored the head of a list after a call, and the original stores it before (the store is in the delay slot of the `jal`).
- The other twelve used a value read before a call where the original reads the field again after it (`08BBFAAC`, `08C2B7F0`, `08B5F7EC`, `0892BD4C`…), or read and
  wrote in another order (`08B2AEC4`, `088A78D4`, `08C221B0`), or before knowing that it was needed (`088C22C8`).

No effect on play is known: it needs a call in between that changes the field, and we know of none (nobody searched). A mod that hooks one of them could.
Rule: a difference that is not new needs its cause written down too, and an instruction in the delay slot of a call happens **before** the call.

Found: 2026-12-28 · tools/equiv, src/game/unsorted/

---

## A name taken from the function beside it was wrong: call it and see what comes out (2026-12-29)

`08B529C8`, `08B52A08` and `08B52A48` are three functions in a row for the same object. The first draws into a picture, the second uses it as the depth buffer, and the third was
named `use_picture_area` from its place and its callers, with the commands that it "should" write. The test that calls each function by its name never came back from it: `08B52A48`
calls itself without end, in the original too (`jal` to its own address), and `08B52D24` calls it. A game that reached either would stop there.

The same test showed that a parameter named `plain` was `transposed`, the other way round. Comparing instructions says nothing about a name: a wrong one compiles to the same code.
Rule: a name that comes from what a function does is checked by calling it and looking at what it does. Names with the same parameters and the same commands need a value too, or the test
does not see them swapped.

Found: 2026-12-29 · config/render.tsv, host/tests/render_names_test.cpp

## After a conflict the names tool said that all was well, and it was not (2026-12-29)

`tools.names --write` changed what each function is called now into what the table says. When a conflict brought back a source with `func_08B60804(...)`, and the function was
defined with its name in another source, there was nothing to change: the call kept its address and `--check` said that all names were in the sources. 218 sources had it in their
comments too. Now an address is always changed into the name. The trial of a real conflict that the plan asked for found it; the unit tests had only sources that agree with each other.

`tools.same_code` had two blind spots with names: `func_ADDRESS_address` and a function given to a template (`with_words<Holder_copy>`), which it took for another one. And it is run
once with all the files: several at the same time delete each other's compiled headers.

Found: 2026-12-29 · tools/names.py, tools/same_code.py
## Two equal draws looked different by the bytes between their fields (2026-12-29)

Two runs of one program gave the graphics card the same vertices in another number of draws: 153 or 158 for the same picture, in up to two of every three pictures. The renderer joins a
draw to the one before when their states are equal by `memcmp`, and nine gaps between fields had whatever the memory had before. A note in the code said that the gaps were zero.
Nothing was drawn wrong, but it did more work than needed, and what the card gets could not be compared between two builds. Now each gap is a field with a 0 and `-Wpadded` is an error for
those structs (patch 0078). clang gives that error only in a source that uses the struct: a header compiled alone passes.

The first explanation was another one, and also true: the hash of a texture that the game writes while the other thread draws. With both in one thread (`LCS_GE_ASYNC=0`) more pictures
differed, not fewer. Rule: an explanation is tried by taking its cause away; if the difference stays, there is another one.

Found: 2026-12-29 · tools/patches/lcs-recomp/0078-no-gaps-in-what-is-compared.patch, host/draw_log.hpp

## Some destructors put only the table of the parent (2026-12-30)

A destructor puts its own method table in the object and then the one of its parent. In 38 of them the original compiler took the first write out, because nothing reads it, so the code alone says that they are of the
parent (`mFocusLeaveEvent` looked like `mCrossingEvent`). Trust the method table that has the function, and say nothing of one that is in no table and could be of either (`tools.classes.joined`).

## `same_code` said that 14 functions had changed, and only a name had (2026-12-30)

All 14 had a lambda or a `static constexpr` table inside. Clang puts the parameters of the function in the symbols of those pieces, so `Ptr<Object_X>` → `Ptr<mWidget>` changed the symbol, and a `$` in the one of a lambda cut it before it was
read. Both are read now. When something that cannot change the code comes out as `different`, look at what those functions have in common before you look at the code.
## A test whose graphics card says yes to everything proved nothing (2026-12-29)

The strips of a model go to the graphics card in groups (patch 0080). The unit test passed and three routes gave the same 29,662 pictures as before, and none of the two meant anything: with
lists nobody asked for a group, not once, and without them the card refused all 2,028,243, because one field of the transform had the PSP's kind of strip and not the card's. Each refusal
prepared again what was left of its model, and the race never ended. The card of the test took whatever it was given.

Later, with lights: the first sabotage (the lights of the first draw for ever) was not seen, since the light of the test never changed. And what looked like a wrong picture, 2,951 of them, was the
same vertices in 656 draws and not 662: a draw that has just looked at the content of its texture says so, and the next one did not join it.

Rules: something that stands in for a part refuses what the part refuses. "The same as before" counts only when a counter says that the new code ran. A measure of speed without a change
is the first sign that it did not.

Found: 2026-12-29 · host/tests/strip_groups_test.cpp, tools/patches/lcs-recomp/0080-groups-of-strips.patch

## The graphics gate was not looking at what we changed (2026-12-29)

`tools/gpu_gate.sh` compares what the card draws with the software renderer. Two things were wrong with it, and one hid the other:

- It wrote no picture. SDL (2.32 over SDL 3) now gives Vulkan a window to present to with `SDL_VIDEODRIVER=offscreen`, so the pictures went there and none came back. It ended with
  2, as it should. With `dummy` there is no such window and they come back (patch 0066).
- Once repaired it passed, 79 of 79, and that said nothing: without `--decomp on` gt_play runs the recompiled code, which writes its lists in the PSP's memory whatever `Direct` says.

Now it plays our code, the game says when it hands over its first picture without a list, and the gate fails when it should have and did not.
Rule: a check of a new way of doing something has to show that the new way was used. Before a green result is believed, look for what only the new code can leave.

Found: 2026-12-29 · tools/gpu_gate.sh, host/gt_kernel.cpp

## What saves work in drawing hides draws from who looks at each one (2026-12-30)

`GT_TEXTURE_DUMP` keeps the part of each texture that the game shows, from the vertices of every draw. The groups of strips (patch 0080) give the card all the strips after the first at
once, without going through the reader's draw command, so with the graphics card the dump saw one strip of each group and left the rest of the texture transparent. No comparison of pictures
sees it: the picture is right. Whoever adds a shortcut to `host/gt_ge_exec.cpp` has to look for what hangs from command `0x04`. The dump turns the groups off.

Found: 2026-12-30 · host/gt_ge_exec.cpp, host/tests/direct_draw_test.cpp, before it reached main

## A variable that the disc is read into: its place within 64 bytes moves the clock (2026-12-30)

`08B33D3C` cleans the cache around what it reads: one call for the whole lines, and one more for each end that is not at a multiple of 64. `open_movie_stream` reads 2,048 bytes into a variable of its own, which on the
PSP is 48 bytes past such a multiple. In the plain form it is in the C++ stack, and with the new stacks of the threads it came to a multiple of 64: one call less, so the clock 64 us behind, and
from there other turns (`race`: one turn; `save_garage`: other pictures). With the stacks 16, 32 or 48 bytes lower the two forms were equal, which is why it had never been seen. The frame of that function
stays in the emulated stack now (`GT_SHARED_FRAME`). Compare the forms with the pattern builds (`-DGT_FRAME_PATTERN=ON`, `GT_FRAME_PATTERN=0x5A`), or garbage of the host hides this.

## The clock of the console goes on with the calls, so a change of the scheduler moves it (2026-12-30)

The virtual time advances one microsecond for each so many calls (`Runtime::dispatch_boundary`), and who has waited enough runs at that moment. When the threads were copies of the
registers, each change of turn went back to the dispatcher twice and counted two calls. With one C++ stack for each thread nothing goes back, those two calls are missing, and every later turn
comes at another time: another order, other pictures. `host/platform/scheduler.cpp` (`arrive`) still counts them, before the thread that got the turn goes on.

Three more places count in a way of their own, and each was found by comparing the two programs count by count (thread, place, stack pointer), not by reading. A callback that the console
calls counts one less at its end if the turn was lost right at that call or at its return. A function that jumps to another one after the turn changed inside it counts once more
(`call_guest`, `counted_from_outside`): the old dispatcher went on with it from outside of all its calls. A `longjmp` over several calls counts once, where it is seen, and not again where it lands.

What the game's `longjmp` does (gzip, `08B25968` to `08B181E0`) is no longer a call that never returns: the return address of each nested call is another one (`0x0BAE0000 + 4 * depth`), so
the call that is reached is known, and a C++ exception (`JumpedOut`) ends the ones in between.

Three mistakes of the old scheduler that the new tests showed, none of them seen in the game: a thread suspended by another one while it slept for a time stopped the program with "deadlock" if it
was the first to wake; a thread that waited for a semaphore could be woken by `sceKernelWakeupThread`; and a case of the harness that went on for real gave back the return address
of another case that had begun inside it.

### A system call that gives the turn must leave `pc` at who called (2026-12-30)

The stub of a system call in the recompiled code goes back to who called only when no other thread had the turn during the answer: with the old scheduler a changed thread meant that the registers
were another thread's. With a C++ stack for each thread the answer comes back to its own thread, the stub saw a changed turn, left `pc` where it was and asked again: `sceKernelStartThread` twice, then
"PSP scheduler deadlock while waiting for sleep". Only `--decomp off` and `--decomp diff` go through those stubs, so eight equal routes with `--decomp on` did not show it and every route of the gate
did. The answers by number (`go_back` in `host/platform/by_number.cpp`) set `pc` themselves now. With the original functions the clock may be some counts of calls away from the old scheduler's (the
first time 64 µs, at the 15th turn): the recompiled code leaves its calls one by one after a changed turn. With `--decomp on` 46,783 turns are the same.
**Rule:** a change of the scheduler or of the system calls is tried in the three modes before its verdict.

### `0898A5F8`: a made-up text that ends in a cut letter reads what is left on the stack (2026-12-31)

`0898A5F8` differs in 1 of 16 synthetic cases of `garage` once the threads are C++ functions: the objects alive at the start of the cases are others (1,492 for 1,428), so the made-up text is another
one. It ends in the first two bytes of a three-byte letter; `read_utf8_code_point` (`08B1AC1C`) has no check, takes the final zero as the third byte and goes on into the bytes that earlier calls left
on the stack: a saved register, `08CF0000` in the original and `08D69100` in ours. Traced read by read; the same letters are read until there. Nothing to fix in the C; a text of the game is never cut.
**How to repeat one case in a minute:** in `run_synthetic_cases` let only the function in question spawn (all of them stay installed, or the state changes) and print every word that differs.

## setjmp and longjmp belong to the decompressor, and a jump out of C++ can still be compared (2026-12-31)
- `08B181E0` and `08B17848` call `setjmp`, `08B17104`, `08B17374` and `08B177E4` `longjmp`: they start and end `inflate_compressed_stream` (`08B25968`), which cannot say
  that its input is over. (The first version of the design called them the scripts' interpreter: nobody had read what ran between the two calls.)
- `gt::until_jump` fills the original's block of registers as `setjmp` does, with the return address that the original's `jal` leaves, not the one of `call_guest`. So the
  memory is equal in a case, and a recompiled `longjmp` lands too: `call_guest` sees the program go on at that address with that stack, and throws the same exception.
- An exception goes up through `GuestFrame`, `CallPlace` and the depth of the chained calls, which all give back what they hold. It does not carry the vector unit's registers.

## What the C++ library does with an exception, and what of it can be seen (2026-12-31)

- **Only the library catches and cleans up** (GCC 3.3's libstdc++). The game's own code has no landing pad at all: 90 functions catch and 235 clean up, every one at `08B54000`-`08B7FFFF` or `08C50000`-`08C7BFFF`.
  So a throw is heard only when a stream is above it; any other ends the program, without a clean-up, as in the original (its unwinder looks for who catches before it touches anything).
- **The unwinder leaves something for `begin_catch`:** the address of the object, 0x28 into the header. Without the unwinder nobody wrote it, and the program's last words (`08B65A7C`, which prints what a
  `std::exception` says) would have read address 0. `raise` writes it.
- **The gate cannot see a handler.** It stops at the throw.
  `host/tests/stream_failures_test.cpp` runs them, with the whole game linked; what is expected there was read from the asm, and twice it was the expectation that was wrong, not the function.
- **Random inputs found what the synthetic cases had not** (`08C71D00` had 17 equal ones, `08C56804` none that compared): both kept the stream's state across a call that may change it; the original reads it again. And the readers of numbers read the
  facet's table after they had written in their frame: it only shows when the facet is inside that frame.
- **A pad that only goes on is not a clean-up.** 67 of the 235 have a landing pad with nothing in it (`throw()` specifications that hold, or a guard with nothing to give back).
- **One clang per file, for 110 files at once, is 19.6 GB,** and `systemd-oomd` closes the whole terminal: `xargs -P4`, inside `gt-heavy.slice`.

## The list of functions lacked 42, and the build without recompiled code found them (2026-12-31)

- **36,051 functions, not 36,009.** The first program without recompiled code stopped at `08BB88F4`, a loop that a table of the program enters and no list had. Asking the
  ELF for every address that something points at, and that belongs to no function, gave 42: 26 are doors of three instructions before a destructor (a class with two bases), two are the program's own `.init` and `.fini`, and among the
  rest was the function that updates the whole display of a race (`088162F4`, 954 instructions), which only a method reaches.
- **As long as the recompiled code is inside, a missing function costs nothing and says nothing:** the original runs in its place. Only the build without it is a proof that the list is complete.
- **Random inputs said "equal" for a function that nobody had tested.** The display of the race takes sixty pointers of its object, and a random one is valid half of the times: no input went past the first few. Two of three faults put in on purpose were not seen.
  With valid pointers in the object that the function receives, and a third of the other values 0, the runs reach the end and the fault is seen. Put a fault in before believing "equal" for a long function.
- **A second reading written by another model, without seeing the first, found a real mistake** (a condition the wrong way round) that the random inputs had let pass.
- **A syntax check that cuts its output at 8 lines hides the errors behind the warnings.** Errors first, or errors only.

## A picture of the dump that was the next one (2027-01-01)

Two runs of one program gave one different picture out of a hundred (`dealer`, frame 157; `manual`, frame 112), and it looked like a drawing caught in the middle.
- It was not. The drawing thread shows the pictures too, in order. When it was late, the kernel left one out, and the dump took the next one: vblank 13442 and not 13440. The line `[frame-dump]` of the log has the number: compare it first.
- With `GT_FRAME_DUMP` no picture is left out now. Proof, on the same route with the drawing thread 15 ms late for each picture: before, 6 left out and that very one (13440) replaced by 13442; now none, 436 of 436 equal. The same delay on `garage` showed nothing: there no picture was late at the moment of a dump.
- Waiting for the drawing thread there, as the copy of the memory does, would have stopped the game for ever: that code runs in the drawing thread.
## A copy of the memory that did not wait for the graphics thread (2026-12-31)

- **One copy of the memory had 20 other words, once** (`GT_RAM_DUMP`, vblank 10500 of `save_trialmtn`), with the same pictures, sound and calls to the system: an "o" where the other runs had an "e". 38 more runs did not repeat it.
- The game draws a text by copying each letter to the same place with a command of the graphics list (`0xEA`), dozens for each list, and the graphics thread does it. The copy of the memory did not wait for that thread, so it could fall in the middle of a
  text. With the copies written down one by one, that "o" is there, halfway through a list. Now it waits: with the graphics thread 15 ms slower for each list, eleven copies are the same as at its usual speed; before, one of them was not the final one.
- Rule: whoever reads the whole memory waits for the graphics thread first (`wait_for_ge_idle`), as the comparisons already did.
- **The first explanation (a letter that arrived late) sounded right and was wrong:** it said which letter the corrected program would leave, and it left another. Say what the experiment has to give before running it.

## Two classes over the same memory hide each other's mistakes in a test (2026-12-31)

- The test of `gt::PlacedMemory` runs each write on the old class and on the new one, and both write in the same bytes. With a `copy_in` one byte short it still passed: the old one had just written the byte that was missing.
- Between the two, the test puts the bytes back. Then the fault is seen, and a real difference came out: more than 2 MB in the video memory goes round, and `memmove` does not say in which order it writes.

## The tests of the played form were never built (2027-01-01)

- A verdict builds and tests the form that compares with the original. In the other one (`-DGT_PLAIN_MEMORY=ON -DGT_RECOMPILED=OFF`) 11 tests of `host/platform` stopped linking with #1663, and nobody saw it: only `gt_native` and `gt_play` were built there.
- They took the recompiler's core with objects compiled for ours. They take `GT_CORE` now, and `gt::TestRuntime` (`host/tests/test_runtime.hpp`) gives a test its console in both forms: the played one has no memory until a `GameWindow` is there.
- CMake drops a repeated option and keeps the first one: with `-DGT_FRAME_PATTERN=ON` the tests' own `-UGT_FRAME_PATTERN` came after the only definition and took it away.
- After a change in `host/` or `CMakeLists.txt`, build **all** targets of both forms, and run `ctest` in both.

## The game stalled at the same places of a track: an allocation for each texture (2027-01-01)

- Found in Seoul, where the next part of the track brings dozens of textures at once. Every texture took its own `vkAllocateMemory`, 0.15-0.4 ms each on the desktop (RTX 3080 Ti, driver 620.85), and the worst picture made 359 of them: 50 of its 68 ms. The laptop (RTX 2080, driver 620.73) hardly shows it, and the laptop was where speed had been measured.
- Textures of up to 2 MB share blocks of 32 MB now (`host/draw/memory_blocks.hpp`, patch 0084). On the desktop, the slowest picture of the race that repeats in two runs: 66 → 16 ms; the next ones 45 → 11, 34 → 10 and 31 → under 8.
- An average hides this, and so does the counter of pictures a second: look at the slowest pictures of a route and ask which ones repeat between runs (`GT_FRAME_LOG`, `config/pad_routes/perf_seoul.pad`, about a minute). Measure on more than one computer.

## After two minutes at the start of a race the game slowed down for good (2027-01-01)

- The textures' descriptor sets come out of a pool of 4,096, and old textures are let go when the count of sets reaches it. The sets of the stencil (patch 0064) came out of the same pool and were not counted: it was full at 4,093, nothing was let go, each new texture failed and stayed to be sent, and every picture sent all of them again. 350 ms a picture, then 600, 900, 3,200.
- Standing still in Seoul brings about one new texture a picture, so it took two minutes; driving takes longer. Every route of a check ends before that, and a picture was never wrong, so no check could see it. `config/pad_routes/perf_seoul_stand.pad` gets there in under a minute without a limit of speed.
- The failure was said in a log that nobody had turned on (`runtime_log_error`). The line of `GT_PERF_LOG=1` that gives `uploads` is the one that showed where the time went.
- Patch 0085 counts them. Anything else that takes a set from `descriptor_pool` must add itself to `descriptor_sets_live`.

## Reading commands into named fields was 1.3 % slower, until repeated ones were let out first (2027-01-01)

- The renderer took the 256 numbers of the PSP's chip; now it takes `render::DrawState`. In the first form each word went through the checks of the state, of the matrices and the switch: a whole race took 1.3 % more processor time, although the card got the same.
- Most commands repeat what was already so. A table by number lets those out first, and the race takes what it took before.

## A thread started with the vector unit in a state no PSP program sees (2027-01-02)

- The unit's three settings for the next operation (which lanes it takes, and how it writes them) were 0 when a thread of the game started. On the console they mean "leave everything as it is" (`0xE4`, `0xE4`, 0). With 0 the first vector operation of a thread took the first lane four times.
- Nobody saw it while both sides of the gate ran the same numbered operations: both were wrong alike. 64 of the 66 differences of the functions written in plain C++ were this one. `run_thread` (`host/platform/scheduler.cpp`) sets them now.
- Two differences were left, each in one synthetic case, and both are a "not a number" on the two sides with other bits inside: `0x08B5A668` (`FFE1FFA1` against `FFDEFFA1`) and `0x08B56C94` (`FFFFFFFF` against `FFFFFF00`, four words). x86 keeps the operand that comes first, and the compiler picks the order. Read the whole words before saying so: the gate's report gives single bytes.

## A function with a result and no `return` compiled (2027-01-02)

- A body that forgot its `return` gave only a warning among many, and left whatever was in the register. `-Werror=return-type` is on now for all that is not generated.

## A texture's signature also covers what lies after the texture (2027-01-02)

- `tools/both_forms.sh` said that the card got other pictures in 2-8 % of them, with the same lists of commands, pictures and vertices. Written in full (`GT_DRAW_WORDS=N`), one draw differed, and only in the signature of its texture or of its palette.
- A texture is taken with its height rounded up to a power of two and a palette with its 256 colours, used or not. What comes after it in memory belongs to something else: here an address of a variable in the program's stack, moved by 96 to 864 bytes because the frames of the functions changed size. A dump of the memory at that very picture (`GT_RAM_DUMP=DIR:VBLANK`) shows it.
- So two plain builds with other frames differ in that too, besides the addresses themselves in `ram_*.bin`. Before calling it noise: every word that differs has to be an address of the same stack, moved by a multiple of 16.
- It also means that a texture is sent again when its neighbour in memory changes, although it has not. Not measured yet.

## A check that could not fail: the mark that only the outer function got (2027-01-02)

- The gate marks the vector registers that a function of `config/vector_leftovers.txt` leaves, so that whoever reads one fails. It did so only after **our** function, and in a case the functions that ours calls are the originals: what they left was there as always, and a read of it passed unmarked.
- Found with a fault on purpose: `PspLists_translate` giving back a register that `translate_matrix_2` had left got 1000.0, not the mark. The case was red all the same, which could have been taken for a pass. Look at **why** a fault is detected, not only whether.
- `run_called_original` (`host/diff_harness.cpp`) marks after those too. The same fault gives `7F95C0DE`, and the 102 functions compare as before.
