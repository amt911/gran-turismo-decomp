// Structured rewrites of functions from 088A2BF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A2BF8 {

using namespace gt::game::structured;

namespace {

// Tail call with float arguments (tail_call passes only the integer argument registers; the callee reads its floats from f12+).
static void tail_call_float_r2156(AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                                  std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float value : floats) {
        if (reg <= 19u) ctx.fpr[reg++] = value;
    }
    tail_call(ctx, address, arguments);
}

} // namespace

// Destructor of the object at a0: sets vtable 0x08CC27E8, frees the byte array at +0xC (0x08B61FC0), destroys the object at
// +8 through virtual slot 4, destroys the items at +4 from the last to the first through virtual slot 0, frees the item
// block (0x08B61FC0), and sets vtable 0x08CC2990 (returned in v0).
void func_088A2FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 8u}, {31u, 0xCu}, {17u, 4u}, {16u, 0u}});
    put(rt, self, 0x08CC27E8u);
    const u32 bytes = word(rt, self + 0xCu);
    if (bytes != 0u) call(rt, ctx, 0x08B61FC0u, {bytes});
    const u32 member = word(rt, self + 8u);
    if (member != 0u) call_virtual(rt, ctx, member, 4u, {member});
    const u32 head = word(rt, self + 4u);
    if (head != 0u) {
        const u32 count = word(rt, head - 4u);
        const u32 end = head + count * 0x7Cu;
        u32 item = end - 0x7Cu;
        if (head != end) {
            for (;;) {
                call_virtual(rt, ctx, item, 0u, {item});
                if (word(rt, self + 4u) == item) break;
                item -= 0x7Cu;
            }
        }
        call(rt, ctx, 0x08B61FC0u, {item - 4u});
    }
    put(rt, self, 0x08CC2990u);
    give(ctx, 0x08CC2990u);
}

// `holder` (a0) points to the owner word; takes the level record owner+0x38+384*(s8)(owner+8) through 0x08932558 and
// tail-calls 0x08930A9C(level id, owner, a1, a2).
void func_088A60E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 arg_a1 = argument(ctx, 1);
    const u32 arg_a2 = argument(ctx, 2);
    const u32 owner = word(rt, holder);
    const s32 level = s8_at(rt, owner + 8u);
    const u32 record = owner + static_cast<u32>(level) * 384u + 0x38u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        const u32 level_id = call(rt, ctx, 0x08932558u, {record});
        tail_call(ctx, 0x08930A9Cu, {level_id, owner, arg_a1, arg_a2});
    }
}

// Tails to 0x08957930(object, self, f12 = self[0x34]) where object = self[0xC]; without one returns self[0xC] in v0
// and 0.0 in f0.
void func_088A9060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0xCu);
    give_float(ctx, 0.0f);
    if (object == 0u) {
        give(ctx, object);
        return;
    }
    tail_call_float_r2156(ctx, 0x08957930u, {object, self}, {float_at(rt, self + 0x34u)});
}

} // namespace st_088A2BF8
} // namespace gt::game

GT_DECOMP(0x088A2FA4u, gt::game::st_088A2BF8::func_088A2FA4, gt::ReturnKind::Word);
GT_DECOMP(0x088A60E8u, gt::game::st_088A2BF8::func_088A60E8, gt::ReturnKind::Word);
GT_DECOMP(0x088A9060u, gt::game::st_088A2BF8::func_088A9060, gt::ReturnKind::Float);
