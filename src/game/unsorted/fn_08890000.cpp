// Functions from 08890000 on, in address order.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// read_header_front_part(self, a1): read_front_part_from_buffer(a1, the byte-reversed word at +0xA0 of func_0888F550(self, a1)).
GT_FUNCTION(0x08890478u, read_header_front_part, Void, (Game &game, u32 self, Ptr<Object_08861CB0_1> second)) {
    Ptr<Object_08890478_object> object = 0u;
    {
        GT_FRAME(0x10u);
        object = func_0888F550(game, self);
    }
    read_front_part_from_buffer(game, second, __builtin_bswap32(object->fA0));
}

// Big-endian count scans over the table at a0, with no stores. A zero count at +4 returns 0 at once. Otherwise each entry of the
// table (count at +0xD8, first entry at +0xDC, 0x20 bytes each) is scanned over its count at +0x10, then the count at +0xE8 and
// the count at +0xF0 are scanned. v0 = 0; v1 = where the last scan ended (its count, or 1 when that count is not positive).
GT_FUNCTION(0x088904A8u, walk_entry_counts, Word, (Game &game, Ptr<Object_0885E164_1> table)) {
    if (__builtin_bswap32(table->f4) == 0u) {
        return 0u;
    }
    const u32 entry_count = __builtin_bswap32(table->entry_count);
    Ptr<Object_088904A8_entry> entry = __builtin_bswap32(table->entry_pointer);
    for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(entry_count); ++index, ++entry) {
        const u32 scan = __builtin_bswap32(entry->entry_count);
        u32 position = 0u;
        bool again = true;
        while (again) {
            again = static_cast<s32>(position) < static_cast<s32>(scan);
            position += 1u;
        }
    }
    const u32 tail = __builtin_bswap32(table->tail);
    u32 tail_position = 0u;
    while (static_cast<s32>(tail_position) < static_cast<s32>(tail)) tail_position += 1u;
    const u32 last = __builtin_bswap32(table->last);
    u32 end = 0u;
    bool again = true;
    while (again) {
        again = static_cast<s32>(end) < static_cast<s32>(last);
        end += 1u;
    }
    return 0u;
}

GT_FUNCTION(0x0889052Cu, func_0889052C, Void, (Game &game, Ptr<Object_0885E164_1> table)) {
    walk_entry_counts(game, table);
}

GT_FUNCTION(0x08890534u, walk_header_entry_counts, Word, (Game &game, u32 self)) {
    Ptr<Object_0885E164_1> made = 0u;
    {
        GT_FRAME(0x10u);
        made = func_0888F550(game, self);
    }
    return walk_entry_counts(game, made);
}

GT_FUNCTION(0x08890B20u, get_secondary_entry_word, Word, (Game &game, Ptr<u32> object, u32 index)) {
    u32 value;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08890B20_address> address = get_secondary_entry_address(game, object, index);
        value = address->f0;
    }
    return __builtin_bswap32(value);
}

// 0x08874FC4 (object = object, a1 = third argument): v0 = set_source_from_spec_2(the word at +0xC, the word at +8, a1); the a2 copy
// happens before a1 is overwritten.
// 0x08890BA4: v0 = wsbw(the word at +0 of get_tertiary_entry_address(object, 1)) — the byte-reversed word, the wsbw in the jr delay slot.
GT_FUNCTION(0x08890BA4u, get_second_tertiary_entry_word, Word, (Game &game, Ptr<u32> object)) {
    GT_FRAME(0x10u);
    const Ptr<u32> found = get_tertiary_entry_address(game, object, 1u);
    return __builtin_bswap32(*found);
}

// 0x08890BC8 / 0x08890FA4: first = 0x08890B44(a0, a1) (a1 = 1, or 0 in 08890FA4); second = 0x0888F548(a0) and s0 = first.
// When bswap(word(second+4)) != 0: v0 = bswap(word(first+8)). Else v0 = bswap(word(first+8)) + word(a0).
GT_FUNCTION(0x08890BC8u, get_second_tertiary_entry_data, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08890BC8_first> first = get_tertiary_entry_address(game, self, 1u);
    const Ptr<Object_08890BC8_second> second = func_0888F548(game, pointer_cast<Object_0888F53C>(self));
    const u32 extra = first->extra;
    if (__builtin_bswap32(second->f4) != 0u) {
        return __builtin_bswap32(extra);
    } else {
        return __builtin_bswap32(extra) + *self;
    }
}

// 0x08890C38 (object passed on): 0x08890B44(object, 0) answers a pointer; v0 = the word it points to with its bytes swapped.
GT_FUNCTION(0x08890C38u, get_first_tertiary_entry_word, Word, (Game &game, Ptr<u32> object)) {
    GT_FRAME(0x10u);
    const Ptr<u32> pointer = get_tertiary_entry_address(game, object, 0u);
    return __builtin_bswap32(*pointer);
}

GT_FUNCTION(0x08890FA4u, get_first_tertiary_entry_data, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08890FA4_first> first = get_tertiary_entry_address(game, self, 0u);
    const Ptr<Object_08890FA4_second> second = func_0888F548(game, pointer_cast<Object_0888F53C>(self));
    const u32 extra = first->extra;
    if (__builtin_bswap32(second->f4) != 0u) {
        return __builtin_bswap32(extra);
    } else {
        return __builtin_bswap32(extra) + *self;
    }
}

