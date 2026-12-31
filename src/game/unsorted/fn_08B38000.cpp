// Functions from 08B38000 on, in address order.
#include "gt/globals/08CB5.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Index of the first 16-byte element (of the array at self+0x14, its end at +0x18) whose byte +9 is non-zero, else -1.
// Index of the first 16-byte entry of the array that starts at the word at self+0x14 (length (word at self+0x18 - start) >> 4) with a
// zero byte at +9; -1 when there is none. Returns through v0 (v1 is the last loop offset, as the asm leaves it).
GT_FUNCTION(0x08B38074u, find_first_unflagged_entry, Word, (Game &game, Ptr<Object_08B37B34> self)) {
    u32 value = 0u;
    const Ptr<Object_08B37E30_begin> begin = pointer_cast<Object_08B37E30_begin>(self->list.begin);
    const u32 end = self->list.end;
    const u32 count = static_cast<u32>(static_cast<s32>((end - begin)) >> 4u);
    u32 index = 0u;
    while (index < count) {
        value = begin[index].f9;
        if (value == 0u) {
            return index;
        }
        ++index;
    }
    value = index << 4;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B3883Cu, construct_or_destroy_static_holder, Word, (Game &game, u32 initialize, u32 priority)) {
    // Static constructor / destructor of the global holder, chosen by the first argument.
    if (initialize == 1) {
        u32 result = 0xFFFFu;
        if (priority == 0xFFFFu) {
            result = methods_08CDA8E8;
            g_empty_label = methods_08CDA8E8;
            g_08D694D8 = 0;
        }
        return result;
    }
    if (initialize != 0) return 1;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const Ptr<Object_08B3883C_shared> shared = g_08D694D8;
    g_empty_label = methods_08CDA8F8;
    if (shared == 0) return methods_08CDA8F8;
    const u32 references = shared->f4 - 1;
    shared->f4 = references;
    if (references != 0) return references;
    const Ptr<Object_08B3883C_table> table = shared->table;
    low_word_before(game, table);
    return call_address(game, table->destroy_method, {shared}).v0;
}

// 0x08B388FC (a0 = a pointer to a string block): steps the end pointer at +8 down over continuation bytes (a negative signed
// byte with its top two bits at 0, i.e. 0x80-0xBF) until it reaches the start at +4 or a non-continuation byte. v0 = that byte
// sign-extended, or the start when the loop ran out.
GT_FUNCTION(0x08B388FCu, step_back_utf8_char, Void, (Game &game, Ptr<Object_08B388FC> self)) {
    const Ptr<Object_08B39804_2> limit = self->limit;
    for (;;) {
        const Ptr<Object_08B39804_2> current = pointer_cast<Object_08B39804_2>(self->current.cursor);
        if (current == limit) {
            break;
        }
        const Ptr<Object_08B39804_2> previous = current - 1u;
        self->current.cursor = address_of(previous->current);
        const u32 byte = previous->current;
        const u32 sign_extended = static_cast<u32>(static_cast<s32>(static_cast<s8>(byte)));
        if (static_cast<s32>(sign_extended) >= 0 || (byte & 0xC0u) != 0u) break;
    }
}

GT_FUNCTION(0x08B38A14u, read_next_non_space_char, Word, (Game &game, Ptr<Object_08B388FC> reader)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08B388FC> self = reader;
        for (;;) {
            const u32 c = get_next_escaped_char(game, self); result = c;
            if (c != 0xCu && c != 0x20u && c != 0xAu && c != 0xDu && c != 9u && c != 0xBu) break;
        }
    }
    return result;
}

// func_08B38C78 with other constants:
GT_FUNCTION(0x08B38C00u, func_08B38C00, Word, (Game &game, Ptr<Object_08B38C00> self, u32 half, Ptr<Object_08B38C00_2> object, Ptr<Object_08B38C00_3> other_object)) {
    const Ptr<Object_08B38C00_first> first = object->f4;
    const Ptr<Object_08B38C00_second> second = other_object->f4;
    self->method_table = pointer_cast<Object_08B38C00_0>(methods_08CDA928);
    self->f8 = static_cast<u16>(half);
    self->reference_count = 0u;
    self->buffer = 0u;
    self->fC = methods_08CDA8E8;
    self->f14.method_table = methods_08CDA8F8;
    self->f14.owner = pointer_cast<Object_08B38C00>(first);
    u32 result = methods_08CDA8E8;
    if (first != 0u) {
        const u32 count = first->count + 1u;
        first->count = count;
        result = count;
    }
    self->f1C.method_table = methods_08CDA8F8;
    self->f14.method_table = methods_08CDA908;
    self->f1C.owner = pointer_cast<Object_08B38C00>(second);
    if (second != 0u) {
        const u32 count = second->count + 1u;
        second->count = count;
        result = count;
    }
    self->f1C.method_table = methods_08CDA908;
    return result;
}

