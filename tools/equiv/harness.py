"""The product harness: one C++ program that runs the original and the decompiled function on the same symbolic
entry state and asserts the differential gate's observables equal (spec § The harness, decisions 1-3).

Text emitted after the decompiled source and the extracted original (`Extracted.code`). The harness has no loops
of its own: ESBMC drops loop iterations past the unwind bound silently with --no-unwinding-assertions, which once
pruned a whole run and gave a vacuous PROVEN (docs/FINDINGS.md); every repetition below is unrolled.

Calls (the oracle). The k-th call of each run must have the same target, sp, arguments and memory:
- $a0-$t3 and $f12-$f19: a register counts when both runs set it since their previous call (the decompiled run:
  since entry for the first call). The original leaves scratch in argument registers it does not pass (GCC takes
  $t0-$t3 first; a delay slot fills $a1 for a call that is then skipped), and the decompiled run keeps registers it
  does not pass (call_guest works on a copy), so comparing every register gives false DIFFERENTs. Blind spot: a
  decompiled call that leaves out an argument, or repeats the previous call's value where the original changes it
  (tools.call_audit's job);
- memory at one symbolic address outside the dead stack below the current sp and outside the original's callee-saved
  spill slots (private to the caller: SavedRegisters keeps them in C++ locals).
Then both runs get the same fresh v0, v1, $a1, f0 and VFPU state (what the real call_guest hands back) and the same
fresh RAM except those spill slots; the original also gets fresh temporaries (the decompiled caller's are untouched,
as with the real call_guest).
"""
from __future__ import annotations

import re
from typing import Literal

from tools.equiv.extract import Extracted

ReturnKind = Literal["Void", "Word", "DoubleWord", "Float"]
KINDS = ("Void", "Word", "DoubleWord", "Float")
SENTINEL_PC = 1  # never a call target: the decompiled side's ctx.pc changes only through tail_call
CALLEE_SAVED = (16, 17, 18, 19, 20, 21, 22, 23, 29, 30, 31)
CALLEE_SAVED_FLOATS = tuple(range(20, 32))  # $f20-$f31 (EABI)
ARGUMENTS = (4, 5, 6, 7, 8, 9, 10, 11)  # $a0-$a3, $t0-$t3 (EABI)
NAMES = {4: "a0", 5: "a1", 6: "a2", 7: "a3", 8: "t0", 9: "t1", 10: "t2", 11: "t3"}
TEMPORARIES = (1, 12, 13, 14, 15, 24, 25)  # $at, $t4-$t7, $t8, $t9 (arguments are handled apart)
VFPU_REGISTERS = 128
VFPU_CONTROL = 16
DEAD_STACK = 0x10000
MAX_CALLS = 64  # the most calls a harness is ready for (EQUIV_MAX_CALLS picks how many are modelled: 16 or 64)


def _lines(*parts: str | list[str]) -> list[str]:
    out: list[str] = []
    for part in parts:
        out.extend(part if isinstance(part, list) else [part])
    return out


def _new_epoch(spill_offsets: list[int]) -> list[str]:
    keep = [f"    const std::uint32_t keep{n} = raw32(m, sp + {offset}u);" for n, offset in enumerate(spill_offsets)]
    put = [f"    put32(m, sp + {offset}u, keep{n});" for n, offset in enumerate(spill_offsets)]
    return _lines(
        "// A call: the callee may write any RAM (a fresh symbolic base, shared by both runs) except the caller's",
        "// callee-saved spill slots.",
        "void new_epoch(psprecomp::Runtime &rt, std::uint32_t sp) {",
        "    equiv::Ram &m = *rt.mem.ram;",
        "    (void)sp;",
        keep,
        "    ++m.epoch;",
        put,
        "}")


