// Structured rewrites of functions from 08BEE158 on, in address order (each was a register-style body before; same address, same behaviour).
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
static u32 call_member_with_base_150(Runtime &rt, AllegrexContext &ctx, u32 object, u32 base) {
    const u32 delta = word(rt, object + 0x18u);
    const u32 pointer = word(rt, object + 0x14u);
    const u32 self = base + static_cast<u32>(signed_of(delta) >> 1);
    u32 target = pointer;
    if ((delta & 1u) != 0u) {
        const u32 entry = word(rt, self) + pointer;  // virtual: the pointer is a vtable offset
        target = word(rt, entry);
        give(ctx, entry);
    } else {
        give(ctx, 0u);
    }
    return call(rt, ctx, target, {self, base, pointer, target});
}

// Copies one 0x24-byte element (nine floats), word by word in ascending order.
static void copy_element_150(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x24u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

} // namespace st_08BEE158
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BEE158;

// Two chained member calls: the first pair (+0x14) on base, the second (+0x1C) on what the first returned.
static u32 call_member_chain_150(Game &game, u32 object, u32 base) {
    Frame frame(game, 0x10u);
    const u32 first = call_member_with_base_150(game.rt, game.ctx, object, base);
    const u32 delta = word(game, object + 0x20u);
    const u32 self = first + static_cast<u32>(signed_of(delta) >> 1);
    u32 target = word(game, object + 0x1Cu);
    if ((delta & 1u) != 0u) target = word(game, word(game, self) + target);
    return call_pointer(game, target, {self, first}).v0;
}

// Builds a 0x2C-byte object with the given vtable from a text and three word pairs, wraps it and stores it in the holder (a0).
// a1 = text, a2 / a3 / t0 = the pairs.
static u32 construct_holder_150(Game &game, u32 holder, u32 text, u32 first_pair, u32 second_pair, u32 third_pair, u32 vtable) {
    Frame frame(game, 0x50u);
    const u32 object_slot = frame.at(0x0u);
    const u32 handle = frame.at(0x4u);
    const u32 name = frame.at(0x8u);
    const u32 holder_slot = frame.at(0x10u);
    put(game, holder_slot, holder);
    const u32 first_low = word(game, first_pair);
    const u32 first_high = word(game, first_pair + 4u);
    const u32 second_low = word(game, second_pair);
    const u32 third_low = word(game, third_pair);
    const u32 second_high = word(game, second_pair + 4u);
    const u32 third_high = word(game, third_pair + 4u);
    func_08A69B3C(game, name, text);
    const u32 object = func_08A5BC20(game, 0x2Cu, 4u);
    func_08A98220(game, object, name);
    put(game, object, vtable);
    put(game, object + 0x18u, first_high);
    put(game, object + 0x14u, first_low);
    put(game, object + 0x20u, second_high);
    put(game, object + 0x1Cu, second_low);
    put(game, object + 0x28u, third_high);
    put(game, object + 0x24u, third_low);
    func_08A69D68(game, name);
    put(game, object_slot, object);
    func_08A5D414(game, handle, object_slot);
    func_08A7C5C8(game, word(game, holder_slot), handle);
    return gt_core_holder_destroy(game, handle);
}

// Calls the two bound member functions of a0 in turn: the first on a1, the second on the first one's result.
GT_FUNCTION(0x08BEE158u, func_08BEE158, Word, (Game &game, u32 object, u32 base)) {
    return call_member_chain_150(game, object, base);
}

// Vector erase of 0x24-byte elements: moves [a2, end of vector a0) down to a1, destroys the leftover tail and lowers the end. Returns a1.
GT_FUNCTION(0x08BF0CD0u, func_08BF0CD0, Void, (Game &game, u32 vector, u32 destination, u32 source)) {
    Frame frame(game, 0x20u);
    // (end - source) / 0x24 by the inverse of 9
    const s32 count = signed_of(static_cast<u32>(signed_of(word(game, vector + 4u) - source) >> 2) * 0x38E38E39u);
    u32 to = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i != count; ++i, from += 0x24u, to += 0x24u) copy_element_150(game, to, from);
    }
    func_08BF0C8C(game, to, word(game, vector + 4u));
    put(game, vector + 4u, word(game, vector + 4u) - ((source - destination) & ~3u));
}

// Fills the 0x24-byte elements of [a0, a1) with copies of the element at a2.
GT_FUNCTION(0x08BF0E34u, func_08BF0E34, Void, (Game &game, u32 element, u32 last, u32 value)) {
    if (element == last) return;
    do {
        copy_element_150(game, element, value);
        element += 0x24u;
    } while (element != last);
}

// Copies the 0x24-byte elements of [a0, a1) to a2 (a null destination slot is skipped). Returns the end of the destination.
GT_FUNCTION(0x08BF0F5Cu, func_08BF0F5C, Void, (Game &game, u32 a0, u32 last, u32 destination)) {
    for (u32 element = a0; element != last; element += 0x24u, destination += 0x24u) {
        if (destination != 0u) copy_element_150(game, destination, element);
    }
}

// Calls the two bound member functions of a0 in turn: the first on a1, the second on the first one's result.
GT_FUNCTION(0x08BF2B34u, func_08BF2B34, Word, (Game &game, u32 object, u32 base)) {
    return call_member_chain_150(game, object, base);
}