GT_FUNCTION(0x08891098u, has_valid_replay_header, Word, (Game &game, Ptr<Object_08891098> self)) {
    GT_FRAME(0x10u);
    return is_replay_header_valid(game, self->replay_header);
}

GT_FUNCTION(0x088910B8u, func_088910B8, Void, (Game &game, Ptr<Object_08891014> self)) {
    self->f6B = 0u;
}

GT_FUNCTION(0x0889111Cu, func_0889111C, Word, (Game &game, Ptr<Object_0889111C> self)) {
    return self->f0;
}

GT_FUNCTION(0x08891124u, is_replay_data_valid, Word, (Game &game, u32 record)) {
    GT_FRAME(0x10u);
    return is_replay_header_valid(game, record);
}

GT_FUNCTION(0x0889117Cu, func_0889117C, Void, (Game &game, Ptr<Object_0889111C> self)) {
    compact_record_table_data(game, address_of(self->record_table_data));
}

GT_FUNCTION(0x08891184u, func_08891184, Word, (Game &game, Ptr<Object_08891184> self)) {
    return relocate_file_pointers(game, address_of(self->file_pointers));
}

GT_FUNCTION(0x0889118Cu, func_0889118C, Void, (Game &game, Ptr<Object_0889111C> self)) {
    unrelocate_file_pointers(game, address_of(self->record_table_data));
}

GT_FUNCTION(0x088912CCu, func_088912CC, Void, (Game &game, Ptr<Object_0885E164_1> table)) {
    func_0889052C(game, table);
}

// 0x088913B8 (a0 = object): three words at +0x44, +0x48, +0x4C; each nonzero one gets 0x0888F3E0(item) then 0x08B64654(item).
GT_FUNCTION(0x088913B8u, delete_owned_objects_2, Void, (Game &game, Ptr<Object_088913B8> self)) {
    GT_FRAME(0x20u);
    for (u32 k = 0u; k < 3u; ++k) {
        const u32 item = self->owned_objects[k];
        if (item != 0u) {
            func_0888F3E0(game);
            operator_delete(game, item);
        }
    }
}

GT_FUNCTION(0x0889144Cu, func_0889144C, Void, (Game &game, Ptr<Object_08891014> self)) {
    self->limit = 0x481907FFu;
    self->f6A = 0u;
}

GT_FUNCTION(0x088914A0u, func_088914A0, Word, (Game &game, Ptr<Object_088914A0> self)) {
    const u32 value = (self->f74 << 2) + self;
    return word(game, value + 0x2Cu);
}

// 0x08891534 (self = object): stores the byte 1 at +0x11 of the word at +0; v0 = 1.
GT_FUNCTION(0x08891534u, func_08891534, Void, (Game &game, Ptr<Object_08891534> self)) {
    self->replay_buffer->f11 = 1u;
}

// attach_held_replay_buffer(this) -> attach_replay_buffer_2(*this).
GT_FUNCTION(0x08891544u, attach_held_replay_buffer, Word, (Game &game, Ptr<Object_08891534> group)) {
    GT_FRAME(0x10u);
    return attach_replay_buffer_2(game, group->replay_buffer);
}

// 0x088057A0: j 0x08A4D37C; nop
// 0x0885C0D4: j 0x08864A74; lw self, 0x4(self)
// 0x0885F428: j 0x0885F3FC; lw self, 0x0(self)
// 0x08891560: j 0x088910E4; lw self, 0x0(self)
GT_FUNCTION(0x08891560u, func_08891560, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    reset_object_and_call_virtual(game, self->replay);
}

GT_FUNCTION(0x08891568u, func_08891568, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088910E4> inner = self->replay;
    return u8_at(game, inner + 160u);
}

GT_FUNCTION(0x088915A8u, is_current_value_set, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    return is_current_slot_value_set(game, address_of(self->replay->replay_stream));
}

GT_FUNCTION(0x088915C8u, func_088915C8, Word, (Game &game, Ptr<Object_088915C8> self)) {
    return self->f0 + static_cast<std::uint32_t>(8);
}

GT_FUNCTION(0x088915D4u, func_088915D4, Word, (Game &game, Ptr<Object_08891534> self)) {
    return func_0888F548(game, address_of(self->replay_buffer->replay_buffer));
}

// func_088915E0(this): continue in func_0889111C with *this.
GT_FUNCTION(0x088915E0u, func_088915E0, Word, (Game &game, Ptr<Object_088915E0> self)) {
    return func_0889111C(game, self->record);
}

GT_FUNCTION(0x088915E8u, func_088915E8, Void, (Game &game, Ptr<Object_088915E8> self)) {
    apply_pending_data(game, self->pending_data);
}

GT_FUNCTION(0x088915F0u, func_088915F0, Void, (Game &game, Ptr<Object_088915E0> self)) {
    func_0889117C(game, self->record);
}

GT_FUNCTION(0x088915F8u, func_088915F8, Word, (Game &game, Ptr<Object_088915F8> self)) {
    return func_08891184(game, self->f0);
}

GT_FUNCTION(0x08891600u, func_08891600, Void, (Game &game, Ptr<Object_088915E0> self)) {
    func_0889118C(game, self->record);
}

