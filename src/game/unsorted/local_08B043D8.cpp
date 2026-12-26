// Functions that share the helpers of this file.
#include "gt/functions/08B0.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void clear_mark(Runtime &rt, u32 base, u32 offset) {
    put16(rt, base + offset + 2u, 0xFFFFu);
    put(rt, base + offset + 4u, 0u);
}

} // namespace

// Resets the six sub-lists of the object *a0; the last reset is a tail call.
GT_FUNCTION(0x08B043D8u, func_08B043D8, Void, (Game &game, u32 a0)) {
    u32 object = 0u;
    {
        Frame frame(game, 0x10u);
        object = word(game, a0);
        clear_mark(game, object, 0x98u);
        put16(game, object + 0x98u, 0xFFFFu);
        put16(game, object + 0x1Cu, 0xFFFFu);
        clear_mark(game, object, 0x1Cu);
        u32 extra = word(game, object + 0x30u);
        func_08C49930(game, object + 0x2Cu, word(game, object + 0x2Cu), extra);

        extra = word(game, object + 0x3Cu);
        func_08C49DC0(game, object + 0x38u, word(game, object + 0x38u), extra);

        clear_mark(game, object, 0x0Cu);
        const u32 first = word(game, object);
        extra = word(game, object + 4u);
        put16(game, object + 0x0Cu, 0xFFFFu);
        func_08C49A28(game, object, first, extra);

        clear_mark(game, object, 0x50u);
        put16(game, object + 0x50u, 0xFFFFu);
        extra = word(game, object + 0x48u);
        func_08C49B00(game, object + 0x44u, word(game, object + 0x44u), extra);

        clear_mark(game, object, 0x6Cu);
        put16(game, object + 0x6Cu, 0xFFFFu);
        extra = word(game, object + 0x64u);
        func_08C49C28(game, object + 0x60u, word(game, object + 0x60u), extra);

        clear_mark(game, object, 0x88u);
        put16(game, object + 0x88u, 0xFFFFu);
    }
    const u32 first = word(game, object + 0x7Cu);
    const u32 extra = word(game, object + 0x80u);
    func_08C49D08(game, object + 0x7Cu, first, extra);
}

} // namespace gt::game
