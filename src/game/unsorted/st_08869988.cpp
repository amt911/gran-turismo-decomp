// Structured rewrites of functions from 08869988 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructor of (self): builds the members at +0, +0x28, +0x74, +0x80, +0x90 and +0x1B0, sets the vtable at +0x1A0, empties the
// block at +0x1A4 and raises the byte at +0x1C4.
GT_FUNCTION(0x08869988u, func_08869988, Void, (Game &game, u32 self)) {
    VisibleRegisters registers(game);
    registers.set(0u, self);
    LightMutex_create(game, self);
    init_list_and_lock(game, self + 0x28u);
    construct_clear_header_holder(game, self + 0x74u);
    construct_contact_world(game, self + 0x80u, 0u, 0u, 0u);
    construct_screen_component(game, self + 0x90u);
    put(game, self + 0x1A0u, methods_08CD70F8);
    put(game, self + 0x1A4u, 0u);
    put(game, self + 0x1A8u, 0u);
    put(game, self + 0x1ACu, 0u);
    reserve_word_capacity(game, self + 0x1A4u, 8u);
    func_0886A658(game, self + 0x1B0u);
    put8(game, self + 0x1C4u, 1u);
}

} // namespace gt::game