// has_valid_replay_header_2(this) -> has_valid_replay_header(the object +0x0).
GT_FUNCTION(0x08891608u, has_valid_replay_header_2, Word, (Game &game, Ptr<Object_08891608> self)) {
    GT_FRAME(0x10u);
    return has_valid_replay_header(game, self->replay_header);
}

GT_FUNCTION(0x08891624u, is_current_value_set_2, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    return is_current_slot_value_set(game, address_of(self->replay->replay_stream));
}

GT_FUNCTION(0x08891644u, func_08891644, Word, (Game &game, Ptr<Object_08891534> self)) {
    return self->replay_buffer + static_cast<std::uint32_t>(20);
}

GT_FUNCTION(0x088916C0u, func_088916C0, Void, (Game &game, Ptr<Object_088916C0> self)) {
    clear_and_free_data(game, self->buffer);
}

// Releases the resource when there is one, then clears its fields.
GT_FUNCTION(0x088916C8u, release_resource, Void, (Game &game, Ptr<Object_08891650> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> resource = self->buffer;
    if (resource != 0u) clear_and_free_data(game, self);
    self->f9C = 0u;
    self->f8C = 0u;
    self->f94 = 0u;
    self->f98 = 0u;
}

GT_FUNCTION(0x08891708u, func_08891708, Void, (Game &game, Ptr<Object_08891708> self)) {
    release_resource(game, self->resource);
}

GT_FUNCTION(0x08891798u, copy_in_held_replay_data, Word, (Game &game, Ptr<Object_088916C0> holder, u32 source, u32 count)) {
    const Ptr<Object_08891650> object = holder->buffer;
    GT_FRAME(0x10u);
    return copy_in_replay_data(game, object, source, count);
}

GT_FUNCTION(0x08891838u, swap_held_replay_buffer, Word, (Game &game, Ptr<Object_08891838> holder, u32 first, u32 second)) {
    const Ptr<Object_088917B4> object = holder->replay_buffer;
    GT_FRAME(0x10u);
    return swap_replay_buffer(game, object, first, second);
}

// Two cases on the bytes at +0x10 / +0x11: when +0x11 is 1 and +0x10 is clear, the count at +4 (divided by 10 as the original does) sets
// the block size at +4 and 0x08891A74 runs on the block at +0x14, then both flags become 1 and 0. Otherwise, when +0x10 is 1, the count
// doubles, 0x08891A74 runs with a1 = a2 = 0, and both flags clear.
GT_FUNCTION(0x08891B40u, toggle_split_buffer_mode, Word, (Game &game, Ptr<Object_08891650> object)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    if (object->f11 == 1u) {
        const u32 flag = object->f10;
        if (flag != 0u) {
            return flag;
        }
        const u32 count = object->size;
        const u32 quotient = static_cast<u32>((static_cast<u64>(count) * 0xCCCCCCCDu) >> 32) >> 2;
        const u32 size = (quotient * 2u + 0x7Fu) & ~0x7Fu;
        const u32 base = object->buffer + size;
        object->size = size;
        result = split_buffer_into_three(game, address_of(object->owned_objects), base, quotient * 3u);
        object->f10 = 1u;
        object->f11 = 0u;
        return result;
    }
    const u32 mode = object->f10;
    if (mode != 1u) {
        return mode;
    }
    object->size = object->size << 1;
    result = split_buffer_into_three(game, address_of(object->owned_objects), 0u, 0u);
    object->f11 = 0u;
    object->f10 = 0u;
    return result;
}

GT_FUNCTION(0x08891BF0u, func_08891BF0, Word, (Game &game, Ptr<Object_08891BF0> self)) {
    return toggle_split_buffer_mode(game, self->split_buffer_mode);
}

// Allocates 16 zeroed records of a1 bytes and initialises them.
GT_FUNCTION(0x08891BF8u, allocate_zeroed_buffer, Void, (Game &game, Ptr<Object_08891650> self, u32 size)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> block = allocate_aligned_with_retry(game, 0x10u, size);
    self->buffer = block;
    self->size = size;
    gt_libc_memset(game, address_of(block->buffer[0u]), 0u, size);
    toggle_split_buffer_mode(game, self);
    self->fAD = 1u;
}

// Pending flush of the object at a0. When the byte at +0x6B is set it is cleared, 0x088963F0 runs on word(+0x24), then
// 0x08890D80 runs on the slot at self + 4 * word(+0x70) (its +0x44 word, the owner's +0xF4 word, +4, +0x18 and flag_word & 0xFF),
// then 0x088DA788 on +4 and +0x18. If that result's byte at +0x199 is 0 and flag_word & 0xFF is set, +0x6C becomes 1 (v0 = 1);
// otherwise the slot's +0x50 word becomes 0x481907FF (v0 = 0x481907FF). With the byte clear, v0 = 0.
GT_FUNCTION(0x08891D60u, flush_pending_replay_stream, Void, (Game &game, Ptr<Object_08891014> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    const u32 answer = self->f6B;
    if (answer != 0u) {
        self->f6B = 0u;
        finish_stream(game, self->stream);
        const Ptr<Object_0889605C> owner = self->stream;
        const u32 index = self->pending_index;
        update_replay_header_for_entry(game, self->entries[index], owner->fF4, self->f4, self->f18, flag);
        const Ptr<Object_08891D60_link> link = get_slot_subobject(game, self->f4, self->f18);
        u32 value = link->f199;
        if (value == 0u && flag != 0u) {
            self->f6C = 1u;
        } else {
            const u32 at = self + 4u * self->pending_index;
            value = at;
            put(game, at + 0x50u, 0x481907FFu);
        }
    }
}

// func_08891EF8(holder, byte) -> tail jump to finish_replay_recording(holder->+0, byte & 0xFF).
GT_FUNCTION(0x08891EF8u, func_08891EF8, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 a1)) {
    finish_replay_recording(game, self->replay, a1 & 0xFFu);
}

// 0x08892084 (self = pointer to the object): 0x08891F04(*self); v0 = its result.
GT_FUNCTION(0x08892084u, start_replay_recording_2, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    start_replay_recording(game, self->replay);
}

// 0x088920A0 (a0 = object): when 0x08891290(object) reports 0 nothing else happens and v0 = 0; otherwise the word at
// object + word(+0x74)*4 + 0x44 goes through 0x08890788 and 0x08890554 and into 0x0888F548, whose result's +0xC word
// comes back byte-swapped.
GT_FUNCTION(0x088920A0u, pack_current_slot_data, Word, (Game &game, Ptr<Object_088914A0> self)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (is_current_slot_value_set(game, pointer_cast<Object_08891014>(self)) != 0u) {
        const u32 first = (self->f74 << 2) + self;
        compact_record_table_data(game, word(game, first + 0x44u));
        const u32 second = (self->f74 << 2) + self;
        unrelocate_file_pointers(game, word(game, second + 0x44u));
        const u32 third = (self->f74 << 2) + self;
        const Ptr<Object_088920A0_object> object = func_0888F548(game, word(game, third + 0x44u));
        result = __builtin_bswap32(object->fC);
    }
    return result;
}

GT_FUNCTION(0x08892114u, get_header_fourth_word, Word, (Game &game, Ptr<Object_0889111C> self)) {
    Ptr<Object_08892114_answer> answer = 0u;
    const Ptr<Object_0888F53C> member = address_of(self->record_table_data);
    {
        GT_FRAME(0x10u);
        answer = func_0888F550(game, pointer_cast<Object_0888F550>(member));
    }
    return __builtin_bswap32(answer->fC);
}

GT_FUNCTION(0x08892138u, func_08892138, Word, (Game &game, Ptr<Object_088915E0> self)) {
    return get_header_fourth_word(game, self->record);
}

GT_FUNCTION(0x08892140u, rebuild_entries_from_table, Void, (Game &game, Ptr<Object_088910C0> self)) {
    // Rebuilds the object's entries from its byte-swapped table.
    {
        GT_FRAME(0x20u);
        relocate_file_pointers(game, address_of(self->replay_buffer));
        const Ptr<Object_08892140_table> table = func_0888F548(game, address_of(self->replay_buffer));
        for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(__builtin_bswap32(table->entry_count)); ++index) {
            const Ptr<Object_08892140_entry> offset = __builtin_bswap32(table->entry_offset);
            const Ptr<Object_088A13F4> target = self->target;
            const Ptr<Object_08892140_entry> entry = (index << 5) + offset;
            const u32 second = __builtin_bswap32(entry->f8);
            const u32 first = __builtin_bswap32(entry->f0);
            func_088A13F4(game, target, first, second);
        }
    }
    unrelocate_file_pointers(game, address_of(self->replay_buffer));
}

