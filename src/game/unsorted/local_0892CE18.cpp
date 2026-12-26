// Functions that share the helpers of this file.
#include "gt/functions/0892.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

enum class Scalar { Half, Byte };

s32 scaled_by_1000(s32 value, u32 factor) {
    const s32 product = static_cast<s32>(static_cast<u32>(value) * factor);
    return product / 1000;
}

s32 scaled_by_100(s32 value, u32 factor) {
    const s32 product = static_cast<s32>(static_cast<u32>(value) * factor);
    return product / 100;
}

} // namespace

// 0x0892CE18 (a1 = a record, a2 = a factor block): the signed half at +0x20 and the byte at +0x24 are each scaled by the
// record's factors (u16 at +0, byte at +5) and divided by 1000 and 100; v0 is the first result.
GT_FUNCTION(0x0892CE18u, func_0892CE18, Void, (Game &game, u32, u32 self, u32 factors)) {
    const s32 half = scaled_by_1000(static_cast<s32>(static_cast<u32>(static_cast<s16>((u16_at(game, self + 0x20u))))),
                                    u16_at(game, factors));
    put16(game, self + 0x20u, static_cast<u32>(half));
    const u32 byte_product = u8_at(game, self + 0x24u) * u8_at(game, factors + 5u);
    put8(game, self + 0x24u, byte_product / 100u);
      // the scaled-by-100 magic left in v0 by the `lui`/`ori` pair
}

// 0x0892CF40.
GT_FUNCTION(0x0892CF40u, func_0892CF40, Void, (Game &game, u32, u32 self, u32 factors)) {
    const s32 first = scaled_by_100(static_cast<s32>(u16_at(game, self + 0x10Au)),
                                    u16_at(game, factors));
    const s32 second = scaled_by_100(static_cast<s32>(u16_at(game, self + 0x10Cu)),
                                     u16_at(game, factors + 2u));
    put16(game, self + 0x10Au, static_cast<u32>(first));
    put16(game, self + 0x10Cu, static_cast<u32>(second));
}

// 0x0892D108: byte-identical to 0x0892CF40.
GT_FUNCTION(0x0892D108u, func_0892D108, Void, (Game &game, u32, u32 self, u32 factors)) {
    const s32 first = scaled_by_100(static_cast<s32>(u16_at(game, self + 0x10Au)),
                                    u16_at(game, factors));
    const s32 second = scaled_by_100(static_cast<s32>(u16_at(game, self + 0x10Cu)),
                                     u16_at(game, factors + 2u));
    put16(game, self + 0x10Au, static_cast<u32>(first));
    put16(game, self + 0x10Cu, static_cast<u32>(second));
}

// 0x0892D164: byte-identical to 0x0892CF40.
GT_FUNCTION(0x0892D164u, func_0892D164, Void, (Game &game, u32, u32 self, u32 factors)) {
    const s32 first = scaled_by_100(static_cast<s32>(u16_at(game, self + 0x10Au)),
                                    u16_at(game, factors));
    const s32 second = scaled_by_100(static_cast<s32>(u16_at(game, self + 0x10Cu)),
                                     u16_at(game, factors + 2u));
    put16(game, self + 0x10Au, static_cast<u32>(first));
    put16(game, self + 0x10Cu, static_cast<u32>(second));
}

// 0x0892D648: byte-identical to 0x0892CF40.
GT_FUNCTION(0x0892D648u, func_0892D648, Void, (Game &game, u32, u32 self, u32 factors)) {
    const s32 first = scaled_by_100(static_cast<s32>(u16_at(game, self + 0x10Au)),
                                    u16_at(game, factors));
    const s32 second = scaled_by_100(static_cast<s32>(u16_at(game, self + 0x10Cu)),
                                     u16_at(game, factors + 2u));
    put16(game, self + 0x10Au, static_cast<u32>(first));
    put16(game, self + 0x10Cu, static_cast<u32>(second));
}

// 0x0892D6A4: byte-identical to 0x0892CF40.
GT_FUNCTION(0x0892D6A4u, func_0892D6A4, Void, (Game &game, u32, u32 self, u32 factors)) {
    const s32 first = scaled_by_100(static_cast<s32>(u16_at(game, self + 0x10Au)),
                                    u16_at(game, factors));
    const s32 second = scaled_by_100(static_cast<s32>(u16_at(game, self + 0x10Cu)),
                                     u16_at(game, factors + 2u));
    put16(game, self + 0x10Au, static_cast<u32>(first));
    put16(game, self + 0x10Cu, static_cast<u32>(second));
}

// 0x08C1E04C: a half at +0x14 from the object's vtable slot 0x38.
GT_FUNCTION(0x08C1E04Cu, func_08C1E04C, Word, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x38u, {object}).v0;
    if (Scalar::Half == Scalar::Half) put16(game, self + 0x14u, result);
    else put8(game, self + 0x14u, result);
    return result;
}

// 0x08C1E458: a byte at +0x14 from the object's vtable slot 0x34.
GT_FUNCTION(0x08C1E458u, func_08C1E458, Word, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x34u, {object}).v0;
    if (Scalar::Byte == Scalar::Half) put16(game, self + 0x14u, result);
    else put8(game, self + 0x14u, result);
    return result;
}

} // namespace gt::game
