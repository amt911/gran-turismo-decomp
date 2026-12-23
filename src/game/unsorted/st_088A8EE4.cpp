// Structured rewrites of functions from 088A8EE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A8EE4 {

using namespace gt::game::structured;

// Asks the object at +0xC (a1 = 0), or answers 0.0 without one.
void func_088A8EE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x089558C8u, {object, 0u});
}

// Asks the object at +0xC with a zero float argument, or answers 0.0 without one.
void func_088A8F08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    call_float(rt, ctx, 0x089559D0u, {object, 0u}, {0.0f});
    tail_call(ctx, 0x089559D0u, {object, 0u});
}

// Asks the object at +0xC (a1 = 0), or answers 0.0 without one.
void func_088A8F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x0895596Cu, {object, 0u});
}

// Asks the object at +0xC (a1 = 0), or answers 0.0 without one.
void func_088A8F90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x08955960u, {object, 0u});
}

// Asks the object at +0xC (a1 = 0), or answers 0.0 without one.
void func_088A8FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x08955978u, {object, 0u});
}

// Asks the object at +0xC (a1 = 0), or answers 0.0 without one.
void func_088A902C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x08955334u, {object, 0u});
}

// Forwards to the object at +0xC when there is one; otherwise answers 1.
void func_088A9180(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 1u);
        return;
    }
    tail_call(ctx, 0x0895534Cu, {object});
}

// Forwards to the object at +0xC when there is one; otherwise answers 1.
void func_088A91D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 1u);
        return;
    }
    tail_call(ctx, 0x08955540u, {object});
}

// Asks the object at +0xC (a1 = 0), or answers 0.0 without one.
void func_088A93B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x089564FCu, {object, 0u});
}

// Asks the object at +0xC (a1 = 0), or answers 0.0 without one.
void func_088A93D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x08955984u, {object, 0u});
}

// Asks the object at +0xC (a1 = 0), or answers 0.0 without one.
void func_088A93F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x08946688u, {object, 0u});
}

} // namespace st_088A8EE4
} // namespace gt::game

GT_DECOMP(0x088A8EE4u, gt::game::st_088A8EE4::func_088A8EE4, gt::ReturnKind::Float);
GT_DECOMP(0x088A8F08u, gt::game::st_088A8EE4::func_088A8F08, gt::ReturnKind::Float);
GT_DECOMP(0x088A8F70u, gt::game::st_088A8EE4::func_088A8F70, gt::ReturnKind::Float);
GT_DECOMP(0x088A8F90u, gt::game::st_088A8EE4::func_088A8F90, gt::ReturnKind::Float);
GT_DECOMP(0x088A8FB0u, gt::game::st_088A8EE4::func_088A8FB0, gt::ReturnKind::Float);
GT_DECOMP(0x088A902Cu, gt::game::st_088A8EE4::func_088A902C, gt::ReturnKind::Float);
GT_DECOMP(0x088A9180u, gt::game::st_088A8EE4::func_088A9180, gt::ReturnKind::Word);
GT_DECOMP(0x088A91D4u, gt::game::st_088A8EE4::func_088A91D4, gt::ReturnKind::Word);
GT_DECOMP(0x088A93B0u, gt::game::st_088A8EE4::func_088A93B0, gt::ReturnKind::Float);
GT_DECOMP(0x088A93D0u, gt::game::st_088A8EE4::func_088A93D0, gt::ReturnKind::Float);
GT_DECOMP(0x088A93F0u, gt::game::st_088A8EE4::func_088A93F0, gt::ReturnKind::Float);
