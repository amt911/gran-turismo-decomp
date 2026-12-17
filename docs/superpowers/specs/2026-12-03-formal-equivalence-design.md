# Formal equivalence: verifying functions no route reaches

Status: draft for approval · 2026-12-03 · approach chosen by the user (option 1: bounded model checking with a product
harness) · user's words: "también yo pueda aportar jugando, que se pueda de ambas formas".

## Why

The differential gate proves a decompiled function by running it beside its recompiled original on real inputs. A
function no route and no synthetic case reaches cannot be proven that way. On 2026-12-03 that is **2,614 functions
(870 KB)** of the 23,208, and the candidate pool for new decomp drafts is empty: about 850 drafts were dropped because
nothing compared them. Matching decomps (SM64, OoT) never had this problem because they prove each function statically
(identical bytes from the original compiler); we cannot, because Sony's compilers are not public (strategy B,
2026-10-09).

This feature proves a decompiled function equal to its recompiled original **for all inputs**, without running the
game, so these functions can be verified too. The pad route recorder stays: the user contributes by playing, and both
ways count.

## Goals

1. A tool, `tools/equiv.py`, that takes one function address and its decompiled C++ and answers **PROVEN**,
   **DIFFERENT** (with a counterexample: input registers, memory bytes and the first differing output) or **UNKNOWN**
   (timeout, a construct the harness does not support, or the tool's front end refusing the code).
2. The equivalence it proves is the gate's own (`host/diff_compare.hpp` `first_difference`): the return registers the
   function's `ReturnKind` names, the callee-saved registers (s0-s7, sp, fp, ra), and every RAM byte outside the dead
   stack below the entry sp. Caller-saved temporaries never count. VFPU state counts as in the gate (no remaining
   function uses the VFPU today; the harness refuses one that does, see Non-goals).
3. The reference is the recompiler's output for that function (the same code the differential gate compares against),
   never a second lifter of ours.
4. Proven functions count as verified in the progress report, **reported apart** (like synthetic cases today):
   "verified by proof: N". Claude's call, user may change it.
5. The batch pipeline can use it: a draft whose functions are "nothing compared" goes through the tool; PROVEN functions
   are kept with the proof as their evidence.

## Non-goals and anti-goals

- Not a replacement for the differential gate where the gate reaches: routes stay the first proof and the boot check
  stays mandatory for every PR.
- No second, hand-written MIPS lifter as the reference (a lifting bug would make proofs meaningless).
- No unbounded loop proofs in this phase (see Bounds). No VFPU support in this phase (0 of 2,614 remaining functions).
- Anti-goal: a check that has never failed. The tool must be sabotaged and must catch known bugs before it counts.
- Anti-goal: "PROVEN" for something it did not check (a refused construct must be UNKNOWN, never PROVEN).

## The functions it targets (measured 2026-12-03)

2,614 undecompiled functions, median 172 bytes. 31 % contain a loop, 36 % an indirect call (`jalr`, vtables), 14 % FPU
code, 0 % VFPU. **69 % have no loop**, so a bounded proof of them is a complete proof.

## Approaches considered

1. **Bounded model checking with a product harness (chosen).** Both versions compiled against a small verification
   header that provides the API they use (registers, memory, calls). A harness runs both on the same symbolic entry
   state; calls go through a shared oracle. The model checker proves the outputs equal for all inputs. Tools: ESBMC
   (clang front end, better C++20 support) or CBMC; Phase 0 picks one.
2. **alive2 (LLVM translation validation).** Built for "are these two functions equal" and already models calls and
   memory, but needs LLVM and alive2 built from source (hours, many GB) and is sensitive to IR shape. Rejected for
   cost and fragility.
3. **KLEE (symbolic execution on LLVM).** A 32 MB symbolic memory and loops make it explode; weak for "all inputs".
   Rejected.

## Design

### The reference side: extracting the original from the recompiler's output

The recompiler emits large units (`recomp/generated/generated_unit_NNNN.cpp`) of labelled code, not one C++ function per
game function. Each instruction address has a label `L_XXXXXXXX:`; a call sets `ctx.gpr[31]` to the return address,
sets `ctx.pc` to the target and `return`s to a dispatcher, which later resumes at the label of the return address. A
function return is `ctx.pc = ctx.gpr[31]; return;`.

`tools/equiv.py` extracts, for function F with range [start, end) (from `recomp/analysis/functions.tsv`, cross-checked
with `decomp_boundaries.txt`), every labelled block inside the range, and rewrites each `ctx.pc = T; return;`:

- T equal to the entry ra (symbolic, assumed outside [start, end)) → function exit.
- otherwise → a call: `oracle_call(T)`, then a `switch` on `ctx.gpr[31]` over F's continuation labels (`goto L_...`);
  a continuation outside F after a tail call (`j` out of F) → call followed by exit.

Anything the extractor does not understand (a label it cannot place, a jump into the middle of another function, an
unknown runtime helper) → UNKNOWN, with the reason.

### The decompiled side

The decompiled function is compiled from its real source file, unchanged, against verification headers placed first
on the include path (`tools/equiv/include/`): `psprecomp/runtime.hpp` (Runtime with a symbolic memory,
AllegrexContext with gpr/fpr/hi/lo), `guest_call.hpp` (`call_guest` routed to the oracle; `GuestFrame` as today) and a
no-op `decomp_registry.hpp` (the registration macros). The helpers each file defines (`call_set`, `call_here`, `jump`,
`load8`…) compile as written, so they are checked too.

### The harness (product program)

1. Entry state: symbolic gpr/fpr/hi/lo and one symbolic RAM (a byte array over the guest range), shared by both runs.
2. Run the original on a copy of the state, then the decompiled on another copy.
3. Calls: the k-th call of each run goes through the oracle, which records (target, a0-a3, t0-t3, f12-f19, sp) and the
   memory at that point. Both runs must make the same calls in the same order with the same recorded values and the same
   memory (asserted). The oracle then gives both runs the same fresh symbolic v0, v1, f0 and the same fresh symbolic RAM
   (a callee may write anything), keeps the callee-saved registers, and gives each run its own fresh symbolic
   caller-saved temporaries (so code that reads a temporary after a call is caught).
4. Exit: assert the gate's observables equal (goal 2). RAM equality is checked at one symbolic address (any address,
   so all of them), outside the dead stack below the entry sp.

