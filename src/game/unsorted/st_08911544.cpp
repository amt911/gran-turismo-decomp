// Structured rewrites of functions from 08911544 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08911544 {

using namespace gt::game::structured;

// Initialises the small state record at `self` (a0) from the float (f12): the value at +0, a zero at +4, +8 and +0xC,
// 0.5f at +0x10 and the byte 1 at +0x14; returns 1.
void func_08911544(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    put_float(rt, self, value);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    put_float(rt, self + 0x10u, 0.5f);
    put8(rt, self + 0x14u, 1u);
    give(ctx, 1u);
}

// Initialises the small state record at `self` (a0) from the float (f12): the value at +0, a zero at +4, +8 and +0xC,
// 0.5f at +0x10 and the byte 1 at +0x14; returns 1.
void func_0891156C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    put_float(rt, self, value);
    put(rt, self + 4u, 0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);
    put_float(rt, self + 0x10u, 0.5f);
    put8(rt, self + 0x14u, 1u);
    give(ctx, 1u);
}

// Once (the byte at +0x29 clear): sets it, fills the records at +0x44 (from the word at +0x34) and at +0x68 (from the
// word at +0x3C) with 0x08ABB984 and marks them at +0xD, then tail-calls 0x08911130 on the object (a0). When the byte
// is already set, returns it.
void func_089116D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = object + 0x44u;
    const u32 second = object + 0x68u;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}});
        const u32 flag = u8_at(rt, object + 0x29u);
        if (flag != 0u) {
            give(ctx, flag);
            return;
        }
        const u32 head = word(rt, object + 0x34u);
        put8(rt, object + 0x29u, 1u);
        put(rt, first + 4u, head);
        put(rt, first + 8u, 0u);
        put8(rt, first + 0xCu, 0u);
        call(rt, ctx, 0x08ABB984u, {first, 0u});
        put8(rt, first + 0xDu, 1u);
        const u32 tail = word(rt, object + 0x3Cu);
        put(rt, second + 8u, 0u);
        put(rt, second + 4u, tail);
        put8(rt, second + 0xCu, 0u);
        call(rt, ctx, 0x08ABB984u, {second, 0u});
        put8(rt, second + 0xDu, 1u);
    }
    tail_call(ctx, 0x08911130u, {object});
}

// Returns 5 unless the word at self +0x10 is exactly 2, in which case 8.
void func_08915D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = word(rt, self + 0x10u) ^ 2u;
    give(ctx, other != 0u ? 5u : 8u);
}

// Adds `amount` (a1) to each of the `count` (signed word at +0) words at +4, +8, ... of `list` (a0); nothing when the
// count is not positive. Leaves v0 as the last comparison, 1, or the count when it is not positive.
void func_08915DB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 amount = argument(ctx, 1);
    const s32 count = s32_at(rt, list);
    give(ctx, static_cast<u32>(count));
    if (count <= 0) return;
    u32 cursor = list;
    s32 index = 0;
    u32 more;
    do {
        put(rt, cursor + 4u, word(rt, cursor + 4u) + amount);
        ++index;
        cursor += 4u;
        more = static_cast<u32>(index) < static_cast<u32>(s32_at(rt, list)) ? 1u : 0u;
    } while (more != 0u);
    give(ctx, more);
}

// With `value` (a1) non-null: stores it at self +0 and at self +0xC the result of 0x08AF6EA8(value, 0x08CA1A38). Leaves
// v0 = value (the call's result when it ran).
void func_08916138(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        give(ctx, value);
        if (value != 0u) {
            put(rt, self, value);
            call(rt, ctx, 0x08AF6EA8u, {value, 0x08CA1A38u});
            put(rt, self + 0xCu, given(ctx));
        }
    }
}

// The byte at +8 of the 0x08CF205C table entry indexed by `index` (a2).
void func_089161B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 2);
    const u32 entry = 0x08CF205Cu + index;
    give(ctx, u8_at(rt, entry + 8u));
}

// Tail-calls 0x089161F0 with (0, 0xFFFF).
void func_089162D8(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x089161F0u, {0u, 0xFFFFu});
}

// Tail-calls 0x089161F0 with (1, 0xFFFF).
void func_089162E4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x089161F0u, {1u, 0xFFFFu});
}

// Under the heap lock of the sub-object at object +0x38 (a0): copies the four floats of `source` (a1) to the vector at
// object +0x28, then tail-calls heap_unlock on +0x38 with v0 = the vector.
void func_0891635C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 vector = object + 0x28u;
    const u32 lock = object + 0x38u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        call(rt, ctx, guest::heap_lock, {lock});
        for (u32 i = 0u; i < 4u; ++i) put_float(rt, vector + 4u * i, float_at(rt, source + 4u * i));
        give(ctx, vector);
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Copies the four floats at `source` (a1) to the frame and calls 0x0891635C with the global object 0x08CF205C and the
// copy; returns what that call leaves in v0.
void func_089163C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{31u, 0x10u}});
    const float x = float_at(rt, source);
    const float y = float_at(rt, source + 4u);
    const float z = float_at(rt, source + 8u);
    const float w = float_at(rt, source + 0xCu);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), y);
    put_float(rt, frame.at(8u), z);
    put_float(rt, frame.at(0xCu), w);
    call(rt, ctx, 0x0891635Cu, {0x08CF205Cu, frame.at(0u)});
}

// Under the heap lock of the sub-object at object +0x38 (a0): stores the x of `vector` (a1) at object +0x1C, its z at
// +0x24 and its y at +0x20, then tail-calls heap_unlock on +0x38 with v0 = object +0x1C.
void func_08916408(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 vector = argument(ctx, 1);
    const u32 lock = object + 0x38u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        call(rt, ctx, guest::heap_lock, {lock, vector});
        const u32 target = object + 0x1Cu;
        const float x = float_at(rt, vector);
        const float y = float_at(rt, vector + 4u);
        const float z = float_at(rt, vector + 8u);
        put_float(rt, target, x);
        put_float(rt, target + 8u, z);
        put_float(rt, target + 4u, y);
        give(ctx, target);
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

} // namespace st_08911544
} // namespace gt::game

GT_DECOMP(0x08911544u, gt::game::st_08911544::func_08911544, gt::ReturnKind::Word);
GT_DECOMP(0x0891156Cu, gt::game::st_08911544::func_0891156C, gt::ReturnKind::Word);
GT_DECOMP(0x089116D0u, gt::game::st_08911544::func_089116D0, gt::ReturnKind::Word);
GT_DECOMP(0x08915D9Cu, gt::game::st_08911544::func_08915D9C, gt::ReturnKind::Word);
GT_DECOMP(0x08915DB4u, gt::game::st_08911544::func_08915DB4, gt::ReturnKind::Word);
GT_DECOMP(0x08916138u, gt::game::st_08911544::func_08916138, gt::ReturnKind::Word);
GT_DECOMP(0x089161B4u, gt::game::st_08911544::func_089161B4, gt::ReturnKind::Word);
GT_DECOMP(0x089162D8u, gt::game::st_08911544::func_089162D8, gt::ReturnKind::Word);
GT_DECOMP(0x089162E4u, gt::game::st_08911544::func_089162E4, gt::ReturnKind::Word);
GT_DECOMP(0x0891635Cu, gt::game::st_08911544::func_0891635C, gt::ReturnKind::Word);
GT_DECOMP(0x089163C4u, gt::game::st_08911544::func_089163C4, gt::ReturnKind::Word);
GT_DECOMP(0x08916408u, gt::game::st_08911544::func_08916408, gt::ReturnKind::Word);
