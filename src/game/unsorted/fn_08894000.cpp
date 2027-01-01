// Functions from 08894000 on, in address order.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08894020u, func_08894020, Word, (Game &)) {
    return 48u;
}

GT_FUNCTION(0x08894028u, release_handle_2, Void, (Game &game, Ptr<Object_08890448_1> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08894028_object> object = self->f4;
    if (object == 0u) return;
    call_pointer(game, *object->method_table, {object, self->f0});
    self->f0 = 0u;
    self->f4 = 0u;
}

GT_FUNCTION(0x088940E4u, func_088940E4, Word, (Game &game, Ptr<Object_088940E4> self)) {
    return self->f0;
}

GT_FUNCTION(0x088940ECu, func_088940EC, Word, (Game &game, Ptr<Object_08890448_1> self)) {
    return self->f0;
}

GT_FUNCTION(0x08894100u, func_08894100, Word, (Game &game, Ptr<Object_08894100> self)) {
    return self->f0 + 4u;
}

GT_FUNCTION(0x0889410Cu, func_0889410C, Word, (Game &game, Ptr<Object_0889410C> self)) {
    return self->f0 + 0x4u;
}

// Copies four words of a1 into the object behind self.
GT_FUNCTION(0x08894118u, copy_four_words, Word, (Game &game, Ptr<Object_08894118> self, Ptr<Object_08894118_1> source)) {
    const Ptr<Object_08894118_result> object = self->f0;
    const u32 last = source->fC;
    const u32 first = source->f0;
    const u32 second = source->f4;
    const u32 third = source->f8;
    object->f10 = last;
    object->f4 = first;
    object->f8 = second;
    object->fC = third;
    return object;
}

GT_FUNCTION(0x08894140u, func_08894140, Word, (Game &game, Ptr<Object_08894140> self)) {
    return self->f0 + static_cast<std::uint32_t>(20);
}

// func_0889414C(this) -> the object at +0x0, plus 0x14.
GT_FUNCTION(0x0889414Cu, func_0889414C, Word, (Game &game, Ptr<Object_0889414C> self)) {
    return self->f0 + 0x14u;
}

// Copies a pair into the target object.
GT_FUNCTION(0x08894158u, func_08894158, Word, (Game &game, Ptr<Object_08894158> self, Ptr<Object_08894158_1> object)) {
    const Ptr<Object_08894158_target> target = self->f0;
    const u32 second = object->f4;
    const u32 first = object->f0;
    target->f18 = second;
    target->f14 = first;
    return second;
}

GT_FUNCTION(0x08894170u, func_08894170, Word, (Game &game, Ptr<Object_08894170> self)) {
    return self->f0 + static_cast<std::uint32_t>(28);
}

// Object member addresses: func_0889417C (+0x1C), func_08894100 (+0x4) of the object +0x0; func_08829314 (+0xC) of the
// object +0x18; organizer::func_0885EE70 (+0x3F80), the handler of Organizer::get_game_condition, itself unregistered (+0x3F88), func_0885E710 (+0x5CC) of the object +0x0.
GT_FUNCTION(0x0889417Cu, func_0889417C, Word, (Game &game, Ptr<Object_0889417C> self)) {
    return self->f0 + 28u;
}

// Copies a pair into the target object.
GT_FUNCTION(0x08894188u, func_08894188, Word, (Game &game, Ptr<Object_08894188> self, Ptr<Object_08894188_1> object)) {
    const Ptr<Object_08894188_target> target = self->f0;
    const u32 second = object->f4;
    const u32 first = object->f0;
    target->f20 = second;
    target->f1C = first;
    return second;
}

// ---- 0x08894328: byte-identical body to 0x08862C4C. ----
GT_FUNCTION(0x08894328u, release_handle_3, Void, (Game &game, Ptr<Object_08894328> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08894328_inner> inner = self->inner;
    if (inner == 0u) return;
    const Ptr<Object_08894328_vtable> vtable = inner->method_table;
    const u32 target = vtable->call_target;
    call_pointer(game, target, {inner, self->handle});
    self->handle = 0u;
    self->inner = 0u;
}

// 0x0889464C: 0x08898EE8(a0), the vtable 0x08CC1E08 at +0, and the word at +0x54 cleared; v0 keeps the vtable.
GT_FUNCTION(0x0889464Cu, Class_08CC1E08_construct, Word, (Game &game, Ptr<Object_0889464C> self)) {
    GT_FRAME(0x10u);
    func_08898EE8(game, pointer_cast<Object_08898E64>(self));
    self->method_table = methods_08CC1E08;
    self->count = 0u;
    return methods_08CC1E08;
}

GT_FUNCTION(0x08894680u, Class_08CC1E08_construct_2, Void, (Game &game, Ptr<Object_0889464C> self)) {
    GT_FRAME(0x10u);
    {
        func_08898EE8(game, pointer_cast<Object_08898E64>(self));
        self->method_table = methods_08CC1E08;
    }
    self->count = 0u;
}

GT_FUNCTION(0x088946B4u, func_088946B4, Word, (Game &game, Ptr<Object_0889464C> self)) {
    self->method_table = methods_08CC1E08;
    return release_base_member_and_vtable(game, pointer_cast<Object_08898F78>(self));
}

GT_FUNCTION(0x088946C4u, Class_08CC1E08_destroy, Word, (Game &game, Ptr<Object_0889464C> self)) {
    self->method_table = methods_08CC1E08;
    return release_base_member_and_vtable(game, pointer_cast<Object_08898F78>(self));
}

GT_FUNCTION(0x088946D4u, Class_08CC1E08_destroy_and_free, Void, (Game &game, Ptr<Object_0889464C> self)) {
    self->method_table = methods_08CC1E08;
    {
        GT_FRAME(0x10u);
        release_base_member_and_vtable(game, pointer_cast<Object_08898F78>(self));
    }
    operator_delete(game, self);
}

// Writes a "/", 2 header and advances the object's counter, filling the amount for its current stage.
GT_FUNCTION(0x08894708u, Class_08CC1E08_advance_stage_counter_and_amount, Word, (Game &game, Ptr<Object_0889464C> self, Ptr<Object_08894708_1> out)) {
    out->f0 = 0x2Fu;
    out->f1 = 0x2u;
    const s32 count = static_cast<s32>(self->count + 1u);
    self->count = static_cast<u32>(count);
    if (count < 0x12C) {
        out->f8 = 0x400u;
    } else if (count < 0x258) {
        out->fA = 0x1000u;
    } else if (count < 0x384) {
        out->fC = 0x800u;
    } else if (count < 0x4B0) {
        out->fA = 0x1000u;
    } else {
        self->count = 0u;
    }
    return 1u;
}

GT_FUNCTION(0x08894770u, Class_08CC1E08_serialize_to_buffer, Word, (Game &game, Ptr<Object_0889464C> self, u32, Ptr<u8> destination)) {
    GT_FRAME(0x10u);
    const u32 size = get_aligned_size(game);
    gt_libc_memset(game, destination, 0u, size);
    const u32 value = self->count;
    for (u32 byte = 0u; byte < 4u; ++byte) destination[byte] = value >> (8u * byte);
    return destination + get_aligned_size(game);
}

// Class_08CC1EA0_construct (a0 = object, a1 -> +0x54, a2 -> +0x58): func_08898EE8(object) builds the base and 0x08CC1EA0 replaces
// the vtable; v0 ends as that vtable.
GT_FUNCTION(0x088947F8u, Class_08CC1EA0_construct, Word, (Game &game, Ptr<Object_088947F8> self, Ptr<Object_088947F8_1> at_54, u32 at_58)) {
    GT_FRAME(0x10u);
    func_08898EE8(game, pointer_cast<Object_08898E64>(self));
    self->f58 = at_58;
    self->method_table = methods_08CC1EA0;
    self->target_object = at_54;
    return methods_08CC1EA0;
}

// Class_08CC1EA0_construct_2(this, a, b): func_08898EE8(this, a, b), +0x58 = b, vtable 0x08CC1EA0, +0x54 = a.
GT_FUNCTION(0x08894848u, Class_08CC1EA0_construct_2, Void, (Game &game, Ptr<Object_088947F8> self, Ptr<Object_088947F8_1> a, u32 b)) {
    {
        GT_FRAME(0x10u);
        (void)func_08898EE8(game, pointer_cast<Object_08898E64>(self));
    }
    self->f58 = b;
    self->method_table = methods_08CC1EA0;
    self->target_object = a;
}

GT_FUNCTION(0x08894898u, func_08894898, Word, (Game &game, Ptr<Object_088947F8> self)) {
    self->method_table = methods_08CC1EA0;
    return release_base_member_and_vtable(game, pointer_cast<Object_08898F78>(self));
}

GT_FUNCTION(0x088948A8u, Class_08CC1EA0_destroy, Word, (Game &game, Ptr<Object_088947F8> self)) {
    self->method_table = methods_08CC1EA0;
    return release_base_member_and_vtable(game, pointer_cast<Object_08898F78>(self));
}

GT_FUNCTION(0x088948B8u, Class_08CC1EA0_destroy_and_free, Void, (Game &game, Ptr<Object_088947F8> self)) {
    self->method_table = methods_08CC1EA0;
    {
        GT_FRAME(0x10u);
        release_base_member_and_vtable(game, pointer_cast<Object_08898F78>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x088948ECu, func_088948EC, Word, (Game &)) {
    return 1u;
}

// Class_08CC1EA0_call_member_and_advance(this, _, n) -> n + get_aligned_size(), after the virtual +0x4C of the object +0x54.
GT_FUNCTION(0x088948F4u, Class_08CC1EA0_call_member_and_advance, Word, (Game &game, Ptr<Object_088947F8> self, u32 forwarded_argument, u32 n)) {
    const Ptr<Object_088947F8_1> object = self->target_object;
    GT_FRAME(0x10u);
    call_pointer(game, object->f0->f4C, {object, forwarded_argument, n});
    return n + get_aligned_size(game);
}

// Class_08CC1EA0_call_member_second_and_advance(this, forwarded_argument, base) -> base + get_aligned_size() after this->+0x54's virtual +0x50.
GT_FUNCTION(0x08894930u, Class_08CC1EA0_call_member_second_and_advance, Word, (Game &game, Ptr<Object_088947F8> self, u32 forwarded_argument, u32 base)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088947F8_1> object = self->target_object;
    call_virtual(game, object, 0x50u, {object, forwarded_argument});
    return base + get_aligned_size(game);
}

// Class_08CC1EA0_send_pair_as_kind_one(this, flag): func_088F88E4(this, flag), then the kind-1 message (send_kind_one_message) to this's pair
// +0x54 / +0x58.
GT_FUNCTION(0x08894998u, Class_08CC1EA0_send_pair_as_kind_one, Void, (Game &game, Ptr<Object_088947F8> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    (void)func_088F88E4(game, pointer_cast<Object_088F88E4>(self), flag);
    put(game, frame.at(0u), self->target_object);
    put(game, frame.at(4u), self->f58);
    send_kind_one_message(game, frame.at(0u), flag);
}

// Class_08CC1EA0_send_pair_as_kind_two(this, flag): func_088F88FC(this, flag), then send_kind_two_message of the 64-bit +0x54 and flag.
GT_FUNCTION(0x088949E8u, Class_08CC1EA0_send_pair_as_kind_two, Void, (Game &game, Ptr<Object_088947F8> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    (void)func_088F88FC(game, pointer_cast<Object_088F88FC>(self), flag);
    put(game, frame.at(0u), self->target_object);
    put(game, frame.at(4u), self->f58);
    send_kind_two_message(game, frame.at(0u), flag);
}

GT_FUNCTION(0x08894A38u, Class_08CC1EA0_send_pair_as_kind_seven, Word, (Game &game, Ptr<Object_088947F8> self, u32 flag_word)) {
    GT_FRAME(0x20u);
    const u32 flag = flag_word & 0xFFu;
    const u32 pair_value = frame.at(0x0u);
    func_088F8914(game);
    put(game, pair_value, self->target_object);
    put(game, pair_value + 4u, self->f58);
    return send_kind_seven_message(game, pair_value, flag);
}

// Class_08CC1EA0_send_pair_as_kind_six(self, flag, value): send_pair over self+0x54.
GT_FUNCTION(0x08894A88u, Class_08CC1EA0_send_pair_as_kind_six, Word, (Game &game, Ptr<Object_088947F8> self, u32 flag_word, u32 value)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    func_088F891C(game);
    const u32 copy = frame.at(0u);
    put(game, copy, self->target_object);
    put(game, copy + 4u, self->f58);
    if (flag != 0u && signed_of(value) < 0) {
        return send_default_kind_six_message(game, copy);
    }
    return send_kind_six_message(game, copy, flag != 0u ? value : 0u);
}

// Class_08CC1EA0_send_pair_as_kind_three / Class_08CC1F60_send_pair_as_kind_three(this, _, a, b): func_088F8940(...), then send_kind_three_message(&{this's words +0x54/+0x58 (+0x58/+0x5C)}, ., a, b).
GT_FUNCTION(0x08894B04u, Class_08CC1EA0_send_pair_as_kind_three, Void, (Game &game, Ptr<Object_088947F8> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x20u);
    (void)func_088F8940(game);
    put(game, frame.at(0u), self->target_object);
    put(game, frame.at(4u), self->f58);
    (void)send_kind_three_message(game, frame.at(0u), first, second, third);
}

GT_FUNCTION(0x08894B60u, func_08894B60, Word, (Game &, Ptr<Object_08894B60> first)) {
    return first;
}

GT_FUNCTION(0x08894B68u, func_08894B68, Word, (Game &, u32 first)) {
    return first;
}

// read_packed_halfword(self) -> a signed halfword from three reads of the bit reader at self + 0x28 (read_bits(reader, bits)):
// k = 3 bits, sign = 1 bit, then table[k] + (2k + 1 bits), with table the halfwords at 0x08CDD07C; negated when sign.
GT_FUNCTION(0x08894D88u, read_packed_halfword, Word, (Game &game, Ptr<Object_08894B70> self)) {
    constexpr u32 kTable = data_packed_halfword_table;
    const Ptr<Object_08B1C920> reader = address_of(self->bit_stream);
    GT_FRAME(0x20u);
    const u32 twice = static_cast<u32>(read_bits(game, reader, 3u)) << 1;
    const u32 negative = static_cast<u32>(read_bits(game, reader, 1u));
    const u32 low = static_cast<u32>(read_bits(game, reader, twice + 1u));
    u32 value = static_cast<u32>(static_cast<s32>(static_cast<s16>((low + u16_at(game, kTable + twice)))));
    if (negative != 0u) value = static_cast<u32>(static_cast<s32>(static_cast<s16>((0u - value))));
    return value;
}

// func_088F0F9C with other constants:
GT_FUNCTION(0x08894E10u, func_08894E10, Word, (Game &game, Ptr<Object_08894B70> self)) {
    self->is_done = static_cast<u8>(1u);
    return 1u;
}

GT_FUNCTION(0x08894E1Cu, func_08894E1C, Void, (Game &game, Ptr<Object_08894E1C> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08895074u, get_seventh_word, Word, (Game &game, u32 record)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08895074_object> object = func_08894B68(game, record);
    return __builtin_bswap32(object->seventh_word);
}

GT_FUNCTION(0x08895098u, get_fourth_word, Word, (Game &game, u32 record)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08895098_object> object = func_08894B68(game, record);
    return __builtin_bswap32(object->fC);
}

GT_FUNCTION(0x088950BCu, get_third_word, Word, (Game &game, u32 record)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088950BC_object> object = func_08894B68(game, record);
    return __builtin_bswap32(object->f8);
}

GT_FUNCTION(0x08895544u, dispatch_part_state_by_mode, Word, (Game &game, Ptr<Object_08894B70> self, u32 state)) {
    GT_FRAME(0x10u);
    return call_address(game, self->mode == 1u ? 0x088950E0u : 0x088951FCu, {self, state}).v0;
}

GT_FUNCTION(0x08895A88u, dispatch_by_mode, Word, (Game &game, Ptr<Object_08894B70> self, u32 state)) {
    GT_FRAME(0x10u);
    return call_address(game, self->mode == 1u ? 0x08894F64u : 0x088955D4u, {self, state}).v0;
}

// 0x08895BFC(self): zeroes the gt_libc_memset range word(self) + 0x20 .. word(self + 4), then fills the record
// func_08894B60 returns with zeros (and the byte-swapped word at +0x14), resets the object's counters and zeroes the
// two clear_input_state blocks.
GT_FUNCTION(0x08895BFCu, clear_buffer_and_reset, Void, (Game &game, Ptr<Object_08894B70> self)) {
    GT_FRAME(0x10u);
    gt_libc_memset(game, address_of(self->header->buffer), 0u, self->capacity - 0x20u);
    const Ptr<Object_08894EC4_header> record = func_08894B60(game, self->header);
    record->f8 = 0u;
    record->fC = 0u;
    record->f10 = 0u;
    record->f1C = 0u;
    record->f14 = __builtin_bswap32(self->mode);
    record->f18 = 0u;
    self->buffer_offset = 0x20u;
    const Ptr<Object_08894E24_sub> block = self->f1C;
    self->record_count = 0u;
    self->f10 = 0u;
    clear_input_state(game, pointer_cast<Object_0892B440>(block));
    clear_input_state(game, address_of(block->input_state));
    block->f40 = 0u;
    self->is_done = 0u;
    self->repeat_count = 0u;
}

// 0x08895C9C (a0 = self): a 0x44-byte block with 0x0892B440(block) and 0x0892B440(block+0x20), +0x40 = 0, stored at
// +0x1C; the guarded global 0x08D75ED8 / 0x08D75EE0 (vtable 0x08CC1F30) goes to +0x20; 0x08B1C920(self+0x28) runs and then
// +0x14 / +4 / +0 / +8 / +0xC / +0x24 / byte +0x18 zero; word(self+0x28) is copied to self+0x2C, +0x34 = 0, byte +0x30 = 0.
// v0 = word(self+0x28).
GT_FUNCTION(0x08895C9Cu, Class_08CC1F30_construct, Word, (Game &game, Ptr<Object_08895C9C> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08895C9C_block> block = static_cast<u32>(operator_new(game, 0x44u));
    clear_input_state(game, pointer_cast<Object_0892B440>(block));
    clear_input_state(game, address_of(block->input_state));
    block->f40 = 0u;
    self->block = block;
    if (g_08D75ED8 == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_08D75ED8)) != 0u) {
            g_08D75EE0 = methods_08CC1F30;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75ED8));
        }
    }
    self->f20 = &g_08D75EE0;
    func_08B1C920(game, address_of(self->f28));
    const u32 head = self->f28.f0;
    self->f14 = 0u;
    self->f4 = 0u;
    self->f0 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f24 = 0u;
    self->f18 = 0u;
    self->f28.cursor = head;
    self->f28.bit_count = 0u;
    self->f28.current_byte = 0u;
    return head;
}

// set_sources_and_reset(this, a, b, c): +0x60 = a, with b: +0x6C = b and the byte +0xF8 = 1, else the byte +0xF8 = 0; +0x68 = c, flags
// cleared, the virtual +0x1C(this, 1), +0xFC = 0.
GT_FUNCTION(0x08895E74u, set_sources_and_reset, Void, (Game &game, Ptr<Object_08895E74> self, Ptr<Object_08895E74_1> first, Ptr<Object_08895E74_2> second, u32 third)) {
    self->f60 = first;
    if (second != 0u) {
        self->f6C = second;
        self->is_ready = 1u;
    } else {
        self->is_ready = 0u;
    }
    const u32 target = self->method_table->f1C;
    self->word_id = third;
    self->is_flagged = 0u;
    self->is_suspended = 0u;
    self->state = 0u;
    self->fF0 = 0u;
    self->fF1 = 0u;
    self->counter = 0u;
    {
        GT_FRAME(0x10u);
        (void)call_pointer(game, target, {self, 1u});
    }
    self->fFC = 0u;
}

// Clears the fields of a sub-state.
GT_FUNCTION(0x08895EE4u, func_08895EE4, Void, (Game &game, Ptr<Object_08895E74> self)) {
    self->fF0 = 0u;
    self->f6C = 0u;
    self->is_flagged = 0u;
    self->is_suspended = 0u;
    self->state = 0u;
}

// Class_08CC1F60_is_idle_with_second_set(this) -> 1 when func_0889717C(&this->member20) is clear and the byte at +0xF8 is 1.
GT_FUNCTION(0x08895EFCu, Class_08CC1F60_is_idle_with_second_set, Word, (Game &game, Ptr<Object_08895E74> self)) {
    GT_FRAME(0x10u);
    const bool busy = func_0889717C(game, address_of(self->second_set)) != 0u;
    return (!busy && self->is_ready == 1u) ? 1u : 0u;
}

// Whether the word at self+0x68 equals expected_value.
GT_FUNCTION(0x08895F44u, func_08895F44, Word, (Game &game, Ptr<Object_08895E74> self, u32 expected_value)) {
    const u32 value = self->word_id;
    return value == expected_value ? 1u : 0u;
}

// Class_08CC1F60_rewind_record_buffer(this): when the virtual +0x24(this) is non-zero: clear_buffer_and_reset / reset_read_state(this + 0x70) by the byte +0xA8,
// then +0xB0 = +0xAC = 0 and the byte +0xA9 = 1.
GT_FUNCTION(0x08895F54u, Class_08CC1F60_rewind_record_buffer, Void, (Game &game, Ptr<Object_08895E74> self)) {
    GT_FRAME(0x10u);
    if (call_pointer(game, self->method_table->f24, {self}).v0 == 0u) return;
    if (self->is_flagged == 0u)
        (void)clear_buffer_and_reset(game, address_of(self->record_stream));
    else
        (void)reset_read_state(game, address_of(self->record_stream));
    self->fB0 = 0u;
    self->is_suspended = 1u;
    self->fAC = 0u;
}

// Class_08CC1F60_finish_stream_if_active(self): nothing unless self's virtual slot 0x24 answers nonzero; then self->+0xA9 (byte) = 0 and, with
// part = self + 0x70: a tail jump to func_08894E10(part) when self->+0xA8 is set, otherwise write_header_once(part) and a
// tail jump to set_seventh_word(part, self->+0xAC).
GT_FUNCTION(0x08895FBCu, Class_08CC1F60_finish_stream_if_active, Word, (Game &game, Ptr<Object_08895E74> self)) {
    u32 result = 0u;
    const Ptr<Object_08894B70> part = address_of(self->record_stream);
    GT_FRAME(0x10u);
    if ((result = call_virtual(game, self, 0x24u, {self}).v0) == 0u) return result;
    const u32 answer = self->is_flagged;
    self->is_suspended = 0u;
    if (answer != 0u) { frame.close();
        return func_08894E10(game, part);  }
    write_header_once(game, part);
    frame.close();
    return set_seventh_word(game, part, self->fAC);
}

// func_08896040(this): byte +0xA8 = 0, then initialize_mnpl_buffer(this + 0x70) (tail call).
GT_FUNCTION(0x08896040u, func_08896040, Void, (Game &game, Ptr<Object_08896040> self, Ptr<Object_08894B60> owner, u32 count)) {
    self->is_attached = 0u;
    initialize_mnpl_buffer(game, address_of(self->mnpl_buffer), owner, count);
}

// func_0889604C(this): the byte at +0xA8 = 1, then attach_source_buffer(this + 0x70).
GT_FUNCTION(0x0889604Cu, func_0889604C, Void, (Game &game, Ptr<Object_0889604C> self, Ptr<Object_08894B60> source, u32 value)) {
    self->is_attached = 1u;
    attach_source_buffer(game, address_of(self->mnpl_buffer), source, value);
}

// Clears the word +0xEC and the byte +0xF0, then tail-jumps to initialize_mnpl_buffer(self + 0xB4); v0 = self.
GT_FUNCTION(0x0889605Cu, func_0889605C, Void, (Game &game, Ptr<Object_0889605C> self, Ptr<Object_08894B60> owner, u32 count)) {
    self->state = 0u;
    self->fF0 = 0u;
    initialize_mnpl_buffer(game, address_of(self->source_buffer), owner, count);
}

GT_FUNCTION(0x08896070u, attach_source_and_reset, Void, (Game &game, Ptr<Object_0889605C> self, Ptr<Object_08894B60> source, u32 value)) {
    self->state = 1u;
    self->fF0 = 0u;
    self->fF1 = 0u;
    attach_source_buffer(game, address_of(self->source_buffer), source, value);
}

// Class_08CC1F60_forward_input_if_allowed(this, x): forward_input_to_held_object(+0x6C, x) when there is a +0x6C object, x, the byte +0xA8 clear,
// func_0889717C(this + 0x20) false and the bytes +0xB / +0x8 clear.
GT_FUNCTION(0x0889617Cu, Class_08CC1F60_forward_input_if_allowed, Void, (Game &game, Ptr<Object_08895E74> self, u32 x)) {
    // v0 at every return is the last value tested.
    u32 tested = self->f6C;
    if (tested != 0u && x != 0u) {
        tested = self->is_flagged;
        if (tested == 0u) {
            {
                GT_FRAME(0x10u);
                tested = func_0889717C(game, address_of(self->second_set));
            }
            if (tested == 0u) tested = self->fB;
            if (tested == 0u) tested = self->f8;
            if (tested == 0u) {
                forward_input_to_held_object(game, self->f6C, x);
                return;
            }
        }
    }
}

// True when the flag at +0xA8 is set and the one at +0xA9 is not.
GT_FUNCTION(0x08896204u, Class_08CC1F60_is_flagged_and_not_suspended, Word, (Game &game, Ptr<Object_08895E74> self)) {
    const u32 result = self->is_flagged != 0u && self->is_suspended == 0u ? 1u : 0u;
    return result;
}

GT_FUNCTION(0x08896350u, Class_08CC1F60_fetch_word_and_byte, Word, (Game &game, Ptr<Object_08895E74> self, Ptr<Object_08896350_1> object, Ptr<u8> destination)) {
    GT_FRAME(0x10u);
    object->f0 = func_0892B918(game, self->word_id);
    *destination = func_0892B940(game, self->word_id);
    return 1u;
}

// count_unmasked_cars with other constants:
GT_FUNCTION(0x088963A4u, Class_08CC1F60_query_second_object, Word, (Game &game, Ptr<Object_08895E74> self)) {
    const Ptr<Object_08895E74_2> member = self->f6C;
    if (member == 0u) return 0u;
    return func_0892BB84(game, member);
}

// Class_08CC1F60_clear_aligned_block(_, _, buffer) -> buffer + get_aligned_size(): the get_aligned_size() bytes of buffer cleared (gt_libc_memset).
GT_FUNCTION(0x08896524u, Class_08CC1F60_clear_aligned_block, Word, (Game &game, Ptr<Object_08895E74>, Ptr<Object_08895E74>, Ptr<u8> buffer)) {
    GT_FRAME(0x10u);
    const u32 size = get_aligned_size(game);
    (void)gt_libc_memset(game, buffer, 0u, size);
    return buffer + get_aligned_size(game);
}

// Class_08CC1F60_skip_aligned_block(a0, a1, base) -> base + get_aligned_size(a0, a1, base).
GT_FUNCTION(0x08896564u, Class_08CC1F60_skip_aligned_block, Word, (Game &game, Ptr<Object_08895E74>, Ptr<Object_08895E74>, u32 base)) {
    GT_FRAME(0x10u);
    return base + get_aligned_size(game);
}

// Class_08CC1F60_send_pair_as_kind_one(this, flag): pair_flag with func_088F88E4 and send_kind_one_message.
GT_FUNCTION(0x088965B8u, Class_08CC1F60_send_pair_as_kind_one, Word, (Game &game, Ptr<Object_08895E74> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    (void)func_088F88E4(game, pointer_cast<Object_088F88E4>(self), flag);
    put(game, frame.at(0u), self->f58);
    put(game, frame.at(4u), self->f5C);
    return send_kind_one_message(game, frame.at(0u), flag);
}

// Class_08CC1F60_send_pair_as_kind_two(this, flag): pair_flag with func_088F88FC and send_kind_two_message.
GT_FUNCTION(0x08896608u, Class_08CC1F60_send_pair_as_kind_two, Word, (Game &game, Ptr<Object_08895E74> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    (void)func_088F88FC(game, pointer_cast<Object_088F88FC>(self), flag);
    put(game, frame.at(0u), self->f58);
    put(game, frame.at(4u), self->f5C);
    return send_kind_two_message(game, frame.at(0u), flag);
}

// Class_08CC1F60_send_pair_as_kind_seven(this, flag): func_088F8914(this, flag's low byte), then send_kind_seven_message(&pair, that byte) with pair the
// words at this + 0x58 / + 0x5C.
GT_FUNCTION(0x08896658u, Class_08CC1F60_send_pair_as_kind_seven, Word, (Game &game, Ptr<Object_08895E74> self, u32 low_word)) {
    const u32 low = low_word & 0xFFu;
    GT_FRAME(0x20u);
    func_088F8914(game);
    const u32 answer = self->f58;
    const u32 value = self->f5C;
    put(game, frame.at(0u), answer);
    put(game, frame.at(4u), value);
    return send_kind_seven_message(game, frame.at(0u), low);
}

// Class_08CC1F60_send_pair_as_kind_six(self, flag, value): send_pair over self+0x58.
GT_FUNCTION(0x088966A8u, Class_08CC1F60_send_pair_as_kind_six, Word, (Game &game, Ptr<Object_08895E74> self, u32 flag_word, u32 value)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    func_088F891C(game);
    const u32 copy = frame.at(0u);
    put(game, copy, self->f58);
    put(game, copy + 4u, self->f5C);
    if (flag != 0u && signed_of(value) < 0) {
        return send_default_kind_six_message(game, copy);
    }
    return send_kind_six_message(game, copy, flag != 0u ? value : 0u);
}

GT_FUNCTION(0x08896724u, Class_08CC1F60_send_pair_as_kind_three, Void, (Game &game, Ptr<Object_08895E74> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x20u);
    (void)func_088F8940(game);
    put(game, frame.at(0u), self->f58);
    put(game, frame.at(4u), self->f5C);
    (void)send_kind_three_message(game, frame.at(0u), first, second, third);
}

// Class_08CC1F60_update_input_record(this, state, extra): with this[0x6C] non-zero and this[0xA8] set, a set byte this[0xA9] is cleared when dispatch_part_state_by_mode(this + 0x70) answers 0 (mode 0); with this[0xA8] clear, this[0xC] clear picks func_0892BB10() -> copy_input_state(state, ..), clear_input_state(state) and state[0xE] = 1 (mode 0); this[0xC] set and this[0xB] set the same with state[0xA] = 1
// (mode 0); this[0xC] set and this[0xB] clear only copy_input_state(state, func_0892BB10()) (mode 1); then a set this[0xA9] with dispatch_by_mode(this + 0x70, state) == 0 clears it, set_seventh_word(this + 0x70, this[0xAC]) runs and this[0xB0] = this[0xAC]. advance_part_input_state(this, state) follows; this[0xFC] is -1 unless the mode is 1: then update_input_state_check_halfwords(this) == 0 sets
// it to 0 and otherwise increments it. With this[0x60] and this[0x6C] non-zero and this[0xB] clear, the 8 entries of func_0892B968() (when its [4] is non-zero) each ask func_0892B428(o, i) and call the virtual slot 0xC4 of this[0x60] with (extra, i) for those answered. v0 = 1.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, self + 0x6Cu) != 0u)`; `if (byte_u(rt, self + 0xA8u) != 0u)`; `if (byte_u(rt, self + 0xA9u) != 0u)`; `if (call_set(rt, ctx, 0x08895544u, {sink}) == 0u) put8(rt, self + 0xA9u, 0u);`; `if (byte_u(rt, self + 0xCu) == 0u || byte_u(rt, self + 0xBu) != 0u)`; `put16(rt, state + (byte_u(rt, self + 0xCu) == 0u ? 0xEu : 0xAu), 1u);`; `if (byte_u(rt, self + 0xA9u) != 0u && call_set(rt, ctx, 0x08895A88u, {sink, state}) == 0u)`; `if (mode != 1u)`; `} else if (call_set(rt, ctx, 0x08896228u, {self}) == 0u)`; `if (word(rt, self + 0x60u) != 0u && word(rt, self + 0x6Cu) != 0u && byte_u(rt, self + 0xBu) == 0u)`; `if (word(rt, table + 4u) != 0u)`; `for (u32 i = 0u; i != 8u;)`; `if (asked != 0u)`
GT_FUNCTION(0x08896780u, Class_08CC1F60_update_input_record, Word, (Game &game, Ptr<Object_08895E74> self, u32 state, u32 extra)) {
    GT_FRAME(0x20u);
    u32 mode = 0u;  // s3
    const Ptr<Object_08894B70> sink = address_of(self->record_stream);
    if (self->f6C != 0u) {
        if (self->is_flagged != 0u) {
            if (self->is_suspended != 0u) {
                if (dispatch_part_state_by_mode(game, sink, state) == 0u) self->is_suspended = 0u;
            }
        } else {
            if (self->fC == 0u || self->fB != 0u) {
                const u32 offset = self->fC == 0u ? 0xEu : 0xAu;
                const u32 level = func_0892BB10(game, self->f6C);
                copy_input_state(game, state, level);
                clear_input_state(game, state);
                put16(game, state + offset, 1u);
            } else {
                mode = 1u;
                const u32 level = func_0892BB10(game, self->f6C);
                copy_input_state(game, state, level);
            }
            if (self->is_suspended != 0u && dispatch_by_mode(game, sink, state) == 0u) {
                self->is_suspended = 0u;
                set_seventh_word(game, sink, self->fAC);
                self->fB0 = self->fAC;  // the delay slot of the j
            }
        }
    }
    advance_part_input_state(game, self, state);
    if (mode != 1u) {
        self->fFC = 0xFFFFFFFFu;
    } else if (update_input_state_check_halfwords(game, self) == 0u) {
        self->fFC = 0u;  // the delay slot of the beql
    } else {
        self->fFC += 1u;
    }
    if (self->f60 != 0u && self->f6C != 0u && self->fB == 0u) {
        const Ptr<Object_0892B428> table = func_0892B968(game, self->f6C);
        if (table->f4 != 0u) {
            for (u32 i = 0u; i != 8u;) {
                const u32 asked = func_0892B428(game, table, i);
                const u32 entry = i;
                ++i;  // the delay slot of the beqz
                if (asked != 0u) {
                    const Ptr<Object_08895E74_1> owner = self->f60;
                    call_virtual(game, owner, 0xC4u, {owner, extra, entry});
                }
            }
        }
    }
    return 1u;
}

// Class_08CC1F60_construct_2(this, a, b): func_08898EE8(this), vtable 0x08CC1F60, +0x68 = -1, +0x58 = a, +0x5C = b, +0x60 = +0x6C = 0,
// Class_08CC1F30_construct_2(this + 0x70), flags and words cleared, Class_08CC1F30_construct_2(this + 0xB4), byte +0xF8 = 1, more words cleared.
GT_FUNCTION(0x08896A08u, Class_08CC1F60_construct_2, Void, (Game &game, Ptr<Object_08895E74> self, u32 a, u32 b)) {
    GT_FRAME(0x10u);
    (void)func_08898EE8(game, pointer_cast<Object_08898E64>(self));
    self->method_table = pointer_cast<Object_08895E74_0>(methods_08CC1F60);
    self->word_id = 0xFFFFFFFFu;
    self->f58 = a;
    self->f5C = b;
    self->f60 = 0u;
    self->f6C = 0u;
    (void)Class_08CC1F30_construct_2(game, address_of(self->record_stream));
    self->is_flagged = 0u;
    self->is_suspended = 0u;
    self->fAC = 0u;
    self->fB0 = 0u;
    (void)Class_08CC1F30_construct_2(game, address_of(self->dispatch_stream));
    self->is_ready = 1u;
    self->fFC = 0u;
    self->state = 0u;
    self->fF0 = 0u;
    self->counter = 0u;
}

GT_FUNCTION(0x08896AA0u, destroy_two_callback_members, Word, (Game &game, Ptr<Object_08895E74> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08895E74_0>(methods_08CC1F60);
        func_08B1C950(game);
        const Ptr<Object_08896AA0_first> first = pointer_cast<Object_08896AA0_first>(self->dispatch_stream.f20);
        if (first != 0u) {
            const u32 fn = first->callback->f0;
            call_pointer(game, fn, {first, self->dispatch_stream.f1C});
            self->dispatch_stream.f20 = 0u;
            self->dispatch_stream.f1C = 0u;
        }
        func_08B1C950(game);
        const Ptr<Object_08896AA0_second> second = pointer_cast<Object_08896AA0_second>(self->record_stream.f20);
        if (second != 0u) {
            const u32 fn = second->callback->f0;
            call_pointer(game, fn, {second, self->record_stream.f1C});
            self->record_stream.f20 = 0u;
            self->record_stream.f1C = 0u;
        }
    }
    return release_base_member_and_vtable(game, pointer_cast<Object_08898F78>(self));
}

// 0x08896B40 (a0 = object): store the vtable, release a0+0xDC, then release the two member blocks at +0xD0 / +0x8C
// through their vtable's first slot, and tail-call 0x08898F78.
GT_FUNCTION(0x08896B40u, Class_08CC1F60_destroy, Word, (Game &game, Ptr<Object_08895E74> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08896B40_block1> block1 = self + 0x8Cu;  // s2
    const Ptr<Object_08896B40_block2> block2 = self + 0xD0u;  // s1
    self->method_table = pointer_cast<Object_08895E74_0>(methods_08CC1F60);
    func_08B1C950(game);
    const Ptr<Object_08896B40_holder1> holder1 = block2->holder1;
    if (holder1 != 0u) {
        const u32 argument_value = block2->f0;
        call_pointer(game, *holder1->callback, {holder1, argument_value});
        block2->holder1 = 0u;
        block2->f0 = 0u;
    }
    func_08B1C950(game);
    const Ptr<Object_08896B40_holder2> holder2 = block1->holder2;
    if (holder2 != 0u) {
        const u32 argument_value = block1->f0;
        call_pointer(game, *holder2->callback, {holder2, argument_value});
        block1->holder2 = 0u;
        block1->f0 = 0u;
    }
    frame.close();
    return release_base_member_and_vtable(game, pointer_cast<Object_08898F78>(self));
}

// 0x08896BE0 (a0 = object): the destructor. Store the vtable 0x08CC1F60, run func_08B1C950 on +0xDC, release the
// member at +0xD0 through the virtual at its vtable +0 (a1 = the word at +0xD0) when +0xD4 holds one, run
// func_08B1C950 on +0x98 and release the member at +0x8C the same way, then release_base_member_and_vtable(a0) and continue in the
// tail call operator_delete(a0).
GT_FUNCTION(0x08896BE0u, Class_08CC1F60_destroy_and_free, Void, (Game &game, Ptr<Object_08895E74> self)) {
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_08895E74_0>(methods_08CC1F60);
    func_08B1C950(game);
    const Ptr<Object_08896AA0_first> first = pointer_cast<Object_08896AA0_first>(self->dispatch_stream.f20);
    if (first != 0u) {
        call_pointer(game, first->callback->f0, {first, self->dispatch_stream.f1C});
        self->dispatch_stream.f20 = 0u;
        self->dispatch_stream.f1C = 0u;
    }
    func_08B1C950(game);
    const Ptr<Object_08896AA0_second> second = pointer_cast<Object_08896AA0_second>(self->record_stream.f20);
    if (second != 0u) {
        call_pointer(game, second->callback->f0, {second, self->record_stream.f1C});
        self->record_stream.f20 = 0u;
        self->record_stream.f1C = 0u;
    }
    release_base_member_and_vtable(game, pointer_cast<Object_08898F78>(self));
    frame.close();
    operator_delete(game, self);
}

// Clears the three words at +4.
GT_FUNCTION(0x08896C88u, clear_three_words, Word, (Game &game, u32 entry)) {
    for (u32 index = 0u; index != 3u; ++index, entry += 0x4u) put(game, entry + 0x4u, 0u);
    return 3u;
}

// func_089099F4 with other constants:
GT_FUNCTION(0x08896CA8u, func_08896CA8, Word, (Game &game, Ptr<u32> entry)) {
    *entry = 0u;
    return clear_three_words(game, entry);
}

// func_08896CB0(this): +0x0 = 0, then clear_three_words(this) (tail call).
GT_FUNCTION(0x08896CB0u, func_08896CB0, Void, (Game &game, Ptr<u32> entry)) {
    *entry = 0u;
    clear_three_words(game, entry);
}

GT_FUNCTION(0x08896CB8u, func_08896CB8, Void, (Game &)) {
}

GT_FUNCTION(0x08896CC0u, func_08896CC0, Void, (Game &)) {
}

// func_08896CC8(this, i, v): the word i of the array at +0x4 = v.
GT_FUNCTION(0x08896CC8u, func_08896CC8, Void, (Game &game, Ptr<Object_08896CC8> self, u32 index, u32 value)) {
    self->f4[index] = value;
}

GT_FUNCTION(0x08896D7Cu, func_08896D7C, Word, (Game &game, Ptr<Object_08896D7C> self)) {
    put8(game, self, 0xFFu);
    put8(game, self + 3u, 0u);
    put8(game, self + 1u, 0u);
    put8(game, self + 2u, 0u);
    return 0xFFFFFFFFu;
}

// Fills the 0x20-byte block at a0 with a fixed header: zero words at +0 and +4, zero bytes at +8..+0xB and +0x1C..+0x1F,
// the byte pattern 'd' (0x64) +0xC, "0011" +0xD, 'm' (0x6D) +0x10, "001b0012" +0x11 (0x30 '0', 0x31 '1', 0x32 '2', 0x62 'b');
// then 0x08896D7C runs with a0 = block + 0x20.
GT_FUNCTION(0x08896D94u, set_default_codes, Word, (Game &game, Ptr<Object_08896D94> block)) {
    block->head = 0u;
    block->next_head = 0u;
    block->f8[0u] = 0u;
    block->f8[1u] = 0u;
    block->f8[2u] = 0u;
    block->f8[3u] = 0u;
    block->fC[0u] = 0x64u;
    block->fC[1u] = 0x30u;
    block->fC[2u] = 0x30u;
    block->fC[3u] = 0x31u;
    block->f10[0u] = 0x6Du;
    block->f10[1u] = 0x30u;
    block->f10[2u] = 0x30u;
    block->f10[3u] = 0x31u;
    block->f14[0u] = 0x62u;
    block->f14[1u] = 0x30u;
    block->f14[2u] = 0x30u;
    block->f14[3u] = 0x31u;
    block->f18[0u] = 0x62u;
    block->f18[1u] = 0x30u;
    block->f18[2u] = 0x30u;
    block->f18[3u] = 0x32u;
    block->f1C = 0u;
    block->f1D = 0u;
    block->f1E = 0u;
    block->f1F = 0u;
    return func_08896D7C(game, address_of(block->f20));
}

GT_FUNCTION(0x08896E28u, func_08896E28, Word, (Game &game, u32 block)) {
    return set_default_codes(game, block);
}

GT_FUNCTION(0x08896E30u, func_08896E30, Word, (Game &game, Ptr<Object_08896D94> block)) {
    return set_default_codes(game, block);
}

GT_FUNCTION(0x08896EC8u, func_08896EC8, Word, (Game &game, u32 target, u32 source)) {
    return copy_from_2(game, target, source);
}

GT_FUNCTION(0x08896ED0u, func_08896ED0, Word, (Game &game, u32 target, u32 source)) {
    return copy_from_2(game, target, source);
}

GT_FUNCTION(0x08896ED8u, func_08896ED8, Void, (Game &game, Ptr<Object_08896D94> block)) {
    set_default_codes(game, block);
}

// Stores a byte-swapped 1 at +0x9C.
GT_FUNCTION(0x08896EE8u, func_08896EE8, Word, (Game &game, Ptr<Object_08896EE8> self)) {
    const Ptr<Object_08896EE8_inner> inner = self->inner;
    const u32 swapped = __builtin_bswap32(1u);
    inner->f9C = swapped;
    return swapped;
}

GT_FUNCTION(0x08896FB0u, func_08896FB0, Word, (Game &game, Ptr<Object_08896FB0> self)) {
    return self->f0;
}

GT_FUNCTION(0x08896FB8u, func_08896FB8, Word, (Game &game, Ptr<Object_08896FB8> self)) {
    return self->f0;
}

GT_FUNCTION(0x08896FDCu, CarDriverParameter_assist_tcs, Word, (Game &game, Ptr<Object_08896FDC> self)) {
    const u32 value = self->assist_tcs;
    return u8_at(game, value + 142u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08897030u, CarDriverParameter_steering_assist_type, Word, (Game &game, Ptr<Object_08897030> self)) {
    const u32 value = self->steering_assist_type;
    return static_cast<u32>(s8_at(game, value + 144u));
}

GT_FUNCTION(0x0889703Cu, CarDriverParameter_set_steering_assist_type, Word, (Game &game, Ptr<Object_0889703C> self, u32 value)) {
    const Ptr<Object_0889703C_result> result = self->f0;
    result->steering_assist_type = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x08897060u, CarDriverParameter_assist_4was, Word, (Game &game, Ptr<Object_08897060> self)) {
    const u32 value = self->assist_4was;
    return u8_at(game, value + 151u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08897070u, CarDriverParameter_set_assist_4was, Word, (Game &game, Ptr<Object_08897070> self, u32 value)) {
    const Ptr<Object_08897070_result> result = self->f0;
    result->assist_4was = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x0889707Cu, CarDriverParameter_active_brake_level, Word, (Game &game, Ptr<Object_0889707C> self)) {
    const u32 value = self->active_brake_level;
    return static_cast<u32>(s8_at(game, value + 147u));
}

GT_FUNCTION(0x08897088u, CarDriverParameter_set_active_brake_level, Word, (Game &game, Ptr<Object_08897088> self, u32 value)) {
    const Ptr<Object_08897088_result> result = self->f0;
    result->active_brake_level = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x08897094u, CarDriverParameter_rta_unadjustable, Word, (Game &game, Ptr<Object_08897094> self)) {
    const u32 value = self->rta_unadjustable;
    return u8_at(game, value + 153u);
}

// 0x088970A0 (inner = object, a1 = flags): v0 = word(inner) + 0x8C; sets its +0xD byte to the old one ORed with a1.
GT_FUNCTION(0x088970A0u, CarDriverParameter_set_rta_unadjustable, Void, (Game &game, Ptr<Object_088970A0> inner, u32 a1)) {
    const Ptr<Object_088970A0_block> block = address_of(inner->inner->f8C);
    const u32 flags = a1 | block->flags;
    block->flags = static_cast<u8>(flags);
}

GT_FUNCTION(0x088970B8u, CarDriverParameter_academy_flag, Word, (Game &game, Ptr<Object_088970B8> self)) {
    const u32 value = self->academy_flag;
    return u8_at(game, value + 149u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088970C8u, CarDriverParameter_set_academy_flag, Word, (Game &game, Ptr<Object_088970C8> self, u32 value)) {
    const Ptr<Object_088970C8_result> result = self->f0;
    result->academy_flag = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x088970D4u, func_088970D4, Word, (Game &game, Ptr<Object_088970D4> self)) {
    return self->f0 + 0x8Cu;
}

GT_FUNCTION(0x088970E0u, func_088970E0, Word, (Game &game, Ptr<Object_0885C1D0_3> self)) {
    return self->record + static_cast<std::uint32_t>(168);
}

// 0x08897118 (self = object): v0 = the signed byte at +0xB1 of word(self) when positive, else the one at +0xB0
// (`blezl`: the delayed byte load runs only on the taken path).
GT_FUNCTION(0x08897118u, CarDriverParameter_special_driver_model_identity, Word, (Game &game, Ptr<Object_08897118> self)) {
    const Ptr<Object_08897118_object> object = self->f0;
    const s32 flag = object->special_model_identity;
    return flag > 0 ? static_cast<u32>(flag) : static_cast<u32>(object->default_model_identity);
}

// 0x08897130: a1 < 7 (signed) goes to +0xB0 of the object, otherwise to +0xB1; the other byte is cleared.
GT_FUNCTION(0x08897130u, CarDriverParameter_set_special_driver_model_identity, Word, (Game &game, Ptr<Object_0885C1D0_3> self, s32 value)) {
    const Ptr<Object_08897130_result> object = self->record;
    if (value >= 7) {
        object->special_model_identity = static_cast<u32>(value);
        const Ptr<Object_08897130_result> again = self->record;
        again->fB0 = 0u;
    } else {
        object->special_model_identity = 0u;
        const Ptr<Object_08897130_result> again = self->record;
        again->fB0 = static_cast<u32>(value);
    }
    return object;
}

// True when the byte at +0xB2 of the first word is zero.
GT_FUNCTION(0x0889716Cu, func_0889716C, Word, (Game &game, Ptr<Object_0889716C> self)) {
    const Ptr<Object_0889716C_inner> inner = self->inner;
    const u32 value = static_cast<u32>(inner->fB2);
    return value < 1u ? 1u : 0u;
}

// 0x0889722C (skill = holder, a1 and a2 = two values): a1 lands at word(skill) + 0xAB and a2 at +0xA8, each 10 below 10, its low
// byte below 201 and 200 from 201 on (the `movn` pair); the six bytes between the two are cleared.
GT_FUNCTION(0x0889722Cu, CarDriverParameter_set_ai_skill, Void, (Game &game, Ptr<Object_0889722C> skill, s32 first, s32 second)) {
    const u32 first_byte = static_cast<u32>(first) & 0xFFu;
    const u32 second_byte = static_cast<u32>(second) & 0xFFu;
    u32 at_offset_3;
    if (first < 10) {
        at_offset_3 = 10u;
    } else {
        at_offset_3 = 200u;
        if (first < 201) at_offset_3 = first_byte;  // `movn a3, a1 & 0xFF, (a1 < 201)`
    }
    u32 at_offset_0;
    if (second < 10) {
        at_offset_0 = 10u;
    } else {
        at_offset_0 = 200u;
        if (second < 201) at_offset_0 = second_byte;  // `movn a1, a2 & 0xFF, (a2 < 201)`
    }
    const Ptr<Object_0889722C_base> base = skill->base_object;
    const Ptr<Object_0889722C_record> record = address_of(base->record);
    record->f3 = at_offset_3;
    record->f0 = at_offset_0;
    record->f7 = 0u;
    record->f1 = 0u;
    record->f2 = 0u;
    record->f4 = 0u;
    record->f5 = 0u;
    record->f6 = 0u;
}

// assign_from(dest_ref = a0, source_ref = a1): both point at a block pointer. 0xB8 bytes of the source block go to the destination block: [0, 0x80) in 16-byte turns (four loads, then four stores), [0x80, 0x8C) (loads of +8, +0, +4 then stores), then the words +0x8C..+0x98, +0x9C, +0xA0..+0xB4 (all
// loaded first, stored with +0xB4 first and +0xB0 in the delay slot of the call). Then copy_from_2(dest_ref + 8, source_ref + 8). v0 = dest_ref.
GT_FUNCTION(0x08897470u, assign_from, Void, (Game &game, Ptr<Object_088661B8_5> dest_ref, Ptr<Object_0885C1D0_3> source_ref)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08897130_result> source = source_ref->record;
    const Ptr<Object_08897470_dest> dest = dest_ref->f0;
    for (u32 offset = 0u; offset < 0x80u; offset += 0x10u) {
        const u32 w0 = word(game, source + offset);
        const u32 w1 = word(game, source + offset + 4u);
        const u32 w2 = word(game, source + offset + 8u);
        const u32 w3 = word(game, source + offset + 0xCu);
        put(game, dest + offset, w0);
        put(game, dest + offset + 4u, w1);
        put(game, dest + offset + 8u, w2);
        put(game, dest + offset + 0xCu, w3);
    }
    {
        const u32 w88 = source->f88;
        const u32 w80 = source->f80;
        const u32 w84 = source->f84;
        dest->f88 = w88;
        dest->f80 = w80;
        dest->f84 = w84;
    }
    u32 w[0xB8u / 4u] = {};
    for (u32 offset = 0x8Cu; offset <= 0xB4u; offset += 4u) w[offset / 4u] = word(game, source + offset);
    dest->fB4 = w[0xB4u / 4u];
    for (u32 offset = 0x8Cu; offset <= 0xB0u; offset += 4u) put(game, dest + offset, w[offset / 4u]);  // 0xB0 is the delay slot of the jal
    copy_from_2(game, address_of(dest_ref->f8), address_of(source_ref->f8));
}

GT_FUNCTION(0x088975C8u, func_088975C8, Word, (Game &)) {
    return 192u;
}

// copy_record_out(this, record *out): out (192 bytes) cleared, then the 184-byte record this points at
// (+0x0) copied in.
GT_FUNCTION(0x088975D0u, copy_record_out, Word, (Game &game, Ptr<Object_088975D0> self, Ptr<Object_088975D0_1> out)) {
    const Ptr<u8> source = self->source;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_memset(game, address_of(out->f0[0u]), 0u, 192u);
    }
    for (u32 k = 0u; k < 184u; ++k) out->f0[k] = source[k];
    return out + 192u;  // the original's copy code leaves the end of the 192-byte record in v0
}

// release_held_object_2(this): the virtual +0x0 of the object at +0x4 with (object, +0x0), then clears both.
GT_FUNCTION(0x088978B4u, release_held_object_2, Void, (Game &game, Ptr<Object_08866510_4> self)) {
    const Ptr<Object_088978B4_object> object = self->static_object;
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        call_pointer(game, *object->method_table, {object, self->block});
    }
    self->block = 0u;
    self->static_object = 0u;
}

// ---- 0x088978F8: byte-identical body to 0x08862C4C. ----
GT_FUNCTION(0x088978F8u, release_held_object_3, Void, (Game &game, Ptr<Object_088978F8> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088978F8_inner> inner = self->inner;
    if (inner == 0u) return;
    const Ptr<Object_088978F8_vtable> vtable = inner->method_table;
    const u32 target = vtable->method_pointer;
    call_pointer(game, target, {inner, self->f0});
    self->f0 = 0u;
    self->inner = 0u;
}

// Writes a 0x8C-byte object, guards two static inits, copies a 0xB5-byte record and tail-calls 08896E38.
GT_FUNCTION(0x088979C8u, copy_record_into_new_object, Word, (Game &game, Ptr<Object_088979C8> out, Ptr<Object_088979C8_1> src)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088979C8_copy_dst> object = static_cast<u32>(operator_new(game, 0xB8u));
    const Ptr<u8> member = address_of(object->f8C);
    func_0894BF50(game, member);
    gt_libc_memset(game, address_of(object->f0), 0u, 0x8Cu);
    set_default_settings(game, member);
    object->f9C = 0xFFFFFFFFu;
    object->fA0 = 0u;
    object->fA4 = 0u;
    object->fA8 = 0u;
    object->fAC = 0u;
    for (u32 i = 0; i <= 7u; ++i) {
        object->fB0[i] = 0u;
    }
    out->f0 = object;

    // Static guard for 0x08D75EE8; the object's slot 0x08D75EF0 is set in the acquire path.
    if (g_record_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_record_is_ready))) != 0u) {
        g_record_object = methods_08CC1FF0;
        cxa_guard_release(game, &g_record_is_ready);
    }
    const u32 slot = &g_record_object;

    const Ptr<Object_08896D94> target = address_of(out->record);
    out->slot = slot;
    func_08896E30(game, target);

    const u32 copy_source = src->f0;
    const Ptr<Object_088979C8_copy_dst> copy_destination = out->f0;
    for (u32 offset = 0; offset <= 0xB4u; offset += 4u) {
        put(game, copy_destination + offset, word(game, copy_source + offset));
    }
    frame.close();
    return copy_from_2(game, target, address_of(src->source_record));
}

// Class_08CC1FF0_construct(holder *out): out = a new 184-byte object (func_0894BF50 / set_default_settings on +0x8C, the
// first 140 bytes cleared, +0x9C = -1, +0xA0..+0xB7 cleared) with the shared static 0x08D75EF0 (vtable
// 0x08CC1FF0) beside it; then func_08896E30(out + 8).
GT_FUNCTION(0x08897B8Cu, Class_08CC1FF0_construct, Void, (Game &game, Ptr<Object_08866510_4> out)) {
    constexpr Ptr<u8> kGuard = pointer_cast<u8>(&g_record_is_ready);
    constexpr u32 kStatic = &g_record_object;
    {
        GT_FRAME(0x20u);
        const Ptr<Object_088972BC_block> object = static_cast<u32>(operator_new(game, 184u));
        (void)func_0894BF50(game, address_of(object->f8C));
        (void)gt_libc_memset(game, address_of(object->f0), 0u, 140u);
        (void)set_default_settings(game, address_of(object->f8C));
        object->f9C = 0xFFFFFFFFu;
        object->fB0 = 0u;
        object->fA0 = 0u;
        object->fB7 = 0u;
        object->fAC = 0u;
        object->fA4 = 0u;
        object->fA8 = 0u;
        for (u32 offset = 177u; offset <= 182u; ++offset) put8(game, object + offset, 0u);
        out->block = object;
        if (*kGuard == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(kGuard))) != 0u) {
            put(game, kStatic, methods_08CC1FF0);
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(kGuard));
        }
        out->static_object = kStatic;
    }
    func_08896E30(game, address_of(out->codes));
}

// 0x08897C94 (a0 = this): 0x08B62344(0xB8) allocates the object, 0x0894BF50 / 0x08B36018(0, 0x8C) /
// 0x0894BEFC initialise the block at +0x8C (the two 0x0894Bxxx calls bracket the clear), then the fields at
// +0x9C..+0xB7 are set (-1 at +0x9C, zero down to +0xB7), *this = the object and +4 gets the lazily-initialised
// static 0x08D75EF0 (guard byte 0x08D75EE8, 0x08B6441C / 0x08B64494, vtable word 0x08CC1FF0). The work then goes on
// in 0x08896E30(this + 8).
GT_FUNCTION(0x08897C94u, Class_08CC1FF0_construct_2, Word, (Game &game, Ptr<Object_08897C94> self)) {
    {
        GT_FRAME(0x20u);
        const Ptr<Object_08897C94_object> object = static_cast<u32>(operator_new(game, 0xB8u));
        const Ptr<u8> block = address_of(object->f8C);
        func_0894BF50(game, block);
        gt_libc_memset(game, address_of(object->f0), 0u, 0x8Cu);
        set_default_settings(game, block);
        object->f9C = 0xFFFFFFFFu;
        object->fA0 = 0u;
        object->fA4 = 0u;
        object->fA8 = 0u;
        object->fAC = 0u;
        for (u32 offset = 0xB0u; offset < 0xB8u; ++offset) put8(game, object + offset, 0u);
        self->f0 = object;
        if (g_record_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_record_is_ready))) != 0u) {
            g_record_object = methods_08CC1FF0;
            cxa_guard_release(game, &g_record_is_ready);
        }
        self->record_object = &g_record_object;
    }
    return func_08896E30(game, address_of(self->record));
}

