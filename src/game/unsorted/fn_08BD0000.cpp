// Functions from 08BD0000 on, in address order.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/transforms.hpp"

namespace gt::game {

using namespace structured;

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BD0310u, lock_current_event_shared_pointer, Void, (Game &game, Ptr<Object_08BD0310> out, Ptr<Object_08AC032C> source)) {
    const Ptr<Object_08BC0DA8_block> control = source->control;
    out->control = control;
    if (control != 0u) {
        for (;;) {
            const u32 uses = control->reference_count;
            if (uses == 0u) break;
            if (control->reference_count == uses) {
                control->reference_count = uses + 1u;
                break;
            }
        }
    }
    const u32 object = source->weak_object;
    out->f0 = object;
}

// 0x08BD2A58: copies three floats from the object word(source) reads into dest, re-reading that word per element
// (v0 = the last re-read, f0 = the last float).
GT_FUNCTION(0x08BD2A58u, copy_three_floats_3, Void, (Game &game, Ptr<Object_08BD2A58> dest, Ptr<Object_08BD2A58_1> source)) {
    dest->x = bits_of(source->vector->x);
    dest->y = bits_of(source->vector->y);
    const Ptr<Vector3> object = source->vector;
    const float z = object->z;
    dest->f8 = bits_of(z);
}

GT_FUNCTION(0x08BD2A80u, copy_four_floats_3, Void, (Game &game, Ptr<Object_088FFFF8> self, Ptr<Object_08BD2A80_1> object)) {
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) {
        const u32 answer = object->f0;
        const float element = float_at(game, answer + offset);
        put(game, self + offset, bits_of(element)); }
}

GT_FUNCTION(0x08BD2AB4u, func_08BD2AB4, Void, (Game &game, u32)) {
    func_089000F4(game);
}

GT_FUNCTION(0x08BD2ABCu, func_08BD2ABC, Void, (Game &game, u32)) {
    func_089000FC(game);
}

GT_FUNCTION(0x08BD2AC4u, func_08BD2AC4, Word, (Game &game, u32 self, u32 mode)) {
    return func_0890013C(game, self + 0xFFFFFFF8u, mode);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BD2B04u, func_08BD2B04, Void, (Game &game, u32 base, u32 x, Ptr<Object_08900158_2> control)) {
    Class_08CC5408_evaluate_control_point(game, base - 8u, x, control);
}

GT_FUNCTION(0x08BD2B0Cu, func_08BD2B0C, Word, (Game &game, u32 self, u32 a1)) {
    return Class_08CC5408_update_and_apply_fog(game, self + 0xFFFFFFFCu, a1);
}

