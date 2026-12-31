// Functions from 08B20000 on, in address order.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08B20008: the record at table + (index & 0xFF) * 16 (table = the word at self + 0x218); which of its four words is returned
// depends on flags & 0x22 (xor other_flags & 2) and on flags & 0x40: flipped uses +0x4 / +0xC, not flipped +0x0 / +0x8 (the high one for 0x40).
GT_FUNCTION(0x08B20008u, get_record_word_by_flags, Word, (Game &game, Ptr<Object_08B20008> self, u32 index, u32 flags, u32 other_flags)) {
    const u32 table = self->table;
    const u32 record = table + ((index & 0xFFu) << 4);
    const bool flipped = ((flags & 0x22u) != 0u) != ((other_flags & 0x2u) != 0u);
    const bool high = (flags & 0x40u) != 0u;
    const u32 offset = flipped ? (high ? 0xCu : 0x4u) : (high ? 0x8u : 0x0u);
    return word(game, record + offset);
}

// Constructor.
GT_FUNCTION(0x08B2008Cu, func_08B2008C, Word, (Game &game, Ptr<Object_08B2008C> self)) {
    GT_FRAME(0x10u);
    self->f0 = 0xFFFFFFFFu;
    self->f234 = 0x14u;
    self->f238 = 0x5u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f110 = 0u;
    const u32 result = gt_libc_memset(game, address_of(self->f214), 0u, 0x20u);
    self->f24C = 0u;
    self->f23C = 0u;
    self->f248 = 0u;
    return result;
}

GT_FUNCTION(0x08B200F0u, get_instance_with_methods_08_2, Word, (Game &game)) {
    const u32 value = static_cast<u32>(g_instance_08b_is_ready);
    if (value == 0u) {
        GT_FRAME(0x10u);
        if (static_cast<u32>(cxa_guard_acquire(game, &g_instance_08b_is_ready)) != 0u) {
            if (true) put8(game, &g_instance_08b_init_flag, static_cast<u8>(1u));
            else g_instance_08b_init_flag = 1u;
            g_methods_instance_2 = methods_08CD94A8;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_instance_08b_is_ready));
            (void)libc_atexit(game, 0x08B20678u);
        }
    }
    return &g_methods_instance_2;
}

GT_FUNCTION(0x08B20190u, call_instance_second_method_2, Word, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_instance_with_methods_08_2(game);
    }
    const u32 target = Ptr<Object_08B20190_object>(object)->f0->fC;
    low_word_before(game, object);   // still there, and what an empty method gives back
    return call_address(game, target, {object}).v0;
}

GT_FUNCTION(0x08B201B8u, call_instance_third_method_2, Word, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = get_instance_with_methods_08_2(game);
    }
    const u32 target = Ptr<Object_08B201B8_object>(object)->f0->f10;
    low_word_before(game, object);   // still there, and what an empty method gives back
    return call_address(game, target, {object}).v0;
}

// Turns a key bitmap into the lists of keys pressed and released since the last one, with key repeat.
GT_FUNCTION(0x08B20480u, update_key_events, Void, (Game &game, Ptr<Object_08B20480> self, Ptr<u8> keys, u32 now, u32 delta)) {
    const Ptr<u8> previous = address_of(self->previous_key_state);
    u32 repeat_key = self->repeat_key;
    self->fC = 0u;
    u32 candidate = repeat_key;
    bool released = false;
    self->f110 = 0u;
    for (u32 key = 1u; key != 0x100u; ++key) {
        const Ptr<u8> before = previous + (key >> 3);
        const Ptr<u8> after = keys + (key >> 3);
        const u32 bit = key & 7u;
        if (((u32(*before) >> bit) & 1u) == 0u && ((u32(*after) >> bit) & 1u) != 0u) {
            const u32 count = self->fC;
            if (key - 0xE0u >= 8u) candidate = key;
            self->key_buffer[count] = static_cast<u8>(key);
            self->fC = count + 1u;
        }
        if (((u32(*before) >> bit) & 1u) != 0u && ((u32(*after) >> bit) & 1u) == 0u) {
            const u32 count = self->f110;
            released = true;
            self->f114[count] = static_cast<u8>(key);
            self->f110 = count + 1u;
        }
    }
    if (released) candidate = 0u;
    if (candidate != repeat_key) {
        repeat_key = candidate;
        self->repeat_key = candidate;
        self->f240 = now;
        self->f244 = delta;
        self->f248 = 0u;
    }
    self->now = now;
    self->delta = delta;
    if (repeat_key != 0u) {
        const s32 delay = static_cast<s32>(self->delay);
        if (delay > 0) {
            const s32 ticks = static_cast<s32>(self->f248 + 1u);
            self->f248 = static_cast<u32>(ticks);
            if (delay < ticks) {
                const s32 period = static_cast<s32>(self->period);
                // Division by zero leaves the dividend in HI; a dividend of the minimum never gets here.
                const s32 remainder = period == 0 ? ticks : period == -1 ? 0 : ticks % period;
                if (remainder == 0) {
                    const u32 count = self->fC;
                    const u32 last_now = self->f240;
                    const u32 last_delta = self->f244;
                    self->key_buffer[count] = static_cast<u8>(repeat_key);
                    self->delta = last_delta;
                    self->fC = count + 1u;
                    self->now = last_now;
                }
            }
        }
    }
    if (previous != keys) {
        u8 copy[32];
        for (u32 i = 0u; i < 32u; ++i) copy[i] = static_cast<u8>(keys[i]);
        for (u32 i = 0u; i < 32u; ++i) previous[i] = copy[i];
    }
}

GT_FUNCTION(0x08B20678u, func_08B20678, Word, (Game &game)) {
    g_methods_instance_2 = methods_08CD94D0;
    return methods_08CD94D0;
}

// Clamps the cursor at +0 into [low, high) given by +4 and +8 (an empty range sets it to high).
GT_FUNCTION(0x08B20760u, clamp_position_to_range, Void, (Game &game, Ptr<Object_08B2068C> self)) {
    const u32 high = self->end;
    const u32 low = self->position;
    if (low == high) {
        self->head = high;
        return;
    }
    const s32 cursor = static_cast<s32>(self->head);
    const bool below_high = cursor < static_cast<s32>(high);
    if (cursor < static_cast<s32>(low)) {
        self->head = low;
        return;
    }
    if (!below_high) self->head = high - 1u;
}

// func_08B207A4(object = self, value = value): object[0] = value, then the tail jump clamp_position_to_range with every argument register as it is (the store sits in the delay slot of the j). v0 untouched. (The other 17 words of the recompiler's span are the entries of sibling functions.)
GT_FUNCTION(0x08B207A4u, func_08B207A4, Void, (Game &game, Ptr<Object_08B2068C> self, u32 value)) {
    self->head = value;
    clamp_position_to_range(game, self);
}

// set_position_and_end(self, first, second): +0x4 = first, +0x8 = max(first, second) (signed), then clamp_position_to_range(self).
GT_FUNCTION(0x08B207ACu, set_position_and_end, Void, (Game &game, Ptr<Object_08B2068C> self, u32 first, u32 second)) {
    const bool second_below = static_cast<s32>(second) < static_cast<s32>(first);
    self->end = second_below ? first : second;
    self->position = first;
    clamp_position_to_range(game, self);
}

// Sets the position and grows the end past it, then notifies.
GT_FUNCTION(0x08B207CCu, set_position_and_grow_end, Void, (Game &game, Ptr<Object_08B2068C> self, u32 position)) {
    const u32 end = self->end;
    const u32 next = position + 1u;
    const u32 inside = static_cast<s32>(position) < static_cast<s32>(end) ? 1u : 0u;
    self->position = position;
    if (inside == 0u) self->end = next;
    clamp_position_to_range(game, self);
}

// Sets the end and pulls the position below it, then notifies.
GT_FUNCTION(0x08B207ECu, set_end_and_limit_position, Void, (Game &game, Ptr<Object_08B2068C> self, u32 end)) {
    const u32 position = self->position;
    const u32 previous = end - 1u;
    const u32 below = static_cast<s32>(position) < static_cast<s32>(end) ? 1u : 0u;
    self->end = end;
    if (below == 0u) self->position = previous;
    clamp_position_to_range(game, self);
}

