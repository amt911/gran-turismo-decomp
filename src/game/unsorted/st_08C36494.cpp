// Structured rewrites of functions from 08C36494 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds the 0x24-byte object with the given vtable from two word pairs (arguments 2 and 3), wraps it in a holder and hands
// that to 0x08A7C5C8 for the owner (argument 0). Argument 1 goes to the temporary's constructor 0x08A69B3C.
static void make_paired_205(Game &game, u32 owner, u32 text, u32 pair, u32 other, u32 vtable) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, pointer_slot, 0u);
    GT_LOCAL(Object_08A7C5C8_1, holder, 4u);
    GT_LOCAL(Object_08A69B3C, temporary, 8u);
    const u32 first = word(game, pair);
    const u32 second = word(game, pair + 4u);
    const u32 other_first = word(game, other);
    const u32 other_second = word(game, other + 4u);
    Symbol_from_text(game, &temporary, text);
    const u32 object = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, object, address_of(temporary));
    put(game, object, vtable);
    put(game, object + 0x18u, second);
    put(game, object + 0x14u, first);
    put(game, object + 0x20u, other_second);
    put(game, object + 0x1Cu, other_first);
    Symbol_release(game, &temporary.symbol);
    pointer_slot = object;
    func_08A5D414(game, &holder.value_holder, address_of(pointer_slot));
    call_method_with_resolved_value(game, owner, &holder);
    gt_core_holder_destroy(game, &holder.value_holder);
}

// Builds a 0x2C-byte object (vtable 0x08CD5690) from a text and three word pairs, wraps it in a holder and hands that to
// 0x08A7C5C8 for the owner. Arguments: owner, text, then pointers to the three pairs.
GT_FUNCTION(0x08C36CE8u, set_three_pair_object, Void, (Game &game, u32 owner, u32 text, Ptr<Object_08C36CE8_2> pair, Ptr<Object_08C36CE8_3> second_pair, Ptr<Object_08C36CE8_4> third_pair)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, pointer_slot, 0u);
    GT_LOCAL(Object_08A7C5C8_1, holder, 4u);
    const u32 temporary = frame.at(8u);
    const u32 owner_slot = frame.at(0x10u);
    put(game, owner_slot, owner);
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    const u32 third = second_pair->f0;
    const u32 fifth = third_pair->f0;
    const u32 fourth = second_pair->f4;
    const u32 sixth = third_pair->sixth;
    Symbol_from_text(game, temporary, text);
    const Ptr<Object_08C36BAC> object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, address_of(object->method_table), temporary);
    object->method_table = methods_08CD5690;
    object->adjust = second;
    object->function = first;
    object->next_adjust = fourth;
    object->offset = third;
    object->f28 = sixth;
    object->f24 = fifth;
    Symbol_release(game, temporary);
    pointer_slot = object;
    func_08A5D414(game, &holder.value_holder, address_of(pointer_slot));
    call_method_with_resolved_value(game, word(game, owner_slot), &holder);
    gt_core_holder_destroy(game, &holder.value_holder);
}

// Two bound member calls in a row: argument 1 describes them (+0x14/+0x18 and +0x1C/+0x20: function or vtable offset,
// this-adjustment * 2 | virtual), argument 2 is the first one's object. The second runs on the first's result with
// argument 0 as its output, which is also returned.
GT_FUNCTION(0x08C37540u, Class_08CD5648_call_chained_member_functions, Word, (Game &game, u32 output, Ptr<Object_08C37540_1> binding, u32 base)) {
    GT_FRAME(0x10u);
    const s32 first_adjust = binding->f18;
    const Ptr<Object_08C37540_first_self> first_self = base + static_cast<u32>(first_adjust >> 1);
    const u32 first_field = binding->f14;
    u32 first_function = first_field;
    if ((first_adjust & 1) != 0) first_function = word(game, first_self->method_table + first_field);
    const u32 middle = call_pointer(game, first_function, {first_self, first_field, base}).v0;
    const s32 second_adjust = binding->f20;
    const Ptr<Object_08C37540_second_self> second_self = middle + static_cast<u32>(second_adjust >> 1);
    u32 second_function;
    if ((second_adjust & 1) != 0) {
        const u32 slot = binding->slot;
        second_function = word(game, second_self->method_table + slot);
    } else {
        second_function = binding->slot;
    }
    call_pointer(game, second_function, {output, second_self});
    return output;
}