// Calls the two bound member functions of a1: the first on a2, the second on its result with a0 as argument. Returns a0.
GT_FUNCTION(0x08BF2E78u, func_08BF2E78, Word, (Game &game, u32 output, u32 object, u32 base)) {
    Frame frame(game, 0x10u);
    const u32 delta = word(game, object + 0x18u);
    const u32 self = base + static_cast<u32>(signed_of(delta) >> 1);
    const u32 pointer = word(game, object + 0x14u);
    u32 target = pointer;
    if ((delta & 1u) != 0u) target = word(game, word(game, self) + pointer);
    const u32 first = call_pointer(game, target, {self, pointer, base}).v0;
    const u32 next_delta = word(game, object + 0x20u);
    const u32 next_self = first + static_cast<u32>(signed_of(next_delta) >> 1);
    u32 next_target = word(game, object + 0x1Cu);
    if ((next_delta & 1u) != 0u) next_target = word(game, word(game, next_self) + next_target);
    call_pointer(game, next_target, {output, next_self});
    return output;
}

// Holder constructor (a0) for the object with vtable 0x08CCE4B0; a1 = text, a2 / a3 / t0 = word pairs.
GT_FUNCTION(0x08BF3848u, func_08BF3848, Word, (Game &game, u32 holder, u32 text, u32 first_pair, u32 second_pair, u32 third_pair)) {
    return construct_holder_150(game, holder, text, first_pair, second_pair, third_pair, 0x08CCE4B0u);
}

// Calls the two bound member functions of a0 in turn: the first on a1, the second on the first one's result.
GT_FUNCTION(0x08BF428Cu, func_08BF428C, Word, (Game &game, u32 object, u32 base)) {
    return call_member_chain_150(game, object, base);
}

// a0 = object with two bound member functions, a2 = pointer to a word, t0 = a pair of values read by 0x08AA2A30 / 0x08AA2898.
// Calls the first member on *a2, then the second on its result with the first value and the float.
GT_FUNCTION(0x08BF48E4u, func_08BF48E4, Word, (Game &game, u32 object, u32, u32 source, u32, u32 values)) {
    u32 made, self, target, leftover;
    float amount;
    {
        Frame frame(game, 0x30u);
        made = func_08AA2A30(game, values);
        amount = func_08AA2898(game, values + 4u);
        const u32 delta = word(game, object + 0x18u);
        const u32 base = word(game, source);
        const u32 pointer = word(game, object + 0x14u);
        const u32 first_self = base + static_cast<u32>(signed_of(delta) >> 1);
        u32 first_target = pointer;
        if ((delta & 1u) != 0u) {
            const u32 entry = word(game, first_self) + pointer;
            first_target = word(game, entry);
        }
        const u32 first = call_address(game, first_target, {first_self, delta, pointer, first_target}).v0;
        const u32 next_delta = word(game, object + 0x20u);
        self = first + static_cast<u32>(signed_of(next_delta) >> 1);
        if ((next_delta & 1u) != 0u) {
            const u32 offset = word(game, object + 0x1Cu);
            leftover = word(game, self) + offset;
            target = word(game, leftover);
        } else {
            target = word(game, object + 0x1Cu);
            leftover = 0u;
        }
    }
    // The original jumps here with the frame closed; a call is used because the float argument has to go along.
    low_word_before(game, leftover);
    return call_address(game, target, {self, made}, {amount}).v0;
}

// Holder constructor (a0) for the object with vtable 0x08CCE838; a1 = text, a2 / a3 / t0 = word pairs.
GT_FUNCTION(0x08BF5E6Cu, func_08BF5E6C, Void, (Game &game, u32 holder, u32 text, u32 first_pair, u32 second_pair, u32 third_pair)) {
    construct_holder_150(game, holder, text, first_pair, second_pair, third_pair, 0x08CCE838u);
}

// Holder constructor (a0) for the object with vtable 0x08CCE7F0; a1 = text, a2 / a3 / t0 = word pairs.
GT_FUNCTION(0x08BF5FE8u, func_08BF5FE8, Void, (Game &game, u32 holder, u32 text, u32 first_pair, u32 second_pair, u32 third_pair)) {
    construct_holder_150(game, holder, text, first_pair, second_pair, third_pair, 0x08CCE7F0u);
}

// a0 = invoker with two bound member functions, a1 = pointer to a word, a2 = value. Calls the first on *a1, then tail calls the
// second on that result with what 0x08B8C590 makes of the value.
GT_FUNCTION(0x08BF6664u, func_08BF6664, Word, (Game &game, u32 invoker, u32 a1, u32 value)) {
    u32 self, target, converted;
    {
        Frame frame(game, 0x10u);
        const u32 delta = word(game, invoker + 0x18u);
        const u32 base = word(game, a1);
        const u32 pointer = word(game, invoker + 0x14u);
        const u32 first_self = base + static_cast<u32>(signed_of(delta) >> 1);
        u32 first_target = pointer;
        if ((delta & 1u) != 0u) first_target = word(game, word(game, first_self) + pointer);
        const u32 first = call_pointer(game, first_target, {first_self, base, pointer, delta}).v0;
        const u32 next_delta = word(game, invoker + 0x28u);
        self = first + static_cast<u32>(signed_of(next_delta) >> 1);
        if ((next_delta & 1u) != 0u) {
            const u32 offset = word(game, invoker + 0x24u);
            const u32 entry = word(game, self) + offset;
            target = word(game, entry);
        } else {
            target = word(game, invoker + 0x24u);
        }
        converted = func_08B8C590(game, value);
    }
    low_word_before(game, converted);
    return call_address(game, target, {self, converted}).v0;
}

} // namespace gt::game