// 0x08B38C78 (a0 = the record, a1 = a halfword, object / other_object = two shared records): vtables 0x08CDA928, 0x08CDA8E8 and
// 0x08CDA8F8, the halfword at +8, zeros at +4 and +0x10, the shared records at +0x18 / +0x20 with one more reference
// on each (their word +4) and the vtable 0x08CDA908 at +0x14 / +0x1C.
GT_FUNCTION(0x08B38C78u, func_08B38C78, Void, (Game &game, Ptr<Object_08B38C00> self, u32 half, Ptr<Object_08B38C78_2> object, Ptr<Object_08B38C78_3> other_object)) {
    const Ptr<Object_08B38C00_first> first = object->f4;
    const Ptr<Object_08B38C00_second> second = other_object->f4;
    self->method_table = pointer_cast<Object_08B38C00_0>(methods_08CDA928);
    self->f8 = static_cast<u16>(half);
    self->reference_count = 0u;
    self->buffer = 0u;
    self->fC = methods_08CDA8E8;
    self->f14.method_table = methods_08CDA8F8;
    self->f14.owner = pointer_cast<Object_08B38C00>(first);
    if (first != 0u) {
        const u32 count = first->count + 1u;
        first->count = count;
    }
    self->f1C.method_table = methods_08CDA8F8;
    self->f14.method_table = methods_08CDA908;
    self->f1C.owner = pointer_cast<Object_08B38C00>(second);
    if (second != 0u) {
        const u32 count = second->count + 1u;
        second->count = count;
    }
    self->f1C.method_table = methods_08CDA908;
}