GT_FUNCTION(0x08B2080Cu, func_08B2080C, Word, (Game &game, Ptr<Object_08B2080C> list)) {
    const u32 value = list->f4;
    return list->end - value;
}

GT_FUNCTION(0x08B2081Cu, func_08B2081C, Word, (Game &game, Ptr<Object_08B2081C> self)) {
    return self->f0;
}

GT_FUNCTION(0x08B20824u, func_08B20824, Word, (Game &)) {
    return 1u;
}

// Returns 0 when the byte at +0xC is set. Otherwise 1, and when limit (+4) < first (+0), 1 ^ the callee's answer (low byte).
GT_FUNCTION(0x08B2082Cu, is_at_range_start, Word, (Game &game, Ptr<Object_08B2082C> self)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (self->fC == 0u) {
        result = 1u;  // the delay slot of the test below runs on both paths
        const u32 first = self->f0;
        const u32 limit = self->limit;
        if (static_cast<s32>(limit) < static_cast<s32>(first)) {
            const u32 answer = func_08B20824(game);
            result = (answer ^ 1u) & 0xFFu;
        }
    }
    return result;
}

// 0x08B208F0: stores a1 at +0, count_entries_until_null(a1) at +4; v0 = the call.
GT_FUNCTION(0x08B208F0u, set_entries_and_count, Word, (Game &game, Ptr<Object_08B208F0> self, u32 value)) {
    GT_FRAME(0x10u);
    self->entries = value;
    const u32 result = count_entries_until_null(game, value);
    self->count = result;
    return result;
}

// set_entries_and_count_2(this, x): +0x0 = x, +0x4 = count_entries_until_null(x).
GT_FUNCTION(0x08B20920u, set_entries_and_count_2, Word, (Game &game, Ptr<Object_08B20920> self, u32 x)) {
    self->entries = x;
    GT_FRAME(0x10u);
    const u32 value = count_entries_until_null(game, x);
    self->count = value;
    return value;
}

GT_FUNCTION(0x08B20950u, func_08B20950, Void, (Game &game, Ptr<Object_08B20950> self, u32 second, u32 first)) {
    self->f4 = first;
    self->f0 = second;
}

GT_FUNCTION(0x08B2095Cu, func_08B2095C, Void, (Game &game, Ptr<Object_08B2095C> self, u32 second, u32 first)) {
    self->f4 = first;
    self->f0 = second;
}

// find_value_by_numeric_key(const map *m, key) -> the value of key among the 8-byte pairs of m (+0x0, count +0x4), else 0.
GT_FUNCTION(0x08B20968u, find_value_by_numeric_key, Word, (Game &game, Ptr<Object_08B20968> map, u32 key)) {
    const u32 count = map->count;
    if (count == 0u) return 0u;
    const Ptr<Object_08B20968_pairs> pairs = map->pairs;
    for (u32 i = 0; i < count; ++i) {
        if (pairs[i].f0 == key) {
            return pairs[i].f4;
        }
    }
    return 0u;
}

// get_value_or_default(table, name, fallback) -> the word find_table_value_by_name_string(table, name, &word) leaves in a local initialised to fallback.
GT_FUNCTION(0x08B20A54u, get_value_or_default, Word, (Game &game, Ptr<Object_08B209C4> table, Ptr<u8> name, u32 fallback)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, found, 0u);
    found = fallback;
    (void)find_table_value_by_name_string(game, table, name, &found);
    return found;
}

// initialize_halfword_header(u16 header[13]): header = {28, 0 × 12} with header[4] = 1; returns 1.
GT_FUNCTION(0x08B20BA0u, initialize_halfword_header, Word, (Game &game, Ptr<u16> header)) {
    *header = 28u;
    for (u32 i = 1u; i <= 12u; ++i) header[i] = 0u;
    header[4u] = 1u;
    return 1u;
}

// func_08B3E778 with other constants:
GT_FUNCTION(0x08B20BD0u, func_08B20BD0, Void, (Game &game, Ptr<Object_08B20BD0> self, u32 first, u32 second, u32 third)) {
    self->f8 = third;
    self->f0 = first;
    self->f4 = second;
}

// func_08B20BE0(self, first, second, third): +0x0 = first, +0x4 = second, +0x8 = third.
GT_FUNCTION(0x08B20BE0u, func_08B20BE0, Void, (Game &game, Ptr<Object_08B20BE0> self, u32 first, u32 second, u32 third)) {
    self->f8 = third;
    self->f0 = first;
    self->f4 = second;
}

GT_FUNCTION(0x08B20BF0u, func_08B20BF0, Void, (Game &)) {
}

GT_FUNCTION(0x08B20BF8u, func_08B20BF8, Void, (Game &)) {
}

// find_first_nonzero_answer_2(x) -> the first non-zero result of the function pointer (+0x4) of the object (+0x4) of each node of
// the chain at 0x08D74F44 called with x; 0x08CB53B4 when the chain is empty, else 0.
GT_FUNCTION(0x08B20CACu, find_first_nonzero_answer_2, Word, (Game &game, u32 x)) {
    Ptr<Object_08B20CAC_node> node = g_08D74F44;
    if (node == 0u) {
        return text_08CB53B4;
    }
    GT_FRAME(0x10u);
    for (;;) {
        const u32 answer = call_pointer(game, node->f4->f4, {x}).v0;
        const u32 result = answer;
        if (answer != 0u) return result;
        node = node->f0;
        if (node == 0u) return result;
    }
}

GT_FUNCTION(0x08B20D5Cu, func_08B20D5C, Word, (Game &game, Ptr<Object_08B20D10> self)) {
    self->method_table = methods_08CD94F8;
    return func_08B22D14(game, pointer_cast<Object_08B22C04>(self));
}

GT_FUNCTION(0x08B20D6Cu, Class_08CD94F8_destroy, Word, (Game &game, Ptr<Object_08B20D10> self)) {
    self->method_table = methods_08CD94F8;
    return func_08B22D14(game, pointer_cast<Object_08B22C04>(self));
}

GT_FUNCTION(0x08B20D7Cu, Class_08CD94F8_destroy_and_free, Void, (Game &game, Ptr<Object_08B20D10> self)) {
    self->method_table = methods_08CD94F8;
    {
        GT_FRAME(0x10u);
        func_08B22D14(game, pointer_cast<Object_08B22C04>(self));
    }
    operator_delete(game, self);
}

// get_table_entry_3(i) -> the 16-byte entry i of the table at 0x08D68B50 (entries 0 and 1), 0 for any other index — an
// unsigned test (`sltiu`): a negative index is 0 too (a signed test returned an address; synthetic cases).
GT_FUNCTION(0x08B212B4u, get_table_entry_3, Word, (Game &, u32 index)) {
    return index < 2u ? (&g_two_entry_table).address + (index << 4) : 0u;
}

GT_FUNCTION(0x08B213F8u, func_08B213F8, Word, (Game &game)) {
    return g_08D68B70;
}

GT_FUNCTION(0x08B21404u, func_08B21404, Void, (Game &game, u32 value)) {
    g_08D68B70 = value;
}

// is_bit_set_2(set, i) -> whether bit i of a byte-sized bit set is on: count at +4, bits from +5.
GT_FUNCTION(0x08B21410u, is_bit_set_2, Word, (Game &game, Ptr<Object_08B21410> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    u32 on = 0u;
    if (i >= 0 && i < static_cast<s32>(self->bit_count)) {
        const u32 bits = u8_at(game, self + static_cast<u32>(i >> 3) + 0x5u);
        on = (bits & (1u << (i & 7))) != 0u ? 1u : 0u;
    }
    return on;
}

// 0x08B21458: the byte at self + index + 5, or 0 when the signed index is negative or not below (byte(self + 4) + 7) >> 3.
GT_FUNCTION(0x08B21458u, get_bit_set_byte, Word, (Game &game, Ptr<Object_08B21458> self, s32 index)) {
    u32 value = 0u;
    if (index >= 0) {
        const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>((self->bit_count + 7u)) >> 3u));
        if (index < count) value = self->f5[index];
    }
    return value;
}

