// Structured rewrites of functions from 08811684 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0881.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08811684 {

using namespace gt::game::structured;

} // namespace st_08811684
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08811684;

// Builds a call description on the frame (type 2 at +4, a1 as the first word, a2/a3/t0 as bytes at +5..+7, t1 at +8)
// and passes it to 0x08818168 with a0 unchanged.
GT_FUNCTION(0x08818264u, func_08818264, Void, (Game &game, Ptr<Object_08818264> self, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    Frame frame(game, 0xB0u);
    put(game, frame.at(0u), a1);
    put8(game, frame.at(4u), 2u);
    put8(game, frame.at(5u), a2);
    put8(game, frame.at(6u), a3);
    put8(game, frame.at(7u), a4);
    put(game, frame.at(8u), a5);
    func_08818168(game, pointer_cast<Object_08818168>(self), frame.at(0u));
}

// Builds a call description on the frame out of the argument registers (type 1 at +4, a1 at +0, a2 at +5, t0 at +8,
// t2 at +0xC, t3 at +0x10), fills +0x14 with 0x08B7C830(*stack[0], 0x80) and passes it to 0x08818168(self, block).
GT_FUNCTION(0x088183D4u, func_088183D4, Void, (Game &game, Ptr<Object_088183D4> self, u32 a1, u32 a2, Ptr<Object_088183D4_3>, u32 a4, Ptr<Object_088183D4_3>, u32 a6, u32 a7)) {
    Frame frame(game, 0xB0u);
    const Ptr<Object_088183D4_source> source = word(game, frame.at(0xB0u));
    put(game, frame.at(0u), a1);
    put8(game, frame.at(4u), 1u);
    put8(game, frame.at(5u), a2);
    put(game, frame.at(8u), a4);
    put8(game, frame.at(0xCu), a6);
    put(game, frame.at(0x10u), a7);
    func_08B7C830(game, frame.at(0x14u), source->f0, 0x80u);
    func_08818168(game, pointer_cast<Object_08818168>(self), frame.at(0u));
}

} // namespace gt::game

