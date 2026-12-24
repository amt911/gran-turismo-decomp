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

} // namespace st_0898DC1C
} // namespace gt::game

GT_DECOMP(0x0898DC1Cu, gt::game::st_0898DC1C::func_0898DC1C, gt::ReturnKind::Word);
