// Functions from 088D8000 on, in address order.
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088D806Cu, func_088D806C, Void, (Game &game, u32 self)) {
    func_088FE2F4(game);
}

GT_FUNCTION(0x088D8074u, notify_object_and_clear_words, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08891080_2> object = word(game, self + 0x148u);
    if (object != 0u) call_pointer(game, object->method_table->f8, {object, first, second, third});
    put(game, self + 0x708u, 0u);
    put(game, self + 0x70Cu, 0u);
}

GT_FUNCTION(0x088D80C0u, func_088D80C0, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    put(game, self + 0x710u, 0u);
    put(game, self + 0x714u, 0u);
}

// store_course_code_and_signal(this, ...) -> 1 after storing (get_course_code(this + 4)) at +0x6C0, refresh_value_and_clear_flag(the member +0x14),
// signal_waiter_locked(this + 0x6CC), when func_088D9FAC(this) and has_first_or_third_word(this + 0x6A4) are non-zero; else 0.
GT_FUNCTION(0x088D8154u, store_course_code_and_signal, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    if (func_088D9FAC(game, self) == 0u) return 0u;
    if (has_first_or_third_word(game, self + 1700u) == 0u) return 0u;
    const u64 value = get_course_code(game, address_of(self->course_codes[0u]));
    put(game, self + 1728u, static_cast<u32>(value));
    put(game, self + 1732u, static_cast<u32>(value >> 32));
    (void)refresh_value_and_clear_flag(game, word(game, self + 20u));
    (void)signal_waiter_locked(game, self + 1740u);
    return 1u;
}

GT_FUNCTION(0x088D81BCu, func_088D81BC, Void, (Game &)) {
}

GT_FUNCTION(0x088D8764u, func_088D8764, Word, (Game &game, Ptr<Object_088D81C4> self)) {
    return run_course_load_loop(game, self);
}

// Calls resize_record_buffer on the object at +0x640 when there is one.
GT_FUNCTION(0x088D9C34u, resize_member_record_buffer, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 value)) {
    const Ptr<Object_088DE24C_2> object = self->race_session.channel.node.f4;
    if (object == 0u) return;
    resize_record_buffer(game, object, first, value);
}

GT_FUNCTION(0x088D9CC4u, func_088D9CC4, Word, (Game &)) {
    return 0u;
}

// is_busy(this) -> 1 when it is busy: either flag byte +0x5B6 / +0x5B7, func_088D9CC4(this),
// or func_088E77B4 of the child at +0x630.
GT_FUNCTION(0x088D9CCCu, is_busy, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    u32 child_busy = 0u;
    const Ptr<Object_088E7790> child = pointer_cast<Object_088E7790>(self->race_session.channel.depth);
    if (child != 0u) child_busy = func_088E77B4(game, child);
    u32 busy = 1u;
    if (self->first_busy_flag == 0u && self->second_busy_flag == 0u &&
        func_088D9CC4(game) == 0u && child_busy == 0u) {
        busy = 0u;
    }
    return busy;
}

GT_FUNCTION(0x088D9D48u, func_088D9D48, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088D9E58u, func_088D9E58, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return u8_at(game, self + 30u);
}

// set_attached_object_2(this, x): +0x5C8 = x; when func_088D9E58(this) and x are non-zero: the virtual +0x34 of x with (x, get_inner_first_word(the member
// +0x14), get_inner_second_word(the member)) (tail call).
GT_FUNCTION(0x088D9E60u, set_attached_object_2, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0888E77C_2> x)) {
    self->observer = x;
    u32 first;
    u32 second;
    u32 target;
    {
        GT_FRAME(0x20u);
        if (func_088D9E58(game, self) == 0u) return;
        if (x == 0u) return;
        target = x->method_table->f34;
        first = get_inner_first_word(game, word(game, self + 20u));
        second = get_inner_second_word(game, word(game, self + 20u));
    }
    call_address(game, target, {x, first, second});
}

GT_FUNCTION(0x088D9EF8u, is_host, Word, (Game &game, Ptr<Object_088D9EF8> self)) {
    GT_FRAME(0x10u);
    {
        const Ptr<u32> member = self->member;
        u32 result = 0u;
        if (member != 0u) result = is_match_id_confirmed_2(game, member);
        return result;
    }
}

GT_FUNCTION(0x088D9F2Cu, copy_member_current_item_record, Word, (Game &game, Ptr<Object_088D9F2C> self, Ptr<Object_088D4768_1> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_088E7004> member = self->f640;
        u32 result = 0u;
        if (member != 0u) result = copy_current_item_record(game, member, value);
        return result;
    }
}

GT_FUNCTION(0x088D9F60u, query_child_or_zero, Word, (Game &game, Ptr<Object_088D9F60> self)) {
    const Ptr<Object_088E50E8> member = self->child;
    if (member == 0u) return 0u;
    return func_088E50E8(game, member);
}

GT_FUNCTION(0x088D9F80u, func_088D9F80, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return self->f59C;
}

// func_088D9FAC(this) -> the byte +0x5B5.
GT_FUNCTION(0x088D9FACu, func_088D9FAC, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return self->ready_flag;
}

// Sizes rounded up to 16: get_size_aligned_to_sixteen_2 (func_088D2090()), get_size_aligned_to_sixteen (func_0894D6C8()).
GT_FUNCTION(0x088D9FD8u, get_size_aligned_to_sixteen_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return (func_088D2090(game) + 15u) & ~15u;
}

