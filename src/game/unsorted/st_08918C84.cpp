// Structured rewrites of functions from 08918C84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08918C84 {

using namespace gt::game::structured;

namespace {

// Sets the diagonal of the 4x4 float matrix to 1 and the rest of its first three columns to 0; the translation column stays.
static void set_unit_axes_332(Runtime &rt, u32 matrix) {
    for (u32 offset = 0u; offset < 0x30u; offset += 4u) put_float(rt, matrix + offset, offset % 0x14u == 0u ? 1.0f : 0.0f);
    put_float(rt, matrix + 0x3Cu, 1.0f);
}

} // namespace

} // namespace st_08918C84
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08918C84;

// Returns the first 0x7C-byte entry of the table in argument 1 (count at +0x20, entries at +0x24) whose range [+4, +8)
// holds the float argument, or 0.
GT_FUNCTION(0x08918C84u, func_08918C84, Word, (Game &game, u32, u32 header, float position)) {
    const s32 count = s32_at(game, header + 0x20u);
    if (count > 0) {
        u32 entry = word(game, header + 0x24u);
        for (s32 index = 0; index < count; ++index, entry += 0x7Cu) {
            if (float_at(game, entry + 4u) <= position && position < float_at(game, entry + 8u)) {
                return entry;
            }
        }
    }
    return 0u;
}

// Destructor: releases the object owned at +0x204 through its second virtual, puts the base vtable on the members, then runs
// 0x08925FF8 and tail-calls 0x08B64654 on the object.
GT_FUNCTION(0x0891A3C8u, func_0891A3C8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 owned = word(game, self + 0x204u);
        put(game, self, 0x08CC5AE8u);
        if (owned != 0u) {
            const u32 table = word(game, owned);
            low_word_before(game, table);
            call_address(game, word(game, table + 4u), {owned});
            put(game, self + 0x204u, 0u);
        }
        constexpr u32 base_table = 0x08CC6130u;
        for (const u32 offset : {0x20Cu, 0x3CCu, 0x3A0u, 0x374u, 0x348u, 0x31Cu, 0x2F0u, 0x2C4u, 0x294u, 0x268u, 0x238u}) {
            put(game, self + offset, base_table);
        }
        func_08925FF8(game, self);
    }
    func_08B64654(game, self);
}

// Stores the value (argument 1) at +0x1FC and drives the child at +0x1F8: with a positive value 0x0891A7CC(child, 1, 5);
// otherwise 0x0891A7CC(child, 3, 25), then 0x0891A6A0(child, 0x0891A698(child), 0).
GT_FUNCTION(0x0891A7D8u, func_0891A7D8, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 0x1FCu, value);
    if (signed_of(value) > 0) {
        func_0891A7CC(game, word(game, self + 0x1F8u), 1.0f, 5.0f);
        return;
    }
    u32 child;
    float current;
    {
        Frame frame(game, 0x10u);
        func_0891A7CC(game, word(game, self + 0x1F8u), 3.0f, 25.0f);
        child = word(game, self + 0x1F8u);
        current = func_0891A698(game, child);
    }
    // A call, not tail_call: the callee takes two float arguments.
    func_0891A6A0(game, child, current, 0.0f);
}

