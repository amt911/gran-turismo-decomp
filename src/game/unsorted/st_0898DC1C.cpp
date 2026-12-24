// Structured rewrites of functions from 0898DC1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0898DC1C {

using namespace gt::game::structured;

// Eases the float at +0x4B8 towards the integer at +0x4BC, lays out (0x0898D9C0) and walks the entries from +0x220 to
// +0x224 (0x0898D9E8), accumulating the value of each entry whose span is in range, up to the limit f12.
// v0: the entry count if there are none, the last span byte when past the limit, else self + the end index.
void func_0898DC1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float limit = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const float current = float_at(rt, self + 0x4B8u);
    if (0.0f < current) {
        const float target = static_cast<float>(s32_at(rt, self + 0x4BCu));
        put_float(rt, self + 0x4B8u, current + (target - current) * 0.2f);
    }
    call(rt, ctx, 0x0898D9C0u, {self});
    const u32 global = word(rt, 0x08CF68E8u);
    const float base = float_at(rt, global + 0x68u);
    const float scale = float_at(rt, global + 0x24u);
    const float unit = psp_mul(base + 14.0f, scale);
    const float offset = psp_mul(base, scale);
    float cursor = (limit - psp_mul(unit, static_cast<float>(s32_at(rt, self + 0x4A8u)))) +
                   psp_mul(unit, float_at(rt, self + 0x4B8u) + 1.0f) + offset;
    const u32 first = word(rt, self + 0x220u);
    const u32 count = word(rt, self + 0x224u);
    put(rt, frame.at(0x0u), first);
    if (first == count) {
        give(ctx, count);
        return;
    }
    do {
        const u32 index = word(rt, frame.at(0x0u));
        const s32 span = s8_at(rt, self + index + 0x428u);
        const float width = psp_mul(unit, static_cast<float>(span));
        if (cursor <= -width) {
            const float position = cursor;
            cursor += width;
            call(rt, ctx, 0x0898D9E8u, {self, frame.at(0x0u), 0x80u, 1u}, {0.0f, position});
        } else {
            if (limit <= cursor) {  // NaN goes on, as the unordered `c.le` does
                give(ctx, static_cast<u32>(span));
                return;
            }
            call(rt, ctx, 0x08A4D738u, {word(rt, 0x08CF68E8u)}, {0.0f, cursor});
            const u32 value = call(rt, ctx, 0x0898DB58u, {self, word(rt, frame.at(0x0u))});
            const u32 accumulate = u8_at(rt, self + 0x4C0u);
            const float total = float_at(rt, self + 0x4B8u) + static_cast<float>(static_cast<s32>(value));
            const u32 entry = word(rt, frame.at(0x0u));
            put_float(rt, self + 0x4B8u, total);
            if (accumulate != 0u) put(rt, self + 0x4BCu, value + word(rt, self + 0x4BCu));
            cursor += psp_mul(unit, static_cast<float>(s8_at(rt, self + entry + 0x428u)));
            call(rt, ctx, 0x0898D9E8u, {self, frame.at(0x0u), 0x80u, 1u});
        }
    } while (word(rt, frame.at(0x0u)) != word(rt, self + 0x224u));
    give(ctx, word(rt, frame.at(0x0u)) + self);
}

