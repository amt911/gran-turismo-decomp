// The unwinder's input at a throw (spec 2026-12-21-synth-exceptions-design.md, stage 2).
#include "unwind_input.hpp"

#include <array>
#include <cstdio>
#include <map>

namespace {
int failures = 0;
void check(bool ok, const char *what) {
    if (!ok) {
        std::printf("FAIL: %s\n", what);
        ++failures;
    }
}
constexpr std::uint32_t kSentinel = 0x0BADC0D8u;  // call_guest's return address
constexpr std::uint32_t kCase = 0x08800000u;      // the case's sentinel: no FDE

// __cxa_throw: frame 0x10, s0 at +0, ra at +4; a throw helper: frame 0x10, ra at +0 (runtime addresses).
const char *kRows =
    "0x08B62498\t116\t16\t0\t16:0,31:4\n"
    "0x08B5A960\t52\t16\t0\t31:0\n"
    "0x08C00000\t64\t32\t1\t31:28\n";

struct Stack {
    std::map<std::uint32_t, std::uint32_t> words;
    gt::UnwindRegisters regs{};
    Stack() {
        regs.gpr[29] = 0x09000000u;
        regs.gpr[31] = 0x08B624FCu;
        words[0x09000000u] = 0x11u;       // __cxa_throw's saved s0
        words[0x09000004u] = 0x08B5A994u; // its saved ra: just past the helper (the next function starts there)
        words[0x09000010u] = kCase;       // the helper's saved ra
    }
    gt::UnwindInput capture(const gt::EhTable &table) const {
        return gt::capture_unwind_input(table, regs, [this](std::uint32_t address) {
            const auto it = words.find(address);
            return it != words.end() ? it->second : 0u;
        });
    }
};
using Verdict = gt::UnwindVerdict::Kind;
}  // namespace

int main() {
    const gt::EhTable table = gt::EhTable::parse(kRows);
    check(table.size() == 3u, "three rows parsed");
    check(table.find(0x08B5A960u) != nullptr && table.find(0x08B5A993u) != nullptr && table.find(0x08B5A994u) == nullptr,
          "a row covers [start, start + size)");

    const Stack original;
    const gt::UnwindInput a = original.capture(table);
    check(a.frames.size() == 2u, "the walk follows the saved ra up to the case's entry frame");
    check(a.frames[1].cfa == 0x09000020u, "the CFA of each frame is its sp plus the FDE's frame size");

    check(a.end_pc == kCase, "the walk records where it stopped");
    check(gt::unwind_can_leave(a, kCase), "a walk that reaches the case's entry frame can leave the function under test");
    {
        Stack inside;
        inside.words[0x09000010u] = 0x08D00010u;
        check(!gt::unwind_can_leave(inside.capture(table), kCase), "one that ends inside a function with no unwind info cannot");
    }
    const auto verdict = [&](const Stack &decompiled) { return gt::judge_unwind(a, decompiled.capture(table), kSentinel, kCase); };
    check(verdict(original).kind == Verdict::Equal, "equal slots match");
    {
        Stack d;
        d.words[0x09000000u] = 0x12u;
        const auto v = verdict(d);
        check(v.kind == Verdict::Mismatch && v.text.find("s0") != std::string::npos, "one differing saved word is a mismatch, named");
    }
    {
        Stack d;
        d.words[0x09000004u] = 0x08B5A990u;
        check(verdict(d).kind == Verdict::Mismatch, "a wrong ra in the throw's frame is a mismatch");
    }
    {
        Stack d;
        d.words[0x09000004u] = kSentinel;
        check(verdict(d).kind == Verdict::Mismatch, "a throw made with call_guest (sentinel ra in __cxa_throw's frame) is a mismatch");
    }
    {
        Stack d;
        d.words[0x09000010u] = kSentinel;
        d.words[0x09000000u] = 0x12u;
        check(verdict(d).kind == Verdict::NotComparable,
              "a sentinel ra in a frame above the throw: the throw crossed a call_guest (known limit), not comparable");
    }
    {
        Stack d;
        d.regs.gpr[17] = 5u;
        check(verdict(d).kind == Verdict::Mismatch, "a callee-saved register at the throw is compared");
    }
    {
        Stack d;
        d.regs.gpr[29] -= 0x10u;
        check(verdict(d).kind == Verdict::Mismatch, "a different sp is a mismatch");
    }
    {
        Stack d;
        d.regs.gpr[2] = 99u;
        d.regs.gpr[8] = 99u;
        check(verdict(d).kind == Verdict::Equal, "registers the unwinder does not take are not compared");
    }
    {
        Stack d;
        d.words[0x09000004u] = 0x08C00010u;  // a frame whose size is only known at run time
        check(gt::judge_unwind(d.capture(table), d.capture(table), kSentinel, kCase).kind == Verdict::NotComparable,
              "a variable frame on the chain is not comparable");
    }
    {
        // The original's own stack ends inside a function with no unwind info: no handler can be reached and the registers are
        // never read (the program terminates). Not comparable, as it was before the stop existed.
        Stack inside;
        inside.words[0x09000010u] = 0x08D00010u;
        Stack other = inside;
        other.regs.gpr[18] = 7u;
        check(gt::judge_unwind(inside.capture(table), other.capture(table), kSentinel, kCase).kind == Verdict::NotComparable,
              "a throw that cannot leave the function under test is not comparable");
    }
    if (failures == 0) std::puts("unwind_input: all tests passed");
    return failures == 0 ? 0 : 1;
}
