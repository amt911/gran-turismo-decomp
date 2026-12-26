// Structured rewrites of functions from 08BEE158 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Two chained member calls: the first pair (+0x14) on base, the second (+0x1C) on what the first returned.
static void call_member_chain_150(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 base = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = call_member_with_base_150(rt, ctx, object, base);
    const u32 delta = word(rt, object + 0x20u);
    const u32 self = first + static_cast<u32>(signed_of(delta) >> 1);
    u32 target = word(rt, object + 0x1Cu);
    if ((delta & 1u) != 0u) target = word(rt, word(rt, self) + target);
    call_pointer(rt, ctx, target, {self, first});
}

// Copies one 0x24-byte element (nine floats), word by word in ascending order.
static void copy_element_150(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x24u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// Builds a 0x2C-byte object with the given vtable from a text and three word pairs, wraps it and stores it in the holder (a0).
// a1 = text, a2 / a3 / t0 = the pairs.
static void construct_holder_150(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 holder = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 first_pair = argument(ctx, 2);
    const u32 second_pair = argument(ctx, 3);
    const u32 third_pair = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 object_slot = frame.at(0x0u);
    const u32 handle = frame.at(0x4u);
    const u32 name = frame.at(0x8u);
    const u32 holder_slot = frame.at(0x10u);
    put(rt, holder_slot, holder);
    const u32 first_low = word(rt, first_pair);
    const u32 first_high = word(rt, first_pair + 4u);
    const u32 second_low = word(rt, second_pair);
    const u32 third_low = word(rt, third_pair);
    const u32 second_high = word(rt, second_pair + 4u);
    const u32 third_high = word(rt, third_pair + 4u);
    call(rt, ctx, 0x08A69B3Cu, {name, text});
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x2Cu, 4u});
    call(rt, ctx, 0x08A98220u, {object, name});
    put(rt, object, vtable);
    put(rt, object + 0x18u, first_high);
    put(rt, object + 0x14u, first_low);
    put(rt, object + 0x20u, second_high);
    put(rt, object + 0x1Cu, second_low);
    put(rt, object + 0x28u, third_high);
    put(rt, object + 0x24u, third_low);
    give(ctx, first_high);
    call(rt, ctx, 0x08A69D68u, {name, first_low, 0x08B80000u});
    put(rt, object_slot, object);
    call(rt, ctx, 0x08A5D414u, {handle, object_slot});
    call(rt, ctx, 0x08A7C5C8u, {word(rt, holder_slot), handle});
    call(rt, ctx, guest::holder_destroy, {handle});
}

} // namespace

// Calls the two bound member functions of a0 in turn: the first on a1, the second on the first one's result.
void func_08BEE158(Runtime &rt, AllegrexContext &ctx) {
    call_member_chain_150(rt, ctx);
}

// Vector erase of 0x24-byte elements: moves [a2, end of vector a0) down to a1, destroys the leftover tail and lowers the end. Returns a1.
void func_08BF0CD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    // (end - source) / 0x24 by the inverse of 9
    const s32 count = signed_of(static_cast<u32>(signed_of(word(rt, vector + 4u) - source) >> 2) * 0x38E38E39u);
    u32 to = destination;
    if (count > 0) {
        u32 from = source;
        for (s32 i = 0; i != count; ++i, from += 0x24u, to += 0x24u) copy_element_150(rt, to, from);
    }
    call(rt, ctx, 0x08BF0C8Cu, {to, word(rt, vector + 4u), frame.at(0x0u)});
    put(rt, vector + 4u, word(rt, vector + 4u) - ((source - destination) & ~3u));
    give(ctx, destination);
}

// Fills the 0x24-byte elements of [a0, a1) with copies of the element at a2.
void func_08BF0E34(Runtime &rt, AllegrexContext &ctx) {
    u32 element = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    if (element == last) return;
    do {
        copy_element_150(rt, element, value);
        element += 0x24u;
    } while (element != last);
    give(ctx, value + 0x20u);
}

// Copies the 0x24-byte elements of [a0, a1) to a2 (a null destination slot is skipped). Returns the end of the destination.
void func_08BF0F5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 last = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    for (u32 element = argument(ctx, 0); element != last; element += 0x24u, destination += 0x24u) {
        if (destination != 0u) copy_element_150(rt, destination, element);
    }
    give(ctx, destination);
}

// Calls the two bound member functions of a0 in turn: the first on a1, the second on the first one's result.
void func_08BF2B34(Runtime &rt, AllegrexContext &ctx) {
    call_member_chain_150(rt, ctx);
}

// Calls the two bound member functions of a1: the first on a2, the second on its result with a0 as argument. Returns a0.
void func_08BF2E78(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 delta = word(rt, object + 0x18u);
    const u32 self = base + static_cast<u32>(signed_of(delta) >> 1);
    const u32 pointer = word(rt, object + 0x14u);
    u32 target = pointer;
    if ((delta & 1u) != 0u) target = word(rt, word(rt, self) + pointer);
    const u32 first = call_pointer(rt, ctx, target, {self, pointer, base});
    const u32 next_delta = word(rt, object + 0x20u);
    const u32 next_self = first + static_cast<u32>(signed_of(next_delta) >> 1);
    u32 next_target = word(rt, object + 0x1Cu);
    if ((next_delta & 1u) != 0u) next_target = word(rt, word(rt, next_self) + next_target);
    call_pointer(rt, ctx, next_target, {output, next_self});
    give(ctx, output);
}

// Holder constructor (a0) for the object with vtable 0x08CCE4B0; a1 = text, a2 / a3 / t0 = word pairs.
void func_08BF3848(Runtime &rt, AllegrexContext &ctx) {
    construct_holder_150(rt, ctx, 0x08CCE4B0u);
}