### Bounds and verdicts

- Loops unwound up to N iterations (default 8). With unwinding assertions on: if they hold, the proof is **complete**;
  if not, the result is **PROVEN (bounded, N)** and the report says so. Both count as verified; the report and the
  evidence keep the distinction.
- Per-function timeout (default 300 s) → UNKNOWN.
- FPU: both sides use host IEEE float operations; the model checker reasons about them bit-precisely. NaN payloads need
  the rules in "Floats and NaN payloads" below.

### Floats and NaN payloads (2026-12-07)

The gate compares float registers and memory by **bits**, and the hardware is deterministic: an operation on the same
operand bits returns the same result bits. ESBMC's default float theory (SMT floating point) has **one** NaN and leaves
its bits free **per evaluation**: `bit_cast<u32>(x)` of a NaN `x` returns a different word for each copy of `x` (two
SSA symbols that are equal as floats), so a float that only passed through, a callee's `$f0` stored to memory in both
runs, a setjmp's `f20-f31`, a VFPU register copied with `lv.q`/`sv.q`, came out DIFFERENT ("equiv: memory at exit",
"memory at call") although both runs wrote the same bits. Repair sessions blamed the tool (right) and left the drafts
unchanged. Rules now:

1. **Floats are bit vectors** (`--fp2bv` on every run). A NaN keeps its bits through copies, `bit_cast`, negation and
   `fabs`, as on the hardware; a pass-through is exact. The solver is also faster on these (10-30 s against 40 s to a
   timeout).
2. **`same_float` compares bits**, with no "two NaNs are equal" clause: payload and sign count, as in the gate.
3. **A NaN that can reach a float operation is never PROVEN.** An operation on a NaN returns the *model's* NaN (a
   canonical one), not the hardware's (x86: the first NaN operand, quieted; the default NaN of an invalid operation is
   `0xFFC00000`), so `x + y` against `y + x` is equal in the model and differs on hardware. After the twins, a PROVEN
   of a program that may compute with floats runs the **hazard run**: `--nan-check` (ESBMC asserts that `+ - * /` and
   fma never produce a NaN) with `-DEQUIV_NAN_HAZARD` (the header asserts the same for the arguments of `sqrt`,
   `floor`, `ceil`, `trunc`, `round`, `rint`, `nearbyint`, `fmin`, `fmax`, `fmod`, which ESBMC does not instrument). If
   a NaN can reach one, the verdict is **UNKNOWN** (reason "a NaN can reach a float operation ..."), never PROVEN: the
   check is sound, and the cost is that arithmetic on a symbolic float input (any input can be a NaN) is not proven.
   A function that only moves floats, which is the case behind the false DIFFERENTs, is hazard-free.