// 0x08B38CF0 (a0 = this): destructor. The two members at +0x1C and +0x14 go through 0x08C50CCC; the shared object at +0x10 loses
// a reference (word +4) and, at zero, its virtual at +4 of the vtable runs with it. v0 = 0x08CD9428 (the vtable left in this).
GT_FUNCTION(0x08B38CF0u, destroy_shared_reference_object, Word, (Game &game, Ptr<Object_08B38CF0> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CDA928;
    Class_08CDA908_destroy(game, address_of(self->f1C));
    Class_08CDA908_destroy(game, address_of(self->f14));
    const Ptr<Object_08B38CF0_shared> shared = self->shared;
    self->secondary_method_table = methods_08CDA8F8;
    if (shared != 0u) {
        const u32 references = shared->reference_count - 1u;
        shared->reference_count = references;
        if (references == 0u) {
            const Ptr<Object_08B38CF0_vtable> vtable = shared->vtable;
            call_pointer(game, vtable->destroy_method, {shared});
        }
    }
    self->method_table = methods_08CD9428;
    return methods_08CD9428;
}

// func_08B39548 with other constants:
GT_FUNCTION(0x08B394E4u, func_08B394E4, Word, (Game &game, Ptr<Object_08B394E4> record, u32 first_half, u32 second_half, Ptr<Object_08B394E4_3> holder)) {
    const u32 record_methods = methods_08CDA928;
    const u32 initial_member_methods = methods_08CDA8F8;
    const u32 second_member_methods = methods_08CDA8E8;
    const u32 final_member_methods = methods_08CDA908;
    record->f0 = record_methods;
    record->f8 = first_half;
    record->fA = second_half;
    record->f4 = 0u;
    record->f10 = 0u;
    const Ptr<Object_08B394E4_node> node = holder->node;
    record->initial_member_methods = initial_member_methods;
    record->second_member_methods = second_member_methods;
    record->node = node;
    u32 result = initial_member_methods;
    if (node != 0u) {
        result = node->f4 + 1u;
        node->f4 = result;
    }
    record->final_member_methods = final_member_methods;
    record->initial_member_methods = final_member_methods;
    record->f20 = 0u;
    return result;
}

// Initialises `record`: the two halves as 16-bit fields at +8 and +0xA, the three vtable pointers, zeroed links, and the node
// that `holder` has at +4 (the node's count at +4 goes up by one when it is set).
GT_FUNCTION(0x08B39548u, func_08B39548, Void, (Game &game, Ptr<Object_08B39548> record, u32 first_half, u32 second_half, Ptr<Object_08B39548_3> holder)) {
    const u32 record_methods = methods_08CDA928;
    const u32 initial_member_methods = methods_08CDA8F8;
    const u32 second_member_methods = methods_08CDA8E8;
    const u32 final_member_methods = methods_08CDA908;
    record->f0 = record_methods;
    record->first_half = first_half;
    record->second_half = second_half;
    record->f4 = 0u;
    record->f10 = 0u;
    const Ptr<Object_08B39548_node> node = holder->node;
    record->initial_member_methods = initial_member_methods;
    record->fC = second_member_methods;
    record->node = node;
    u32 count = initial_member_methods;
    if (node != 0u) {
        count = node->count + 1u;
        node->count = count;
    }
    record->final_member_methods = final_member_methods;
    record->initial_member_methods = final_member_methods;
    record->f20 = 0u;
}

// Reference-counted pointer assignment: out (G4) becomes a new object (vtable 0x08CDA8F8 / 0x08CDA908 in its first word,
// its count at +4 incremented). The previous referent, if any, is released (count at +4 decremented; at zero its vtable
// slot +4 runs). Returns out.
GT_FUNCTION(0x08B395ACu, concatenate_terms, Void, (Game &game, Ptr<Object_08B395AC> out, Ptr<Object_08B388FC>, Ptr<Object_08B395AC_2> holder, Ptr<Object_08B395AC_3> source)) {
    GT_FRAME(0x30u);

    const auto add_ref = [&game](Ptr<Object_08B395AC_obj_add_ref> obj) { obj->f4 += 1u; };

    constexpr u32 first_vtable = methods_08CDA8F8;
    constexpr u32 second_vtable = methods_08CDA908;
    const Ptr<Object_08B395AC_held> held = holder->held;
    out->first_vtable = first_vtable;
    out->held = held;
    if (held != 0u) add_ref(pointer_cast<Object_08B395AC_obj_add_ref>(held));

    const Ptr<Object_08B395AC_other> other = source->f4;
    out->first_vtable = second_vtable;
    if (other != 0u) {
        const u32 kind = other->kind;
        if (kind != 5u) {
            const Ptr<Object_08B38C00> fresh = static_cast<u32>(operator_new(game, 0x24u));
            func_08B38C78(game, fresh, 1u, pointer_cast<Object_08B38C78_2>(holder), pointer_cast<Object_08B38C78_3>(source));
            put(game, frame.at(0u), first_vtable);
            put(game, frame.at(4u), fresh);
            if (fresh != 0u) add_ref(pointer_cast<Object_08B395AC_obj_add_ref>(fresh));
            put(game, frame.at(0u), second_vtable);

            if (out != frame.at(0u)) {
                const Ptr<Object_08B395AC_held> old = out->held;
                Ptr<Object_08B395AC_held> replacement = word(game, frame.at(4u));
                if (old != 0u) {
                    const u32 references = old->reference_count - 1u;
                    old->reference_count = references;
                    if (references == 0u) {
                        const Ptr<Object_08B395AC_vtable> vtable = old->f0;
                        call_pointer(game, vtable->f4, {old});
                    }
                    replacement = word(game, frame.at(4u));
                }
                out->held = replacement;
                if (replacement != 0u) add_ref(pointer_cast<Object_08B395AC_obj_add_ref>(replacement));
            }
            Class_08CDA908_destroy(game, frame.at(0u));
        }
    }
}

// 0x08B39804: sets the object at a1 to hold a2 (its words +4 and +8) and calls 0x08B39148 on it; the result goes to a slot in the frame,
// which 0x08B396D4 then fills. When that result is 0xD the object at self takes vtable 0x08CDA8F8 and the owner in the frame (+8),
// its count is bumped and the vtable is 0x08CDA908; otherwise 0x08B388D4 reports the text 0x08CB55DC, and self gets vtable
// 0x08CDA908 with a null owner. Both end by releasing the frame's object through 0x08C50CCC. Returns self.
GT_FUNCTION(0x08B39804u, parse_alternation_into_owner, Void, (Game &game, Ptr<Object_08B39804> self, Ptr<Object_08B388FC> object, Ptr<Object_08B39804_2> value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B396D4_2, local_0, 0u);
    object->limit = value;
    object->current.cursor = address_of(value->current);
    const u32 status = dispatch_token(game, object);
    local_0.code = status;
    parse_alternation(game, frame.at(4u), object, &local_0);
    const u32 kind = local_0.code;
    if (kind == 0xDu) {
        const Ptr<Object_08B38C00> owner = word(game, frame.at(8u));
        self->method_table = methods_08CDA8F8;
        self->owner = owner;
        if (owner != 0u) owner->reference_count += 1u;
        self->method_table = methods_08CDA908;
    } else {
        report_pattern_error(game, text_08CB55DC);
        self->method_table = methods_08CDA908;
        self->owner = 0u;
    }
    Class_08CDA908_destroy(game, frame.at(4u));
}

// Calls report_formatted_message with the text at 0x08CB5640 and all the arguments but `third`, then the tail call gets (third, fourth).
GT_FUNCTION(0x08B3A65Cu, report_message_and_forward, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh, u32 eighth)) {
    GT_SHARED_FRAME(0x10u);
    report_formatted_message(game, text_08CB5640, first, second, fourth, fifth, sixth, seventh, eighth);
    frame.close();
    return build_object_2_1_with_hook(game, third, fourth);
}

// 0x08B3A710 (a0 = an object, a1 = a word): builds a 0x80-byte block, asking 0x08B3DFD0 for 1 entry of 0x40 bytes at sp + 0x30 into it, adds
// the object and a1 through 0x08B36358, releases the block with 0x08B3E06C and 0x08B3E028, and returns 0x08B36358's answer.
GT_FUNCTION(0x08B3A710u, format_through_local_block, Word, (Game &game, u32 object, u32 value)) {
    GT_FRAME(0x80u);
    GT_LOCAL(Object_08B3DF88, block, 0u);
    Class_08CDA960_construct_2(game, pointer_cast<Object_08B3DFD0>(&block), 1u, frame.at(0x30u), 0x40u);
    const u32 answer = format_to_sink(game, pointer_cast<Object_08B36358>(&block), object, value);
    Class_08CDA960_release_held_pointer(game, &block);
    Class_08CDA960_destroy(game, &block);
    return answer;
}

} // namespace gt::game
