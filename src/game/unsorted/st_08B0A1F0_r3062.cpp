// Structured rewrites of functions from 08B0A1F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Handles an owner record (argument 0, kind at +4) for argument 1. Kind 1 runs 0x08B08D30 on the text at +0x14 if the key at +0x10
// matches; kind 2 posts through 0x08B30660. A match, a successful post or any other kind then sends a 0x20-byte record to 0x08B09538.
GT_FUNCTION(0x08B0A1F0u, handle_owner_record, Word, (Game &game, Ptr<Object_08B0A1F0> owner, Ptr<Object_08B0980C> arg)) {
    u32 result = 0u;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Saved callers(game.rt, game.ctx, frame,
                        {{20u, 0x40u}, {16u, 0x30u}, {31u, 0x48u}, {21u, 0x44u}, {19u, 0x3Cu}, {18u, 0x38u}, {17u, 0x34u}});
    const u32 kind = owner->kind;
    if (kind == 1u) {
        const Ptr<Object_08B08D30> entry = func_08B0980C(game, arg);
        const Ptr<Object_0885E194_2> text = owner->text;
        if (text == 0u) {
            return text;
        }
        const u32 expected = owner->expected_value;
        if ((result = func_08B089D4(game)) != expected) return result;
        func_08B08D30(game, entry, owner->text);
    } else if (kind == 2u) {
        const Ptr<Object_08B08898> entry = func_08B0980C(game, arg);
        if ((result = func_08B08898(game, entry)) == 0u) return result;
        const Ptr<Object_08B2F44C> service = func_08B09A04(game, arg);
        const u32 field_8 = owner->f8;
        const u32 field_c = owner->fC;
        const Ptr<Object_08B08898_kept_v1> value = entry->f0;
        const u32 key = func_08B089D4(game);
        local_0 = 0u;
        local_4 = 0u;
        // The second argument register is not set here: it stays as the last callee left it.
        send_matching_data(game, service, arg, field_8, field_c, address_of(value->f0), key, 1u, 1u);
    }
    put(game, frame.at(0x20u), 0xFFFFFFFFu);
    put(game, frame.at(0x24u), owner);
    put(game, frame.at(0x10u), 0x20u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    return invoke_global_handler(game, frame.at(0x10u));
}

} // namespace gt::game
