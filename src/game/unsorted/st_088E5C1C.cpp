// Structured rewrites of functions from 088E5C1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E5C1C {

using namespace gt::game::structured;

// Forwards to the handler at +8 with the id at +4; returns -1 when there is no handler.
void func_088E70C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 8u);
    if (object == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    tail_call(ctx, 0x088DB6E4u, {object, word(rt, self + 4u)});
}

// Forwards to the handler at +8 with the id at +4; returns -1 when there is no handler.
void func_088E7154(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 8u);
    if (object == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    tail_call(ctx, 0x088DA1C8u, {object, word(rt, self + 4u)});
}

// Forwards to the handler at +8 with the id at +4; returns 0 when there is no handler.
void func_088E7260(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 8u);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    tail_call(ctx, 0x088DF160u, {object, word(rt, self + 4u)});
}

// Forwards to the handler at +8 with the id at +4; returns -1 when there is no handler.
void func_088E7544(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 8u);
    if (object == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    tail_call(ctx, 0x088DC858u, {object, word(rt, self + 4u)});
}

// Returns 0 when both +0x4 and +0x2C4 of the object are 3, else 1.
void func_088E7F6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 result = 0u;
    if (word(rt, self + 4u) != 3u || word(rt, self + 0x2C4u) != 3u) result = 1u;
    give(ctx, result);
}

} // namespace st_088E5C1C
} // namespace gt::game

GT_DECOMP(0x088E70C0u, gt::game::st_088E5C1C::func_088E70C0, gt::ReturnKind::Word);
GT_DECOMP(0x088E7154u, gt::game::st_088E5C1C::func_088E7154, gt::ReturnKind::Word);
GT_DECOMP(0x088E7260u, gt::game::st_088E5C1C::func_088E7260, gt::ReturnKind::Word);
GT_DECOMP(0x088E7544u, gt::game::st_088E5C1C::func_088E7544, gt::ReturnKind::Word);
GT_DECOMP(0x088E7F6Cu, gt::game::st_088E5C1C::func_088E7F6C, gt::ReturnKind::Word);