// pack_record_and_advance(this, n) -> n + get_size_aligned_to_sixteen_2() (after pack_record(the object +0x618, ...)).
GT_FUNCTION(0x088D9FFCu, pack_record_and_advance, Word, (Game &game, Ptr<Object_088D9FFC> self, Ptr<Object_088D2320_1> n)) {
    GT_FRAME(0x10u);
    (void)pack_record(game, self->record_buffer, n);
    return n + get_size_aligned_to_sixteen_2(game);
}

// unpack_record_and_advance(this, base) -> base + get_size_aligned_to_sixteen_2() after unpack_record(this->+0x618).
GT_FUNCTION(0x088DA030u, unpack_record_and_advance, Word, (Game &game, Ptr<Object_088DA030> self, Ptr<Object_088D2098_1> base)) {
    GT_FRAME(0x10u);
    unpack_record(game, self->record_buffer, base);
    return base + get_size_aligned_to_sixteen_2(game);
}

// call_member_virtual_with_argument(this): the virtual +0x44 of the object +0x5CC when set (tail call).
GT_FUNCTION(0x088DA064u, call_member_virtual_with_argument, Void, (Game &game, Ptr<Object_088DA064> self, u32 sized)) {
    const u32 object = self->f5CC;
    if (object == 0u) return;
    call_slot(game, object, 68u, {object, sized});
}

// func_088DA0AC(_, x): func_088E43C0(x) (tail call).
GT_FUNCTION(0x088DA0ACu, func_088DA0AC, Void, (Game &game, Ptr<Object_08865F04_2>, u32 mode)) {
    func_088E43C0(game, mode);
}

GT_FUNCTION(0x088DA0B4u, func_088DA0B4, Word, (Game &)) {
    return 1u;
}

// func_088DA0BC(this) -> whether the byte at +0x30 isn't 3.
GT_FUNCTION(0x088DA0BCu, func_088DA0BC, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return u8_at(game, self + 0x30u) != 3u ? 1u : 0u;
}

// func_088DA14C(this): +0xA8 = +0xAC = 0.
GT_FUNCTION(0x088DA14Cu, func_088DA14C, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    self->deadline_low = 0u;
    self->deadline_high = 0u;
}

GT_FUNCTION(0x088DA160u, func_088DA160, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return self->kind_one_count;
}

GT_FUNCTION(0x088DA168u, func_088DA168, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return self->not_three_count;
}

// get_id_at_position(this, i) -> the halfword i of the table at +0x138 when 0 <= i < func_088D9F80(this), else -1.
GT_FUNCTION(0x088DA170u, get_id_at_position, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    const auto i = static_cast<s32>(index);
    if (i < 0) return 0xFFFFFFFFu;
    u32 count;
    {
        GT_FRAME(0x10u);
        count = func_088D9F80(game, self);
    }
    const u32 value = index << 1;
    if (i < static_cast<s32>(count)) return u16_at(game, word(game, self + 0x138u) + value);
    return 0xFFFFFFFFu;
}

// find_position_of_id(this, id) -> the position of `id` in the u16 list at this->+0x138 (of the slot
// count's length), or -1 (also for a negative or out-of-range id).
GT_FUNCTION(0x088DA1C8u, find_position_of_id, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto id = static_cast<s32>(value);
    s32 position = -1;
    if (id >= 0) {
        GT_FRAME(0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (id < count) {
            const Ptr<Object_088DA1C8_list> list = word(game, self + 0x138u);
            for (s32 k = 0; k < count; ++k) {
                if (u32(list[k].slot_index) == static_cast<u32>(id)) {
                    position = k;
                    break;
                }
            }
        }
    }
    return static_cast<u32>(position);
}

// Stores a 64-bit value (a2 low, a3 high) when it is greater than zero.
GT_FUNCTION(0x088DA260u, set_value_if_positive, Void, (Game &game, Ptr<Object_088DA260> self, u32, u32 low, s32 high)) {
    if (high > 0 || (high == 0 && low != 0u)) {
        self->low_word = low;
        self->high_word = static_cast<u32>(high);
    }
}

// Adds a2 * 1000 (64 bits; the high word also takes scale_high * 1000) to the pair answered by 0x088D9C70 (v0 / v1) and stores the sum at
// +0x30 / +0x34 of the object at a0 + 0x130. A negative scale_high first takes a2 and scale_high from the object: +0x640 through 0x088E4EC0 when set,
// else +0xA0 / +0xA4. Answers the callee's v0 / v1.
GT_FUNCTION(0x088DA2F4u, set_timeout_deadline, Word, (Game &game, Ptr<Object_08865F04_2> self, u32, u32 scale, u32 scale_high)) {
    u32 extra = scale_high;
    GT_FRAME(0x10u);
    if (static_cast<s32>(scale_high) < 0) {
        const Ptr<Object_088DE24C_2> held = self->race_session.channel.node.f4;
        if (held != 0u) {
            extra = 0u;
            scale = get_timeout_or_default(game);
        } else {
            scale = self->time_scale;
            extra = self->deadline_extra;
        }
    }
    const Ptr<Object_088DC180> object = word(game, self + 0x130u);
    const u64 both = get_time_milliseconds(game, self);
    const u32 base_low = static_cast<u32>(both);
    const u32 base_high = static_cast<u32>(both >> 32);
    const u64 product = static_cast<u64>(scale) * 1000u;
    const u32 low = base_low + static_cast<u32>(product);
    const u32 carry = low < base_low ? 1u : 0u;
    const u32 high = carry + base_high + static_cast<u32>(product >> 32) + 1000u * extra;
    object->timeout_deadline_low = low;
    object->timeout_deadline_high = high;
    return static_cast<u32>(both);
}

// is_slot_flag_set(this, i) -> is_effective_flag_set(&slot[i]) (no range check).
GT_FUNCTION(0x088DA424u, is_slot_flag_set, Word, (Game &game, Ptr<Object_08865F04_2> owner, u32 index)) {
    GT_FRAME(0x10u);
    return is_effective_flag_set(game, address_of(owner->slot_table->entries[index]));
}

// Forwarders: func_088DA458(this) -> get_string_by_record_ids(this + 4); func_089CBFDC(this) -> String_assign(this
// + 0x10); mComposite_set_owner_and_reload_object(this): mWidget_set_owner_value_and_mark_dirty(this), then reload_object_from_name(this, 1).
GT_FUNCTION(0x088DA458u, func_088DA458, Word, (Game &game, Ptr<Object_08865F04_2> car)) {
    return get_string_by_record_ids(game, address_of(car->course_codes[0u]));
}

GT_FUNCTION(0x088DA4B0u, func_088DA4B0, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return func_088FE2FC(game, word(game, self + 20u));
}

// func_088DA4C8(this, bit) -> bit `bit` of the byte +0xE of +0x130.
GT_FUNCTION(0x088DA4C8u, func_088DA4C8, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 bit_index)) {
    const u32 value = u8_at(game, word(game, self + 304u) + 14u);
    return (value >> (bit_index & 31u)) & 1u;
}

