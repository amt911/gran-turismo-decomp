#include "terminal_stop.hpp"

#include <charconv>
#include <cstdio>
#include <stdexcept>

namespace gt {
namespace {

[[noreturn]] void bad_line(std::size_t number, const char *why) {
    throw std::runtime_error("terminal routines, line " + std::to_string(number) + ": " + why);
}

bool parse_address(std::string_view text, std::uint32_t &value) {
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value, 16);
    return text.size() == 8u && error == std::errc{} && end == text.data() + text.size();
}

std::string hex(std::uint32_t value) {
    char text[16];
    std::snprintf(text, sizeof text, "0x%08X", value);
    return text;
}

constexpr struct {
    unsigned reg;
    const char *name;
} kCompared[] = {{4u, "a0"},  {5u, "a1"},  {6u, "a2"},  {7u, "a3"},  {8u, "t0"},  {9u, "t1"},  {10u, "t2"}, {11u, "t3"}, {29u, "sp"},
                 {16u, "s0"}, {17u, "s1"}, {18u, "s2"}, {19u, "s3"}, {20u, "s4"}, {21u, "s5"}, {22u, "s6"}, {23u, "s7"}, {30u, "fp"}};

} // namespace

std::vector<TerminalRoutine> parse_terminal_routines(std::string_view text) {
    std::vector<TerminalRoutine> routines;
    for (std::size_t number = 1u; !text.empty(); ++number) {
        const std::size_t end = text.find('\n');
        std::string_view line = text.substr(0u, end);
        text = end == std::string_view::npos ? std::string_view{} : text.substr(end + 1u);
        if (line.empty() || line.front() == '#') continue;

        std::vector<std::string_view> fields;
        for (std::size_t tab; (tab = line.find('\t')) != std::string_view::npos; line = line.substr(tab + 1u)) fields.push_back(line.substr(0u, tab));
        fields.push_back(line);
        if (fields.size() != 4u) bad_line(number, "not ADDRESS<TAB>name<TAB>arguments<TAB>evidence");

        TerminalRoutine routine;
        if (!parse_address(fields[0], routine.address)) bad_line(number, "the address is not eight hexadecimal digits");
        if (fields[1].empty() || fields[3].empty()) bad_line(number, "a routine needs its name and its evidence");
        if (fields[2].size() != 1u || fields[2][0] < '0' || fields[2][0] > '8') bad_line(number, "the number of arguments is not 0 to 8");
        routine.arguments = static_cast<unsigned>(fields[2][0] - '0');
        for (const TerminalRoutine &other : routines)
            if (other.address == routine.address) bad_line(number, "the address is on the list already");
        routine.name = fields[1];
        routines.push_back(std::move(routine));
    }
    return routines;
}

std::optional<std::string> terminal_difference(const TerminalInput &original, const TerminalInput &decompiled, unsigned arguments) {
    if (original.address != decompiled.address)
        return "terminal routine: original " + hex(original.address) + ", decompiled " + hex(decompiled.address);
    for (const auto &[reg, name] : kCompared) {
        if (reg >= 4u && reg < 12u && reg - 4u >= arguments) continue;
        if (original.gpr[reg] != decompiled.gpr[reg])
            return std::string("at terminal routine ") + hex(original.address) + ", " + name + ": original " + hex(original.gpr[reg]) +
                   ", decompiled " + hex(decompiled.gpr[reg]);
    }
    return std::nullopt;
}

} // namespace gt