// Writes to the 3-float output (argument 0) the origin moved by a matrix built from what 0x088D390C gives for the matrix of the
// holder (argument 1) and the floats at argument 2: a position and three angles, then an offset along the first axis.
GT_FUNCTION(0x0891B64Cu, func_0891B64C, Void, (Game &game, u32 output, u32 holder, u32 source)) {
    Frame frame(game, 0xF0u);
    const u32 position = frame.at(0u);
    const u32 angles = frame.at(0xCu);
    const u32 origin = frame.at(0x18u);
    const u32 result = frame.at(0x28u);
    const u32 matrix = frame.at(0x40u);
    const u32 local = frame.at(0x80u);
    const u32 path = word(game, word(game, holder + 8u) + 0x61Cu);
    func_088D390C(game, path, position, angles, 6u, float_at(game, source + 4u), 0.0f);
    func_08B4E648(game, matrix);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, local + 0x30u + offset, word(game, position + offset));
    set_unit_axes_332(game, local);
    func_08B4E9D4(game, matrix, local);
    func_08B4F3B0(game, matrix, float_at(game, angles + 4u));
    func_08B4F2E4(game, matrix, float_at(game, angles));
    func_08B4F47C(game, matrix, float_at(game, angles + 8u));
    put(game, local + 0x30u, word(game, source));
    set_unit_axes_332(game, local);
    put(game, local + 0x34u, 0u);
    put(game, local + 0x38u, 0u);
    func_08B4E9D4(game, matrix, local);
    put_float(game, origin + 0xCu, 1.0f);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(game, origin + offset, 0u);
    func_08B4A774(game, result, matrix, origin);
    const u32 x = word(game, result), y = word(game, result + 4u), z = word(game, result + 8u);
    put(game, output + 8u, z);
    put(game, output + 4u, y);
    put(game, output, x);
}

// Copies 0x1D0 bytes of the list at +0x1FC into the object, transforms the point at +0x1E4 with them, then calls
// 0x089281E4(+0x1E0, 0) if the record 0x088DA5F4(argument 1, argument 3) has 0 at +0x10, or, without a record, if the count at
// +0x1F4 times the float at argument 2 reaches 5.
GT_FUNCTION(0x0891C920u, func_0891C920, Word, (Game &game, u32 self, u32 key, u32 scale, u32 index)) {
    Frame frame(game, 0x30u);
    const u32 copy = self + 0x10u;
    const u32 list = word(game, self + 0x1FCu);
    const u32 end = list + 0x1E0u;
    u32 from = list + 0x10u;
    u32 to = copy;
    do {
        const u32 first = word(game, from), second = word(game, from + 4u);
        const u32 third = word(game, from + 8u), fourth = word(game, from + 0xCu);
        put(game, to, first);
        put(game, to + 4u, second);
        put(game, to + 8u, third);
        put(game, to + 0xCu, fourth);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 origin = frame.at(0u);
    put_float(game, origin + 0xCu, 1.0f);
    put(game, origin, 0u);
    put(game, origin + 4u, 0u);
    put(game, origin + 8u, 0u);
    func_08B4A774(game, self + 0x1E4u, copy, origin);
    const u32 record = func_088DA5F4(game, key, index);
    bool due;
    if (record != 0u) {
        due = static_cast<float>(s32_at(game, record + 0x10u)) == 0.0f;
    } else {
        const float elapsed = static_cast<float>(s32_at(game, self + 0x1F4u)) * float_at(game, scale);
        due = 5.0f <= elapsed;
    }
    if (due) return func_089281E4(game, word(game, self + 0x1E0u), 0u);
    return record;
}

// Destructor: releases and clears the thirteen objects at +0x250 through their second virtual, then tail-calls 0x08925FF8.
GT_FUNCTION(0x0891FD68u, func_0891FD68, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        put(game, self, 0x08CC5DC8u);
        for (u32 index = 0u; index < 13u; ++index) {
            const u32 slot = self + 0x250u + index * 4u;
            const u32 object = word(game, slot);
            if (object != 0u) {
                const u32 table = word(game, object);
                low_word_before(game, table);
                call_address(game, word(game, table + 4u), {object});
                put(game, slot, 0u);
            }
        }
    }
    return func_08925FF8(game, self);
}

// Clears the word at +0xAC, and makes it 0x500 when the state at +0x1FC is below 30 and in the set 0x3003C198.
GT_FUNCTION(0x0891FF58u, func_0891FF58, Word, (Game &game, u32 self)) {
    constexpr u32 states = 0x3003C198u;
    const u32 state = word(game, self + 0x1FCu);
    put(game, self + 0xACu, 0u);
    if (state >= 0x1Eu) {
        return states;
    }
    if ((states >> state & 1u) != 0u) put(game, self + 0xACu, 0x500u);
    return 0x500u;
}

