// Functions that share the helpers of this file.
#include "gt/functions/0891.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

// 0x08918D88 (a1 = the destination, a2 = the source): the flags word at the destination's +0x9C is rebuilt — 0x4000 when the source's
// +0x10 float is positive, 0x2000 for +0xC, 0x1000 for +0x24, and 0x100 / 0x200 / 0x400 for the source word's 0x2000 / 0x4000 / 0x8000 —
// then +0x80 takes trunc(+0x1C * [0x08C8A884]) (eight times that when +0x1C is below one), and +0xB4 / +0xB8 / +0x94 take the source's
// +0x18 / +0x14 / +0x20 floats.
GT_FUNCTION(0x08918D88u, func_08918D88, Void, (Game &game, u32, u32 destination, u32 source)) {
    float kept_f0 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const auto truncated = [](float value) { return std::bit_cast<float>(static_cast<u32>(trunc_w_s(value))); };
    const auto set = [&](u32 bit) { put(game, destination + 0x9Cu, word(game, destination + 0x9Cu) | bit); };
    put(game, destination + 0x9Cu, 0u);
    kept_f1 = 0.0f;
    kept_f0 = float_at(game, source + 0x10u);
    if (kept_f1 < kept_f0) put(game, destination + 0x9Cu, 0x4000u);
    kept_f0 = float_at(game, source + 0xCu);
    if (kept_f1 < kept_f0) set(0x2000u);
    kept_f0 = float_at(game, source + 0x24u);
    if (kept_f1 < kept_f0) set(0x1000u);
    static constexpr u32 tests[3][2] = {{0x2000u, 0x100u}, {0x4000u, 0x200u}, {0x8000u, 0x400u}};
    for (const auto &test : tests) {
        if ((word(game, source) & test[0]) != 0u) set(test[1]);
    }
    kept_f3 = float_at(game, 0x08C8A884u);
    kept_f0 = hot::psp_mul(float_at(game, source + 0x1Cu), kept_f3);
    put_float(game, destination + 0x80u, truncated(kept_f0));
    kept_f0 = std::bit_cast<float>(0x3F800000u);
    kept_f2 = float_at(game, source + 0x1Cu);
    if (kept_f2 < kept_f0) {
        kept_f0 = hot::psp_mul(kept_f3, std::bit_cast<float>(0x41000000u));
        put_float(game, destination + 0x80u, truncated(kept_f0));
    }
    put_float(game, destination + 0xB4u, float_at(game, source + 0x18u));
    put_float(game, destination + 0xB8u, float_at(game, source + 0x14u));
    put_float(game, destination + 0x94u, float_at(game, source + 0x20u));
}

// 0x0895FE5C (a0 = the destination): the table at 0x08CDE508 fills the floats — its signed byte +0x1E0 (/100 -> +0x3A8), the difference of
// byte +0x1E1 and it (/100 -> +0x3AC), byte +0x1E2 (/100 -> +0x3B0), 1 / (0.2778 * (byte +0x167 or 50)) -> +0x3B4, bytes +0x161 / +0x162
// (/100 -> +0x3B8 / +0x3BC), and bytes +0x131 (pi/180 -> +0x3C8), +0x132 / +0x133 (0.01 -> +0x3C0 / +0x3C4).
GT_FUNCTION(0x0895FE5Cu, func_0895FE5C, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    float kept_f0 = 0.0f;
    float kept_f5 = 0.0f;
    float kept_f4 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    const u32 table = 0x08CDE508u;
    const auto as_float = [](u32 bits) { return static_cast<float>(static_cast<s32>(bits)); };
    kept_f2 = std::bit_cast<float>(0x42C80000u); // 100
    kept_f3 = std::bit_cast<float>(0x42480000u); // 50
    kept_f5 = std::bit_cast<float>(0x3C23D70Au); // 0.01
    kept_f0 = as_float(sext(u8_at(game, table + 0x1E0u), 8)) / kept_f2;
    put_float(game, self + 0x3A8u, kept_f0);
    const u32 first = sext(u8_at(game, table + 0x1E0u), 8);
    kept_f0 = as_float(u8_at(game, table + 0x1E1u) - first) / kept_f2;
    put_float(game, self + 0x3ACu, kept_f0);
    kept_f0 = as_float(u8_at(game, table + 0x1E2u)) / kept_f2;
    put_float(game, self + 0x3B0u, kept_f0);
    kept_f4 = kept_f2;
    if (u8_at(game, table + 0x167u) != 0u) kept_f3 = as_float(u8_at(game, table + 0x167u));
    kept_f1 = hot::psp_mul(kept_f3, std::bit_cast<float>(0x3E8E38E4u));
    kept_f0 = std::bit_cast<float>(0x3F800000u) / kept_f1;
    put_float(game, self + 0x3B4u, kept_f0);
    kept_f2 = std::bit_cast<float>(0x3C8EFA35u); // pi / 180
    kept_f0 = as_float(u8_at(game, table + 0x161u)) / kept_f4;
    put_float(game, self + 0x3B8u, kept_f0);
    kept_f0 = as_float(u8_at(game, table + 0x162u)) / kept_f4;
    put_float(game, self + 0x3BCu, kept_f0);
    answer = u8_at(game, table + 0x131u);
    kept_f0 = hot::psp_mul(as_float(answer), kept_f2);
    put_float(game, self + 0x3C8u, kept_f0);
    kept_f0 = hot::psp_mul(as_float(u8_at(game, table + 0x132u)), kept_f5);
    put_float(game, self + 0x3C0u, kept_f0);
    kept_f0 = hot::psp_mul(as_float(u8_at(game, table + 0x133u)), kept_f5);
    put_float(game, self + 0x3C4u, kept_f0);
}

} // namespace gt::game