// Writes a 32-bit value (argument 1) as four bytes through the object's virtual +0x108(buffer, 4); the word at object+0x1C
// selects the reversed (high byte first) order.
GT_FUNCTION(0x08C37B5Cu, write_int32, Word, (Game &game, Ptr<Object_08AB5518> object, s32 value)) {
    const u32 reversed = object->is_reversed;
    GT_FRAME(0x20u);
    const u32 buffer = frame.at(0u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 byte_index = reversed != 0u ? 3u - i : i;
        put8(game, buffer + i, static_cast<u32>(value >> (byte_index * 8u)));
    }
    return call_virtual(game, object, 0x108u, {object, buffer, 4u, reversed, 4u, 3u}).v0;
}

// Like 0x08C37540 with a temporary as the output: 0x08A76ABC builds it from argument 4, two bound member calls of the
// binding (argument 0) run on the object *argument 2 and fill it, then it is destroyed.
GT_FUNCTION(0x08C37F8Cu, Class_08CD5AD0_call_member_chain_with_temporary, Word, (Game &game, Ptr<Object_08C37F8C> binding, u32, Ptr<Object_08C37F8C_2> base_pointer, u32, Ptr<u32> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    Holder_copy_3(game, address_of(temporary), source);
    const u32 first_adjust = binding->f18;
    const u32 base = base_pointer->base;
    const u32 first_field = binding->f14;
    const Ptr<Object_08C37F8C_first_self> first_self = base + static_cast<u32>(signed_of(first_adjust) >> 1);
    u32 first_function = first_field;
    // v0 at the first call is not the target: the slot of a virtual member function, else what 0x08A76ABC left.
    if ((first_adjust & 1u) != 0u) {
        const Ptr<Object_08C37F8C_slot> slot = first_self->f0 + first_field;
        first_function = slot->f0;
        low_word_before(game, slot);
    }
    const u32 middle = call_address(game, first_function, {first_self, first_adjust, first_field, first_function}).v0;
    const s32 second_adjust = binding->second_adjust;
    const Ptr<Object_08C37F8C_second_self> second_self = middle + static_cast<u32>(second_adjust >> 1);
    u32 second_function;
    if ((second_adjust & 1) != 0) {
        const u32 slot = binding->f1C;
        second_function = word(game, second_self->method_table + slot);
    } else {
        second_function = binding->f1C;
    }
    call_pointer(game, second_function, {second_self, address_of(temporary)});
    return gt_core_holder_destroy(game, &temporary);
}

// Builds the paired object with vtable 0x08CD5968 (see make_paired_205): owner, text, two word pairs.
GT_FUNCTION(0x08C39000u, add_paired_method_object, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB3FA4, u32 pair, u32 other)) {
    make_paired_205(game, owner, text_08CB3FA4, pair, other, methods_08CD5968);
}

// Builds the paired object with vtable 0x08CD5C80 (see make_paired_205): owner, text, two word pairs.
GT_FUNCTION(0x08C3B134u, make_paired_object_4, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB4108, u32 pair, u32 other)) {
    make_paired_205(game, owner, text_08CB4108, pair, other, methods_08CD5C80);
}

// Destroys the holders (4 bytes each) in [first, last).
GT_FUNCTION(0x08C3BACCu, destroy_four_byte_holder_range, Void, (Game &game, Ptr<u32> first, u32 last, u32)) {
    GT_FRAME(0x10u);
    for (u32 cursor = first; cursor != last; cursor += 4u) {
        gt_core_holder_destroy(game, cursor);
    }
}

