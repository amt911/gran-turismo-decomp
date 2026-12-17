"""The fuzz copies of a tools.equiv harness and of its runtime.hpp (spec docs/superpowers/specs/2026-12-14-equiv-fuzz-design.md).

ESBMC's harness text and headers feed the proof digests, so they are never edited: the fuzz build transforms copies.
Every replacement is anchored and must match exactly once; a miss means the harness generator changed and the fuzz
build would test something else, so it raises FormatChanged (the function is then UNKNOWN).

What changes, and why it keeps the proof's model:
- the symbolic RAM bases (`base_all`, `equiv::bases[n]`) go: a read of an unwritten word draws a value once per
  (epoch, word) and both runs read it (equiv_fuzz_base in the C++ runtime), the shared fresh RAM the proof models;
- the one-symbolic-address memory checks (at each call and at the exit) become compares of every word either run
  wrote, with the proof's exclusions (dead stack, the original's spill slots): a word neither run wrote is the same
  lazy base on both sides;
- the entry sp comes from a valid stack range (a random word is almost never a RAM address that is 16-aligned);
- phase 2 is marked before the decompiled run, so a hang there is a difference and not a rejected input;
- main becomes equiv_harness_main, run once per input by the libFuzzer entry;
- equiv_fuzz_reset_harness() zeroes the harness's state between inputs (one process runs millions of them).
"""
from __future__ import annotations

import re


class FormatChanged(Exception):
    """An anchor of the harness or runtime text did not match exactly once."""


def _replace_once(text: str, old: str, new: str, name: str) -> str:
    if text.count(old) != 1:
        raise FormatChanged(f"fuzz: harness format changed ({name})")
    return text.replace(old, new)


def _sub_once(text: str, pattern: str, new: str, name: str) -> str:
    result, count = re.subn(pattern, new, text, flags=re.MULTILINE)
    if count != 1:
        raise FormatChanged(f"fuzz: harness format changed ({name})")
    return result


def _sub_all(text: str, pattern: str, new: str, name: str) -> str:
    result, count = re.subn(pattern, new, text, flags=re.MULTILINE)
    if count == 0:
        raise FormatChanged(f"fuzz: harness format changed ({name})")
    return result


SPILL = re.compile(r"const std::uint32_t keep\d+ = raw32\(m, sp \+ (\d+)u\);")


def spill_offsets(text: str) -> list[int]:
    """The original's callee-saved spill slots, as sp offsets at a call (new_epoch keeps them across the call)."""
    return [int(offset) for offset in SPILL.findall(text)]


RESET = """
void equiv_fuzz_reset_harness() {
    ko = 0u;
    kd = 0u;
    equiv_explicit_args = 0u;
    equiv_explicit_fargs = 0u;
    std::memset(d_last, 0, sizeof d_last);
    std::memset(d_flast, 0, sizeof d_flast);
}
"""


def transform_harness(text: str) -> str:
    """The harness for the native fuzz build (anchors: tools.equiv.harness's output)."""
    offsets = spill_offsets(text)
    text = _sub_once(text, r"^    std::uint32_t base_all\[EQUIV_MAX_CALLS \+ 1\]\[equiv::kRamWords\];\n", "",
                     "symbolic RAM bases")
    text = _sub_all(text, r"^    equiv::bases\[\d+\] = base_all\[\d+\];\n", "", "symbolic base rows")
    text = _sub_all(text, r"^    __VERIFIER_assume\(equiv::index_of\(probe\[k\]\).*\n", "", "call probe preconditions")
    text = _replace_once(text, "    o_probe[k] = rt.mem.ram->raw_word(probe[k]);",
                         "    equiv_fuzz_snapshot(k, *rt.mem.ram, ctx.gpr[29]);", "original memory at call")
    text = _sub_once(text, r'^    EQUIV_CHECK\(\d+, rt\.mem\.ram->raw_word\(probe\[k\]\) == o_probe\[k\], '
                           r'"equiv: memory at call"\);$',
                     "    equiv_fuzz_compare(k, *rt.mem.ram, callee.gpr[29]);", "decompiled memory at call")
    text = _sub_once(text, r"^    const std::uint32_t exit_probe = __VERIFIER_nondet_uint\(\);\n", "", "exit probe")
    text = _sub_all(text, r"^    __VERIFIER_assume\(equiv::index_of\(exit_probe\).*\n", "", "exit probe preconditions")
    text = _sub_once(text, r'^    EQUIV_CHECK\(\d+, mo\.raw_word\(exit_probe\) == md\.raw_word\(exit_probe\), '
                           r'"equiv: memory at exit"\);$',
                     "    equiv_fuzz_compare_exit(mo, md);", "exit memory check")
    text = _replace_once(text, "    c0.gpr[29] = __VERIFIER_nondet_uint();", "    c0.gpr[29] = equiv_fuzz_sp();",
                         "entry sp")
    text = _replace_once(text, "    psprecomp::AllegrexContext cd = c0;",
                         "    equiv_fuzz_phase(2);\n    psprecomp::AllegrexContext cd = c0;", "decompiled run start")
    text = _replace_once(text, "int main() {", "int equiv_harness_main() {", "harness main")
    table = ", ".join(f"{offset}u" for offset in offsets) or "0u"
    return (text + f"\nconst std::uint32_t equiv_fuzz_spill[] = {{{table}}};\n"
            f"const unsigned equiv_fuzz_nspill = {len(offsets)}u;\n" + RESET)


