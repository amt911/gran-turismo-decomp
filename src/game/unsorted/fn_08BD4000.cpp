// Functions from 08BD4000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Class_08CC54E0_apply_listed_track_entries(this, arg): s2 = this + 0xC; convert_and_forward_value(s2, arg); s6 = func_08BD2DC4(arg, (signed byte) this[0x24]). With this[0x20] == 1: p = func_08AF296C(arg) (s3), erase_8byte_element_range(p, p[0], p[1]), fp = get_object_direction(sp + 0x10, arg, 0); k = func_089099A0(s2) (0: skip to the end); k == 1: x = evaluate_plane_at_point(fp, this[4][0][0x30] + get_table_entry_by_index(s2, 0) * 48 + 4) and
// append_value_weight_pair(p, this) with f12 = x; otherwise func_08909A28(s2) / get_counted_array_end(s2) give (b, c) and collect_weighted_codes(sp + 0x50, b, c, sp + 0x20) with the record {sp[0x20] = p, this, s6, this[4][0], fp} (sp[0x24..0x30]); its five result words are copied to sp + 0x34..0x44. The end: sort_by_float_key(p), func_08AF29C4(arg) and call_entries_by_mode(p, arg, (result ^ 1) & 0xFF).
// With this[0x20] != 1: p = this[4]; func_089099A0(s2) == 0 ends; 1: run_one_or_all_track_entries(p[0], get_table_entry_by_index(s2, 0), p, s6); otherwise (func_08909A28(s2), get_counted_array_end(s2)) = (b, c), sp[0] = p, sp[4] = s6, set_current_track(p[0], p), run_track_entries(sp + 8, b, c, sp) and reset_pending_object(sp[8][0]), reset_pending_object(sp[0][0]). v0 = the last callee's.
// The delay slots: s3 (= the answer of func_08AF296C) before erase_8byte_element_range's result is dropped, s0 = this[4] before the call of func_089099A0 (k), s7 = s0[0] on both paths of the k == 1 test, s1 = func_08909A28's answer before get_counted_array_end.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, self + 0x20u) == 1u) {`; `if (kind != 0u) {`; `if (kind == 1u) {`; `} else {`; `for (u32 i = 0u; i < 5u; ++i) put(rt, frame.at(0x34u + 4u * i), word(rt, frame.at(0x50u + 4u * i)));`; `if (kind == 0u) return;`; `if (call_set(rt, ctx, 0x089099A0u, {sub}) == 1u) {`
GT_FUNCTION(0x08BD4270u, Class_08CC54E0_apply_listed_track_entries, Void, (Game &game, Ptr<Object_08BD343C> self, Ptr<Object_08AF1068_1> arg)) {
    GT_FRAME(0xA0u);
    const Ptr<Object_089099A0> sub = address_of(self->list);
    convert_and_forward_value(game, sub, arg);
    const u32 chosen = func_08BD2DC4(game, arg, static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, self + 0x24u)))));
    if (self->kind == 1u) {
        const Ptr<Object_08AF10C4> pointer = func_08AF296C(game, arg);
        erase_8byte_element_range(game, pointer_cast<Object_08BD3210>(pointer), pointer_cast<Object_08BD319C>(pointer->begin), pointer_cast<Object_08BD3210_2>(pointer->end));
        const Ptr<Vector4> built = get_object_direction(game, frame.at(0x10u), arg, 0u);
        const Ptr<Object_08AF7FF8_1> inner = self->holder;
        const u32 kind = func_089099A0(game, sub);
        if (kind != 0u) {
            const Ptr<Object_088853F0_1> first = inner->header;  // s7: loaded in the delay slot of the bne
            if (kind == 1u) {
                const u32 index = get_table_entry_by_index(game, sub, 0u);
                const Ptr<Object_08885790_position> table = first->entries + index * 48u + 4u;
                const float result = evaluate_plane_at_point(game, built, table);
                const float lookup_result = result;
                append_value_weight_pair(game, pointer, self, lookup_result);
            } else {
                const Ptr<u16> b = func_08909A28(game, sub);
                const u32 c = get_counted_array_end(game, sub);
                put(game, frame.at(0x24u), self);
                put(game, frame.at(0x28u), chosen);
                put(game, frame.at(0x2Cu), first);
                put(game, frame.at(0x30u), built);
                put(game, frame.at(0x20u), pointer);  // the delay slot of the jal
                collect_weighted_codes(game, frame.at(0x50u), b, c, frame.at(0x20u));
                for (u32 i = 0u; i < 5u; ++i) put(game, frame.at(0x34u + 4u * i), word(game, frame.at(0x50u + 4u * i)));
            }
        }
        sort_by_float_key(game, pointer);
        const u32 flag = func_08AF29C4(game, arg);
        call_entries_by_mode(game, pointer_cast<Object_08AF1068>(pointer), arg, (flag ^ 1u) & 0xFFu);
        return;
    }
    const Ptr<Object_08AF7FF8_1> inner = self->holder;
    const u32 kind = func_089099A0(game, sub);
    if (kind == 0u) return;
    if (func_089099A0(game, sub) == 1u) {
        const Ptr<Object_088853F0_1> first = inner->header;
        const u32 index = get_table_entry_by_index(game, sub, 0u);
        run_one_or_all_track_entries(game, first, index, inner, chosen);
        return;
    }
    const Ptr<u16> b = func_08909A28(game, sub);
    const u32 c = get_counted_array_end(game, sub);
    put(game, frame.at(4u), chosen);
    put(game, frame.at(0u), inner);
    set_current_track(game, inner->header, inner);
    run_track_entries(game, frame.at(8u), b, c, frame.at(0u));
    reset_pending_object(game, word(game, word(game, frame.at(8u))));
    reset_pending_object(game, word(game, word(game, frame.at(0u))));
}

