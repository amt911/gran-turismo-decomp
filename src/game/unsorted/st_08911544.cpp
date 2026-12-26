// Structured rewrites of functions from 08911544 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the small state record at `self` (a0) from the float (f12): the value at +0, a zero at +4, +8 and +0xC,
// 0.5f at +0x10 and the byte 1 at +0x14; returns 1.
GT_FUNCTION(0x08911544u, func_08911544, Word, (Game &game, u32 self, float value)) {
    put_float(game, self, value);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put_float(game, self + 0x10u, 0.5f);
    put8(game, self + 0x14u, 1u);
    return 1u;
}

// Initialises the small state record at `self` (a0) from the float (f12): the value at +0, a zero at +4, +8 and +0xC,
// 0.5f at +0x10 and the byte 1 at +0x14; returns 1.
GT_FUNCTION(0x0891156Cu, func_0891156C, Void, (Game &game, u32 self, float value)) {
    put_float(game, self, value);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    put_float(game, self + 0x10u, 0.5f);
    put8(game, self + 0x14u, 1u);
}

// Once (the byte at +0x29 clear): sets it, fills the records at +0x44 (from the word at +0x34) and at +0x68 (from the
// word at +0x3C) with 0x08ABB984 and marks them at +0xD, then tail-calls 0x08911130 on the object (a0). When the byte
// is already set, returns it.
GT_FUNCTION(0x089116D0u, func_089116D0, Word, (Game &game, u32 object)) {
    const u32 first = object + 0x44u;
    const u32 second = object + 0x68u;
    {
        Frame frame(game, 0x20u);
        const Saved saved(game.rt, game.ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}});
        const u32 flag = u8_at(game, object + 0x29u);
        if (flag != 0u) {
            return flag;
        }
        const u32 head = word(game, object + 0x34u);
        put8(game, object + 0x29u, 1u);
        put(game, first + 4u, head);
        put(game, first + 8u, 0u);
        put8(game, first + 0xCu, 0u);
        func_08ABB984(game, first, 0u);
        put8(game, first + 0xDu, 1u);
        const u32 tail = word(game, object + 0x3Cu);
        put(game, second + 8u, 0u);
        put(game, second + 4u, tail);
        put8(game, second + 0xCu, 0u);
        func_08ABB984(game, second, 0u);
        put8(game, second + 0xDu, 1u);
    }
    return func_08911130(game, object);
}

// Returns 5 unless the word at self +0x10 is exactly 2, in which case 8.
GT_FUNCTION(0x08915D9Cu, func_08915D9C, Word, (Game &game, u32 self)) {
    const u32 other = word(game, self + 0x10u) ^ 2u;
    return other != 0u ? 5u : 8u;
}

// Adds `amount` (a1) to each of the `count` (signed word at +0) words at +4, +8, ... of `list` (a0); nothing when the
// count is not positive. Leaves v0 as the last comparison, 1, or the count when it is not positive.
GT_FUNCTION(0x08915DB4u, func_08915DB4, Void, (Game &game, u32 list, u32 amount)) {
    const s32 count = s32_at(game, list);
    if (count <= 0) return;
    u32 cursor = list;
    s32 index = 0;
    u32 more;
    do {
        put(game, cursor + 4u, word(game, cursor + 4u) + amount);
        ++index;
        cursor += 4u;
        more = static_cast<u32>(index) < static_cast<u32>(s32_at(game, list)) ? 1u : 0u;
    } while (more != 0u);
}

// With `value` (a1) non-null: stores it at self +0 and at self +0xC the result of 0x08AF6EA8(value, 0x08CA1A38). Leaves
// v0 = value (the call's result when it ran).
GT_FUNCTION(0x08916138u, func_08916138, Void, (Game &game, u32 self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (value != 0u) {
            put(game, self, value);
            const u32 answer = func_08AF6EA8(game, value, 0x08CA1A38u);
            put(game, self + 0xCu, answer);
        }
    }
}

// The byte at +8 of the 0x08CF205C table entry indexed by `index` (a2).
GT_FUNCTION(0x089161B4u, func_089161B4, Word, (Game &game, u32, u32, u32 index)) {
    const u32 entry = 0x08CF205Cu + index;
    return u8_at(game, entry + 8u);
}

// Tail-calls 0x089161F0 with (0, 0xFFFF).
GT_FUNCTION(0x089162D8u, func_089162D8, Word, (Game &game)) {
    return func_089161F0(game, 0u, 0xFFFFu);
}

// Tail-calls 0x089161F0 with (1, 0xFFFF).
GT_FUNCTION(0x089162E4u, func_089162E4, Word, (Game &game)) {
    return func_089161F0(game, 1u, 0xFFFFu);
}

// Under the heap lock of the sub-object at object +0x38 (a0): copies the four floats of `source` (a1) to the vector at
// object +0x28, then tail-calls heap_unlock on +0x38 with v0 = the vector.
GT_FUNCTION(0x0891635Cu, func_0891635C, Void, (Game &game, u32 object, u32 source)) {
    const u32 vector = object + 0x28u;
    const u32 lock = object + 0x38u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        gt_libc_page_heap_heap_lock(game, lock);
        for (u32 i = 0u; i < 4u; ++i) put_float(game, vector + 4u * i, float_at(game, source + 4u * i));
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Copies the four floats at `source` (a1) to the frame and calls 0x0891635C with the global object 0x08CF205C and the
// copy; returns what that call leaves in v0.
GT_FUNCTION(0x089163C4u, func_089163C4, Void, (Game &game, u32, u32 source)) {
    Frame frame(game, 0x20u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x10u}});
    const float x = float_at(game, source);
    const float y = float_at(game, source + 4u);
    const float z = float_at(game, source + 8u);
    const float w = float_at(game, source + 0xCu);
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(4u), y);
    put_float(game, frame.at(8u), z);
    put_float(game, frame.at(0xCu), w);
    func_0891635C(game, 0x08CF205Cu, frame.at(0u));
}

// Under the heap lock of the sub-object at object +0x38 (a0): stores the x of `vector` (a1) at object +0x1C, its z at
// +0x24 and its y at +0x20, then tail-calls heap_unlock on +0x38 with v0 = object +0x1C.
GT_FUNCTION(0x08916408u, func_08916408, Void, (Game &game, u32 object, u32 vector)) {
    const u32 lock = object + 0x38u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 target = object + 0x1Cu;
        const float x = float_at(game, vector);
        const float y = float_at(game, vector + 4u);
        const float z = float_at(game, vector + 8u);
        put_float(game, target, x);
        put_float(game, target + 8u, z);
        put_float(game, target + 4u, y);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
