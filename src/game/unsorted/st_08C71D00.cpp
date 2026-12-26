// Structured rewrites of functions from 08C71D00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Stream insertion of the value a1 into the stream a0 through the facet at ios+0x80 (virtual +0x24), inside a sentry. Returns the stream.
GT_FUNCTION(0x08C71D00u, func_08C71D00, Word, (Game &game, u32 stream, u32 value)) {
    Frame frame(game, 0x50u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u},
                                          {21u, 0x44u}, {31u, 0x48u}});
    const u32 sentry = frame.at(0x10u);
    func_08C70314(game, sentry, stream);
    if (u8_at(game, sentry) != 0u) {
        const u32 ios = stream + word(game, word(game, stream) - 0xCu);
        const u32 facet = word(game, ios + 0x80u);
        if (facet == 0u) {
            // no facet: 0x08B5A9FC raises and 0x08B62198 catches; the badbit at +0x14 is set, then 0x08B62260 ends the
            // catch when bit 0 of the word at +0x10 is clear, else the exception is rethrown.
            func_08B5A9FC(game);
            func_08B62198(game, sentry);
            const u32 state_object = stream + word(game, word(game, stream) - 0xCu);
            const u32 bad = word(game, state_object + 0x14u) | 1u;
            const bool already_bad = (word(game, state_object + 0x10u) & 1u) != 0u;
            put(game, state_object + 0x14u, bad);
            if (!already_bad) {
                func_08B62260(game);
            } else {
                func_08B6250C(game);
                // The handler code that follows has no way out: it repeats until one of the calls unwinds.
                for (;;) {
                    if (func_08B62318(game) == 0u) {
                        const u32 base = word(game, frame.at(0x14u));
                        const u32 head = base + word(game, word(game, base) - 0xCu);
                        const u32 slot_object = word(game, head + 0x78u);
                        if (slot_object != 0u && call_virtual(game, slot_object, 0x18u, {slot_object}).v0 == 0xFFFFFFFFu) {
                            const u32 current = word(game, frame.at(0x14u));
                            const u32 failed = current + word(game, word(game, current) - 0xCu);
                            func_08C54CFC(game, failed, word(game, failed + 0x14u) | 1u);
                        }
                    }
                    func_08B75710(game, ios);
                    func_08B6250C(game);
                }
            }
        } else {
            const u32 position = word(game, ios + 0x78u);
            if (u8_at(game, ios + 0x75u) == 0u) {
                put8(game, ios + 0x74u, func_08C5477C(game, ios, 0x20u));
                put8(game, ios + 0x75u, 1u);
            }
            const u32 selector = static_cast<u32>(s8_at(game, ios + 0x74u));
            const u32 scratch = frame.at(0x08u);
            put8(game, scratch + 4u, position < 1u ? 1u : 0u);
            put(game, scratch, position);
            const GuestResult both = call_virtual(game, facet, 0x24u, {facet, scratch, ios, selector, value});
            const u32 answer = both.v0;
            const u32 flag = both.v1;
            put(game, frame.at(0x0u), answer);
            put(game, frame.at(0x20u), answer);
            put(game, frame.at(0x24u), flag);
            put8(game, frame.at(4u), flag & 0xFFu);
            if ((flag & 0xFFu) != 0u) {
                const u32 state_object = stream + word(game, word(game, stream) - 0xCu);
                func_08C54CFC(game, state_object, word(game, state_object + 0x14u) | 1u);
            }
        }
    }
    const u32 handle = word(game, frame.at(0x14u));
    const u32 head = handle + word(game, word(game, handle) - 0xCu);
    if ((word(game, head + 0xCu) & 0x2000u) != 0u && func_08B62318(game) == 0u) {
        const u32 slot_object = word(game, head + 0x78u);
        if (slot_object == 0u || call_virtual(game, slot_object, 0x18u, {slot_object}).v0 == 0xFFFFFFFFu) {
            const u32 base = word(game, frame.at(0x14u));
            const u32 state_object = base + word(game, word(game, base) - 0xCu);
            func_08C54CFC(game, state_object, word(game, state_object + 0x14u) | 1u);
        }
    }
    return stream;
}

} // namespace gt::game
