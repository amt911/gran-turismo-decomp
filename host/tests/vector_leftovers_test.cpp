// What a function leaves in the vector registers and nobody reads (host/vector_leftovers.hpp).
#include "vector_leftovers.hpp"

#include <array>
#include <bit>
#include <cstdio>
#include <stdexcept>
#include <string>

namespace {
int failures = 0;
void check(bool ok, const char *what) {
    if (!ok) std::printf("FAIL: %s\n", what), ++failures;
}
std::string error_of(const std::string &text) {
    try {
        (void)gt::parse_vector_leftovers(text);
    } catch (const std::runtime_error &error) {
        return error.what();
    }
    return "";
}
} // namespace

int main() {
    const std::string low = "0000000000000000000000000000000F", ends = "80000000000000000000000000000001";
    const auto list = gt::parse_vector_leftovers("# a note\n\n08B4E648\t" + low + "\tnobody\n08B4E994\t" + ends + "+condition\tnobody\n");
    check(list.size() == 2u && list.at(0x08B4E648u).registers.count() == 4u && list.at(0x08B4E648u).registers[3] && !list.at(0x08B4E648u).condition, "four");
    check(list.at(0x08B4E994u).registers.count() == 2u && list.at(0x08B4E994u).registers[0] && list.at(0x08B4E994u).registers[127] && list.at(0x08B4E994u).condition,
          "the first, the last and the condition");
    check(error_of("#\n08B4E648\t" + low + "\n").find("line 2") != std::string::npos, "no evidence");
    check(!error_of("08B4E648\t" + low + "\t\n").empty(), "an empty evidence");
    check(!error_of("8B4E648\t" + low + "\tx\n").empty() && !error_of("08b4e648\t" + low + "\tx\n").empty(), "another way to write the address");
    check(!error_of("08B4E648\t0F\tx\n").empty() && !error_of("08B4E648\tG" + low.substr(1) + "\tx\n").empty() && !error_of("08B4E648\t" + low + "+all\tx\n").empty(), "the registers");
    check(!error_of("08B4E648\t" + low + "\tx\n08B4E648\t" + low + "\tx\n").empty(), "twice");
    check(!error_of("08B4E648\t" + std::string(32, '0') + "\tx\n").empty(), "a line that excuses nothing");

    std::array<float, 128> registers{};
    std::array<std::uint32_t, 16> control{};
    registers[4] = 1.0f;
    gt::mark(list.at(0x08B4E648u), registers, control);
    check(std::bit_cast<std::uint32_t>(registers[0]) == gt::kLeftoverMark && std::bit_cast<std::uint32_t>(registers[3]) == gt::kLeftoverMark, "marked");
    check(registers[4] == 1.0f && control[3] == 0u, "the others are left");
    gt::mark(list.at(0x08B4E994u), registers, control);
    check(control[gt::kConditionRegister] == gt::kConditionMark && control[2] == 0u, "the condition");

    // Who reads one gives something else.
    volatile float read = registers[0];
    const float moved = read, sum = read + 1.0f, product = read * 0.0f;
    check(std::bit_cast<std::uint32_t>(moved) == gt::kLeftoverMark, "to move it leaves it");
    check(std::bit_cast<std::uint32_t>(sum) != gt::kLeftoverMark && std::bit_cast<std::uint32_t>(product) != gt::kLeftoverMark, "to add or multiply it changes it");

    std::array<std::uint32_t, 128> original{}, ours{};
    original[0] = 5u, ours[0] = gt::kLeftoverMark;                     // left by the function: excused
    original[1] = 5u, ours[1] = 6u;                                    // written again with another value: a difference
    original[2] = 5u, ours[2] = std::bit_cast<std::uint32_t>(sum);     // computed from one that was left: a difference
    original[3] = gt::kLeftoverMark, ours[3] = gt::kLeftoverMark;      // the same in both: nothing to excuse
    check(gt::excuse_marked(original, ours) == 1u && ours[0] == 5u && ours[1] == 6u && ours[2] == std::bit_cast<std::uint32_t>(sum), "only the mark is excused");
    std::array<std::uint32_t, 16> first{}, second{};
    first[3] = 1u, second[3] = gt::kConditionMark, first[2] = 1u, second[2] = gt::kConditionMark;
    check(gt::excuse_marked_condition(first, second) == 1u && second[3] == 1u && second[2] == gt::kConditionMark, "only the condition's register");
    if (failures == 0) std::puts("vector_leftovers: all checks passed");
    return failures == 0 ? 0 : 1;
}