def _probe_assumptions(spill_offsets: list[int]) -> list[str]:
    return _lines(
        "    __VERIFIER_assume(equiv::index_of(probe[k]) < equiv::kRamSize);",
        f"    __VERIFIER_assume(equiv::index_of(probe[k]) - (equiv::index_of(ctx.gpr[29]) - {DEAD_STACK}u) >= {DEAD_STACK}u);",
        [f"    __VERIFIER_assume(equiv::index_of(probe[k]) - equiv::index_of(ctx.gpr[29] + {offset}u) >= 4u);"
         for offset in spill_offsets])


def _keep_allowed(masks: dict[int, int]) -> list[str]:
    cases = [f"    case 0x{target:08X}u: return {mask}u;" for target, mask in sorted(masks.items())]
    return _lines(
        "// The result registers a callee known from its asm may leave alone (tools.equiv.callees); any other callee writes them.",
        "unsigned keep_allowed(std::uint32_t target) {",
        "    switch (target) {" if cases else "    (void)target;",
        cases,
        "    default: return 0u;" if cases else "",
        "    }" if cases else "",
        "    return 0u;" if not cases else "",
        "}")


def _orig_call(spill_offsets: list[int], vfpu: bool) -> list[str]:
    record = [f"    o_args[k][{n}] = ctx.gpr[{r}];" for n, r in enumerate(ARGUMENTS)]
    record += [f"    o_fargs[k][{j}] = ctx.fpr[{12 + j}];" for j in range(8)]
    record += [f"    o_unset[k][{n}] = k > 0u && ctx.gpr[{r}] == o_fresh[k - 1u][{n}];" for n, r in enumerate(ARGUMENTS)]
    record += [f"    o_funset[k][{j}] = k > 0u && same_float(ctx.fpr[{12 + j}], o_ffresh[k - 1u][{j}]);" for j in range(8)]
    fresh_arguments = [f"    ctx.gpr[{r}] = o_fresh[k][{n}] = __VERIFIER_nondet_uint();"
                       for n, r in enumerate(ARGUMENTS) if r != 5]
    return _lines(
        "void equiv_orig_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {",
        "    const unsigned k = ko++;",
        "#ifdef EQUIV_COMPLETE",
        '    assert(k < K && "equiv: call bound");  // more calls than the oracle models: only bounded',
        "#endif",
        "    __VERIFIER_assume(k < K);",
        "    o_target[k] = target;",
        "    o_sp[k] = ctx.gpr[29];",
        record,
        _probe_assumptions(spill_offsets),
        "    o_probe[k] = rt.mem.ram->raw_word(probe[k]);",
        "    new_epoch(rt, ctx.gpr[29]);",
        "    r_v0[k] = __VERIFIER_nondet_uint();",
        "    r_v1[k] = __VERIFIER_nondet_uint();",
        "    r_a1[k] = __VERIFIER_nondet_uint();",
        "    r_f0[k] = __VERIFIER_nondet_float();",
        "    // A callee known from its asm to never write a result register (a `jr $ra` stub) leaves the caller's value:",
        "    // both runs then read their own after the call. Always writing it hid a draft that never loaded a register",
        "    // the original sets before the call and returns through it. Any other callee writes all four.",
        "    r_keep[k] = __VERIFIER_nondet_uint() & keep_allowed(target);",
        "    ctx.gpr[2] = (r_keep[k] & 1u) ? ctx.gpr[2] : r_v0[k];",
        "    ctx.gpr[3] = (r_keep[k] & 2u) ? ctx.gpr[3] : r_v1[k];",
        "    ctx.gpr[5] = o_fresh[k][1] = (r_keep[k] & 4u) ? ctx.gpr[5] : r_a1[k];",
        "    ctx.fpr[0] = (r_keep[k] & 8u) ? ctx.fpr[0] : r_f0[k];",
        [f"    ctx.vfpu[{i}] = r_vfpu[k][{i}] = __VERIFIER_nondet_float();" for i in range(VFPU_REGISTERS) if vfpu],
        [f"    ctx.vfpu_ctrl[{i}] = r_vctrl[k][{i}] = __VERIFIER_nondet_uint();" for i in range(VFPU_CONTROL) if vfpu],
        fresh_arguments,
        [f"    ctx.gpr[{r}] = __VERIFIER_nondet_uint();" for r in TEMPORARIES],
        "    ctx.hi = __VERIFIER_nondet_uint();",
        "    ctx.lo = __VERIFIER_nondet_uint();",
        "    ctx.fcr31 = __VERIFIER_nondet_uint();",
        [f"    ctx.fpr[{f}] = __VERIFIER_nondet_float();" for f in range(1, 12)],
        [f"    ctx.fpr[{12 + j}] = o_ffresh[k][{j}] = __VERIFIER_nondet_float();" for j in range(8)],
        "}")