// get_slot_mode(this, i) -> get_effective_mode(&slot[i]), or 9 out of range.
GT_FUNCTION(0x088DA4DCu, get_slot_mode, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    if (i >= 0) {
        s32 count;
        {
            GT_FRAME(0x10u);
            count = static_cast<s32>(func_088D9F80(game, self));
        }
        if (i < count) {
            return get_effective_mode(game, address_of(self->slot_table->entries[i]));
        }
    }
    return 9u;
}

// func_088DA57C(object) -> tail jump to stop_race_session_and_unlock(object, 0, 0).
GT_FUNCTION(0x088DA57Cu, func_088DA57C, Void, (Game &game, Ptr<Object_08865F04_2> object)) {
    stop_race_session_and_unlock(game, object, 0u, 0u);
}

GT_FUNCTION(0x088DA588u, get_slot_selected_object, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    if (i < 0) return 0u;
    s32 count;
    {
        GT_FRAME(0x10u);
        count = static_cast<s32>(func_088D9F80(game, self));
    }
    if (i >= count) return 0u;
    const Ptr<Object_08865F04_2> object = word(game, self + 0x14Cu);
    if (object == 0u) return 0u;
    return get_selected_slot_object(game, object, value);
}

GT_FUNCTION(0x088DA660u, query_member_or_zero, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088F4A38> member = word(game, self + 340u);
    if (member == 0u) return 0u;
    return func_088F4A38(game, member);
}

GT_FUNCTION(0x088DA680u, func_088DA680, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088F4A38> member = word(game, self + 340u);
    if (member == 0u) return 0u;
    return func_088F4AAC(game, member);
}

GT_FUNCTION(0x088DA6A0u, func_088DA6A0, Word, (Game &)) {
    return 0u;
}

// When +0x134 holds an object, calls its vtable entry at +0x94 with the object, `first`, `second` and the low byte of `flag_word`.
GT_FUNCTION(0x088DA6A8u, forward_to_listener, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 second, u32 flag_word)) {
    GT_FRAME(0x10u);
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_0888B208> object = word(game, self + 0x134u);
    if (object != 0u) call_slot(game, object, 0x94u, {object, first, second, flag});
}

// run_second_slot_routine_with_zero with other constants:
GT_FUNCTION(0x088DA6E0u, run_first_slot_routine_with_zero, Word, (Game &game, Ptr<Object_088DA6E0> self, u32 i)) {
    return set_first_slot_routine_flag(game, self->slot_array + i * 0x2F8u, 0u);
}

GT_FUNCTION(0x088DA704u, run_first_slot_routine_with_one, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 i)) {
    set_first_slot_routine_flag(game, address_of(self->slot_table->entries[i]), 1u);
}

// run_first_slot_routine_with_one with other constants:
GT_FUNCTION(0x088DA728u, run_second_slot_routine_with_one, Word, (Game &game, Ptr<Object_088DA728> self, u32 i)) {
    return set_second_slot_routine_flag(game, self->slot_array + i * 0x2F8u, 1u);
}

// run_second_slot_routine_with_zero / run_first_slot_routine_with_one(this, i) -> set_second_slot_routine_flag (entry, 0) / set_first_slot_routine_flag (entry, 1) for entry
// i of the table at +0xC0.
GT_FUNCTION(0x088DA74Cu, run_second_slot_routine_with_zero, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 i)) {
    set_second_slot_routine_flag(game, address_of(self->slot_table->entries[i]), 0u);
}