// clears the first three words of `self`, then runs forward_with_third_zeroed on it with 0 as its third value
GT_FUNCTION(0x08BD2B48u, construct_and_forward, Void, (Game &game, Ptr<Object_08B9BD70> self, u32 second, Ptr<s8>, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    GT_SHARED_FRAME(0x10u);
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    (void)forward_with_third_zeroed(game, self, second, 0u, fourth, fifth, sixth, seventh, eighth);
}

GT_FUNCTION(0x08BD2BB8u, func_08BD2BB8, Void, (Game &game, Ptr<Object_089058D8> self)) {
    self->method_table = methods_08CC4358;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BD2BC8u, func_08BD2BC8, Word, (Game &game, Ptr<Object_089058D8> self)) {
    self->method_table = methods_08CC4358;
    return methods_08CC4358;
}

// func_08BD2BD8 / BF0 / C08 / C20 / C38(field, delta): *field += delta unless *field is null; v0 = the old *field.
GT_FUNCTION(0x08BD2BD8u, func_08BD2BD8, Void, (Game &game, Ptr<Object_08BD2BD8> self, u32 distance)) {
    const u32 old = self->f0;
    if (old != 0u) self->f0 = old + distance;
}

GT_FUNCTION(0x08BD2BF0u, func_08BD2BF0, Void, (Game &game, Ptr<Object_08BD2BF0> self, u32 distance)) {
    const u32 old = self->f0;
    if (old != 0u) self->f0 = old + distance;
}

GT_FUNCTION(0x08BD2C08u, func_08BD2C08, Void, (Game &game, Ptr<Object_08BD2C08> self, u32 distance)) {
    const u32 old = self->f0;
    if (old != 0u) self->f0 = old + distance;
}

GT_FUNCTION(0x08BD2C20u, func_08BD2C20, Void, (Game &game, Ptr<Object_08BD2C20> self, u32 distance)) {
    const u32 old = self->f0;
    if (old != 0u) self->f0 = old + distance;
}

GT_FUNCTION(0x08BD2C38u, func_08BD2C38, Void, (Game &game, Ptr<Object_08BD2C38> self, u32 distance)) {
    const u32 old = self->f0;
    if (old != 0u) self->f0 = old + distance;
}

GT_FUNCTION(0x08BD2C50u, func_08BD2C50, Void, (Game &game, Ptr<Object_0890153C> self)) {
    if (self == 0u) return;
    reset_entries_if_held(game, self);
}

GT_FUNCTION(0x08BD2C68u, relocate_pointer_by_delta, Void, (Game &game, Ptr<Object_08BD2C68> field, u32 delta)) {
    const Ptr<Object_088853F0_1> old = field->f0;
    const Ptr<Object_088853F0_1> sum = old + delta;
    // relocate_pointer_by_delta sets v0 = delta + old before testing old; the others keep v0 = old.
    if (old == 0u) return;
    field->f0 = sum;
    relocate_to_new_base(game, sum, true ? 0u : delta);
}

// relocate_resource_pointer / relocate_block_pointer / relocate_object_pointer / relocate_pointer_by_delta(field, delta): as above, then for a non-null *field a tail call (a0 = the new
// pointer, a1 = delta, a2 = field; relocate_pointer_by_delta passes a1 = 0 and has v0 = the new pointer even when *field is null).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): relocate_pointer_by_delta with a non-null *field (the store and the tail call with a1 = 0); the null *field of the others is taken (v0 = 0).
GT_FUNCTION(0x08BD2C94u, relocate_resource_pointer, Void, (Game &game, Ptr<Object_08BD2C94> field, u32 delta)) {
    const Ptr<Object_0890815C> old = field->resource_pointer;
    const Ptr<Object_0890815C> sum = old + delta;
    // relocate_pointer_by_delta sets v0 = delta + old before testing old; the others keep v0 = old.
    if (old == 0u) return;
    field->resource_pointer = sum;
    relocate_resource(game, sum);
}

GT_FUNCTION(0x08BD2CDCu, relocate_block_pointer, Void, (Game &game, Ptr<Object_08BD2CDC> field, u32 delta)) {
    const Ptr<Object_08909CB4> old = field->f0;
    const Ptr<Object_08909CB4> sum = old + delta;
    // relocate_pointer_by_delta sets v0 = delta + old before testing old; the others keep v0 = old.
    if (old == 0u) return;
    field->f0 = sum;
    relocate_block_pointers(game, sum);
}

GT_FUNCTION(0x08BD2D00u, relocate_object_pointer, Void, (Game &game, Ptr<Object_08BD2D00> field, u32 delta)) {
    const Ptr<Object_08903958> old = field->f0;
    const Ptr<Object_08903958> sum = old + delta;
    // relocate_pointer_by_delta sets v0 = delta + old before testing old; the others keep v0 = old.
    if (old == 0u) return;
    field->f0 = sum;
    relocate_object_with_tables(game, sum);
}

GT_FUNCTION(0x08BD2D60u, func_08BD2D60, Void, (Game &)) {
}

GT_FUNCTION(0x08BD2D68u, func_08BD2D68, Word, (Game &, u32 preferred, u32 fallback)) {
    return preferred != 0u ? preferred : fallback;
}

// func_08BD2D74(flag, a, b) -> a when the low byte of flag is set, else b (or a when b is 0).
GT_FUNCTION(0x08BD2D74u, func_08BD2D74, Word, (Game &, u32 inverted, u32 set_value, u32 fallback)) {
    if (fallback == 0u) fallback = set_value;
    return (inverted & 0xFFu) != 0u ? set_value : fallback;
}

GT_FUNCTION(0x08BD2D88u, bind_target_callbacks, Word, (Game &game, Ptr<Object_08BD2D88> self)) {
    const Ptr<Object_08BD2D88_target> target = self->target;
    self->f10 = 0x08BD3824u;
    self->callback_context = self;
    target->f78 = self;
    target->second_callback = 0x08BD3718u;
    target->callback = 0u;
    target->callback_context = 0u;
    return 0x08BD3718u;
}

GT_FUNCTION(0x08BD2DB8u, func_08BD2DB8, Word, (Game &)) {
    return 0x08BD3DE4u;
}

// func_08BD2DC4(a, n): n when it is not negative, else func_08AF2954(a, n) (tail call, v0 holds n meanwhile).
// Branches the routes do not take (checked against the asm by hand): a non-negative n (returned as it is).
GT_FUNCTION(0x08BD2DC4u, func_08BD2DC4, Word, (Game &game, u32 self, u32 candidate)) {
    if (static_cast<s32>(candidate) >= 0) return candidate;
    return func_08AF2954(game, self);
}

GT_FUNCTION(0x08BD2DF4u, func_08BD2DF4, Void, (Game &game, Ptr<Object_08BD2DF4>, Ptr<Object_08BD2DF4_1> out)) {
    out->f0 = 0u;
    out->f8 = 0u;
    out->f4 = 0u;
}

// Calls forward_to_active_object on the first field of `source`; when the low byte of `flag` is set, passes the result to transform_direction_with and returns `out`,
// else returns the result.
GT_FUNCTION(0x08BD2E04u, get_held_object_direction, Word, (Game &game, u32 out, Ptr<Object_08909B30_1> source, u32 flag)) {
    u32 returned = 0u;
    GT_FRAME(0x10u);
    {
        Ptr<Object_08AF1068_1> key = source->f0;
        const bool enabled = (flag & 0xFFu) != 0u;
        const u32 result = forward_to_active_object(game, key); returned = result;
        if (enabled) {
            render::transform_direction_with(game, 7u, out, result, 1u, 0u);
            return out;
        }
    }
    return returned;
}

// Calls forward_to_active_object on `source`; when the low byte of `flag` is set, gives the result to transform_direction_with for `out` and returns `out`,
// else returns the result.
GT_FUNCTION(0x08BD2E5Cu, get_object_direction, Word, (Game &game, u32 out, Ptr<Object_08AF1068_1> source, u32 flag)) {
    u32 returned = 0u;
    GT_FRAME(0x10u);
    {
        Ptr<Object_08AF1068_1> key = source;
        const bool enabled = (flag & 0xFFu) != 0u;
        const u32 result = forward_to_active_object(game, key); returned = result;
        if (enabled) {
            render::transform_direction_with(game, 7u, out, result, 1u, 0u);
            return out;
        }
    }
    return returned;
}

GT_FUNCTION(0x08BD2F04u, func_08BD2F04, Word, (Game &game, Ptr<Object_08BD2F04> self)) {
    self->method_table = methods_08CC5500;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BD2F14u, Class_08CC5500_destroy_and_delete, Void, (Game &game, Ptr<Object_08BD2F04> self)) {
    self->method_table = methods_08CC5500;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BD2F48u, func_08BD2F48, Word, (Game &game, Ptr<Object_08BD2F48> self)) {
    self->method_table = methods_08CC54C8;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BD2F58u, Class_08CC54C8_destroy_and_delete, Void, (Game &game, Ptr<Object_08BD2F48> self)) {
    self->method_table = methods_08CC54C8;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// run_track_entries(out, first, last, state) -> out: run_track_entry_for_mode(*state[0], halfword p, state[0], state[1]) for each halfword p of [first, last)
// (state re-read for each); then out = {state[0], state[1]}.
GT_FUNCTION(0x08BD2F8Cu, run_track_entries, Void, (Game &game, Ptr<Object_08BD2F8C> out, Ptr<u16> p, u32 last, Ptr<Object_08BD2F8C_3> state)) {
    {
        GT_FRAME(0x20u);
        while (p != last) {
            const Ptr<Object_08AF7FF8_1> first_word = state->f0;
            const u32 element = *p;
            const u32 second_word = state->f4;
            const Ptr<Object_088853F0_1> target = first_word->header;
            ++p;
            run_track_entry_for_mode(game, target, element, first_word, second_word);
        }
    }
    out->f4 = state->f4;
    out->f0 = state->f0;
}

// 0x08BD3088(out, begin, end, record): out = {+0: record->+0, +4: record->+4, +8: record->+8}, one run_entry_by_selector call
// per halfword in [begin, end) with (word(record->+4), record->+0, record->+8, halfword, record->+4); v0 = out.
GT_FUNCTION(0x08BD3088u, process_halfword_range, Void, (Game &game, Ptr<Object_08BD3088> out, Ptr<u16> begin, u32 end, Ptr<Object_08BD3088_3> record)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AF7FF8_1> inner = record->inner;
    const u32 scale = record->scale;
    const u32 base = record->base;
    if (begin != end) {
        for (Ptr<u16> at = begin; at != end; ++at) run_entry_by_selector(game, inner->header, base, scale, *at, inner);
    }
    out->scale = scale;
    out->base = base;
    out->inner = inner;
}

// Passes the two words of the pair at a0 on to 08BD311C.
GT_FUNCTION(0x08BD3190u, func_08BD3190, Void, (Game &game, Ptr<Object_08BD2F48> pair_value, u32 a1)) {
    const u32 third = pair_value->f8;
    const Ptr<Object_08BD2DF4> first = pair_value->owner;
    forward_pair_to_table_2(game, first, a1, third);
}

GT_FUNCTION(0x08BD319Cu, func_08BD319C, Void, (Game &, Ptr<Object_08BD319C> cursor, u32 last)) {
    while (cursor != last) ++cursor;
}

GT_FUNCTION(0x08BD31ACu, func_08BD31AC, Void, (Game &game, Ptr<Object_08BD31AC> self, Ptr<Object_08BD31AC_1> source)) {
    const Ptr<Object_08BD31AC_answer> answer = source == 0u ? nullptr : Ptr<Object_08BD31AC_answer>(source->answer);
    self->answer = answer;
}

GT_FUNCTION(0x08BD31C0u, func_08BD31C0, Void, (Game &game, Ptr<Object_08BD31C0> self, Ptr<Object_08BD31AC_1> source)) {
    const Ptr<Object_08BD31AC_answer> answer = source == 0u ? nullptr : Ptr<Object_08BD31AC_answer>(source->answer);
    self->answer = answer;
}

// call_then_flag_record / call_then_flag_record_2(self, object): runs func_08BD31C0 / func_08BD31AC(self, object), then sets bit 1 of the word at +0x28 of the
// record object[0x68 / 4] when object is not null. v0 = the new word, else the callee's v0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null object (returns with the callee's v0).
GT_FUNCTION(0x08BD31D4u, call_then_flag_record, Void, (Game &game, Ptr<Object_08BD31C0> self, Ptr<Object_08BD31AC_1> object)) {
    {
        GT_FRAME(0x10u);
        func_08BD31C0(game, self, object);
    }
    if (object == 0u) return;
    const Ptr<Object_08BD31AC_answer> record = object->answer;
    const u32 flags = record->flags | 2u;
    record->flags = flags;
}

// erase_8byte_element_range(this, destination, from): erase the elements [from, this[1]) of a vector of 8-byte elements by moving them down to `destination`
// (the elements at `from` and above go to `destination` and up, two words each, in order), then func_08BD319C(end, this[1], &frame) and this[1] -= (from -
// destination) & ~7. v0 = destination.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a positive count (the `blez` falls into the copy loop, whose rounds load both words
// before storing them and advance both pointers by 8); the compared cases all have an empty tail, so the call gets the destination as its first argument.
GT_FUNCTION(0x08BD3210u, erase_8byte_element_range, Word, (Game &game, Ptr<Object_08BD3210> self, Ptr<Object_08BD319C> destination, Ptr<Object_08BD3210_2> from)) {
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(self->f4 - from) >> 3;
    Ptr<Object_08BD3210_2> source = from;
    Ptr<Object_08BD319C> target = destination;
    if (count > 0) {
        for (s32 i = 0; i < count; ++i) {
            const u32 low = source->low;
            const u32 high = source->high;
            target->low = low;
            target->high = high;
            ++source;
            ++target;
        }
    }
    func_08BD319C(game, target, self->f4);
    const u32 end = self->f4 - ((from - destination) & ~7u);
    self->f4 = end;
    return destination;
}

GT_FUNCTION(0x08BD3400u, call_then_flag_record_2, Void, (Game &game, Ptr<Object_08BD31AC> self, Ptr<Object_08BD31AC_1> object)) {
    {
        GT_FRAME(0x10u);
        func_08BD31AC(game, self, object);
    }
    if (object == 0u) return;
    const Ptr<Object_08BD31AC_answer> record = object->answer;
    const u32 flags = record->flags | 2u;
    record->flags = flags;
}

GT_FUNCTION(0x08BD343Cu, func_08BD343C, Void, (Game &game, Ptr<Object_08BD343C>, Ptr<Object_08BD343C_1> out)) {
    out->f0 = 0u;
    out->f8 = 0u;
    out->f4 = 0u;
}

// When the entry is active, records its index in the context and forwards to one of two handlers by sign.
GT_FUNCTION(0x08BD3554u, Class_08CC54A8_visit_entry_if_active, Void, (Game &game, Ptr<Object_08BD2DF4> self, u32, Ptr<Object_08AFA364_1> context)) {
    const u32 active = u16_at(game, self + 0x16u) & 1u;
    if (active == 0u) return;
    context->f7334 = static_cast<u32>(s8_at(game, self + 0x15u));
    const u32 flags = self->flags;
    const u32 value = self->fC;
    const Ptr<Object_08AF7FF8_1> data = self->holder;
    const u32 bit = (flags >> 17) & 1u;
    if (static_cast<s32>(value) < 0) {
        visit_all_entries(game, data->header, context, bit, data);
    } else {
        run_entry_by_selector(game, data->header, context, bit, value, data);
    }
}

GT_FUNCTION(0x08BD35B4u, set_target_callbacks_enabled_2, Word, (Game &game, Ptr<Object_08BD35B4> self, u32 enable_word)) {
    const u32 enable = enable_word & 0xFFu;
    const Ptr<Object_08BD35B4_result> target = self->f8;
    if (enable != 0u) {
        target->callback = 0x08BD3924u;
        target->f74 = 0x08BD3718u;
        target->callback_context = self;
        target->f78 = self;
        return target;
    }
    target->f78 = self;
    target->f74 = 0x08BD3718u;
    target->callback = 0u;
    target->callback_context = 0u;
    return 0x08BD3718u;
}

// Class_08CBF458_call_child_virtual_method with other constants:
GT_FUNCTION(0x08BD3608u, Class_08CC5570_call_child_virtual_method, Word, (Game &game, Ptr<Object_08BD3608> self)) {
    const Ptr<Object_08BD3608_result> child = self->child;
    if (child == 0u) return child;
    const Ptr<Object_08BD3608_table> table = child->method_table;
    const u32 method = table->method;
    low_word_before(game, table);
    return call_address(game, method, {child}).v0;
}

GT_FUNCTION(0x08BD362Cu, Class_08CC5518_call_child_virtual_method, Word, (Game &game, Ptr<Object_08BD362C> self)) {
    const Ptr<Object_08BD362C_result> object = self->child;
    if (object == 0u) return object;
    low_word_before(game, object->answer);
    const Ptr<Object_08BD362C_answer> answer = object->answer;
    const u32 method_address = answer->method_address;
    low_word_before(game, answer);
    return call_address(game, method_address, {object}).v0;
}

GT_FUNCTION(0x08BD3C3Cu, lock_task_shared_pointer, Void, (Game &game, Ptr<Object_08BD3C3C> dest, Ptr<Object_08AC032C> source)) {
    const Ptr<Object_08BC0DA8_block> block = source->control;
    dest->block = block;
    if (block != 0u) {
        const u32 count = block->reference_count;
        if (count != 0u) block->reference_count = count + 1u;
    }
    const u32 value = source->weak_object;
    dest->f0 = value;
}

GT_FUNCTION(0x08BD3EDCu, func_08BD3EDC, Word, (Game &game, Ptr<Object_08BD343C> self)) {
    self->method_table = methods_08CC1730;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BD3EECu, func_08BD3EEC, Word, (Game &game, Ptr<Object_08BD2DF4> self)) {
    self->method_table = methods_08CC1730;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BD3EFCu, Class_08CC54E0_destroy_and_delete, Void, (Game &game, Ptr<Object_08BD343C> self)) {
    self->method_table = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BD3F90u, Class_08CC54A8_destroy, Void, (Game &game, Ptr<Object_08BD2DF4> self)) {
    self->method_table = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

} // namespace gt::game