def _decomp_call(vfpu: bool, real_parameters: bool = False) -> list[str]:
    # A register counts only when both runs set it since the previous call (or, for the decompiled run, since entry):
    # the original's unset registers hold the oracle's fresh garbage, the decompiled run's hold what they held at its
    # previous call. Scratch in a register the other run does not pass is no difference. An argument call_guest passes
    # explicitly is always set (equiv_explicit_args), whatever its value: f(a); g(a) for the original's f(a); g(b).
    # A call of a function with real parameters (direct_call.hpp) passes all it reads: config/signatures.tsv, from the asm.
    # So does every call in the body of one: nothing there leaves an argument in a register for the callee to find.
    registers = []
    for n, r in enumerate(ARGUMENTS):
        registers.append(f"    const bool d_unset{n} = !(equiv_explicit_args & {1 << n}u) && (typed || (k == 0u ? callee.gpr[{r}] == d_entry[{n}]"
                         f" : callee.gpr[{r}] == d_last[{n}]));")
        registers.append(f"    assert((o_unset[k][{n}] || d_unset{n} || callee.gpr[{r}] == o_args[k][{n}])"
                         f' && "equiv: {NAMES[r]} at call");')
    floats = []
    for j in range(8):
        floats.append(f"    const bool d_funset{j} = !(equiv_explicit_fargs & {1 << j}u) && (typed || (k == 0u ?"
                      f" same_float(callee.fpr[{12 + j}], d_fentry[{j}]) : same_float(callee.fpr[{12 + j}], d_flast[{j}])));")
        floats.append(f"    assert((o_funset[k][{j}] || d_funset{j} || same_float(callee.fpr[{12 + j}], o_fargs[k][{j}]))"
                      f' && "equiv: f{12 + j} at call");')
    remember = [f"    d_last[{n}] = callee.gpr[{r}];" for n, r in enumerate(ARGUMENTS)]
    remember += [f"    d_flast[{j}] = callee.fpr[{12 + j}];" for j in range(8)]
    return _lines(
        "gt::GuestResult equiv_decomp_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &callee, std::uint32_t target) {",
        "    const unsigned k = kd++;",
        '    assert(k < ko && "equiv: the decompiled side makes more calls");',
        "    __VERIFIER_assume(k < ko);",
        '    assert(target == o_target[k] && "equiv: call target");',
        '    assert(callee.gpr[29] == o_sp[k] && "equiv: sp at call");',
        "    const bool typed = true;" if real_parameters else "    const bool typed = (equiv_explicit_args >> 31u) != 0u;",
        registers,
        floats,
        remember,
        '    assert(rt.mem.ram->raw_word(probe[k]) == o_probe[k] && "equiv: memory at call");',
        "    new_epoch(rt, callee.gpr[29]);",
        [f"    callee.vfpu[{i}] = r_vfpu[k][{i}];" for i in range(VFPU_REGISTERS) if vfpu],
        [f"    callee.vfpu_ctrl[{i}] = r_vctrl[k][{i}];" for i in range(VFPU_CONTROL) if vfpu],
        "    return {(r_keep[k] & 1u) ? callee.gpr[2] : r_v0[k], (r_keep[k] & 8u) ? callee.fpr[0] : r_f0[k],",
        "            (r_keep[k] & 2u) ? callee.gpr[3] : r_v1[k], (r_keep[k] & 4u) ? callee.gpr[5] : r_a1[k]};",
        "}")


