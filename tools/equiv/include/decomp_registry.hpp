// Verification replacement for host/decomp_registry.hpp: the registration macros expand to nothing (the harness
// calls the function under proof directly); tail_call as in the real header.
#pragma once
#include "psprecomp/runtime.hpp"
#include <cstdint>
#include <initializer_list>

namespace gt {
enum class ReturnKind { Void, Word, DoubleWord, Float };

inline void tail_call(psprecomp::AllegrexContext &ctx, std::uint32_t address,
                      std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    equiv::argument_count = reg - 4u;
    equiv::float_argument_count = 0u;
    ctx.pc = address;  // the harness makes the call when the function returns
}
}  // namespace gt

#define GT_DECOMP(address, fn, returns) static_assert(true, "")
#define GT_DECOMP_NESTED(address, fn, returns) static_assert(true, "")
