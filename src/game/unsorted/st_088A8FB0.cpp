// Structured rewrites of functions from 088A8FB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A8FB0 {

using namespace gt::game::structured;

// Asks the object at +0xC (a1 = the incoming a1, unchanged), or answers 0.0 without one.
void func_088A8FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    give_float(ctx, 0.0f);
    if (object == 0u) {
        give(ctx, object);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x08955978u, {object, argument(ctx, 1)});
}

// Asks the object at +0xC (a1 = the incoming a1, unchanged), or answers 0.0 without one.
void func_088A93B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    give_float(ctx, 0.0f);
    if (object == 0u) {
        give(ctx, object);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x089564FCu, {object, argument(ctx, 1)});
}

// Asks the object at +0xC (a1 = the incoming a1, unchanged), or answers 0.0 without one.
void func_088A93D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    give_float(ctx, 0.0f);
    if (object == 0u) {
        give(ctx, object);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x08955984u, {object, argument(ctx, 1)});
}

// Calls 0x088FACE8 on the object at self+0x1C with the rectangle at self+0 and the pair at self+0x10 / 0x14; when
// that second word is negative, 0x088FAB84 first computes the pair from the centre of the rectangle.
void func_088AB5D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), first = argument(ctx, 1), second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x70u);
    u32 flags = word(rt, self + 0x10u);
    u32 count = word(rt, self + 0x14u);
    const u32 object = word(rt, self + 0x1Cu);
    if (signed_of(count) < 0) {
        const float sum_x = float_at(rt, self) + float_at(rt, self + 8u);
        const float sum_y = float_at(rt, self + 4u) + float_at(rt, self + 0xCu);
        const float raised = float_at(rt, self + 0x18u) + 1.0f;
        put(rt, frame.at(0x48u), 0xFFFFFFFFu);
        put_float(rt, frame.at(8u), sum_x * 0.5f);
        put_float(rt, frame.at(0xCu), raised);
        put_float(rt, frame.at(0x10u), sum_y * 0.5f);
        put(rt, frame.at(0x44u), 0u);
        const u32 found = call(rt, ctx, 0x088FAB84u,
                               {object, frame.at(0x14u), frame.at(8u), argument(ctx, 3), flags, count});
        if (found == 0u) return;
        count = word(rt, frame.at(0x48u));
        flags = word(rt, frame.at(0x44u));
    }
    const float height = float_at(rt, self + 0xCu);
    const float x = float_at(rt, self);
    const float y = float_at(rt, self + 4u);
    const float width = float_at(rt, self + 8u);
    put(rt, frame.at(4u), count);
    put(rt, frame.at(0u), flags);
    call(rt, ctx, 0x088FACE8u, {object, frame.at(0u), first, second, flags, count}, {x, y, width, height});
}

} // namespace st_088A8FB0
} // namespace gt::game

GT_DECOMP(0x088A8FB0u, gt::game::st_088A8FB0::func_088A8FB0, gt::ReturnKind::Float);
GT_DECOMP(0x088A93B0u, gt::game::st_088A8FB0::func_088A93B0, gt::ReturnKind::Float);
GT_DECOMP(0x088A93D0u, gt::game::st_088A8FB0::func_088A93D0, gt::ReturnKind::Float);
GT_DECOMP(0x088AB5D0u, gt::game::st_088A8FB0::func_088AB5D0, gt::ReturnKind::Word);
