// Structured rewrites of functions from 08918C84 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Returns the first 0x7C-byte entry of the table in argument 1 (count at +0x20, entries at +0x24) whose range [+4, +8)
// holds the float argument, or 0.
void func_08918C84(Runtime &rt, AllegrexContext &ctx) {
    const u32 header = argument(ctx, 1);
    const float position = float_argument(ctx, 0);
    const s32 count = s32_at(rt, header + 0x20u);
    if (count > 0) {
        u32 entry = word(rt, header + 0x24u);
        for (s32 index = 0; index < count; ++index, entry += 0x7Cu) {
            if (float_at(rt, entry + 4u) <= position && position < float_at(rt, entry + 8u)) {
                give(ctx, entry);
                return;
            }
        }
    }
    give(ctx, 0u);
}

// Destructor: releases the object owned at +0x204 through its second virtual, puts the base vtable on the members, then runs
// 0x08925FF8 and tail-calls 0x08B64654 on the object.
void func_0891A3C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owned = word(rt, self + 0x204u);
        give(ctx, 0x08CC5AE8u);
        put(rt, self, 0x08CC5AE8u);
        if (owned != 0u) {
            const u32 table = word(rt, owned);
            give(ctx, table);
            call(rt, ctx, word(rt, table + 4u), {owned});
            put(rt, self + 0x204u, 0u);
        }
        constexpr u32 base_table = 0x08CC6130u;
        give(ctx, base_table);
        for (const u32 offset : {0x20Cu, 0x3CCu, 0x3A0u, 0x374u, 0x348u, 0x31Cu, 0x2F0u, 0x2C4u, 0x294u, 0x268u, 0x238u}) {
            put(rt, self + offset, base_table);
        }
        call(rt, ctx, 0x08925FF8u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Stores the value (argument 1) at +0x1FC and drives the child at +0x1F8: with a positive value 0x0891A7CC(child, 1, 5);
// otherwise 0x0891A7CC(child, 3, 25), then 0x0891A6A0(child, 0x0891A698(child), 0).
void func_0891A7D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    put(rt, self + 0x1FCu, value);
    if (signed_of(value) > 0) {
        call(rt, ctx, 0x0891A7CCu, {word(rt, self + 0x1F8u)}, {1.0f, 5.0f});
        return;
    }
    u32 child;
    float current;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0891A7CCu, {word(rt, self + 0x1F8u)}, {3.0f, 25.0f});
        child = word(rt, self + 0x1F8u);
        current = call_float(rt, ctx, 0x0891A698u, {child});
    }
    // A call, not tail_call: the callee takes two float arguments.
    call(rt, ctx, 0x0891A6A0u, {child}, {current, 0.0f});
}

// Writes to the 3-float output (argument 0) the origin moved by a matrix built from what 0x088D390C gives for the matrix of the
// holder (argument 1) and the floats at argument 2: a position and three angles, then an offset along the first axis.
void func_0891B64C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0xF0u);
    const u32 position = frame.at(0u);
    const u32 angles = frame.at(0xCu);
    const u32 origin = frame.at(0x18u);
    const u32 result = frame.at(0x28u);
    const u32 matrix = frame.at(0x40u);
    const u32 local = frame.at(0x80u);
    const u32 path = word(rt, word(rt, holder + 8u) + 0x61Cu);
    call(rt, ctx, 0x088D390Cu, {path, position, angles, 6u}, {float_at(rt, source + 4u), 0.0f});
    call(rt, ctx, 0x08B4E648u, {matrix});
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, local + 0x30u + offset, word(rt, position + offset));
    set_unit_axes_332(rt, local);
    call(rt, ctx, 0x08B4E9D4u, {matrix, local});
    call(rt, ctx, 0x08B4F3B0u, {matrix}, {float_at(rt, angles + 4u)});
    call(rt, ctx, 0x08B4F2E4u, {matrix}, {float_at(rt, angles)});
    call(rt, ctx, 0x08B4F47Cu, {matrix}, {float_at(rt, angles + 8u)});
    put(rt, local + 0x30u, word(rt, source));
    set_unit_axes_332(rt, local);
    put(rt, local + 0x34u, 0u);
    put(rt, local + 0x38u, 0u);
    call(rt, ctx, 0x08B4E9D4u, {matrix, local});
    put_float(rt, origin + 0xCu, 1.0f);
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, origin + offset, 0u);
    call(rt, ctx, 0x08B4A774u, {result, matrix, origin});
    const u32 x = word(rt, result), y = word(rt, result + 4u), z = word(rt, result + 8u);
    put(rt, output + 8u, z);
    put(rt, output + 4u, y);
    put(rt, output, x);
    give(ctx, output);
}

