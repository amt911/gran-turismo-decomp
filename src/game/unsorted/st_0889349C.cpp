// Structured rewrites of functions from 0889349C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889349C {

using namespace gt::game::structured;

// Calls the function pointer stored at self + 0x30 with the word at self + 0x34 as its only argument; v0 is 0 when there is none.
void func_0889349C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 method = word(rt, self + 0x30u);
    if (method == 0u) {
        give(ctx, 0u);
        return;
    }
    call_pointer(rt, ctx, method, {word(rt, self + 0x34u)});
}

// Returns word(rt, self) + (signed byte at word(rt, self)) * 0x26D0 + 0xFD8.
void func_08893768(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = word(rt, argument(ctx, 0));
    const s32 index = s8_at(rt, base);
    give(ctx, static_cast<u32>(static_cast<s32>(base) + index * 0x26D0 + 0xFD8));
}

// Copies the 64-bit value at self + 0x54 into a stack temporary and calls 0x088B160C with its address.
void func_0889496C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 low = word(rt, self + 0x54u);
    const u32 high = word(rt, self + 0x58u);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), high);
    call(rt, ctx, 0x088B160Cu, {frame.at(0u)});
}

// Byte-swaps the word value and stores it at +0x18 of the object at *holder after 0x08894B60 ran on it; nothing when *holder is null.
void func_08894E8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 swapped = __builtin_bswap32(value);
    const u32 object = word(rt, holder);
    give(ctx, object);
    if (object != 0u) {
        const u32 result = call(rt, ctx, 0x08894B60u, {object, value});
        put(rt, result + 0x18u, swapped);
    }
}

// Checks the byte-swapped magic 0x4D4E504C and the word 0x64 after it at the pointer from 0x08894B68; returns 1 when both match.
void func_08895580(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 p = call(rt, ctx, 0x08894B68u, {argument(ctx, 0)});
    u32 result = 0u;
    if (__builtin_bswap32(word(rt, p)) == 0x4D4E504Cu) {
        if (__builtin_bswap32(word(rt, p + 4u)) == 0x64u) result = 1u;
    }
    give(ctx, result);
}

// Sets byte +0xF0 to 1 and clears word +0xF4, then tail-calls 0x08895BFC (state +0xEC is zero) or 0x08894E24 (nonzero) with self + 0xB4.
void func_088963C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 state = word(rt, self + 0xECu);
    put8(rt, self + 0xF0u, 1u);
    put(rt, self + 0xF4u, 0u);
    give(ctx, 1u);
    tail_call(ctx, state != 0u ? 0x08894E24u : 0x08895BFCu, {self + 0xB4u});
}

// Copies the 64-bit value at self + 0x58 into a stack temporary and calls 0x088B160C with its address.
void func_0889658C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 low = word(rt, self + 0x58u);
    const u32 high = word(rt, self + 0x5Cu);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), high);
    call(rt, ctx, 0x088B160Cu, {frame.at(0u)});
}

// Clamps value to 0..0x64 (negative values become 0, values >= 0x65 become 0x64) and stores clamped + 1 as a byte at word(self) + 0xAD.
void func_088970EC(Runtime &rt, AllegrexContext &ctx) {
    const s32 value = signed_of(argument(ctx, 1));
    u32 clamped = 0x64u;
    if (value < 0x65) {
        clamped = value < 0 ? 0u : static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
    }
    const u32 target = word(rt, argument(ctx, 0));
    give(ctx, clamped + 1u);
    put8(rt, target + 0xADu, clamped + 1u);
}

// Sets this->vtable = 0x08CC20A8, calls virtual +4 on the objects at +0x38 and +0x30 and clears both fields, then tail-calls 0x088F897C(this).
void func_0889836C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, self + 0x38u);
        put(rt, self, 0x08CC20A8u);
        if (first != 0u) call_virtual(rt, ctx, first, 4u, {first});
        const u32 second = word(rt, self + 0x30u);
        put(rt, self + 0x38u, 0u);
        if (second != 0u) call_virtual(rt, ctx, second, 4u, {second});
        put(rt, self + 0x30u, 0u);
    }
    tail_call(ctx, 0x088F897Cu, {self});
}

// Calls 0x088F9190(this, _, x), then tail-calls virtual +0x24 of the object at this + 0x40 with (object, x); returns nothing when that is null.
void func_08898804(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 x = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088F9190u, {self, argument(ctx, 1), x});
    }
    const u32 object = word(rt, self + 0x40u);
    if (object == 0u) return;
    tail_call(ctx, word(rt, word(rt, object) + 0x24u), {object, x});
}

} // namespace st_0889349C
} // namespace gt::game

GT_DECOMP(0x0889349Cu, gt::game::st_0889349C::func_0889349C, gt::ReturnKind::Word);
GT_DECOMP(0x08893768u, gt::game::st_0889349C::func_08893768, gt::ReturnKind::Word);
GT_DECOMP(0x0889496Cu, gt::game::st_0889349C::func_0889496C, gt::ReturnKind::Word);
GT_DECOMP(0x08894E8Cu, gt::game::st_0889349C::func_08894E8C, gt::ReturnKind::Word);
GT_DECOMP(0x08895580u, gt::game::st_0889349C::func_08895580, gt::ReturnKind::Word);
GT_DECOMP(0x088963C4u, gt::game::st_0889349C::func_088963C4, gt::ReturnKind::Word);
GT_DECOMP(0x0889658Cu, gt::game::st_0889349C::func_0889658C, gt::ReturnKind::Word);
GT_DECOMP(0x088970ECu, gt::game::st_0889349C::func_088970EC, gt::ReturnKind::Word);
GT_DECOMP(0x0889836Cu, gt::game::st_0889349C::func_0889836C, gt::ReturnKind::Word);
GT_DECOMP(0x08898804u, gt::game::st_0889349C::func_08898804, gt::ReturnKind::Void);
