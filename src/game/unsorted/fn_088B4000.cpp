// Functions from 088B4000 on, in address order.
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CE3.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// reset_buffer_if_dirty(this, force): when forced or dirty (+0x13), the range +0x0 .. +0x0 + +0x4 is filled with -1
// (fill_bytes_2), the bitmap +0x8 of +0xC bits cleared (gt_libc_memset) and +0x10..+0x13 reset.
GT_FUNCTION(0x088B4080u, reset_buffer_if_dirty, Void, (Game &game, Ptr<Object_088B3D38> self, u32 force)) {
    if ((force & 255u) == 0u && u8_at(game, self + 19u) == 0u) return;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08BB16EC_2, local_0, 0u);
    local_0.fill_value = 0xFFFFFFFFu;
    const Ptr<s8> begin = self->f0;
    (void)fill_bytes_2(game, pointer_cast<u8>(begin), begin + self->size, &local_0);
    (void)gt_libc_memset(game, self->bits.f0, 0u, ((self->bits.f4 + 31u) >> 5) << 2);
    put8(game, self + 19u, 0u);
    self->length = 0u;
    put8(game, self + 18u, 0u);
}

GT_FUNCTION(0x088B40F8u, func_088B40F8, Void, (Game &game, Ptr<Object_088B3D38> self)) {
    reset_buffer_if_dirty(game, self, 0u);
}

// func_088B4100(x): reset_buffer_if_dirty(x, 1) (tail call).
GT_FUNCTION(0x088B4100u, func_088B4100, Void, (Game &game, Ptr<Object_088B3D38> self)) {
    reset_buffer_if_dirty(game, self, 1u);
}

// clear_byte_or_set_bit(set, i, value): value 0 clears byte i of the byte array at +0; a positive value sets
// bit i of the word mask at +8 (a negative i addresses words before it, bit 0).
GT_FUNCTION(0x088B4108u, clear_byte_or_set_bit, Void, (Game &game, Ptr<Object_088B1B64_1> set, u32 i, u32 found)) {
    const auto value = static_cast<s32>(found);
    if (value == 0) {
        set->byte_array[i] = 0u;
        return;
    }
    if (value <= 0) return;
    u32 at;
    u32 bit;
    if (static_cast<s32>(i) < 0) {
        const u32 k = (~i) >> 5;
        at = set->bit_words - (k << 2) - 4u;
        bit = ((k << 5) + 0x20u) & 31u;
    } else {
        at = set->bit_words + ((i >> 5) << 2);
        bit = i & 0x1Fu;
    }
    *Ptr<u32>{at} |= (1u << bit);
}

// 0x088B42C8 (a0 = object, a1 = a count): the words at +0, +4, +8 and +0xC are cleared with the halfword at +0x10 and the
// bytes at +0x12 / +0x13; a non-zero count sets it at +4 and +0xC and allocates the two tables (a1 bytes and
// ((a1 + 0x1F) >> 5) words) through 0x08B6461C. A word found at +8 after the first allocation is freed with 0x08B61FC0.
GT_FUNCTION(0x088B42C8u, allocate_byte_and_bit_tables, Void, (Game &game, Ptr<Object_088B42C8> self, u32 count)) {
    GT_FRAME(0x10u);
    self->f0 = 0u;
    self->f4 = 0u;
    self->fC = 0u;
    self->f8 = 0u;
    self->f10 = 0u;
    self->f12 = 0u;
    self->f13 = 0u;
    if (count != 0u) {
        self->f4 = count;
        self->f0 = static_cast<u32>(operator_new_array(game, count));
    }
    // Read after the first allocation, as the original does.
    const u32 old_table = self->f8;
    if (old_table != 0u) operator_delete_array(game, old_table);
    self->fC = 0u;
    self->f8 = 0u;
    if (count != 0u) {
        self->fC = count;
        self->f8 = static_cast<u32>(operator_new_array(game, ((count + 0x1Fu) >> 5) << 2));
    }
}

// Batch 165 rows (tools.family_rows).
GT_FUNCTION(0x088B4384u, func_088B4384, Word, (Game &)) {
    return &g_static_object_method_table;
}

GT_FUNCTION(0x088B4390u, func_088B4390, Word, (Game &)) {
    return 549u;
}

GT_FUNCTION(0x088B4398u, func_088B4398, Void, (Game &game, Ptr<Object_088B4398> self)) {
    self->method_table = methods_08CC3240;
    operator_delete(game, self);
}

GT_FUNCTION(0x088B43E8u, Class_08CC31B8_run_member_if_complete, Word, (Game &game, Ptr<Object_088B4398> self)) {
    // Runs the virtual at +0x18 only when every part of the object is set; otherwise 0.
    GT_FRAME(0x10u);
    const Ptr<Object_088B43E8_first> first = address_of(self->state);
    const Ptr<Object_088B43E8_second> second = self + 8u;
    if (self->state.f0 == 0u || self->state.f4 == 0u) return 0u;
    if (second->f4 == 0u || second->f8 == 0u || first->f14 == 0u ||
        first->f18 == 0u || first->f1C == 0u || first->f24 == 0u ||
        first->f28 == 0u || first->f2C == 0u)
        return 0u;
    const Ptr<Object_088B43A8_member> object = self->member;
    return call_pointer(game, object->method_table->f18, {object, first}).v0;
}

GT_FUNCTION(0x088B448Cu, func_088B448C, Void, (Game &game, Ptr<Object_088B448C> self, u32 value)) {
    self->f4 = value;
}

GT_FUNCTION(0x088B4494u, func_088B4494, Void, (Game &game, Ptr<Object_088B4494> self, u32 value)) {
    self->f20 = value;
}

GT_FUNCTION(0x088B449Cu, func_088B449C, Void, (Game &game, Ptr<Object_088B449C> self, u32 value)) {
    self->f24 = value;
}

// get_type_four_status(this) -> -1 when is_entry_value_below_minus_one(this->+0x10, this->+0x14) holds, else whether
// this->ptrC's byte at +0x69E is 4.
GT_FUNCTION(0x088B44A4u, get_type_four_status, Word, (Game &game, Ptr<Object_088B44A4> self)) {
    GT_FRAME(0x10u);
    u32 result = 0xFFFFFFFFu;
    if (is_entry_value_below_minus_one(game, self->entry_data, self->owner) == 0u)
        result = self->fC->f69E == 4u ? 1u : 0u;
    return result;
}

GT_FUNCTION(0x088B44ECu, func_088B44EC, Word, (Game &game, Ptr<Object_088B4398> self)) {
    return self->state.f24;
}

// func_088B19BC with other constants:
GT_FUNCTION(0x088B44F4u, func_088B44F4, Word, (Game &game, Ptr<Object_088B4398> other, Ptr<Object_088B44F4_1> self)) {
    const Ptr<Object_088B44F4_vtable> vtable = self->method_table;
    low_word_before(game, vtable);
    return call_address(game, vtable->f38, {self, other}).v0;
}

GT_FUNCTION(0x088B450Cu, func_088B450C, Word, (Game &game, Ptr<Object_088B450C> self)) {
    return get_value_capped_at_100(game, address_of(self->f4));
}

// read_from_stream_2 with other constants:
GT_FUNCTION(0x088B4514u, write_to_stream_2, Void, (Game &game, Ptr<Object_088B4398> self, u32 stream)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), stream);
    u32 chain = write_180_bytes(game, frame.at(0u), address_of(self->f3C));
    chain = write_200_bytes(game, chain, address_of(self->fF0));
    chain = write_168_bytes(game, chain, address_of(self->f1B8));
    write_settings_and_stream_byte_void(game, chain, address_of(self->f3FC));
}

