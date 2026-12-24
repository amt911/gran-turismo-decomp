// Structured rewrites of functions from 08B1C104 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1C104 {

using namespace gt::game::structured;

// Sets bit (index & 31) of the word at ptr; returns 1 in v0.
void func_08B1C104(Runtime &rt, AllegrexContext &ctx) {
    const u32 ptr = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 bit = 1u << (index & 31u);
    const u32 value = word(rt, ptr);
    put(rt, ptr, bit | value);
    give(ctx, 1u);
}

// Calls 0x08B1BE38 on a1, then 0x08B1C140(self, first_result); returns first_result when the second is nonzero, else -1.
void func_08B1C158(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first_result = call(rt, ctx, 0x08B1BE38u, {argument(ctx, 1)});
    const u32 second = call(rt, ctx, 0x08B1C140u, {self, first_result});
    give(ctx, second != 0u ? first_result : 0xFFFFFFFFu);
}

// When arg is nonzero, stores 0x08B1C1A4(self) at self+8 and 0x08B1C158(self, arg) at self+0xC.
void func_08B1C218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (arg != 0u) {
        put(rt, self + 8u, call(rt, ctx, 0x08B1C1A4u, {self}));
        put(rt, self + 0xCu, call(rt, ctx, 0x08B1C158u, {self, arg}));
    }
}

// Calls 0x08B1C2B4(self) and stores -1 at self+8 and self+4; returns -1.
void func_08B1C2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B1C2B4u, {self});
    put(rt, self + 8u, 0xFFFFFFFFu);
    put(rt, self + 4u, 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
}

// Sets bit (index & 31) of the word at ptr; returns 1 in v0.
void func_08B1C324(Runtime &rt, AllegrexContext &ctx) {
    const u32 ptr = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 bit = 1u << (index & 31u);
    const u32 value = word(rt, ptr);
    put(rt, ptr, bit | value);
    give(ctx, 1u);
}

// With priority 0xFFFF, tail-calls 0x08B1C548 (phase 1) or 0x08B1C7A8 (phase 0) with 0x08D68A30; otherwise returns 0xFFFF.
void func_08B1C388(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B1C548u, {0x08D68A30u});
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) tail_call(ctx, 0x08B1C7A8u, {0x08D68A30u});
}

// With priority 0xFFFF, tail-calls 0x08B1C548 (phase 1) or 0x08B1C7A8 (phase 0) with 0x08D68A50; otherwise returns 0xFFFF.
void func_08B1C40C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B1C548u, {0x08D68A50u});
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) tail_call(ctx, 0x08B1C7A8u, {0x08D68A50u});
}

// With priority 0xFFFF, tail-calls 0x08B1C548 (phase 1) or 0x08B1C7A8 (phase 0) with 0x08D68A70; otherwise returns 0xFFFF.
void func_08B1C4A4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B1C548u, {0x08D68A70u});
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) tail_call(ctx, 0x08B1C7A8u, {0x08D68A70u});
}

// Calls 0x08B34D40(self+4); stores at self+0x10/0x14 a 64-bit amount (hi, lo): as it is when positive or hi==0&&lo!=0, else self-amount;
// calls 0x08B34D80(self+4); tail-calls 0x08B1C68C(self, a1, lo, hi).
void func_08B1C820(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    u32 lo = argument(ctx, 2);
    u32 hi = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B34D40u, {self + 4u});
    bool subtract;
    if (signed_of(hi) > 0) subtract = false;
    else if (hi != 0u) subtract = true;
    else subtract = (lo == 0u);
    if (subtract) {
        const u32 low = word(rt, self + 0x10u);
        const u32 high = word(rt, self + 0x14u);
        const u32 difference = low - lo;
        const u32 borrow = low < difference ? 1u : 0u;
        lo = difference;
        hi = (high - hi) - borrow;
    }
    put(rt, self + 0x10u, lo);
    put(rt, self + 0x14u, hi);
    call(rt, ctx, 0x08B34D80u, {self + 4u});
    tail_call(ctx, 0x08B1C68Cu, {self, arg1, lo, hi});
}

