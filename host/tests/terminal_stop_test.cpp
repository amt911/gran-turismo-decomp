// The stop at a routine that never returns (spec 2026-12-22-last-functions-design.md): its list and the comparison.
#include "terminal_stop.hpp"

#include <cstdio>
#include <stdexcept>
#include <string>
#include <tuple>

namespace {
int failures = 0;
void check(bool ok, const std::string &what) {
    if (!ok) {
        std::printf("FAIL: %s\n", what.c_str());
        ++failures;
    }
}

// The text of the error a bad list gives, or "" when it was accepted.
std::string error_of(const char *text) {
    try {
        (void)gt::parse_terminal_routines(text);
    } catch (const std::runtime_error &error) {
        return error.what();
    }
    return "";
}
bool has(const std::string &text, const char *part) { return text.find(part) != std::string::npos; }

gt::TerminalInput input() {
    gt::TerminalInput in;
    in.address = 0x08B77654u;
    for (unsigned r = 0u; r < 32u; ++r) in.gpr[r] = 0x100u + r;
    return in;
}
} // namespace

int main() {
    {
        const auto list = gt::parse_terminal_routines("# address<TAB>name<TAB>arguments<TAB>evidence\n\n"
                                                      "08B77654\t_exit\t8\tcalls sceKernelExitDeleteThread and never returns\n"
                                                      "08C7A8B8\tsceKernelExitGame\t0\tits NID\n");
        check(list.size() == 2u, "comments and blank lines are skipped");
        check(list.size() == 2u && list[0].address == 0x08B77654u && list[0].name == "_exit" && list[0].arguments == 8u, "first line");
        check(list.size() == 2u && list[1].address == 0x08C7A8B8u && list[1].name == "sceKernelExitGame" && list[1].arguments == 0u, "second line");
        check(gt::parse_terminal_routines("").empty(), "an empty list is a list");
    }
    // Half a list would silently compare less: every bad line is an error that names it.
    check(has(error_of("#\n08B77654\t_exit\n"), "line 2"), "a missing field names its line");
    check(has(error_of("8B77654\t_exit\t1\tx\n"), "line 1"), "an address of seven digits is refused");
    check(has(error_of("08B7765G\t_exit\t1\tx\n"), "line 1"), "an address that is not hexadecimal is refused");
    check(has(error_of("08B77654\t_exit\t1\t\n"), "line 1"), "no evidence is refused");
    check(has(error_of("08B77654\t_exit\t1\tx\n08B77654\tagain\t1\tx\n"), "line 2"), "a repeated address is refused");

    check(has(error_of("08B77654\t_exit\t9\tx\n"), "line 1"), "more arguments than registers is refused");
    check(has(error_of("08B77654\t_exit\tx\tx\n"), "line 1"), "a number of arguments that is no number is refused");

    check(!gt::terminal_difference(input(), input(), 8u), "equal inputs");
    // sceKernelExitGame takes nothing: what a0 holds there is left over from the call before it.
    for (const auto &[arguments, reg, seen] : {std::tuple{0u, 4u, false}, {1u, 4u, true}, {1u, 5u, false}, {5u, 8u, true}, {5u, 9u, false}, {0u, 16u, false}, {8u, 23u, false}, {8u, 30u, false}, {0u, 29u, true}}) {
        auto other = input();
        other.gpr[reg] ^= 1u;
        check(gt::terminal_difference(input(), other, arguments).has_value() == seen, "register " + std::to_string(reg) + " of " + std::to_string(arguments) + " arguments");
    }
    {
        auto other = input();
        other.address = 0x08B7B34Cu;
        const auto difference = gt::terminal_difference(input(), other, 8u);
        check(difference && has(*difference, "08B77654") && has(*difference, "08B7B34C"), "another routine names both");
    }
    const struct { unsigned reg; const char *name; } compared[] = {{4u, "a0"}, {7u, "a3"}, {8u, "t0"}, {11u, "t3"}, {16u, "s0"}, {23u, "s7"}, {29u, "sp"}, {30u, "fp"}};
    for (const auto &c : compared) {
        auto other = input();
        other.gpr[c.reg] ^= 1u;
        const auto difference = gt::terminal_difference(input(), other, 8u);
        check(difference && has(*difference, c.name), std::string(c.name) + " is compared and named");
    }
    for (const unsigned reg : {0u, 1u, 2u, 3u, 12u, 15u, 24u, 25u, 26u, 28u, 31u}) {  // ra is the harness's own in a decompiled body
        auto other = input();
        other.gpr[reg] ^= 1u;
        check(!gt::terminal_difference(input(), other, 8u), "register " + std::to_string(reg) + " is not compared");
    }
    if (failures == 0) std::printf("ok\n");
    return failures == 0 ? 0 : 1;
}
