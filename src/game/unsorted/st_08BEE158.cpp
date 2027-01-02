// Structured rewrites of functions from 08BEE158 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCE.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08BF.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BEE158 {

using namespace gt::game::structured;

namespace {

// Calls the member function {pointer at object+offset, this-adjust at object+offset+4} on base + adjust, with base as the second argument.
static u32 call_member_with_base_150(Game &game, u32 object, u32 base) {
    const u32 delta = word(game, object + 0x18u);
    const u32 pointer = word(game, object + 0x14u);
    const u32 self = base + static_cast<u32>(signed_of(delta) >> 1);
    u32 target = pointer;
    if ((delta & 1u) != 0u) {
        const u32 entry = word(game, self) + pointer;  // virtual: the pointer is a vtable offset
        target = word(game, entry);
        low_word_before(game, entry);
    } else {
        low_word_before(game, 0u);
    }
    return call_address(game, target, {self, base, pointer, target}).v0;
}

// Copies one 0x24-byte element (nine floats), word by word in ascending order.
static void copy_element_150(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x24u; offset += 4u) put(game, to + offset, word(game, from + offset));
}

} // namespace

} // namespace st_08BEE158
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BEE158;

// Two chained member calls: the first pair (+0x14) on base, the second (+0x1C) on what the first returned.
static u32 call_member_chain_150(Game &game, u32 object, u32 base) {
    GT_FRAME(0x10u);
    const u32 first = call_member_with_base_150(game, object, base);
    const u32 delta = word(game, object + 0x20u);
    const u32 self = first + static_cast<u32>(signed_of(delta) >> 1);
    u32 target = word(game, object + 0x1Cu);
    if ((delta & 1u) != 0u) target = word(game, word(game, self) + target);
    return call_pointer(game, target, {self, first}).v0;
}

// Builds a 0x2C-byte object with the given vtable from a text and three word pairs, wraps it and stores it in the holder (a0).
// a1 = text, a2 / a3 / t0 = the pairs.
static u32 construct_holder_150(Game &game, u32 holder, u32 text, u32 first_pair, u32 second_pair, u32 third_pair, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, object_slot, 0u);
    GT_LOCAL(Object_08A7C5C8_1, handle, 4u);
    const u32 name = frame.at(0x8u);
    const u32 holder_slot = frame.at(0x10u);
    put(game, holder_slot, holder);
    const u32 first_low = word(game, first_pair);
    const u32 first_high = word(game, first_pair + 4u);
    const u32 second_low = word(game, second_pair);
    const u32 third_low = word(game, third_pair);
    const u32 second_high = word(game, second_pair + 4u);
    const u32 third_high = word(game, third_pair + 4u);
    Symbol_from_text(game, name, text);
    const u32 object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, object, name);
    put(game, object, vtable);
    put(game, object + 0x18u, first_high);
    put(game, object + 0x14u, first_low);
    put(game, object + 0x20u, second_high);
    put(game, object + 0x1Cu, second_low);
    put(game, object + 0x28u, third_high);
    put(game, object + 0x24u, third_low);
    Symbol_release(game, name);
    object_slot = object;
    func_08A5D414(game, &handle.value_holder, address_of(object_slot));
    call_method_with_resolved_value(game, word(game, holder_slot), &handle);
    return gt_core_holder_destroy(game, &handle.value_holder);
}

// Calls the two bound member functions of a0 in turn: the first on a1, the second on the first one's result.
GT_FUNCTION(0x08BEE158u, Class_08CCE0B0_call_member_chain, Word, (Game &game, Ptr<Object_08BEE158> object, u32 base)) {
    return call_member_chain_150(game, object, base);
}