// copy_mcar_driver_parameter(holder *out, const holder *source): out built as Class_08CC1FF0_construct does, then the source's
// 184-byte record copied into out's and the member +0x8 assigned (copy_from_2).
GT_FUNCTION(0x08897D9Cu, copy_mcar_driver_parameter, Void, (Game &game, Ptr<Object_08866510_4> out, Ptr<Object_0884F2C4_1> source)) {
    {
        GT_FRAME(0x20u);
        (void)Class_08CC1FF0_construct(game, out);
    }
    const u32 from = source->f0;
    const Ptr<Object_088972BC_block> to = out->block;
    for (u32 k = 0u; k < 184u; k += 4u) put(game, to + k, word(game, from + k));
    copy_from_2(game, address_of(out->codes), address_of(source->codes));
}

// assign_record(this, const record *source): func_08896EE0(this), then the 184-byte record copied into the
// one this points at (+0x0).
GT_FUNCTION(0x08897F60u, assign_record, Word, (Game &game, Ptr<Object_08866510_4> self, Ptr<Object_08897F60_1> source)) {
    {
        GT_FRAME(0x10u);
        (void)func_08896EE0(game, self);
    }
    const Ptr<Object_088972BC_block> target = self->block;
    for (u32 k = 0u; k < 184u; ++k) put8(game, target + k, source->record[k]);
    return source + 192u;  // the original's copy code leaves source + 192 in v0
}

} // namespace gt::game