RUNTIME_DECLARATIONS = """// tools.equiv.fuzz: the lazy RAM bases and the dirty-word log of the native fuzz build (equiv_fuzz_main.cpp).
std::uint32_t equiv_fuzz_base(unsigned epoch, std::uint32_t w);
void equiv_fuzz_touch(const std::uint16_t *stamp, std::uint32_t w);
[[noreturn]] void equiv_fuzz_outside(std::uint32_t address);
"""
WORD_OF = "    static std::uint32_t word_of(std::uint32_t a) { return index_of(a) >> 2; }\n"
STAMP_STORE = "        stamp[w] = static_cast<std::uint16_t>(epoch + 1u);\n"


def transform_runtime(text: str) -> str:
    """tools/equiv/include/psprecomp/runtime.hpp for the native fuzz build."""
    if text.count("bases[epoch][w]") != 2:
        raise FormatChanged("fuzz: harness format changed (lazy base read)")
    text = text.replace("bases[epoch][w]", "equiv_fuzz_base(epoch, w)")
    text = _replace_once(text, STAMP_STORE, STAMP_STORE + "        equiv_fuzz_touch(stamp, w);\n", "dirty word log")
    # The harness's own raw accesses carry no precondition (ESBMC reads past its array); natively they would leave it.
    text = _replace_once(text, WORD_OF, "    static std::uint32_t word_of(std::uint32_t a) {\n"
                         "        if (index_of(a) >= kRamSize) equiv_fuzz_outside(a);\n"
                         "        return index_of(a) >> 2;\n    }\n", "raw word index")
    first = text.find("namespace equiv {")
    if first < 0:
        raise FormatChanged("fuzz: harness format changed (runtime namespace)")
    return text[:first] + RUNTIME_DECLARATIONS + text[first:]


SC_SET = re.compile(r"^\s*gpr_(\d+) = \(1u\);$")
LOOKAHEAD = 6


def infeasible_branch_lines(code: str) -> set[int]:
    """1-based lines of `if` statements no input can take both ways: the retry of an ll/sc loop.

    The recompiler writes `sc` as `gpr_N = (1u);` (the store always succeeds) followed by the `beqz` back to the `ll`,
    either through `branch_taken = gpr_N == 0u` (the delay slot may then overwrite gpr_N) or as `if (gpr_N == 0u)`."""
    lines = code.splitlines()
    found: set[int] = set()
    for index, line in enumerate(lines):
        match = SC_SET.match(line)
        if not match:
            continue
        register = match.group(1)
        captured = False
        for offset in range(1, LOOKAHEAD + 1):
            if index + offset >= len(lines):
                break
            follow = lines[index + offset].strip()
            if follow == f"{{ const bool branch_taken = gpr_{register} == 0u;":
                captured = True
            elif captured and follow == "if (branch_taken) {":
                found.add(index + offset + 1)
                break
            elif not captured and follow == f"if (gpr_{register} == 0u) {{":
                found.add(index + offset + 1)
                break
            elif follow.startswith(f"gpr_{register} = ") and not captured:
                break
            elif follow.startswith(("L_", "goto ")) or follow.endswith(":"):
                break
    return found
