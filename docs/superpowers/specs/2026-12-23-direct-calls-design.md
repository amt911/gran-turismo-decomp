# Direct calls: decompiled functions with real parameters

Status: **approved by the user on 2026-12-25**, with a yes to the three questions below. Stage 2 of
[no emulation](2026-10-19-no-emulation-design.md), whose stages are approved; that spec asks for a plan of its own per stage.

## Intent and why

Every decompiled function still has the shape of the console's calling convention:

```cpp
void func_08850854(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    ...
    call(rt, ctx, 0x088A5B3Cu, {converted, list});
```

After this stage it is a C++ function, and a call is a C++ call:

```cpp
void func_08850854(Game &game, u32 output, u32 source, s32 count, u32 object_holder) {
    ...
    func_088A5B3C(game, converted, list);
```

Three reasons: a person can read and change it (mods are the goal), the compiler checks how many arguments a call passes (two bugs that broke play on
2026-11-26 were a missing argument), and each call stops paying for a copy of the whole register file and a dispatch.

## What was measured (2026-12-23)

- 35,987 decompiled functions; about 111,000 calls by address in `src/`, 1,800 virtual calls through the helper.
- **Signatures can be computed.** A script reads the asm of every function, follows which registers are live through the call graph until nothing
  changes, and gives each function's argument registers and which results its callers read (3 seconds for the whole game). 12,088 functions take one integer argument, 8,669 two, 3,174 three, 6,034 none.
- 20,699 functions have no direct caller: they are reached through tables (virtual functions, callbacks, scripts). Their arguments come from their own
  asm; their result, from the return kind that the registration already declares and the gate already checks.

Task 1, measured on 2026-12-25:

- **Speed.** Profile of 45 s of the `race` route (`--decomp on`, uncapped, `perf` at 499 Hz), samples of the thread that runs the game: 27 % in the
  call machinery (`call_guest`, the trampoline, the dispatcher, the fiber checks), 17 % in the C library, which is the copy of the register file at
  each call, 25 % in decompiled functions, 12 % in vector unit helpers, 9 % in imports. So **up to 44 % of that thread's time goes away**, about 1.8 times
  faster. The software renderer runs on other threads and hides this gain; with the GPU renderer the game thread is what counts. The shortcut of
  approach 1 is not needed to know this, so it is not written.
- **Signatures against the C.** 64,928 calls by literal address: 39,404 (61 %) pass exactly what the callee reads, 9,676 (15 %) pass more, 2,411
  (4 %) fewer, 12,758 (20 %) go to an address that is not a literal at that place (macros, templates, tables), 657 to a library or a function that stays
  recompiled. The calls that pass more come from 1,996 callees; one of them, an empty check (`0x08A5BB7C`), is a third of them.
- **Callers known.** 15,288 functions have a direct caller; 14,219 of those have their address stored nowhere (no data word, no `lui`/`addiu` pair),
  so every caller is known. For 7,489 of them nobody reads `v0`, `v1` or `f0`, not even a function that returns it to callers nobody knows: question 1
  applies to these (`config/signatures.tsv`, #1624).

- **Results that are none.** 3,483 functions with callers nobody knows are registered with a result that some path to their return never sets. A
  compiled function that returns a value sets it on every path, so they return nothing, and the gate does not compare the register (question 3).

## Goals, non-goals, anti-goals

- Goal: every decompiled function has typed parameters and a typed result, and calls between decompiled functions are C++ calls in the game build.
- Goal: the differential gate keeps comparing every function one by one, with the same cases, from the same source.
- Non-goal: structs and pointers instead of `u32` addresses (stage 3), new names, or removing `Runtime` / guest memory.
- Anti-goal: two versions of the source, one per build.

## Approaches

1. **A shortcut inside `call_guest`** when the target is decompiled. One day of work and faster, but the source does not change: no readable
   signatures and no checking by the compiler. Useful only as the way to measure the speed gain.
2. **Typed signatures by script, one source for both builds (pick).** The script writes the signature of each function and rewrites its calls;
   what it cannot convert keeps the old form and is listed. The gate decides, as for any change.
3. **Rewriting by model, function by function.** 36,000 functions again; the change is mechanical, so there is nothing for a model to decide.

## Design (approach 2)

- **`config/signatures.tsv`**, written by `tools/signatures.py`: address, result (`void`, `u32`, `float`, pair), integer arguments, float arguments, and
  where each came from (asm, callers, by hand). Corrections by hand live in a second file with their reason, so that regenerating never loses them.
- **`include/gt/functions.hpp`**, generated: one declaration per function, under its real name when `config/symbol_addrs.txt` has one.
- **Definitions** use one macro, `GT_FUNCTION(address, name, result, parameters)`. The body gets an internal name; the public name is an inline function that
  calls it directly, or through `call_guest` when the gate runs, so nested cases, sabotage and `GT_DECOMP_ONLY` work as today. **One build does both**
  (found while writing task 3): the choice is a flag per function that `--decomp on` sets, one predictable branch per call. A mod that hooks a function
  clears its flag, so the hook sees every call; with two builds the hooks of the game build would have missed the direct ones.
- **From the original's side** (recompiled code, tables, threads) a small adapter reads the registers, calls the function and stores its result. The
  22 functions that stay recompiled keep working through it.
- **Virtual calls** stay `call_virtual`: the target is an address read from guest memory. In the game build it looks the address up in a table of adapters.
- **Leftover registers.** Many bodies set `v0` or `v1` only because the original leaves something there. A function whose result nobody reads
  becomes `void`, and the gate then stops comparing that register **for that function only, with the evidence in the table**. This is a change in what the
  gate compares, so it is question 1 below.
- **Preemption.** The console's threads switch after a number of dispatches, and every call counts as one. Direct calls would count fewer. The
  game build counts one at each direct call, in one inline counter, so the threads switch where they do today.

### Order of work

1. Measure (done, see above).
2. `tools/signatures.py` with tests; the table; the generated header.
3. The macro, the adapter and both builds, on 20 functions chosen by hand (floats, pairs, virtual, recursive, one that sleeps).
4. The conversion script, by groups of about 250 functions with their verdict, leaves first.
5. The game build of every converted group runs all routes: same file reads, saves and frames as the gate build.

### Checks that have to be seen failing

- One argument removed from one call: the compiler refuses it.
- A wrong result kind in the table: the gate reports it.
- The adapter with two arguments swapped: the gate reports it in every function of the test group.
- The direct-call counter taken out: the route comparison reports it.

## Questions for the user (answered yes on 2026-12-25)

1. **Registers nobody reads.** May the gate skip `v0`/`v1` for a function whose callers, all known, never read them? *Recommended: yes, only when every
   caller is known: 7,489 functions (task 1). The rest keep being compared.*
2. **When.** Start now, or after the structured rewrites are all on main? *Recommended: measure now (task 1), convert afterwards, so that each function
   changes once.*
3. **Results that some path never sets.** May the gate also skip `v0` for the 3,483 functions of "Results that are none", whose
   callers are not all known? *Recommended: yes. The register holds what was there by chance on that path, so no caller can use it.*
   Answered yes by the user the same day; what they write to memory and the calls they make are compared as before.

## Risks

- A signature the analysis gets wrong gives a call with one argument too many or too few. Too few is caught by the gate; too many is harmless
  but misleading, so the table marks the functions where an argument is only passed through to an unknown callee.
- `src/` has 2,348 local macros that define families of functions. Each family is converted once, by its macro; the ones the script cannot read
  are expanded first.
