// Functions that share the helpers of this file.
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/08C5.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

u32 registered_object(Game &game, u32 slot) {
    constexpr u32 kLock = &g_event_callback_mutex;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, kLock);
    const u32 object = word(game, slot);
    const u32 result = (object == 0u || word(game, object + 4u) == 0u) ? 0u : object;
    gt_libc_page_heap_heap_unlock(game, kLock);
    return result;
}

u32 record_bit(Game &game, u32 self, u32 key, u32 offset, bool half, u32 shift, u32 mask) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (is_item_index_valid(game, self, key) != 0u) {
        const u32 record = get_active_array_element_copy(game, self, key);
        result = ((half ? u16_at(game, record + offset) : word(game, record + offset)) >> shift) & mask;
    }
    return result;
}

} // namespace

GT_FUNCTION(0x08820AC0u, get_second_event_callback, Word, (Game &game)) {
    return registered_object(game, &g_second_event_callback);
}

GT_FUNCTION(0x08820B14u, get_first_event_callback, Word, (Game &game)) {
    return registered_object(game, &g_first_event_callback);
}

GT_FUNCTION(0x089CF030u, get_record_flag_bit20, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 key)) {
    return record_bit(game, self, key, 0x20u, false, 20u, 1u);
}

GT_FUNCTION(0x089CF0E0u, get_record_flag_bit19, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 key)) {
    return record_bit(game, self, key, 0x20u, false, 19u, 1u);
}

GT_FUNCTION(0x089CF874u, get_record_flag_bit18, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 key)) {
    return record_bit(game, self, key, 0x20u, false, 18u, 1u);
}

GT_FUNCTION(0x089CF924u, get_record_flag_bit17, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 key)) {
    return record_bit(game, self, key, 0x20u, false, 17u, 1u);
}

GT_FUNCTION(0x089CFBACu, get_record_flag_bit0, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 key)) {
    return record_bit(game, self, key, 0x22u, true, 0u, 1u);
}

// Halfword table lookup. For a1 in 0xD..0x24 it returns the signed halfword at a0 + 2*a1 (v1 = that address). Otherwise it
// tests bit a1 of the halfword at a0+2 (v1 = the bit): set gives the halfword at a0 + 2*a1, clear gives the word at 0x08CDFD84 + 4*a1.
GT_FUNCTION(0x08AE69A0u, get_table_value_or_default, Word, (Game &game, Ptr<u16> table, u32 index)) {
    const Ptr<u16> entry = address_of(table[index]);
    if (index - 0xDu < 0x18u) {
        return sext(*entry, 16u);
    }
    const u32 flags = sext(table[1u], 16u);
    const u32 bit = static_cast<u32>(static_cast<s32>(flags) >> (index & 31u)) & 1u;
    if (bit != 0u) return sext(*entry, 16u);
    else return table_08CDFD84[index];
}

// 0x08C55090: stores the low byte of new_byte (sign-extended) as the signed byte at +0x74 of a0 and returns the byte it replaced.
// While the flag at +0x75 is clear, the first call runs 0x08C5477C(a0, 0x20), sets the flag and keeps the call's v0 as the byte.
GT_FUNCTION(0x08C55090u, set_fill_char, Word, (Game &game, Ptr<Object_08C55090> self, u32 new_byte)) {
    GT_FRAME(0x10u);
    const u32 value = sext(new_byte & 0xFFu, 8u);
    if (self->f75 == 0u) {
        const u32 answer = func_08C5477C(game, self, 0x20u);
        self->f75 = 1u;
        self->fill_char = answer;
    }
    const u32 result = static_cast<u32>(static_cast<s32>(static_cast<s8>(self->fill_char)));
    self->fill_char = value;
    return result;
}

} // namespace gt::game
