// Structured rewrites of functions from 08C65F04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C65F04 {

using namespace gt::game::structured;

// Converts the iterator ranges at a1 and a2 with 0x08C684A4 into the temporary string at frame+8 (reserved to 0x20
// first), hands its text to 0x08B61BD8 with t1 and t0 and the first half of the reader's pair, releases the string and
// returns that pair.
void func_08C69534(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_range = argument(ctx, 1);
    const u32 second_range = argument(ctx, 2);
    const u32 format = argument(ctx, 3);
    const u32 flags = argument(ctx, 4);
    const u32 last_value = argument(ctx, 5);
    GuestFrame frame(ctx, 0x70u);
    const Saved callers(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u},
                                          {21u, 0x54u}, {22u, 0x58u}, {23u, 0x5Cu}, {31u, 0x60u}});
    const u32 second_stream = word(rt, second_range);
    const u32 first_position = word(rt, first_range + 4u);
    const u32 first_stream = word(rt, first_range);
    const u32 second_position = word(rt, second_range + 4u);
    put(rt, frame.at(0x20u), first_position);
    put(rt, frame.at(0x18u), second_position);
    put(rt, frame.at(0x1Cu), first_stream);
    put(rt, frame.at(0x14u), second_stream);
    put(rt, frame.at(8u), 0x08D77498u + 0xCu);
    call(rt, ctx, 0x08C75840u, {frame.at(8u), 0x20u, 0x08D77498u + 0xCu});
    const GuestResult converted = call_full(rt, ctx, 0x08C684A4u,
                                            {self, frame.at(0x1Cu), frame.at(0x14u), format, flags, frame.at(8u)});
    put(rt, frame.at(0x1Cu), converted.v0);
    put(rt, frame.at(0x20u), converted.v1);
    put(rt, frame.at(0x30u), converted.v0);
    put(rt, frame.at(0x34u), converted.v1);
    const u32 text = word(rt, frame.at(8u));
    put(rt, frame.at(4u), call(rt, ctx, 0x08B5C230u));
    call(rt, ctx, 0x08B61BD8u, {text, last_value, flags, frame.at(4u)});
    const u32 stream = word(rt, frame.at(0x1Cu));
    const u32 position = word(rt, frame.at(0x20u));
    put(rt, frame.at(0xCu), stream);
    put(rt, frame.at(0x10u), position);
    // Drop the counted string at frame+8: the shared empty representation 0x08D77498 is left alone, otherwise
    // 0x08B60804 drops a reference on text-4 and, when it was the last, 0x08C74884 frees the representation.
    const u32 data = word(rt, frame.at(8u));
    const u32 header = data - 0xCu;
    give(ctx, 0x08D77498u);
    if (header != 0x08D77498u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08C74884u, {header, frame.at(0u)});
        }
    }
    give_pair(ctx, word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u)));
}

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
            // no facet: 0x08B5A9FC raises, 0x08B62198 allocates the exception, then 0x08B62260 when the stream's state
            // has bit 0 clear, the badbit at +0x14 is set and 0x08B75710 rethrows.
            call(rt, ctx, 0x08B5A9FCu);
            call(rt, ctx, 0x08B62198u);
            const u32 state_object = stream + word(rt, word(rt, stream) - 0xCu);
            const u32 bad = word(rt, state_object + 0x14u) | 1u;
            const bool already_bad = (word(rt, state_object + 0x10u) & 1u) != 0u;
            put(rt, state_object + 0x14u, bad);
            if (!already_bad) call(rt, ctx, 0x08B62260u);
            call(rt, ctx, 0x08B75710u, {stream});
            call(rt, ctx, 0x08B6250Cu);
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

} // namespace st_08C65F04
} // namespace gt::game

GT_DECOMP(0x08C69534u, gt::game::st_08C65F04::func_08C69534, gt::ReturnKind::Word);
GT_DECOMP(0x08C71D00u, gt::game::st_08C65F04::func_08C71D00, gt::ReturnKind::Word);