GT_FUNCTION(0x088DA770u, func_088DA770, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 second, Ptr<Object_08862C90> first)) {
    self->lock.channel.node.f8.count = first;
    put(game, self + 280u, second);
}

GT_FUNCTION(0x088DA77Cu, func_088DA77C, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 second, Ptr<Object_08862C90> first)) {
    self->lock.channel.node.f8.interrupt_state = first;
    self->lock.channel.node.f0 = second;
}

// The 0x2F8-byte slots at this->+0xC0:
// get_slot_subobject / get_entry_data(this, i) -> &slot[i] + 0x30 (two copies).
GT_FUNCTION(0x088DA788u, get_slot_subobject, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    return (self->slot_table + slot_index * 0x2F8u) + 0x30u;
}

// Hands what get_slot_subobject answers to load_record_from_buffer, with `keep` and the low byte of `flag_word`.
GT_FUNCTION(0x088DA7ACu, load_slot_record_from_buffer, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 keep, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    Ptr<Object_0888C228_1> found = 0u;
    {
        GT_FRAME(0x10u);
        found = get_slot_subobject(game, self, first);
    }
    load_record_from_buffer(game, found, keep, flag);
}

GT_FUNCTION(0x088DA7E8u, func_088DA7E8, Word, (Game &game, Ptr<Object_088DA7E8> self)) {
    return clear_time_entries(game, self->time_entries);
}

// get_slot_tail_subobject(this, i) -> &entry i (0x2F8 bytes, table at +0xC0) + 0x200.
GT_FUNCTION(0x088DA7F0u, get_slot_tail_subobject, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 id)) {
    const u32 value = id * 0x2F8u;
    return self->slot_table + value + 0x200u;
}

// Field 0x4u of the object at +0x618.
GT_FUNCTION(0x088DA814u, func_088DA814, Word, (Game &game, Ptr<Object_088DA814> self)) {
    const Ptr<Object_088DA814_object> object = self->f618;
    return object->f4;
}

// get_sector_count(this) -> 1 + get_pair_row_word(func_088FE518(+0x14), 0) when func_088FE518(+0x14) holds, else 0.
GT_FUNCTION(0x088DA880u, get_sector_count, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088CEF14_4> object = word(game, self + 0x14u);
    if (object == 0u) return 0u;
    GT_FRAME(0x10u);
    if (func_088FE518(game, pointer_cast<Object_088FE518>(object)) == 0u) return 0u;
    const Ptr<Object_088FAE2C> found = func_088FE518(game, word(game, self + 0x14u));
    return get_pair_row_word(game, found, 0u) + 1u;
}

// activate_selected_slot_object(self, index): func_088E89CC hands back the 760-byte record at self->+0xC0 + 760*index, then the object
// get_selected_slot_object(self->+0x14C, index) is locked by func_088F8938, its first virtual slot is called with 0, and slot 0x1C is
// the tail call (0 as well).
GT_FUNCTION(0x088DA8DCu, activate_selected_slot_object, Word, (Game &game, Ptr<Object_088DA8DC> self, u32 index)) {
    GT_FRAME(0x10u);
    func_088E89CC(game, self->slot_array + index * 760u);
    const Ptr<Object_088F8938> object = get_selected_slot_object(game, self->slot_list, index);
    func_088F8938(game, object);
    call_virtual(game, object, 0x10u, {object, 0u});
    frame.close();
    return call_address(game, object->method_table->f1C, {object, 0u}).v0;
}

// set_slot_mirrored_word(this, i, x): set_mirrored_word on entry i of the 760-byte array +0xC0 with x (tail call).
GT_FUNCTION(0x088DAA40u, set_slot_mirrored_word, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index, u32 value)) {
    set_mirrored_word(game, address_of(self->slot_table->entries[index]), value);
}

GT_FUNCTION(0x088DAA84u, func_088DAA84, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return u8_at(game, self + 28u);
}

GT_FUNCTION(0x088DAA8Cu, func_088DAA8C, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return RaceParameter_racers_max(game, self + 0x4u);
}

GT_FUNCTION(0x088DAA94u, func_088DAA94, Word, (Game &game, Ptr<Object_088DAA94> self)) {
    return self->f5A8;
}

GT_FUNCTION(0x088DAA9Cu, func_088DAA9C, Word, (Game &game, Ptr<Object_088DAA9C> self)) {
    return self->f5AC;
}

// count_unmasked_cars(this) -> count_unmasked_slot_objects(the member +0x14C) (tail call), 0 without one.
GT_FUNCTION(0x088DAAA4u, count_unmasked_cars, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_08865F04_2> member = word(game, self + 332u);
    if (member == 0u) return 0u;
    return count_unmasked_slot_objects(game, member);
}

GT_FUNCTION(0x088DAAC4u, func_088DAAC4, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DC180> object = word(game, self + 0x130u);
    const u32 high = object->start_deadline_high;
    return (object->start_deadline_low | high) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088DAADCu, func_088DAADC, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DC180> object = word(game, self + 0x130u);
    const u32 high = object->delayed_deadline_high;
    return (object->delayed_deadline_low | high) != 0u ? 1u : 0u;
}