GT_FUNCTION(0x08892678u, rebuild_owned_replay_entry, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    rebuild_current_replay_entry(game, address_of(self->replay->replay_stream));
}

GT_FUNCTION(0x088928FCu, load_entry_cars_from_table, Word, (Game &game, Ptr<Object_088910E4> self)) {
    // Hands each entry of a byte-swapped table to the object's handler.
    GT_FRAME(0x10u);
    const Ptr<Object_088921E0_1> table = func_0888F548(game, address_of(self->replay_buffer));
    for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(__builtin_bswap32(table->entry_count)); ++index) {
        const Ptr<Object_088928FC_entry> offset = __builtin_bswap32(table->entry_offset);
        const Ptr<Object_08865F04_2> first = self->f8C;
        const Ptr<Object_08865F04_2> second = self->f94;
        const Ptr<Object_088928FC_entry> entry = (index << 5) + offset;
        load_entry_car_from_data(game, self, table, index, __builtin_bswap32(entry->context), first, second, 1u);
    }
    return 0u;
}

GT_FUNCTION(0x08892988u, func_08892988, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return load_entry_cars_from_table(game, self->replay);
}

GT_FUNCTION(0x08892BA4u, clear_and_reset_2, Void, (Game &game, Ptr<Object_08892BA4> self)) {
    GT_FRAME(0x10u);
    gt_libc_memset(game, address_of(self->f0), 0u, 0x26D0u);
    self->f22A8 = 0xFFFFFFFFu;
    self->f22AC = 0xFFFFFFFFu;
}

