// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C1.hpp"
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
GT_FUNCTION(0x0892CE18u, scale_two_fields_by_factors, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> self, Ptr<Object_0892CE18_2> factors)) {
    const s32 half = scaled_by_1000(static_cast<s32>(static_cast<u32>(static_cast<s16>((self->f20)))),
                                    factors->f0);
    self->f20 = static_cast<u32>(half);
    const u32 byte_product = self->f24 * factors->f5;
    self->f24 = byte_product / 100u;
      // the scaled-by-100 magic left in v0 by the `lui`/`ori` pair
}

// 0x0892CF40.
GT_FUNCTION(0x0892CF40u, scale_two_fields_by_percent, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> self, Ptr<Object_0892CF40_2> factors)) {
    const s32 first = scaled_by_100(static_cast<s32>(self->f10A),
                                    factors->f0);
    const s32 second = scaled_by_100(static_cast<s32>(self->f10C),
                                     factors->f2);
    self->f10A = static_cast<u32>(first);
    self->f10C = static_cast<u32>(second);
}

// 0x0892D108: byte-identical to 0x0892CF40.
GT_FUNCTION(0x0892D108u, scale_two_fields_by_percent_2, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> self, Ptr<Object_0892D108_2> factors)) {
    const s32 first = scaled_by_100(static_cast<s32>(self->f10A),
                                    factors->f0);
    const s32 second = scaled_by_100(static_cast<s32>(self->f10C),
                                     factors->f2);
    self->f10A = static_cast<u32>(first);
    self->f10C = static_cast<u32>(second);
}

// 0x0892D164: byte-identical to 0x0892CF40.
GT_FUNCTION(0x0892D164u, scale_two_fields_by_percent_3, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> self, Ptr<Object_0892D164_2> factors)) {
    const s32 first = scaled_by_100(static_cast<s32>(self->f10A),
                                    factors->f0);
    const s32 second = scaled_by_100(static_cast<s32>(self->f10C),
                                     factors->f2);
    self->f10A = static_cast<u32>(first);
    self->f10C = static_cast<u32>(second);
}

// 0x0892D648: byte-identical to 0x0892CF40.
GT_FUNCTION(0x0892D648u, func_0892D648, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> self, Ptr<Object_0892D648_2> factors)) {
    const s32 first = scaled_by_100(static_cast<s32>(self->f10A),
                                    factors->f0);
    const s32 second = scaled_by_100(static_cast<s32>(self->f10C),
                                     factors->f2);
    self->f10A = static_cast<u32>(first);
    self->f10C = static_cast<u32>(second);
}

// 0x0892D6A4: byte-identical to 0x0892CF40.
GT_FUNCTION(0x0892D6A4u, func_0892D6A4, Void, (Game &game, Ptr<Object_0892C9F0>, Ptr<Object_088A6068_1> self, Ptr<Object_0892D6A4_2> factors)) {
    const s32 first = scaled_by_100(static_cast<s32>(self->f10A),
                                    factors->f0);
    const s32 second = scaled_by_100(static_cast<s32>(self->f10C),
                                     factors->f2);
    self->f10A = static_cast<u32>(first);
    self->f10C = static_cast<u32>(second);
}

// 0x08C1E04C: a half at +0x14 from the object's vtable slot 0x38.
GT_FUNCTION(0x08C1E04Cu, hShort_read_value_from_object, Word, (Game &game, Ptr<hShort> self, Ptr<Object_08C1E04C_1> holder)) {
    GT_FRAME(0x10u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x38u, {object}).v0;
    if (Scalar::Half == Scalar::Half) self->f14 = result;
    else put8(game, self + 0x14u, result);
    return result;
}

// 0x08C1E458: a byte at +0x14 from the object's vtable slot 0x34.
GT_FUNCTION(0x08C1E458u, hByte_read_value_from_object, Word, (Game &game, Ptr<hByte> self, Ptr<Object_08C1E458_1> holder)) {
    GT_FRAME(0x10u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, object, 0x34u, {object}).v0;
    if (Scalar::Byte == Scalar::Half) put16(game, self + 0x14u, result);
    else self->f14 = result;
    return result;
}

} // namespace gt::game
