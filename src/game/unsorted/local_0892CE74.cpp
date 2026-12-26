// Functions that share the helpers of this file.
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 signed_percent(u32 product) {
    return static_cast<u32>(signed_of(static_cast<u32>((static_cast<s64>(signed_of(product)) * signed_of(0x51EB851Fu)) >> 32)) >> 5) -
           static_cast<u32>(signed_of(product) >> 31);
}

u32 signed_permille(u32 product) {
    return static_cast<u32>(signed_of(static_cast<u32>((static_cast<s64>(signed_of(product)) * signed_of(0x10624DD3u)) >> 32)) >> 6) -
           static_cast<u32>(signed_of(product) >> 31);
}

void scale_limits(Runtime &rt, u32 out, u32 buffer, u32 first) {
    put16(rt, out + 0x10Au, signed_percent(u16_at(rt, out + 0x10Au) * u16_at(rt, buffer + first)));
    put16(rt, out + 0x10Cu, signed_percent(u16_at(rt, out + 0x10Cu) * u16_at(rt, buffer + first + 2u)));
}

void scale_handling(Runtime &rt, u32 out, u32 buffer) {
    put16(rt, out + 0xBAu, (static_cast<u32>((static_cast<s64>(signed_of(((u16_at(rt, out + 0xBAu) * u8_at(rt, buffer + 4u))))) * signed_of(0x51EB851Fu)) >> 32) >> 5));
    put16(rt, out + 0xB8u, (static_cast<u32>((static_cast<s64>(signed_of(((u16_at(rt, out + 0xB8u) * u8_at(rt, buffer + 3u))))) * signed_of(0x51EB851Fu)) >> 32) >> 5));
    put16(rt, out + 0x174u, signed_percent(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(rt, out + 0x174u)))) * u8_at(rt, buffer + 5u)));
    put16(rt, out + 0x176u, signed_percent(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(rt, out + 0x176u)))) * u8_at(rt, buffer + 6u)));
}

} // namespace

// func_0892CE74(source, out, buffer): func_0892CE18's scaling (with the byte +0x17) and 17 more fields copied from the
// section and from source+0x129 / +0x12A.
GT_FUNCTION(0x0892CE74u, func_0892CE74, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    put16(game, out + 0x20u, signed_permille(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, out + 0x20u)))) * u16_at(game, buffer)));
    put8(game, out + 0x24u, (static_cast<u32>((static_cast<s64>(signed_of(((u8_at(game, out + 0x24u) * u8_at(game, buffer + 0x17u))))) * signed_of(0x51EB851Fu)) >> 32) >> 5));
    put8(game, out + 0x42u, u8_at(game, buffer + 0xCu));
    put16(game, out + 0x1Cu, u16_at(game, buffer + 2u));
    put16(game, out + 0x1Eu, u16_at(game, buffer + 4u));
    put8(game, out + 0x43u, u8_at(game, source + 0x129u));
    put8(game, out + 0x44u, u8_at(game, source + 0x12Au));
    for (u32 index = 0u; index < 4u; ++index) put8(game, out + 0x96u + index, u8_at(game, buffer + 0x13u + index));
    for (u32 index = 0u; index < 5u; ++index) put8(game, out + 0x4Cu + index, u8_at(game, buffer + 0x18u + index));
}

// func_0892D32C(source, out, buffer): the limits scaled by the section's halfwords +4 / +6, the byte +9 to out+0x113,
// its bytes +0x10 / +0x11 added to out+0xBD / +0xBE, and six bytes of source+0x12B.. to out+0x116..+0x11B (in the order
// 0x118, 0x116, 0x11A, 0x119, 0x117, 0x11B).
GT_FUNCTION(0x0892D32Cu, func_0892D32C, Void, (Game &game, u32 source, u32 out, u32 buffer)) {
    const u32 bonus_a = u8_at(game, out + 0xBDu);
    const u32 bonus_b = u8_at(game, out + 0xBEu);
    scale_limits(game, out, buffer, 4u);
    put8(game, out + 0x113u, u8_at(game, buffer + 9u));
    put8(game, out + 0xBDu, bonus_a + u8_at(game, buffer + 0x10u));
    put8(game, out + 0xBEu, bonus_b + u8_at(game, buffer + 0x11u));
    static constexpr u32 kTargets[] = {0x118u, 0x116u, 0x11Au, 0x119u, 0x117u, 0x11Bu};
    for (u32 index = 0u; index < 6u; ++index) put8(game, out + kTargets[index], u8_at(game, source + 0x12Bu + index));
}

// func_0892D47C(source, out, buffer): func_0892D3E0's scaling, then the section's byte +7 to out+0x161.
GT_FUNCTION(0x0892D47Cu, func_0892D47C, Void, (Game &game, u32, u32 a1, u32 a2)) {
    scale_handling(game, a1, a2);
    put8(game, a1 + 0x161u, u8_at(game, a2 + 7u));
}

GT_FUNCTION(0x0892D5ECu, func_0892D5EC, Void, (Game &game, u32, u32 a1, u32 a2)) {
    scale_limits(game, a1, a2, 0u);
}

} // namespace gt::game