GT_FUNCTION(0x08B21484u, get_bit_set_halfword, Word, (Game &game, u32 self, u32 halfword_index)) {
    GT_FRAME(0x10u);
    const u32 index = halfword_index << 1;
    const u32 low = get_bit_set_byte(game, self, index);
    const u32 high = get_bit_set_byte(game, self, index + 1u);
    return low | (high << 8);
}

// get_bit_set_word(this, i) -> the halfwords get_bit_set_halfword(this, 2i) | get_bit_set_halfword(this, 2i + 1) << 16.
GT_FUNCTION(0x08B214D8u, get_bit_set_word, Word, (Game &game, u32 self, u32 word_index)) {
    const u32 i = word_index << 1;
    GT_FRAME(0x10u);
    const u32 low = get_bit_set_halfword(game, self, i);
    const u32 high = get_bit_set_halfword(game, self, i + 1u);
    return low | (high << 16);
}

// get_signed_entry(table, i) -> the signed 16-bit entry i (count at +2, entries from +4), 0 out of range.
GT_FUNCTION(0x08B21590u, get_signed_entry, Word, (Game &game, Ptr<Object_08B21590> self, u32 entry_index)) {
    const auto i = static_cast<s32>(entry_index);
    u32 value = 0u;
    if (i >= 0 && i < static_cast<s32>(self->count)) {
        value = static_cast<u32>(static_cast<s32>(
            static_cast<s16>(self->entries[i])));
    }
    return value;
}

// Builds a packet in `packet`: header (total size, id) then three length-prefixed fields from `halves` (u16 count of halves),
// `bits` (bit count at +4, padded even) and `text` (u16 byte count, padded even); missing fields get their empty forms.
GT_FUNCTION(0x08B215B8u, build_packet, Word, (Game &game, Ptr<Object_08B215B8> packet, u32 id, Ptr<Object_08B215B8_2> halves, Ptr<Object_08B215B8_3> bits, Ptr<Object_08B215B8_4> text)) {
    const Ptr<Object_08B215B8_body> body = packet + 4u;
    GT_FRAME(0x30u);
    u32 at;
    if (halves == 0u) {
        put16(game, packet + 4u, 4u);
        body->f2 = 0u;
        at = packet + 8u;
    } else {
        const u32 length = halves->f2 * 2u + 4u;
        gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(body), address_of(halves->f0), length);
        at = body + length;
        put16(game, packet + 4u, length);
    }
    u32 next;
    if (bits == 0u) {
        Ptr<Object_08B215B8_at_>(at)->f0 = 6u;
        Ptr<Object_08B215B8_at_>(at)->f2 = 0u;
        Ptr<Object_08B215B8_at_>(at)->f4 = 0u;
        next = at + 6u;
    } else {
        const u32 bytes = static_cast<u32>(static_cast<s32>(bits->bit_count + 7u) >> 3);
        const u32 size = (bytes + 6u) & ~1u;
        gt_libc_memset(game, pointer_cast<u8>(Ptr<Object_08B215B8_at_>(at)), 0u, size);
        gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(Ptr<Object_08B215B8_at_>(at)), address_of(bits->f0), bytes + 5u);
        next = at + size;
        Ptr<Object_08B215B8_at_>(at)->f0 = size;
    }
    u32 end;
    if (text == 0u || text->f0 == 0u) {
        put16(game, next, 2u);
        end = next + 2u;
    } else {
        const u32 size = (text->f0 + 1u) & ~1u;
        gt_libc_memset(game, address_of(Ptr<Object_0880D054_2>(next)->buffer[0u]), 0u, size);
        gt_libc_memcpy(game, next, pointer_cast<u8>(text), text->f0);
        end = next + size;
        put16(game, next, size);
    }
    const u32 total = end - body + 4u;
    packet->id = id;
    packet->total = total;
    return total;
}

GT_FUNCTION(0x08B21710u, func_08B21710, Void, (Game &game, Ptr<u8> dest)) {
    gt_libc_memset(game, dest, 0u, 0x82u);
}

GT_FUNCTION(0x08B2171Cu, copy_sized_data, Void, (Game &game, Ptr<Object_0880D054_2> self, Ptr<Object_08B2171C_1> source)) {
    {
        GT_FRAME(0x10u);
        func_08B21710(game, address_of(self->buffer[0u]));
    }
    gt_libc_memcpy(game, self, pointer_cast<u8>(source), source->f0);
}

GT_FUNCTION(0x08B21758u, set_bit_value_2, Void, (Game &game, Ptr<Object_08B21758> bitmap, s32 bit, u32 on_word)) {
    const u32 on = on_word & 0xFFu;
    if (bit < 0) return;
    const Ptr<Object_08B21758_address> address = bitmap + static_cast<u32>(bit >> 3);
    const u32 limit = bitmap->f4;
    const u32 mask = 1u << (static_cast<u32>(bit) & 7u);
    if (!(bit < static_cast<s32>(limit))) return;
    const u32 set = mask | address->bits;
    const u32 written = on == 0u ? set - mask : set;
    address->bits = static_cast<u8>(written);
}

GT_FUNCTION(0x08B217A0u, func_08B217A0, Void, (Game &game, Ptr<u8> dest)) {
    gt_libc_memset(game, dest, 0u, 0x24u);
}

GT_FUNCTION(0x08B21858u, copy_sized_data_2, Void, (Game &game, Ptr<Object_0880D054_2> self, Ptr<Object_08B21858_1> source)) {
    {
        GT_FRAME(0x10u);
        func_08B217A0(game, address_of(self->buffer[0u]));
    }
    gt_libc_memcpy(game, self, pointer_cast<u8>(source), source->f0);
}

GT_FUNCTION(0x08B21894u, func_08B21894, Word, (Game &game, Ptr<Object_08B21894> self)) {
    return self + 0x4u + self->size;
}

GT_FUNCTION(0x08B218C8u, func_08B218C8, Void, (Game &game, Ptr<Object_08B218C8> self, u32 second, u32 first)) {
    self->f4 = first;
    self->f0 = second;
}

GT_FUNCTION(0x08B218D4u, func_08B218D4, Void, (Game &game, Ptr<Object_08B218D4> self, u32 second, u32 first)) {
    self->f4 = first;
    self->f0 = second;
}

GT_FUNCTION(0x08B218E0u, func_08B218E0, Void, (Game &)) {
}

GT_FUNCTION(0x08B218E8u, func_08B218E8, Void, (Game &)) {
}

GT_FUNCTION(0x08B21928u, func_08B21928, Word, (Game &game, Ptr<u32> table_destroy_methods)) {
    *table_destroy_methods = methods_08CD9518;
    return methods_08CD9518;
}

// find_value_in_chain(x) -> the first non-zero get_value_if_name_matches_2(node's object +0x4, x or 0x08CB53BC for 0) over the chain at 0x08D773F0, else 0.
GT_FUNCTION(0x08B21938u, find_value_in_chain, Word, (Game &game, Ptr<u8> key)) {
    const Ptr<u8> x = key != 0u ? key : text_08CB53BC;
    GT_FRAME(0x10u);
    for (Ptr<Object_08B21938_node> node = g_value_chain_head; node != 0u; node = node->next) {
        const u32 result = get_value_if_name_matches_2(game, node->f4, x);
        if (result != 0u) {
            return result;
        }
    }
    return 0u;
}

// Forwards dst with a constant name.
GT_FUNCTION(0x08B219A0u, func_08B219A0, Word, (Game &game, u32, Ptr<u8> dst, u32 count)) {
    static_cast<void>(game.rt);
    return libc_strncpy(game, dst, text_08CB53C4, count);
}

// func_08B219B0(this): vtable 0x08CD9518.
GT_FUNCTION(0x08B219B0u, func_08B219B0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9518;
}

GT_FUNCTION(0x08B219C0u, func_08B219C0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9518;
    return methods_08CD9518;
}

GT_FUNCTION(0x08B219D0u, Class_08CD9518_destroy, Word, (Game &game, Ptr<u32> table_destroy_methods)) {
    *table_destroy_methods = methods_08CD9518;
    return methods_08CD9518;
}