// func_08892BE0(this, i, src) / func_08892BF8: copies 0x80 bytes into the name slot i at +0x588 /
// 4 bytes into the word i at +0x578.
GT_FUNCTION(0x08892BE0u, func_08892BE0, Void, (Game &game, Ptr<Object_08892BE0> self, u32 index, Ptr<u8> name)) {
    libc_strncpy(game, address_of(self->names[index].f0), name, 0x80u);
}

GT_FUNCTION(0x08892BF8u, func_08892BF8, Void, (Game &game, Ptr<Object_08892BE0> self, u32 index, Ptr<u8> source)) {
    libc_strncpy(game, address_of(self->short_names[index].f0), source, 0x4u);
}

// Stores a global byte flag.
GT_FUNCTION(0x08892C10u, func_08892C10, Void, (Game &game, u32 value)) {
    g_flag_byte = static_cast<u8>(value);
}

// func_08892C1C() -> the byte at 0x08CE2FA4.
GT_FUNCTION(0x08892C1Cu, func_08892C1C, Word, (Game &game)) {
    constexpr u32 kFlagByte = &g_flag_byte;
    return u8_at(game, kFlagByte);
}

GT_FUNCTION(0x08893198u, func_08893198, Void, (Game &)) {
}

GT_FUNCTION(0x08893230u, func_08893230, Void, (Game &game, u32 base_address)) {
    const u32 upper_address = base_address + 0x10000u;
    put(game, upper_address - 0x7BB4u, 0u);
    put8(game, upper_address - 0x7BB8u, 0u);
}

GT_FUNCTION(0x08893244u, func_08893244, Void, (Game &game, Ptr<Object_08893244> self, u32 first, u32 second)) {
    self->f30 = first;
    self->f34 = second;
}

GT_FUNCTION(0x08893258u, func_08893258, Void, (Game &game, Ptr<Object_08893258> self, u32 value)) {
    self->f3 = value;
}

GT_FUNCTION(0x08893260u, get_slot_value, Word, (Game &game, u32 base_address, u32 index)) {
    const u32 value = (((index << 7) - (index << 2) + index) << 3) + base_address;
    return word(game, value + 0x41Cu);
}

GT_FUNCTION(0x08893280u, set_slot_value, Void, (Game &game, Ptr<Object_08893280> self, u32 index, u32 value)) {
    const u32 entry = (((index << 7) - (index << 2) + index) << 3) + self;
    put(game, entry + 0x41Cu, value);
}

// Advances the timer object (a0) to the 64-bit tick count a2:a3, converted to seconds (ticks * 0.001). Keeps the start (+0x8458) or elapsed
// time (+0x8450), calls the callback (+0x30) with {8 or 7, whole seconds} when a countdown second changes, and updates the time left (+0x844C).
GT_FUNCTION(0x088932A0u, update_countdown_timer, Void, (Game &game, Ptr<Object_088932A0> object, Ptr<u32>, u32 tick_lo, u32 tick_hi)) {
    GT_FRAME(0x150u);
    float ticks;
    if (signed_of(compare_signed_int64(game, tick_lo, tick_hi, 0u, 0u)) > 0) {
        ticks = convert_int64_to_float(game, tick_lo, tick_hi);
    } else {
        const float half = convert_int64_to_float(game, (tick_lo & 1u) | ((tick_hi << 31) | (tick_lo >> 1)), tick_hi >> 1);
        ticks = half + half;
    }
    const Ptr<float> at_time = address_of(object->time_value);
    const Ptr<float> at_start = address_of(object->start_time);
    const Ptr<float> at_elapsed = address_of(object->elapsed_time);
    const Ptr<u8> at_active = address_of(object->active_flag);
    const Ptr<float> at_end = address_of(object->end_time);
    const Ptr<float> at_left = address_of(object->left_time);
    const Ptr<Object_088932A0_at_count> at_count = address_of(object->count);
    const float now = psp_mul(ticks, float_of(0x3A83126Fu));
    if (*at_time == 0.0f) *at_start = now;
    else *at_elapsed = now - *at_start;
    const u32 callback = object->callback;
    *at_time = now;
    if (callback == 0u) return;
    const u32 active = *at_active;
    if (active == 0u) return;
    const u32 count = at_count->count;
    if (count != 0u) {
        const float step = psp_mul(static_cast<float>(signed_of(count)), float_of(0x3A83126Fu));
        const u32 left = static_cast<u32>(gt::trunc_word(*at_left - step));
        const u32 remaining = static_cast<u32>(gt::trunc_word((*at_end - now) - step));
        if (left != remaining && signed_of(left) < 4 && signed_of(left) > 0) {
            put(game, frame.at(0u), 8u);
            put(game, frame.at(8u), left);
            low_word_before(game, 8u);
            call_address(game, callback, {object->f34, frame.at(0u), callback});
        }
    }
    const float remaining_time = *at_end - now;
    const u32 whole_left = static_cast<u32>(gt::trunc_word(*at_left));
    const u32 whole_remaining = static_cast<u32>(gt::trunc_word(remaining_time));
    if (whole_left != whole_remaining && signed_of(whole_left) < 4 && signed_of(whole_left) > 0) {
        const u32 handler = object->callback;
        const u32 target = object->f34;
        put(game, frame.at(0x98u), 7u);
        put(game, frame.at(0xA0u), whole_left);
        call_pointer(game, handler, {target, frame.at(0x98u), whole_left});
    }
    *at_left = remaining_time;
    if (remaining_time <= 0.0f) {
        *at_left = 0.0f;
        *at_active = 0u;
    }
}

