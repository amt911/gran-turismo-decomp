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

} // namespace st_08C65F04
} // namespace gt::game

GT_DECOMP(0x08C69534u, gt::game::st_08C65F04::func_08C69534, gt::ReturnKind::Word);
