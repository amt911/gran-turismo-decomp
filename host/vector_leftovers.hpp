// What a function of the original leaves in the vector registers and nobody reads (config/vector_leftovers.txt). A function that is written again without them
// does not leave it, so the gate does not ask for it: in those functions, in those registers, and nowhere else
// (docs/superpowers/specs/2027-01-01-vector-unit-design.md).
//
// That nobody reads it is not taken on trust. When such a function ends in the decompiled run, its registers get a mark, also where the gate runs the
// original of a function that ours calls; who reads one gives a result that is not the original's. Only a register that still has the mark at the end of the case is excused: one that was written again is compared as always.
#pragma once

#include <array>
#include <bitset>
#include <cstdint>
#include <span>
#include <string_view>
#include <unordered_map>

namespace gt {

struct VectorLeftover {
    std::bitset<128> registers;  // in the order of AllegrexContext::vfpu
    bool condition = false;      // what the last comparison found
};

// A number that no function computes: "not a number", of the kind that changes as soon as something is done with it. To move it leaves it as it is.
inline constexpr std::uint32_t kLeftoverMark = 0x7F95C0DEu;
inline constexpr std::uint32_t kConditionMark = 0xC0DE0000u;
inline constexpr std::size_t kConditionRegister = 3u;  // of AllegrexContext::vfpu_ctrl

// ADDRESS<TAB>REGISTERS[+condition]<TAB>evidence; REGISTERS: 32 hexadecimal digits, the register 0 in the lowest bit. Throws std::runtime_error naming the
// line when one is wrong.
[[nodiscard]] std::unordered_map<std::uint32_t, VectorLeftover> parse_vector_leftovers(std::string_view text);

void mark(const VectorLeftover &leftover, std::span<float, 128> registers, std::span<std::uint32_t, 16> control);

// Gives `decompiled` the original's value where it has the mark and the original has not, and says in how many registers.
unsigned excuse_marked(std::span<const std::uint32_t, 128> original, std::span<std::uint32_t, 128> decompiled);
unsigned excuse_marked_condition(std::span<const std::uint32_t, 16> original, std::span<std::uint32_t, 16> decompiled);

} // namespace gt
