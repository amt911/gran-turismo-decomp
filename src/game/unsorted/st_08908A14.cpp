// Structured rewrites of functions from 08908A14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08908A14 {

using namespace gt::game::structured;

} // namespace st_08908A14
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08908A14;

// Releases the object a0: when its word at +8 is set, calls 0x08AF8AB0(word, 0); releases the shared block at +0xC;
// releases the shared block at +4, then tail-calls its slot 0xC when the weak count reaches zero.
GT_FUNCTION(0x08909D98u, release_resources_2, Void, (Game &game, Ptr<Object_08909D98> self)) {
    u32 block;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
        const Ptr<Object_088853F0_1> word_8 = self->f8[0u];
        if (word_8 != 0u) release_loaded_resources(game, word_8);
        block = bits(self->fC);
        if (block != 0u) release_block(game, block);
        block = self->f4;
        if (block == 0u) return;
        if (!count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
        target = Ptr<Object_08909D98_block>(block)->f0->fC;
    }
    call_address(game, target, {block});
}

} // namespace gt::game

