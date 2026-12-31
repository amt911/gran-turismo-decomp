// Functions whose decompiled version differs from the original in one way that is known and written down (config/known_differences.txt; approved one by
// one, docs/superpowers/specs/2026-12-31-last-22-design.md). Only that difference is excused, in those functions: any other one still fails.
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>
#include <unordered_map>

namespace gt {

enum class KnownDifference {
    NanBits,         // both results are "not a number", with other bits: which of two a sum keeps is the compiler's choice
    UnwrittenStack,  // the original copies words of the stack that nobody wrote: what they hold is what earlier calls left there
};

// ADDRESS<TAB>nan-bits|unwritten-stack<TAB>evidence. Throws std::runtime_error naming the line when one is wrong.
[[nodiscard]] std::unordered_map<std::uint32_t, KnownDifference> parse_known_differences(std::string_view text);

// What the stack below a call of such a function is filled with before the call, so that a word nobody wrote says so.
inline constexpr std::array<std::uint8_t, 4> kUnwritten{0xB1u, 0xC3u, 0xA7u, 0xD5u};

// Gives `decompiled` the original's bytes where the two differ in the known way, and says in how many words. Both start at an address that is a multiple of 4.
unsigned excuse(KnownDifference known, std::span<const std::uint8_t> original, std::span<std::uint8_t> decompiled);

} // namespace gt