// Copies 0x1D0 bytes of the list at +0x1FC into the object, transforms the point at +0x1E4 with them, then calls
// 0x089281E4(+0x1E0, 0) if the record 0x088DA5F4(argument 1, argument 3) has 0 at +0x10, or, without a record, if the count at
// +0x1F4 times the float at argument 2 reaches 5.
void func_0891C920(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 scale = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 copy = self + 0x10u;
    const u32 list = word(rt, self + 0x1FCu);
    const u32 end = list + 0x1E0u;
    u32 from = list + 0x10u;
    u32 to = copy;
    do {
        const u32 first = word(rt, from), second = word(rt, from + 4u);
        const u32 third = word(rt, from + 8u), fourth = word(rt, from + 0xCu);
        put(rt, to, first);
        put(rt, to + 4u, second);
        put(rt, to + 8u, third);
        put(rt, to + 0xCu, fourth);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 origin = frame.at(0u);
    put_float(rt, origin + 0xCu, 1.0f);
    put(rt, origin, 0u);
    put(rt, origin + 4u, 0u);
    put(rt, origin + 8u, 0u);
    call(rt, ctx, 0x08B4A774u, {self + 0x1E4u, copy, origin, to});
    const u32 record = call(rt, ctx, 0x088DA5F4u, {key, index});
    bool due;
    if (record != 0u) {
        due = static_cast<float>(s32_at(rt, record + 0x10u)) == 0.0f;
    } else {
        const float elapsed = static_cast<float>(s32_at(rt, self + 0x1F4u)) * float_at(rt, scale);
        due = 5.0f <= elapsed;
    }
    if (due) call(rt, ctx, 0x089281E4u, {word(rt, self + 0x1E0u), 0u});
}

// Destructor: releases and clears the thirteen objects at +0x250 through their second virtual, then tail-calls 0x08925FF8.
void func_0891FD68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self, 0x08CC5DC8u);
        for (u32 index = 0u; index < 13u; ++index) {
            const u32 slot = self + 0x250u + index * 4u;
            const u32 object = word(rt, slot);
            give(ctx, object);
            if (object != 0u) {
                const u32 table = word(rt, object);
                give(ctx, table);
                call(rt, ctx, word(rt, table + 4u), {object});
                put(rt, slot, 0u);
            }
        }
    }
    tail_call(ctx, 0x08925FF8u, {self});
}

// Clears the word at +0xAC, and makes it 0x500 when the state at +0x1FC is below 30 and in the set 0x3003C198.
void func_0891FF58(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 states = 0x3003C198u;
    const u32 self = argument(ctx, 0);
    const u32 state = word(rt, self + 0x1FCu);
    put(rt, self + 0xACu, 0u);
    if (state >= 0x1Eu) {
        give(ctx, states);
        return;
    }
    give(ctx, 0x500u);
    if ((states >> state & 1u) != 0u) put(rt, self + 0xACu, 0x500u);
}

// Returns a steering value for the object (argument 0) from the pad that 0x089260EC gives for +8: -pi/2 times its axis while
// button 0x19 is on, the float at +0xC while the latch byte at +0x10 is set, and 0 while the flag byte 0x08CF28A0 is set.
void func_089202E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    float steering = 0.0f;
    const u32 pad = call(rt, ctx, 0x089260ECu, {word(rt, self + 8u)});
    const u32 table = word(rt, pad);
    const u32 method = word(rt, table + 0x30u);
    give(ctx, method);
    const float axis = call_float(rt, ctx, method, {pad, 8u});
    if (call_virtual(rt, ctx, pad, 0x1Cu, {pad, 0x19u}) != 0u) steering = axis * float_of(0xC0490FDBu) * 0.5f;
    if (call_virtual(rt, ctx, pad, 0x28u, {pad, 0x1Cu}) != 0u) put8(rt, self + 0x10u, 1u);
    if (call_virtual(rt, ctx, pad, 0x28u, {pad, 0x19u}) != 0u) put8(rt, self + 0x10u, 0u);
    if (u8_at(rt, self + 0x10u) != 0u) steering = float_at(rt, self + 0xCu);
    if (u8_at(rt, 0x08CF28A0u) != 0u) steering = 0.0f;
    give_float(ctx, steering);
}

