// Functions that share the helpers of this file.
#include "gt/types/08AD.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

u32 query_slot(Game &game, u32 self, u32 slot) {
    put(game, slot, 0u);
    return parse_unsigned_with_radix(game, word(game, self + 0x14u), slot);
}

u32 query_member(Game &game, u32 self, u32 a1) {
    return parse_unsigned_current_thread(game, word(game, self + 0x14u), 0u, a1);
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x08A6C028u, hString_to_int8, Word, (Game &game, Ptr<hString> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(raw)));
}

GT_FUNCTION(0x08A6C050u, hString_to_int16, Word, (Game &game, Ptr<hString> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(raw)));
}

GT_FUNCTION(0x08A6C0C0u, hString_to_uint8, Word, (Game &game, Ptr<hString> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return raw & 0xFFu;
}

GT_FUNCTION(0x08A6C0E8u, hString_to_uint16, Word, (Game &game, Ptr<hString> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 raw = query_slot(game, self, address_of(local_0));
    return raw & 0xFFFFu;
}

GT_FUNCTION(0x08A6C188u, query_member_as_s8, Word, (Game &game, Ptr<Object_08A6C188> self, u32 argument)) {
    GT_FRAME(0x10u);
    const u32 answer = query_member(game, self, argument);
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(answer)));
}

GT_FUNCTION(0x08A6C1B0u, query_member_as_u8, Word, (Game &game, Ptr<Object_08A6C188> self, u32 a1)) {
    GT_FRAME(0x10u);
    const u32 raw = query_member(game, self, a1);
    return raw & 0xFFu;
}

GT_FUNCTION(0x08A6C1D8u, query_member_as_s16, Word, (Game &game, Ptr<Object_08A6C188> self, u32 a1)) {
    GT_FRAME(0x10u);
    const u32 raw = query_member(game, self, a1);
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(raw)));
}

GT_FUNCTION(0x08A6C200u, query_member_as_u16, Word, (Game &game, Ptr<Object_08A6C188> self, u32 a1)) {
    GT_FRAME(0x10u);
    const u32 raw = query_member(game, self, a1);
    return raw & 0xFFFFu;
}

// Stores in entry `index` of `self` (16 bytes each, from 0x90): at +0xC the low byte of `enabled`, at +0x18
// the `scale` and at +0x10 the `level` cut to a whole number. Then goes on as 0x08AD44B4.
GT_FUNCTION(0x08AD45C4u, set_entry_parameters, Word, (Game &game, Ptr<Object_08AD44B4> self, u32 index, u32 enabled, float level, float scale)) {
    const Ptr<Object_08AD45C4_entry> entry = self + ((index << 4) + 0x90u);
    const Ptr<Object_08AD45C4_pair_value> pair_value = address_of(entry->pair_value);
    const u32 whole_level = static_cast<u32>(trunc_w_s(level));
    const u32 enabled_byte = enabled & 0xFFu;
    entry->pair_value.f0 = enabled_byte;
    bits(pair_value->scale) = bits_of(scale);
    pair_value->level = whole_level;
    return refresh_cached_record_state(game, self);
}

} // namespace gt::game