// get_elapsed_time_2(this) -> the 64-bit get_time_milliseconds(this) minus the start at +0x88 (0 when func_088DAA84
// fails or there is no start).
GT_FUNCTION(0x088DAAF4u, get_elapsed_time_2, DoubleWord, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    u32 low = 0u;
    u32 high = 0u;
    if (func_088DAA84(game, self) != 0u && (self->start_time_low | self->start_time_high) != 0u) {
        const u64 now = get_time_milliseconds(game, self);
        const u64 start = (static_cast<u64>(self->start_time_high) << 32) | self->start_time_low;
        const u64 value = ((static_cast<u64>(static_cast<u32>(now >> 32)) << 32) | static_cast<u32>(now)) - start;
        low = static_cast<u32>(value);
        high = static_cast<u32>(value >> 32);
    }
    return pair(low, high);
}

// 0x088DAB68: 64-bit arithmetic over helper pairs. 0x088DAAF4 gives the operand; 0x08B6EE4C(x, 0, 0) decides the sign
// (v0 > 0 takes the operand, else x/2 with the low bit folded in through 0x08B6EE80 and 0x08B71328); then 0x08B71394
// with 0x40080000, 0x08B71720 with 0x40490000 and 0x08B6F1B8. v0/v1 = the last pair.
GT_FUNCTION(0x088DAB68u, transform_64bit_operand_pair, Word, (Game &game, u32 a0_given)) {
    GT_FRAME(0x10u);
    GuestResult pair = call_address(game, 0x088DAAF4u, {a0_given});
    const u32 low = pair.v0;
    const u32 high = pair.v1;
    pair = call_address(game, 0x08B6EE4Cu, {low, high, 0u, 0u});
    const u32 folded = high << 31;
    u32 converted_low;
    u32 converted_high;
    if (static_cast<s32>(pair.v0) > 0) {
        pair = call_address(game, 0x08B6EE80u, {low, high});
        converted_low = pair.v0;
        converted_high = pair.v1;
    } else {
        const u32 half = (low >> 1) | folded;
        const u32 half_high = high >> 1;
        const u32 carry = low & 1u;
        pair = call_address(game, 0x08B6EE80u, {carry | half, half_high});
        pair = call_address(game, 0x08B71328u, {pair.v0, pair.v1, pair.v0, pair.v1});
        converted_low = pair.v0;
        converted_high = pair.v1;
    }
    pair = call_address(game, 0x08B71394u, {converted_low, converted_high, 0u, 0x40080000u});
    pair = call_address(game, 0x08B71720u, {pair.v0, pair.v1, 0u, 0x40490000u});
    pair = call_address(game, 0x08B6F1B8u, {pair.v0, pair.v1});
    const u32 result = pair.v0;
    high_word_before(game, pair.v1);
    return result;
}

GT_FUNCTION(0x088DACF8u, func_088DACF8, Word, (Game &game, Ptr<Object_088DACF8> self)) {
    return self->f3C;
}

GT_FUNCTION(0x088DAD00u, func_088DAD00, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0889867C_1> value)) {
    put(game, self + 60u, value);
}

// Field 0x14u of the object at +0x130.
GT_FUNCTION(0x088DAD08u, func_088DAD08, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DC180> object = word(game, self + 0x130u);
    return object->counter;
}

GT_FUNCTION(0x088DAD94u, func_088DAD94, Word, (Game &game, Ptr<Object_088DAD94> self)) {
    return self->f44;
}

GT_FUNCTION(0x088DAD9Cu, func_088DAD9C, Void, (Game &game, Ptr<Object_088DAD9C> self, u32 value)) {
    self->f44 = value;
}

GT_FUNCTION(0x088DADA4u, func_088DADA4, Word, (Game &game, Ptr<Object_088DADA4> self)) {
    return self->f40;
}

GT_FUNCTION(0x088DADACu, func_088DADAC, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0889867C_1> value)) {
    put(game, self + 64u, value);
}

// get_remaining_or_elapsed_ms(this, raw) -> a time in milliseconds: in mode 1 (race_parameter::complete_type on +0x4) minutes
// (race_parameter::race_limit_minute) * 60000 less get_elapsed_time_2, floored at 0; otherwise -1 for raw, else get_elapsed_seconds *
// 1000 (-1 when that overflows negative).
GT_FUNCTION(0x088DAE00u, get_remaining_or_elapsed_ms, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 raw_word)) {
    const u32 raw = raw_word & 0xFFu;
    GT_FRAME(0x10u);
    u32 result;
    if (RaceParameter_complete_type(game, self + 0x4u) == 1u) {
        const u32 minutes = RaceParameter_race_limit_minute(game, self + 0x4u);
        const u32 used = static_cast<u32>(get_elapsed_time_2(game, self));
        result = minutes * 60000u - used;
        if (static_cast<s32>(result) < 0) result = 0u;
    } else if (raw != 0u) {
        result = 0xFFFFFFFFu;
    } else {
        result = get_elapsed_seconds(game, self) * 1000u;
        if (static_cast<s32>(result) < 0) result = 0xFFFFFFFFu;
    }
    return result;
}

GT_FUNCTION(0x088DAF70u, func_088DAF70, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_08865F04_2> value)) {
    put(game, self + 332u, value);
}

GT_FUNCTION(0x088DAF78u, func_088DAF78, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088DAF78_1> value)) {
    self->member_table = value;
}