GT_FUNCTION(0x08B219E0u, Class_08CD9518_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD9518;
    operator_delete(game, self);
}

// Constructor with all options zero; answers the object.
GT_FUNCTION(0x08B219F0u, Class_08CD9518_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    build_packet(game, pointer_cast<Object_08B215B8>(self), 0u, 0u, 0u, 0u);
    return self;
}

GT_FUNCTION(0x08B21A28u, func_08B21A28, Void, (Game &)) {
}

GT_FUNCTION(0x08B21A30u, func_08B21A30, Word, (Game &)) {
    return 0x08B219A0u;
}

GT_FUNCTION(0x08B21A3Cu, func_08B21A3C, Void, (Game &)) {
}

GT_FUNCTION(0x08B21A44u, func_08B21A44, Void, (Game &)) {
}

// flush_pending_item(this): hands the pending item at +0x6C to the sink at +0x2C (its virtual at +0xC)
// and clears it.
GT_FUNCTION(0x08B21A4Cu, flush_pending_item, Void, (Game &game, Ptr<Object_08B21A4C> self)) {
    const u32 sink = self->sink;
    if (sink == 0u) return;
    const u32 pending = self->pending;
    if (pending == 0u) return;
    GT_FRAME(0x10u);
    (void)call_slot(game, sink, 0xCu, {sink, pending});
    self->pending = 0u;
}

// Class_08CD9588_call_entries_slot_c_locked with other constants:
GT_FUNCTION(0x08B21AACu, Class_08CD9588_call_entries_slot_14_locked, Word, (Game &game, Ptr<Object_08B21AAC> self)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x4u);
        for (Ptr<Object_08B21AAC_node> node = pointer_cast<Object_08B21AAC_node>(self->light_mutex.channel.f4); node != 0u; node = node->next) {
            const Ptr<Object_08B21AAC_object> object = node->f0;
            call_pointer(game, object->method_table->f14, {object});
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x4u));
}

// func_08B21C64 / func_08B21894(record) -> record + 4 + the u16 at +4: the address just past its
// length-prefixed block (two copies).
GT_FUNCTION(0x08B21C64u, func_08B21C64, Word, (Game &game, Ptr<Object_08B21C64> self)) {
    return self + 0x4u + self->f4;
}

// 0x08B21CE0: 0x08B21C64(caller's self) answers a base whose halfword at +0 is its length: v0 = base + length (unsigned
// halfword, 32-bit wrap), v1 = the halfword.
GT_FUNCTION(0x08B21CE0u, get_end_of_sized_block_2, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    const Ptr<u16> base = func_08B21C64(game, self);
    const u32 length = *base;
    return base + length;
}

// 08B21D04: two calls to 08B2152C; the answer is the pair of masked xors (first & (second ^ first)) per word, or 0,0 when the flag is clear.
GT_FUNCTION(0x08B21D04u, get_bits_only_in_first_set_2, DoubleWord, (Game &game, Ptr<Object_08B21D04> self, u32 argument)) {
    u32 low = 0u;
    u32 high = 0u;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08B21D04_state> state = self->f60->fF4;
        if ((state->flags & 2u) != 0u) {
            const u64 first = get_bit_set_word_pair(game, self->f5C->fF4, argument);
            const u64 second = get_bit_set_word_pair(game, state, argument);
            const u32 changed_low = static_cast<u32>(second) ^ static_cast<u32>(first);
            const u32 changed_high = static_cast<u32>(second >> 32) ^ static_cast<u32>(first >> 32);
            low = static_cast<u32>(first) & changed_low;
            high = static_cast<u32>(first >> 32) & changed_high;
        }
    }
    return pair(low, high);
}

// 0x08B21D90 (a0 = object, a1 = key): state = word(word(a0+0x60)+0xF4); if half(state+2) & 2:
// x = 0x08B21410(word(word(a0+0x5C)+0xF4), a1); s = x & 0xFF; y = 0x08B21410(state, a1);
// answer = s & ((y & 0xFF) ^ s) != 0. Otherwise 0.
GT_FUNCTION(0x08B21D90u, is_bit_in_first_only, Word, (Game &game, Ptr<Object_08B21D90> self, u32 wanted)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B21D90_state> state = self->owner->fF4;
    u32 result = 0u;
    if ((static_cast<u32>(state->flags) & 2u) != 0u) {
        const u32 first = is_bit_set_2(game, self->bit_set_source->fF4, wanted);
        const u32 mask = first & 0xFFu;
        const u32 second = is_bit_set_2(game, pointer_cast<Object_08B21410>(state), wanted);
        const u32 mixed = mask & ((second & 0xFFu) ^ mask);
        result = mixed != 0u ? 1u : 0u;
    }
    return result;
}

// 0x08B21E00 (a0 = object, a1 = argument): when bit 2 of the halfword at +2 of the record (object +0x60 -> +0xF4) is set,
// first = 0x08B21458(other record: object +0x5C -> +0xF4) & 0xFF and second = 0x08B21458(record, a1); v0 = (first ^ second) & first.
// Otherwise v0 = 0.
GT_FUNCTION(0x08B21E00u, get_byte_bits_in_first_only, Word, (Game &game, Ptr<Object_08B21E00> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B21E00_record> record = self->owner->fF4;
    u32 result = 0u;
    if ((record->flags & 0x2u) != 0u) {
        const u32 other = self->bit_set_source->fF4;
        const u32 first = get_bit_set_byte(game, other, argument_value) & 0xFFu;
        const u32 second = get_bit_set_byte(game, pointer_cast<Object_08B21458>(record), argument_value);
        result = (first ^ second) & first;
    }
    return result;
}

// 0x08B21E68 (same shape as 0x08B21ED8 with 0x08B21484): state as above with flag bit 2; x = 0x08B21484(other, a1);
// y = 0x08B21484(state, a1); answer = x & (y ^ x). Otherwise 0.
GT_FUNCTION(0x08B21E68u, get_bits_only_in_primary, Word, (Game &game, Ptr<Object_08B21E68> self, u32 wanted)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B21E68_state> state = self->owner->fF4;
    u32 result = 0u;
    if ((static_cast<u32>(state->f2) & 2u) != 0u) {
        const u32 first = get_bit_set_halfword(game, self->f5C->fF4, wanted);
        const u32 second = get_bit_set_halfword(game, state, wanted);
        result = first & (second ^ first);
    }
    return result;
}

// 0x08B21ED8: as 0x08B21E68 with 0x08B214D8.
GT_FUNCTION(0x08B21ED8u, get_bits_only_in_first_set, Word, (Game &game, Ptr<Object_08B21ED8> self, u32 wanted)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B21ED8_state> state = self->f60->fF4;
    u32 result = 0u;
    if ((static_cast<u32>(state->flags) & 2u) != 0u) {
        const u32 first = get_bit_set_word(game, self->f5C->fF4, wanted);
        const u32 second = get_bit_set_word(game, state, wanted);
        result = first & (second ^ first);
    }
    return result;
}

// 08B21F48: two lookups through the same helper; returns the bits both pointers keep (two-word result, v0/v1).
GT_FUNCTION(0x08B21F48u, get_bits_only_in_second_set_2, DoubleWord, (Game &game, Ptr<Object_08B21F48> self, u32 a1)) {
    GT_FRAME(0x20u);
    u32 keep_low = 0u;
    u32 keep_high = 0u;
    const Ptr<Object_08B21F48_owner> owner = self->owner;
    const Ptr<Object_08B21F48_record> record = owner->record;
    if ((record->flags & 1u) != 0u) {
        const u64 first = get_bit_set_word_pair(game, record, a1);
        const u32 first_low = static_cast<u32>(first);
        const u32 first_high = static_cast<u32>(first >> 32);
        const u32 other = self->bit_set_source->fF4;
        const u64 second = get_bit_set_word_pair(game, other, a1);
        keep_low = first_low & (first_low ^ static_cast<u32>(second));
        keep_high = first_high & (first_high ^ static_cast<u32>(second >> 32));
    }
    return pair(keep_low, keep_high);
}

// 0x08B21FDC(self, other): the flag at +0x2 of *(*(self + 0x60) + 0xF4) gates everything. Bit 0 clear answers 0;
// set, it answers the bits both get_bit_set_word answers agree on (s0 = first, s0 & (s0 ^ second)), where the second
// call is get_bit_set_word(*(*(self + 0x5C) + 0xF4), other).
GT_FUNCTION(0x08B21FDCu, get_bits_only_in_second_set, Word, (Game &game, Ptr<Object_08B21FDC> self, u32 other)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08B21FDC_object> object = self->owner->fF4;
    if ((object->flags & 1u) != 0u) {
        const u32 first = get_bit_set_word(game, object, other);
        const u32 second = get_bit_set_word(game, self->bit_set_source->fF4, other);
        result = first & (first ^ second);
    }
    return result;
}

// 0x08B22054(self, other): the same shape as get_bits_only_in_second_set over get_bit_set_halfword.
GT_FUNCTION(0x08B22054u, get_bits_only_in_secondary, Word, (Game &game, Ptr<Object_08B22054> self, u32 other)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08B22054_object> object = self->owner->fF4;
    if ((object->flags & 1u) != 0u) {
        const u32 first = get_bit_set_halfword(game, object, other);
        const u32 second = get_bit_set_halfword(game, self->bit_set_source->fF4, other);
        result = first & (first ^ second);
    }
    return result;
}

// 0x08B220CC (a0 = object, a1 = key): state as above with flag bit 1; mask = 0x08B21458(state, a1) & 0xFF;
// y = 0x08B21458(word(word(a0+0x5C)+0xF4), a1); answer = (mask ^ y) & mask. Otherwise 0.
GT_FUNCTION(0x08B220CCu, get_byte_bits_in_second_only, Word, (Game &game, Ptr<Object_08B220CC> self, u32 wanted)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B220CC_state> state = self->owner->fF4;
    u32 result = 0u;
    if ((static_cast<u32>(state->f2) & 1u) != 0u) {
        const u32 first = get_bit_set_byte(game, pointer_cast<Object_08B21458>(state), wanted);
        const u32 mask = first & 0xFFu;
        const u32 second = get_bit_set_byte(game, self->bit_set_source->fF4, wanted);
        result = (mask ^ second) & mask;
    }
    return result;
}

// append_object_node_locked(this, other): under the lock +0x4 (gt_libc_page_heap_heap_lock / gt_libc_page_heap_heap_unlock): append_node_to_doubly_linked_list(this + 0x2C,
// other + 0x34).
GT_FUNCTION(0x08B221B4u, append_object_node_locked, Word, (Game &game, Ptr<Object_08B21AAC> self, Ptr<Object_08A18764> object)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 4u);
        (void)append_node_to_doubly_linked_list(game, self + 44u, address_of(object->f34));
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 4u));
}

