// Structured rewrites of functions from 08C71D00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C7.hpp"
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
GT_FUNCTION(0x08C71D00u, insert_formatted_value, Word, (Game &game, Ptr<u32> stream, u32 value)) {
    Frame frame(game, 0x50u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u},
                                          {21u, 0x44u}, {31u, 0x48u}});
    const u32 sentry = frame.at(0x10u);
    construct_stream_sentry(game, sentry, stream);
    if (u8_at(game, sentry) != 0u) {
        const Ptr<Object_08C71D00_ios> ios = stream + word(game, *stream - 0xCu);
        const u32 facet = ios->f80;
        if (facet == 0u) {
            // no facet: 0x08B5A9FC raises and 0x08B62198 catches; the badbit at +0x14 is set, then 0x08B62260 ends the
            // catch when bit 0 of the word at +0x10 is clear, else the exception is rethrown.
            func_08B5A9FC(game);
            begin_catch(game, sentry);
            const Ptr<Object_08C71D00_state_object> state_object = stream + word(game, *stream - 0xCu);
            const u32 bad = state_object->f14 | 1u;
            const bool already_bad = (state_object->f10 & 1u) != 0u;
            state_object->f14 = bad;
            if (!already_bad) {
                end_catch(game);
            } else {
                func_08B6250C(game);
                // The handler code that follows has no way out: it repeats until one of the calls unwinds.
                for (;;) {
                    if (has_uncaught_exception(game) == 0u) {
                        const Ptr<u32> base = word(game, frame.at(0x14u));
                        const Ptr<Object_08C71D00_head> head = base + word(game, *base - 0xCu);
                        const u32 slot_object = head->f78;
                        if (slot_object != 0u && call_virtual(game, slot_object, 0x18u, {slot_object}).v0 == 0xFFFFFFFFu) {
                            const Ptr<u32> current = word(game, frame.at(0x14u));
                            const Ptr<Object_08C71D00_failed> failed = current + word(game, *current - 0xCu);
                            Ios_clear(game, pointer_cast<Object_08C54CFC>(failed), failed->f14 | 1u);
                        }
                    }
                    func_08B75710(game, ios);
                    func_08B6250C(game);
                }
            }
        } else {
            const u32 position = ios->f78;
            if (ios->f75 == 0u) {
                ios->f74 = func_08C5477C(game, ios, 0x20u);
                ios->f75 = 1u;
            }
            const u32 selector = static_cast<u32>(ios->f74);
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
                const Ptr<Object_08C71D00_state_object_v2> state_object = stream + word(game, *stream - 0xCu);
                Ios_clear(game, pointer_cast<Object_08C54CFC>(state_object), state_object->f14 | 1u);
            }
        }
    }
    const Ptr<u32> handle = word(game, frame.at(0x14u));
    const Ptr<Object_08C71D00_head_v2> head = handle + word(game, *handle - 0xCu);
    if ((head->fC & 0x2000u) != 0u && has_uncaught_exception(game) == 0u) {
        const u32 slot_object = head->f78;
        if (slot_object == 0u || call_virtual(game, slot_object, 0x18u, {slot_object}).v0 == 0xFFFFFFFFu) {
            const Ptr<u32> base = word(game, frame.at(0x14u));
            const Ptr<Object_08C71D00_state_object_v3> state_object = base + word(game, *base - 0xCu);
            Ios_clear(game, pointer_cast<Object_08C54CFC>(state_object), state_object->f14 | 1u);
        }
    }
    return stream;
}

} // namespace gt::game
