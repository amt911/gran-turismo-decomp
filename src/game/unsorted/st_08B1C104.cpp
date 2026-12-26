// Structured rewrites of functions from 08B1C104 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1C104 {

using namespace gt::game::structured;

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

namespace gt::game {

using namespace structured;
using namespace st_08B1C104;

// Sets bit (index & 31) of the word at ptr; returns 1 in v0.
GT_FUNCTION(0x08B1C104u, func_08B1C104, Word, (Game &game, u32 ptr, u32 index)) {
    const u32 bit = 1u << (index & 31u);
    const u32 value = word(game, ptr);
    put(game, ptr, bit | value);
    return 1u;
}

// Calls 0x08B1BE38 on a1, then 0x08B1C140(self, first_result); returns first_result when the second is nonzero, else -1.
GT_FUNCTION(0x08B1C158u, func_08B1C158, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 first_result = func_08B1BE38(game, a1);
    const u32 second = func_08B1C140(game, self, first_result);
    return second != 0u ? first_result : 0xFFFFFFFFu;
}

// When arg is nonzero, stores 0x08B1C1A4(self) at self+8 and 0x08B1C158(self, arg) at self+0xC.
GT_FUNCTION(0x08B1C218u, func_08B1C218, Void, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x10u);
    if (arg != 0u) {
        put(game, self + 8u, func_08B1C1A4(game, self, arg));
        put(game, self + 0xCu, func_08B1C158(game, self, arg));
    }
}

// Calls 0x08B1C2B4(self) and stores -1 at self+8 and self+4; returns -1.
GT_FUNCTION(0x08B1C2BCu, func_08B1C2BC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B1C2B4(game, self);
    put(game, self + 8u, 0xFFFFFFFFu);
    put(game, self + 4u, 0xFFFFFFFFu);
}

// Sets bit (index & 31) of the word at ptr; returns 1 in v0.
GT_FUNCTION(0x08B1C324u, func_08B1C324, Word, (Game &game, u32 ptr, u32 index)) {
    const u32 bit = 1u << (index & 31u);
    const u32 value = word(game, ptr);
    put(game, ptr, bit | value);
    return 1u;
}

// With priority 0xFFFF, tail-calls 0x08B1C548 (phase 1) or 0x08B1C7A8 (phase 0) with 0x08D68A30; otherwise returns 0xFFFF.
GT_FUNCTION(0x08B1C388u, func_08B1C388, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) func_08B1C548(game, 0x08D68A30u);
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) func_08B1C7A8(game, 0x08D68A30u);
}

// With priority 0xFFFF, tail-calls 0x08B1C548 (phase 1) or 0x08B1C7A8 (phase 0) with 0x08D68A50; otherwise returns 0xFFFF.
GT_FUNCTION(0x08B1C40Cu, func_08B1C40C, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) func_08B1C548(game, 0x08D68A50u);
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) func_08B1C7A8(game, 0x08D68A50u);
}

// With priority 0xFFFF, tail-calls 0x08B1C548 (phase 1) or 0x08B1C7A8 (phase 0) with 0x08D68A70; otherwise returns 0xFFFF.
GT_FUNCTION(0x08B1C4A4u, func_08B1C4A4, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) func_08B1C548(game, 0x08D68A70u);
        return;
    }
    if (phase != 0u) return;
    if (priority == 0xFFFFu) func_08B1C7A8(game, 0x08D68A70u);
}

// Calls 0x08B34D40(self+4); stores at self+0x10/0x14 a 64-bit amount (hi, lo): as it is when positive or hi==0&&lo!=0, else self-amount;
// calls 0x08B34D80(self+4); tail-calls 0x08B1C68C(self, a1, lo, hi).
GT_FUNCTION(0x08B1C820u, func_08B1C820, Void, (Game &game, u32 self, u32 arg1, u32 lo, u32 hi)) {
    Frame frame(game, 0x20u);
    func_08B34D40(game, self + 4u);
    bool subtract;
    if (signed_of(hi) > 0) subtract = false;
    else if (hi != 0u) subtract = true;
    else subtract = (lo == 0u);
    if (subtract) {
        const u32 low = word(game, self + 0x10u);
        const u32 high = word(game, self + 0x14u);
        const u32 difference = low - lo;
        const u32 borrow = low < difference ? 1u : 0u;
        lo = difference;
        hi = (high - hi) - borrow;
    }
    put(game, self + 0x10u, lo);
    put(game, self + 0x14u, hi);
    func_08B34D80(game, self + 4u);
    frame.close();
    func_08B1C68C(game, self, arg1, lo, hi);
}

// Variadic format wrapper: spills a2..t3 to a va_list at sp+0x28, calls 0x08B375C8(word(self), word(self+4), arg1, va_list),
// then 0x08B1CB80(self).
GT_FUNCTION(0x08B1CCC0u, func_08B1CCC0, Word, (Game &game, u32 self, u32 arg1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0x28u), a2);
    put(game, frame.at(0x2Cu), a3);
    put(game, frame.at(0x30u), a4);
    put(game, frame.at(0x34u), a5);
    put(game, frame.at(0x38u), a6);
    put(game, frame.at(0x3Cu), a7);
    put(game, frame.at(0u), frame.at(0x28u));
    gt_libc_vsnprintf(game, word(game, self), word(game, self + 4u), arg1, frame.at(0x28u));
    return func_08B1CB80(game, self);
}

// Variadic format wrapper: spills a2..t3 to a va_list at sp+0x28, calls 0x08B375C8(word(self)+word(self+8), word(self+4)-word(self+8),
// arg1, va_list), then 0x08B1CB80(self).
GT_FUNCTION(0x08B1CD20u, func_08B1CD20, Word, (Game &game, u32 self, u32 arg1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x40u);
    const u32 third = word(game, self + 8u);
    const u32 second = word(game, self + 4u);
    const u32 first = word(game, self);
    put(game, frame.at(0x28u), a2);
    put(game, frame.at(0x2Cu), a3);
    put(game, frame.at(0x30u), a4);
    put(game, frame.at(0x34u), a5);
    put(game, frame.at(0x38u), a6);
    put(game, frame.at(0x3Cu), a7);
    put(game, frame.at(0u), frame.at(0x28u));
    gt_libc_vsnprintf(game, first + third, second - third, arg1, frame.at(0x28u));
    return func_08B1CB80(game, self);
}

} // namespace gt::game

GT_DECOMP(0x08B1DEB4u, gt::game::st_08B1C104::func_08B1DEB4, gt::ReturnKind::Word);
