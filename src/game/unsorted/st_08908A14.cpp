// Structured rewrites of functions from 08908A14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08908A14 {

using namespace gt::game::structured;

// (a0-a3 passed through, f12 and f13 = two floats): 0x08927120(a0-a3, f12, f13) answers an object; its vtable slot +0x38
// is tail-called with the object and the same two floats (f20/f21 kept them over the lookup).
void func_08927B84(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg0 = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const float first = float_argument(ctx, 0);
    const float second = float_argument(ctx, 1);
    u32 object;
    u32 target;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame, {{31u, 0x0u}});
        put_float(rt, frame.at(0x10u), float_argument(ctx, 8));
        put_float(rt, frame.at(0x14u), float_argument(ctx, 9));
        object = call(rt, ctx, 0x08927120u, {arg0, arg1, arg2, arg3}, {first, second});
        const u32 table = word(rt, object);
        target = word(rt, table + 0x38u);
    }
    give(ctx, object);
    tail_call(ctx, target, {object, arg1});
}

} // namespace st_08908A14
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08908A14;

// Releases the object a0: when its word at +8 is set, calls 0x08AF8AB0(word, 0); releases the shared block at +0xC;
// releases the shared block at +4, then tail-calls its slot 0xC when the weak count reaches zero.
GT_FUNCTION(0x08909D98u, func_08909D98, Void, (Game &game, u32 self)) {
    u32 block;
    u32 target = 0u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
        const u32 word_8 = word(game, self + 8u);
        if (word_8 != 0u) func_08AF8AB0(game, word_8);
        block = word(game, self + 0xCu);
        if (block != 0u) release_block(game, block);
        block = word(game, self + 4u);
        if (block == 0u) return;
        if (!count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
        target = word(game, word(game, block) + 0xCu);
    }
    call_address(game, target, {block});
}

} // namespace gt::game

GT_DECOMP(0x08927B84u, gt::game::st_08908A14::func_08927B84, gt::ReturnKind::Word);
