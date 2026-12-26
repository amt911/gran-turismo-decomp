// Structured rewrites of functions from 0885F938 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885F938 {

using namespace gt::game::structured;

namespace {

// Tail jump with float arguments (f12 on).
static void tail_call_float_r2192(AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                                  std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float value : floats) {
        if (reg <= 19u) ctx.fpr[reg++] = value;
    }
    tail_call(ctx, address, arguments);
}

} // namespace

// Tails to 0x08957930(object, a1, f12 = self[0x34]) where object = self[0xC]; without one returns 0 in v0 and 0.0 in f0.
void func_088A9060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0xCu);
    give_float(ctx, 0.0f);
    give(ctx, object);
    if (object == 0u) return;
    tail_call_float_r2192(ctx, 0x08957930u, {object, argument(ctx, 1)}, {float_at(rt, self + 0x34u)});
}

} // namespace st_0885F938
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0885F938;

// Destructor of the object at a0: sets vtable 0x08CC27E8, frees the byte array at +0xC (0x08B61FC0), destroys the object at
// +8 through virtual slot 4, destroys the items at +4 from the last to the first through virtual slot 0, frees the item
// block (0x08B61FC0), and sets vtable 0x08CC2990 (returned in v0).
GT_FUNCTION(0x088A2FA4u, func_088A2FA4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{18u, 8u}, {31u, 0xCu}, {17u, 4u}, {16u, 0u}});
    put(game, self, 0x08CC27E8u);
    const u32 bytes = word(game, self + 0xCu);
    if (bytes != 0u) func_08B61FC0(game, bytes);
    const u32 member = word(game, self + 8u);
    if (member != 0u) call_virtual(game, member, 4u, {member});
    const u32 head = word(game, self + 4u);
    if (head != 0u) {
        const u32 count = word(game, head - 4u);
        u32 item = head + count * 0x7Cu;
        if (head != item) {
            do {
                item -= 0x7Cu;
                call_virtual(game, item, 0u, {item});
            } while (word(game, self + 4u) != item);
        }
        func_08B61FC0(game, item - 4u);
    }
    put(game, self, 0x08CC2990u);
    return 0x08CC2990u;
}

// `holder` (a0) points to the owner word; takes the level record owner+0x38+384*(s8)(owner+8) through 0x08932558 and
// tail-calls 0x08930A9C(level id, v1 as 0x08932558 leaves it (the owner if untouched), a1, a2).
GT_FUNCTION(0x088A60E8u, func_088A60E8, Void, (Game &game, u32 holder, u32 first, u32 second)) {
    const u32 owner = word(game, holder);
    const s32 level = s8_at(game, owner + 8u);
    const u32 record = owner + static_cast<u32>(level) * 384u + 0x38u;
    u64 result = 0u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        result = func_08932558(game, record);
    }
    func_08930A9C(game, static_cast<u32>(result), static_cast<u32>(result >> 32), first, second);
}

} // namespace gt::game

GT_DECOMP(0x088A9060u, gt::game::st_0885F938::func_088A9060, gt::ReturnKind::Float);
