// Structured rewrites of functions from 08915970 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08915970 {

using namespace gt::game::structured;

// Runs 0x089164E8(object, object + 0x60, float at object + 0x18), then copies object + 0x18 into object + 0xA0; returns
// that float in f0.
void func_089167B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x089164E8u, {self, self + 0x60u}, {float_at(rt, self + 0x18u)});
    const float value = float_at(rt, self + 0x18u);
    put_float(rt, self + 0xA0u, value);
    give_float(ctx, value);
}

// Returns 0.0f; when the holder's object (word at a0 + 4) is set, tail-calls its virtual at vtable + 0x48 with the object.
void func_0891768C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 4u);
    give_float(ctx, 0.0f);
    if (object == 0u) return;
    tail_call(ctx, word(rt, word(rt, object) + 0x48u), {object});
}

// Fills the three floats at a0 from the holder's object (word at a1 + 4) through its virtual at vtable + 0x58, which
// writes them to the stack buffer passed as a1 (a2 forwarded); zeroes them when there is no object. Returns a0.
void func_089176EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 object = word(rt, holder + 4u);
    if (object != 0u) {
        call_virtual(rt, ctx, object, 0x58u, {object, frame.at(0u), extra});
        const float first = float_at(rt, frame.at(4u));
        const float second = float_at(rt, frame.at(8u));
        const float third = float_at(rt, frame.at(0u));
        put_float(rt, destination + 4u, first);
        put_float(rt, destination, third);
        put_float(rt, destination + 8u, second);
    } else {
        put(rt, destination, 0u);
        put(rt, destination + 4u, 0u);
        put(rt, destination + 8u, 0u);
    }
    give(ctx, destination);
}

// Calls 0x08928194(a0, word at a1 + a2 * 4 + 8); returns a0.
void func_08917F78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08928194u, {self, word(rt, table + index * 4u + 8u)});
    give(ctx, self);
}

