// Structured rewrites of functions from 088676F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088676F0 {

using namespace gt::game::structured;

// (self): calls the virtual at +0x30 (with 0), +0x10 and +0 of the members at +0x1BC and +0x1C0, then tail-calls the
// +0x1C0 member's virtual at +0.
void func_08869148(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, self + 0x1BCu);
        (void)call_virtual(rt, ctx, first, 0x30u, {first, 0u});
        const u32 second = word(rt, self + 0x1C0u);
        (void)call_virtual(rt, ctx, second, 0x30u, {second, 0u});
        (void)call_virtual(rt, ctx, word(rt, self + 0x1BCu), 0x10u, {word(rt, self + 0x1BCu)});
        (void)call_virtual(rt, ctx, word(rt, self + 0x1C0u), 0x10u, {word(rt, self + 0x1C0u)});
        (void)call_virtual(rt, ctx, word(rt, self + 0x1BCu), 0u, {word(rt, self + 0x1BCu)});
        const u32 last = word(rt, self + 0x1C0u);
        const u32 target = word(rt, word(rt, last));
        give(ctx, target);
        tail_call(ctx, target, {last});
    }
}

// (self): 0x08869CCC(self, 0), 0x08869CE8(self, 0), then the block at word(self + 4) + 0x4238 is initialised
// (0x0886BFC0, 0x0886BF44) and stepped four times (0x0886B600).
void func_08869D70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    (void)call(rt, ctx, 0x08869CCCu, {self, 0u});
    (void)call(rt, ctx, 0x08869CE8u, {self, 0u});
    (void)call(rt, ctx, 0x0886BFC0u, {word(rt, self + 4u) + 0x4238u});
    (void)call(rt, ctx, 0x0886BF44u, {word(rt, self + 4u) + 0x4238u, 0u});
    for (u32 remaining = 4u; remaining != 0u; --remaining) (void)call(rt, ctx, 0x0886B600u);
}

// (self): stores the vtable word 0x08CBF680; a non-null helper at +8 gets its vtable's first method called with
// (helper, word(self + 4)), then +4 and +8 are cleared. v0 = the vtable when no helper is present.
void func_0886A2EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CBF680u);
    give(ctx, 0x08CBF680u);
    const u32 helper = word(rt, self + 8u);
    if (helper == 0u) return;
    (void)call_virtual(rt, ctx, helper, 0u, {helper, word(rt, self + 4u)});
    put(rt, self + 8u, 0u);
    put(rt, self + 4u, 0u);
}

// (self): stores the vtable word 0x08CBF680; a non-null helper at +8 gets its vtable's first method called with
// (helper, word(self + 4)), then +4 and +8 are cleared. v0 = the vtable when no helper is present.
void func_0886A348(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CBF680u);
    give(ctx, 0x08CBF680u);
    const u32 helper = word(rt, self + 8u);
    if (helper == 0u) return;
    (void)call_virtual(rt, ctx, helper, 0u, {helper, word(rt, self + 4u)});
    put(rt, self + 8u, 0u);
    put(rt, self + 4u, 0u);
}

// (self, source): passes a retained copy of the counted pair at *source to 0x0886BB40(base + 0x4238, ...) and releases it.
void func_0886A3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 base = word(rt, self + 4u);
    const u32 control = word(rt, source + 4u);
    put(rt, frame.at(4u), control);
    put(rt, frame.at(0u), word(rt, source));
    retain_block(rt, ctx, control);
    (void)call(rt, ctx, 0x0886BB40u, {base + 0x4238u, frame.at(0u), control});
    release_block(rt, ctx, word(rt, frame.at(4u)));
}

// (self, object): tail-calls the object's virtual at +0x20 with (object, self + 0x64); v0 is the vtable when object is null.
void func_0886A9E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    const u32 table = word(rt, object);
    const u32 target = word(rt, table + 0x20u);
    give(ctx, target);
    tail_call(ctx, target, {object, self + 0x64u});
}

// (self): tail-calls the virtual at +0x74 of the object at word(self + 4) with (word(table + 0x78)); v0 = table + 0x74 on return.
void func_0886B1AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = word(rt, self + 4u);
    const u32 target = word(rt, table + 0x74u);
    give(ctx, table + 0x74u);
    if (target == 0u) return;
    give(ctx, target);
    tail_call(ctx, target, {word(rt, table + 0x78u)});
}

// (self): under guest::heap_lock(0x08CE2E30) calls 0x08B1FBEC(0x08CE2E58 + 12 * word(0x08CE2E88), self), then unlocks.
void func_0886B5A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    constexpr u32 kRecord = 0x08CE2E30u;
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call(rt, ctx, guest::heap_lock, {kRecord});
        const u32 index = word(rt, 0x08CE2E88u);
        (void)call(rt, ctx, 0x08B1FBECu, {0x08CE2E58u + index * 12u, self});
        tail_call(ctx, guest::heap_unlock, {kRecord});
    }
}

} // namespace st_088676F0
} // namespace gt::game

GT_DECOMP(0x08869148u, gt::game::st_088676F0::func_08869148, gt::ReturnKind::Word);
GT_DECOMP(0x08869D70u, gt::game::st_088676F0::func_08869D70, gt::ReturnKind::Word);
GT_DECOMP(0x0886A2ECu, gt::game::st_088676F0::func_0886A2EC, gt::ReturnKind::Word);
GT_DECOMP(0x0886A348u, gt::game::st_088676F0::func_0886A348, gt::ReturnKind::Word);
GT_DECOMP(0x0886A3A4u, gt::game::st_088676F0::func_0886A3A4, gt::ReturnKind::Word);
GT_DECOMP(0x0886A9E0u, gt::game::st_088676F0::func_0886A9E0, gt::ReturnKind::Word);
GT_DECOMP(0x0886B1ACu, gt::game::st_088676F0::func_0886B1AC, gt::ReturnKind::Word);
GT_DECOMP(0x0886B5A4u, gt::game::st_088676F0::func_0886B5A4, gt::ReturnKind::Word);
