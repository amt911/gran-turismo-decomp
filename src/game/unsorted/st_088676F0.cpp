// Structured rewrites of functions from 088676F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088676F0 {

using namespace gt::game::structured;

// (self, unused, list, counter, voices, skip): per-item voice weights of a sound mixer update; moves each voice float toward
// the item's clamped weight, bumps *voices and starts new voices (0x088DA588/0x08892F74/0x08892FE4/0x088A3BD0) while they last.
void func_088676F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = argument(ctx, 2);
    const u32 counter = argument(ctx, 3);
    const u32 voices = argument(ctx, 4);
    const u32 skip = argument(ctx, 5);
    GuestFrame frame(ctx, 0xD0u);
    const u32 base = call(rt, ctx, 0x08893788u, {self + 0x600u});
    u32 begin = word(rt, list);
    const u32 end = word(rt, list + 4u);
    if (end == begin) return;
    s32 processed = 0;
    for (u32 item = begin; item != end; item += 8u) {
        const s32 remaining = (signed_of(end - begin) >> 3) - processed;
        const float value = float_at(rt, item);
        const u32 payload = word(rt, item + 4u);
        float weight = (std::fabs(value) - 100.0f) * -0.01f + 1.0f;
        if (weight < 0.0f) {
            weight = 0.0f;
        } else if (weight > 1.0f) {
            weight = 1.0f;
        }
        if (remaining >= 2) weight *= 0.4f;
        if (remaining >= 4) weight = 0.0f;
        const u32 voice = self + payload * 4u;
        const float current = float_at(rt, voice + 0x4260u);
        put_float(rt, voice + 0x4260u, current + (weight - current) * 0.08f);
        put(rt, voices, word(rt, voices) + 1u);
        const float level = float_at(rt, voice + 0x4260u);
        ++processed;
        if (level <= 0.0f) continue;
        if (s32_at(rt, counter) >= 6) continue;
        if (remaining >= 5) continue;
        const u32 object = call(rt, ctx, 0x088DA588u, {word(rt, self + 0x5ACu), payload});
        if (object == 0u) continue;
        const u32 slot = word(rt, counter);
        put_float(rt, base + slot * 4u + 0x22C4u, float_at(rt, voice + 0x4260u));
        put(rt, base + slot * 4u + 0x22F4u, payload);
        const u32 opening = call_virtual(rt, ctx, object, 0x50u, {object});
        (void)call(rt, ctx, 0x08892F74u, {base, word(rt, counter), opening});
        const u32 closing = call_virtual(rt, ctx, object, 0x54u, {object});
        (void)call(rt, ctx, 0x08892FE4u, {base, word(rt, counter), closing});
        const u32 record = call(rt, ctx, 0x088DCD28u, {word(rt, self + 0x5ACu), payload});
        if (record != 0u && payload != skip) {
            (void)call(rt, ctx, 0x088A3BD0u, {record, frame.at(0u), frame.at(0x40u)});
            const u32 index = word(rt, counter);
            put_float(rt, base + index * 4u + 0x2644u, float_at(rt, frame.at(0x18u)));
            put_float(rt, base + index * 4u + 0x265Cu, float_at(rt, frame.at(0x1Cu)));
            put_float(rt, base + index * 4u + 0x2674u, float_at(rt, frame.at(0x14u)));
            put(rt, counter, index + 1u);
        } else {
            const u32 index = word(rt, counter);
            put(rt, base + index * 4u + 0x2644u, 0u);
            put(rt, base + index * 4u + 0x265Cu, 0u);
            put(rt, base + index * 4u + 0x2674u, 0u);
        }
    }
}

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

// (self): initialises the sub-object at +0x4238 (0x0886BFC0, vtable word 0x08CBF6E8 at +0x4240, 0x0886D88C) and +0x4210
// (0x08B28DC4); tail-calls 0x08875138(self + 8).
void func_0886A804(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        (void)call(rt, ctx, 0x0886BFC0u, {self + 0x4238u});
        put(rt, self + 0x4240u, 0x08CBF6E8u);
        (void)call(rt, ctx, 0x0886D88Cu, {self + 0x4238u});
        (void)call(rt, ctx, 0x08B28DC4u, {self + 0x4210u});
        tail_call(ctx, 0x08875138u, {self + 8u});
    }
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

GT_DECOMP(0x088676F0u, gt::game::st_088676F0::func_088676F0, gt::ReturnKind::Void);
GT_DECOMP(0x08869148u, gt::game::st_088676F0::func_08869148, gt::ReturnKind::Word);
GT_DECOMP(0x08869D70u, gt::game::st_088676F0::func_08869D70, gt::ReturnKind::Word);
GT_DECOMP(0x0886A2ECu, gt::game::st_088676F0::func_0886A2EC, gt::ReturnKind::Word);
GT_DECOMP(0x0886A348u, gt::game::st_088676F0::func_0886A348, gt::ReturnKind::Word);
GT_DECOMP(0x0886A3A4u, gt::game::st_088676F0::func_0886A3A4, gt::ReturnKind::Word);
GT_DECOMP(0x0886A804u, gt::game::st_088676F0::func_0886A804, gt::ReturnKind::Word);
GT_DECOMP(0x0886A9E0u, gt::game::st_088676F0::func_0886A9E0, gt::ReturnKind::Word);
GT_DECOMP(0x0886B1ACu, gt::game::st_088676F0::func_0886B1AC, gt::ReturnKind::Word);
GT_DECOMP(0x0886B5A4u, gt::game::st_088676F0::func_0886B5A4, gt::ReturnKind::Word);