// Tests the entry (word at a0 + a1 * 4 + 8): 1 when 0x089277BC(entry, entry address) is 0 and the object 0x08918040(a0, 0)
// has a null word at +0x9C, or when 0x089277BC(entry, 0) is 0 and 0x0891FF94(entry) is non-zero; otherwise 0.
// The second argument of 0x089277BC reaches the method behind it: a callee of the original sees this function's registers.
void func_08918068(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 address = array + index * 4u;
    const u32 entry = word(rt, address + 8u);
    if (call(rt, ctx, 0x089277BCu, {entry, address}) == 0u) {
        const u32 found = call(rt, ctx, 0x08918040u, {array, 0u});
        if (word(rt, found + 0x9Cu) == 0u) {
            give(ctx, 1u);
            return;
        }
    }
    if (call(rt, ctx, 0x089277BCu, {entry, 0u}) == 0u) {
        if (call(rt, ctx, 0x0891FF94u, {entry}) != 0u) {
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

// Tears the object at a0 down: vtable 0x08CC58E0, and when the sub-object at +8 is set, resets its vtables and slots and
// calls their teardown routines, drops the sub-object and clears +8; then sets vtable 0x08CC5A98, slot +0x1C and clears
// +0xC. Tail-calls 0x08B64654(object).
void func_089185DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, object, 0x08CC58E0u);
        const u32 sub = word(rt, object + 0x8u);
        if (sub != 0u) {
            put(rt, sub + 0x2174u, 0x08CC5950u);
            put(rt, sub + 0x216Cu, 0x08CC2760u);
            put(rt, sub + 0x2164u, 0x08CC5978u);
            put(rt, sub + 0x2160u, 0x08CBF428u);
            put(rt, sub + 0x2010u, 0x08CC5990u);
            call(rt, ctx, 0x08925AE4u, {sub + 0x2010u});
            call(rt, ctx, 0x08925B48u, {sub + 0x1FD4u});
            call(rt, ctx, 0x0891C6B0u, {sub + 0x1D30u});
            call(rt, ctx, 0x0891A724u, {sub + 0x1B20u});
            put(rt, sub + 0x1920u, 0x08CC5B40u);
            call(rt, ctx, 0x08925FF8u, {sub + 0x1920u});
            put(rt, sub + 0x1720u, 0x08CC6020u);
            call(rt, ctx, 0x08925FF8u, {sub + 0x1720u});
            put(rt, sub + 0x1520u, 0x08CC59D0u);
            call(rt, ctx, 0x08925FF8u, {sub + 0x1520u});
            put(rt, sub + 0x1320u, 0x08CC5A28u);
            call(rt, ctx, 0x08925FF8u, {sub + 0x1320u});
            call(rt, ctx, 0x0891A344u, {sub + 0xF00u});
            put(rt, sub + 0xD00u, 0x08CC5D18u);
            call(rt, ctx, 0x08925FF8u, {sub + 0xD00u});
            call(rt, ctx, 0x0891A5B8u, {sub + 0xB00u});
            call(rt, ctx, 0x0891A4C4u, {sub + 0x900u});
            call(rt, ctx, 0x0891A344u, {sub + 0x4E0u});
            call(rt, ctx, 0x0891C588u, {sub + 0x290u});
            call(rt, ctx, 0x0891FDE8u, {sub});
            call(rt, ctx, 0x08B64654u, {sub});
            put(rt, object + 0x8u, 0u);
        }
        put(rt, object + 0x1Cu, 0x08CC5A80u);
        put(rt, object, 0x08CC5A98u);
        put(rt, object + 0xCu, 0u);
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Same teardown as 0x089185DC without the tail call: vtable 0x08CC58E0, the sub-object at +8 (if set) reset and dropped,
// then vtable 0x08CC5A98, slot +0x1C = 0x08CC5A80, +0xC = 0; v0 = 0x08CC5A98, v1 = 0x08CC5A80.
void func_08918998(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    put(rt, object, 0x08CC58E0u);
    const u32 sub = word(rt, object + 0x8u);
    if (sub != 0u) {
        put(rt, sub + 0x2174u, 0x08CC5950u);
        put(rt, sub + 0x216Cu, 0x08CC2760u);
        put(rt, sub + 0x2164u, 0x08CC5978u);
        put(rt, sub + 0x2160u, 0x08CBF428u);
        put(rt, sub + 0x2010u, 0x08CC5990u);
        call(rt, ctx, 0x08925AE4u, {sub + 0x2010u});
        call(rt, ctx, 0x08925B48u, {sub + 0x1FD4u});
        call(rt, ctx, 0x0891C6B0u, {sub + 0x1D30u});
        call(rt, ctx, 0x0891A724u, {sub + 0x1B20u});
        put(rt, sub + 0x1920u, 0x08CC5B40u);
        call(rt, ctx, 0x08925FF8u, {sub + 0x1920u});
        put(rt, sub + 0x1720u, 0x08CC6020u);
        call(rt, ctx, 0x08925FF8u, {sub + 0x1720u});
        put(rt, sub + 0x1520u, 0x08CC59D0u);
        call(rt, ctx, 0x08925FF8u, {sub + 0x1520u});
        put(rt, sub + 0x1320u, 0x08CC5A28u);
        call(rt, ctx, 0x08925FF8u, {sub + 0x1320u});
        call(rt, ctx, 0x0891A344u, {sub + 0xF00u});
        put(rt, sub + 0xD00u, 0x08CC5D18u);
        call(rt, ctx, 0x08925FF8u, {sub + 0xD00u});
        call(rt, ctx, 0x0891A5B8u, {sub + 0xB00u});
        call(rt, ctx, 0x0891A4C4u, {sub + 0x900u});
        call(rt, ctx, 0x0891A344u, {sub + 0x4E0u});
        call(rt, ctx, 0x0891C588u, {sub + 0x290u});
        call(rt, ctx, 0x0891FDE8u, {sub});
        call(rt, ctx, 0x08B64654u, {sub});
        put(rt, object + 0x8u, 0u);
    }
    put(rt, object, 0x08CC5A98u);
    put(rt, object + 0x1Cu, 0x08CC5A80u);
    put(rt, object + 0xCu, 0u);
    give_pair(ctx, 0x08CC5A98u, 0x08CC5A80u);
}

// Calls the object's virtual at vtable + 0x44, sets the byte at +0x3FC to 1 and clears the words at +0x404 and +0x40C;
// returns 1.
void func_08918B48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call_virtual(rt, ctx, self, 0x44u, {self});
    put8(rt, self + 0x3FCu, 1u);
    put(rt, self + 0x404u, 0u);
    put(rt, self + 0x40Cu, 0u);
    give(ctx, 1u);
}

// Calls 0x08926384(part, 0.0f) on the object's parts at +0x20C, +0x268, +0x2C4, +0x2F0, +0x31C, +0x348 and +0x374, then
// tail-calls it, with 0.0f too, on the part at +0x3A0.
void func_08918BB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call(rt, ctx, 0x08926384u, {object + 0x20Cu}, {0.0f});
        call(rt, ctx, 0x08926384u, {object + 0x268u}, {0.0f});
        call(rt, ctx, 0x08926384u, {object + 0x2C4u}, {0.0f});
        call(rt, ctx, 0x08926384u, {object + 0x2F0u}, {0.0f});
        call(rt, ctx, 0x08926384u, {object + 0x31Cu}, {0.0f});
        call(rt, ctx, 0x08926384u, {object + 0x348u}, {0.0f});
        call(rt, ctx, 0x08926384u, {object + 0x374u}, {0.0f});
    }
    tail_call(ctx, 0x08926384u, {object + 0x3A0u}, {0.0f});
}

// Calls 0x08918C84(object, word at +0x1FC, float at +0x40C), then adds 1.0f to the float at +0x40C; returns it in f0.
void func_08918F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08918C84u, {self, word(rt, self + 0x1FCu)}, {float_at(rt, self + 0x40Cu)});
    const float step = float_at(rt, self + 0x40Cu) + 1.0f;
    put_float(rt, self + 0x40Cu, step);
    give_float(ctx, step);
}

} // namespace st_08915970
} // namespace gt::game

GT_DECOMP(0x089167B4u, gt::game::st_08915970::func_089167B4, gt::ReturnKind::Float);
GT_DECOMP(0x0891768Cu, gt::game::st_08915970::func_0891768C, gt::ReturnKind::Float);
GT_DECOMP(0x089176ECu, gt::game::st_08915970::func_089176EC, gt::ReturnKind::Word);
GT_DECOMP(0x08917F78u, gt::game::st_08915970::func_08917F78, gt::ReturnKind::Word);
GT_DECOMP(0x08918068u, gt::game::st_08915970::func_08918068, gt::ReturnKind::Word);
GT_DECOMP(0x089185DCu, gt::game::st_08915970::func_089185DC, gt::ReturnKind::Word);
GT_DECOMP(0x08918998u, gt::game::st_08915970::func_08918998, gt::ReturnKind::Word);
GT_DECOMP(0x08918B48u, gt::game::st_08915970::func_08918B48, gt::ReturnKind::Word);
GT_DECOMP(0x08918BB8u, gt::game::st_08915970::func_08918BB8, gt::ReturnKind::Word);
GT_DECOMP(0x08918F70u, gt::game::st_08915970::func_08918F70, gt::ReturnKind::Float);
