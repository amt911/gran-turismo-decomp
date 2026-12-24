// Structured rewrites of functions from 08AD9E74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD9E74 {

using namespace gt::game::structured;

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
        (void)call_full(rt, ctx, 0x08AD96D8u, {object}, {0.0f});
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

} // namespace st_08AD9E74
} // namespace gt::game

GT_DECOMP(0x08ADAA34u, gt::game::st_08AD9E74::func_08ADAA34, gt::ReturnKind::Word);
GT_DECOMP(0x08ADAB7Cu, gt::game::st_08AD9E74::func_08ADAB7C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADB0D8u, gt::game::st_08AD9E74::func_08ADB0D8, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC27Cu, gt::game::st_08AD9E74::func_08ADC27C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADD0ACu, gt::game::st_08AD9E74::func_08ADD0AC, gt::ReturnKind::Word);