GT_FUNCTION(0x0889347Cu, set_pending_value_and_difference, Void, (Game &game, Ptr<Object_08893160> self, float first, float second)) {
    const float difference = first - second;
    const u32 upper = self + 0x10000u;
    put(game, upper - 0x7BA4u, bits_of(first));
    put8(game, upper - 0x7BB8u, 1u);
    put(game, upper - 0x7BB4u, bits_of(difference));
}

GT_FUNCTION(0x0889362Cu, func_0889362C, Word, (Game &game, Ptr<Object_08893160> self)) {
    self->f2C = 1u;
    return 1u;
}

// func_08893638(this, v): the word at (the object +0x0) + 0x8460 = v.
GT_FUNCTION(0x08893638u, func_08893638, Void, (Game &game, Ptr<Object_08893638> self, u32 result)) {
    put(game, self->f0 + 0x10000u - 31648u, result);
}

GT_FUNCTION(0x0889364Cu, func_0889364C, Void, (Game &game, Ptr<Object_08865F04_4> self)) {
    reset_callback_and_slots(game, self->f0);
}

GT_FUNCTION(0x08893654u, func_08893654, Void, (Game &)) {
}

GT_FUNCTION(0x0889365Cu, func_0889365C, Void, (Game &game, Ptr<Object_0889365C> self)) {
    reset_row_records(game, self->row_records);
}

GT_FUNCTION(0x08893664u, func_08893664, Void, (Game &game, Ptr<Object_08893664> self)) {
    func_08893230(game, self->f0);
}

GT_FUNCTION(0x0889366Cu, func_0889366C, Void, (Game &game, Ptr<Object_0889366C> self, u32 a1, u32 a2)) {
    func_08893244(game, self->f0, a1, a2);
}

GT_FUNCTION(0x08893674u, func_08893674, Word, (Game &game, Ptr<Object_08893674> session)) {
    return func_08893250(game, session->f0);
}

GT_FUNCTION(0x08893684u, func_08893684, Word, (Game &game, Ptr<Object_08893684> self, u32 index)) {
    return get_slot_value(game, self->f0, index);
}

GT_FUNCTION(0x0889368Cu, func_0889368C, Void, (Game &game, Ptr<Object_08889BB4> self, u32 index, u32 value)) {
    set_slot_value(game, self->f0, index, value);
}

GT_FUNCTION(0x08893694u, func_08893694, Void, (Game &game, Ptr<Object_08889BB4> self, Ptr<u32> event, u32 tick_lo, u32 tick_hi)) {
    update_countdown_timer(game, pointer_cast<Object_088932A0>(self->f0), event, tick_lo, tick_hi);
}

GT_FUNCTION(0x0889369Cu, func_0889369C, Void, (Game &game, Ptr<Object_08865F04_4> self, float elapsed, float current)) {
    set_pending_value_and_difference(game, self->f0, elapsed, current);
}

GT_FUNCTION(0x088936A4u, invoke_object_callback, Word, (Game &game, Ptr<Object_088936A4> self, Ptr<Object_0889349C_1> text)) {
    const Ptr<Object_088932A0> object = self->f0;
    GT_FRAME(0x10u);
    return invoke_stored_callback(game, object, text);
}

// func_088936C0(holder) -> the float at +0x844C of the object it points to.
GT_FUNCTION(0x088936C0u, func_088936C0, Float, (Game &game, Ptr<Object_08889BB4> self)) {
    const u32 base = self->f0 + 0x10000u;
    return float_at(game, base - 0x7BB4u);
}

// func_088936D4(holder) -> tail jump to swap_and_copy_buffers(holder->+0).
GT_FUNCTION(0x088936D4u, func_088936D4, Word, (Game &game, Ptr<Object_088936D4> self)) {
    return swap_and_copy_buffers(game, self->buffers);
}

GT_FUNCTION(0x088936DCu, func_088936DC, Word, (Game &game, Ptr<Object_08865F04_4> self)) {
    return func_0889362C(game, self->f0);
}

// The float at +0x8450 of the inner object.
GT_FUNCTION(0x088936E4u, func_088936E4, Float, (Game &game, Ptr<Object_088936E4> self)) {
    const u32 address = self->f0 + 0x10000u;
    return float_at(game, address - 0x7BB0u);
}

// get_screen_widget_record(holder, i) -> *holder + 1000 * i + 332 * (signed byte at +0x1 of *holder) + 0x38.
GT_FUNCTION(0x08893730u, get_screen_widget_record, Word, (Game &game, Ptr<Object_08893730> self, u32 index)) {
    const Ptr<Object_08893730_base> base = self->widget_record_base;
    const auto row = static_cast<u32>(base->row);
    return index * 1000u + row * 332u + base + 0x38u;
}

GT_FUNCTION(0x0889387Cu, func_0889387C, Void, (Game &game, Ptr<Object_08889BB4> self)) {
    swap_buffers_and_notify(game, pointer_cast<Object_088932A0>(self->f0));
}

