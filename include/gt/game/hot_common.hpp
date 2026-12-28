// Helpers the hot-function batches (src/game/unsorted/hot_*.cpp) share: guest word access and the PSP's float
// multiply, plus the addresses of the graphics library's state (.bss) that the display-list writers touch.
#pragma once

#include "gt/globals/08D6C.hpp"
#include "gt/globals/08D6D.hpp"
#include "gt/game_memory.hpp"
#include "guest_call.hpp"
#include "psprecomp/runtime.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#ifdef GT_HOT_COVERAGE
#include <cstdio>
#include <initializer_list>
#include <map>
#include <string>
#endif

namespace gt::game::hot {

// The graphics library's state block: flag word +0x6C, display-list write pointer +0x5C.
inline constexpr std::uint32_t kGuState = &g_08D6CE00;

// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address, which one that never writes v0
// (an empty virtual, `jr ra; nop`) returns — the caller then sees its target, not the v0 it had (synthetic cases with
// live objects, 2026-10-26).
// Afterwards v0 / v1 / f0 are the callee's, as after the `jalr`: leaving v0 = the target made a caller that returns its
// v0 untouched answer the target's address (func_08AB9EF0, func_08ABC844, 2026-10-27).
inline std::uint32_t call_indirect(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target,
                                   std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
inline GuestResult call_indirect(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target,
                                 std::initializer_list<std::uint32_t> arguments, std::initializer_list<float> floats) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
inline constexpr std::uint32_t kGuFlags = kGuState + 0x6Cu;
inline constexpr std::uint32_t kGuListPointer = kGuState + 0x5Cu;
// Command blocks the library's helpers take in a0.
inline constexpr std::uint32_t kGuCommandBlock = &g_08D6D0E0;
inline constexpr std::uint32_t kGuBlock2 = &g_08D6DE70;

inline std::uint32_t word(psprecomp::Runtime &rt, std::uint32_t address) { return gt::detail::by_address(rt).load32(address); }
inline void put(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { gt::detail::by_address(rt).store32(address, value); }
inline float float_at(psprecomp::Runtime &rt, std::uint32_t address) { return std::bit_cast<float>(gt::detail::by_address(rt).load32(address)); }
inline void put_float(psprecomp::Runtime &rt, std::uint32_t address, float value) {
    gt::detail::by_address(rt).store32(address, std::bit_cast<std::uint32_t>(value));
}

// The FPU's multiply: inf * 0 is the PSP's default NaN (0x7FC00000), not the host's (0xFFC00000).
inline float psp_mul(float a, float b) {
    if ((std::isinf(a) && b == 0.0f) || (std::isinf(b) && a == 0.0f)) return std::bit_cast<float>(0x7FC00000u);
    return a * b;
}

// Branch coverage of the decompiled code for the gate's compared cases: define GT_HOT_COVERAGE in a source file and every
// GT_COVER("tag") counts there; the counts print to stderr at exit ("[cover] tag n"). A no-op otherwise.
#ifdef GT_HOT_COVERAGE
inline void cover(const char *tag) {
    static std::map<std::string, unsigned long> counts;
    ++counts[tag];
    static struct Printer {
        std::map<std::string, unsigned long> *map;
        ~Printer() { for (const auto &[k, v] : *map) std::fprintf(stderr, "[cover] %s %lu\n", k.c_str(), v); }
    } printer{&counts};
}
#define GT_COVER(tag) ::gt::game::hot::cover(tag)
#else
#define GT_COVER(tag) ((void)0)
#endif

} // namespace gt::game::hot