// read_from_stream_2(this, stream): a chain of read_180_bytes / 18C4 / 18F0 / 0EA4 on a frame word {stream}, with this + 0x3C, + 0xF0,
// + 0x1B8 and + 0x3FC, each on what the previous returned.
GT_FUNCTION(0x088B4568u, read_from_stream_2, Void, (Game &game, Ptr<Object_088B4398> self, u32 stream)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), stream);
    u32 chain = read_180_bytes(game, frame.at(0u), address_of(self->f3C));
    chain = read_200_bytes(game, chain, address_of(self->fF0));
    chain = read_168_bytes(game, chain, address_of(self->f1B8));
    read_settings_and_stream_byte_void(game, chain, address_of(self->f3FC));
}

// reset_unless_type_four(this): unless that byte is 4, resets the state at +4 and releases this->+0x2C.
GT_FUNCTION(0x088B45BCu, reset_unless_type_four, Void, (Game &game, Ptr<Object_088B45BC> self)) {
    if (static_cast<s8>(self->first_car.f8->kind) == 4) return;
    {
        GT_FRAME(0x10u);
        (void)update_cars_ahead_count(game, address_of(self->first_car));
    }
    func_088B5D9C(game);
}

// Whether the object at +0xC is of type 2 or has its flag at +0xE.
GT_FUNCTION(0x088B460Cu, Class_08CC31B8_is_type_two_or_flagged, Word, (Game &game, Ptr<Object_088B4398> self)) {
    const Ptr<Object_088B460C_object> object = self->state.f8;
    const u32 type = static_cast<u32>(object->type);
    u32 result = 0u;
    if (type == 2u || object->is_flagged != 0u) result = 1u;
    return result;
}

GT_FUNCTION(0x088B4638u, func_088B4638, Void, (Game &)) {
}

// advance_capped_counter(this): adds 50 to the counter at +0x8 of +0x28 (capped at 180000), the virtual +0x14 of
// the object at +0x38, then clears the byte +0x97 of +0x28.
GT_FUNCTION(0x088B4640u, advance_capped_counter, Void, (Game &game, Ptr<Object_088B4640> self)) {
    const Ptr<Object_088B4640_counter> counter = self->counter;
    const u32 n = counter->count;
    counter->count = static_cast<s32>(n) > 0x2BF1F ? 0x2BF20u : n + 50u;
    const Ptr<Object_088B4640_object> object = self->f38;
    {
        GT_FRAME(0x10u);
        call_address(game, object->method_table->f14, {object, self + 0x4u});
    }
    counter->f97 = 0u;
}

// update_rail_position(self): copy_transformed_source_floats on the block at self + 4 (its f2C) and the source slot at self + 8; unless the byte at +3 of source_slot->f4 is 4,
// get_entry_data gives the address of a float, then advance_along_rail with that float, reset_tracking_state, and the tail call func_088B5D94(block->f28).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the byte being 4 (the `beq` lands on the epilogue with
// v0 = source_slot->f4, v1 = 4; its delay slot only restores ra).
GT_FUNCTION(0x088B46A8u, update_rail_position, Void, (Game &game, Ptr<Object_088B46A8> self)) {
    const Ptr<Object_088C37C0> block = address_of(self->block);
    const Ptr<Object_088B5534_1> source_slot = self + 8u;
    u32 last_object;
    {
        GT_FRAME(0x10u);
        copy_transformed_source_floats(game, block->source_object, source_slot);
        const Ptr<Object_088B46A8_pointer> kind_record = source_slot->kind_record;
        if (static_cast<s8>(kind_record->kind) == 4) {
            return;
        }
        const u32 lookup_index = source_slot->lookup_index;
        const Ptr<Object_08865F04_2> lookup_object = source_slot->lookup_object;
        const Ptr<Object_088B5534> holder = block->source_object;
        const Ptr<float> travel = get_entry_data(game, lookup_object, lookup_index);
        advance_along_rail(game, holder, block->rail, *travel);
        reset_tracking_state(game, block);
        last_object = block->last_object;
    }
    func_088B5D94(game, last_object);
}

// forward_unless_type_four(this): unless this->ptrC's signed byte at +3 is 4, func_088B75D0(this->+0x2C, this->+0x30).
GT_FUNCTION(0x088B4740u, forward_unless_type_four, Void, (Game &game, Ptr<Object_088B4740> self)) {
    if (static_cast<s8>(self->fC->f3) == 4) return;
    func_088B75D0(game, self->f2C, self->f30);
}

// update_car_pair_interaction(self, other): first and second are the parts at +0x4 of the two. Unless the byte at +0x3 of the record at first's +0x8 says kind 4,
// update_car_pair_proximity(first, second) runs and then func_088B822C with first's f28 and f2C and second's f2C. Then, unless the same byte for second is 4
// (the function returns 4), update_car_pair_proximity(second, first) runs and the tail call func_088B822C with second's f28 and f2C and first's f2C ends the function.
// The routes do not take the two branches for kind 4 (checked by hand against the branch targets of the original code).
GT_FUNCTION(0x088B476Cu, update_car_pair_interaction, Word, (Game &game, Ptr<Object_088B45BC> self_given, Ptr<Object_088B45BC> other_given)) {
    const Ptr<Object_088BBB98> first = address_of(self_given->first_car);
    const Ptr<Object_088BBB98> second = address_of(other_given->first_car);
    u32 tail_self;
    u32 tail_other;
    u32 tail_third;
    {
        GT_FRAME(0x10u);
        if (static_cast<s8>(first->f8->kind) != 4) {
            update_car_pair_proximity(game, first, second);
            const Ptr<Object_088B7F74_1> third = second->f2C;
            const Ptr<Object_088B723C> target = first->target;
            const Ptr<Object_088B7F74_1> other = first->f2C;
            func_088B822C(game, target, other, third);
        }
        const Ptr<Object_088B476C_pointer> second_record = second->f8;
        if (static_cast<s8>(second_record->kind) == 4) {
            return 4u;
        }
        update_car_pair_proximity(game, second, first);
        tail_other = second->f2C;
        tail_third = first->f2C;
        tail_self = second->target;
    }
    return func_088B822C(game, tail_self, tail_other, tail_third);
}

// Copies the state of the object at +0x28 into the record at a1.
GT_FUNCTION(0x088B480Cu, Class_08CC31B8_get_state_record, Word, (Game &game, Ptr<Object_088B4398> self, Ptr<Object_088B480C_1> out)) {
    const Ptr<Object_088B44EC_result> object = self->state.f24;
    out->f0 = object->f28;
    out->f4 = object->f2C;
    out->f8 = object->f24;
    out->fC = object->f30;
    u32 state = 2u;
    u32 flag = object->f3A;
    if (flag == 0u) {
        flag = static_cast<u32>(object->f38);
        state = flag != 0u ? 1u : 0u;
    }
    out->f10 = state;
    out->f14 = object->fA8;
    out->f18 = object->f34;
    return 1u;
}

// Copies two floats of the object at +0x28 to the destination.
GT_FUNCTION(0x088B4860u, func_088B4860, Void, (Game &game, Ptr<Object_088B4398> self, Ptr<Object_088B4860_1> out)) {
    const Ptr<Object_088B44EC_result> source = self->state.f24;
    const float kept_f0 = source->f3C;
    out->f0 = kept_f0;
    const float kept_f1 = source->f40;
    out->f4 = kept_f1;
}

