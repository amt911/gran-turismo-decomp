// Structured rewrites of functions from 08C71D00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C71D00 {

using namespace gt::game::structured;

// Stream insertion of the value a1 into the stream a0 through the facet at ios+0x80 (virtual +0x24), inside a sentry. Returns the stream.
void func_08C71D00(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const Saved callers(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u},
                                          {21u, 0x44u}, {31u, 0x48u}});
    const u32 sentry = frame.at(0x10u);
    call(rt, ctx, 0x08C70314u, {sentry, stream});
    if (u8_at(rt, sentry) != 0u) {
        const u32 ios = stream + word(rt, word(rt, stream) - 0xCu);
        const u32 facet = word(rt, ios + 0x80u);
        if (facet == 0u) {
            // no facet: 0x08B5A9FC raises and 0x08B62198 catches; the badbit at +0x14 is set, then 0x08B62260 ends the
            // catch when bit 0 of the word at +0x10 is clear, else the exception is rethrown.
            call(rt, ctx, 0x08B5A9FCu);
            call(rt, ctx, 0x08B62198u);
            const u32 state_object = stream + word(rt, word(rt, stream) - 0xCu);
            const u32 bad = word(rt, state_object + 0x14u) | 1u;
            const bool already_bad = (word(rt, state_object + 0x10u) & 1u) != 0u;
            put(rt, state_object + 0x14u, bad);
            if (!already_bad) {
                call(rt, ctx, 0x08B62260u);
            } else {
                call(rt, ctx, 0x08B6250Cu);
                // The handler code that follows has no way out: it repeats until one of the calls unwinds.
                for (;;) {
                    if (call(rt, ctx, 0x08B62318u) == 0u) {
                        const u32 base = word(rt, frame.at(0x14u));
                        const u32 head = base + word(rt, word(rt, base) - 0xCu);
                        const u32 slot_object = word(rt, head + 0x78u);
                        if (slot_object != 0u && call_virtual(rt, ctx, slot_object, 0x18u, {slot_object}) == 0xFFFFFFFFu) {
                            const u32 current = word(rt, frame.at(0x14u));
                            const u32 failed = current + word(rt, word(rt, current) - 0xCu);
                            call(rt, ctx, 0x08C54CFCu, {failed, word(rt, failed + 0x14u) | 1u});
                        }
                    }
                    call(rt, ctx, 0x08B75710u, {ios});
                    call(rt, ctx, 0x08B6250Cu);
                }
            }
        } else {
            const u32 position = word(rt, ios + 0x78u);
            if (u8_at(rt, ios + 0x75u) == 0u) {
                put8(rt, ios + 0x74u, call(rt, ctx, 0x08C5477Cu, {ios, 0x20u}));
                put8(rt, ios + 0x75u, 1u);
            }
            const u32 selector = static_cast<u32>(s8_at(rt, ios + 0x74u));
            const u32 scratch = frame.at(0x08u);
            put8(rt, scratch + 4u, position < 1u ? 1u : 0u);
            put(rt, scratch, position);
            const u32 answer = call_virtual(rt, ctx, facet, 0x24u, {facet, scratch, ios, selector, value});
            const u32 flag = given_high(ctx);
            put(rt, frame.at(0x0u), answer);
            put(rt, frame.at(0x20u), answer);
            put(rt, frame.at(0x24u), flag);
            put8(rt, frame.at(4u), flag & 0xFFu);
            if ((flag & 0xFFu) != 0u) {
                const u32 state_object = stream + word(rt, word(rt, stream) - 0xCu);
                call(rt, ctx, 0x08C54CFCu, {state_object, word(rt, state_object + 0x14u) | 1u});
            }
        }
    }
    const u32 handle = word(rt, frame.at(0x14u));
    const u32 head = handle + word(rt, word(rt, handle) - 0xCu);
    if ((word(rt, head + 0xCu) & 0x2000u) != 0u && call(rt, ctx, 0x08B62318u) == 0u) {
        const u32 slot_object = word(rt, head + 0x78u);
        if (slot_object == 0u || call_virtual(rt, ctx, slot_object, 0x18u, {slot_object}) == 0xFFFFFFFFu) {
            const u32 base = word(rt, frame.at(0x14u));
            const u32 state_object = base + word(rt, word(rt, base) - 0xCu);
            call(rt, ctx, 0x08C54CFCu, {state_object, word(rt, state_object + 0x14u) | 1u});
        }
    }
    give(ctx, stream);
}

} // namespace st_08C71D00
} // namespace gt::game

GT_DECOMP(0x08C71D00u, gt::game::st_08C71D00::func_08C71D00, gt::ReturnKind::Word);
