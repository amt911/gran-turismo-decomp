// Structured rewrites of functions from 088A2B1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = self: resets the record at self[0x24]: +0xA8 = 1.0, +0x34 and +0x24 = float at self[8]+0x520, zero words at
// +0x28/+0x2C/+0x30, zero bytes at +0x95 and +0x3A. v0 ends as the record pointer.
GT_FUNCTION(0x088BCA5Cu, func_088BCA5C, Void, (Game &game, u32 self)) {
    const u32 table = word(game, self + 8u);
    const u32 record = word(game, self + 0x24u);
    const float value = float_at(game, table + 0x520u);
    put_float(game, record + 0xA8u, 1.0f);
    put_float(game, record + 0x34u, value);
    put8(game, record + 0x95u, 0u);
    put_float(game, record + 0x24u, value);
    put(game, record + 0x28u, 0u);
    put(game, record + 0x2Cu, 0u);
    put(game, record + 0x30u, 0u);
    put8(game, record + 0x3Au, 0u);
}

} // namespace gt::game
