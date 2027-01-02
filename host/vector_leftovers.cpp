#include "vector_leftovers.hpp"

#include <algorithm>
#include <bit>
#include <stdexcept>
#include <string>

namespace gt {
namespace {

constexpr std::string_view kDigits = "0123456789ABCDEF", kCondition = "+condition";

bool hexadecimal(std::string_view text, std::size_t digits) { return text.size() == digits && text.find_first_not_of(kDigits) == std::string_view::npos; }

unsigned excuse_one(std::uint32_t original, std::uint32_t &decompiled, std::uint32_t mark) {
    if (decompiled != mark || original == mark) return 0u;
    decompiled = original;
    return 1u;
}

} // namespace

std::unordered_map<std::uint32_t, VectorLeftover> parse_vector_leftovers(std::string_view text) {
    std::unordered_map<std::uint32_t, VectorLeftover> list;
    for (unsigned number = 1u; !text.empty(); ++number) {
        const std::size_t end = std::min(text.find('\n'), text.size());
        const std::string_view line = text.substr(0u, end);
        text.remove_prefix(std::min(end + 1u, text.size()));
        if (line.empty() || line.front() == '#') continue;
        const auto bad = [&](const char *why) { throw std::runtime_error("vector leftovers, line " + std::to_string(number) + ": " + why); };
        const std::size_t first = line.find('\t'), second = first == std::string_view::npos ? first : line.find('\t', first + 1u);
        if (second == std::string_view::npos || second + 1u == line.size()) bad("ADDRESS, REGISTERS and EVIDENCE are needed");
        const std::string_view address = line.substr(0u, first);
        std::string_view registers = line.substr(first + 1u, second - first - 1u);
        if (!hexadecimal(address, 8u)) bad("the address has eight hexadecimal digits");
        VectorLeftover leftover;
        if (registers.ends_with(kCondition)) leftover.condition = true, registers.remove_suffix(kCondition.size());
        if (!hexadecimal(registers, 32u)) bad("the registers are 32 hexadecimal digits, and +condition or nothing");
        for (std::size_t bit = 0u; bit < 128u; ++bit)
            leftover.registers[bit] = (kDigits.find(registers[31u - bit / 4u]) >> (bit % 4u) & 1u) != 0u;
        if (leftover.registers.none() && !leftover.condition) bad("it says nothing");
        if (!list.emplace(static_cast<std::uint32_t>(std::stoul(std::string(address), nullptr, 16)), leftover).second) bad("the address is there already");
    }
    return list;
}

void mark(const VectorLeftover &leftover, std::span<float, 128> registers, std::span<std::uint32_t, 16> control) {
    for (std::size_t i = 0u; i < registers.size(); ++i)
        if (leftover.registers[i]) registers[i] = std::bit_cast<float>(kLeftoverMark);
    if (leftover.condition) control[kConditionRegister] = kConditionMark;
}

unsigned excuse_marked(std::span<const std::uint32_t, 128> original, std::span<std::uint32_t, 128> decompiled) {
    unsigned excused = 0u;
    for (std::size_t i = 0u; i < original.size(); ++i) excused += excuse_one(original[i], decompiled[i], kLeftoverMark);
    return excused;
}

unsigned excuse_marked_condition(std::span<const std::uint32_t, 16> original, std::span<std::uint32_t, 16> decompiled) {
    return excuse_one(original[kConditionRegister], decompiled[kConditionRegister], kConditionMark);
}

} // namespace gt
