// Structured rewrites of functions from 089344D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089344D8 {

using namespace gt::game::structured;

} // namespace st_089344D8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089344D8;

// (source, dest): copies the byte at source+0x110 to dest+0x140C, or when zero the halfword at dest+0x2A6 / 100; the byte at
// source+0x111 to dest+0x140D, or when zero (halfword at dest+0x23C + 900) / 100.
GT_FUNCTION(0x0893C2C0u, func_0893C2C0, Void, (Game &game, u32 source, u32 dest)) {
    const u32 flag = u8_at(game, source + 0x110u);
    if (flag != 0u) {
        put8(game, dest + 0x140Cu, flag);
    } else {
        const u32 scaled = static_cast<u32>(high_product(u16_at(game, dest + 0x2A6u), 0x51EB851Fu) >> 5);
        put8(game, dest + 0x140Cu, scaled);
    }
    const u32 second = u8_at(game, source + 0x111u);
    if (second != 0u) {
        put8(game, dest + 0x140Du, second);
    } else {
        const s32 value = static_cast<s32>(u16_at(game, dest + 0x23Cu)) + 0x384;
        const u32 result = static_cast<u32>(high_product_signed(value, 0x10624DD3) >> 6);
        put8(game, dest + 0x140Du, result);
    }
}

} // namespace gt::game