// 0x08B2235C (a0 = object, a1 = another object): under 0x08B344E0 / 0x08B3457C on the lock at +4, the words at
// +0x2C of a0 and +0x34 of a1 go through 0x08B1FCD4.
GT_FUNCTION(0x08B2235Cu, remove_object_node_locked, Word, (Game &game, Ptr<Object_0892B9DC_1> self, Ptr<Object_0892B9DC> other)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self + 4u);
    remove_node_if_present(game, self + 0x2Cu, other + 0x34u);
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 4u));
}

// Stores *(a0+0x30) = a1, after releasing the old value through 08B2235C; a non-zero a1 is tail-called.
GT_FUNCTION(0x08B223ACu, set_linked_object, Word, (Game &game, Ptr<Object_0892B9DC> self, Ptr<Object_0892B9DC_1> value)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0892B9DC_1> old = pointer_cast<Object_0892B9DC_1>(self->mutex.channel.f4);
        Ptr<Object_0892B9DC_1> result = old;
        if (old != 0u) result = remove_object_node_locked(game, old, self);
        self->mutex.channel.f4 = pointer_cast<Object_08B34748_answer>(value);
        if (value == 0u) return result;
    }
    return append_object_node_locked(game, pointer_cast<Object_08B21AAC>(value), pointer_cast<Object_08A18764>(self));
}

GT_FUNCTION(0x08B2250Cu, Class_08CD9560_destroy_and_free, Void, (Game &game, Ptr<Object_08B21A98> self)) {
    self->method_table = methods_08CD9560;
    {
        GT_FRAME(0x10u);
        func_08B224BC(game, pointer_cast<Object_0892B9DC>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B22540u, Class_08CD9560_destroy, Word, (Game &game, Ptr<Object_08B21A98> self)) {
    self->method_table = methods_08CD9560;
    return func_08B224BC(game, pointer_cast<Object_0892B9DC>(self));
}

GT_FUNCTION(0x08B22550u, func_08B22550, Word, (Game &game, Ptr<Object_08B21A98> self)) {
    self->method_table = methods_08CD9560;
    return func_08B224BC(game, pointer_cast<Object_0892B9DC>(self));
}

// Class_08CC16C0_construct_2 with other constants:
GT_FUNCTION(0x08B22560u, func_08B22560, Void, (Game &game, Ptr<Object_08B21A98> self, u32 a1, u32 a2)) {
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08B222B0u, {self, a1, a2});
        self->method_table = methods_08CD9560;
    }
    func_08B21A98(game, self);
}

GT_FUNCTION(0x08B22594u, Class_08CD9560_construct, Void, (Game &game, Ptr<Object_08B21A98> self, Ptr<Object_08B22204_1> a1, Ptr<Object_0892B9DC_1> a2)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD9538_construct_4(game, pointer_cast<Object_0892B9DC>(self), a1, a2);
    }
    self->method_table = methods_08CD9560;
    if (0x08B21A98u != 0u) func_08B21A98(game, self);
}

GT_FUNCTION(0x08B225C8u, Class_08CD9560_construct_2, Void, (Game &game, Ptr<Object_08B21A98> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD9538_construct(game, pointer_cast<Object_0892B9DC>(self));
    }
    self->method_table = methods_08CD9560;
    if (0x08B21A98u != 0u) func_08B21A98(game, self);
}

// Class_08CD9560_construct_3 / Class_08CD9560_construct_2 / Class_08CD9560_construct(this): the base Class_08CD9538_construct / Class_08CD9538_construct / Class_08CD9538_construct_4,
// vtable 0x08CD9560, then func_08B21A98(this) (tail call).
GT_FUNCTION(0x08B225FCu, Class_08CD9560_construct_3, Void, (Game &game, Ptr<Object_08B21A98> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD9538_construct(game, pointer_cast<Object_0892B9DC>(self));
    }
    self->method_table = methods_08CD9560;
    if (0x08B21A98u != 0u) func_08B21A98(game, self);
}

// Class_08CD9588_call_entries_slot_c_locked(this): the virtual +0xC of every entry's object in the list at +0x30 (next at +0x8),
// under the mutex at +0x4.
GT_FUNCTION(0x08B22630u, Class_08CD9588_call_entries_slot_c_locked, Word, (Game &game, Ptr<Object_08B21AAC> self)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x4u);
        for (Ptr<Object_08B21AAC_node> node = pointer_cast<Object_08B21AAC_node>(self->light_mutex.channel.f4); node != 0u; node = node->next) {
            const Ptr<Object_08B21AAC_object> object = node->f0;
            call_pointer(game, object->method_table->fC, {object});
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x4u));
}