// Returns a steering value for the object (argument 0) from the pad that 0x089260EC gives for +8: -pi/2 times its axis while
// button 0x19 is on, the float at +0xC while the latch byte at +0x10 is set, and 0 while the flag byte 0x08CF28A0 is set.
GT_FUNCTION(0x089202E4u, func_089202E4, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    float steering = 0.0f;
    const u32 pad = func_089260EC(game, word(game, self + 8u));
    const u32 table = word(game, pad);
    const u32 method = word(game, table + 0x30u);
    low_word_before(game, method);
    const float axis = call_pointer(game, method, {pad, 8u}).f0;
    if (call_virtual(game, pad, 0x1Cu, {pad, 0x19u}).v0 != 0u) steering = axis * float_of(0xC0490FDBu) * 0.5f;
    if (call_virtual(game, pad, 0x28u, {pad, 0x1Cu}).v0 != 0u) put8(game, self + 0x10u, 1u);
    if (call_virtual(game, pad, 0x28u, {pad, 0x19u}).v0 != 0u) put8(game, self + 0x10u, 0u);
    if (u8_at(game, self + 0x10u) != 0u) steering = float_at(game, self + 0xCu);
    if (u8_at(game, 0x08CF28A0u) != 0u) steering = 0.0f;
    return steering;
}

// Reads the pad that 0x089260EC gives for +8 of the object and passes on to 0x089202A0 its virtual +0x10, -pi/3, the signed
// pi/3 of its buttons 8 / 0x10, and its virtual +0x14. The pi/3 constant at 0x08CF2898 is set up on first use.
GT_FUNCTION(0x0892052Cu, func_0892052C, Float, (Game &game, u32 self)) {
    constexpr u32 guard = 0x08CF2890u;
    constexpr u32 limit = 0x08CF2898u;
    float first_axis, negative_limit, turn = 0.0f, second_axis;
    {
        Frame frame(game, 0x20u);
        if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            put_float(game, limit, float_of(0x3F860A92u));
            func_08B64494(game, guard);
        }
        const u32 pad = func_089260EC(game, word(game, self + 8u));
        if (call_virtual(game, pad, 8u, {pad, 8u}).v0 != 0u) turn = float_at(game, limit);
        if (call_virtual(game, pad, 8u, {pad, 0x10u}).v0 != 0u) turn = -float_at(game, limit);
        const u32 table = word(game, pad);
        const u32 method = word(game, table + 0x10u);
        const float loaded = float_at(game, limit);
        low_word_before(game, table);
        first_axis = call_address(game, method, {pad}).f0;
        negative_limit = -loaded;
        const u32 getter = word(game, word(game, pad) + 0x14u);
        low_word_before(game, getter);
        second_axis = call_pointer(game, getter, {pad}).f0;
    }
    return func_089202A0(game, first_axis, negative_limit, turn, second_axis);
}

// Resets the object: clears the fields at +0xB0..+0xB8, runs 0x08B4E648 on its four 0x40-byte entries from +0xC0, then sets
// the byte at +0xBC and clears +0x1C0. Returns 1.
GT_FUNCTION(0x08926008u, func_08926008, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        put8(game, self + 0xB0u, 0u);
        put8(game, self + 0xB1u, 0u);
        put(game, self + 0xB4u, 0u);
        put(game, self + 0xB8u, 0u);
        for (u32 index = 0u; index < 4u; ++index) func_08B4E648(game, self + 0xC0u + index * 0x40u);
    }
    put8(game, self + 0xBCu, 1u);
    put(game, self + 0x1C0u, 0u);
}

// Returns 1 when the index (argument 2) is not negative, 0x088DC90C(argument 1, index) is 1 and the object from 0x088DCD90
// exists and its virtual +0x7C answers nonzero; otherwise 0.
GT_FUNCTION(0x089261BCu, func_089261BC, Word, (Game &game, u32, u32 owner, u32 index)) {
    Frame frame(game, 0x10u);
    if (signed_of(index) >= 0 && func_088DC90C(game, owner, index) == 1u) {
        const u32 object = func_088DCD90(game, owner, index);
        if (object != 0u && call_virtual(game, object, 0x7Cu, {object}).v0 != 0u) {
            return 1u;
        }
    }
    return 0u;
}

} // namespace gt::game