GT_FUNCTION(0x088DAF80u, func_088DAF80, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0887ACD0_1> value)) {
    self->list_table = value;
}

GT_FUNCTION(0x088DAF88u, func_088DAF88, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return self->list_table;
}

// set_and_attach_listener(this, x): +0x134 = x; the virtual +0x8 of x (x, this) when x is set (tail call).
GT_FUNCTION(0x088DAFBCu, set_and_attach_listener, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0888B208> x)) {
    put(game, self + 308u, x);
    if (x == 0u) return;
    call_slot(game, x, 8u, {x, self});
}

// Forwards to virtual +0x58 of the object at a1+0x134, if there is one.
GT_FUNCTION(0x088DAFECu, forward_to_bound_object_handler, Word, (Game &game, u32 self, Ptr<Object_088DAFEC_1> argument_value)) {
    const Ptr<Object_088DAFEC_object> object = argument_value->bound_object;
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_088DAFEC_table> table = object->f0;
    const u32 target = table->f58;
    low_word_before(game, table);
    return call_address(game, target, {object, argument_value + 0x4u, self}).v0;
}

// 0x088A5E5C: nine calls load_converted_table_entries(a1, (*self)->+0x4C0, i, i + 0x64, -1), then a tail call on *self.
// 0x088DB018: a 64-bit difference: (a record's pair at +0x40/+0x44 of *(self+0x130)) - get_time_milliseconds(); v0:v1 = (-1,-1) for a
// zero pair, (low, high) when the high word is not negative, otherwise (0, 0).
GT_FUNCTION(0x088DB018u, get_delayed_time_left, DoubleWord, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DC180> record = word(game, self + 0x130u);
    const u32 low = record->delayed_deadline_low;
    const u32 high = record->delayed_deadline_high;
    u32 result_low = 0xFFFFFFFFu;
    u32 result_high = 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    if ((low | high) != 0u) {
        const u64 now = get_time_milliseconds(game, self);
        const u32 difference_low = low - static_cast<u32>(now);
        const u32 borrow = low < difference_low ? 1u : 0u;
        const u32 difference_high = high - static_cast<u32>(now >> 32) - borrow;
        if (static_cast<s32>(difference_high) >= 0) {
            result_low = difference_low;
            result_high = difference_high;
        } else {
            result_low = 0u;
            result_high = 0u;
        }
    }
    return pair(result_low, result_high);
}

// clear_indexed_object_slot(self, index): when self->+0x134 (an object) is set and the signed byte self->+(0x78 + index) is not -1,
// the object's virtual slot 0x44 runs with (object, self + 4, &index as a halfword, 1) and that byte becomes -1.
GT_FUNCTION(0x088DB0ACu, clear_indexed_object_slot, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    const Ptr<Object_0888B208> object = word(game, self + 0x134u);
    if (object == 0u) return;
    GT_FRAME(0x20u);
    const Ptr<u8> slot = address_of(self->f77[index + 1u]);
    const u32 answer = static_cast<u32>(static_cast<s32>(static_cast<s8>(*slot)));
    put16(game, frame.at(0u), index);
    if (answer == 0xFFFFFFFFu) return;
    const Ptr<Object_088DB0AC_table> table = object->method_table;
    const u32 value = table->f44;
    call_address(game, value, {object, self + 4u, frame.at(0u), 1u});
    *slot = 0xFFu;
}

// find_index_of_key(self, key) -> the index of key among the first func_088D9F80(self) signed halfwords at self->+0x140, or -1
// (also when key is negative or not below that count).
GT_FUNCTION(0x088DB118u, find_index_of_key, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 key)) {
    if (signed_of(key) < 0) return 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const s32 count = signed_of(func_088D9F80(game, self));
    if (!(signed_of(key) < count)) return 0xFFFFFFFFu;
    const Ptr<u16> keys = word(game, self + 0x140u);
    for (s32 index = 0; index < count; ++index) {
        if (static_cast<u32>(static_cast<s32>(static_cast<s16>((keys[index])))) == key) {
            return static_cast<u32>(index);
        }
    }
    return 0xFFFFFFFFu;
}

// The halfword at (this->+0x140 + 2 * index) when index < func_088D9F80(this) (signed), else -1; index < 0 gives -1.
GT_FUNCTION(0x088DB1B0u, get_list_value_at, Word, (Game &game, Ptr<Object_08865F04_2> self, s32 index)) {
    if (index < 0) {
        return 0xFFFFFFFFu;
    }
    GT_FRAME(0x10u);
    const s32 count = static_cast<s32>(func_088D9F80(game, self));
    u32 result = 0xFFFFFFFFu;
    if (index < count) {
        const Ptr<u16> at = word(game, self + 0x140u) + static_cast<u32>(index) * 2u;
        result = static_cast<u32>(s16(*at));
    }
    return result;
}

// is_mask_bit_set_2(this, i) -> is_mask_bit_set(this->+0x618, i).
GT_FUNCTION(0x088DB2C8u, is_mask_bit_set_2, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    GT_FRAME(0x10u);
    return is_mask_bit_set(game, pointer_cast<Object_088D1F88>(self->race_session.channel.head), value);
}