// Vector erase of 0x24-byte elements: moves [a2, end of vector a0) down to a1, destroys the leftover tail and lowers the end. Returns a1.
GT_FUNCTION(0x08BF0CD0u, erase_elements, Void, (Game &game, Ptr<Object_08BF0CD0> vector, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    // (end - source) / 0x24 by the inverse of 9
    const s32 count = signed_of(static_cast<u32>(signed_of(vector->end - source) >> 2) * 0x38E38E39u);
    u32 to = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i != count; ++i, from += 0x24u, to += 0x24u) copy_element_150(game, to, from);
    }
    func_08BF0C8C(game, to, vector->end);
    vector->end -= ((source - destination) & ~3u);
}

// Fills the 0x24-byte elements of [a0, a1) with copies of the element at a2.
GT_FUNCTION(0x08BF0E34u, fill_elements, Void, (Game &game, u32 element, u32 last, u32 value)) {
    if (element == last) return;
    do {
        copy_element_150(game, element, value);
        element += 0x24u;
    } while (element != last);
}

// Copies the 0x24-byte elements of [value, a1) to a2 (a null destination slot is skipped). Returns the end of the destination.
GT_FUNCTION(0x08BF0F5Cu, copy_elements_2, Void, (Game &game, u32 value, u32 last, u32 destination)) {
    for (u32 element = value; element != last; element += 0x24u, destination += 0x24u) {
        if (destination != 0u) copy_element_150(game, destination, element);
    }
}

// Calls the two bound member functions of a0 in turn: the first on a1, the second on the first one's result.
GT_FUNCTION(0x08BF2B34u, Class_08CCE330_call_member_chain, Word, (Game &game, Ptr<Object_08BEE158> object, u32 base)) {
    return call_member_chain_150(game, object, base);
}

// Calls the two bound member functions of a1: the first on a2, the second on its result with a0 as argument. Returns a0.
GT_FUNCTION(0x08BF2E78u, Class_08CCE2E8_get_chained_member_result, Word, (Game &game, u32 output, Ptr<Object_08BF2E78_1> object, u32 base)) {
    GT_FRAME(0x10u);
    const u32 delta = object->f18;
    const Ptr<Object_08BF2E78_self> self = base + static_cast<u32>(signed_of(delta) >> 1);
    const u32 pointer = object->f14;
    u32 target = pointer;
    if ((delta & 1u) != 0u) target = word(game, self->method_table + pointer);
    const u32 first = call_pointer(game, target, {self, pointer, base}).v0;
    const u32 next_delta = object->next_delta;
    const Ptr<Object_08BF2E78_next_self> next_self = first + static_cast<u32>(signed_of(next_delta) >> 1);
    u32 next_target = object->f1C;
    if ((next_delta & 1u) != 0u) next_target = word(game, next_self->method_table + next_target);
    call_pointer(game, next_target, {output, next_self});
    return output;
}

// Holder constructor (a0) for the object with vtable 0x08CCE4B0; a1 = text, a2 / a3 / t0 = word pairs.
GT_FUNCTION(0x08BF3848u, Class_08CCE4B0_construct, Word, (Game &game, u32 holder, u32 text, u32 first_pair, u32 second_pair, u32 third_pair)) {
    return construct_holder_150(game, holder, text, first_pair, second_pair, third_pair, methods_08CCE4B0);
}

// Calls the two bound member functions of a0 in turn: the first on a1, the second on the first one's result.
GT_FUNCTION(0x08BF428Cu, Class_08CCE698_call_member_chain_2, Word, (Game &game, Ptr<Object_08BEE158> object, u32 base)) {
    return call_member_chain_150(game, object, base);
}