// Bits 3-5 of the flags of the object at +0x28, or 0 without one.
GT_FUNCTION(0x088B4878u, Class_08CC31B8_get_flag_bits_three_to_five, Word, (Game &game, Ptr<Object_088B4398> self)) {
    const Ptr<Object_088B44EC_result> object = self->state.f24;
    u32 bits = 0u;
    if (object != 0u) bits = object->flag_bits & 0x38u;
    return bits;
}

// 0x088B4894 (a0 = object): zero a0+0xF0, initialize a0+4 through 0x088C37C0, call the a0+0x38 object's +0xC virtual
// with a0+4, write 0x0002BF20 at the a0+0x28 object's +8 when the a0+0xC float is at least 13.89f, and set a0+0x120 to
// 1.0f when 0x088B19F4(a0+4) returns zero.
GT_FUNCTION(0x088B4894u, reset_tracking_record, Word, (Game &game, Ptr<Object_088B4894> self)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    gt_libc_memset(game, address_of(self->state.f0), 0u, 0xC8u);
    reset_tracking_state(game, address_of(self->tracking_state));
    const Ptr<Object_088B4384_result> object = self->listener;
    call_pointer(game, object->method_table->fC, {object, self + 4u});
    const Ptr<Object_088B4894_value> value = word(game, self + 0xCu);
    const float limit = std::bit_cast<float>(0x415E38E4u);  // 13.89f
    if (limit <= value->f6C4) {            // c.le.s f0, f1
        const Ptr<Object_088C37C0> member = address_of(self->tracking_state);
        member->tracking_state->f8 = 0x0002BF20u;
    }
    if ((result = func_088B19F4(game, word(game, self + 4u))) == 0u) self->state.f30 = 1.0f;
    return result;
}

// dispatch_slot_record_to_listener(this, x): func_088BB3F0(+0x3C, x, the value the object +0x4 gives for the byte +0x3FC
// (virtual +0x5C), +0x8, +0x18, the byte), then the object +0x38's virtual +0x10(+0x4).
GT_FUNCTION(0x088B4A70u, dispatch_slot_record_to_listener, Void, (Game &game, Ptr<Object_088B4894> self, Ptr<Object_088B2B4C_2> x)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088B199C> object = word(game, self + 4u);
        const Ptr<Object_088BB178_2> value = call_pointer(game, object->interface->f5C, {object, self->f3FC}).v0;
        (void)func_088BB3F0(game, address_of(self->lists), x, value, self + 8u, word(game, self + 24u), self->f3FC);
    }
    const Ptr<Object_088B4384_result> listener = self->listener;
    call_slot(game, listener, 16u, {listener, self + 4u});
}

// initialize_from_config(this, config): this[0x38] = func_088B4384(config[8]); the 0xB4 bytes at this + 0x3C are cleared (memset); the vectors / lists at this + 0x1B8, 0x1BC, 0x1CC, 0x1E0, 0x1EC, 0x1F8, 0x204, 0x210 and 0x21C are zeroed (three words each, this + 0x1C8, 0x1D8 and 0x1DC too) and the halfwords this[0x228..0x22C] are 0xFFFF; the record {config[0], config[4], func_088B199C(owner), config[8]}
// is kept at sp (owner = this[4]); this[0x3FC] = config[0xC]. When the record's first three words are non-zero, the virtual slot 0x5C of the owner (config[0xC]) gives p, and a non-zero p calls decode_and_adjust_parameters(this + 0x3C, p, sp, func_088B19E8(owner), config[0xC]); set_dimensions_from_car_record(this + 0x1B8, sp) runs in that case and when p is zero. Then reset_and_clear_fields(this + 0x260); the record
// goes to this[8], this[0xC], this[0x10] and this[0x14]; this[0x18] = func_088B19E8(owner), this[0x1C] = this + 0x3C, this[0x28] = this + 0xF0, this[0x2C] = this + 0x260, this[0x30] = this + 0x1B8 and reset_tracking_record(this) is the result.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (first != 0u && second != 0u && third != 0u)`; `if (found != 0u)`
GT_FUNCTION(0x088B4AE8u, initialize_from_config, Void, (Game &game, Ptr<Object_088B4894> self, Ptr<Object_088B2A04_2> config)) {
    GT_FRAME(0x40u);
    const Ptr<Object_088BB178> lists = address_of(self->lists);
    const Ptr<Object_088B5534> tail = address_of(self->tail);
    const Ptr<Object_088B199C> owner = word(game, self + 4u);  // s6, the delay slot of the jal
    const Ptr<Object_088B4384_result> resolved = func_088B4384(game);
    self->listener = resolved;
    gt_libc_memset(game, address_of(lists->f0), 0u, 0xB4u);
    self->tail.flags = 0u;
    for (const u32 base : {0x1BCu, 0x1CCu, 0x1E0u, 0x1ECu, 0x1F8u, 0x204u, 0x210u, 0x21Cu}) {
        put(game, self + base + 4u, 0u);
        put(game, self + base + 8u, 0u);
        put(game, self + base, 0u);
        if (base == 0x1BCu) tail->heading = 0.0f;
        if (base == 0x1CCu) {
            tail->f20 = 0.0f;
            tail->f24 = 0.0f;
        }
    }
    tail->f74 = 0xFFFFFFFFu;
    tail->mode = 0xFFFFFFFFu;
    tail->f72 = 0xFFFFFFFFu;
    const u32 first = config->f0;
    const u32 second = config->f4;  // s5, the delay slot of the jal
    const u32 third = func_088B199C(game, owner);
    put(game, frame.at(0u), first);
    put(game, frame.at(0xCu), config->f8);
    self->f3FC = config->fC;
    put(game, frame.at(4u), second);
    put(game, frame.at(8u), third);  // the delay slot of the beqz
    if (first != 0u && second != 0u && third != 0u) {
        const Ptr<u8> found = call_pointer(game, owner->interface->f5C, {owner, config->fC}).v0;
        if (found != 0u) {
            const Ptr<Object_088BA628> counted = func_088B19E8(game, owner);
            decode_and_adjust_parameters(game, lists, found, frame.at(0u), counted, config->fC);
        }
        set_dimensions_from_car_record(game, tail, frame.at(0u));
    }
    const Ptr<u8> sink = address_of(self->sink);
    reset_and_clear_fields(game, sink);
    put(game, self + 0x14u, word(game, frame.at(0xCu)));
    put(game, self + 0xCu, word(game, frame.at(4u)));
    put(game, self + 8u, word(game, frame.at(0u)));
    put(game, self + 0x10u, word(game, frame.at(8u)));  // the delay slot of the jal
    const Ptr<Object_088BA628> counted = func_088B19E8(game, owner);
    self->tracking_state.source_object = tail;
    put(game, self + 0x1Cu, lists);
    self->tracking_state.last_object = pointer_cast<Object_088B5D30>(sink);
    put(game, self + 0x18u, counted);
    self->tracking_state.tracking_state = self + 0xF0u;  // the delay slot of the jal
    reset_tracking_record(game, self);
}

