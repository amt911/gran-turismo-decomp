// Structured rewrites of functions from 08969B98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Writes the layout's screen box (+0x70..+0x7C, interpreted by the mode from 0x08965BD4) into the non-null outputs
// (x, y, w, h): mode 3 copies it; 2 adds the parent's (0x08965BE0) position; 1 scales by the parent's size and adds its
// position; any other mode writes nothing. v0: 1 for mode 3 and others, else what the parent calls leave.
GT_FUNCTION(0x08969B98u, func_08969B98, Word, (Game &game, Ptr<Object_08965BE0> layout, Ptr<float> x, Ptr<float> y, Ptr<float> w, Ptr<float> h)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x24u}});
    const u32 mode = func_08965BD4(game, pointer_cast<Object_08808D54>(layout));
    if (mode == 2u) {
        put(game, frame.at(8u), 0u);
        put(game, frame.at(12u), 0u);
        const u32 parent = func_08965BE0(game, layout); result = parent;
        if (parent != 0u) result = func_08969B98(game, parent, frame.at(8u), frame.at(12u), 0u, 0u);
        if (x != 0u) *x = layout->f70 + float_at(game, frame.at(8u));
        if (y != 0u) *y = layout->f74 + float_at(game, frame.at(12u));
    } else if (mode == 3u) {
        if (x != 0u) *x = layout->f70;
        if (y != 0u) *y = layout->f74;
        result = 1u;
    } else if (mode == 1u) {
        const u32 parent = func_08965BE0(game, layout); result = parent;
        if (parent == 0u) return result;
        result = func_08969B98(game, parent, frame.at(0u), frame.at(4u), frame.at(12u), frame.at(8u));
        const float px = float_at(game, frame.at(0u));
        const float py = float_at(game, frame.at(4u));
        const float pw = float_at(game, frame.at(12u));
        const float ph = float_at(game, frame.at(8u));
        if (x != 0u) *x = psp_mul(layout->f70, pw) + px;
        if (y != 0u) *y = psp_mul(layout->f74, ph) + py;
        if (w != 0u) *w = psp_mul(layout->f78, pw);
        if (h != 0u) *h = psp_mul(layout->f7C, ph);
        return result;
    } else {
        return 1u;
    }
    if (w != 0u) *w = layout->f78;
    if (h != 0u) *h = layout->f7C;
    return result;
}

} // namespace gt::game