// a0 = object with two bound member functions, a2 = pointer to a word, t0 = a pair of values read by 0x08AA2A30 / 0x08AA2898.
// Calls the first member on *a2, then the second on its result with the first value and the float.
GT_FUNCTION(0x08BF48E4u, Class_08CCE778_invoke_chained_methods, Word, (Game &game, Ptr<Object_08BF48E4> object, u32, Ptr<Object_08BF48E4_2> source, u32, u32 values)) {
    u32 made;
    u32 self;
    u32 target;
    u32 leftover;
    float amount;
    {
        GT_FRAME(0x30u);
        made = get_held_integer(game, values);
        amount = get_held_float(game, values + 4u);
        const u32 delta = object->f18;
        const u32 base = source->base;
        const u32 pointer = object->f14;
        const Ptr<Object_08BF48E4_first_self> first_self = base + static_cast<u32>(signed_of(delta) >> 1);
        u32 first_target = pointer;
        if ((delta & 1u) != 0u) {
            const Ptr<Object_08BF48E4_entry> entry = first_self->method_table + pointer;
            first_target = entry->target;
            low_word_before(game, entry.address);
        }
        const u32 first = call_address(game, first_target, {first_self, delta, pointer, first_target}).v0;
        const u32 next_delta = object->next_delta;
        self = first + static_cast<u32>(signed_of(next_delta) >> 1);
        if ((next_delta & 1u) != 0u) {
            const u32 offset = object->f1C;
            leftover = Ptr<Object_08BF48E4_self>(self)->f0 + offset;
            target = Ptr<Object_08BF48E4_leftover>(leftover)->f0;
        } else {
            target = object->f1C;
            leftover = 0u;
        }
    }
    // The original jumps here with the frame closed; a call is used because the float argument has to go along.
    low_word_before(game, leftover);
    return call_address(game, target, {self, made}, {amount}).v0;
}

// Holder constructor (a0) for the object with vtable 0x08CCE838; a1 = text, a2 / a3 / t0 = word pairs.
GT_FUNCTION(0x08BF5E6Cu, Class_08CCE838_construct, Void, (Game &game, u32 holder, u32 text, u32 first_pair, u32 second_pair, u32 third_pair)) {
    construct_holder_150(game, holder, text, first_pair, second_pair, third_pair, methods_08CCE838);
}

// Holder constructor (a0) for the object with vtable 0x08CCE7F0; a1 = text, a2 / a3 / t0 = word pairs.
GT_FUNCTION(0x08BF5FE8u, Class_08CCE7F0_construct, Void, (Game &game, u32 holder, u32 text, u32 first_pair, u32 second_pair, u32 third_pair)) {
    construct_holder_150(game, holder, text, first_pair, second_pair, third_pair, methods_08CCE7F0);
}

// a0 = invoker with two bound member functions, object = pointer to a word, a2 = value. Calls the first on *object, then tail calls the
// second on that result with what 0x08B8C590 makes of the value.
GT_FUNCTION(0x08BF6664u, Class_08CCE880_set_bound_bool, Word, (Game &game, Ptr<Object_08BF6664> invoker, Ptr<Object_08BF6664_1> object, u32 value)) {
    u32 self;
    u32 target;
    u32 converted;
    {
        GT_FRAME(0x10u);
        const u32 delta = invoker->delta;
        const u32 base = object->base;
        const u32 pointer = invoker->f14;
        const Ptr<Object_08BF6664_first_self> first_self = base + static_cast<u32>(signed_of(delta) >> 1);
        u32 first_target = pointer;
        if ((delta & 1u) != 0u) first_target = word(game, first_self->method_table + pointer);
        const u32 first = call_pointer(game, first_target, {first_self, base, pointer, delta}).v0;
        const u32 next_delta = invoker->next_delta;
        self = first + static_cast<u32>(signed_of(next_delta) >> 1);
        if ((next_delta & 1u) != 0u) {
            const u32 offset = invoker->offset;
            const Ptr<Object_08BF6664_entry> entry = Ptr<Object_08BF6664_self>(self)->f0 + offset;
            target = entry->f0;
        } else {
            target = invoker->offset;
        }
        converted = get_bool_value(game, value);
    }
    low_word_before(game, converted);
    return call_address(game, target, {self, converted}).v0;
}

} // namespace gt::game