GT_FUNCTION(0x088DB348u, set_slot_mirrored_byte, Void, (Game &game, Ptr<Object_08865F04_2> self, s32 idx, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    if (idx < 0) return;
    s32 limit = 0;
    {
        GT_FRAME(0x10u);
        limit = static_cast<s32>(func_088D9F80(game, self));
    }
    if (idx >= limit) {
        return;
    }
    const u32 scaled = (static_cast<u32>(idx) * 95u) << 3;
    set_mirrored_byte(game, self->slot_table + scaled, flag);
}

GT_FUNCTION(0x088DB4A8u, set_record_byte_if_confirmed, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088DE24C_2> listener = self->race_session.channel.node.f4;
    if (listener != 0u && is_match_id_confirmed(game, pointer_cast<u32>(listener)) != 0u) {
        const Ptr<Object_088DC180> owner = word(game, self + 0x130u);
        owner->session_result = argument_value;
    }
}

// record_current_time(this): this->+0x90 = func_08B1C490() (64 bits).
GT_FUNCTION(0x088DB4F8u, record_current_time, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    const u64 value = func_08B1C490(game);
    self->timestamp_low = static_cast<u32>(value);
    self->timestamp_high = static_cast<u32>(value >> 32);
}

// ---- 0x088DB524: v0 = 0x088D9E58(this) != 0 && this->+0x5B8 == 0 && this->+0x25 == 0 (beql sets v1 = 1
// only on the zero byte). ----
GT_FUNCTION(0x088DB524u, check_ready_and_flags_clear, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (func_088D9E58(game, self) != 0u
        && self->gated_state == 0u
        && u8_at(game, self + 0x25u) == 0u) {
        result = 1u;
    }
    return result;
}

// cast_down_to_floor_2(this, a, b) -> cast_down_to_floor(found, a, b) for found = func_088FE518(+0x14), 0 without.
GT_FUNCTION(0x088DB56Cu, cast_down_to_floor_2, Word, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088D2D10_1> a, Ptr<Vector3> b)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08898918_1> found = func_088FE518(game, word(game, self + 0x14u));
    return found != 0u ? cast_down_to_floor(game, found, a, b) : 0u;
}

GT_FUNCTION(0x088DB5C4u, func_088DB5C4, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return func_088FE518(game, word(game, self + 20u));
}

GT_FUNCTION(0x088DB5CCu, func_088DB5CC, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088DB5CC_1> value)) {
    self->f5CC = value;
}

// is_type_one_slot_flagged(this, i) -> 1 when slot i is in range, holds something (+0xC), is of type 1 (+4)
// and is_effective_flag_set(slot) holds; else 0.
GT_FUNCTION(0x088DB5D4u, is_type_one_slot_flagged, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    u32 result = 0u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (i < count) {
            const Ptr<Object_088E7E94> slot_at = address_of(self->slot_table->entries[i]);
            if (slot_at->linked_object != 0u && slot_at->entry_type == 1u)
                result = is_effective_flag_set(game, slot_at) != 0u ? 1u : 0u;
        }
    }
    return result;
}

// Entry lookups by index (0 <= i < func_088D9F80(this)): get_race_entry_by_index -> check_entry_active_conditions(entry i, 760
// bytes, of +0xC0); get_slot_selected_object -> get_selected_slot_object(the object at +0x14C, i). 0 otherwise.
GT_FUNCTION(0x088DB67Cu, get_race_entry_by_index, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    const auto i = static_cast<s32>(index);
    if (i < 0) return 0u;
    GT_FRAME(0x10u);
    const auto count = static_cast<s32>(func_088D9F80(game, self));
    if (i >= count) return 0u;
    return check_entry_active_conditions(game, address_of(self->slot_table->entries[index]));
}

// query_slot_by_index(this, i) -> func_088E7F14(&slot[i]), or -1 when i is out of range.
GT_FUNCTION(0x088DB6E4u, query_slot_by_index, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    if (i >= 0) {
        s32 count;
        {
            GT_FRAME(0x10u);
            count = static_cast<s32>(func_088D9F80(game, self));
        }
        if (i < count) {
            return func_088E7F14(game, address_of(self->slot_table->entries[i]));
        }
    }
    return 0xFFFFFFFFu;
}

// link_and_get_slot_part(this, i) -> &slot[i] + 0x2E8 after linking it to (i, this, this->+0x5CC); 0 out of range.
GT_FUNCTION(0x088DB758u, link_and_get_slot_part, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    Ptr<Object_088E70B0> link = 0u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (i < count) {
            link = address_of(self->slot_table->entries[i].f2E8);
            (void)func_088E70B0(game, link, static_cast<u32>(i), self, self->f5CC);
        }
    }
    return link;
}

GT_FUNCTION(0x088DB7D8u, query_member_if_present, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DAF78_1> member = self->member_table;
    if (member == 0u) return 0u;
    return func_088F9C78(game, member);
}

GT_FUNCTION(0x088DB7F8u, func_088DB7F8, Void, (Game &game, Ptr<Object_088DB7F8> self, u32 value)) {
    self->f58C = value;
}

GT_FUNCTION(0x088DB800u, func_088DB800, Word, (Game &game, Ptr<Object_088DB800> self)) {
    return self->f58C;
}

GT_FUNCTION(0x088DB808u, func_088DB808, Word, (Game &game, Ptr<Object_088DB808> self)) {
    return self->f590;
}

