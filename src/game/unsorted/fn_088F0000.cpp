// Functions from 088F0000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/lights.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/transforms.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// Stores byte value at index a1 of the array at +0xD4 when in range, then 088EFC00.
GT_FUNCTION(0x088F0004u, Class_08CC3A50_set_value_at_index, Void, (Game &game, Ptr<Object_088DB5CC_1> self, s32 index, u32 value)) {
    if (index < 0) return;
    if (!(index < static_cast<s32>(word(game, self + 0xD8u)))) {
        return;
    }
    const Ptr<u8> at = word(game, self + 0xD4u) + static_cast<u32>(index);
    *at = static_cast<u8>(value);
    update_flag_bit(game, self, static_cast<u32>(index));
}

// Signed byte at index a1 of the array at +0xD4; 0 out of range.
GT_FUNCTION(0x088F0034u, Class_08CC3A50_get_flag_byte, Word, (Game &game, Ptr<Object_088DB5CC_1> self, s32 index)) {
    u32 value = 0u;
    if (index >= 0 && index < static_cast<s32>(word(game, self + 0xD8u))) {
        const Ptr<s8> at = word(game, self + 0xD4u) + static_cast<u32>(index);
        value = static_cast<u32>(*at);
    }
    return value;
}

// 0x088F0064 (self = a0, value = read_cursor): the description reader. `value` goes into a frame word handed to read_description_byte_returning_reader /
// read_description_byte_void / read_four_bytes_2 together with the four bytes of self + 0xC8, and the byte at self + 0xC9 is copied to
// self + 0xB7. read_four_bytes_2 then leaves a count in the frame's second word: for each of that many 0x54-byte slots of the
// table at self + 0xCC's word +0 (or the frame's 0xC word when the index is past that table's word +4) func_088F1278 runs
// on (slot, value); for each of that many 8-byte slots of the same table's word +8 (past its word +0xC it is the frame
// word again) func_088F0FAC runs on (slot, value); and for each of that many bytes of the table at self + 0xD4 (past its
// word +0x4 it is the frame base) read_description_byte_void runs and update_flag_bit(self, index) follows. v0 is zero when the loops
// run, else the count call's answer.
GT_FUNCTION(0x088F0064u, Class_08CC3A50_read_description, Word, (Game &game, Ptr<Object_088DB5CC_1> self, u32 read_cursor)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, value, 4u);
    GT_LOCAL(Object_088F1268, scratch, 0xCu);
    value = read_cursor;
    read_description_byte_returning_reader(game, address_of(value), self + 0xC8u);
    const u32 answer = read_description_byte_returning_reader(game, address_of(value), self + 0xC9u);
    const u32 carried = read_description_byte_returning_reader(game, answer, self + 0xCAu);
    (void)carried;
    const u32 flag = self->fC9;
    self->state.f1 = flag;
    read_description_byte_void(game, address_of(value), self + 0xCBu);
    const u32 result = read_four_bytes_2(game, address_of(value), frame.at(8u));
    if (word(game, frame.at(8u)) == 0u) return result;
    u32 count = word(game, frame.at(8u));
    u32 index = 0u;
    u32 offset = 0u;
    while (index < count) {
        const Ptr<Object_088EFA1C_pairs> table = word(game, self + 0xCCu);
        if (index < table->count) {
            func_088F1278(game, table->records + offset, address_of(value));
        } else {
            reset_reader_scratch_record(game, &scratch);
            func_088F1278(game, pointer_cast<Object_088F1278>(&scratch), address_of(value));
        }
        index += 1u;
        offset += 0x54u;
        count = word(game, frame.at(8u));
    }
    if (count != 0u) {
        index = 0u;
        for (;;) {
            const Ptr<Object_088EFA1C_pairs> table = word(game, self + 0xCCu);
            const u32 step = index << 3;
            if (index < table->pair_count) {
                func_088F0FAC(game, table->pairs + step, address_of(value));
            } else {
                func_088F0EF4(game, pointer_cast<Object_088F0EF4>(&scratch));
                func_088F0FAC(game, pointer_cast<Object_088BA534_1>(&scratch), address_of(value));
            }
            index += 1u;
            count = word(game, frame.at(8u));
            if (index >= count) break;
        }
    }
    if (count != 0u) {
        index = 0u;
        do {
            if (index < word(game, self + 0xD8u)) {
                read_description_byte_void(game, address_of(value), word(game, self + 0xD4u) + index);
                update_flag_bit(game, self, index);
            } else {
                read_description_byte_void(game, address_of(value), frame.at(0u));
            }
            index += 1u;
            count = word(game, frame.at(8u));
        } while (index < count);
    }
    return 0u;
}

// Calls 088F0F4C on element a1 (8 bytes) of the list at +0xCC; 0.0 out of range.
GT_FUNCTION(0x088F021Cu, Class_08CC3A50_get_entry_seconds, Float, (Game &game, Ptr<Object_088DB5CC_1> self, s32 index)) {
    if (index < 0) {
        return 0.0f;
    }
    const Ptr<Object_088EFA1C_pairs> list = word(game, self + 0xCCu);
    const bool inside = index < static_cast<s32>(list->pair_count);
    if (!inside) {
        return 0.0f;
    }
    return convert_ticks_to_seconds(game, address_of(list->pairs[index].f0));
}

