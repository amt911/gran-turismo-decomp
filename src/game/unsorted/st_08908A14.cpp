// Structured rewrites of functions from 08908A14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08908A14 {

using namespace gt::game::structured;

// Releases the object a0: when its word at +8 is set, calls 0x08AF8AB0(word, 0); releases the shared block at +0xC;
// releases the shared block at +4, then tail-calls its slot 0xC when the weak count reaches zero.
void func_08909D98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 block;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
        const u32 word_8 = word(rt, self + 8u);
        if (word_8 != 0u) call(rt, ctx, 0x08AF8AB0u, {word_8, 0u});
        block = word(rt, self + 0xCu);
        if (block != 0u) release_block(rt, ctx, block);
        block = word(rt, self + 4u);
        if (block == 0u) return;
        if (!count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        target = word(rt, word(rt, block) + 0xCu);
    }
    tail_call(ctx, target, {block});
}

} // namespace st_08908A14
} // namespace gt::game

GT_DECOMP(0x08909D98u, gt::game::st_08908A14::func_08909D98, gt::ReturnKind::Word);
