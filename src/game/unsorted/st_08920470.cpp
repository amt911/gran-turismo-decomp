// Structured rewrites of functions from 08920470 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08920470 {

using namespace gt::game::structured;

} // namespace st_08920470
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08920470;

// Constructor (a0 = object, a1 = word, a2 = word): runs the base constructor 0x08925FE4(object, a1), installs the
// vtable 0x08CC5F20, stores a2 at +8 and tail-calls 0x089211A0(object).
GT_FUNCTION(0x08921218u, func_08921218, Word, (Game &game, u32 self, u32 second, u32 third)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        func_08925FE4(game, self, second);
        put(game, self, 0x08CC5F20u);
        put(game, self + 8u, third);
    }
    return func_089211A0(game, self);
}

// Constructor (a0 = object, a1 = word, a2 = word): runs the base constructor 0x08925FE4(object, a1), installs the
// vtable 0x08CC5F40, stores a2 at +8 and tail-calls 0x0892125C(object).
GT_FUNCTION(0x08921290u, func_08921290, Word, (Game &game, u32 self, u32 second, u32 third)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        func_08925FE4(game, self, second);
        put(game, self, 0x08CC5F40u);
        put(game, self + 8u, third);
    }
    return func_0892125C(game, self);
}

// Same constructor as 0x08921290: base 0x08925FE4(object, a1), vtable 0x08CC5F40, a2 at +8, tail call 0x0892125C(object).
GT_FUNCTION(0x089212D4u, func_089212D4, Word, (Game &game, u32 self, u32 second, u32 third)) {
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        func_08925FE4(game, self, second);
        put(game, self, 0x08CC5F40u);
        put(game, self + 8u, third);
    }
    return func_0892125C(game, self);
}

// Constructor (a0 = object, a2 = word, a3 = flag byte): base 0x08925FE4(object), vtable 0x08CC6000, a2 at +8, zeroed
// words at +0xC..+0x28, the flag at +0x35, zero byte at +0x34 and floats 5.0 at +0x2C and 50.0 at +0x30; returns the vtable.
GT_FUNCTION(0x0892145Cu, func_0892145C, Word, (Game &game, u32 self, u32 a1, u32 word_arg, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    func_08925FE4(game, self, a1);
    put(game, self, 0x08CC6000u);
    put(game, self + 8u, word_arg);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put8(game, self + 0x35u, flag);
    put_float(game, self + 0x2Cu, 5.0f);
    put_float(game, self + 0x30u, 50.0f);
    put8(game, self + 0x34u, 0u);
    return 0x08CC6000u;
}

// 0x089277B4() answers an object; tail-calls its virtual slot +0x2C with the object.
GT_FUNCTION(0x089279E0u, func_089279E0, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x0u}});
    const u32 answer = func_089277B4(game, a0);
    const u32 object = answer;
    const u32 table = word(game, object);
    frame.close();
    return call_address(game, word(game, table + 0x2Cu), {object}).v0;
}

} // namespace gt::game