// Inserts a copy of *value (argument 2) at position (argument 1) in the vector of holders (argument 0: begin, end,
// capacity end), shifting in place when there is room and reallocating to twice the size otherwise.
GT_FUNCTION(0x08C3BBB8u, insert_holder_at, Void, (Game &game, Ptr<Object_08B8A03C> vector, Ptr<Object_08B859C4_1> position, Ptr<u32> value)) {
    GT_FRAME(0x30u);
    Ptr<Object_08B859C4_1> end = vector->end;
    if (end != vector->capacity) {
        if (end != 0u) {
            func_08AB6F6C(game, end, end - 4u);
            end = vector->end;
        }
        vector->end = end + 4u;
        GT_LOCAL(u32, copy, 4u);
        func_08AB6F6C(game, address_of(copy), value);
        const Ptr<Object_08B859C4_1> new_end = vector->end;
        u32 source = new_end - 8u;
        const s32 count = signed_of(source - position) >> 2;
        u32 target = new_end - 8u;
        for (s32 i = 0; i < count; ++i) {
            source -= 4u;
            if (target != source) gt_core_holder_reset(game, target, *Ptr<u32>{source});
            target -= 4u;
        }
        const u32 copied = copy;
        if (position != address_of(copy)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(position), copied);
        gt_core_holder_destroy(game, &copy);
        return;
    }
    u32 size = static_cast<u32>(signed_of(end - vector->begin) >> 2);
    if (size == 0x3FFFFFFFu) {
        size = static_cast<u32>(throw_length_error(game, text_08CB425C));
    }
    u32 bytes = 4u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled * 4u;
    }
    const Ptr<u32> storage = allocate_memory(game, bytes, 4u);
    const Ptr<Object_08C3BBB8_middle> middle = copy_u32_range_for_holder_vector(game, vector->begin, position, storage);
    if (middle != 0u) func_08AB6F6C(game, middle, value);
    const Ptr<Object_08B859C4_1> moved_end = copy_u32_range_for_holder_vector(game, position, vector->end, address_of(middle->f4));
    destroy_holders_via_helper(game, vector->begin, vector->end, frame.at(0u));
    const Ptr<u32> old_begin = vector->begin;
    if (old_begin != 0u) free_memory(game, old_begin);
    const u32 capacity_end = storage + bytes;
    vector->capacity = capacity_end;
    vector->end = moved_end;
    vector->begin = storage;
}

// Destructor of the object at argument 0: destroys and frees the vector at +0x14, then the base part (vtable 0x08CD5E30,
// holder at +0xC, 0x08A5BB5C).
GT_FUNCTION(0x08C3BF2Cu, Class_08CD5E80_destroy, Word, (Game &game, Ptr<Object_08AB70A4> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C3BDF8_list> vector = object + 0x14u;
    object->method_table = methods_08CD5E80;
    destroy_holders_3(game, vector->begin, vector->end, frame.at(0u));
    const Ptr<u32> begin = vector->begin;
    if (begin != 0u) free_memory(game, begin);
    object->method_table = methods_08CD5E30;
    gt_core_holder_destroy(game, address_of(object->member_holder));
    return func_08A5BB5C(game, address_of(object->method_table));
}

// Sift-down of a heap of (word, float key) pairs: base, hole index, length, pointer to the pair to place. The larger child
// moves up into the hole until the bottom, then 0x08C3E628 pushes the pair up from there.
GT_FUNCTION(0x08C3E6F0u, sift_down_heap_float_key, Void, (Game &game, Ptr<Object_08C3E628> base, u32 top, s32 length, Ptr<Object_08C3E6F0_3> pair)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C3E628_3, value, 0u);
    const float key = pair->key;
    const u32 payload = pair->payload;
    u32 child = top * 2u + 2u;
    value.key = key;
    value.payload = payload;
    u32 hole = top;
    Ptr<Object_08C3E628> last_address = top * 2u;  // what v0 holds when 0x08C3E628 starts
    while (signed_of(child) < length) {
        const u32 left = child - 1u;
        const float left_key = base[left].key;
        const float right_key = base[child].key;
        const u32 larger = right_key < left_key ? left : child;
        const u32 high = bits(base[larger].key);
        const u32 low = base[larger].f0;
        last_address = base + hole * 8u;
        bits(last_address->key) = high;
        last_address->f0 = low;
        hole = larger;
        child = larger * 2u + 2u;
    }
    if (length == signed_of(child)) {
        const u32 only = child - 1u;
        last_address = base + only * 8u;
        const u32 high = bits(last_address->key);
        const u32 low = last_address->f0;
        bits(base[hole].key) = high;
        base[hole].f0 = low;
        hole = only;
    }
    push_heap_float_key(game, base, hole, top, &value);
}

} // namespace gt::game
