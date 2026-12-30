// Functions that share the helpers of this file.
#include "gt/globals/08CB4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Grows a vector of `size`-byte elements to hold `count` elements, reallocating with the given copy and destroy helpers.
void vector_reserve_scaled(Game &game, u32 self, u32 count, u32 shift, u32 inverse, u32 maximum, u32 size,
                           u32 copy, u32 destroy) {
    GT_FRAME(0x30u);
    if (maximum < count) {
        (void)throw_length_error(game, text_08CB4AEC);
        return;
    }
    const u32 begin = word(game, self);
    const u32 capacity = static_cast<u32>(signed_of(word(game, self + 8u) - begin) >> shift) * inverse;
    if (!(capacity < count)) return;
    const u32 end = word(game, self + 4u);
    const u32 used = static_cast<u32>(signed_of(end - begin) >> shift) * inverse;
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * size;
        block = static_cast<u32>(gt_libc_malloc(game, bytes));
    }
    (void)call_pointer(game, copy, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(game, self);
    const u32 old_end = word(game, self + 4u);
    (void)call_pointer(game, destroy, {old_begin, old_end, frame.at(1u)});
    const u32 old = word(game, self);
    if (old != 0u) {
        gt_libc_free(game, old);
    }
    const u32 used_bytes = used * size;
    put(game, self + 8u, block + bytes);
    put(game, self + 4u, block + used_bytes);
    put(game, self, block);
}

} // namespace

// Reserves `count` elements in the 6-byte-element vector `self`.
GT_FUNCTION(0x08C4A594u, reserve_six_byte_records, Void, (Game &game, Ptr<Object_08C4A594> self, u32 count)) {
    vector_reserve_scaled(game, self, count, 1u, 0xAAAAAAABu, 0x2AAAAAAAu, 6u, 0x08C49F24u, 0x08C49F14u);
}

// Reserves `count` elements in the 240-byte-element vector `self`.
GT_FUNCTION(0x08C4A6B0u, reserve_240_byte_records, Void, (Game &game, Ptr<Object_08C4A594> self, u32 count)) {
    vector_reserve_scaled(game, self, count, 4u, 0xEEEEEEEFu, 0x01111111u, 240u, 0x08C49F74u, 0x08C49F64u);
}

// Reserves `count` elements in the 84-byte-element vector `self`.
GT_FUNCTION(0x08C4A7CCu, reserve_large_records, Void, (Game &game, Ptr<Object_08C4A594> self, u32 count)) {
    vector_reserve_scaled(game, self, count, 2u, 0x3CF3CF3Du, 0x030C30C3u, 84u, 0x08C49E50u, 0x08C49E40u);
}

} // namespace gt::game
