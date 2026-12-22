// Routines that never return to their caller (_exit, longjmp, a break, sceKernelExitGame). In a synthetic case the harness ends a
// run where it enters one of them, and the two runs are compared there: docs/superpowers/specs/2026-12-22-last-functions-design.md.
// Pure: no Runtime, unit-tested in host/tests/terminal_stop_test.cpp.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace gt {

struct TerminalRoutine {
    std::uint32_t address{};
    std::string name;
    unsigned arguments{};  // how many registers from a0 on it takes: the others hold what the call before it left there
};

// config/terminal_routines.txt: ADDRESS<TAB>name<TAB>arguments (0-8)<TAB>evidence, `#` comments. A bad line throws std::runtime_error that
// names it: half a list would compare less than it says.
std::vector<TerminalRoutine> parse_terminal_routines(std::string_view text);

struct TerminalInput {
    std::uint32_t address{};
    std::array<std::uint32_t, 32> gpr{};
};

// The first difference between the two runs' entries: the routine, its arguments (a0-a3, t0-t3, the first `arguments` of them) and sp.
// Not s0-s7 and fp: a decompiled body keeps its values in C++ variables, not there, and nothing reads the caller's once the routine does not
// return. Nor v0/v1 and the other temporaries (no routine reads them at entry), nor ra (a decompiled body's calls carry the harness's own).
std::optional<std::string> terminal_difference(const TerminalInput &original, const TerminalInput &decompiled, unsigned arguments);

} // namespace gt
