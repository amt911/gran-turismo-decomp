// Structured rewrites of functions from 08C762D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C762D4_r432 {

using namespace gt::game::structured;

// Clamps `count` (t1) to what is left of the string at *a3 past `position` (t0) and tail calls 0x08C75FF8(a0, a1, a2, data, length).
// A position past the end goes to the error report 0x08B5AEDC; if that returns, it lands in the next function (0x08C7631C), frame open.
void func_08C762D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 position = argument(ctx, 4);
    const u32 count = argument(ctx, 5);
    u32 data = 0u;
    u32 length = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{31u, 0x0u}});
        const u32 text = word(rt, argument(ctx, 3));
        const u32 size = word(rt, text - 0xCu);
        if (size < position) {
            give(ctx, 1u);  // the `size < position` test
            throw_call(frame, ctx, 0x08B5AEDCu, 0x08C7631Cu,
                       {0x08CB58D8u, argument(ctx, 1), argument(ctx, 2), text, count, count, position});
            return;
        }
        const u32 remaining = size - position;
        const bool fits = count < remaining;
        data = text + position;
        length = fits ? count : remaining;
        give(ctx, fits ? 1u : 0u);
    }
    tail_call(ctx, 0x08C75FF8u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), data, length, count, position});
}

} // namespace st_08C762D4_r432
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C762D4_r432;

// Fills the pair a0 and the object a1 for the source t1 (six words, copied to the stack) using 0x08C76B7C(a1, a1, a2, a3, t0, ...);
// when that fails the pair holds -1 and 0s, otherwise 0x08B618AC links the two and the words go to the object and the pair. Returns the pair.
GT_FUNCTION(0x08C77B74u, func_08C77B74, Word, (Game &game, u32 pair, u32 object, u32 argument2, u32 argument3, u32 argument4, u32 source)) {
    Frame frame(game, 0x90u);
    const Saved callers(game.rt, game.ctx, frame, {{20u, 0x80u}, {19u, 0x7Cu}, {18u, 0x78u}, {17u, 0x74u}, {16u, 0x70u}, {31u, 0x84u}});
    u32 words[6];
    for (unsigned i = 0u; i < 6u; ++i) words[i] = word(game, source + i * 4u);
    put(game, pair, 0xFFFFFFFFu);
    for (unsigned i = 0u; i < 6u; ++i) put(game, pair + 8u + i * 4u, 0u);
    put(game, pair + 4u, 0xFFFFFFFFu);
    for (unsigned i = 0u; i < 6u; ++i) put(game, frame.at(0x18u + i * 4u), words[i]);
    if (func_08C76B7C(game, object) == 0u) {
        return pair;
    }
    const u64 both = func_08B618AC(game, object + 0x24u, 0u, argument2, argument3, argument4);
    const u32 low = static_cast<u32>(both), high = static_cast<u32>(both >> 32);
    put(game, frame.at(0x48u), low);
    put(game, frame.at(0x4Cu), high);
    u32 copied[6];
    for (unsigned i = 0u; i < 6u; ++i) copied[i] = word(game, frame.at(0x18u + i * 4u));
    const u32 field = word(game, object + 0x78u);
    const u32 linked = word(game, object + 0x94u);
    put(game, pair, low);
    put(game, pair + 4u, high);
    put(game, object + 0x9Cu, linked);
    for (unsigned i = 0u; i < 6u; ++i) put(game, frame.at(0x50u + i * 4u), 0u);
    put(game, object + 0xCu, field);
    put8(game, object + 0x81u, 0u);
    put8(game, object + 0x82u, 0u);
    put(game, object + 0xA0u, linked);
    put(game, object + 4u, field);
    put(game, object + 8u, field);
    put(game, object + 0x14u, 0u);
    put(game, object + 0x10u, 0u);
    put(game, object + 0x18u, 0u);
    for (unsigned i = 0u; i < 6u; ++i) put(game, object + 0x48u + i * 4u, copied[i]);
    for (unsigned i = 0u; i < 6u; ++i) put(game, pair + 8u + i * 4u, copied[i]);
    for (unsigned i = 0u; i < 6u; ++i) put(game, frame.at(0x30u + i * 4u), copied[i]);
    for (unsigned i = 0u; i < 6u; ++i) put(game, frame.at(i * 4u), copied[i]);
    return pair;
}

} // namespace gt::game

GT_DECOMP(0x08C762D4u, gt::game::st_08C762D4_r432::func_08C762D4, gt::ReturnKind::Word);