// 0x08BD44C4 (a0 = record, a1 = context): after the lock 0x08909B30(record + 0xC), the kind word +0x20 picks the path: 3 ->
// 0x08AF2978(context, record, float +0x28); other than 2 -> 0x08AF213C(record, context, 0); 2 -> 0x08BD2E04 and 0x08BD2DDC(context, signed byte +0x24)
// then 0x089099A0(record + 0xC) says how to continue: zero ends; 1 -> 0x08906304(first, table +0x30 of **(record + 4) + 48 * 0x089099FC() + 4)
// gives the float for 0x08AF2978(context, record); other -> 0x08909A28/0x08909A38 and 0x08BD32F8 build a 20-byte result at sp+0x40
// (arguments context, record, ..., at sp+0x10) that is copied to sp+0x24.
GT_FUNCTION(0x08BD44C4u, Class_08CC54E0_append_listed_entry_values, Word, (Game &game, Ptr<Object_08BD343C> record, Ptr<Object_08909B30_1> context)) {
    GT_FRAME(0x80u);
    const Ptr<Object_089099A0> lock = address_of(record->list);
    convert_and_forward_field(game, lock, context);
    const u32 kind = record->kind;
    if (kind == 3u) {
        return append_weighted_value(game, context, record, record->weight);
    }
    if (kind != 2u) {
        return append_dot_weighted_value(game, pointer_cast<Object_08AF213C>(record), context);
    }
    const Ptr<Vector4> value_six = get_held_object_direction(game, frame.at(0u), context, 0u);
    const Ptr<Object_08AF7FF8_1> inner = record->holder;
    const u32 saved_result = func_08BD2DDC(game, context, static_cast<u32>(s8_at(game, record + 0x24u)));
    const u32 answer = func_089099A0(game, lock);
    if (answer == 0u) return answer;
    const Ptr<Object_088853F0_1> fifth = inner->header;
    if (answer == 1u) {
        const u32 index = get_table_entry_by_index(game, lock, 0u);
        const Ptr<Object_08885790_position> table = fifth->entries + index * 48u + 4u;
        const float scale = evaluate_plane_at_point(game, value_six, table);
        return append_weighted_value(game, context, record, scale);
    }
    const Ptr<u16> answer_2 = func_08909A28(game, lock);
    const u32 second = get_counted_array_end(game, lock);
    put(game, frame.at(0x10u), context);
    put(game, frame.at(0x14u), record);
    put(game, frame.at(0x18u), saved_result);
    put(game, frame.at(0x1Cu), fifth);
    put(game, frame.at(0x20u), value_six);
    append_weighted_entries(game, frame.at(0x40u), answer_2, second, frame.at(0x10u));
    put(game, frame.at(0x24u), word(game, frame.at(0x40u)));
    put(game, frame.at(0x28u), word(game, frame.at(0x44u)));
    put(game, frame.at(0x2Cu), word(game, frame.at(0x48u)));
    put(game, frame.at(0x30u), word(game, frame.at(0x4Cu)));
    put(game, frame.at(0x34u), word(game, frame.at(0x50u)));
    return word(game, frame.at(0x50u));
}

