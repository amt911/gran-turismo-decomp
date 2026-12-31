// Structured rewrites of functions from 08B15524 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D50.hpp"
#include "gt/types/08B1.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail call to 0x08B154D4 with first = 0 and second = 0xFFFF.
GT_FUNCTION(0x08B15524u, func_08B15524, Word, (Game &game)) {
    return init_or_delete_mutex(game, 0u, 0xFFFFu);
}

// Feeds `size` bytes of `self` to 0x08B0C650 in chunks of at most 0x800, each as a {0x08D50900, chunk} record on the stack.
// Stops at the first negative answer; returns that answer, or 0 when size is zero.
GT_FUNCTION(0x08B158BCu, feed_data_in_chunks, Word, (Game &game, Ptr<Object_08AC0290_1> self, u32 remaining)) {
    u32 result = 0u;
    {
        GT_FRAME(0x20u);
        if (remaining == 0u) return 0u;
        while (true) {
            const u32 chunk = remaining < 0x801u ? remaining : 0x800u;
            remaining -= chunk;
            put(game, frame.at(0u), data_08D50900);
            put(game, frame.at(4u), chunk);
            const u32 answer = forward_value_with_flag(game, self, frame.at(0u)); result = answer;
            if (signed_of(answer) < 0) break;
            if (remaining == 0u) break;
        }
    }
    return result;
}

// Initialises the fields of the object at a0: +0x54 = a0+0xF8, two function pointers at +0x6C and +0x74, zeros at +0x70 and +0x78.
GT_FUNCTION(0x08B15A6Cu, init_pointer_and_callbacks_2, Word, (Game &game, Ptr<Object_08B159BC> object)) {
    object->f54 = address_of(object->fF8);
    object->f6C = 0x08B10588u;
    object->f74 = 0x08B10590u;
    object->f78 = 0u;
    object->f70 = 0u;
    return 0x08B10588u;
}

// Tail call to 0x08B15B20 with first = 1 and second = 0xFFFF.
GT_FUNCTION(0x08B15B80u, func_08B15B80, Word, (Game &game)) {
    return init_or_destroy_table(game, 1u, 0xFFFFu);
}

// Tail call to 0x08B15B20 with first = 0 and second = 0xFFFF.
GT_FUNCTION(0x08B15B8Cu, func_08B15B8C, Word, (Game &game)) {
    return init_or_destroy_table(game, 0u, 0xFFFFu);
}

// Builds a value from `object` (vtable slots +0xA0 and +0xB0) through 0x08B17A98, stores it at target+0xA8, then tail-calls
// 0x08B17AA8(created).
GT_FUNCTION(0x08B16C5Cu, store_converted_value, Word, (Game &game, u32 object, Ptr<Object_08B16C5C_1> target)) {
    u32 created;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        created = call_virtual(game, object, 0xA0u, {object}).v0;
        const u32 converted = func_08B17A98(game, created);
        target->fA8 = call_virtual(game, object, 0xB0u, {object, converted}).v0;
    }
    return func_08B17AA8(game, created);
}

// Sets the vtable at +0 of `object`, resets six sub-objects at +0x18D4..+0x19B0, then tail-calls 0x08B64654(object).
GT_FUNCTION(0x08B171D8u, Class_08CD91A0_destroy_and_free, Void, (Game &game, Ptr<Object_08B17118> object)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        object->method_table = methods_08CD91A0;
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08B28BE0(game);
        destroy_08cd9270_subobject(game, pointer_cast<Object_08B17F30>(object));
    }
    operator_delete(game, object);
}

// Tail call to 0x08B17698 with first = 0 and second = 0xFFFF.
GT_FUNCTION(0x08B1772Cu, func_08B1772C, Word, (Game &game)) {
    return func_08B17698(game, 0u, 0xFFFFu);
}

// Tail call to 0x08B17698 with first = 1 and second = 0xFFFF.
GT_FUNCTION(0x08B17738u, func_08B17738, Word, (Game &game)) {
    return func_08B17698(game, 1u, 0xFFFFu);
}

// Forwards the object at owner+0x50 to 0x08B17AB8 when there is one; returns the object (0 if absent).
GT_FUNCTION(0x08B17AC8u, forward_to_child_if_present_2, Word, (Game &game, u32, Ptr<Object_08B17AC8_1> owner)) {
    const u32 object = owner->child;
    if (object != 0u) return func_08B17AB8(game, object);
    return object;
}

// Tail call to 0x08B17D00 with first = 0 and second = 0xFFFF.
GT_FUNCTION(0x08B17DB4u, func_08B17DB4, Void, (Game &game)) {
    run_static_init_or_teardown(game, 0u, 0xFFFFu);
}

// Tail call to 0x08B17D00 with first = 1 and second = 0xFFFF.
GT_FUNCTION(0x08B17DC0u, func_08B17DC0, Void, (Game &game)) {
    run_static_init_or_teardown(game, 1u, 0xFFFFu);
}

} // namespace gt::game
