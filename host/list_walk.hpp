// The commands of a list of the PSP's graphics chip, in the order in which the chip reads them: jumps, calls and returns are followed.
// The same rules as the renderer that draws them (lcs-recomp, lcs/host/lcs_ge_exec.cpp).
#pragma once

#include "psprecomp/guest_memory.hpp"

#include <array>
#include <cstdint>

namespace gt {

enum class ListEnd {
    Finished,       // the command END
    TooLong,        // kLongestList commands without one: it jumps in circles
    OutsideMemory,  // the next command is not in the memory
};

struct ListWalk {
    ListEnd end = ListEnd::TooLong;
    std::uint32_t words = 0u;
    std::uint32_t without_base = 0u;  // jumps and calls before the list says its base: the chip keeps the one of the list before, and this walk takes 0
};

inline constexpr std::uint32_t kLongestList = 2'000'000u;  // the renderer's

template <class Visit>  // visit(address, word)
ListWalk walk_list(const psprecomp::GuestMemory &memory, std::uint32_t list, Visit visit) {
    ListWalk walk;
    std::array<std::uint32_t, 16> returns{};
    std::uint32_t depth = 0u, base = 0u, offset = 0u, next = list & 0x0FFFFFFFu;
    bool has_base = false;
    const auto target = [&](std::uint32_t low) {
        walk.without_base += has_base ? 0u : 1u;
        return (offset + (base | low)) & 0x0FFFFFFFu;
    };
    while (walk.words < kLongestList) {
        if (!memory.contains(next, 4u)) {
            walk.end = ListEnd::OutsideMemory;
            return walk;
        }
        const std::uint32_t word = memory.load32(next), value = word & 0x00FFFFFFu;
        visit(next, word);
        ++walk.words;
        next = (next + 4u) & 0x0FFFFFFFu;
        switch (word >> 24u) {
        case 0x08u: next = target(value); break;  // JUMP
        case 0x0Au:                                // CALL
            if (depth < returns.size()) returns[depth++] = next;
            next = target(value);
            break;
        case 0x0Bu:  // RET
            if (depth != 0u) next = returns[--depth];
            break;
        case 0x0Cu: walk.end = ListEnd::Finished; return walk;  // END
        case 0x10u:                                               // BASE
            base = (value & 0x000F0000u) << 8u;
            has_base = true;
            break;
        case 0x13u: offset = value << 8u; break;  // OFFSET
        default: break;
        }
    }
    return walk;
}

} // namespace gt