// Class_08CC54A8_apply_selected_track_entries(self, target): applies the entry self+0xC (negative = every entry) of self+4's table to target. Mode
// self+0x10 other than 1 hands it to run_all_track_entries / run_one_or_all_track_entries with the code func_08BD2DC4(target, (s8)self+0x14).
// Mode 1 works on target's block func_08AF296C(target): for each selected 0x30-byte entry of the table that
// is_entry_allowed_for_kind(table, code, index) accepts, the weight evaluate_plane_at_point(get_object_direction(..., target, 0), entry+4) goes to
// append_value_weight_pair(block, create_word_holder(self, &index) or self); then sort_by_float_key(block) and
// call_entries_by_mode(block, target, !func_08AF29C4(target)).
GT_FUNCTION(0x08BD4724u, Class_08CC54A8_apply_selected_track_entries, Void, (Game &game, Ptr<Object_08BD2DF4> self, Ptr<Object_08AF1068_1> target)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08BD2EB4_1, local_0, 0u);
    const u32 code = func_08BD2DC4(game, target, static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, self + 0x14u)))));
    if (self->kind != 1u) {
        const u32 index = self->fC;
        const Ptr<Object_08AF7FF8_1> holder = self->holder;
        if (signed_of(index) < 0) {
            run_all_track_entries(game, holder->header, holder, code);
        } else {
            run_one_or_all_track_entries(game, holder->header, index, holder, code);
        }
        return;
    }
    const Ptr<Object_08AF10C4> block = func_08AF296C(game, target);
    erase_8byte_element_range(game, pointer_cast<Object_08BD3210>(block), pointer_cast<Object_08BD319C>(block->begin), pointer_cast<Object_08BD3210_2>(block->end));
    put(game, frame.at(0x20u), get_object_direction(game, frame.at(4u), target, 0u));
    const Ptr<Object_088853F0_1> table = self->holder->header;
    const u32 only = self->fC;
    if (signed_of(only) < 0) {
        u32 entry = table->entries;
        const Ptr<Object_08BD4724_end> end = entry + table->entry_count * 0x30u;
        for (u32 index = 0u; entry != end; entry += 0x30u, ++index) {
            if (is_entry_allowed_for_kind(game, table, code, index) == 0u) continue;
            local_0.index = index;
            const Ptr<Object_08BD2F48> slot = create_word_holder(game, self, &local_0);
            const float answer = evaluate_plane_at_point(game, word(game, frame.at(0x20u)), entry + 4u);
            const float weight = answer;
            append_value_weight_pair(game, block, slot, weight);
        }
    } else if (is_entry_allowed_for_kind(game, table, code, only) != 0u) {
        const float answer_2 = evaluate_plane_at_point(game, word(game, frame.at(0x20u)), table->entries + only * 0x30u + 4u);
        append_value_weight_pair(game, block, self, answer_2);
    }
    sort_by_float_key(game, block);
    const u32 still = func_08AF29C4(game, target);
    call_entries_by_mode(game, pointer_cast<Object_08AF1068>(block), target, (still ^ 1u) & 0xFFu);
}

// 0x08BD48FC switches on the word at +0x10: 3 hands the float at +0x18 with (a1, this) to 0x08AF2978 and returns; anything
// but 2 goes to 0x08AF213C(this). For 2 it reads the table held at word(this + 4) (word +0x30 entries, u16 +0x10 of
// 0x30-byte records), asks 0x089063A8 whether the key matches one record (the signed byte at +0x14 when the word at +0x0C is
// negative, or its value as an index) and then formats that record's float at +4 through 0x08906304 into 0x08AF2978(a1,
// record). The split when the word at +0x0C is negative is "every record" (0x08BD2EB4 supplies the index each time) against
// one record. v0 = the last call's answer (the table span when the loop is empty).
GT_FUNCTION(0x08BD48FCu, Class_08CC54A8_append_selected_entry_values, Word, (Game &game, Ptr<Object_08BD2DF4> self, Ptr<Object_08909B30_1> argument_value)) {
    u32 result = 0u;
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08BD2EB4_1, local_0, 0u);
    const u32 kind = self->kind;
    if (kind == 3u) {
        return append_weighted_value(game, argument_value, self, self->weight);
    }
    if (kind != 2u) {
        return append_dot_weighted_value(game, pointer_cast<Object_08AF213C>(self), argument_value);
    }
    const Ptr<Vector4> formatter = get_held_object_direction(game, frame.at(4u), argument_value, 0u);
    const u32 key_byte = static_cast<u32>(s8_at(game, self + 0x14u));
    const Ptr<Object_08AF7FF8_1> holder = self->holder;
    const u32 key = func_08BD2DDC(game, argument_value, key_byte);
    const u32 index = self->fC;
    const Ptr<Object_088853F0_1> object = holder->header;
    if (static_cast<s32>(index) >= 0) {
        if ((result = is_entry_allowed_for_kind(game, object, key, index)) == 0u) return result;
        const Ptr<Object_08BD4724_end> record = object->entries + index * 48u;
        const float formatted = evaluate_plane_at_point(game, formatter, address_of(record->position));
        return append_weighted_value(game, argument_value, self, formatted);
    }
    const Ptr<Object_08BA61DC_block> entries = object->entries;
    const u32 span = static_cast<u32>(object->entry_count) * 48u;
    u32 record = entries;
    const u32 end = entries + span;
    u32 entry_index = 0u;
    if (record == end) return span;
    do {
        if ((result = is_entry_allowed_for_kind(game, object, key, entry_index)) != 0u) {
            local_0.index = entry_index;
            const Ptr<Object_08BD2F48> value = create_word_holder(game, self, &local_0);
            const float formatted = evaluate_plane_at_point(game, formatter, record + 4u);
            result = append_weighted_value(game, argument_value, value, formatted);
        }
        record += 0x30u;
        ++entry_index;
    } while (record != end);
    return result;
}

