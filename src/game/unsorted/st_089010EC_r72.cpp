// Structured rewrites of functions from 089010EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089010EC_r72 {

using namespace gt::game::structured;

// a0 = object, f12/f13/f14 = three floats; gets three angles from 0x089010A0(object, 0) (third/second, second/first, third/first)
// and returns in f0 -second/first when 0 < first, second < 0, third >= 0, else second/first when first < 0, second > 0, third <= 0, else 0.
void func_089010EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    const float third = float_argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const float ratio_first = call_float(rt, ctx, 0x089010A0u, {object, 0u}, {third, second});
    const float ratio_second = call_float(rt, ctx, 0x089010A0u, {object, 0u}, {second, first});
    const float ratio_third = call_float(rt, ctx, 0x089010A0u, {object, 0u}, {third, first});
    float ratio = 0.0f;
    if (0.0f < ratio_first && ratio_second < 0.0f && 0.0f <= ratio_third) ratio = -ratio_second / ratio_first;
    else if (ratio_first < 0.0f && 0.0f < ratio_second && ratio_third <= 0.0f) ratio = ratio_second / ratio_first;
    give_float(ctx, ratio);
}

// a0 = object, a1 = delta: adds delta to the nonzero fields +0x14, +0x1C, +0x24 and +0xC, then calls 0x088FB578(field +0x14, delta)
// word(+0x10) times when that count is positive. v0 is the last field value checked or the call's last result.
void func_08901498(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 delta = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 value = word(rt, object + 0x14u);
    if (value != 0u) put(rt, object + 0x14u, value + delta);
    value = word(rt, object + 0x1Cu);
    if (value != 0u) put(rt, object + 0x1Cu, value + delta);
    value = word(rt, object + 0x24u);
    if (value != 0u) put(rt, object + 0x24u, value + delta);
    value = word(rt, object + 0x0Cu);
    if (value != 0u) put(rt, object + 0x0Cu, value + delta);
    const s32 count = s32_at(rt, object + 0x10u);
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    s32 done = 0;
    do {
        call(rt, ctx, 0x088FB578u, {word(rt, object + 0x14u), delta});
        ++done;
        // the loop test's slt result stays in v0 after the last call
        give(ctx, done < s32_at(rt, object + 0x10u) ? 1u : 0u);
    } while (done < s32_at(rt, object + 0x10u));
}

} // namespace st_089010EC_r72
} // namespace gt::game

GT_DECOMP(0x089010ECu, gt::game::st_089010EC_r72::func_089010EC, gt::ReturnKind::Float);
GT_DECOMP(0x08901498u, gt::game::st_089010EC_r72::func_08901498, gt::ReturnKind::Word);