// Computes the bounding size of a container (self = a0): walks the children from self[0xF4] (next by 0x08968A38), adds
// each accepted child's bounds and keeps the maxima; then adds the three special children self[0x120], [0x124], [0x128]
// plus self[0x134]/[0x138]; when either size is above zero calls 0x08A0D048 and 0x08966CF0(self, width, height).
void func_08992AA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const auto at = [&](u32 offset) { return frame.at(offset); };
    call(rt, ctx, 0x08A00AB0u);
    if (call(rt, ctx, 0x08968DE4u, {self}) == 0u) return;
    float max_y = 0.0f;
    float max_x = 0.0f;
    const auto add_bounds = [&](u32 slot) {
        const s32 sum_x = s32_at(rt, at(0xCu)) + s32_at(rt, at(0x10u));
        const s32 sum_y = s32_at(rt, at(0x14u)) + s32_at(rt, at(0x18u));
        const float x = static_cast<float>(sum_x) + float_at(rt, at(slot));
        const float y = static_cast<float>(sum_y) + float_at(rt, at(slot + 4u));
        put_float(rt, at(slot), x);
        put_float(rt, at(slot + 4u), y);
    };
    for (u32 child = word(rt, self + 0xF4u); child != 0u; child = call(rt, ctx, 0x08968A38u, {child})) {
        if (child == word(rt, self + 0x120u) || child == word(rt, self + 0x124u) || child == word(rt, self + 0x128u)) continue;
        if (call(rt, ctx, 0x08A00448u, {self, child}) == 0u) continue;
        call(rt, ctx, 0x0896B7ACu, {child, at(4u), at(8u)});
        call(rt, ctx, 0x08966B20u, {child, at(0xCu), at(0x10u), at(0x14u), at(0x18u)});
        add_bounds(4u);
        call(rt, ctx, 0x0896726Cu, {child, at(0u), at(1u)});
        const float x = float_at(rt, at(4u));
        const float y = float_at(rt, at(8u));
        if (max_x < x) max_x = x;
        if (max_y < y) max_y = y;
    }
    // The special child at self + field, when there is one and it is accepted: its bounds go to the pair at `slot`.
    const auto add_special = [&](u32 child, u32 field, u32 slot) {
        if (child == 0u || call(rt, ctx, 0x08A00448u, {self, child}) == 0u) return;
        call(rt, ctx, 0x0896B7ACu, {word(rt, self + field), at(slot), at(slot + 4u)});
        call(rt, ctx, 0x08966B20u, {word(rt, self + field), at(0xCu), at(0x10u), at(0x14u), at(0x18u)});
        add_bounds(slot);
    };
    u32 special = word(rt, self + 0x120u);
    put(rt, at(0x1Cu), 0u);
    put(rt, at(0x20u), 0u);
    add_special(special, 0x120u, 0x1Cu);
    special = word(rt, self + 0x124u);
    put(rt, at(0x24u), 0u);
    put(rt, at(0x28u), 0u);
    add_special(special, 0x124u, 0x24u);
    special = word(rt, self + 0x128u);
    put_float(rt, at(0x2Cu), 0.0f);
    put_float(rt, at(0x30u), 0.0f);
    add_special(special, 0x128u, 0x2Cu);
    const float third_x = float_at(rt, at(0x2Cu));
    const float third_y = float_at(rt, at(0x30u));
    const float first_x = float_at(rt, at(0x1Cu));
    const float second_x = float_at(rt, at(0x24u));
    const float wider = first_x < second_x ? second_x : first_x;
    const float first_y = float_at(rt, at(0x20u));
    const float taller = first_y < third_y ? third_y : first_y;
    put_float(rt, at(4u), wider);
    const float off_x = float_at(rt, self + 0x134u);
    const float off_y = float_at(rt, self + 0x138u);
    const float second_y = float_at(rt, at(0x28u));
    const float width = wider + (off_x + third_x);
    const float height = taller + (off_y + second_y);
    put_float(rt, at(4u), width);
    put_float(rt, at(8u), height);
    const float out_x = max_x < width ? width : max_x;
    const float out_y = max_y < height ? height : max_y;
    if (!(0.0f < out_x) && !(0.0f < out_y)) return;
    call(rt, ctx, 0x08A0D048u, {self, at(0xCu), at(0x10u), at(0x14u), at(0x18u)}, {wider, taller});
    const s32 sum_x = s32_at(rt, at(0xCu)) + s32_at(rt, at(0x10u));
    const s32 sum_y = s32_at(rt, at(0x14u)) + s32_at(rt, at(0x18u));
    call(rt, ctx, 0x08966CF0u, {self}, {out_x + static_cast<float>(sum_x), out_y + static_cast<float>(sum_y)});
}

} // namespace st_0898DC1C
} // namespace gt::game

GT_DECOMP(0x0898DC1Cu, gt::game::st_0898DC1C::func_0898DC1C, gt::ReturnKind::Word);
GT_DECOMP(0x08992AA4u, gt::game::st_0898DC1C::func_08992AA4, gt::ReturnKind::Word);