def _exit_compares(kind: ReturnKind, vfpu: bool) -> list[str]:
    returns = {
        "Void": [],
        "Word": ['    assert(co.gpr[2] == cd.gpr[2] && "equiv: v0");'],
        "DoubleWord": ['    assert(co.gpr[2] == cd.gpr[2] && "equiv: v0");', '    assert(co.gpr[3] == cd.gpr[3] && "equiv: v1");'],
        "Float": ['    assert(same_float(co.fpr[0], cd.fpr[0]) && "equiv: f0");'],
    }[kind]
    return _lines(
        returns,
        [f'    assert(co.gpr[{r}] == cd.gpr[{r}] && "equiv: gpr {r}");' for r in CALLEE_SAVED],
        # $f20-$f31 are callee-saved too: a decompiled function that leaves one changed hands the caller a wrong float.
        [f'    assert(same_float(co.fpr[{f}], cd.fpr[{f}]) && "equiv: fpr {f}");' for f in CALLEE_SAVED_FLOATS],
        [f'    assert(same_float(co.vfpu[{i}], cd.vfpu[{i}]) && "equiv: vfpu {i}");' for i in range(VFPU_REGISTERS) if vfpu],
        [f'    assert(co.vfpu_ctrl[{i}] == cd.vfpu_ctrl[{i}] && "equiv: vfpu control {i}");' for i in range(VFPU_CONTROL)
         if vfpu],
        "    const std::uint32_t exit_probe = __VERIFIER_nondet_uint();",
        "    __VERIFIER_assume(equiv::index_of(exit_probe) - equiv::dead_lo >= equiv::dead_hi - equiv::dead_lo);",
        "    __VERIFIER_assume(equiv::index_of(exit_probe) < equiv::kRamSize);",
        '    assert(mo.raw_word(exit_probe) == md.raw_word(exit_probe) && "equiv: memory at exit");')


CHECK = re.compile(r'^(\s*)assert\((.*) && "(equiv: [^"]*)"\);(.*)$')
UNNUMBERED = ("equiv: call bound", "equiv: end reached")  # bounds and reachability, not equalities


def _number_checks(lines: list[str]) -> list[str]:
    """Each equality assertion becomes EQUIV_CHECK(id, ...): `--why` bisects over the ids (a counterexample trace over
    32 MiB arrays takes longer than the proof). The VFPU registers share one id, its control registers another."""
    ids: dict[str, int] = {}
    out = []
    for line in lines:
        match = CHECK.match(line)
        if not match or match.group(3) in UNNUMBERED:
            out.append(line)
            continue
        family = re.sub(r"^(equiv: (?:vfpu(?: control)?|fpr)) \d+$", r"\1", match.group(3))
        number = ids.setdefault(family, len(ids))
        out.append(f'{match.group(1)}EQUIV_CHECK({number}, {match.group(2)}, "{match.group(3)}");{match.group(4)}')
    return out


def _protect(original: Extracted) -> list[str]:
    """The original's spill area is off limits to its data accesses (see Ram::protect_lo in the runtime header)."""
    if not (original.spill_offsets and original.frame_size):
        return []
    low, high = original.spill_offsets[0], original.spill_offsets[-1] + 4
    return [f"    mo.protect_lo = equiv::index_of(entry_sp - {original.frame_size}u + {low}u);",
            f"    mo.protect_hi = equiv::index_of(entry_sp - {original.frame_size}u + {high}u);"]


