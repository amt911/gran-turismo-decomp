// Structured rewrites of functions from 08860080 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08860080 {

using namespace gt::game::structured;

} // namespace st_08860080
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08860080;

// Clears the halfword count at self+0x7A, then asks word(self+0x48) virtual slot 0x30 about each non-null word at
// 0x08C89A10 and appends the non-negative answers as halfwords at self+0x7C. With self+0x48 null only the count is cleared.
GT_FUNCTION(0x08884EF8u, build_index_list, Void, (Game &game, Ptr<Object_088737EC> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    Ptr<Object_08884B98_object> owner = bits(self->f48.f0);
    put16(game, self + 0x7Au, 0u);
    if (owner == 0u) return;
    u32 value = g_08C89A10;
    put(game, frame.at(4u), g_08C89A14);
    local_0 = value;
    if (value != 0u) {
        u32 cursor = frame.at(4u);
        do {
            owner = bits(self->f48.f0);
            const s32 result = signed_of(call_virtual(game, owner, 0x30u, {owner, value}).v0);
            if (result >= 0) {
                const u32 count = u16_at(game, self + 0x7Au);
                const Ptr<u16> slot = self + static_cast<u32>(static_cast<s32>(static_cast<s16>(count)) * 2u) + 0x7Cu;
                *slot = static_cast<u32>(result);
                put16(game, self + 0x7Au, count + 1u);
            }
            value = word(game, cursor);
            cursor += 4u;
        } while (value != 0u);
    }
}

} // namespace gt::game

