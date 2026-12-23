// Structured rewrites of functions from 08963814 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08963814 {

using namespace gt::game::structured;

// (out: four words of two shared pointers, owner, request: {size, name}): allocates the size bytes under owner into
// out[0..1] (0x08BE476C); a non-zero name creates the named text record into out[2..3] (0x08BE449C).
void func_08963814(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kPoolOwner = 0x089624ECu;
    constexpr u32 kAllocate = 0x08BE476Cu;
    constexpr u32 kHolderAt8 = 0x089624F4u;
    constexpr u32 kAllocateText = 0x089625E0u;
    constexpr u32 kOperatorNew = 0x08B62344u;
    constexpr u32 kControlVtable = 0x08CC2FA8u;
    constexpr u32 kFreeText = 0x0896264Cu;
    constexpr u32 kLink = 0x08B8E380u;
    constexpr u32 kCreate = 0x08BE449Cu;
    const u32 out = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 request = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 size = word(rt, request);
    const u32 name = word(rt, request + 4u);
    put(rt, out, 0u);
    put(rt, out + 4u, 0u);
    put(rt, out + 8u, 0u);
    put(rt, out + 12u, 0u);
    if (size != 0u) {
        call(rt, ctx, kPoolOwner, {owner});
        const u32 pool = given(ctx);
        call(rt, ctx, kAllocate, {frame.at(0x10u), pool, size, 0x80u});
        const u32 pointer = word(rt, frame.at(0x10u));
        const u32 holder = word(rt, frame.at(0x14u));
        give(ctx, pointer);
        put(rt, out, pointer);
        if (holder != word(rt, out + 4u)) {
            retain_block(rt, ctx, holder);
            release_block(rt, ctx, word(rt, out + 4u));
            put(rt, out + 4u, holder);
        }
        release_block(rt, ctx, holder);
    }
    if (name == 0u) return;
    call(rt, ctx, kHolderAt8, {owner});
    const u32 holder = given(ctx);
    const u32 base = word(rt, holder);
    if (base == 0u) {
        put(rt, frame.at(0x00u), 0u);
        put(rt, frame.at(0x04u), 0u);
    } else {
        call(rt, ctx, kAllocateText, {base, name, 0x80u});
        const u32 text = given(ctx);
        const u32 weak = word(rt, holder + 4u);
        retain_block(rt, ctx, weak);
        put(rt, frame.at(0x00u), text);
        retain_block(rt, ctx, weak);
        retain_block(rt, ctx, weak);
        call(rt, ctx, kOperatorNew, {0x18u});
        const u32 block = given(ctx);
        put(rt, block + 4u, 1u);
        put(rt, block, kControlVtable);
        put(rt, block + 8u, 1u);
        put(rt, block + 12u, text);
        put(rt, block + 16u, base);
        put(rt, block + 20u, weak);
        retain_block(rt, ctx, weak);
        put(rt, frame.at(0x04u), block);
        release_block(rt, ctx, weak);
        give(ctx, word(rt, frame.at(0x04u)));
        if (given(ctx) == 0u) call(rt, ctx, kFreeText, {base, text});
        release_block(rt, ctx, weak);
        call(rt, ctx, kLink, {frame.at(0x04u), text, text});
        release_block(rt, ctx, weak);
    }
    const u32 record_base = word(rt, holder);
    give(ctx, record_base);
    call(rt, ctx, kCreate, {frame.at(0x08u), frame.at(0x00u), name, record_base == 0u ? 0u : record_base + 8u});
    release_block(rt, ctx, word(rt, frame.at(0x04u)));
    give(ctx, word(rt, frame.at(0x08u)));
    const u32 created_holder = word(rt, frame.at(0x0Cu));
    put(rt, out + 8u, word(rt, frame.at(0x08u)));
    if (created_holder != word(rt, out + 12u)) {
        retain_block(rt, ctx, created_holder);
        release_block(rt, ctx, word(rt, out + 12u));
        put(rt, out + 12u, created_holder);
    }
    release_block(rt, ctx, word(rt, frame.at(0x0Cu)));
}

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

GT_DECOMP(0x08963814u, gt::game::st_08963814::func_08963814, gt::ReturnKind::Word);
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