def make_harness(original: Extracted, decomp_symbol: str, decomp_namespace: str, kind: ReturnKind,
                 start: int, end: int, sabotage: bool = False, model_vfpu: bool = True,
                 keep_masks: dict[int, int] | None = None) -> str:
    """C++ text of the oracle and `int main()`, to follow the decompiled source and `original.code`.

    `model_vfpu=False` when neither function touches the VFPU: both runs then hold the entry state and the same
    callee results there, so it cannot differ, and leaving it out spares the solver 144 floats per call."""
    if kind not in KINDS:
        raise ValueError(f"unknown return kind {kind!r}")
    name = f"{start:08X}"
    spills = original.spill_offsets
    entry = _lines(
        "    psprecomp::AllegrexContext c0;",
        "    c0.gpr[0] = 0u;",
        [f"    c0.gpr[{r}] = __VERIFIER_nondet_uint();" for r in range(1, 32)],
        "    c0.hi = __VERIFIER_nondet_uint();",
        "    c0.lo = __VERIFIER_nondet_uint();",
        "    c0.fcr31 = __VERIFIER_nondet_uint();",
        [f"    c0.fpr[{f}] = __VERIFIER_nondet_float();" for f in range(32)],
        [f"    c0.vfpu[{i}] = __VERIFIER_nondet_float();" for i in range(VFPU_REGISTERS) if model_vfpu],
        [f"    c0.vfpu_ctrl[{i}] = __VERIFIER_nondet_uint();" for i in range(VFPU_CONTROL) if model_vfpu],
        f"    c0.pc = {SENTINEL_PC}u;",
        [f"    d_entry[{n}] = c0.gpr[{r}];" for n, r in enumerate(ARGUMENTS)],
        [f"    d_fentry[{j}] = c0.fpr[{12 + j}];" for j in range(8)])

    text = _lines(
        f"// ---- tools.equiv harness for {name} (generated; spec 2026-12-03-formal-equivalence) ----",
        "#define EQUIV_SABOTAGE" if sabotage else "",
        "#include <bit>",
        "#include <cassert>",
        "#include <cstdint>",
        "#if defined(EQUIV_ONLY_LO) && defined(EQUIV_ONLY_HI)  // tools.equiv --why: only the checks in [LO, HI)",
        "#define EQUIV_CHECK(id, condition, message) if ((id) >= EQUIV_ONLY_LO && (id) < EQUIV_ONLY_HI) "
        "assert((condition) && message)",
        "#else",
        "#define EQUIV_CHECK(id, condition, message) assert((condition) && message)",
        "#endif",
        'extern "C" unsigned int __VERIFIER_nondet_uint();',
        'extern "C" float __VERIFIER_nondet_float();',
        "std::uint32_t *equiv::bases[equiv::kMaxCalls + 1u];",
        "std::uint32_t equiv::dead_lo, equiv::dead_hi;",
        "unsigned equiv_explicit_args = 0u, equiv_explicit_fargs = 0u;  // set by call_guest (guest_call.hpp)",
        "namespace {",
        "constexpr unsigned K = equiv::kMaxCalls;",
        "std::uint32_t probe[K];",
        "std::uint32_t o_target[K], o_sp[K], o_args[K][8], o_fresh[K][8];",
        "float o_fargs[K][8];",
        "bool o_unset[K][8], o_funset[K][8];",
        "float o_ffresh[K][8];",
        "std::uint32_t d_entry[8], d_last[8];  // the decompiled run's argument registers at entry and at its last call",
        "float d_fentry[8], d_flast[8];",
        "std::uint32_t o_probe[K];  // a word",
        "std::uint32_t r_v0[K], r_v1[K], r_a1[K];",
        "unsigned r_keep[K];  // bit n: the callee leaves v0, v1, a1, f0 (n = 0..3) as the caller had them",
        "float r_f0[K];",
        "std::uint32_t r_vctrl[K][16];" if model_vfpu else "",
        "float r_vfpu[K][128];" if model_vfpu else "",
        "unsigned ko = 0u, kd = 0u;",
        "// Float equality as the gate's: the bits. Floats are bit vectors in the model (--fp2bv), so the bits of a NaN are",
        "// determined and travel through copies; two NaNs are not equal unless their payloads are (docs/FINDINGS.md).",
        "bool same_float(float a, float b) {",
        "    return std::bit_cast<std::uint32_t>(a) == std::bit_cast<std::uint32_t>(b);",
        "}",
        "std::uint32_t raw32(const equiv::Ram &m, std::uint32_t a) { return m.raw_word(a); }",
        "void put32(equiv::Ram &m, std::uint32_t a, std::uint32_t v) { m.raw_word_write(a, v); }",
        _new_epoch(spills),
        "}  // namespace",
        _keep_allowed(keep_masks or {}),
        _orig_call(spills, model_vfpu),
        _decomp_call(model_vfpu, decomp_symbol.endswith("_entry")),
        "int main() {",
        "    // the entry RAM and one RAM per modelled call, uninitialised: symbolic. Rows of one object, not one array",
        "    // each: a read through bases[epoch] then indexes one array instead of choosing among up to 65 (the",
        "    // checker's memory and time, docs/FINDINGS.md)",
        "    std::uint32_t base_all[EQUIV_MAX_CALLS + 1][equiv::kRamWords];",
        [line for n in range(MAX_CALLS + 1) for line in (
            f"#if EQUIV_MAX_CALLS >= {n}", f"    equiv::bases[{n}] = base_all[{n}];", "#endif")],
        entry,
        "    const std::uint32_t entry_sp = c0.gpr[29];",
        "    const std::uint32_t entry_ra = c0.gpr[31];",
        "    __VERIFIER_assume((entry_sp & 15u) == 0u);  // GuestFrame's contract",
        "    equiv::valid(entry_sp - 4u);",
        "    equiv::dead_hi = equiv::index_of(entry_sp);",
        f"    __VERIFIER_assume(equiv::dead_hi >= {DEAD_STACK}u);",
        f"    equiv::dead_lo = equiv::dead_hi - {DEAD_STACK}u;",
        f"    __VERIFIER_assume(entry_ra - 0x{name}u >= {end - start}u);",
        [line for n in range(MAX_CALLS) for line in (
            f"#if EQUIV_MAX_CALLS > {n}", f"    probe[{n}] = __VERIFIER_nondet_uint();", "#endif")],
        "    static std::uint32_t ov[equiv::kRamWords], dv[equiv::kRamWords];",
        "    static std::uint16_t os[equiv::kRamWords], ds[equiv::kRamWords];",
        "    equiv::Ram mo{ov, os};",
        _protect(original),
        "    psprecomp::Runtime ro;",
        "    ro.mem.ram = &mo;",
        "    ro.mem.faults_are_preconditions = true;",
        "    psprecomp::AllegrexContext co = c0;",
        f"    original_{name}(ro, co);",
        "    equiv::Ram md{dv, ds};",
        "    md.checked = true;  // the original's preconditions are checked on the decompiled run",
        "    psprecomp::Runtime rd;",
        "    rd.mem.ram = &md;",
        "    psprecomp::AllegrexContext cd = c0;",
        "#ifdef EQUIV_SABOTAGE",
        "    cd.gpr[16] ^= 1u;",
        "#endif",
        f"    {decomp_namespace}::{decomp_symbol}(rd, cd);",
        f"    if (cd.pc != {SENTINEL_PC}u) {{  // tail_call: the callee runs on the decompiled context",
        "        const gt::GuestResult tail = equiv_decomp_call(rd, cd, cd.pc);",
        "        cd.gpr[2] = tail.v0;",
        "        cd.gpr[3] = tail.v1;",
        "        cd.gpr[5] = tail.a1;",
        "        cd.fpr[0] = tail.f0;",
        "    }",
        "#ifdef EQUIV_REACH",
        '    assert(0 && "equiv: end reached");',
        "#endif",
        '    assert(kd == ko && "equiv: same number of calls");',
        _exit_compares(kind, model_vfpu),
        "    return 0;",
        "}")
    return "\n".join(_number_checks(text)) + "\n"
