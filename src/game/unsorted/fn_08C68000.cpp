// Functions from 08C68000 on, in address order.
#include "gt/functions/08C6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C6B8ACu, func_08C6B8AC, Word, (Game &game, u32 self, u32 first, u32 second, u32 a3, u32 a4, u32 a5)) {
    Frame frame(game, 0x40u);
    const u32 sp = frame.at(0u);
    put(game, sp + 0x10u, word(game, first));
    put(game, sp + 0x14u, word(game, first + 4u));
    put(game, sp + 8u, word(game, second));
    put(game, sp + 0xCu, word(game, second + 4u));
    return static_cast<u32>(func_08C6AC7C(game, self, sp + 0x10u, sp + 8u, a3, a4, a5));
}

} // namespace gt::game
