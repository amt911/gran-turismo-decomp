// Structured rewrites of functions from 08A24A2C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards to 0x08A24584(a1, word at a0+0x38) when the flag byte at a0+0x41 is set; otherwise returns with v0 = 0.
GT_FUNCTION(0x08A24A2Cu, func_08A24A2C, Void, (Game &game, u32 a0, u32 target)) {
    const u32 member = a0 + 0x34u;
    const u32 flag = u8_at(game, member + 0xDu);
    if (flag != 0u) func_08A24584(game, target, word(game, member + 4u));
}

// Forwards to 0x08A24584(a1, word at a0+0x14) when the flag byte at a0+0x1D is set; otherwise returns with v0 = 0.
GT_FUNCTION(0x08A24AE4u, func_08A24AE4, Void, (Game &game, u32 a0, u32 target)) {
    const u32 member = a0 + 0x10u;
    const u32 flag = u8_at(game, member + 0xDu);
    if (flag != 0u) func_08A24584(game, target, word(game, member + 4u));
}

// Builds the string of an integer (0x08B2DE38 into a 0x100-byte buffer) at frame+4 via 0x08B85EB8, copies it to
// frame+8 with 0x08A6D2D4, resets the destination `self` to it unless it already is frame+8, destroys the temp,
// then releases the string data (v1 = it) unless it is the static empty string 0x08D74FD0.
GT_FUNCTION(0x08A29BECu, MSystemConfiguration_GetOSDUserName, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x120u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x110u}, {17u, 0x114u}, {18u, 0x118u}, {31u, 0x11Cu}});
    const u32 text = frame.at(4u);
    const u32 copied = frame.at(8u);
    const u32 integer = func_08B2DE38(game, frame.at(0xCu), 0x100u);
    func_08B85EB8(game, text, integer, frame.at(1u));
    func_08A6D2D4(game, copied, text);
    if (self != copied) gt_core_holder_reset(game, self, word(game, copied));
    gt_core_holder_destroy(game, copied);
    const u32 data = word(game, text);
    const u32 block = data - 0xCu;
    if (block == 0x08D74FD0u) return;
    if (signed_of(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, block);
}

// When the object's flag 0x200 at +0x58 is set, clears +0x28 and passes f12 = (+0x68 + 14) * +0x24 to 0x08A4CF24;
// otherwise returns with v0 = 0.
GT_FUNCTION(0x08A4D764u, func_08A4D764, Void, (Game &game, u32 object)) {
    if ((word(game, object + 0x58u) & 0x200u) == 0u) {
        return;
    }
    const float spacing = float_at(game, object + 0x68u) + 14.0f;
    put(game, object + 0x28u, 0u);
    const float scale = psp_mul(spacing, float_at(game, object + 0x24u));
    func_08A4CF24(game, object, scale);
}

} // namespace gt::game