4. Considered and rejected: canonicalising every NaN or comparing floats by value (both hide payload and sign
   differences the gate sees, FINDINGS "func_08945F6C"); a fresh nondet NaN per evaluation (the old behaviour: sound but
   it rejects pass-through); assuming no NaN inputs (an unsound class of inputs: the gate injects NaNs). Completeness
   for arithmetic needs a float type that carries the hardware's payload rules per operation (a deterministic function
   of operation and operand bits, shared by both runs); the code uses the builtin `float` and the real
   `AllegrexContext`, so it is a rewrite of both, left open.
5. Callee-saved FPR saves (`swc1 f20-f31` in the prologue) stay ordinary memory: both runs store the same bits, which
   are now exact, and the proofs of 08927B84 and 08B7B2E4 hold. Not compared at exit: `f20-f31` after the return (a
   draft that clobbers one and does not restore it is not seen); treating the saves as spill slots and comparing the
   registers at exit is the follow-up.

### Evidence and integration

- `tools/equiv.py ADDRESS [--file SRC] [--unwind N] [--timeout S]` prints the verdict and writes
  `recomp/analysis/equiv/<addr>.json` (verdict, bound, tool version, time, counterexample).
- Proven functions are listed in a committed file `config/proven.txt` (address, bound, tool version, date), the
  evidence a PR cites; `tools.progress` reports "verified by proof" apart.
- The batch pipeline (gt-ops) runs the tool on "nothing compared" drafts; that wiring is ops scripts, not this repo.

### Testing the tool (it must fail before it counts)

- pytest (TDD, coverage ≥ 80 %) for the extractor and the harness generator on small fixtures.
- Known-equal pairs: functions already verified by routes → PROVEN.
- Known bugs: the `func_08873194` bug fixed in #1361 (old body) → DIFFERENT; every rewrite the gate rejected that
  still has its draft → DIFFERENT.