// Variadic format wrapper: spills a2..t3 to a va_list at sp+0x28, calls 0x08B375C8(word(self), word(self+4), arg1, va_list),
// then 0x08B1CB80(self).
void func_08B1CCC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x28u), argument(ctx, 2));
    put(rt, frame.at(0x2Cu), argument(ctx, 3));
    put(rt, frame.at(0x30u), argument(ctx, 4));
    put(rt, frame.at(0x34u), argument(ctx, 5));
    put(rt, frame.at(0x38u), argument(ctx, 6));
    put(rt, frame.at(0x3Cu), argument(ctx, 7));
    put(rt, frame.at(0u), frame.at(0x28u));
    call(rt, ctx, 0x08B375C8u, {word(rt, self), word(rt, self + 4u), arg1, frame.at(0x28u)});
    call(rt, ctx, 0x08B1CB80u, {self});
}

// Variadic format wrapper: spills a2..t3 to a va_list at sp+0x28, calls 0x08B375C8(word(self)+word(self+8), word(self+4)-word(self+8),
// arg1, va_list), then 0x08B1CB80(self).
void func_08B1CD20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 third = word(rt, self + 8u);
    const u32 second = word(rt, self + 4u);
    const u32 first = word(rt, self);
    put(rt, frame.at(0x28u), argument(ctx, 2));
    put(rt, frame.at(0x2Cu), argument(ctx, 3));
    put(rt, frame.at(0x30u), argument(ctx, 4));
    put(rt, frame.at(0x34u), argument(ctx, 5));
    put(rt, frame.at(0x38u), argument(ctx, 6));
    put(rt, frame.at(0x3Cu), argument(ctx, 7));
    put(rt, frame.at(0u), frame.at(0x28u));
    call(rt, ctx, 0x08B375C8u, {first + third, second - third, arg1, frame.at(0x28u)});
    call(rt, ctx, 0x08B1CB80u, {self});
}

// Looks up the first path segment (up to the first '/') in the list at scope+0xC via 0x08B7B8C4; returns the entry,
// recurses on the rest after a '/', or returns 0.
void func_08B1DEB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 scope = argument(ctx, 0);
    const u32 path = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    u32 result = 0u;
    const u32 slash = call(rt, ctx, 0x08B35ED0u, {path, 0x2Fu});
    const u32 length = slash - path;
    if (length < 0x40u) {
        call(rt, ctx, 0x08B7C830u, {frame.at(0u), path, length});
        u32 entry = word(rt, scope + 0xCu);
        put8(rt, frame.at(0u) + length, 0u);
        while (entry != 0u) {
            const s32 order = signed_of(call(rt, ctx, 0x08B7B8C4u, {frame.at(0u), word(rt, entry + 4u)}));
            if (order > 0) {
                entry = word(rt, entry + 0x14u);
                continue;
            }
            if (order != 0) {
                entry = 0u;
                break;
            }
            if (s8_at(rt, slash) == 0x2Fu) {
                entry = call(rt, ctx, 0x08B1DEB4u, {entry, slash + 1u});
            }
            break;
        }
        result = entry;
    }
    give(ctx, result);
}

} // namespace st_08B1C104
} // namespace gt::game

GT_DECOMP(0x08B1C104u, gt::game::st_08B1C104::func_08B1C104, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C158u, gt::game::st_08B1C104::func_08B1C158, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C218u, gt::game::st_08B1C104::func_08B1C218, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C2BCu, gt::game::st_08B1C104::func_08B1C2BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C324u, gt::game::st_08B1C104::func_08B1C324, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C388u, gt::game::st_08B1C104::func_08B1C388, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C40Cu, gt::game::st_08B1C104::func_08B1C40C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C4A4u, gt::game::st_08B1C104::func_08B1C4A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C820u, gt::game::st_08B1C104::func_08B1C820, gt::ReturnKind::Word);
GT_DECOMP(0x08B1CCC0u, gt::game::st_08B1C104::func_08B1CCC0, gt::ReturnKind::Word);
GT_DECOMP(0x08B1CD20u, gt::game::st_08B1C104::func_08B1CD20, gt::ReturnKind::Word);
GT_DECOMP(0x08B1DEB4u, gt::game::st_08B1C104::func_08B1DEB4, gt::ReturnKind::Word);