// --- 0x08B22894: advance a block list by copying 248-byte records (a0 = this) -------------------------------------------
// word(+0x64) null returns 0; the lock at +4 is taken with 0x08B344E0 and given back by the tail call 0x08B3457C. The
// iteration count is word(+0x4C); each pass over the node at +0x64 (its +0x18 differs from +0xC -> 0x08B24A60(node, 1))
// computes an address as word(node+0x10) + word(node+4) * word(node+0x14) and a source as word(+0x50) + word(+0x48) *
// word(+0x54) (both 32-bit signed madd) and copies 0xF8 bytes from the source to the address, then 0x08B21C74(address),
// 0x08B24A60(this+0x40, 1) and 0x08B24A8C(node, 1). The last address is stored at +0x60 and the previous one (or, with a
// single pass, word(node+0xC) >= 2 ? 0x08B24AB8(node, count-1) : the address) at +0x5C.
GT_FUNCTION(0x08B22894u, transfer_records_to_target_queue, Word, (Game &game, Ptr<Object_08B22894> self)) {
    const u32 lock = self + 4u;
    const Ptr<Object_08B242AC> info = address_of(self->f40);
    Ptr<Object_08B21C74> stored = 0u;
    Ptr<Object_08B21C74> last = 0u;
    {
        GT_FRAME(0x30u);
        if (self->f40.f24 == 0u) {
            return 0u;
        }
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 iterations = info->count;
        Ptr<Object_08B242AC> node = self->f40.f24;
        Ptr<Object_08B21C74> previous = 0u;
        u32 counter = 0u;
        while (counter != iterations) {
            if (node->capacity == node->count) advance_read_position(game, node, 1u);
            const Ptr<Object_08B21C74> destination = node->f10 +
                static_cast<u32>(static_cast<s32>(node->write_index) * static_cast<s32>(node->stride));
            const Ptr<Object_08B22894_source> source = info->f10 +
                static_cast<u32>(static_cast<s32>(info->read_index) * static_cast<s32>(info->stride));
            for (u32 offset = 0u; offset < 0xF0u; offset += 0x10u) {
                put(game, destination + offset, word(game, source + offset));
                put(game, destination + offset + 4u, word(game, source + offset + 4u));
                put(game, destination + offset + 8u, word(game, source + offset + 8u));
                put(game, destination + offset + 0xCu, word(game, source + offset + 0xCu));
            }
            destination->fF4 = source->fF4;
            destination->fF0 = source->fF0;
            cache_data_pointers(game, destination);
            advance_read_position(game, info, 1u);
            advance_write_position(game, node, 1u);
            ++counter;
            last = destination;
            if (iterations == counter) {
                stored = previous;
                break;
            }
            previous = destination;
        }
        if (previous == 0u && iterations == counter) {
            const u32 remaining = node->count;
            stored = remaining < 2u ? last : Ptr<Object_08B21C74>(get_item_address(game, node, remaining - 1u));
        }
        self->f40.f20 = last;
        self->f40.f1C = stored;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

GT_FUNCTION(0x08B22A3Cu, Class_08CD9588_construct, Word, (Game &game, Ptr<Object_08B21AAC> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD9588;
        LightMutex_create(game, address_of(self->light_mutex));
    }
    return Class_08CD95A0_construct(game, self + 0x2Cu);
}

// Class_08CD9588_construct_2(this): vtable 0x08CD9588, LightMutex_create(this + 4), then Class_08CD95A0_construct(this + 0x2C) (tail call).
GT_FUNCTION(0x08B22A74u, Class_08CD9588_construct_2, Void, (Game &game, Ptr<Object_08B21AAC> self)) {
    self->method_table = methods_08CD9588;
    {
        GT_FRAME(0x10u);
        (void)LightMutex_create(game, address_of(self->light_mutex));
    }
    Class_08CD95A0_construct(game, self + 44u);
}

GT_FUNCTION(0x08B22BF4u, func_08B22BF4, Void, (Game &)) {
}

GT_FUNCTION(0x08B22BFCu, func_08B22BFC, Void, (Game &)) {
}

// 0x08B22C3C: base 0x08B219B0(this); vtable at this, zero at +4 and +8; v0 = vtable.
GT_FUNCTION(0x08B22C3Cu, Class_08CD95C0_construct_2, Word, (Game &game, Ptr<Object_08B22C04> self)) {
    GT_FRAME(0x10u);
    func_08B219B0(game, address_of(self->method_table));
    self->method_table = methods_08CD95C0;
    self->f8 = 0u;
    self->f4 = 0u;
    return methods_08CD95C0;
}

// Class_08CD95C0_construct_3(this, a, b): func_08B219B0(this), +0x8 = b, vtable 0x08CD95C0, +0x4 = a.
GT_FUNCTION(0x08B22C74u, Class_08CD95C0_construct_3, Void, (Game &game, Ptr<Object_08B22C04> self, u32 a, u32 b)) {
    {
        GT_FRAME(0x10u);
        (void)func_08B219B0(game, address_of(self->method_table));
    }
    self->f8 = b;
    self->method_table = methods_08CD95C0;
    self->f4 = a;
}

// 0x08B22CC4: base constructor, then a2 at +8, the vtable at +0 and a1 at +4; v0 = the vtable.
GT_FUNCTION(0x08B22CC4u, Class_08CD95C0_construct_4, Word, (Game &game, Ptr<Object_08B22C04> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    func_08B219B0(game, address_of(self->method_table));
    self->f8 = second;
    self->method_table = methods_08CD95C0;
    self->f4 = first;
    return methods_08CD95C0;
}

GT_FUNCTION(0x08B22D14u, func_08B22D14, Word, (Game &game, Ptr<Object_08B22C04> self)) {
    self->method_table = methods_08CD95C0;
    return func_08B219C0(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B22D24u, Class_08CD95C0_destroy, Word, (Game &game, Ptr<Object_08B22C04> self)) {
    self->method_table = methods_08CD95C0;
    return func_08B219C0(game, address_of(self->method_table));
}

GT_FUNCTION(0x08B22D34u, Class_08CD95C0_destroy_and_free, Void, (Game &game, Ptr<Object_08B22C04> self)) {
    self->method_table = methods_08CD95C0;
    {
        GT_FRAME(0x10u);
        func_08B219C0(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// Virtual +0x10 of the object at +4, or 08B21A30 when there is none.
GT_FUNCTION(0x08B22D8Cu, call_inner_virtual_or_default, Word, (Game &game, Ptr<Object_08B22D8C> self)) {
    const Ptr<Object_08B22D8C_object> object = self->f4;
    if (object == 0u) {
        return func_08B21A30(game);
    }
    const Ptr<Object_08B22D8C_table> table = object->f0;
    const u32 target = table->f10;
    low_word_before(game, target);
    return call_pointer(game, target, {object}).v0;
}

GT_FUNCTION(0x08B22DB8u, func_08B22DB8, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase == 1u) {
        if (priority == 0xFFFFu) return Class_08CD0E18_construct(game, &g_remap_config, text_08CB53CC);
        return 0xFFFFu;
    }
    if (phase != 0u) return 1u;
    if (priority == 0xFFFFu) return Class_08CD0E18_destroy(game, &g_remap_config);
    return 0xFFFFu;
}

// build_remapped_packet(out, object, params) -> out: builds a derived state from object in two programs, then hands it to
// build_packet(out, object+2, values, bits, get_end_of_sized_block(object)). Values are 16-bit lists {+2 count, +4 values};
// bit arrays are {+2 tag, +4 bit count, +5 bits}. The flag get_system_config_member_value(0x08D68C74) picks bit 5 / 6 for targets 0xFE
// and 0xFF.
// Program params+0 (when present) fills a local value list (sp+0x24, cleared by gt_libc_memset) with words
// {op:4, source:8, target:8, channel:8}: the input (object's value `source`, or for op 4 the local `target`) is
// sign-extended at the channel's bit (params+8, 4-byte {bit, key table}) and mapped through the channel's key table
// (params+0xC, 8-byte {x0, x1, y0, y1} rows up to an all-zero row; the last row whose [x0, x1] holds the input wins:
// identity, constant, or linear with a rounding half span); ops 1/4 store, 2 add, 3 subtract the result, all of them
// extend the local count. Without it the object's own list is used.
// Program params+4 (when present) rewrites a local copy (sp+0) of the bit array func_08B21894 returns, with words
// {op:5, source:8, target:8, extra:8}: op 3 copies `extra` input bits; ops 1/2 clear/set the target bit; ops 4-9
// combine it (and, or, xor, and-not, or-not, xnor; the jump table at 0x08C93780) with an input bit, 10-15 with a local
// bit, 0x10-0x15 / 0x16-0x1B with "object / local value `source` lies within the range params+0x10[extra] (default
// 0x80..0xFF)". Every op extends the local bit count.
GT_FUNCTION(0x08B22E94u, build_remapped_packet, Void, (Game &game, u32 out, Ptr<Object_08B218A4> object, Ptr<Object_08B22E94_2> params)) {
    GT_FRAME(0xE0u);
    // The saved registers' slots: a local value list of more than 63 entries runs into them, and build_packet copies it all.
    const SavedAndReloaded saved(game, frame, {{16u, 0xB0u}, {17u, 0xB4u}, {18u, 0xB8u}, {19u, 0xBCu},
                                              {20u, 0xC0u}, {21u, 0xC4u}, {22u, 0xC8u}, {23u, 0xCCu},
                                              {30u, 0xD0u}, {31u, 0xD4u}});
    const u32 bits = frame.at(0u);
    const u32 locals = frame.at(0x24u);
    const Ptr<Object_08B215B8_2> values = address_of(object->f4);
    const auto value_of = [&](Ptr<Object_08B215B8_2> list, u32 index) { return s32(list->f4[index]); };
    const bool flag = get_system_config_member_value(game, pointer_cast<Object_08C19BEC>(&g_remap_config)) != 0u;
    Ptr<Object_08B215B8_2> used_values = values;
    if (Ptr<u32> command = params->command; command != 0u) {
        const Ptr<Object_08B22E94_channel> channels = params->channels;
        const Ptr<Object_08B22E94_keys> keys = params->keys;
        gt_libc_memset(game, locals, 0u, 0x82u);
        for (u32 op = *command; (op & 0xFu) != 0u; ++command, op = *command) {
            const u32 kind = op & 0xFu;
            const u32 source = (op >> 4) & 0xFFu;
            const u32 target = (op >> 12) & 0xFFu;
            const Ptr<Object_08B22E94_channel> channel = channels + ((op >> 20) & 0xFFu) * 4u;
            s32 input = 0;
            if (kind == 4u) {
                input = value_of(locals, target);
            } else if (source < u32(values->f2)) {
                input = value_of(values, source);
            }
            const s32 sign_bit = channel->sign_bit;
            if (static_cast<u32>(sign_bit) < 16u) {
                const s32 mask = 1 << sign_bit;
                if ((input & mask) != 0) input |= -mask;
            }
            s32 output = 0;
            for (Ptr<Object_08B22E94_keys> row = keys + static_cast<u32>(channel->f2) * 8u;; ++row) {
                const s32 x0 = row->x0;
                const s32 x1 = row->x1;
                const s32 y0 = row->y0;
                const s32 y1 = row->y1;
                if ((x0 | x1 | y0 | y1) == 0) break;
                if (input < x0 || x1 < input) continue;
                if (x0 == y0 && x1 == y1) {
                    output = input;
                } else if (y0 == y1) {
                    output = y1;
                } else {
                    const s32 span = x1 - x0;
                    const u32 scaled = static_cast<u32>(span >> 1) +
                                       static_cast<u32>(y1 - y0) * static_cast<u32>(input - x0);
                    output = y0 + quotient(signed_of(scaled), span);
                }
            }
            const Ptr<u16> slot = locals + 4u + target * 2u;
            if (kind == 1u || kind == 4u) {
                *slot = static_cast<u32>(output);
            } else if (kind == 2u) {
                *slot += static_cast<u32>(output);
            } else if (kind == 3u) {
                *slot -= static_cast<u32>(output);
            }
            if (target >= u16_at(game, locals + 2u)) put16(game, locals + 2u, target + 1u);
        }
        used_values = locals;
    }
    Ptr<u32> program = params->program;
    const Ptr<Object_08B215B8_3> input_bits = func_08B21894(game, pointer_cast<Object_08B21894>(object));
    const Ptr<Object_08B22E94_ranges> ranges = params->ranges;
    Ptr<Object_08B215B8_3> used_bits = input_bits;
    if (program != 0u) {
        for (u32 offset = 0u; offset < 0x24u; offset += 4u) put(game, bits + offset, 0u);
        put16(game, bits + 2u, input_bits->f2);
        for (u32 op = *program; (op & 0x1Fu) != 0u; ++program, op = *program) {
            const u32 kind = op & 0x1Fu;
            const u32 source = (op >> 8) & 0xFFu;
            u32 target = (op >> 16) & 0xFFu;
            const u32 extra = op >> 24;
            if (kind == 3u) {
                const u32 input_count = input_bits->bit_count;
                for (u32 step = 0u; step < extra; ++step) {
                    const u32 from = source + step;
                    const u32 to = target + step;
                    const u32 bit = from < input_count ? (u8_at(game, input_bits + 5u + (from >> 3)) >> (from & 7u)) & 1u : 0u;
                    const Ptr<u8> cell = bits + 5u + (to >> 3);
                    *cell = (u32(*cell) & ~(1u << (to & 7u))) | (bit << (to & 7u));
                    if (to >= u8_at(game, bits + 4u)) put8(game, bits + 4u, to + 1u);
                }
                continue;
            }
            Ptr<u8> cell = bits + 5u + (target >> 3);
            u32 bit = target & 7u;
            if (target == 0xFEu || target == 0xFFu) {
                target = (target == 0xFEu) == flag ? 6u : 5u;
                cell = bits + 5u;
                bit = target;
            }
            const u32 count = u8_at(game, bits + 4u);
            u32 operation;
            u32 operand = 0u;
            if (kind == 1u) {
                operation = 4u;
            } else if (kind == 2u) {
                operation = 5u;
                operand = 1u;
            } else if (kind < 0x10u) {
                const Ptr<Object_08B215B8_3> array = kind < 0xAu ? input_bits : Ptr<Object_08B215B8_3>(bits);
                operation = kind < 0xAu ? kind : kind - 6u;
                // the shifted byte, unmasked: only its bit 0 survives the operation
                if (source < u32(array->bit_count)) operand = u8_at(game, array + 5u + (source >> 3)) >> (source & 7u);
            } else {
                const Ptr<Object_08B215B8_2> list = kind < 0x16u ? values : Ptr<Object_08B215B8_2>(locals);
                operation = kind < 0x16u ? kind - 0xCu : kind - 0x12u;
                if (source < u32(list->f2)) {
                    const s32 value = value_of(list, source);
                    const s32 low = ranges != 0u ? s32(ranges[extra].f0) : 0x80;
                    const s32 high = ranges != 0u ? s32(ranges[extra].f2) : 0xFF;
                    operand = low <= value && value <= high ? 1u : 0u;
                }
            }
            const u32 old = *cell;
            u32 current = old >> bit;
            switch (operation) {
            case 4u: current &= operand; break;
            case 5u: current |= operand; break;
            case 6u: current ^= operand; break;
            case 7u: current &= ~operand; break;
            case 8u: current |= ~operand; break;
            case 9u: current ^= ~operand; break;
            default: break;
            }
            const u32 mask = 1u << bit;
            *cell = (current & 1u) != 0u ? old | mask : old & ~mask;
            if (target >= count) put8(game, bits + 4u, target + 1u);
        }
        used_bits = bits;
    }
    const u32 tag = object->tag;
    const Ptr<Object_08B215B8_4> extra = get_end_of_sized_block(game, object);
    build_packet(game, out, tag, used_values, used_bits, extra);
}

// skip_leading_slashes(path) -> path past its leading '/' characters; find_component_end(path) -> the next '/' or
// the terminator.
GT_FUNCTION(0x08B23778u, skip_leading_slashes, Word, (Game &game, u32 p)) {
    while (u32(*Ptr<u8>{p}) == '/') ++p;
    return p;
}

GT_FUNCTION(0x08B237A0u, find_component_end, Word, (Game &game, u32 p)) {
    const u32 first = *Ptr<u8>{p};
    if (first != 0u && first != '/') {
        ++p;
        while (*Ptr<u8>{p} != 0u && u32(*Ptr<u8>{p}) != '/') ++p;
    }
    return p;
}

// skip_common_path_components(a, b) -> the rest of path b after the leading components it shares with path a (components
// split by skip_leading_slashes / find_component_end, compared with compare_string_prefix); b itself when a is null.
GT_FUNCTION(0x08B237D8u, skip_common_path_components, Word, (Game &game, Ptr<u8> a, Ptr<u8> b)) {
    if (a == 0u) {
        return b;
    }
    u32 q;
    {
        GT_FRAME(0x20u);
        Ptr<u8> p = skip_leading_slashes(game, a);
        q = skip_leading_slashes(game, b);
        while (*p != 0u) {
            const Ptr<u8> p_end = find_component_end(game, p);
            const Ptr<u8> q_end = find_component_end(game, q);
            if (p_end - p != q_end - q || compare_string_prefix(game, p, q, p_end - p) != 0u) break;
            p = skip_leading_slashes(game, p_end);
            q = skip_leading_slashes(game, q_end);
        }
    }
    return skip_leading_slashes(game, q);
}

// Appends the components of `path` to the buffer object {+0 data, +4 end, +8 position} (remaining = [4] - [8]): with a null data pointer or no room nothing
// is done. Slashes in `path` are collapsed: skip_leading_slashes skips them and find_component_end finds the end of a component. `need_slash` starts as "path begins
// with '/'"; each component is preceded by a '/' when `need_slash`, then at most `room` (the remaining room - 1) bytes are copied with libc_strncpy
// (strncpy). The loop ends when the path is used up or no room is left; the data gets its zero byte and the function ends in the tail jump
// terminate_and_update_length(buffer). Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only
// review): `if (end == 0u || capacity == 0u) {`; `u32 need_slash = (sext8(byte_u(rt, path)) ^ 0x2Fu) == 0u ? 1u : 0u;`; `if (sext8(byte_u(rt, component)) ==
// 0u) {`; `if (signed_of(room) > 0) {`; `if (length == 0u) break;`; `if (fits) {`; `if (!(signed_of(room) > 0)) break;`.
GT_FUNCTION(0x08B23928u, copy_normalized_path, Void, (Game &game, Ptr<Object_08B1262C> buffer, Ptr<u8> path)) {
    GT_FRAME(0x20u);
    const u32 capacity = buffer->capacity - buffer->length;
    Ptr<u8> end = buffer->buffer;
    if (end == 0u || capacity == 0u) {
        return;
    }
    u32 need_slash = (static_cast<u32>(static_cast<s32>(static_cast<s8>(*path))) ^ 0x2Fu) == 0u ? 1u : 0u;
    u32 room = capacity - 1u;
    Ptr<u8> component = skip_leading_slashes(game, path);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(*component))) == 0u) {
        *end = 0u;
        terminate_and_update_length(game, buffer);
        return;
    }
    if (signed_of(room) > 0) {
        for (;;) {
            const Ptr<u8> component_end = find_component_end(game, component);
            const u32 length = component_end - component;
            if (length == 0u) break;
            bool fits = signed_of(length) < signed_of(room);
            if (need_slash != 0u) {
                *end = 0x2Fu;
                --room;
                ++end;
                fits = signed_of(length) < signed_of(room);
            }
            u32 count;
            if (fits) {
                count = length;
                room -= length;
            } else {
                count = room;
                room = 0u;
            }
            libc_strncpy(game, end, component, count);
            end += count;
            component = skip_leading_slashes(game, component_end);
            need_slash = 1u;
            if (static_cast<u32>(static_cast<s32>(static_cast<s8>(*component))) == 0u) break;
            if (!(signed_of(room) > 0)) break;
        }
    }
    *end = 0u;
    terminate_and_update_length(game, buffer);
}

// Appends the '/'-separated components of `text` to the string described by `obj` (data pointer at +0, capacity at +4, length at +8).
// Nothing happens when the data pointer plus the length is zero or the capacity equals the length. Otherwise there is room for capacity - length - 1 bytes:
// gt_libc_strlen gives the length of what is there, then for each component (find_component_end finds its end, skip_leading_slashes skips to the next one)
// a '/' and as many bytes as fit are copied with libc_strncpy (strncpy); the string is closed with a zero byte and `obj` goes to terminate_and_update_length.
GT_FUNCTION(0x08B23A70u, append_path_components, Void, (Game &game, Ptr<Object_08B1262C> obj, Ptr<u8> text)) {
    GT_FRAME(0x20u);
    const u32 used = obj->length;
    const Ptr<u8> data = obj->buffer;
    const u32 capacity = obj->capacity;
    Ptr<u8> end = address_of(data[used]);
    if (end == 0u) {
        return;
    }
    const u32 room = capacity - used;
    if (room == 0u) {
        return;
    }
    s32 remaining = signed_of(room - 1u);
    Ptr<u8> component = skip_leading_slashes(game, text);
    const u32 existing = gt_libc_strlen(game, end);
    end += existing;
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(*component))) != 0u && remaining > 0) {
        for (;;) {
            const Ptr<u8> component_end = find_component_end(game, component);
            const s32 after_slash = remaining - 1;
            const s32 length = signed_of(component_end - component);
            if (length == 0) {
                break;
            }
            const bool fits = length < after_slash;
            const Ptr<u8> destination = address_of(end[1u]);
            *end = 0x2Fu;  // '/'
            u32 count = static_cast<u32>(after_slash);
            remaining = 0;
            if (fits) {
                count = static_cast<u32>(length);
                remaining = after_slash - length;
            }
            libc_strncpy(game, destination, component, count);
            component = skip_leading_slashes(game, component_end);
            end = address_of(destination[count]);
            if (static_cast<u32>(static_cast<s32>(static_cast<s8>(*component))) == 0u) break;
            if (!(remaining > 0)) break;
        }
    }
    *end = 0u;
    terminate_and_update_length(game, obj);
}

