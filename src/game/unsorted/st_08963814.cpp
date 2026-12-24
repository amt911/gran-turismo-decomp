// Structured rewrites of functions from 08963814 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08963814 {

using namespace gt::game::structured;

// No arguments: returns the old value of the counter at 0x08CF3664 and increments it.
void func_08963D70(Runtime &rt, AllegrexContext &ctx) {
    const u32 old = word(rt, 0x08CF3664u);
    give(ctx, old);
    put(rt, 0x08CF3664u, old + 1u);
}

// No arguments: tail call to 0x08964124(1, 0xFFFF).
void func_08964148(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08964124u, {1u, 0xFFFFu});
}

// No arguments: tail call to 0x08965558(1, 0xFFFF).
void func_089655A8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08965558u, {1u, 0xFFFFu});
}

// No arguments: tail call to 0x089655B4 with the word at 0x08CF3A4C; v0 holds 0x08CF0000 when the callee starts.
void func_08965698(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089655B4u, {word(rt, 0x08CF3A4Cu)});
}

// (self, arg, value): base constructor 0x089B9EA4(self, arg, value), then the vtable 0x08CC6970 at self+0 and value at
// self+0x20; a non-zero value is retained with the weak count (tail call to 0x08A5BA08). v0 = the vtable.
void func_08965984(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        call(rt, ctx, 0x089B9EA4u, {self, arg, value});
    }
    put(rt, self, 0x08CC6970u);
    give(ctx, 0x08CC6970u);
    put(rt, self + 0x20u, value);
    if (value != 0u) tail_call(ctx, 0x08A5BA08u, {value});
}

// (self, arg, value): base constructor 0x089B9EA4(self, arg, value), then the vtable 0x08CC6970 at self+0 and value at
// self+0x20; a non-zero value is retained with the weak count (tail call to 0x08A5BA08). v0 = the vtable.
void func_089659E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        call(rt, ctx, 0x089B9EA4u, {self, arg, value});
    }
    put(rt, self, 0x08CC6970u);
    give(ctx, 0x08CC6970u);
    put(rt, self + 0x20u, value);
    if (value != 0u) tail_call(ctx, 0x08A5BA08u, {value});
}

// (object): a non-null object tail-calls 0x08A5BC54(object, 0x34, 4); a null one returns.
void func_08965B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    if (object == 0u) return;
    tail_call(ctx, 0x08A5BC54u, {object, 0x34u, 4u});
}

// (object; f12 = value): clamps value below 0 to 0, f0 = the float at object+0x78 read before the store; when value differs
// from it, stores value there and sets bits 0x00100000 / 4 in the flag words object+0xE0 / object+0xE4 (v0 = 0x00100000).
void func_08965C40(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    float value = float_argument(ctx, 0);
    if (value < 0.0f) value = 0.0f;  // NaN keeps its value
    const float old = float_at(rt, object + 0x78u);
    give_float(ctx, old);
    give(ctx, 0x00100000u);
    if (value == old) return;
    {
        const u32 low = word(rt, object + 0xE0u) | 0x00100000u;
        const u32 high = word(rt, object + 0xE4u) | 4u;
        put_float(rt, object + 0x78u, value);
        put(rt, object + 0xE4u, high);
        put(rt, object + 0xE0u, low);
    }
}

// (object; f12 = value): clamps value below 0 to 0, f0 = the float at object+0x7C read before the store; when value differs
// from it, stores value there and sets bits 0x00100000 / 4 in the flag words object+0xE0 / object+0xE4 (v0 = 0x00100000).
void func_08965C90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    float value = float_argument(ctx, 0);
    if (value < 0.0f) value = 0.0f;  // NaN keeps its value
    const float old = float_at(rt, object + 0x7Cu);
    give_float(ctx, old);
    give(ctx, 0x00100000u);
    if (value == old) return;
    {
        const u32 low = word(rt, object + 0xE0u) | 0x00100000u;
        const u32 high = word(rt, object + 0xE4u) | 4u;
        put_float(rt, object + 0x7Cu, value);
        put(rt, object + 0xE4u, high);
        put(rt, object + 0xE0u, low);
    }
}

// (object, value): replaces the low four bits of the flag word at object+0xE0 by ((value & 0xFF) | (old & 0xE)) & 0xF
// and stores the result (v0 = the new word).
void func_08965DDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 old = word(rt, object + 0xE0u);
    const u32 merged = (value & 0xFFu) | (old & 0xEu);
    const u32 result = with_bit_field(old, merged, 0u, 4u);
    put(rt, object + 0xE0u, result);
    give(ctx, result);
}

// (object, on): sets bit 1 of the flag word at object+0xE0 to on != 0, keeping bits 0, 2 and 3; returns the new low four bits.
void func_0896601C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 on = argument(ctx, 1);
    const u32 flags = word(rt, object + 0xE0u);
    const u32 low = ((on & 0xFFu) != 0u ? 2u : 0u) | (flags & 0xDu);
    const u32 updated = with_bit_field(flags, low, 0u, 4u);
    put(rt, object + 0xE0u, updated);
    give(ctx, low);
}

} // namespace st_08963814
} // namespace gt::game

GT_DECOMP(0x08963D70u, gt::game::st_08963814::func_08963D70, gt::ReturnKind::Word);
GT_DECOMP(0x08964148u, gt::game::st_08963814::func_08964148, gt::ReturnKind::Word);
GT_DECOMP(0x089655A8u, gt::game::st_08963814::func_089655A8, gt::ReturnKind::Word);
GT_DECOMP(0x08965698u, gt::game::st_08963814::func_08965698, gt::ReturnKind::Word);
GT_DECOMP(0x08965984u, gt::game::st_08963814::func_08965984, gt::ReturnKind::Word);
GT_DECOMP(0x089659E0u, gt::game::st_08963814::func_089659E0, gt::ReturnKind::Word);
GT_DECOMP(0x08965B78u, gt::game::st_08963814::func_08965B78, gt::ReturnKind::Word);
GT_DECOMP(0x08965C40u, gt::game::st_08963814::func_08965C40, gt::ReturnKind::Word);
GT_DECOMP(0x08965C90u, gt::game::st_08963814::func_08965C90, gt::ReturnKind::Word);
GT_DECOMP(0x08965DDCu, gt::game::st_08963814::func_08965DDC, gt::ReturnKind::Word);
GT_DECOMP(0x0896601Cu, gt::game::st_08963814::func_0896601C, gt::ReturnKind::Word);
