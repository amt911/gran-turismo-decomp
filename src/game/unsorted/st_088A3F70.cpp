// Structured rewrites of functions from 088A3F70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The constructor shared by 0x088A8AC4 and 0x088A8B14: two source pointers that stand in for each other when null, and the
// weights 1 - t and t.
static u32 build_blend_726(Game &game, u32 self, u32 first, u32 second, float weight) {
    const u32 from = first != 0u ? first : second;
    const u32 to = second != 0u ? second : first;
    put(game, self, 0x08CC2C68u);
    put(game, self + 0x18u, to != 0u ? to + 0xACu : 0u);
    put(game, self + 4u, from);
    put_float(game, self + 0xCu, 1.0f - weight);
    put_float(game, self + 0x10u, weight);
    put(game, self + 0x14u, 0x08CC4110u);
    put(game, self + 8u, to);
    return 0x08CC4110u;
}

// Passes the question to the object at +0x18 of a0, or answers 0.0 without one.
GT_FUNCTION(0x088A3F70u, func_088A3F70, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x18u);
    if (object != 0u) return func_0893BE10(game, object);
    return 0.0f;
}

// Appends a1 to the list of up to four words at +0x300 of a0 (count at +0x310). Returns whether there was room.
GT_FUNCTION(0x088A3F98u, func_088A3F98, Void, (Game &game, u32 list, u32 a1)) {
    const s32 count = s32_at(game, list + 0x310u);
    const bool has_room = count < 4;
    if (!has_room) return;
    put(game, list + 0x300u + static_cast<u32>(count) * 4u, a1);
    put(game, list + 0x310u, static_cast<u32>(count) + 1u);
}

// Runs 0x088A5F60 on the member at +8 of a0 and, when that is not 0, 0x088A3FF0 on a0. Returns the first result.
GT_FUNCTION(0x088A4068u, func_088A4068, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 result = func_088A5F60(game, self + 8u, a1);
    if (result != 0u) func_088A3FF0(game, self);
}

// Copies a float to *a1 and a halfword (as a word) to *a2 from the parameter block at +0x4C8 of *a0.
GT_FUNCTION(0x088A5A6Cu, CarParameter_torque, Void, (Game &game, u32 holder, u32 a1, u32 a2)) {
    const u32 float_block = word(game, word(game, holder) + 0x4C8u);
    put_float(game, a1, float_at(game, float_block + 0x1B34u));
    const u32 root = word(game, holder);
    const u32 half_block = word(game, root + 0x4C8u);
    put(game, a2, u16_at(game, half_block + 0x1B3Au));
}

// The address of the 0x180-byte entry of *a0 selected by its signed byte at +8; the entries start at +0x38.
GT_FUNCTION(0x088A65E8u, func_088A65E8, Word, (Game &game, u32 a0)) {
    const u32 table = word(game, a0);
    const s32 index = s8_at(game, table + 8u);
    return table + 0x38u + static_cast<u32>(index) * 0x180u;
}

// Resets the record at a0: the big-endian 0x65 at +4, its flags, its three 0x180-byte entries and the block at +0xC.
GT_FUNCTION(0x088A70CCu, func_088A70CC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self + 4u, __builtin_bswap32(0x65u));
    for (u32 offset = 8u; offset <= 0xBu; ++offset) put8(game, self + offset, 0u);
    u32 entry = self + 0x30u;
    for (u32 index = 0u; index < 3u; ++index, entry += 0x180u) {
        func_089322CC(game, entry + 8u);
        put(game, entry + 8u, 0xFFFFFFFFu);
        put(game, entry + 0xCu, 0xFFFFFFFFu);
    }
    func_089582F8(game, self + 0xCu);
    put16(game, self + 0x4BEu, 0u);
    put8(game, self + 0x2Du, 0xFFu);
    put(game, self + 0x30u, 0u);
    put8(game, self + 0x2Cu, 0u);
    put8(game, self + 0x2Eu, 0u);
    put8(game, self + 0x2Fu, 0u);
    put16(game, self + 0x4B8u, 0u);
    put16(game, self + 0x4BAu, 0u);
    put16(game, self + 0x4BCu, 0u);
    return 0u;
}

// Compares (0x088A76F8) the records that a0 and a1 point to.
GT_FUNCTION(0x088A78B4u, func_088A78B4, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 left = word(game, a0);
    const u32 right = word(game, a1);
    return func_088A76F8(game, left, right);
}

// Builds at a0 a blend of the sources a1 and a2 (each stands in for the other when null) with the weight f12.
GT_FUNCTION(0x088A8AC4u, func_088A8AC4, Word, (Game &game, u32 self, u32 first, u32 second, float weight)) {
    return build_blend_726(game, self, first, second, weight);
}

// Builds at a0 a blend of the sources a1 and a2 (each stands in for the other when null) with the weight f12.
GT_FUNCTION(0x088A8B14u, func_088A8B14, Void, (Game &game, u32 self, u32 first, u32 second, float weight)) {
    build_blend_726(game, self, first, second, weight);
}

// Passes the call to the object at +0xC of a0, when there is one.
GT_FUNCTION(0x088A8BC8u, func_088A8BC8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0xCu);
    if (object != 0u) return func_08955358(game, object, a1);
    return object;
}

// The 64-bit car code of the object at +0x10 of a0, or -1 without one.
GT_FUNCTION(0x088A8EC0u, func_088A8EC0, DoubleWord, (Game &game, u32 a0)) {
    u64 result = 0u;
    const u32 object = word(game, a0 + 0x10u);
    result = pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    if (object != 0u) return CarParameter_car_code(game, object);
    return result;
}

} // namespace gt::game
