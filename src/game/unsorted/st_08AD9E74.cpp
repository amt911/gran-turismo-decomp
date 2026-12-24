// Structured rewrites of functions from 08AD9E74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD9E74 {

using namespace gt::game::structured;

// Looks up the entry at `index` in the 0x08D405FC table (word at +0x28 entries, base at +0x24, 0x58 bytes each);
// answers the entry when in range and bit 0 of its word +0xC is set, otherwise 0 (logging when `complain` is set).
void func_08AD9E74(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 complain = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08D405FCu;
    if (static_cast<s32>(index) >= 0 && static_cast<s32>(index) < static_cast<s32>(word(rt, table + 0x28u))) {
        const u32 entry = word(rt, table + 0x24u) + index * 0x58u;
        if ((word(rt, entry + 0xCu) & 0x1u) != 0u) {
            give(ctx, entry);
            return;
        }
    }
    if (complain != 0u && (word(rt, 0x08CDFB3Cu) & 0x2u) != 0u)
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C90B68u, 0x6Cu, 0x08C90B74u, index, complain, argument(ctx, 6), argument(ctx, 7)});
    give(ctx, 0u);
}

// Looks up the object 0x08AD9E74 finds for (a0, 0x08C90CA0) and answers its base field +0x28 plus
// (field +0x3C + a1) modulo its size (+0x2C); 0 when there is no object.
void func_08ADAA34(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 offset = argument(ctx, 1);
    const u32 object = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90CA0u});
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const s32 position = signed_of(word(rt, object + 0x3Cu) + offset);
    const s32 size = signed_of(word(rt, object + 0x2Cu));
    give(ctx, word(rt, object + 0x28u) + static_cast<u32>(remainder(position, size)));
}

// Same lookup (0x08C90CCC) answering the smaller of (size - position modulo size) and (field +0x40 - a1); 0 when absent.
void func_08ADAB7C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 offset = argument(ctx, 1);
    const u32 object = call(rt, ctx, 0x08AD9E74u, {argument(ctx, 0), 0x08C90CCCu});
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const s32 position = signed_of(word(rt, object + 0x3Cu) + offset);
    const s32 size = signed_of(word(rt, object + 0x2Cu));
    const u32 until = word(rt, object + 0x40u) - offset;
    const u32 room = static_cast<u32>(size) - static_cast<u32>(remainder(position, size));
    give(ctx, room < until ? room : until);
}

// No arguments: runs 0x08AEB808, gets 0x08AD8C5C(0x08D40610, 0), runs 0x08AEB82C and answers the 0x08AD8C5C result.
void func_08ADB0D8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08AEB808u);
    const u32 result = call(rt, ctx, 0x08AD8C5Cu, {0x08D40610u, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    give(ctx, result);
}

// Looks up 0x08ADB278(a0, 0x08C90EA4); answers 0 when absent, else whether its word +0x198 is positive, calling
// 0x08AD96D8(a0) repeatedly while a1 is set and that word stays positive.
void func_08ADC27C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = argument(ctx, 0);
    const bool nonzero = argument(ctx, 1) != 0u;
    const u32 found = call(rt, ctx, 0x08ADB278u, {object, 0x08C90EA4u});
    if (found == 0u) {
        give(ctx, 0u);
        return;
    }
    for (;;) {
        const bool positive = static_cast<s32>(word(rt, found + 0x198u)) > 0;
        give(ctx, positive ? 1u : 0u);
        if (!(nonzero && positive)) return;
        call(rt, ctx, 0x08AD96D8u, {object});
    }
}

// Finds the entry 0x08ADBE98(self = a0, name = a1, 0) gives and applies 0x08ADCF48 to it with a2, a3, t0; -1 when absent.
void func_08ADD0AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    const u32 callee_t1 = argument(ctx, 5);
    const u32 callee_t2 = argument(ctx, 6);
    const u32 callee_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADBE98u, {self, name, 0u, second, third, callee_t1, callee_t2, callee_t3});
    u32 result = 0xFFFFFFFFu;
    if (found != 0u)
        result = call(rt, ctx, 0x08ADCF48u,
                      {found, given_high(ctx), first, second, third, callee_t1, callee_t2, callee_t3});
    give(ctx, result);
}

// a0..a3 and t0/t1: finds 0x08ADBE98(a0, a1, 0, a3); without one answers the pair at 0x08CB65D0. With one, optionally maps
// a2:a3 through 0x08ADCF48 (when t0), widens it with 0x08B6EE80, converts the object's word +0xC with 0x08B71CE0 and
// combines the pairs with 0x08B71720, answering that pair.
void func_08ADD1EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 value_lo = argument(ctx, 2);
    const u32 value_hi = argument(ctx, 3);
    const u32 transform = argument(ctx, 4);
    const u32 flags = argument(ctx, 5);
    const u32 callee_t2 = argument(ctx, 6);
    const u32 callee_t3 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    const u32 found = call(rt, ctx, 0x08ADBE98u, {object, name, 0u, value_hi, transform, flags, callee_t2, callee_t3});
    if (found == 0u) {
        give_pair(ctx, word(rt, 0x08CB65D0u), word(rt, 0x08CB65D4u));
        return;
    }
    const u32 field = word(rt, found + 0xCu);
    u32 lo = value_lo;
    u32 hi = value_hi;
    if (transform != 0u) {
        const u32 mapped = call(rt, ctx, 0x08ADCF48u, {found, name, value_lo, value_hi, flags, transform, callee_t2, callee_t3});
        lo = mapped;
        hi = static_cast<u32>(static_cast<s32>(mapped) >> 31);
    }
    const u64 widened = call_wide(rt, ctx, 0x08B6EE80u, {lo, hi, 0u, 0u, 0u, 0u, callee_t2, callee_t3});
    const u64 converted = call_wide(rt, ctx, 0x08B71CE0u, {field, 0u, 0u, 0u, 0u, 0u, callee_t2, callee_t3});
    call_wide(rt, ctx, 0x08B71720u,
              {static_cast<u32>(widened), static_cast<u32>(widened >> 32), static_cast<u32>(converted), static_cast<u32>(converted >> 32),
               0u, 0u, callee_t2, callee_t3});
}

} // namespace st_08AD9E74
} // namespace gt::game

GT_DECOMP(0x08AD9E74u, gt::game::st_08AD9E74::func_08AD9E74, gt::ReturnKind::Word);
GT_DECOMP(0x08ADAA34u, gt::game::st_08AD9E74::func_08ADAA34, gt::ReturnKind::Word);
GT_DECOMP(0x08ADAB7Cu, gt::game::st_08AD9E74::func_08ADAB7C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADB0D8u, gt::game::st_08AD9E74::func_08ADB0D8, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC27Cu, gt::game::st_08AD9E74::func_08ADC27C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADD0ACu, gt::game::st_08AD9E74::func_08ADD0AC, gt::ReturnKind::Word);
GT_DECOMP(0x08ADD1ECu, gt::game::st_08AD9E74::func_08ADD1EC, gt::ReturnKind::DoubleWord);
