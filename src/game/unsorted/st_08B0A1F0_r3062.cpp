// Structured rewrites of functions from 08B0A1F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Handles an owner record (argument 0, kind at +4) for argument 1. Kind 1 runs 0x08B08D30 on the text at +0x14 if the key at +0x10
// matches; kind 2 posts through 0x08B30660. A match, a successful post or any other kind then sends a 0x20-byte record to 0x08B09538.
GT_FUNCTION(0x08B0A1F0u, func_08B0A1F0, Word, (Game &game, u32 owner, u32 arg)) {
    u32 result = 0u;
    Frame frame(game, 0x50u);
    const Saved callers(game.rt, game.ctx, frame,
                        {{20u, 0x40u}, {16u, 0x30u}, {31u, 0x48u}, {21u, 0x44u}, {19u, 0x3Cu}, {18u, 0x38u}, {17u, 0x34u}});
    const u32 kind = word(game, owner + 0x4u);
    if (kind == 1u) {
        const u32 entry = func_08B0980C(game, arg);
        const u32 text = word(game, owner + 0x14u);
        if (text == 0u) {
            return text;
        }
        const u32 expected = word(game, owner + 0x10u);
        if ((result = func_08B089D4(game)) != expected) return result;
        func_08B08D30(game, entry, word(game, owner + 0x14u));
    } else if (kind == 2u) {
        const u32 entry = func_08B0980C(game, arg);
        if ((result = func_08B08898(game, entry)) == 0u) return result;
        const u32 service = func_08B09A04(game, arg);
        const u32 field_8 = word(game, owner + 0x8u);
        const u32 field_c = word(game, owner + 0xCu);
        const u32 value = word(game, entry);
        const u32 key = func_08B089D4(game);
        put(game, frame.at(0x0u), 0u);
        put(game, frame.at(0x4u), 0u);
        // The second argument register is not set here: it stays as the last callee left it.
        func_08B30660(game, service, arg, field_8, field_c, value, key, 1u, 1u);
    }
    put(game, frame.at(0x20u), 0xFFFFFFFFu);
    put(game, frame.at(0x24u), owner);
    put(game, frame.at(0x10u), 0x20u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    return func_08B09538(game, frame.at(0x10u));
}

} // namespace gt::game