// Calls the two bound member functions of a0 in turn: the first on a1, the second on the first one's result.
void func_08BF428C(Runtime &rt, AllegrexContext &ctx) {
    call_member_chain_150(rt, ctx);
}

// a0 = object with two bound member functions, a2 = pointer to a word, t0 = a pair of values read by 0x08AA2A30 / 0x08AA2898.
// Calls the first member on *a2, then the second on its result with the first value and the float.
void func_08BF48E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    const u32 values = argument(ctx, 4);
    u32 made, self, target, leftover;
    float amount;
    {
        GuestFrame frame(ctx, 0x30u);
        made = call(rt, ctx, 0x08AA2A30u, {values});
        amount = call_float(rt, ctx, 0x08AA2898u, {values + 4u});
        const u32 delta = word(rt, object + 0x18u);
        const u32 base = word(rt, source);
        const u32 pointer = word(rt, object + 0x14u);
        const u32 first_self = base + static_cast<u32>(signed_of(delta) >> 1);
        u32 first_target = pointer;
        if ((delta & 1u) != 0u) {
            const u32 entry = word(rt, first_self) + pointer;
            first_target = word(rt, entry);
            give(ctx, entry);
        }
        const u32 first = call(rt, ctx, first_target, {first_self, delta, pointer, first_target});
        const u32 next_delta = word(rt, object + 0x20u);
        self = first + static_cast<u32>(signed_of(next_delta) >> 1);
        if ((next_delta & 1u) != 0u) {
            const u32 offset = word(rt, object + 0x1Cu);
            leftover = word(rt, self) + offset;
            target = word(rt, leftover);
        } else {
            target = word(rt, object + 0x1Cu);
            leftover = 0u;
        }
    }
    // The original jumps here with the frame closed; a call is used because the float argument has to go along.
    give(ctx, leftover);
    call(rt, ctx, target, {self, made}, {amount});
}

// Holder constructor (a0) for the object with vtable 0x08CCE838; a1 = text, a2 / a3 / t0 = word pairs.
void func_08BF5E6C(Runtime &rt, AllegrexContext &ctx) {
    construct_holder_150(rt, ctx, 0x08CCE838u);
}

// Holder constructor (a0) for the object with vtable 0x08CCE7F0; a1 = text, a2 / a3 / t0 = word pairs.
void func_08BF5FE8(Runtime &rt, AllegrexContext &ctx) {
    construct_holder_150(rt, ctx, 0x08CCE7F0u);
}

// a0 = invoker with two bound member functions, a1 = pointer to a word, a2 = value. Calls the first on *a1, then tail calls the
// second on that result with what 0x08B8C590 makes of the value.
void func_08BF6664(Runtime &rt, AllegrexContext &ctx) {
    const u32 invoker = argument(ctx, 0);
    const u32 value = argument(ctx, 2);
    u32 self, target, converted;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 delta = word(rt, invoker + 0x18u);
        const u32 base = word(rt, argument(ctx, 1));
        const u32 pointer = word(rt, invoker + 0x14u);
        const u32 first_self = base + static_cast<u32>(signed_of(delta) >> 1);
        u32 first_target = pointer;
        if ((delta & 1u) != 0u) first_target = word(rt, word(rt, first_self) + pointer);
        const u32 first = call_pointer(rt, ctx, first_target, {first_self, base, pointer, delta});
        const u32 next_delta = word(rt, invoker + 0x28u);
        self = first + static_cast<u32>(signed_of(next_delta) >> 1);
        if ((next_delta & 1u) != 0u) {
            const u32 offset = word(rt, invoker + 0x24u);
            const u32 entry = word(rt, self) + offset;
            target = word(rt, entry);
            give(ctx, entry);
        } else {
            target = word(rt, invoker + 0x24u);
            give(ctx, 0u);
        }
        converted = call(rt, ctx, 0x08B8C590u, {value});
    }
    give(ctx, converted);
    tail_call(ctx, target, {self, converted});
}

} // namespace st_08BEE158
} // namespace gt::game

GT_DECOMP(0x08BEE158u, gt::game::st_08BEE158::func_08BEE158, gt::ReturnKind::Word);
GT_DECOMP(0x08BF0CD0u, gt::game::st_08BEE158::func_08BF0CD0, gt::ReturnKind::Word);
GT_DECOMP(0x08BF0E34u, gt::game::st_08BEE158::func_08BF0E34, gt::ReturnKind::Word);
GT_DECOMP(0x08BF0F5Cu, gt::game::st_08BEE158::func_08BF0F5C, gt::ReturnKind::Word);
GT_DECOMP(0x08BF2B34u, gt::game::st_08BEE158::func_08BF2B34, gt::ReturnKind::Word);
GT_DECOMP(0x08BF2E78u, gt::game::st_08BEE158::func_08BF2E78, gt::ReturnKind::Word);
GT_DECOMP(0x08BF3848u, gt::game::st_08BEE158::func_08BF3848, gt::ReturnKind::Word);
GT_DECOMP(0x08BF428Cu, gt::game::st_08BEE158::func_08BF428C, gt::ReturnKind::Word);
GT_DECOMP(0x08BF48E4u, gt::game::st_08BEE158::func_08BF48E4, gt::ReturnKind::Word);
GT_DECOMP(0x08BF5E6Cu, gt::game::st_08BEE158::func_08BF5E6C, gt::ReturnKind::Word);
GT_DECOMP(0x08BF5FE8u, gt::game::st_08BEE158::func_08BF5FE8, gt::ReturnKind::Word);
GT_DECOMP(0x08BF6664u, gt::game::st_08BEE158::func_08BF6664, gt::ReturnKind::Word);