// Own body, not guarded_singleton: the asm leaves v0 = the high half of the slot address (lui v0 at 088939C4,
// read by the addiu at 088939D0), not a constant; v1 = the high half of the guard address (lui v1 at 088939C0).
GT_FUNCTION(0x08893990u, Class_08CC1D78_construct, Word, (Game &game, Ptr<Object_08893990> self)) {
    GT_FRAME(0x10u);
    const Ptr<s8> guard = &g_08D75EA8;
    const Ptr<Object_08893990_slot> slot = &g_08D75EB0;
    const u32 vtable = methods_08CC1D78;
    const Ptr<Object_08893054> obj = static_cast<u32>(operator_new(game, 0x8468u));
    construct_grouped_record_tables(game, obj);
    self->f0 = obj;
    u32 result = (slot + 0x8000u) & 0xFFFF0000u;
    if (*guard == 0) {
        const u32 first = static_cast<u32>(cxa_guard_acquire(game, guard));
        result = first;
        if (first != 0u) {
            slot->method_table = vtable;
            const u32 release = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(guard)));
            result = release;
        }
    }
    self->f4 = slot;
    return result;
}

GT_FUNCTION(0x08893AC8u, clear_table_record_fields, Void, (Game &game, Ptr<Object_08893AC8> self)) {
    self->f120 = 0u;
    put16(game, self, 0u);
    self->f2 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->fE = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->f138 = 0u;
    self->f139 = 0u;
    self->f124 = 0u;
    for (const u32 offset : {0x143u, 0x144u, 0x145u, 0x146u, 0x147u}) self->f0[offset] = 0u;
}

// find_gadget_id_by_name(text) -> the index of the first of the 10 strings listed at 0x08CDD054 that gt_libc_strcmp(text, string)
// calls equal (0), or -1.
GT_FUNCTION(0x08893B0Cu, find_gadget_id_by_name, Word, (Game &game, u32, Ptr<u8> text)) {
    constexpr u32 kStrings = table_gadget_names;
    GT_FRAME(0x20u);
    for (u32 index = 0u; index < 10u; ++index) {
        if (gt_libc_strcmp(game, text, word(game, kStrings + index * 4u)) == 0u) {
            return index;
        }
    }
    return 0xFFFFFFFFu;
}

// copy_array_contents(dst, src): the object *dst takes src's +0x4, and its smaller 32-byte-element count's worth of
// the data +0x8 is copied (gt_libc_memcpy, tail call).
GT_FUNCTION(0x08893C40u, copy_array_contents, Word, (Game &game, Ptr<Object_08893C40> self, Ptr<Object_08893C40_1> object)) {
    const Ptr<Object_08893C40_from> from = object->f0;
    const Ptr<Object_08893C40_target> to = self->f0;
    to->count = from->f4;
    const Ptr<Object_08893C40_target> target = self->f0;
    const Ptr<Object_08893C40_from> source = object->f0;
    const u32 mine = target->f0;
    const u32 theirs = source->f4;
    return gt_libc_memcpy(game, target->f8, source->f8, (mine < theirs ? mine : theirs) << 5);
}

GT_FUNCTION(0x08893C78u, free_object_payload, Word, (Game &game, Ptr<Object_08893C78> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08893C78_result> object = self->f0;
    const u32 payload = object->payload;
    Ptr<Object_08893C78_result> result = object;
    if (payload != 0u) {
        gt_libc_free(game, payload);
        const Ptr<Object_08893C78_result> current = self->f0;
        result = current;
        current->payload = 0u;
        self->f0->f4 = 0u;
    }
    return result;
}

// release_object_and_payload(this): free_object_payload(this), then the virtual +0x0 of the object +0x4 (with the word +0x0) when set, and
// both members cleared.
GT_FUNCTION(0x08893CC0u, release_object_and_payload, Void, (Game &game, Ptr<Object_08890418_1> self)) {
    GT_FRAME(0x10u);
    (void)free_object_payload(game, pointer_cast<Object_08893C78>(self));
    const Ptr<Object_08893CC0_object> object = self->f4;
    if (object == 0u) return;
    call_pointer(game, *object->method_table, {object, self->record});
    self->record = 0u;
    self->f4 = 0u;
}

// func_08893D08(this): the object's (+0x0) +0x4 = 0.
GT_FUNCTION(0x08893D08u, func_08893D08, Void, (Game &game, Ptr<Object_08893D08> self)) {
    self->f0->f4 = 0u;
}

GT_FUNCTION(0x08893D14u, func_08893D14, Word, (Game &game, Ptr<Object_0888E77C_4> self)) {
    return self->f0->f4;
}

GT_FUNCTION(0x08893D20u, func_08893D20, Word, (Game &game, Ptr<Object_08893D20> self)) {
    return self->f0->f8;
}

GT_FUNCTION(0x08893D2Cu, func_08893D2C, Word, (Game &game, Ptr<Object_08893D2C> self)) {
    return self->f0->f8;
}

GT_FUNCTION(0x08893D38u, func_08893D38, Word, (Game &game, Ptr<Object_08893D38> self, u32 index)) {
    const Ptr<Object_08893D38_inner> inner = self->f0;
    return inner->f8 + index * 32u;
}

// set_element_at(this, i, record): copies the 32-byte record to entry i of (*this)->+8 (all eight words are read before
// any is written) and raises (*this)->+4 to i when it was below.
GT_FUNCTION(0x08893D4Cu, set_element_at, Void, (Game &game, Ptr<Object_08893D4C> self, u32 i, Ptr<u32> record)) {
    u32 words[8];
    for (u32 k = 0u; k < 8u; ++k) words[k] = record[k];
    const Ptr<Object_08893D4C_entry> entry = (i << 5) + self->owner->f8;
    entry->f1C = words[7];
    for (u32 k = 0u; k < 7u; ++k) entry->f0[k] = words[k];
    const Ptr<Object_08893D4C_owner> owner = self->owner;
    const u32 answer = owner->count < i ? 1u : 0u;
    if (answer != 0u) owner->count = i;
}

GT_FUNCTION(0x08893DBCu, func_08893DBC, Word, (Game &game, Ptr<Object_08893DBC> self)) {
    const u32 value = self->f0;
    return (word(game, value + 4u) << 5) + 4u;
}

// 0x08893ED8 (a0 = self): a 12-byte block from 0x08B62344 is stored at self+0; self+4 gets the object at 0x08D75EC0,
// which is created (vtable 0x08CC1DA8, 0x08B6441C / 0x08B64494 guard) when the guard byte at 0x08D75EB8 is clear.
// Tail call 0x08893BAC(self, 0x40).
GT_FUNCTION(0x08893ED8u, Class_08CC1DA8_construct, Word, (Game &game, Ptr<Object_08893ED8> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08893ED8_block> block = static_cast<u32>(operator_new(game, 0x0Cu));
    block->f0 = 0u;
    block->f4 = 0u;
    block->f8 = 0u;
    self->f0 = block;
    const Ptr<u8> guard = table_08D75EB8;
    const Ptr<u32> object = pointer_cast<u32>(&g_08D75EC0);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(*guard))) == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(guard))) != 0u) {
            *object = methods_08CC1DA8;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
    }
    self->f4 = object;
    frame.close();
    return reallocate_cleared_entries(game, pointer_cast<Object_08893BAC>(self), 0x40u);
}