- Sabotage: flip s0 at entry of the decompiled side (the gate's sabotage) → DIFFERENT on every function tried.
- An unsupported construct → UNKNOWN, never PROVEN.

## Phases

0. **Spike (throwaway):** run ESBMC and CBMC on 3 hand-picked functions (one loop-free, one with a loop, one with a
   call) with a minimal header. Pick the tool that parses our C++20 and answers in reasonable time; record the result
   in FINDINGS. If neither works, stop and come back to the user.
1. Extractor + verification headers + harness + verdicts, with the tests above.
2. Run over the drafts already written for unreachable functions; measure PROVEN / DIFFERENT / UNKNOWN; report.
3. Pipeline wiring (gt-ops) and the progress report line.

## Constraints

- Tools pinned and fetched by `tools/setup.sh` (version or commit), never vendored; named in the PR.
- Heavy runs inside `gt-heavy.slice` (one solver can use several GB; cap parallel runs by measured RSS).
- Python that reads game data runs with `-I`. Nothing game-derived is committed: the extracted original lives under
  `recomp/` (ignored); only tool code, headers, tests (on synthetic fixtures) and `config/proven.txt` are committed.

## Decisions taken after the builder check (Claude's calls, user may change them)

1. **Calls in decompiled code.** Every call to another game function counts as a call through the oracle, keyed by its
   address, whatever form it takes: `call_guest` and its wrappers (`call_set`, `call_here`, `call_indirect`), or a
   direct C++ call to another `func_XXXXXXXX`. For direct calls, only the target function's body is compiled, and the
   other `func_*` symbols become oracle stubs. Local helpers that are not registered functions (for example
   `build_and_bind`) compile and are checked as part of the function.
2. **sp at calls.** sp is recorded and must be equal at every call. Frame sizes must already match the original's
   prologue; `tools.frame_audit` enforces that today. A difference is DIFFERENT, not noise.
3. **Memory at calls.** Equality is asserted outside the dead stack below the current sp at the call. A well-behaved
   callee writes below sp before reading there. The caller's frame above sp, including spill slots and out-parameters,
   must be equal. `SavedRegisters` writes the same slots as the original. At exit the gate's rule applies: nothing
   below the entry sp counts.
4. **Recompiler constructs.**
   - `aot_load*`/`aot_store*`, chained direct calls and local dispatch are rewritten by the extractor.
   - A jump table (added 2026-12-07): the table's words come from the ELF's read-only sections (`tools/equiv/tables.py`:
     the run of R_MIPS_32-relocated words at each address the function's own relocated `lui`/`addiu`/load pairs
     build, cut at the first entry that does not point inside the function). Both runs read those words as
     constants (`equiv_rodata`, a hook of `Ram::read_word` in every epoch: `.rodata` is what RAM holds at start and
     the game never writes it), so a decompiled side that reads the table from memory and one that switches on the
     index both compare with the original's own load. The `jr` is a dispatch over the table's distinct targets: a
     label of F is a `goto`, an address outside F a tail call. A target that is none of them (the index left the
     table, where memory is arbitrary) fails the equality `equiv: jump table`, so a proof also shows the index
     stays in the table; a DIFFERENT that vanishes when those lookups are pruned (`-DEQUIV_NO_TABLE_FAIL`) is
     reported UNKNOWN (the original indexes past its table only when a call that never returns, an assert, does
     return). A table in writable data is no table (a pointer variable may change).
   - A function that runs past the end of its generated unit continues in the next unit; `functions.tsv` entries that
     overlap (a size reaching into the next function) end at the next function's start.
   - A `j`/`goto` to an address outside F is a tail call there (any address, not only a function start: the decompiled
     side writes `tail_call(ctx, ADDR, ...)` for a jump into another function's middle too); a call whose return
     address lies outside F (the callee returns into the next function: a call that never returns, a fall-through)
     is the call, then a tail call there. A DIFFERENT verdict on a function with such a call is reported UNKNOWN: the
     difference may be only that the original's callee does return.
   - A register jump (`jr` not via ra, no return address set) whose target the asm shows is read from memory through
     no relocated address (a vtable slot, an object's field) or passed in (a0-a3) is a tail call to that dynamic
     target: the call, then exit, assuming the target word-aligned as every code address is (added 2026-12-04: 82 of
     the 83 undecompiled functions with a register jump are such virtual tail calls). When the target is chosen on two
     paths or an `if` lies between its load and the jump, every write of the register (and of what its address is
     computed from) must be such a load, a move or an incoming argument (a0-a3, t0-t3); a relocated value or a
     constant among them makes it a table. Any other register jump is UNKNOWN.
   - An indirect call (`jalr`) with a symbolic target goes through the oracle keyed by the target value. Both runs must
     compute the same target.
   - Imports and HLE stubs are ordinary calls.
   - Address translation (mirrors, masks) is the same function on both sides, taken from the runtime's Memory.
5. **Front end and memory model.** The verification headers replace the runtime headers, so the real `psprecomp`
   headers are never parsed. Guest RAM is an unbounded SMT array, which is sound; no sparse approximation is used. If
   the Phase 0 tool cannot parse the decompiled files with those headers, Phase 0 stops and comes back to the user. No
   rewriting of either side to suit the tool.
6. **Floats.** Each side compiles with the helpers it calls (for example `psp_mul`), and the checker uses IEEE
   round-to-nearest bit-precisely. PSP behaviour that neither side models stays out of scope, as in the gate.
7. **Thresholds.**
   - Phase 0 passes when the tool decides at least 2 of the 3 functions within 300 s each, and the sabotaged run
     comes out DIFFERENT.
   - Phase 2 goes on to Phase 3 when at least 10 % of the drafts tried come out PROVEN. Below that, report and stop.
8. **Fixtures.** The extractor's unit tests use synthetic, made-up code in the recompiler's style. Nothing
   game-derived is committed. Checks on real functions (known-equal pairs, the old `func_08873194` body from git
   history, rejected drafts) run locally, like the real-dump test, and are skipped when `recomp/` is absent.

## Left to the builder

The exact rewrite of the recompiler's call/return idioms (read from the generated code), the verification header's
details, the counterexample format, how the oracle's memory snapshot is represented for the chosen tool.