// Releases the holder at self+0x10, then stores the base vtable 0x08CBF488 at self and returns it.
GT_FUNCTION(0x08BD5108u, Class_08CC5570_destroy, Word, (Game &game, Ptr<Object_08BD3608> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08BD5108_holder> holder = self->holder;
    self->f0 = methods_08CC5570;
    RecursiveLock_acquire(game, address_of(holder->recursive_lock));
    if (holder->recursive_lock.node.f0 == 0u) {
        RecursiveLock_release(game, address_of(holder->recursive_lock));
        const u32 held = holder->recursive_lock.node.f8.interrupt_state;
        if (held != 0u) {
            call_virtual(game, held, 0u, {held, holder->recursive_lock.node.f8.count});
            holder->recursive_lock.node.f8.interrupt_state = 0u;
            holder->recursive_lock.node.f8.count = 0u;
        }
        func_08B28BE0(game);
        operator_delete(game, holder);
    } else {
        u32 first = 0u;
        u32 second = 0u;
        holder->recursive_lock.node.f0 -= 1u;
        if (holder->recursive_lock.node.f0 == 0u) {
            const u32 held = holder->recursive_lock.node.f8.count;
            if (held != 0u) {
                second = holder->recursive_lock.node.f8.interrupt_state;
                first = held;
                holder->recursive_lock.node.f8.count = 0u;
                holder->recursive_lock.node.f8.interrupt_state = 0u;
            }
            if (u8_at(game, holder + 0x30u) != 0u) pulse_first_waiter(game, address_of(holder->recursive_lock));
        }
        RecursiveLock_release(game, address_of(holder->recursive_lock));
        if (first != 0u) call_virtual(game, first, 8u, {first});
        if (second != 0u) call_virtual(game, second, 0u, {second, first});
    }
    self->f0 = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BD5374u, func_08BD5374, Word, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BD5384u, func_08BD5384, Void, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BD5AF4u, func_08BD5AF4, Void, (Game &game, u32 relocation_offset, Ptr<Object_08BD5AF4_1> object)) {
    const u32 current = object->f0;
    const u32 sum = current + relocation_offset;
    if (current != 0u) object->f0 = sum;
}

GT_FUNCTION(0x08BD5B0Cu, func_08BD5B0C, Void, (Game &game, u32 owner, Ptr<Object_08BD5B0C_1> object)) {
    const u32 current = object->f0;
    const u32 sum = current + owner;
    if (current != 0u) object->f0 = sum;
}

GT_FUNCTION(0x08BD5B24u, func_08BD5B24, Void, (Game &game, u32 relocation_offset, Ptr<Object_08BD5B24_1> table)) {
    const Ptr<Object_08908F00> current = table->entries;
    const Ptr<Object_08908F00> sum = current + relocation_offset;
    if (current != 0u) table->entries = sum;
}

GT_FUNCTION(0x08BD5B3Cu, func_08BD5B3C, Void, (Game &game, u32 relocation_offset, Ptr<Object_08BD5B3C_1> object)) {
    const Ptr<Object_08BD5B54_1> current = object->array;
    const Ptr<Object_08BD5B54_1> sum = current + relocation_offset;
    if (current != 0u) object->array = sum;
}

GT_FUNCTION(0x08BD5B54u, func_08BD5B54, Void, (Game &game, u32 relocation_offset, Ptr<Object_08BD5B54_1> object)) {
    const u32 current = object->f0;
    const u32 sum = current + relocation_offset;
    if (current != 0u) object->f0 = sum;
}

GT_FUNCTION(0x08BD5BECu, func_08BD5BEC, Void, (Game &game, u32 owner, Ptr<Object_08BD5BEC_1> table_ref)) {
    const Ptr<Object_08908EF0> current = table_ref->first_entry;
    const Ptr<Object_08908EF0> sum = current + owner;
    if (current != 0u) table_ref->first_entry = sum;
}

GT_FUNCTION(0x08BD5D0Cu, bind_callbacks, Word, (Game &game, Ptr<Object_08BD0B30> self)) {
    const Ptr<Object_08BD5E84_result> target = self->target;
    self->callback = 0x08BD696Cu;
    self->self = self;
    target->f78 = self;
    target->f74 = 0x08BD6860u;
    target->f6C = 0u;
    target->f70 = 0u;
    return 0x08BD6860u;
}

GT_FUNCTION(0x08BD5D3Cu, func_08BD5D3C, Word, (Game &)) {
    return 0x08BD787Cu;
}

GT_FUNCTION(0x08BD5D48u, func_08BD5D48, Word, (Game &)) {
    return 0x08BD74BCu;
}

GT_FUNCTION(0x08BD5E00u, bind_target_callbacks_2, Word, (Game &game, Ptr<Object_08BD5E00> self, u32 enable_word)) {
    const u32 enable = enable_word & 0xFFu;
    const Ptr<Object_08BD5E00_result> target = self->f8;
    if (enable != 0u) {
        target->f6C = 0x08BD7070u;
        target->f74 = 0x08BD6E64u;
        target->callback_context = self;
        target->second_context = self;
        return target;
    }
    target->second_context = self;
    target->f74 = 0x08BD6E64u;
    target->f6C = 0u;
    target->callback_context = 0u;
    return 0x08BD6E64u;
}

GT_FUNCTION(0x08BD5E54u, bind_callbacks_2, Word, (Game &game, Ptr<Object_08BD5E54> self)) {
    const Ptr<Object_08BD5E54_target> target = self->target;
    self->callback = 0x08BD6F70u;
    self->f14 = self;
    target->callback_context = self;
    target->f74 = 0x08BD6E64u;
    target->f6C = 0u;
    target->f70 = 0u;
    return 0x08BD6E64u;
}

GT_FUNCTION(0x08BD5E84u, bind_target_callbacks_3, Word, (Game &game, Ptr<Object_08BD0B30> self, u32 enable_word)) {
    const u32 enable = enable_word & 0xFFu;
    const Ptr<Object_08BD5E84_result> target = self->target;
    if (enable != 0u) {
        target->f6C = 0x08BD6A6Cu;
        target->f74 = 0x08BD6860u;
        target->f70 = self;
        target->f78 = self;
        return target;
    }
    target->f78 = self;
    target->f74 = 0x08BD6860u;
    target->f6C = 0u;
    target->f70 = 0u;
    return 0x08BD6860u;
}

GT_FUNCTION(0x08BD5ED8u, Class_08CC5648_call_child_virtual, Word, (Game &game, Ptr<Object_08BD5ED8> self)) {
    const Ptr<Object_08BD668C_2> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BD5ED8_table> table = child->method_table;
        const u32 method = table->f4;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BD5EFCu, Class_08CC55C8_call_child_virtual, Word, (Game &game, Ptr<Object_08BD5EFC> self)) {
    const Ptr<Object_08BD0B30> child = self->fC;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BD5EFC_table> table = child->method_table;
        const u32 method = table->method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BD7468u, lock_request_shared_pointer, Void, (Game &game, Ptr<Object_08BD7468> out, Ptr<Object_088AFBA4> source)) {
    const Ptr<Object_08BAF680_control> control = source->control;
    out->control = control;
    if (control != 0u) {
        for (;;) {
            const u32 uses = control->use_count;
            if (uses == 0u) break;
            if (control->use_count == uses) {
                control->use_count = uses + 1u;
                break;
            }
        }
    }
    const u32 object = source->weak_object;
    out->f0 = object;
}

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BD7828u, lock_state_machine_shared_pointer, Void, (Game &game, Ptr<Object_08BD7828> out, Ptr<Object_088AFBA4> source)) {
    const Ptr<Object_08BAF680_control> control = source->control;
    out->control = control;
    if (control != 0u) {
        for (;;) {
            const u32 uses = control->use_count;
            if (uses == 0u) break;
            if (control->use_count == uses) {
                control->use_count = uses + 1u;
                break;
            }
        }
    }
    const u32 object = source->weak_object;
    out->f0 = object;
}

} // namespace gt::game