// Sets the vtable at self and calls 0x08B1FA64(0x08D68C8C, self + 0x2C) and 0x08B28DC4(self + 4), then tail-calls
// 0x08B64654(self).
GT_FUNCTION(0x08B23BA8u, Class_08CD95E0_destroy_and_free, Void, (Game &game, Ptr<Object_08B23BA8> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD95E0;
        remove_node_locked(game, &g_static_list_node, self + 0x2Cu);
        LightMutex_delete_mutex(game, self + 4u);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08B23F3Cu, construct_or_destroy_static_list_2, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return Class_08CD95F0_construct(game, pointer_cast<u32>(&g_static_list_node));
        return 0xFFFFu;
    }
    if (phase != 0u || priority != 0xFFFFu) return 0xFFFFu;
    g_static_list_node->method_table = methods_08CD95F0;
    return destroy_class_base_with_light_mutex(game, &g_static_list_node);
}

// 1 when the components of `prefix` are the leading components of `path`, else 0. Both must be non-null and `prefix` must start with '/'.
// gt_libc_strlen gives the lengths: a prefix of length 1 matches at once, a path shorter than the prefix does not.
// Then skip_leading_slashes skips slashes and find_component_end finds the end of a component; each pair of components must have the same length and an equal
// compare_string_prefix (strncmp). A prefix with nothing left after skipping the slashes answers 1.
GT_FUNCTION(0x08B23FA0u, is_path_prefix, Word, (Game &game, Ptr<u8> prefix, Ptr<u8> path)) {
    GT_FRAME(0x20u);
    if (prefix == 0u || path == 0u || static_cast<u32>(static_cast<s32>(static_cast<s8>(*prefix))) != 0x2Fu) {
        return 0u;
    }
    const u32 prefix_length = gt_libc_strlen(game, prefix);
    const u32 path_length = gt_libc_strlen(game, path);
    if (prefix_length == 1u) {
        return 1u;
    }
    if (path_length < prefix_length) {
        return 0u;
    }
    prefix = skip_leading_slashes(game, prefix);
    path = skip_leading_slashes(game, path);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(*prefix))) == 0u) {
        return 1u;
    }
    do {
        const Ptr<u8> prefix_end = find_component_end(game, prefix);
        const Ptr<u8> path_end = find_component_end(game, path);
        const u32 prefix_part = prefix_end - prefix;
        const u32 path_part = path_end - path;
        if (prefix_part != path_part) {
            return 0u;
        }
        if (compare_string_prefix(game, prefix, path, prefix_part) != 0u) {
            return 0u;
        }
        prefix = skip_leading_slashes(game, prefix_end);
        path = skip_leading_slashes(game, path_end);
    } while (static_cast<u32>(static_cast<s32>(static_cast<s8>(*prefix))) != 0u);
    return 1u;
}

} // namespace gt::game