// Class_08CC3A50_reset_entry_by_index(this, i): for a valid entry i of the table (+0xCC: 84-byte entries, count +0x4),
// reset_elements_and_record on it, then func_088F0F08 on its 8-byte companion (+0x8).
GT_FUNCTION(0x088F0534u, Class_08CC3A50_reset_entry_by_index, Void, (Game &game, Ptr<Object_088DB5CC_1> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    if (i < 0) return;
    const Ptr<Object_088EFA1C_pairs> table = word(game, self + 204u);
    if (!(i < static_cast<s32>(table->count))) return;
    const auto index = static_cast<u32>(i);
    {
        GT_FRAME(0x10u);
        (void)reset_elements_and_record(game, table->records + index * 84u);
    }
    func_088F0F08(game, word(game, word(game, self + 204u) + 8u) + (index << 3));
}

// 0x088F05BC: refuses until the seven pointers at +4..+0x1C, the flag byte at +0x24 and the word at +0xE8 are all set;
// then walks the index pairs at +0xDC..+0xE4 twice, once to hand each table record (84 bytes) to 0x088F187C and once to
// expand it through 0x088F13A4 (count) / 0x088EFD54 (per entry).
GT_FUNCTION(0x088F05BCu, Class_08CC3A50_process_listed_records, Void, (Game &game, Ptr<Object_088DB5CC_1> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08865F04_2> first = self->record_list.vehicle;
    if (first == 0u) return;
    if (self->record_list.watcher == 0u) return;
    if (self->record_list.f8 == 0u) return;
    if (self->record_list.fC == 0u) return;
    if (self->record_list.table == 0u) return;
    if (self->record_list.part == 0u) return;
    if (self->record_list.f18 == 0u) return;
    if (self->list.f0 == 0u) return;
    if (self->flags == 0u) return;
    if (is_busy(game, first) != 0u) return;
    if (func_088DAA84(game, first) == 0u) return;
    for (Ptr<u16> pair_value = self->begin; pair_value != self->end; ++pair_value) {
        const u32 index = static_cast<u32>(s16(*pair_value));
        const Ptr<Object_088F1268> record = word(game, word(game, self + 0xCCu)) + 84u * index;
        func_088F187C(game, record, address_of(self->record_list), index);
    }
    Ptr<u16> pair_value = self->begin;
    if (pair_value == self->end) return;
    do {
        const u32 index = static_cast<u32>(s16(*pair_value));
        const Ptr<Object_088F1268> record = word(game, word(game, self + 0xCCu)) + 84u * index;
        const u32 flag = static_cast<u32>(s8_at(game, word(game, self + 0xD4u) + index));
        const u32 entries = update_element_flag(game, pointer_cast<Object_088F1098>(record), address_of(self->record_list), index, flag);
        if (entries != 0u) {
            for (u32 i = 0; i != entries; ++i) {
                const Ptr<Object_088F05BC_at_> at = word(game, word(game, self + 0xCCu)) + 84u * index + 4u + 8u * i;
                update_element_by_threshold(game, self, at->f4, at->f0, index);
            }
        }
        const Ptr<u16> end = self->end;
        ++pair_value;
        if (pair_value == end) break;
    } while (true);
}

// Static initialiser: byte-swapped defaults (100, 500, 250) into a global block.
GT_FUNCTION(0x088F0794u, init_default_values, Word, (Game &game, u32 construct, u32 priority)) {
    if (construct != 1u) {
        return 0u;
    }
    if (priority != 0xFFFFu) {
        return 0xFFFFu;
    }
    const auto swapped = [](u32 value) { return ((value & 0x00FF00FFu) << 8u) | ((value >> 8u) & 0x00FF00FFu); };
    const u16 zero = static_cast<u16>(swapped(0u));
    const u16 hundred = static_cast<u16>(swapped(100u));
    const u16 fiveHundred = static_cast<u16>(swapped(500u));
    const u16 twoFifty = static_cast<u16>(swapped(250u));
    g_08CDD652 = fiveHundred;
    g_08CDD66A = hundred;
    g_08CDD6B6 = twoFifty;
    g_08CDD6D8 = zero;
    g_08CDD656 = zero;
    g_08CDD65C = zero;
    g_08CDD65E = hundred;
    g_08CDD662 = zero;
    g_08CDD664 = hundred;
    g_08CDD668 = zero;
    g_08CDD6BE = zero;
    g_08CDD6C0 = zero;
    g_08CDD6C4 = zero;
    g_08CDD6C6 = zero;
    g_08CDD6CC = zero;
    g_08CDD6D2 = zero;
    g_08CDD6D4 = zero;
    g_08CDD6D6 = zero;
    return 0x08CE0000u;
}

// Copies a three-word source into the object, registers its callbacks and builds its item ranges.
GT_FUNCTION(0x088F0868u, Class_08CC3A50_initialize_from_source, Word, (Game &game, Ptr<Object_088DB5CC_1> self, Ptr<Object_088F0868_1> source)) {
    u64 both_2 = 0u;
    u64 both = 0u;
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08BB8760_2, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32[4], local_8, 8u);
    const Ptr<Object_08BB8758_result> list = address_of(self->list);
    const Ptr<Object_088F024C_1> head = address_of(self->record_list);
    const Ptr<Object_088EF814> part = address_of(self->state);
    self->record_list.vehicle = source->vehicle;
    head->watcher = source->watcher;
    const u32 third = source->f8;
    head->fC = 0u;
    head->f8 = third;
    self->f20 = 0u;
    self->fC4 = 0u;
    copy_default_table(game, list);
    func_088EF8B0(game, address_of(part->f0));
    self->fC9 = self->state.f1;
    head->table = list;
    head->part = part;
    head->f18 = self;
    {
        const Ptr<Object_088EFA1C_pairs> table = word(game, self + 0xCCu);
        const u32 count = table->count;
        const Ptr<Object_088F1268> begin = table->records;
        put(game, frame.at(0x18u), 0x088F1308u);
        put(game, frame.at(0x1Cu), 0u);
        both = call_record_member_function(game, begin, begin + count * 84u, frame.at(0x18u));
    }
    {
        const u32 first_low = static_cast<u32>(both);
        const u32 first_high = static_cast<u32>(both >> 32);
        const Ptr<Object_088EFA1C_pairs> table = word(game, self + 0xCCu);
        put(game, frame.at(0x20u), first_low);
        put(game, frame.at(0x30u), first_low);
        put(game, frame.at(0x24u), first_high);
        put(game, frame.at(0x34u), first_high);
        const u32 count = table->pair_count;
        const Ptr<Object_088F0EF4> begin = table->pairs;
        local_8[0] = 0x088F0F1Cu;
        local_8[1] = 0u;
        both_2 = call_pair_member_function(game, begin, begin + count * 8u, address_of(local_8[0]));
    }
    {
        const u32 second_low = static_cast<u32>(both_2);
        const u32 second_high = static_cast<u32>(both_2 >> 32);
        const Ptr<s8> begin = word(game, self + 0xD4u);
        const u32 count = word(game, self + 0xD8u);
        local_8[2] = second_low;
        local_8[3] = second_high;
        put(game, frame.at(0x30u), second_low);
        put(game, frame.at(0x34u), second_high);
        local_4 = 0u;
        func_08BB88EC(game, begin, begin + count, &local_4);
    }
    const u32 count = self->count;
    const Ptr<u16> begin = self->begin;
    self->flags = 0u;
    local_0.f0 = 0xFFFFFFFFu;
    fill_halfword_range_2(game, begin, begin + count * 2u, &local_0);
    const Ptr<u16> cursor = self->begin;
    self->end = cursor;
    return cursor;
}

// Class_08CC3A50_append_unique_index(this, x): for 0 <= x < +0xE0, appends x as a half to the list +0xDC..+0xE4 unless
// find_halfword_2 finds it there already.
GT_FUNCTION(0x088F09C0u, Class_08CC3A50_append_unique_index, Void, (Game &game, Ptr<Object_088DB5CC_1> self, u32 x)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = x;
    if (static_cast<s32>(x) < 0 || !(static_cast<s32>(x) < static_cast<s32>(self->count))) return;
    const Ptr<u16> end = self->end;
    const Ptr<Object_08BB890C_result> found = find_halfword_2(game, self->begin, end, address_of(local_0));
    if (found != self->end) return;
    found->f0 = local_0;
    self->end = address_of(found->f2);
}

// Resets the object at self: vtable, releases the two owned sub-objects (+0xDC, +0xD4) through operator_delete_array, releases
// the handler at +0xCC through its vtable slot 0, finishes with func_088AFB14(self + 0xBC) and the final vtable.
GT_FUNCTION(0x088F0A20u, destroy_owned_arrays_and_handler, Word, (Game &game, Ptr<Object_088F0A20> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC3A50;
    const u32 first = self->fDC;
    if (first != 0u) {
        operator_delete_array(game, first);
    }
    self->fE0 = 0u;
    const u32 second = self->fD4;
    self->fDC = 0u;
    if (second != 0u) {
        operator_delete_array(game, second);
    }
    self->fD8 = 0u;
    self->fD4 = 0u;
    const Ptr<Object_088F0A20_handler> handler = self->handler;
    if (handler != 0u) {
        const Ptr<u32> vtable = handler->method_table;
        call_pointer(game, *vtable, {handler, self->fCC});
        self->handler = 0u;
        self->fCC = 0u;
    }
    func_088AFB14(game, address_of(self->fBC));
    self->method_table = methods_08CC3AA8;
    return methods_08CC3AA8;
}

GT_FUNCTION(0x088F0ED8u, func_088F0ED8, Word, (Game &)) {
    return 8u;
}

// func_088F0F08 with other constants:
GT_FUNCTION(0x088F0EE0u, func_088F0EE0, Void, (Game &game, u32 self)) {
    for (const u32 offset : {6u, 0u, 2u, 4u}) put16(game, self + offset, 0u);
}

GT_FUNCTION(0x088F0EF4u, func_088F0EF4, Void, (Game &game, Ptr<Object_088F0EF4> self)) {
    for (const u32 offset : {6u, 0u, 2u, 4u}) put16(game, self + offset, 0u);
}

// func_088F0F08(this): the four halfwords +0x6, +0x0, +0x2, +0x4 = 0.
GT_FUNCTION(0x088F0F08u, func_088F0F08, Void, (Game &game, Ptr<Object_088F0EF4> self)) {
    for (const u32 offset : {6u, 0u, 2u, 4u}) put16(game, self + offset, 0u);
}

GT_FUNCTION(0x088F0F1Cu, func_088F0F1C, Void, (Game &game, Ptr<Object_088F0EF4> self)) {
    func_088F0F08(game, self);
}

GT_FUNCTION(0x088F0F9Cu, func_088F0F9C, Void, (Game &game, Ptr<Object_088F0EF4> source, u32 stream)) {
    write_eight_bytes_2(game, stream, source);
}

GT_FUNCTION(0x088F0FACu, func_088F0FAC, Void, (Game &game, Ptr<Object_088BA534_1> slot, u32 read_cursor)) {
    read_eight_bytes_3(game, read_cursor, slot);
}

GT_FUNCTION(0x088F0FBCu, clear_record_set_sentinel_halfwords, Word, (Game &game, Ptr<u8> self)) {
    GT_FRAME(0x10u);
    const u32 result = gt_libc_memset(game, self, 0u, 0x40u);
    for (const u32 offset : {0x34u, 0x1Cu, 0x1Eu}) put16(game, self + offset, 0xFFFFu);
    return result;
}

GT_FUNCTION(0x088F0FF8u, func_088F0FF8, Word, (Game &)) {
    return 64u;
}

// Reads two signed halves into the outputs that are given and returns a byte.
GT_FUNCTION(0x088F1170u, get_two_values_and_byte, Word, (Game &game, Ptr<Object_088F1170> self, Ptr<u32> first, Ptr<u32> second)) {
    if (first != 0u) *first = static_cast<u32>(self->f44);
    if (second != 0u) *second = static_cast<u32>(self->f46);
    return self->f4A;
}

// Returns the signed byte at +0x4E and, when asked, the low bit of +0x4F.
GT_FUNCTION(0x088F1198u, get_byte_and_flag, Word, (Game &game, Ptr<Object_088F1198> self, Ptr<u32> flag_out)) {
    if (flag_out != 0u) *flag_out = self->f4F & 1u;
    return static_cast<u32>(self->f4E);
}

// 0x088F11B4 (a0 = object, a1 = source; returns a float in f0): f0 = 0; the word at source+4 is the item. When it is set:
// 0x088C50B8(out, item, 6) fills the block at out (sp); the index is object.+0x30 (halfword) - 1 when that is >= 0, else
// word(out) - 1; f0 = |float at 0x088C50C4(out, index) + 0x18|.
GT_FUNCTION(0x088F11B4u, get_item_entry_magnitude, Float, (Game &game, Ptr<Object_088F11B4> self, Ptr<Object_088F11B4_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_088C50B8, out, 0u);
    const u32 item = source->item;
    if (item != 0u) {
        func_088C50B8(game, &out, item, 6u);
        s32 index = self->item_count - 1;
        if (index < 0) index = static_cast<s32>(out.count) - 1;
        const Ptr<Object_088F11B4_entry> entry = func_088C50C4(game, pointer_cast<Object_088C50C4>(&out), static_cast<u32>(index));
        return std::fabs(float(entry->magnitude));
    }
    return 0.0f;
}

GT_FUNCTION(0x088F1268u, func_088F1268, Void, (Game &game, Ptr<Object_088F1268> self, u32 stream)) {
    write_64_bytes(game, stream, address_of(self->follow_state));
}

GT_FUNCTION(0x088F1278u, func_088F1278, Void, (Game &game, Ptr<Object_088F1278> self, u32 read_cursor)) {
    read_64_bytes(game, read_cursor, address_of(self->f14));
}

// reset_elements_and_record(this): clear_and_visit_elements(this), then clear_record_set_sentinel_halfwords(this + 0x14) (tail call).
GT_FUNCTION(0x088F12E0u, reset_elements_and_record, Word, (Game &game, Ptr<Object_088F1268> self)) {
    {
        GT_FRAME(0x10u);
        (void)clear_and_visit_elements(game, pointer_cast<Object_088F1288>(self));
    }
    return clear_record_set_sentinel_halfwords(game, address_of(self->follow_state.f0));
}

GT_FUNCTION(0x088F1308u, func_088F1308, Word, (Game &game, Ptr<Object_088F1268> self)) {
    return reset_elements_and_record(game, self);
}

GT_FUNCTION(0x088F1310u, reset_reader_scratch_record, Void, (Game &game, Ptr<Object_088F1268> self)) {
    {
        GT_FRAME(0x10u);
        for (u32 offset = 4u; offset < 0x14u; offset += 4u) put(game, self + offset, 0u);
        clear_record_set_sentinel_halfwords(game, address_of(self->follow_state.f0));
    }
    func_088F1308(game, self);
}

// 0x088F1358 (a0 = object): r = 0x088EF910(object+0x18); r < 5 gives 0, else 0x088EF918(object+0x18) == 0 gives 1.
GT_FUNCTION(0x088F1358u, func_088F1358, Word, (Game &game, Ptr<Object_088F1358> self)) {
    GT_FRAME(0x10u);
    const u32 r = func_088EF910(game, self->f18);
    u32 result = 0u;
    if (r >= 5u) {  // sltiu: r below 5 leaves the result 0
        const u32 s = func_088EF918(game, self->f18);
        result = (s == 0u) ? 1u : 0u;
    }
    return result;
}

GT_FUNCTION(0x088F187Cu, func_088F187C, Void, (Game &game, Ptr<Object_088F1268> self, Ptr<Object_088F024C_1> holder, u32 key)) {
    update_follow_state(game, address_of(self->follow_state), holder, key);
}

// reset_reader_scratch_record with other constants:
GT_FUNCTION(0x088F1884u, reset_fields_2, Word, (Game &game, Ptr<Object_088F1268> self)) {
    {
        GT_FRAME(0x10u);
        for (u32 offset = 4u; offset < 0x14u; offset += 4u) put(game, self + offset, 0u);
        clear_record_set_sentinel_halfwords(game, address_of(self->follow_state.f0));
    }
    return func_088F1308(game, self);
}

// write_bytes_and_advance_2(cursor, source, size) -> as write_bytes_and_advance (the same byte writer).
GT_FUNCTION(0x088F18CCu, write_bytes_and_advance_2, Void, (Game &game, Ptr<Object_088F18CC> cursor, Ptr<Object_088F18CC_1> source, u32 size)) {
    const Ptr<Object_088F18CC_at_> at = cursor->f0;
    const auto put_word = [&](Ptr<u8> to, u32 value) {
        for (u32 i = 0u; i < 4u; ++i) to[i] = static_cast<u8>(static_cast<u8>((value >> (i * 8u))));
    };
    switch (size) {
    case 1u:
        at->f0 = u8_at(game, source);
        break;
    case 2u: {
        const u32 value = u16_at(game, source);
        at->f1 = static_cast<u8>(static_cast<u8>((value >> 8)));
        at->f0 = static_cast<u8>(static_cast<u8>(value));
        break;
    }
    case 4u:
        put_word(address_of(at->f0), source->f0);
        break;
    case 8u: {
        const u32 low = source->f0;
        const u32 high = source->f4;
        put_word(address_of(at->f0), low);
        put_word(address_of(at->high_word), high);
        break;
    }
    default: {
        GT_FRAME(0x10u);
        (void)gt_libc_memcpy(game, pointer_cast<Object_0880D054_2>(at), pointer_cast<u8>(source), size);
    }
    }
    const Ptr<Object_088F18CC_at_> moved = cursor->f0 + size;
    cursor->f0 = moved;
}

GT_FUNCTION(0x088F1AC4u, accumulate_and_restart_value, Void, (Game &game, Ptr<Object_088F1AC4> self, float value)) {
    float previous_value = self->level;
    const float previous_offset = self->peak;
    float total = self->total;
    bits(self->level) = bits_of(value);
    previous_value = previous_value - previous_offset;
    self->peak = 0.0f;
    total = total + previous_value;
    bits(self->total) = bits_of(total);
}

GT_FUNCTION(0x088F1B60u, func_088F1B60, Void, (Game &game, Ptr<Object_088F1B60> self, u32 new_value)) {
    const u32 answer = self->f9C8;
    self->f9C8 = new_value;
    const u32 answer_2 = (answer ^ new_value) != 0u ? 1u : 0u;
    self->f9CC = answer_2;
}

// Class_08CC3B30_update_cameras_and_draw_children(this, x): update_child_cameras(&this->part (+0x844), x, the byte at +0x9CC), then
// draw_child_nodes(&this->part, x).
GT_FUNCTION(0x088F1B78u, Class_08CC3B30_update_cameras_and_draw_children, Word, (Game &game, Ptr<Object_088F1B60> self, u32 x)) {
    const Ptr<Object_088F5AFC> part = address_of(self->part_array);
    {
        GT_FRAME(0x10u);
        (void)update_child_cameras(game, part, x, self->f9CC);
    }
    return draw_child_nodes(game, part, x);
}

GT_FUNCTION(0x088F1C40u, allocate_elements_once, Void, (Game &game, Ptr<Object_088F1C40> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088F1B60> owner = pointer_cast<Object_088F1B60>(self->renderer.lock_base);
    const u32 answer = owner->f9C4;
    if (answer == 0u) {
        const u32 found = allocate_element_array(game, address_of(owner->part_array), 0x80u);
        if (found != 0u) put8(game, self->renderer.lock_base + 0x9C4u, 1u);
    }
}

GT_FUNCTION(0x088F1C8Cu, func_088F1C8C, Word, (Game &game, Ptr<Object_088F1C8C> self)) {
    const Ptr<Object_088F1C8C_inner> inner = self->inner;
    return inner->f9C4;
}

// func_088F1D30(this, a, _, d): func_088F1B60(+0x8, d's virtual +0x24), set_source_and_find_entry_2(+0x8's +0x844,
// a's +0x1C), then func_08AF1DE0(a's +0x4, +0x8, 0x10000).
GT_FUNCTION(0x088F1D30u, func_088F1D30, Void, (Game &game, Ptr<Object_088F1C40> self, Ptr<Object_088F1D30_1> a, u32 a2, Ptr<Object_088F1D30_3> d)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088F1B60> target = pointer_cast<Object_088F1B60>(self->renderer.lock_base);
        const u32 value = call_pointer(game, d->f0->f24, {d, a, a2}).v0;
        (void)func_088F1B60(game, target, value);
        set_source_and_find_entry_2(game, address_of(self->renderer.lock_base->nodes), a->f1C);
    }
    func_08AF1DE0(game, a->f4, self->renderer.lock_base, 0x10000u);
}

// Class_08CC3B48_queue_source_commands(this, a1, source): without a source whose virtual slots 0x68 and 0x6C both answer non-zero, release_array_if_active(this) is the result. Otherwise allocate_elements_once(this) runs and, under the lock at this[8] + 4 (gt_libc_page_heap_heap_lock / gt_libc_page_heap_heap_unlock), i = 1 - this[8][0x2C] picks the buffer b = this[8] + 0x408 * i + 0x30: when the virtual slot 0x2C of the source answers non-zero,
// the object r it gives (slot 0x2C of the source again) has a length n (its slot 8); with the word count b[0x404] + ((n + 3) >> 2) not above 0x100 its slot 0xC gives the bytes that gt_libc_memcpy(b + 4 + 4 * count, bytes, n) copies to the buffer and the count grows. Unless the source's virtual slot 0x7C answers non-zero, two more words {0x00010002, 0x3C888889} are appended at b[0x404] when the count + 2 is not above 0x100.
// v0 = the unlock's result (the result of release_array_if_active on the first path).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (source != 0u)`; `if (usable) usable = call_set(rt, ctx, slot_of(rt, source, 0x6Cu), {source}) != 0u;`; `if (!usable)`; `if (answered != 0u)`; `if (grown < 0x101u)`; `if (more == 0u)`; `if (used + 2u < 0x101u)`
GT_FUNCTION(0x088F1DA0u, Class_08CC3B48_queue_source_commands, Void, (Game &game, Ptr<Object_088F1C40> self, u32 a1, Ptr<Object_088F1DA0_2> source)) {
    GT_FRAME(0x40u);
    bool usable = false;
    if (source != 0u) {
        usable = call_pointer(game, source->method_table->f68, {source, a1}).v0 != 0u;
        if (usable) usable = call_pointer(game, source->method_table->f6C, {source}).v0 != 0u;
    }
    if (!usable) {
        release_array_if_active(game, pointer_cast<Object_088F1C98>(self));
        return;
    }
    allocate_elements_once(game, self);
    const Ptr<Object_08ACD7F4_1> lock = self->renderer.lock_base + 4u;  // s6
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 index = 1u - self->renderer.lock_base->index;  // s2, the delay slot of the jalr
    const u32 buffer_offset = (index << 3) + (index << 10) + 0x30u;
    const u32 answered = call_pointer(game, source->method_table->f2C, {source}).v0;
    if (answered != 0u) {
        const Ptr<Object_088F1DA0_buffer> buffer = self->renderer.lock_base + buffer_offset;  // s3, the delay slot of the jalr
        const Ptr<Object_088F1DA0_object> object = call_pointer(game, source->method_table->f2C, {source}).v0;
        const u32 length = call_pointer(game, object->f0->f8, {object}).v0;
        const u32 count = buffer->count;
        const u32 grown = count + ((length + 3u) >> 2);
        if (grown < 0x101u) {
            const Ptr<u8> bytes = call_pointer(game, object->f0->fC, {object}).v0;
            gt_libc_memcpy(game, address_of(buffer->entries[buffer->count]), bytes, length);
            buffer->count = grown;
        }
    }
    const u32 more = call_pointer(game, source->method_table->f7C, {source}).v0;
    if (more == 0u) {
        const Ptr<Object_088F1DA0_b> b = self->renderer.lock_base + buffer_offset;
        const u32 used = b->f404;
        if (used + 2u < 0x101u) {
            b->entries[used] = 0x00010002u;
            b->entries[used + 1u] = 0x3C888889u;
            b->f404 = used + 2u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// func_088F1F84(self), a constructor: LightMutex_create(self+4), the +0x2C word cleared, two slots at +0x30 and +0x438
// (vtable 0x08CC3BA8, +0x404 cleared), the marker 0x12345678 at +0x840, Class_08CC3E50_construct(self+0x844), -1 at +0x9C8 and the
// bytes at +0x9CC / +0x9C4, the words at +0x9B8 / +0x9BC cleared. v0 ends at -1.
GT_FUNCTION(0x088F1F84u, func_088F1F84, Word, (Game &game, Ptr<Object_088F1B60> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC3B30;
    LightMutex_create(game, address_of(self->mutex));
    self->mutex.channel.waiters = 0u;
    u32 slot = self + 0x30u;
    for (u32 i = 2u; i != 0u;) {
        --i;
        put(game, slot, methods_08CC3BA8);
        put(game, slot + 0x404u, 0u);
        slot += 0x408u;
    }
    self->f840 = 0x12345678u;
    Class_08CC3E50_construct(game, address_of(self->part_array));
    self->f9C8 = 0xFFFFFFFFu;
    self->f9CC = 0u;
    self->f9B8 = 0u;
    self->f9BC = 0u;
    self->f9C4 = 0u;
    return 0xFFFFFFFFu;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x088F20E4: the point at settings +0/+4/+8 is moved back along the direction at +0x1C/+0x20/+0x24 by `scale`; the start of the random-looking range is
// 1 + byte(+0x42) * 0xBB808081. For each of byte(+0x40) slots the phase (halfword +0x46 - 5) / 30 clamped to 0..1 is compared with
// 0x08BB9130(renderer +0x840, 0, 1); when the gate is at or below it, two more 0x08BB9130 reads scale 150 and 0.001 * halfword +0x44 into the two
// distances, and with byte(+0x41) set 0x08B1ED60 / 0x08B1EFF8 give a turn and a radius for 0x08B4C0F8 / 0x08B4BA68 / 0x08B4A720 / sqrt /
// 0x08B4A5E8 / 0x08B4FE74 / 0x08B4BAA8. Both 0x08BB9130 reads with -1 then scale settings +0x28..+0x30 and +0x34..+0x3C onto the point, which
// 0x088F5D20 hands to the renderer's +0x844 with the two distances and settings +0xC.
GT_FUNCTION(0x088F20E4u, spawn_random_sphere_nodes, Void, (Game &game, Ptr<Object_088F1AC4> renderer, Ptr<Object_088F20E4_1> settings, float scale)) {
    GT_FRAME(0xA0u);
    GT_LOCAL(Vector3, direction, 0xCu);
    GT_LOCAL(Object_08B4BA68_1, state, 0x18u);
    GT_LOCAL(Vector3, zero_block, 0x24u);
    GT_LOCAL(Vector4, matrix, 0x30u);
    const u32 rotator = renderer + 0x840u;
    const float dx = settings->dx, dy = settings->dy, dz = settings->f24;
    const float scaled_x = hot::psp_mul(dx, scale), scaled_y = hot::psp_mul(scale, dy), scaled_z = hot::psp_mul(scale, dz);
    const float point_x = settings->f0 - scaled_x;
    const float point_y = settings->point_y - scaled_y;
    const float point_z = settings->point_z - scaled_z;
    direction.x = dx;
    put_float(game, frame.at(4u), point_y);
    put_float(game, frame.at(8u), point_z);
    put_float(game, frame.at(0u), point_x);
    direction.y = dy;
    direction.z = dz;
    const float length = std::sqrt(get_squared_length_vector3(game, &direction));
    const float range_start = static_cast<float>(settings->range_start) * float_of(0xBB808081u) + 1.0f;
    scale_vector3(game, &direction.x, 1.0f / length);
    u32 count = settings->f40;
    if (static_cast<s32>(count) <= 0) {
        return;
    }
    const float zero = 0.0f;
    u32 index = 0u;
    for (;;) {
        const u32 counter = settings->counter;
        float phase = (static_cast<float>(counter) - 5.0f) / 30.0f;
        if (phase < zero) phase = 0.0f;
        else if (1.0f < phase) phase = 1.0f;
        const float gate = get_random_float_in_range(game, rotator, 0.0f, 1.0f);
        if (gate <= phase) {
            const float first_read = get_random_float_in_range(game, rotator, range_start, 1.0f);
            const u32 span = settings->span;
            const float first_distance = hot::psp_mul(first_read, 150.0f) + float_of(0x44834000u);
            const float scaled_span = hot::psp_mul(static_cast<float>(span), float_of(0x3A83126Fu));
            const float second_read = get_random_float_in_range(game, rotator, range_start, 1.0f);
            const float second_distance = hot::psp_mul(scaled_span, second_read);
            state.vector.x = dx;
            state.vector.y = dy;
            state.vector.z = dz;
            if (settings->f41 != 0u) {
                const float length_read = get_random_float_in_range(game, rotator, range_start, 1.0f);
                const u32 turn_byte = settings->f41;
                const float turn_amount = hot::psp_mul(static_cast<float>(turn_byte), float_of(0x3B808081u));
                bits(zero_block.x) = 0u;
                zero_block.y = hot::psp_mul(length, length_read);
                bits(zero_block.z) = 0u;
                const u32 first_object = step_random_state(game, rotator);
                const float turn = convert_bits_to_unit_float(game, first_object);
                const u32 second_object = step_random_state(game, rotator);
                const float radius = convert_bits_to_unit_float(game, second_object);
                const float angle = hot::psp_mul(turn_amount, hot::psp_mul(turn, float_of(0x40490FDBu)));
                set_from_angles_yx(game, &matrix, angle, hot::psp_mul(radius, float_of(0x40C90FDBu)));
                rotate_vector3(game, &matrix, &state, &zero_block);
                const float turned_length = std::sqrt(get_squared_length_vector3(game, &zero_block));
                scale_vector3(game, &zero_block.x, 1.0f / turned_length);
                set_rotation_between_vectors(game, &matrix, &zero_block, &direction);
                func_08B4BAA8(game, &matrix, &state);
            }
            const float first_scale = get_random_float_in_range(game, rotator, -1.0f, 1.0f);
            const float middle_x = float_at(game, frame.at(0u)) + hot::psp_mul(first_scale, settings->middle_offset_x);
            const float middle_y = float_at(game, frame.at(4u)) + hot::psp_mul(first_scale, settings->middle_offset_y);
            const float middle_z = float_at(game, frame.at(8u)) + hot::psp_mul(first_scale, settings->f30);
            put_float(game, frame.at(0u), middle_x);
            put_float(game, frame.at(4u), middle_y);
            put_float(game, frame.at(8u), middle_z);
            const float second_scale = get_random_float_in_range(game, rotator, -1.0f, 1.0f);
            const float end_x = float_at(game, frame.at(0u)) + hot::psp_mul(second_scale, settings->end_offset_x);
            const float end_y = float_at(game, frame.at(4u)) + hot::psp_mul(second_scale, settings->end_offset_y);
            const float end_z = float_at(game, frame.at(8u)) + hot::psp_mul(second_scale, settings->end_offset_z);
            put_float(game, frame.at(0u), end_x);
            put_float(game, frame.at(4u), end_y);
            put_float(game, frame.at(8u), end_z);
            spawn_sphere_node(game, address_of(renderer->nodes), frame.at(0u), pointer_cast<u32>(&state), address_of(settings->fC), first_distance,
                          second_distance);
        }
        count = settings->f40;
        ++index;
        if (!(index < count)) break;
    }
}

GT_FUNCTION(0x088F27D8u, func_088F27D8, Void, (Game &)) {
}

GT_FUNCTION(0x088F27E0u, func_088F27E0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088F27E8u, func_088F27E8, Void, (Game &)) {
}

GT_FUNCTION(0x088F27F0u, func_088F27F0, Void, (Game &)) {
}

// set_mode_flags(this, mode): of the object +0x8, the bytes +0x195 = (mode == 3), +0x196 = (mode == 0), +0x194 = 0.
GT_FUNCTION(0x088F27F8u, set_mode_flags, Void, (Game &game, Ptr<Object_088F27F8> member, u32 mode)) {
    const Ptr<Object_088F27F8_object> object = member->f8;
    object->is_mode_three = (mode ^ 3u) == 0u ? 1u : 0u;
    object->is_mode_zero = mode == 0u ? 1u : 0u;
    object->f194 = 0u;
}

// Sets the byte at +0x197 of the object at +8.
GT_FUNCTION(0x088F2818u, func_088F2818, Void, (Game &game, Ptr<Object_088F2818> self, u32 value)) {
    const Ptr<Object_088F2818_object> object = self->f8;
    object->f197 = static_cast<u8>(value);
}

// Class_08CC3BF8_set_source_and_submit(a, b): set_source_and_find_entry(a's +0x8, b's +0x1C), then func_08AF1DE0(b's +0x4, a's +0x8, 0x10000).
GT_FUNCTION(0x088F29A8u, Class_08CC3BF8_set_source_and_submit, Void, (Game &game, Ptr<Object_088F27F0> a, Ptr<Object_088F29A8_1> b)) {
    {
        GT_FRAME(0x10u);
        set_source_and_find_entry(game, a->renderer.f0, b->source);
    }
    func_08AF1DE0(game, b->f4, a->renderer.f0, 0x10000u);
}

// Table init for the record at a0: halfwords +8 = -1 and +0xA = 0. Each of the 255 words of the table at word(self+4), one
// 0x40-byte row apart, keeps its high bits and takes the row index (1..255) in its low 13 bits. The word at table+0x3FC0 gets
// its low 13 bits set, six words at self+0xC..+0x20 are cleared, and self+0x198 = 0x1234 (v0 = 0x1234, v1 = that table word).
GT_FUNCTION(0x088F2BE8u, reset_particle_pool, Word, (Game &game, Ptr<Object_088F2BA8> self)) {
    self->active_index = 0xFFFFFFFFu;
    self->free_head = 0u;
    u32 row = 0u;
    for (u32 index = 1u; index != 0x100u; ++index) {
        const Ptr<Object_088F2BE8_entry_addr> entry_addr = self->buffer + row;
        const u32 entry = entry_addr->f0;
        entry_addr->f0 = ((entry >> 13) << 13) | (index & 0x1FFFu);
        row += 0x40u;
    }
    const Ptr<Object_088F2BE8_slot> slot = address_of(self->buffer->f3FC0);
    const u32 slot_word = ((slot->f0 >> 13) << 13) | 0x1FFFu;
    slot->f0 = slot_word;
    for (u32 k = 0u; k != 6u; ++k) self->type_counters[k].f0 = 0u;
    self->magic = 0x1234u;
    return 0x1234u;
}

GT_FUNCTION(0x088F2CECu, set_source_and_find_entry, Void, (Game &game, Ptr<Object_088F2BA8> self, Ptr<Object_088C7844_1> argument_value)) {
    GT_FRAME(0x10u);
    self->head_position = 0xFFFFFFFFu;
    self->head = argument_value;
    if (argument_value != 0u) self->head_position = find_entry_index_by_name(game, argument_value, text_08CA0B7C);
}

// ---- 0x088F2D98 ----
// `self` has a signed half at +8, the first record index, and at +4 the array of 0x40-byte records; `time_step` is a time delta. Walks the record chain
// (each record's word 0 bits 0..12 are the next index, negative ends it), integrating the object's per-limb velocity into each record's position /
// rotation, wrapping the angle at +0x14 into [0, 360), and relinking the two records it touched. A negative first index does nothing.
GT_FUNCTION(0x088F2D98u, update_particles, Void, (Game &game, Ptr<Object_088F2BA8> self, float time_step)) {
    s32 index = s16(self->active_index);
    if (index < 0) return;
    const float gravity = std::bit_cast<float>(0xC11CF5C3u);
    const float gravity_step = time_step * gravity;
    const Ptr<float> speed_table = table_speed_values;
    const float f8_rate_unit = std::bit_cast<float>(0x3C000000u);
    const float fC_rate_unit = std::bit_cast<float>(0xBB800000u);
    const float f8_weight = std::bit_cast<float>(0x3F9A827Au);
    const float full_circle = std::bit_cast<float>(0x43B40000u);
    s32 previous = -1;
    for (;;) {
        const Ptr<Object_088F2BA8_buffer> base = self->buffer;
        const Ptr<Object_088F2D38_row> record = address_of(base->rows[index]);
        const u32 limb_index = u8_at(game, record + 3u);
        const u32 record_word = record->next;
        const u32 flags = u8_at(game, record + 2u);
        const u32 limb = self + limb_index * 56u;
        const s32 next = (static_cast<s32>(record_word << 19) >> 19);
        float spin = float_at(game, limb + 0x5Cu);
        if ((flags & 0x20u) == 0u) spin = -spin;
        const float old_size = record->size;
        const float divisor = old_size < 1.0f ? 1.0f : old_size;
        const float spin_scale = speed_table[flags & 7u] / divisor;
        float angle = record->angle;
        float tilt = record->width;
        const float f8_rate = static_cast<float>(static_cast<s32>(record->f1E)) * f8_rate_unit;
        const float fC_rate = static_cast<float>(static_cast<s32>(record->f1C)) * fC_rate_unit;
        float vertical_speed = record->vertical_speed;
        angle = angle + (spin * spin_scale * time_step);
        record->angle = angle;
        const bool past_full_circle = full_circle < angle;
        const float new_size = old_size + time_step * float_at(game, limb + 0x54u) * f8_rate;
        record->size = new_size;
        tilt = tilt + time_step * float_at(game, limb + 0x60u) * fC_rate;
        record->width = tilt;
        vertical_speed = vertical_speed + float_at(game, limb + 0x6Cu) * gravity_step;
        const float rise = time_step * vertical_speed;
        record->vertical_speed = vertical_speed;
        const float height = record->f24 + rise;
        record->f24 = height;
        if (past_full_circle) {
            angle = angle - full_circle;
            record->angle = angle;
        }
        if (angle < 0.0f) record->angle = angle + full_circle;
        bool keep = false;
        if (0.0f < tilt) {
            const float top = height + new_size * f8_weight;
            if (!(top < record->f2C)) {
                previous = index;
                keep = true;
            }
        }
        if (!keep) {
            if (previous >= 0) {
                const Ptr<Object_088F2D38_row> previous_record = address_of(self->buffer->rows[previous]);
                u32 previous_word = previous_record->next;
                previous_word = (previous_word & ~0x1FFFu) | (record_word & 0x1FFFu);
                previous_record->next = previous_word;
            } else {
                self->active_index = static_cast<u32>(next);
            }
            const u32 link = self->free_head;
            u32 relinked_word = record->next;
            relinked_word = (relinked_word & ~0x1FFFu) | (link & 0x1FFFu);
            record->next = relinked_word;
            self->free_head = static_cast<u32>(index);
        }
        if (next < 0) break;
        index = next;
    }
}

// 0x088F32A4 (self = an object whose word +0x1AC is a matrix m; a1 = an output; a2 = a vector v): out = v * t with
// t = -m[3] / (v . m[0..2]), the three floats of out written to a1.
GT_FUNCTION(0x088F32A4u, intersect_ray_with_plane, Void, (Game &game, Ptr<Object_088F2BA8> self, Ptr<Vector3> out, Ptr<Vector3> vector)) {
    const Ptr<Vector4> matrix = self->plane;
    const float vx = vector->x;
    const float vy = vector->y;
    const float vz = vector->z;
    const float m0 = matrix->x;
    const float m1 = matrix->y;
    const float m2 = matrix->z;
    const float m3 = matrix->w;
    const float sum = hot::psp_mul(vx, m0) + hot::psp_mul(vy, m1) + hot::psp_mul(vz, m2);
    const float t = -m3 / sum;
    out->x = hot::psp_mul(vx, t);
    const float oy = hot::psp_mul(t, vector->y);
    out->y = oy;
    const float oz = hot::psp_mul(t, vector->z);
    out->z = oz;
}

// Shifts two windows of floats, for a count of 4 or more (below that nothing happens).
// The first ends at base + 12 * count: 3 * count - 9 floats are copied, from the last down, each to 8 bytes above where it was;
// the three floats that were at the end go to base +0x20 (last), +0x1C (second to last) and +0x18 (third to last).
// The second ends at aux + 8 * count: 2 * count - 6 floats are copied, from the last down, each to 4 bytes above where it was;
// the two floats that were at the end go to aux +0x14 (last) and +0x10.
GT_FUNCTION(0x088F3564u, rotate_last_vertex_forward, Void, (Game &game, Ptr<Object_088F2BA8>, u32 count, Ptr<Object_088F3564_2> base, Ptr<Object_088F3564_3> aux)) {
    if (static_cast<s32>(count) < 4) return;
    u32 destination = base + count * 12u;
    const s32 shifts = static_cast<s32>(count * 3u) - 9;
    const float last = float_at(game, destination - 4u);
    const float second_to_last = float_at(game, destination - 8u);
    u32 source = destination - 0xCu;
    const float third_to_last = float_at(game, destination - 0xCu);
    if (shifts > 0) {
        u32 copied = 0u;
        do {
            source -= 4u;
            const float moved = *Ptr<float>{source};
            destination -= 4u;
            copied += 1u;
            *Ptr<float>{destination} = moved;
        } while (copied != static_cast<u32>(shifts));
    }
    u32 aux_destination = (count << 3) + aux;
    base->f20 = last;
    const s32 aux_shifts = static_cast<s32>(count * 2u) - 6;
    u32 aux_source = aux_destination - 8u;
    base->f18 = third_to_last;
    base->f1C = second_to_last;
    const float aux_last = float_at(game, aux_destination - 4u);
    const float aux_second_to_last = float_at(game, aux_destination - 8u);
    if (aux_shifts > 0) {
        u32 copied = 0u;
        do {
            aux_source -= 4u;
            const float moved = *Ptr<float>{aux_source};
            aux_destination -= 4u;
            copied += 1u;
            *Ptr<float>{aux_destination} = moved;
        } while (copied != static_cast<u32>(aux_shifts));
    }
    aux->f14 = aux_last;
    aux->f10 = aux_second_to_last;
}

// 0x088F3790 (a0 = this): constructor. Vtable, flags at +0x194..+0x198, zeroes +0x2C..+0x190 (memset 0x08B36018), a buffer from
// 0x08B2B4D8(0x40, 0x4000) at +4, floats 4.0 / 1.0 at +0x19C / +0x1A0, then a tail call of 0x088F2BE8(this).
GT_FUNCTION(0x088F3790u, Class_08CC3C58_construct_2, Word, (Game &game, Ptr<Object_088F2BA8> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC3C58;
        self->f196 = 1u;
        self->magic = 0x12345678u;
        self->done = 0u;
        self->f195 = 0u;
        self->f197 = 0u;
        gt_libc_memset(game, self + 0x2Cu, 0u, 0x164u);
        const Ptr<Object_088F2BA8_buffer> buffer = allocate_aligned_with_retry(game, 0x40u, 0x4000u);
        self->buffer = buffer;
        self->global = 4.0f;
        self->blend_scale = 1.0f;
        self->head = 0u;
    }
    return reset_particle_pool(game, self);
}

// Builds the rotated square of the item `params[3]` around the point in `params`, tests its corners against a plane and
// draws it whole (0x088F3254) or cut into two parts (0x088F2F90). self = the object, params = x, y, z, item index.
GT_FUNCTION(0x088F381Cu, draw_clipped_particle, Void, (Game &game, Ptr<Object_088F2BA8> self, Ptr<Vector4> params)) {
    GT_FRAME(0x160u);
    GT_LOCAL(float, sine, 0u);
    GT_LOCAL(float, cosine, 4u);
    const u32 plane = frame.at(0x8u);      // four floats: normal and distance
    const u32 corners = frame.at(0x68u);   // four points of three floats
    const u32 cuts = frame.at(0x98u);      // four points of three floats
    GT_LOCAL(Object_088F3304_1, near_side, 0x18u);
    GT_LOCAL(Object_088F3304_1, far_side, 0x2Cu);
    const u32 vertices = frame.at(0xC8u);
    GT_LOCAL(Object_088F3484_4, extra, 0x40u);
    const u32 far_slot = frame.at(0x110u);
    const u32 near_slot = frame.at(0x114u);
    const u32 edges_slot = frame.at(0x118u);
    const u32 material_slot = frame.at(0x11Cu);

    const u32 item_offset = bits(params->w) * 0x40u;
    const Ptr<Object_088F381C_item> item = self->buffer + item_offset;
    put(game, material_slot, compute_particle_colour(game, self, pointer_cast<Object_088F3084_1>(params)));

    const float angle = item->f14;
    const float half_size = item->half_size;
    const float size = half_size + half_size;
    render::sin_cos(game, address_of(sine), address_of(cosine), angle);

    const float first = psp_mul(item->half_size, sine);
    const float x = params->x;
    const float y = params->y;
    const float z = params->z;
    const float second_factor = cosine;
    sine = first;
    const float radius = item->half_size;
    const float second = std::isnan(radius) ? float_of(bits_of(radius) | 0x00400000u) : psp_mul(radius, second_factor);
    const float sum = first + second;
    const float difference = second - first;
    cosine = second;

    // NaN operands: the radius wins in the product above, the centre in the first two additions, as in the original.
    put_float(game, corners, std::isnan(x) ? float_of(bits_of(x) | 0x00400000u) : difference + x);
    put_float(game, corners + 4u, sum + y);
    put_float(game, corners + 8u, z);
    put_float(game, corners + 0xCu, x - sum);
    put_float(game, corners + 0x10u, std::isnan(y) ? float_of(bits_of(y) | 0x00400000u) : difference + y);
    put_float(game, corners + 0x14u, z);
    put_float(game, corners + 0x18u, x - difference);
    put_float(game, corners + 0x1Cu, y - sum);
    put_float(game, corners + 0x20u, z);
    put_float(game, corners + 0x24u, sum + x);
    put_float(game, corners + 0x28u, y - difference);
    put_float(game, corners + 0x2Cu, z);

    render::push_matrix(game);
    render::load_matrix(game, self->matrix_id);
    render::transform_vector(game, plane, item + 0x30u);
    render::pop_matrix(game);

    const float distance = float_at(game, plane + 0xCu);
    const u32 kind = u32(item->kind) >> 6;
    self->plane = plane;
    self->scale = data_particle_scales + kind * 0x20u;
    self->corners = corners;

    if (distance < 0.0f) {
        rotate_corners_and_draw(game, self, corners, word(game, material_slot), kind);
        return;
    }
    u32 behind = 0u;  // one bit per corner behind the plane
    for (u32 i = 0u; i != 4u; ++i) {
        const Ptr<Vector3> corner = corners + i * 0xCu;
        const float side = psp_mul(corner->x, float_at(game, plane)) +
                           psp_mul(corner->y, float_at(game, plane + 4u)) +
                           psp_mul(corner->z, float_at(game, plane + 8u)) + float_at(game, plane + 0xCu);
        if (side < 0.0f) {
            behind |= 1u << i;
            intersect_ray_with_plane(game, self, cuts + i * 0xCu, corner);
        }
    }
    if (behind == 0u || behind == 0xFu) {
        rotate_corners_and_draw(game, self, corners, word(game, material_slot), kind);
        return;
    }

    put(game, edges_slot, behind << 4);
    put(game, near_slot, 0xFFFFFFFFu);
    put(game, far_slot, 0xFFFFFFFFu);
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 mask = 0x33u << i;
        const u32 hit = word(game, edges_slot) & mask;
        if (hit == 0u || hit == (mask & 0xF0u)) continue;
        if (hit == 0x10u << i) {
            const float t = interpolate_edge_plane_crossing(game, self, &far_side, i);
            put(game, far_slot, i);
            limit_point_distance(game, self, pointer_cast<Vector3>(&far_side), cuts + i * 0xCu, psp_mul(size, t));
        } else {
            const float t = interpolate_edge_plane_crossing(game, self, &near_side, i);
            put(game, near_slot, i);
            limit_point_distance(game, self, pointer_cast<Vector3>(&near_side), cuts + 0xCu + i * 0xCu, psp_mul(size, 1.0f - t));
        }
    }

    const u32 behind_count = build_polygon_outline(game, self, word(game, near_slot), word(game, far_slot), vertices, &extra, pointer_cast<u32>(&near_side), pointer_cast<u32>(&far_side), cuts);
    rotate_last_vertex_forward(game, self, behind_count, vertices, pointer_cast<Object_088F3564_3>(&extra));
    draw_colored_vertices(game, self, vertices, pointer_cast<Object_088F2F90_2>(&extra), word(game, material_slot), item->f4, behind_count);
    const u32 front_count = build_polygon_outline(game, self, word(game, far_slot), word(game, near_slot), vertices, &extra, pointer_cast<u32>(&far_side), pointer_cast<u32>(&near_side), corners);
    rotate_last_vertex_forward(game, self, front_count, vertices, pointer_cast<Object_088F3564_3>(&extra));
    const u32 material = word(game, material_slot);
    draw_colored_vertices(game, self, vertices, pointer_cast<Object_088F2F90_2>(&extra), material, material, front_count);
}

// draw_particles(self, mode, group): nothing when self->+0x24 is 0 (returns 0) or self->+0x28 < 0 (returns it). Sets +0x1B8 = 0.5,
// +0x1BC = 100.0, +0x1B4 = 0, reads the matrix render::store_matrix(frame +0) and walks the chain of 64-byte entries at self->+4
// from the halfword self->+8 (the next index is the signed 13-bit field of each entry's first word; only entries whose 3-bit
// field at bit 13 equals `group`, or all when group < 0). Each entry's vector (render::transform_point(cursor, entry + 0x20)) is projected
// with the matrix and kept in a 16-byte record {x, y, z, index} at frame +0x8C when -z lies within self +0x30 / +0x2C and the
// scaled box (entry float +8 * 1.2071) stays inside [-1, 1] on both axes. Unless self->+0x3C == 0x48 sort_records_by_float_2(self,
// records, 0, count - 1) runs. Then a graphics state set-up (the 0x08B5xxxx calls), a draw of the entry chain at +0x24 / +0x28
// (func_08AF6CE0) and, per mode, draw_particle / draw_clipped_particle over the records (mode 0 by a distance of 3.0 in the entry's
// float +8, mode 1 for all), closed by the state restore calls.
GT_FUNCTION(0x088F3BC4u, draw_particles, Word, (Game &game, Ptr<Object_088F2BA8> self, u32 mode, u32 group)) {
    GT_FRAME(0x10D0u);
    const Ptr<Object_088C7844_1> head = self->head;
    if (head == 0u) return 0u;
    const u32 head_position = self->head_position;
    if (signed_of(head_position) < 0) return head_position;
    const u32 records = frame.at(0x8Cu);
    self->colour_scale = float_of(0x3F000000u);
    self->range = float_of(0x42C80000u);
    Ptr<Vector4> cursor = records;
    self->bias = 0.0f;
    render::select_matrices(game, 1u);
    render::store_matrix(game, frame.at(0u));
    render::select_matrices(game, 0u);
    u32 index = static_cast<u32>(static_cast<s32>(static_cast<s16>(self->active_index)));
    const float near = self->near;
    const float far = self->far;
    if (!(signed_of(index) < 0)) {
        Ptr<Object_088F2BA8_buffer> entries = self->buffer;
        for (;;) {
            const u32 offset = index << 6;
            bool process = signed_of(group) < 0;
            if (!process) process = group == ((word(game, entries + offset) >> 13) & 7u);
            if (process) {
                render::transform_point(game, cursor, entries + offset + 0x20u);
                entries = self->buffer;
                const float z = cursor->z;
                const float depth = -z;
                if (near < depth && depth < far) {
                    const float minus_one = float_of(0xBF800000u);
                    const float inverse_depth = minus_one / z;
                    const float x = cursor->x;
                    const float y = cursor->y;
                    const float m00 = float_at(game, frame.at(0u)), m01 = float_at(game, frame.at(4u));
                    const float m10 = float_at(game, frame.at(0x10u)), m11 = float_at(game, frame.at(0x14u));
                    const float m20 = float_at(game, frame.at(0x20u)), m21 = float_at(game, frame.at(0x24u));
                    const float size = hot::psp_mul(float_at(game, entries + offset + 8u), float_of(0x3F9A827Au));
                    const float clip_x = hot::psp_mul(x, m00) + hot::psp_mul(y, m10) + hot::psp_mul(z, m20);
                    const float clip_y = hot::psp_mul(x, m01) + hot::psp_mul(y, m11) + hot::psp_mul(z, m21);
                    const float screen_size = hot::psp_mul(inverse_depth, size);
                    const float screen_y = hot::psp_mul(inverse_depth, clip_y);
                    const float screen_x = hot::psp_mul(inverse_depth, clip_x);
                    const float half_width = hot::psp_mul(m00, screen_size);
                    if (half_width < float_of(0x401A827Au)) {
                        const float half_height = hot::psp_mul(m11, screen_size);
                        const float one = float_of(0x3F800000u);
                        if (screen_x - half_width < one && minus_one < screen_x + half_width && screen_y - half_height < one &&
                            minus_one < screen_y + half_height) {
                            bits(cursor->w) = index;
                            ++cursor;
                        }
                    }
                }
            }
            index = static_cast<u32>(signed_of(word(game, entries + offset) << 19) >> 19);
            if (signed_of(index) < 0) break;
        }
    }
    const u32 count = static_cast<u32>(signed_of(cursor - records) >> 4);
    if (self->record_size != 0x48u) sort_records_by_float_2(game, self, records, 0u, count - 1u);
    render::leave_switches(game, 0x481u);
    render::enable(game, 0x6Fu);
    render::set_alpha_test_scaled(game, 6u, 0.0f);
    render::disable(game, 0x64u);
    render::disable(game, 0x78u);
    render::enable(game, 0x8002u);
    render::enable(game, 0x70u);
    render::disable(game, 0x6Cu);
    render::set_depth_written(game, 0u);
    render::set_colour_written(game, 1u, 1u, 1u, 1u);
    render::set_texture_option(game, 0u, 1u);
    render::set_texture_option(game, 2u, 0x8000u);
    render::set_texture_option(game, 1u, 0u);
    render::set_texture_option(game, 5u, 1u);
    render::set_texture_option(game, 6u, 1u);
    render::set_texture_option(game, 4u, 1u);
    render::set_texture_option(game, 3u, 1u);
    render::flush_texture(game);
    const Ptr<Object_088C7844_1> chain = self->head;
    if (chain != 0u && !(signed_of(self->head_position) < 0)) {
        render::enable(game, 2u);
        const u32 position = self->head_position;
        const Ptr<Object_088C7844_1> chain_again = self->head;
        const Ptr<Object_08AF6CE0> base = chain_again->entries;
        func_08AF6CE0(game, base + position * 152u);
    } else {
        render::disable(game, 2u);
    }
    if (self->record_size == 0x48u) {
        render::set_blend(game, 0x400u, 0x302u, 1u);
    } else {
        render::set_blend(game, 0x400u, 0x302u, 0x303u);
    }
    render::push_matrix(game);
    self->matrix_id = frame.at(0x40u);
    render::invert_matrix(game);
    render::transpose_matrix(game);
    render::store_matrix(game, self->matrix_id);
    render::load_identity(game);
    if (mode == 0u) {
        if (signed_of(count) > 0) {
            u32 record = records;
            u32 record_index = frame.at(0x98u);
            const float limit = float_of(0x40400000u);
            for (u32 done = 0u; done != count; ++done, record += 0x10u, record_index += 0x10u) {
                const Ptr<Object_088F2D38_row> entry = address_of(self->buffer->rows[word(game, record_index)]);
                if (limit < entry->size) {
                    draw_particle(game, self, record);
                } else {
                    draw_clipped_particle(game, self, record);
                }
            }
        }
    } else if (mode == 1u) {
        if (signed_of(count) > 0) {
            u32 record = records;
            for (u32 done = 0u; done != count; ++done, record += 0x10u) draw_particle(game, self, record);
        }
    }
    render::pop_matrix(game);
    render::disable(game, 0x8002u);
    render::set_depth_written(game, 1u);
    return render::enable(game, 0x6Du);
}

} // namespace gt::game
