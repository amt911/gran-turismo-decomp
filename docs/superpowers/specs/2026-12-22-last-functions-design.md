# The last 37 functions: what each group needs, and a stop for functions that never return

Status: **draft, awaiting user approval** (2026-12-22). No code before it is approved. Follows the three "harness walls" specs of
2026-12-21.

## Intent and why

The goal is 100 % by the end of December. Once PR #1592, PR #1593 and the second walls batch are on main, 37 functions are left
(15,912 of the 4,172,636 bytes, 0.38 %; list from `tools.progress`). 29 of them (9,572 bytes) have no draft the gate can accept. None is missing for lack of writing: each sits behind something the gate
cannot see. This spec lists them all, designs the one cheap step (group A), and asks for a decision on the rest.

| Group | Functions | Why the gate cannot accept them |
| --- | --- | --- |
| **A. Never return** | 08B6459C, 08B645B4, 08B645CC (terminate), 08B77B04 (abort), 08B77D5C (exit), 08B35530 (`break`), 08AD093C (thread main that ends in a sleep loop), 08B17104 (ends in longjmp) | a case ends when the function returns; these end in another routine that does not come back |
| **B. Loop for ever** | 08BB1534 (`j` to itself), 08B52A48 (calls itself without end) | the original never ends, so the case is "original hung" |
| **C. Throw** | 08B62498 (`__cxa_throw`), 08B6250C (rethrow) | end in the unwinder, but may come back when nobody catches |
| **D. Catch** | 08C71544, 08C717C8, 08C71A7C, 08C71D00 (ostream `<<`), 08B63AF8 (unexpected handler) | an exception has to land inside the decompiled body (stage 3 of the exceptions spec) |
| **E. Rewrite sp / ra** | 08B7B2E4, 08B7B34C (setjmp, longjmp), 08B181E0 (calls setjmp), 08B7470C, 08B754C4, 08B75710, 08B758A4, 08B75B04 (unwinder core) | they jump into a frame of another function |
| **F. Return address in dead stack** | 08B04D98, 08B05084 | a callee copies stack words nobody wrote; some hold return addresses, which are the harness's own in a decompiled body |
| **G. NaN bits** | 08B57F2C (VFPU 4x4 inverse) | 21 of 22 cases equal; one lane of a NaN differs |
| **H. Not a function** | 08B84938 | the tail of the function before it: only a branch at 0x08B848A8 reaches it, no call |
| **I. Drafted, never compared** | 08961EF0, 088FCCCC, 08862C90, 089B7574, 08A1D07C, 08AA15C0, 0893769C, 08BEFE30 | a draft exists; the cases fault, wait for another thread or hit the time bound in the original. Ordinary work, no decision needed; two need a small case feature: 08961EF0 a ninth argument on the stack, 08BEFE30 readable memory at address 0x10 |

## Goals, non-goals, anti-goals

- Goal: groups A and B verified by the gate, with a check that has been seen failing.
- Goal: every other group has a written decision, so the README can say exactly what is left and why.
- Non-goal: catch sites and the unwinder core (D, E) in this spec.
- Anti-goal: no difference is ignored to make a function pass; no captured case is removed.

## Approaches for A

1. **A terminal stop (pick).** Entry to a routine on a short list ends the run of a synthetic case, in both runs, as entry to the
   unwinder does since #1591. The gate then compares which routine was reached, its argument registers, sp, the callee-saved registers and
   the whole end-state RAM. About a day; reuses the mechanism of `unwind_stop`.
2. **Accept them by reading.** They are 8 small functions (492 bytes). No host work, but they would be the only registered functions
   with no comparison at all, and FINDINGS 4022-4050 records two drafts of this very group that were wrong and passed every static tool.
3. **Leave them recompiled.** Breaks the 100 % goal for 492 bytes.

## Design (approach 1)

- **The list** is explicit, in `config/terminal_routines.txt`: address, name, evidence. First entries: 0x08B77654 (`_exit`), 0x08B7B34C
  (longjmp), 0x08B35530 (`break`), and the sleep import that 08AD093C loops on, reached for the second time. A routine is stopped at only when it is
  not the function under test.
- **In the harness** (`host/diff_harness.cpp`): a `TerminalReached` like `UnwindReached`, raised from a trampoline installed on the listed
  addresses in synthetic mode only. Outside a synthetic case the trampoline runs the original, so play and the route gates do not change.
- **Compared:** the routine's address, a0-a3 and t0-t3, sp, and RAM as in any case. (The approved text also had s0-s7 and fp. Taken out on
  2026-12-22, after the first run with every function installed: a decompiled body keeps its values in C++ variables, so those registers hold the
  caller's there, and nobody reads them once the routine does not return. Eleven functions on main, equal in all their other cases, differed
  only in them or in arguments `break` does not take.) Of a0-t3 only the registers the
  routine takes (its prototype, a column of the list; added while building it: sceKernelExitGame takes none, and a0 held what the call before
  it had left there). The 64 KiB below the entry sp stay excluded.
- **Mismatches:** one run reaches a terminal routine and the other returns, or they reach different ones.
- **Group B:** `break`-free endless loops. Both runs must hit the case's time bound with equal RAM at the bound; for 08B52A48 the bound is the
  stack limit, not time. If that needs more than a few lines, B goes to "accepted by reading": 36 bytes with one possible reading each.
- **08B17104** is two functions the analysis joined: 20 bytes that end in longjmp, then a destructor at 0x08B1711C that nothing in the ELF
  refers to. The boundary is corrected first.
- **Report:** counted in the weaker tier, next to the throw evidence of #1591 ("ends in a terminal routine: N cases").

### Tests and sabotage

- CTest: a terminal entry ends both runs; different routines mismatch; a return against a terminal entry mismatches; outside synthetic mode the
  routine runs.
- Sabotage in the real gate: `tools.decomp_gate sabotage --synth` on each function, plus one body with a wrong argument to `_exit`.
- One full synthetic pass on main before and after: the compared counts of the other functions must not fall. (A listed routine now ends cases
  that used to be "not comparable", so counts may rise.)

## Decisions asked of the user

1. **A and B:** build the terminal stop as above? *Recommended: yes.*
2. **F:** the two constructors are equal except for words where the original holds an address right after one of its own `jal`s and the
   decompiled run holds the harness's return address. Accepting exactly that pair would widen the comparison, which the rules forbid, so it is
   the user's call. *Recommended: park them, with the reason in the README, until the emulated stack is gone (then the difference cannot exist).*
3. **D and E:** exceptions and setjmp only make sense while there is a guest stack. *Recommended: do not build stage 3; replace these 13
   functions by the host compiler's own exceptions and setjmp in the no-emulation phase, and count them as "platform" until then.*
4. **C:** same machinery as D, so the same answer. *Recommended: with D and E.*
5. **G:** eight versions were tried on 2026-12-20, the last ones through the same vector routines as the original. The bit that differs is
   the payload of a NaN made from random matrices, and the host compiler picks it. *Recommended: park with F; both go away once the function is
   plain C++ on floats and the reference is no longer the recompiled code.*
6. **H:** take it out of the count. It is part of another function; the total becomes one lower.

With the recommended answers, what stays outside is 15 runtime functions (C, D and E: exceptions and setjmp, 7,068 bytes), the two constructors
of F and perhaps G. The README would name them and say why, and not claim a bare "100 %".

## Risks

- A routine on the list that does return in some state would cut cases short and hide what follows. Each entry needs its evidence that it never
  returns; the before/after pass above is the check.
- The stop throws through host frames of recompiled units, as the unwinder stop already does; no new mechanism.
