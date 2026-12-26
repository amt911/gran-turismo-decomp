// Structured rewrites of functions from 088BC21C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BC21C {

using namespace gt::game::structured;

namespace {

// A tail call with one float argument in f12.
static void float_call_tail_531(AllegrexContext &ctx, float value, u32 target, std::initializer_list<u32> arguments) {
    ctx.fpr[12] = value;
    tail_call(ctx, target, arguments);
}

} // namespace

} // namespace st_088BC21C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088BC21C;

// a0 = self (state = self[0x24], object = self[0x2C]): countdown at state+0xA3. When state bytes 0xF and 0x6D are zero and
// state[0x6E] < 60, an odd word at object raises the count up to 180 while the squared distance between object and
// self[8] reaches 10000, otherwise lowers it; reaching zero (or an early exit) zeroes it and tail-calls 088BB5A0(state).
GT_FUNCTION(0x088BC21Cu, func_088BC21C, Void, (Game &game, u32 self)) {
    const u32 state = word(game, self + 0x24u);
    const u32 object = word(game, self + 0x2Cu);
    if (u8_at(game, state + 0xFu) != 0u) {
        put8(game, state + 0xA3u, 0u);
        func_088BB5A0(game, state);
        return;
    }
    if (u8_at(game, state + 0x6Du) != 0u) {
        put8(game, state + 0xA3u, 0u);
        func_088BB5A0(game, state);
        return;
    }
    if (u8_at(game, state + 0x6Eu) >= 0x3Cu) {
        put8(game, state + 0xA3u, 0u);
        func_088BB5A0(game, state);
        return;
    }
    if ((word(game, object) & 1u) != 0u) {
        const u32 other = word(game, self + 8u);
        const float across = float_at(game, object + 0x14u) - float_at(game, other + 0x10u);
        const float along = float_at(game, object + 0x1Cu) + float_at(game, other + 0x14u);
        const float distance2 = across * across + along * along;
        if (10000.0f <= distance2) {
            const u32 count = u8_at(game, state + 0xA3u);
            if (count < 180u) {
                put8(game, state + 0xA3u, count + 1u);
                return;
            }
            return;
        }
    }
    const u32 count = u8_at(game, state + 0xA3u);
    if (count != 0u) {
        put8(game, state + 0xA3u, count - 1u);
        if (count != 1u) return;
    }
    func_088BB5A0(game, state);
}

} // namespace gt::game
