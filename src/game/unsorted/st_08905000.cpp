// Structured rewrites of functions from 08905000 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08905000 {

using namespace gt::game::structured;

// First entry (among the halfword count at +2) of the box object a0 whose 0x08909184 value for point a1 is >= 0, else -1.0f.
void func_08909348(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16, 0x0u}, {17, 0x4u}, {18, 0x8u}});
    const u32 bounds = argument(ctx, 0);
    const u32 point = argument(ctx, 1);
    const float px = float_at(rt, point);
    if (px < float_at(rt, bounds + 0x28u)) {
        give_float(ctx, -1.0f);
        return;
    }
    const float py = float_at(rt, point + 4u);
    if (py < float_at(rt, bounds + 0x2Cu)) {
        give_float(ctx, -1.0f);
        return;
    }
    const float pz = float_at(rt, point + 8u);
    if (pz < float_at(rt, bounds + 0x30u)) {
        give_float(ctx, -1.0f);
        return;
    }
    if (float_at(rt, bounds + 0x34u) < px) {
        give_float(ctx, -1.0f);
        return;
    }
    if (float_at(rt, bounds + 0x38u) < py) {
        give_float(ctx, -1.0f);
        return;
    }
    if (float_at(rt, bounds + 0x3Cu) < pz) {
        give_float(ctx, -1.0f);
        return;
    }
    const u32 count = u16_at(rt, bounds + 2u);
    if (count == 0u) {
        give(ctx, count);
        give_float(ctx, -1.0f);
        return;
    }
    s32 index = 0;
    do {
        const u32 list = word(rt, bounds + 0x1Cu);
        const u32 item = word(rt, word(rt, bounds + 0x20u) + static_cast<u32>(index) * 4u);
        const float distance = call_float(rt, ctx, 0x08909184u, {item, point, list});
        ++index;
        if (0.0f <= distance) return;
    } while (index < signed_of(u16_at(rt, bounds + 2u)));
    give(ctx, 0u);  // the failed `index < count` test
    give_float(ctx, -1.0f);
}

} // namespace st_08905000
} // namespace gt::game

GT_DECOMP(0x08909348u, gt::game::st_08905000::func_08909348, gt::ReturnKind::Float);
