// Structured rewrites of functions from 0889A968 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Applies a source's texture and colour words to the draw state this->field_0: 08899E34 gates it, then 08899AB0 sets the texture,
// +0x74 gets source+44, 0889A5BC(x) runs, and by the flags the texture words (+0xB74 / +0xB84) and colour words (+0xB68, b at +0xB70) are set.
GT_FUNCTION(0x0889A968u, apply_source_texture_and_colour, Void,
            (Game &game, Ptr<Object_08899E34> self, Ptr<Object_08881E10_1> source, Ptr<Object_08899D84> x, u32 b, u32 use_texture, u32 set_texture, u32 set_colour)) {
    GT_FRAME(0x20u);
    if (func_08899E34(game, self) == 0u) return;
    set_source_and_cache_values(game, self->f0, source->f20);
    put(game, self->f0 + 0x74u, source->f2C);
    update_and_paint_entries(game, self->f0, x);
    if ((use_texture & 0xFFu) != 0u && (set_texture & 0xFFu) != 0u) {
        func_08AF1DC8(game, source->f4, self->f0 + 0xB74u, 0x800u);
        self->f0->fB84 = source->fC;
    } else {
        self->f0->fB84 = 0u;
    }
    if ((set_colour & 0xFFu) == 0u) return;
    func_08AF1DC8(game, source->f4, self->f0 + 0xB68u, 0x10u);
    self->f0->fB68.f8 = b;
    if ((use_texture & 0xFFu) != 0u) return;
    frame.close();
    func_08AF1DC8(game, source->fC, self->f0 + 0xB68u, 8u);
}

} // namespace gt::game