// notify_flagged_slots(this): for each entry i of the func_088D9F80(this) 760-byte entries of the array +0xC0 for which is_effective_flag_set(entry) is
// non-zero: the virtual +0x38 of the object +0x148 with (object, i).
GT_FUNCTION(0x088DB8DCu, notify_flagged_slots, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    for (s32 i = 0;; ++i) {
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (!(i < count)) return;
        const Ptr<Object_088E7E94> entry = address_of(self->slot_table->entries[i]);
        if (is_effective_flag_set(game, entry) != 0u) {
            const Ptr<Object_08891080_2> object = word(game, self + 328u);
            call_pointer(game, object->method_table->f38, {object, static_cast<u32>(i)});
        }
    }
}

// expire_slot_timers(this, u64 now): every listed slot (indices: u16 at +0x138, count func_088DA160) whose
// timer byte (+0x78 + index) is set and expires — +0x88 (64-bit) + byte x 1000 — before now is cleared
// (-1) and collected; the collected indices go to the owner's (+0x134) virtual +0x44(this + 4, list, n).
GT_FUNCTION(0x088DBB10u, expire_slot_timers, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0889867C_1>, u32 now_low, u32 now_high)) {
    const u64 now = (static_cast<u64>(now_high) << 32) | now_low;
    const Ptr<Object_0888B208> owner = word(game, self + 308u);
    if (owner == 0u) return;
    GT_FRAME(0x40u);
    u32 collected = 0u;
    for (s32 i = 0; i < static_cast<s32>(func_088DA160(game, self)); ++i) {
        const u32 index = u16_at(game, word(game, self + 312u) + static_cast<u32>(i) * 2u);
        const Ptr<s8> timer = index + self + 120u;
        const auto delay = s32(*timer);
        if (delay == -1) continue;
        const u64 start = (static_cast<u64>(self->start_time_high) << 32) | self->start_time_low;
        const u64 expiry = start + static_cast<u64>(static_cast<s64>(delay) * 1000);
        if (expiry < now) {
            *timer = 0xFFu;
            put16(game, frame.at(collected * 2u), static_cast<u16>(index));
            ++collected;
        }
    }
    if (static_cast<s32>(collected) > 0)
        (void)call_slot(game, owner, 68u, {owner, self + 4u, frame.at(0u), collected});
}

// Two passes over the entries of `self`; the first classifies them into a byte array on the frame,
// the second gives each marked entry a slot in the table at this + 0x130.
GT_FUNCTION(0x088DBC40u, process_pending_entries, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x40u);
    const u32 count_first = func_088D9F80(game, self);
    const u32 limit = func_088DAA8C(game, self);
    if (!(static_cast<s32>(limit) < static_cast<s32>(count_first))) return;
    u32 index = 0u;
    u32 stride = 0u;
    for (;;) {
        const u32 count = func_088D9F80(game, self);
        if (!(static_cast<s32>(index) < static_cast<s32>(count))) break;
        put8(game, frame.at(index), 0u);
        const u32 kind = take_pending_byte(game, self->race_session.channel.node.f4, index);
        if (kind == 2u) {
            release_slot_entry(game, self, index);
        } else if (kind == 3u) {
            const u64 result = func_088E472C(game, self->race_session.channel.node.f4, index);
            const u32 low = static_cast<u32>(result);
            const u32 high = static_cast<u32>(result >> 32);
            self->entry_slots[index].f0 = low;
            self->entry_slots[index].f4 = high;
            if (low != 0xFFFFFFFFu || high != 0xFFFFFFFFu) {
                const Ptr<Object_088E7E94> entry = self->slot_table + stride;
                const u32 value = func_088E4744(game, self->race_session.channel.node.f4, index);
                set_mirrored_index(game, entry, value);
            }
        } else if (kind == 1u) {
            put8(game, frame.at(index), kind);
        }
        ++index;
        stride += 0x2F8u;
    }
    const u32 slots = func_088DAA8C(game, self);
    const u64 pair = get_time_milliseconds(game, self);
    u32 j = 0u;
    stride = 0u;
    for (;;) {
        const u32 count = func_088D9F80(game, self);
        if (!(static_cast<s32>(j) < static_cast<s32>(count))) break;
        if (u8_at(game, frame.at(j)) != 0u) {
            const u32 found = func_088E7F14(game, self->slot_table + stride);
            u32 low = static_cast<u32>(pair);
            u32 high = static_cast<u32>(pair >> 32);
            u32 slot_arg = found;
            if (found == 0xFFFFFFFFu) {
                low = 0xFFFFFFFFu;
                high = 0xFFFFFFFFu;
                slot_arg = 0xFFFFFFFFu;
                if (static_cast<s32>(slots) > 0) {
                    const Ptr<Object_088DC180> table = word(game, self + 0x130u);
                    for (u32 k = 0; k != slots; ++k) {
                        if (static_cast<std::int8_t>(table->pending_indices[k]) == -1) {
                            table->pending_indices[k] = j;
                            low = static_cast<u32>(pair);
                            high = static_cast<u32>(pair >> 32);
                            slot_arg = k;
                            break;
                        }
                    }
                }
            }
            forward_if_match_confirmed(game, self->race_session.channel.node.f4, j, slot_arg, 0u, low, high);
            self->entry_slots[j].f0 = low;
            self->entry_slots[j].f4 = high;
        }
        ++j;
        stride += 0x2F8u;
    }
}

} // namespace gt::game