// 0x088B4CF4 (a0 = self): clears the object's words and the three 0x48-byte rows at +0x304 (their +0x40 word), then
// 0x088B5D24(self + 0x260) with the loop's last row in a1 and -1 in a2 and a3; v0 = its answer.
GT_FUNCTION(0x088B4CF4u, Class_08CC31B8_construct, Word, (Game &game, Ptr<Object_088B4398> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC31B8;
    self->state.f0 = 0u;
    self->state.f4 = 0u;
    self->state.f10 = 0xFFFFFFFFu;
    self->state.f8 = 0u;
    self->state.fC = 0u;
    for (u32 offset = 0x18u; offset <= 0x34u; offset += 4u) put(game, self + offset, 0u);
    self->member = 0u;
    Ptr<Object_088B4CF4_row> row = self + 0x304u;
    for (u32 i = 0u; i < 3u; ++i, ++row) row->f40 = 0u;
    const Ptr<Object_088B4CF4_record> record = address_of(self->record);
    record->f188 = 0u;
    const u32 result = func_088B5D24(game, address_of(record->f0));
    record->f198 = 0u;
    record->f18C = 0u;
    self->f3FC.f0 = 0u;
    return result;
}

// Class_08CC31B8_construct_2(this): constructor — vtable 0x08CC31B8, members cleared (+0x14 = -1), three entries' +0x344 cleared
// (stride 0x48 from +0x304), func_088B5D24(+0x260), more members cleared.
GT_FUNCTION(0x088B4DB4u, Class_08CC31B8_construct_2, Void, (Game &game, Ptr<Object_088B4398> self)) {
    self->method_table = methods_08CC31B8;
    self->state.f4 = 0u;
    self->state.f0 = 0u;
    self->state.f10 = 0xFFFFFFFFu;
    self->state.f8 = 0u;
    self->state.fC = 0u;
    for (const u32 offset : {52u, 24u, 28u, 32u, 36u, 40u, 44u, 48u, 56u}) put(game, self + offset, 0u);
    for (u32 k = 0u; k < 3u; ++k) put(game, self + 772u + 72u * k + 64u, 0u);
    self->record.f188 = 0u;
    {
        GT_FRAME(0x10u);
        (void)func_088B5D24(game, address_of(self->record.f0));
    }
    self->record.f198 = 0u;
    self->record.f18C = 0u;
    self->f3FC.f0 = 0u;
}

GT_FUNCTION(0x088B4E74u, func_088B4E74, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC3240;
    return methods_08CC3240;
}

GT_FUNCTION(0x088B4E84u, func_088B4E84, Word, (Game &game, Ptr<Object_088B4398> self)) {
    self->method_table = methods_08CC3240;
    return methods_08CC3240;
}

// Forwards to the child's method at +0x28 once every resource is loaded; else 0.0.
GT_FUNCTION(0x088B5244u, Class_08CC31B8_get_child_value_if_loaded, Float, (Game &game, Ptr<Object_088B4398> self)) {
    if (self->state.f0 == 0u || self->state.f4 == 0u || self->state.f8 == 0u ||
        self->state.fC == 0u || self->state.f14 == 0u || self->state.f18 == 0u ||
        self->state.f1C == 0u || self->state.f24 == 0u || self->state.f28 == 0u ||
        self->state.f2C == 0u) {
        float_before(game, 0.0f); return 0.0f;
    }
    const Ptr<Object_088B43A8_member> child = self->member;
    const u32 method = child->method_table->f28;
    low_word_before(game, method);
    return call_pointer(game, method, {child, self + 0x4u}).f0;
}

// Forwards to the child's method at +0x30 once every resource is loaded; else 0.0.
GT_FUNCTION(0x088B5378u, Class_08CC31B8_forward_to_child_if_loaded, Float, (Game &game, Ptr<Object_088B4398> self, u32 argument_value)) {
    if (self->state.f0 == 0u || self->state.f4 == 0u || self->state.f8 == 0u ||
        self->state.fC == 0u || self->state.f14 == 0u || self->state.f18 == 0u ||
        self->state.f1C == 0u || self->state.f24 == 0u || self->state.f28 == 0u ||
        self->state.f2C == 0u) {
        float_before(game, 0.0f); return 0.0f;
    }
    const Ptr<Object_088B43A8_member> child = self->member;
    const u32 method = child->method_table->f30;
    low_word_before(game, method);
    return call_pointer(game, method, {child, self + 0x4u, argument_value}).f0;
}

// Batch 164 rows (tools.family_rows).
GT_FUNCTION(0x088B5D24u, func_088B5D24, Word, (Game &game, Ptr<u8> dest)) {
    return gt_libc_memset(game, dest, 0u, 0x18Cu);
}

GT_FUNCTION(0x088B5D30u, func_088B5D30, Void, (Game &game, Ptr<Object_088B5D30> self)) {
    self->f188 = 0u;
}

// is_key_less_than(a, b) -> whether a's float at +0x44 is below b's (a sort predicate).
GT_FUNCTION(0x088B5D38u, is_key_less_than, Word, (Game &game, Ptr<Object_088B5D38> self, Ptr<Object_088B5D38_1> object)) {
    const float self_key = self->key;
    const float other_key = object->key;
    return self_key < other_key ? 1u : 0u;
}

GT_FUNCTION(0x088B5D5Cu, func_088B5D5C, Void, (Game &)) {
}

GT_FUNCTION(0x088B5D64u, func_088B5D64, Void, (Game &)) {
}

// func_088B5D6C(a, b) -> whether the halfwords *a and *b are equal.
GT_FUNCTION(0x088B5D6Cu, func_088B5D6C, Word, (Game &game, Ptr<u16> entry_key, Ptr<u16> search_key)) {
    const u32 value = *search_key;
    return *entry_key == value ? 1u : 0u;
}

GT_FUNCTION(0x088B5D80u, func_088B5D80, Word, (Game &game, Ptr<u16> left_operand, Ptr<u16> right_operand)) {
    const u32 value = *right_operand;
    return (*left_operand ^ value) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088B5D94u, func_088B5D94, Void, (Game &game, Ptr<Object_088B5D30> self)) {
    func_088B5D30(game, self);
}

GT_FUNCTION(0x088B5D9Cu, func_088B5D9C, Void, (Game &)) {
}

// get_state_sign(this) -> 1 for state 2, -1 for state 3, 0 otherwise (the state at +0x18C).
GT_FUNCTION(0x088B5DA4u, get_state_sign, Word, (Game &game, Ptr<Object_088B5DA4> tracked)) {
    const u32 state = tracked->state;
    return state == 2u ? 1u : state == 3u ? 0xFFFFFFFFu : 0u;
}

GT_FUNCTION(0x088B5DC8u, func_088B5DC8, Void, (Game &)) {
}

GT_FUNCTION(0x088B5DD0u, func_088B5DD0, Void, (Game &)) {
}

GT_FUNCTION(0x088B5DD8u, func_088B5DD8, Void, (Game &)) {
}

// transform_point_by_matrix(float out[2], m) -> out = the 2D point (+0x190, +0x194) transformed by m (rows at +0x0,
// +0x10, +0x20 and translation +0x30) (PSP float products; the zero y column still multiplies).
GT_FUNCTION(0x088B5E68u, transform_point_by_matrix, Void, (Game &game, Ptr<Object_088B5E68> out, Ptr<Object_088B5DA4> m)) {
    const float a = m->f190, b = m->f194;
    const float x = hot::psp_mul(a, m->col0_x) + hot::psp_mul(m->col1_x, 0.0f) + hot::psp_mul(b, m->col2_x) + m->col3_x;
    const float y = hot::psp_mul(a, m->col0_y) + hot::psp_mul(m->col1_y, 0.0f) + hot::psp_mul(b, m->col2_y) + m->col3_y;
    out->x_coordinate = std::bit_cast<u32>(x);
    out->y_coordinate = std::bit_cast<u32>(y);
}

// --- 0x088B5ED4 (rect record of eight floats, which are also written back with eight more up to +0x3C; a matrix-like record; two scales): the
// rect's 2x2 cross and dot products pick one of eight placements (the jump table at 0x08C89D9C: 0-3 the general cases, which also store 8 at
// rect + 0x40, 4-7 the axis-aligned ones); each shifts the rect's corners by the record's (f0, f8) and the basis vector scaled by each scale and
// stores the sixteen outputs. All reads happen before the stores of the same field. Returns the jump-table slot address.
GT_FUNCTION(0x088B5ED4u, compute_offset_rect_corners, Word, (Game &game, Ptr<Object_088B5ED4> rect, Ptr<Object_088B5ED4_1> basis, float scale_a, float scale_b)) {
    const float x0 = rect->first_corner[0u].head;
    const float y0 = rect->first_corner[0u].f4;
    const float x1 = rect->x1;
    const float y1 = rect->y1;
    const float basis_x = basis->basis_x;
    const float basis_y = basis->basis_y;
    const float dx = x0 - x1;
    const float dy = y0 - y1;
    const float cross = hot::psp_mul(dy, basis_x) - hot::psp_mul(dx, basis_y);
    const float dot = hot::psp_mul(dx, basis_x) + hot::psp_mul(dy, basis_y);
    u32 placement;
    if (cross == 0.0f) {
        placement = (0.0f < dot) ? 4u : 5u;
    } else if (dot == 0.0f) {
        placement = (0.0f < cross) ? 6u : 7u;
    } else {
        const u32 dot_bit = (0.0f < dot) ? 0u : 2u;
        const u32 cross_bit = (cross <= 0.0f) ? 1u : 0u;
        rect->count = 8u;
        placement = dot_bit | cross_bit;
    }
    const float b_y = hot::psp_mul(basis_y, scale_b);
    const float a_y = hot::psp_mul(scale_a, basis_y);
    const float b_x = hot::psp_mul(basis_x, scale_b);
    const float shift_y = basis->shift_y;
    const float a_x = hot::psp_mul(basis_x, scale_a);
    const float shift_x = basis->shift_x;
    const float x2 = rect->x2;
    const float y2 = rect->y2;
    const float x3 = rect->x3;
    const float y3 = rect->y3;
    switch (placement) {
    case 0: {
        put_float(game, rect + 0x30U, (x3 - shift_x) - b_x);
        put_float(game, rect + 0x38U, a_x + (x3 - shift_x));
        put_float(game, rect + 0x3CU, a_y + (y3 - shift_y));
        put_float(game, rect + 0x34U, (y3 - shift_y) - b_y);
        put_float(game, rect + 0x28U, (x2 - shift_x) - b_x);
        put_float(game, rect + 0x2CU, (y2 - shift_y) - b_y);
        put_float(game, rect + 0x20U, (shift_x + x2) - b_x);
        put_float(game, rect + 0x24U, (shift_y + y2) - b_y);
        put_float(game, rect + 0x18U, (shift_x + x1) - b_x);
        put_float(game, rect + 0x1CU, (shift_y + y1) - b_y);
        put_float(game, rect + 0x10U, a_x + (shift_x + x1));
        put_float(game, rect + 0x14U, a_y + (shift_y + y1));
        put_float(game, rect + 0x8U, a_x + (shift_x + x0));
        put_float(game, rect + 0xCU, a_y + (shift_y + y0));
        put_float(game, rect + 0x0U, a_x + (x0 - shift_x));
        put_float(game, rect + 0x4U, a_y + (y0 - shift_y));
        break;
    }
    case 1: {
        put_float(game, rect + 0x30U, a_x + (x3 - shift_x));
        put_float(game, rect + 0x38U, a_x + (shift_x + x3));
        put_float(game, rect + 0x3CU, a_y + (shift_y + y3));
        put_float(game, rect + 0x34U, a_y + (y3 - shift_y));
        put_float(game, rect + 0x28U, a_x + (x2 - shift_x));
        put_float(game, rect + 0x2CU, a_y + (y2 - shift_y));
        put_float(game, rect + 0x20U, (x2 - shift_x) - b_x);
        put_float(game, rect + 0x24U, (y2 - shift_y) - b_y);
        put_float(game, rect + 0x18U, (x1 - shift_x) - b_x);
        put_float(game, rect + 0x1CU, (y1 - shift_y) - b_y);
        put_float(game, rect + 0x10U, (shift_x + x1) - b_x);
        put_float(game, rect + 0x14U, (shift_y + y1) - b_y);
        put_float(game, rect + 0x8U, (shift_x + x0) - b_x);
        put_float(game, rect + 0xCU, (shift_y + y0) - b_y);
        put_float(game, rect + 0x0U, a_x + (shift_x + x0));
        put_float(game, rect + 0x4U, a_y + (shift_y + y0));
        break;
    }
    case 2: {
        put_float(game, rect + 0x30U, (shift_x + x3) - b_x);
        put_float(game, rect + 0x38U, (x3 - shift_x) - b_x);
        put_float(game, rect + 0x3CU, (y3 - shift_y) - b_y);
        put_float(game, rect + 0x34U, (shift_y + y3) - b_y);
        put_float(game, rect + 0x28U, (shift_x + x2) - b_x);
        put_float(game, rect + 0x2CU, (shift_y + y2) - b_y);
        put_float(game, rect + 0x20U, a_x + (shift_x + x2));
        put_float(game, rect + 0x24U, a_y + (shift_y + y2));
        put_float(game, rect + 0x18U, a_x + (shift_x + x1));
        put_float(game, rect + 0x1CU, a_y + (shift_y + y1));
        put_float(game, rect + 0x10U, a_x + (x1 - shift_x));
        put_float(game, rect + 0x14U, a_y + (y1 - shift_y));
        put_float(game, rect + 0x8U, a_x + (x0 - shift_x));
        put_float(game, rect + 0xCU, a_y + (y0 - shift_y));
        put_float(game, rect + 0x0U, (x0 - shift_x) - b_x);
        put_float(game, rect + 0x4U, (y0 - shift_y) - b_y);
        break;
    }
    case 3: {
        put_float(game, rect + 0x30U, a_x + (shift_x + x3));
        put_float(game, rect + 0x38U, (shift_x + x3) - b_x);
        put_float(game, rect + 0x3CU, (shift_y + y3) - b_y);
        put_float(game, rect + 0x34U, a_y + (shift_y + y3));
        put_float(game, rect + 0x28U, a_x + (shift_x + x2));
        put_float(game, rect + 0x2CU, a_y + (shift_y + y2));
        put_float(game, rect + 0x20U, a_x + (x2 - shift_x));
        put_float(game, rect + 0x24U, a_y + (y2 - shift_y));
        put_float(game, rect + 0x18U, a_x + (x1 - shift_x));
        put_float(game, rect + 0x1CU, a_y + (y1 - shift_y));
        put_float(game, rect + 0x10U, (x1 - shift_x) - b_x);
        put_float(game, rect + 0x14U, (y1 - shift_y) - b_y);
        put_float(game, rect + 0x8U, (x0 - shift_x) - b_x);
        put_float(game, rect + 0xCU, (y0 - shift_y) - b_y);
        put_float(game, rect + 0x0U, (shift_x + x0) - b_x);
        put_float(game, rect + 0x4U, (shift_y + y0) - b_y);
        break;
    }
    case 4: {
        put_float(game, rect + 0x0U, x0 + (shift_x + a_x));
        put_float(game, rect + 0x4U, y0 + (shift_y + a_y));
        put_float(game, rect + 0x8U, x1 + (shift_x - b_x));
        put_float(game, rect + 0xCU, y1 + (shift_y - b_y));
        put_float(game, rect + 0x10U, x2 + ((-shift_x) - b_x));
        put_float(game, rect + 0x1CU, y3 + (a_y - shift_y));
        put_float(game, rect + 0x14U, y2 + ((-shift_y) - b_y));
        put_float(game, rect + 0x18U, x3 + (a_x - shift_x));
        break;
    }
    case 5: {
        put_float(game, rect + 0x0U, x0 + ((-shift_x) - b_x));
        put_float(game, rect + 0x4U, y0 + ((-shift_y) - b_y));
        put_float(game, rect + 0x8U, x1 + (a_x - shift_x));
        put_float(game, rect + 0xCU, y1 + (a_y - shift_y));
        put_float(game, rect + 0x10U, x2 + (shift_x + a_x));
        put_float(game, rect + 0x1CU, y3 + (shift_y - b_y));
        put_float(game, rect + 0x14U, y2 + (shift_y + a_y));
        put_float(game, rect + 0x18U, x3 + (shift_x - b_x));
        break;
    }
    case 6: {
        put_float(game, rect + 0x0U, x0 + (a_x - shift_x));
        put_float(game, rect + 0x4U, y0 + (a_y - shift_y));
        put_float(game, rect + 0x8U, x1 + (shift_x + a_x));
        put_float(game, rect + 0xCU, y1 + (shift_y + a_y));
        put_float(game, rect + 0x10U, x2 + (shift_x - b_x));
        put_float(game, rect + 0x1CU, y3 + ((-shift_y) - b_y));
        put_float(game, rect + 0x14U, y2 + (shift_y - b_y));
        put_float(game, rect + 0x18U, x3 + ((-shift_x) - b_x));
        break;
    }
    case 7: {
        put_float(game, rect + 0x0U, x0 + (shift_x - b_x));
        put_float(game, rect + 0x4U, y0 + (shift_y - b_y));
        put_float(game, rect + 0x8U, x1 + ((-shift_x) - b_x));
        put_float(game, rect + 0xCU, y1 + ((-shift_y) - b_y));
        put_float(game, rect + 0x10U, x2 + (a_x - shift_x));
        put_float(game, rect + 0x1CU, y3 + (shift_y + a_y));
        put_float(game, rect + 0x14U, y2 + (a_y - shift_y));
        put_float(game, rect + 0x18U, x3 + (shift_x + a_x));
        break;
    }
    default: break;
    }
    return methods_08C89D9C + (placement << 2);
}

// 0x088B6600: the row of a0's 72-byte table at +0xA4 that the byte at a1 selects (row = a0 + 0xA4 + byte * 72). Byte 0xFF
// returns a0 + 0x88 when the halfword at a1 is non-zero after xor 0x1FF, else a0 + 0x90. Any other byte returns the row's slot
// (next byte + 1 when it is below the row count at +0x40 minus 1, else 0) times 8 past the row.
GT_FUNCTION(0x088B6600u, get_next_row_entry, Word, (Game &game, Ptr<Object_088B5DA4> self, Ptr<Object_088B6600_1> pointer)) {
    const u32 byte = u8_at(game, pointer);
    const Ptr<Object_088B6600_row> row = self + 0xA4u + (byte << 6) + (byte << 3);
    u32 result;
    if (byte != 0xFFu) {
        const u32 limit = row->limit - 1u;
        const u32 next = u8_at(game, pointer + 1u);
        const u32 slot = next < limit ? next + 1u : 0u;
        result = row + (slot << 3);
    } else {
        const bool flagged = (pointer->flags ^ 0x1FFu) != 0u;
        result = flagged ? self + 0x88u : self + 0x90u;
    }
    return result;
}

GT_FUNCTION(0x088B6664u, reset_and_clear_fields, Void, (Game &game, Ptr<u8> self)) {
    GT_FRAME(0x10u);
    func_088B5D24(game, self);
    for (const u32 offset : {0x198u, 0x18Cu, 0x194u, 0x190u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x088B6698u, get_table_entry_2, Word, (Game &game, Ptr<Object_088B5DA4> table, Ptr<Object_088B6698_1> key)) {
    const u32 first = u8_at(game, key);
    Ptr<Object_088B6600_result> result = address_of(table->f90);
    if (first != 0xFFu) result = table + 0xA4u + first * 0x48u + (u8_at(game, key + 1u) << 3);
    else if ((key->key ^ 0x1FFu) != 0u) result = address_of(table->f88);
    return result;
}

// Transforms the vector at *a1 (x, y, z) by the matrix words at a0+0x40..+0x68 (offsets 0, 4, 8, 0x10, 0x14, 0x18, 0x20, 0x24, 0x28) and writes the three results at a0+0x98, +0x9C, +0xA0.
GT_FUNCTION(0x088B6758u, transform_vector_by_matrix, Void, (Game &game, Ptr<Object_088B6758> self, Ptr<Vector3> vector)) {
    const Ptr<Object_088B6758_m> m = address_of(self->matrix);
    const float x = vector->x;
    const float y = vector->y;
    const float z = vector->z;
    const float m0 = self->matrix.f0;
    const float m4 = m->matrix_01;
    const float m8 = m->matrix_02;
    const float m10 = m->matrix_10;
    const float m14 = m->matrix_11;
    const float m18 = m->matrix_12;
    const float m20 = m->matrix_20;
    const float m24 = m->matrix_21;
    const float m28 = m->matrix_22;
    const float row0 = x * m0 + y * m10 + z * m20;
    const float row1 = x * m4 + y * m14 + z * m24;
    const float row2 = x * m8 + y * m18 + z * m28;
    self->row0 = row0;
    self->f9C = row1;
    self->row2 = row2;
}

// Segment A->B (a0 -> a1) against the convex polygon at a2 (8-byte vertices, count at +0x40), Liang-Barsky per edge:
// den and num come from the edge's cross terms. den == 0 rejects when num <= 0. Otherwise u = num / den narrows the
// entry parameter (den < 0) or the exit parameter (den > 0); the segment is rejected when exit - entry <= 0.01.
// v0 = 1 when every edge keeps it (and for an empty polygon), else 0.
GT_FUNCTION(0x088B67DCu, does_segment_cross_polygon, Word, (Game &game, Ptr<Object_088B67DC> seg_a, Ptr<Object_088B67DC_1> seg_b, Ptr<Object_088B67DC_2> polygon)) {
    const u32 count = polygon->count;
    if (count == 0u) { return 1u;  }
    const float ax = seg_a->x;
    const float ay = seg_a->y;
    const float dx = seg_b->x - ax;
    const float dy = seg_b->y - ay;
    float t_enter = 0.0f;
    float t_exit = 1.0f;
    for (u32 i = 0; i < count; ++i) {
        const u32 next = (i == count - 1u) ? 0u : i + 1u;
        const Ptr<Object_088B66E8_result> p = address_of(polygon->vertices[i]);
        const Ptr<Object_088B66E8_result> q = address_of(polygon->vertices[next]);
        const float px = p->x;
        const float py = p->y;
        const float qx = q->x;
        const float qy = q->y;
        const float ny = py - qy;
        const float ex = qx - px;
        const float den = dx * ny + dy * ex;
        const float num = ny * (px - ax) + ex * (py - ay);
        if (den == 0.0f) {
            if (num <= 0.0f) { return 0u;  }
            continue;
        }
        const float u = num / den;
        if (den < 0.0f) {
            if (t_enter < u) t_enter = u;
        } else {
            if (u < t_exit) t_exit = u;
        }
        if (-0.01f <= t_enter - t_exit) { return 0u;  }
    }
    return 1u;
}

// point = a point (x at +0, y at +4), a1 = a closed polygon: N records of two floats (x, y) with N = the word at +0x40 of a1.
// Point-in-polygon edge test: for each edge from record k to record (k + 1) mod N, the cross product of the edge with the vector
// from the edge's start to the point must not be negative. v0 = 1 when no edge fails, 0 at the first that does; N = 0 gives 1.
// Leaf: f0 = the last cross product computed.
GT_FUNCTION(0x088B6A3Cu, is_point_in_polygon, Word, (Game &game, Ptr<Object_088B6A3C> point, Ptr<Object_088B67DC_2> polygon)) {
    const u32 count = polygon->count;
    if (count == 0u) {
        return 1u;
    }
    const float px = point->x_coordinate;
    const float py = point->y_coordinate;
    for (u32 k = 0u; k < count; ++k) {
        const Ptr<Object_088B66E8_result> current = address_of(polygon->vertices[k]);
        const Ptr<Object_088B66E8_result> next = address_of(polygon->vertices[k + 1u == count ? 0u : k + 1u]);
        const float x0 = current->x;
        const float y0 = current->y;
        const float x1 = next->x;
        const float y1 = next->y;
        const float cross = (x1 - x0) * (y0 - py) - (y1 - y0) * (x0 - px);
        if (cross < 0.0f) {
            return 0u;
        }
    }
    return 1u;
}

// compute_course_point_distance(const id *a, const id *b, course) -> the distance between the two points get_table_entry_2 finds
// (sqrt_or_zero of the squared sum) plus |half the course span (+0x80 - +0x84) - a's x|.
GT_FUNCTION(0x088B6B48u, compute_course_point_distance, Float, (Game &game, Ptr<Object_088B6B48> a, Ptr<Object_088B6B48_1> b, Ptr<Object_088B5DA4> course)) {
    GT_FRAME(0x20u);
    put16(game, frame.at(6u), static_cast<u16>(b->f2));
    put8(game, frame.at(5u), static_cast<u8>(b->f1));
    put8(game, frame.at(4u), static_cast<u8>(b->f0));
    const Ptr<Object_088B6B48_p> p = get_table_entry_2(game, course, frame.at(4u));
    put8(game, frame.at(0u), static_cast<u8>(a->f0));
    put8(game, frame.at(1u), static_cast<u8>(a->f1));
    put16(game, frame.at(2u), static_cast<u16>(a->f2));
    const Ptr<Object_088B6B48_q> q = get_table_entry_2(game, course, frame.at(0u));
    const float dx = p->x - q->x, dy = p->y - q->y;
    const float distance = sqrt_or_zero(game, hot::psp_mul(dx, dx) + hot::psp_mul(dy, dy));
    const float offset = hot::psp_mul(course->high_bound - course->low_bound, 0.5f) - q->x;
    return distance + std::bit_cast<float>(std::bit_cast<u32>(offset) & 0x7FFFFFFFu);
}

// 0x088B6C1C (a table, two 4-byte keys, a target of two floats): three lookups by key_a's key, the point of the first seen from the midpoint of
// the other two, then more lookups by key_a and key_b and the target; returns 1 when the cross products have the signs the original reads as a
// hit, else 0.
GT_FUNCTION(0x088B6C1Cu, test_target_between_key_points, Word, (Game &game, Ptr<Object_088B5DA4> self, Ptr<Object_088B6C1C_1> key_b, Ptr<Object_088B6C1C_2> key_a, Ptr<Object_088B6C1C_3> target)) {
    GT_FRAME(0x60u);
    const u32 a_byte0 = key_a->group;
    const u32 a_byte1 = key_a->f1;
    const u32 a_half = key_a->f2;
    put8(game, frame.at(0x14u), a_byte0);
    put8(game, frame.at(0x15u), a_byte1);
    put16(game, frame.at(0x16u), a_half);
    const Ptr<Object_088B6C1C_first> first = get_table_entry_2(game, self, frame.at(0x14u));
    put8(game, frame.at(0x10u), a_byte0);
    put8(game, frame.at(0x11u), a_byte1);
    put16(game, frame.at(0x12u), a_half);
    const Ptr<Object_088B6600_result> second = get_next_row_entry(game, self, frame.at(0x10u));
    put8(game, frame.at(0xCu), a_byte0);
    put8(game, frame.at(0xDu), a_byte1);
    put16(game, frame.at(0xEu), a_half);
    const Ptr<Object_088B66E8_result> third = get_preceding_row_entry(game, self, frame.at(0xCu));
    const float third_y = third->y;
    const float third_x = third->x;
    const float sum_y = second->y + third_y;
    const float sum_x = second->x + third_x;
    const float first_y = first->y;
    const float first_x = first->x;
    const float middle_y = hot::psp_mul(sum_y, 0.5f);
    const float middle_x = hot::psp_mul(sum_x, 0.5f);
    const float axis_y = first_y - middle_y;
    const float axis_x = first_x - middle_x;
    put8(game, frame.at(8u), a_byte0);
    put8(game, frame.at(9u), a_byte1);
    put16(game, frame.at(0xAu), a_half);
    const Ptr<Object_088B6C1C_fourth> a_point = get_table_entry_2(game, self, frame.at(8u));
    const u32 b_byte0 = key_b->f0;
    const u32 b_byte1 = key_b->f1;
    const u32 b_half = key_b->f2;
    put8(game, frame.at(4u), b_byte0);
    put8(game, frame.at(5u), b_byte1);
    put16(game, frame.at(6u), b_half);
    const Ptr<Object_088B6C1C_fifth> b_point = get_table_entry_2(game, self, frame.at(4u));
    const float between_y = a_point->y - b_point->y;
    const float between_x = a_point->x - b_point->x;
    put8(game, frame.at(0u), a_byte0);
    put8(game, frame.at(1u), a_byte1);
    put16(game, frame.at(2u), a_half);
    const Ptr<Object_088B6C1C_sixth> start = get_table_entry_2(game, self, frame.at(0u));
    const float to_target_y = target->y - start->y;
    const float to_target_x = target->x - start->x;
    const float axis_cross_between = hot::psp_mul(axis_x, between_y) - hot::psp_mul(axis_y, between_x);
    const float target_cross_between = hot::psp_mul(between_y, to_target_x) - hot::psp_mul(between_x, to_target_y);
    const float axis_cross_target = hot::psp_mul(axis_x, to_target_y) - hot::psp_mul(axis_y, to_target_x);
    const float first_side = hot::psp_mul(axis_cross_between, target_cross_between);
    const float second_side = hot::psp_mul(axis_cross_between, axis_cross_target);
    const bool hit = !(0.0f <= first_side) && !(second_side <= 0.0f);
    return hit ? 1u : 0u;
}

// compute_path_step_cost(a, b, course) -> the cost of going from cell a to cell b of the course grid: the distance
// between their positions (get_table_entry_2), plus 10 x the squared overshoot past the track's half-width
// (+0x80 / +0x84), times 1 - (1 - cos(turn)) / 2 for the heading change (get_xy_heading_as_short against a's +0x2;
// 0x8000 = pi).
GT_FUNCTION(0x088B6E08u, compute_path_step_cost, Float, (Game &game, Ptr<Object_088B6E08> a, Ptr<Object_088B6E08_1> b, Ptr<Object_088B5DA4> course)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_088B5E24, local_8, 8u);
    put16(game, frame.at(6u), b->f2);
    put8(game, frame.at(5u), b->f1);
    put8(game, frame.at(4u), b->f0);
    const Ptr<Object_088B6E08_to> to = get_table_entry_2(game, course, frame.at(4u));
    put8(game, frame.at(1u), a->f1);
    put16(game, frame.at(2u), a->f2);
    put8(game, frame.at(0u), a->f0);
    const Ptr<Object_088B6E08_from> from = get_table_entry_2(game, course, frame.at(0u));
    const float tx = to->x, ty = to->y;
    local_8.x_component = tx;
    local_8.z_component = ty;
    local_8.x_component = tx - from->x;
    local_8.z_component = ty - from->f4;
    const u32 heading = get_xy_heading_as_short(game, &local_8);
    const float dx = local_8.x_component, dy = local_8.z_component;
    const auto turn = static_cast<s16>(heading - a->f2);
    float cost = sqrt_or_zero(game, hot::psp_mul(dx, dx) + hot::psp_mul(dy, dy));
    const float low = -course->low_bound;
    const float x = to->x;
    if (x < low) {
        cost = cost + hot::psp_mul(hot::psp_mul(low - x, low - x), 10.0f);
    } else if (const float high = course->high_bound; high < x) {
        cost = cost + hot::psp_mul(hot::psp_mul(x - high, x - high), 10.0f);
    }
    const float angle = hot::psp_mul(hot::psp_mul(static_cast<float>(turn), std::bit_cast<float>(0x40490FDBu)), std::bit_cast<float>(0x38000000u));
    const float cosine = compute_sine(game, angle);
    return hot::psp_mul(cost, hot::psp_mul(cosine - 1.0f, -0.5f) + 1.0f);
}

GT_FUNCTION(0x088B75D0u, func_088B75D0, Void, (Game &game, Ptr<Object_088B6758> self, Ptr<Object_088B73D0_1> source)) {
    set_up_transform_matrices(game, self, source);
}

// 0x088B7F74 (a0 = object with a plane at +0x20, a1 / a2 = two objects whose positions are at +0x28..+0x30 and their
// offset triples at +0x64..+0x6C): a culling test of the two positions against the object's plane, then
// 0x088B723C(a0, f12 = reach) finds a shared list; 0x088B75D8(found, a1+0x28, a2+0x28, a0+0x40) fills it, whose
// entries (8 bytes, count at +0x40) are rescaled and finally reversed. v0 is the address a2+0x64 on the culling exits,
// 0 after the first null answer, 0x088B75D8's result when the list is empty, and found + 8 * (count/2 - 1) after a
// reversal.
GT_FUNCTION(0x088B7F74u, build_culled_position_list, Word, (Game &game, Ptr<Object_088B723C> self, Ptr<Object_088B7F74_1> other, Ptr<Object_088B7F74_1> third)) {
    GT_FRAME(0x30u);
    const float plane_x = self->plane_x;
    const float plane_y = self->plane_y;
    const float plane_z = self->plane_z;
    // Third minus second: position (+0x28..+0x30) and its offset triple (+0x64..+0x6C).
    const float dx = third->position.x_coordinate - other->position.x_coordinate;
    const float dy = third->position.y_coordinate - other->position.y_coordinate;
    const float dz = third->position.z_coordinate - other->position.z_coordinate;
    const float distance = (hot::psp_mul(dx, plane_x) + hot::psp_mul(dy, plane_y)) + hot::psp_mul(dz, plane_z);
    const float near_limit = -((float_at(game, third + 0x60u) + float_at(game, other + 0x54u)) - 0.5f);
    if (distance < near_limit) {
        return third + 0x64u;
    }
    const float far_limit =
        (float_at(game, third + 0x54u) + float_at(game, other + 0x60u)) + 10.0f;
    const float ex = float_at(game, third + 0x64u) - float_at(game, other + 0x64u);
    const float ey = float_at(game, third + 0x68u) - float_at(game, other + 0x68u);
    const float ez = float_at(game, third + 0x6Cu) - float_at(game, other + 0x6Cu);
    if (!(distance <= far_limit)) {
        const float facing = (hot::psp_mul(ex, plane_x) + hot::psp_mul(ey, plane_y)) + hot::psp_mul(ez, plane_z);
        if (0.0f <= facing) {
            return third + 0x64u;
        }
    }
    // The two weight factors the list is rescaled with: the offset triple against the object's +0x40..+0x68 rows.
    const float weight_x =
        (hot::psp_mul(ex, self->f40.f8) + hot::psp_mul(ey, self->f40.f18)) +
        hot::psp_mul(ez, self->f40.f28);
    const float weight_y =
        (hot::psp_mul(ex, self->f40.f0) + hot::psp_mul(ey, self->f40.f10)) +
        hot::psp_mul(ez, self->f40.f20);
    if (weight_x == 0.0f) {
        return third + 0x64u;
    }
    const float spread =
        (hot::psp_mul(dx, self->normal_x) + hot::psp_mul(dy, self->normal_y)) +
        hot::psp_mul(dz, self->normal_z);
    const float reach = std::fabs(distance) + std::fabs(spread);

    const Ptr<Object_088B5ED4> found = push_value_into_heap_2(game, self, reach);
    if (found == 0u) {
        return 0u;
    }
    u32 result = compute_transformed_rect_corners(game, found, address_of(other->position), address_of(third->position), address_of(self->f40));

    const Ptr<Object_088B5ED4> count = found->count;
    if (count == 0u) {
        // v0 keeps 0x088B75D8's result.
        return result;
    }
    const float divisor = -weight_x;
    for (u32 index = 0u, slot = found;; ++index, slot += 8u) {
        const float ratio = float_at(game, slot + 4u) / divisor;
        const float offset = weight_y - self->f98;
        put_float(game, slot, float_at(game, slot) + hot::psp_mul(ratio, offset));
        put_float(game, slot + 4u, hot::psp_mul(ratio, -self->fA0));
        if (!(index + 1u < found->count)) break;
    }
    result = 0u;
    if (0.0f < weight_x) {
        // Reverse the entries, swapping an 8-byte pair from both ends count/2 times.
        const u32 half = count >> 1u;
        if (half != 0u) {
            u32 low = 0u;
            u32 high = count - 1u;
            do {
                const Ptr<Object_088B7F74_from> from = address_of(found->first_corner[high]);
                const Ptr<Object_088B7F74_from> to = address_of(found->first_corner[low]);
                const float head = from->head;
                const float tail = to->head;
                to->head = head;
                ++low;
                --high;
                const float head_other = to->f4;
                const float tail_other = from->f4;
                to->f4 = tail_other;
                from->f4 = head_other;
                result = to;
                from->head = tail;
            } while (half != low);
        }
    }
    return result;
}

} // namespace gt::game