// Starts a replay from the recorded data: every object that answers gets its record, the course, the cars and the rest are read from the
// buffer, and the shortest record gives the length (three seconds more for the first kind of replay).
GT_FUNCTION(0x08892684u, start_replay_playback, Void, (Game &game, Ptr<Object_088910E4> self)) {
    VariableFrame frame(game, 0x60u);
    const auto stored = [&](u32 address) { return __builtin_bswap32(word(game, address)); };
    const Ptr<Object_0888F53C> buffer = address_of(self->replay_buffer);
    const Ptr<Object_088921E0_1> data = func_0888F548(game, buffer);
    const u32 count = stored(data + 0xE8u);
    const Ptr<u32> objects = frame.alloca_bytes(count * 4u, 0x1Eu, 4u);
    collect_answered_slot_objects(game, self->f94, objects, count);
    s32 length = 0x7FFFFFFF;
    if (signed_of(count) > 0) {
        for (u32 index = 0u; index != count; ++index) {
            const u32 object = objects[index];
            const u32 record = get_secondary_entry_data(game, pointer_cast<u32>(buffer), index);
            func_0889604C(game, object, record, get_secondary_entry_word(game, pointer_cast<u32>(buffer), index));
            const s32 record_length = signed_of(stored(get_secondary_entry_address(game, pointer_cast<u32>(buffer), index) + 0x10u));
            if (record_length > 0) length = std::min(length, record_length);
        }
    }
    length = std::min(length, signed_of(stored(data + 0xE0u)));
    const bool first_kind = stored(data + 0x68u) == 1u;
    if (first_kind) {
        length += 0xB4;
        reset_object(game, address_of(self->replay_stream));
    }
    const u32 course = frame.at(0u);
    Class_08CC36F8_construct(game, course);
    read_header_front_part(game, buffer, course);
    is_same_course_2(game, self->f8C + 4u, course);
    if (stored(func_0888F548(game, buffer) + 0x68u) == 1u) func_088D4DC8(game, self->f8C + 4u, 1u);
    release_owned_object(game, course);
    const u32 rest = unpack_record_and_advance(game, pointer_cast<Object_088DA030>(self->f8C), stored(data + 0xA4u));
    call_member_virtual(game, pointer_cast<Object_088DA088>(self->f8C), rest);
    read_header_block(game, buffer, self->f98);
    read_header_array(game, buffer, self->f9C);
    func_088DAD00(game, self->f8C, static_cast<u32>(length));
    compute_buffer_end(game, self->f90, stored(data + 0xBCu));
    load_selection_from_buffer(game, pointer_cast<Object_088988B4>(self->f94), stored(data + 0xCCu), stored(data + 0xD8u));
    for (u32 index = 0u; signed_of(index) < signed_of(stored(data + 0xD8u)); ++index) {
        const u32 car = stored(stored(data + 0xDCu) + index * 32u);
        load_entry_car_from_data(game, self, data, index, car, self->f8C, self->f94, 0u);
    }
    const Ptr<Object_08865F04_2> object = self->f94;
    call_virtual(game, object, 0x1Cu, {object});
}

} // namespace gt::game