// Reads the pad that 0x089260EC gives for +8 of the object and passes on to 0x089202A0 its virtual +0x10, -pi/3, the signed
// pi/3 of its buttons 8 / 0x10, and its virtual +0x14. The pi/3 constant at 0x08CF2898 is set up on first use.
void func_0892052C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 guard = 0x08CF2890u;
    constexpr u32 limit = 0x08CF2898u;
    const u32 self = argument(ctx, 0);
    float first_axis, negative_limit, turn = 0.0f, second_axis;
    {
        GuestFrame frame(ctx, 0x20u);
        give(ctx, 0x08CF0000u);
        if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put_float(rt, limit, float_of(0x3F860A92u));
            call(rt, ctx, 0x08B64494u, {guard});
        }
        const u32 pad = call(rt, ctx, 0x089260ECu, {word(rt, self + 8u)});
        if (call_virtual(rt, ctx, pad, 8u, {pad, 8u}) != 0u) turn = float_at(rt, limit);
        if (call_virtual(rt, ctx, pad, 8u, {pad, 0x10u}) != 0u) turn = -float_at(rt, limit);
        const u32 table = word(rt, pad);
        const u32 method = word(rt, table + 0x10u);
        const float loaded = float_at(rt, limit);
        give(ctx, table);
        first_axis = call_float(rt, ctx, method, {pad});
        negative_limit = -loaded;
        const u32 getter = word(rt, word(rt, pad) + 0x14u);
        give(ctx, getter);
        second_axis = call_float(rt, ctx, getter, {pad});
    }
    call(rt, ctx, 0x089202A0u, {}, {first_axis, negative_limit, turn, second_axis});
}

// Resets the object: clears the fields at +0xB0..+0xB8, runs 0x08B4E648 on its four 0x40-byte entries from +0xC0, then sets
// the byte at +0xBC and clears +0x1C0. Returns 1.
void func_08926008(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        put8(rt, self + 0xB0u, 0u);
        put8(rt, self + 0xB1u, 0u);
        put(rt, self + 0xB4u, 0u);
        put(rt, self + 0xB8u, 0u);
        for (u32 index = 0u; index < 4u; ++index) call(rt, ctx, 0x08B4E648u, {self + 0xC0u + index * 0x40u});
    }
    put8(rt, self + 0xBCu, 1u);
    put(rt, self + 0x1C0u, 0u);
    give(ctx, 1u);
}

// Returns 1 when the index (argument 2) is not negative, 0x088DC90C(argument 1, index) is 1 and the object from 0x088DCD90
// exists and its virtual +0x7C answers nonzero; otherwise 0.
void func_089261BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (signed_of(index) >= 0 && call(rt, ctx, 0x088DC90Cu, {owner, index}) == 1u) {
        const u32 object = call(rt, ctx, 0x088DCD90u, {owner, index});
        if (object != 0u && call_virtual(rt, ctx, object, 0x7Cu, {object}) != 0u) {
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

} // namespace st_08918C84
} // namespace gt::game

GT_DECOMP(0x08918C84u, gt::game::st_08918C84::func_08918C84, gt::ReturnKind::Word);
GT_DECOMP(0x0891A3C8u, gt::game::st_08918C84::func_0891A3C8, gt::ReturnKind::Word);
GT_DECOMP(0x0891A7D8u, gt::game::st_08918C84::func_0891A7D8, gt::ReturnKind::Word);
GT_DECOMP(0x0891B64Cu, gt::game::st_08918C84::func_0891B64C, gt::ReturnKind::Word);
GT_DECOMP(0x0891C920u, gt::game::st_08918C84::func_0891C920, gt::ReturnKind::Word);
GT_DECOMP(0x0891FD68u, gt::game::st_08918C84::func_0891FD68, gt::ReturnKind::Word);
GT_DECOMP(0x0891FF58u, gt::game::st_08918C84::func_0891FF58, gt::ReturnKind::Word);
GT_DECOMP(0x089202E4u, gt::game::st_08918C84::func_089202E4, gt::ReturnKind::Float);
GT_DECOMP(0x0892052Cu, gt::game::st_08918C84::func_0892052C, gt::ReturnKind::Word);
GT_DECOMP(0x08926008u, gt::game::st_08918C84::func_08926008, gt::ReturnKind::Word);
GT_DECOMP(0x089261BCu, gt::game::st_08918C84::func_089261BC, gt::ReturnKind::Word);
