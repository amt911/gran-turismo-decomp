// Structured rewrites of functions from 088676F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088676F0_r149 {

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
    put(rt, frame.at(0x84u), voices);
    put(rt, frame.at(0x88u), skip);
    const u32 base = call(rt, ctx, 0x08893788u, {self + 0x600u});
    u32 begin = word(rt, list);
    const u32 end = word(rt, list + 4u);
    put(rt, frame.at(0x80u), end);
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

// (self): when 0x0886A9A0(self, 5) is non-zero, resets member(+0x70)+0x14 through 0x0886F884 and 0x0886AA0C(self, 5);
// then tail-calls 0x08871568(member(+0x70), 0.0, 0.0, 0.0).
void func_0886E088(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        if (call(rt, ctx, 0x0886A9A0u, {self, 5u}) != 0u) {
            call(rt, ctx, 0x0886F884u, {word(rt, self + 0x70u) + 0x14u});
            call(rt, ctx, 0x0886AA0Cu, {self, 5u});
        }
    }
    call_full(rt, ctx, 0x08871568u, {word(rt, self + 0x70u)}, {0.0f, 0.0f, 0.0f});
    tail_call(ctx, 0x08871568u, {word(rt, self + 0x70u)});
}

// Rotates the object at self+0xC by three angles in degrees (f13, then f14, then f12) and puts back its four floats at +0x30.
void func_0887051C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float angle_12 = float_argument(ctx, 0);
    const float angle_13 = float_argument(ctx, 1);
    const float angle_14 = float_argument(ctx, 2);
    const float radians_per_degree = float_of(0x3C8EFA35u);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, self + 0xCu);
    const u32 x = word(rt, object + 0x30u);
    const u32 y = word(rt, object + 0x34u);
    const u32 z = word(rt, object + 0x38u);
    const u32 w = word(rt, object + 0x3Cu);
    put(rt, frame.at(0u), x);
    put(rt, frame.at(4u), y);
    put(rt, frame.at(8u), z);
    call(rt, ctx, 0x08B4F174u, {object}, {angle_13 * radians_per_degree});
    put(rt, frame.at(0xCu), w);
    call(rt, ctx, 0x08B4F47Cu, {word(rt, self + 0xCu)}, {angle_14 * radians_per_degree});
    call(rt, ctx, 0x08B4F2E4u, {word(rt, self + 0xCu)}, {angle_12 * radians_per_degree});
    const u32 target = word(rt, self + 0xCu);
    put(rt, target + 0x30u, word(rt, frame.at(0u)));
    put(rt, target + 0x34u, word(rt, frame.at(4u)));
    put(rt, target + 0x38u, word(rt, frame.at(8u)));
    put(rt, target + 0x3Cu, word(rt, frame.at(0xCu)));
    give(ctx, target);
}

// Passes three sums of floats of the object at self+0xC, each converted by 0x08B70F28, to 0x08B96B54 on the output (a1) under
// the keys 0x08C9F858, 0x08C9F868 and 0x08C9F878.
void func_08871614(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    u32 low = 0u;
    u32 high = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 source = word(rt, self + 0xCu);
        const float x = float_at(rt, source + 4u) + float_at(rt, source + 0x1Cu);
        const float y = float_at(rt, source + 0x28u) + float_at(rt, source + 0x40u);
        const float z = float_at(rt, source + 0x4Cu) + float_at(rt, source + 0x64u);
        const GuestResult first = call_full(rt, ctx, 0x08B70F28u, {}, {x});
        call(rt, ctx, 0x08B96B54u, {output, 0x08C9F858u, first.v0, first.v1});
        const GuestResult second = call_full(rt, ctx, 0x08B70F28u, {}, {y});
        call(rt, ctx, 0x08B96B54u, {output, 0x08C9F868u, second.v0, second.v1});
        const GuestResult third = call_full(rt, ctx, 0x08B70F28u, {}, {z});
        low = third.v0;
        high = third.v1;
    }
    tail_call(ctx, 0x08B96B54u, {output, 0x08C9F878u, low, high});
}

// Resets `self` (a0): sets the vtable 0x08CBFA98, calls 0x088740A8(self[0xC]), calls virtual slot 0 with
// (object, self[0xC]) for the object at self[0x10] and clears both fields, then sets the vtable 0x08CBF428.
void func_088742C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    put(rt, self, 0x08CBFA98u);
    call(rt, ctx, 0x088740A8u, {word(rt, self + 0xCu)});
    const u32 object = word(rt, self + 0x10u);
    if (object != 0u) {
        call_virtual(rt, ctx, object, 0u, {object, word(rt, self + 0xCu)});
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
    }
    give(ctx, 0x08CBF428u);
    put(rt, self, 0x08CBF428u);
}

} // namespace st_088676F0_r149
} // namespace gt::game

GT_DECOMP(0x088676F0u, gt::game::st_088676F0_r149::func_088676F0, gt::ReturnKind::Void);
GT_DECOMP(0x0886E088u, gt::game::st_088676F0_r149::func_0886E088, gt::ReturnKind::Word);
GT_DECOMP(0x0887051Cu, gt::game::st_088676F0_r149::func_0887051C, gt::ReturnKind::Word);
GT_DECOMP(0x08871614u, gt::game::st_088676F0_r149::func_08871614, gt::ReturnKind::Word);
GT_DECOMP(0x088742C8u, gt::game::st_088676F0_r149::func_088742C8, gt::ReturnKind::Word);
