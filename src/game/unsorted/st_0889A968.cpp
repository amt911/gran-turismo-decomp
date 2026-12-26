// Structured rewrites of functions from 0889A968 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Applies a source's texture and colour words to the draw state this->field_0: 08899E34 gates it, then 08899AB0 sets the texture,
// +0x74 gets source+44, 0889A5BC(x) runs, and by the flags the texture words (+0xB74 / +0xB84) and colour words (+0xB68, b at +0xB70) are set.
GT_FUNCTION(0x0889A968u, func_0889A968, Void,
            (Game &game, u32 self, u32 source, u32 x, u32 b, u32 use_texture, u32 set_texture, u32 set_colour)) {
    Frame frame(game, 0x20u);
    if (func_08899E34(game, self) == 0u) return;
    func_08899AB0(game, word(game, self), word(game, source + 0x20u));
    put(game, word(game, self) + 0x74u, word(game, source + 0x2Cu));
    func_0889A5BC(game, word(game, self), x);
    if ((use_texture & 0xFFu) != 0u && (set_texture & 0xFFu) != 0u) {
        func_08AF1DC8(game, word(game, source + 4u), word(game, self) + 0xB74u, 0x800u);
        put(game, word(game, self) + 0xB84u, word(game, source + 0xCu));
    } else {
        put(game, word(game, self) + 0xB84u, 0u);
    }
    if ((set_colour & 0xFFu) == 0u) return;
    func_08AF1DC8(game, word(game, source + 4u), word(game, self) + 0xB68u, 0x10u);
    put8(game, word(game, self) + 0xB70u, b);
    if ((use_texture & 0xFFu) != 0u) return;
    frame.close();
    func_08AF1DC8(game, word(game, source + 0xCu), word(game, self) + 0xB68u, 8u);
}

} // namespace gt::game
