// Structured rewrites of functions from 08A4E01C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4E01C {

using namespace gt::game::structured;

} // namespace st_08A4E01C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A4E01C;

// Resets the sprite list of self with flag 1: clears the pending scroll at +0xA0 and tail-calls 0x08A4E6F4(self, 1, flag).
GT_FUNCTION(0x08A4EE08u, func_08A4EE08, Void, (Game &game, Ptr<Object_08A4CDD8> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    self->fA0 = 0.0f;
    update_and_draw_sprites(game, self, 1u, flag);
}

} // namespace gt::game
