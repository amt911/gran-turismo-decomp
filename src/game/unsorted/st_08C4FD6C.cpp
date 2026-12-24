// Structured rewrites of functions from 08C4FD6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C4FD6C {

using namespace gt::game::structured;

namespace {

// A value below `limit` stays as it is; the others are moved up by `span`.
static u32 wrapped_r258(u32 value, u32 limit, u32 span) {
    return value < limit ? value : value + span;
}

// 0x08B1EF70(source)'s scale times `factor`, truncated as an unsigned integer the way the compiler does it.
static u32 scaled_to_unsigned_r258(float scale, u32 factor) {
    const float product = scale * static_cast<float>(factor);
    if (2147483648.0f <= product) return static_cast<u32>(gt::trunc_word(product - 2147483648.0f)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(product));
}

} // namespace

// Converts the iterator ranges at a1 and a2 (with the facet reader 0x08C637BC when the byte a3 is non-zero, else
// 0x08C61C54) into the temporary string at frame+8, hands its text to 0x08B61A80 with t2 and t1, releases the string
// and returns the converter's pair.
void func_08C64BB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_range = argument(ctx, 1);
    const u32 second_range = argument(ctx, 2);
    const u32 wide = argument(ctx, 3) & 0xFFu;
    const u32 format = argument(ctx, 4);
    const u32 flags = argument(ctx, 5);
    const u32 last_value = argument(ctx, 6);
    GuestFrame frame(ctx, 0x60u);
    const Saved callers(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {20u, 0x50u}, {21u, 0x54u}, {31u, 0x58u}});
    const u32 first_position = word(rt, first_range + 4u);
    const u32 first_stream = word(rt, first_range);
    const u32 second_stream = word(rt, second_range);
    const u32 second_position = word(rt, second_range + 4u);
    put(rt, frame.at(0x1Cu), first_stream);
    put(rt, frame.at(0x20u), first_position);
    put(rt, frame.at(0x18u), second_position);
    put(rt, frame.at(0x14u), second_stream);
    put(rt, frame.at(8u), 0x08D77498u + 0xCu);
    const u32 converter = wide != 0u ? 0x08C637BCu : 0x08C61C54u;
    const GuestResult converted = call_full(rt, ctx, converter,
                                            {self, frame.at(0x1Cu), frame.at(0x14u), format, flags, frame.at(8u)});
    put(rt, frame.at(0x1Cu), converted.v0);
    put(rt, frame.at(0x20u), converted.v1);
    put(rt, frame.at(0x30u), converted.v0);
    put(rt, frame.at(0x34u), converted.v1);
    const u32 text = word(rt, frame.at(8u));
    put(rt, frame.at(4u), call(rt, ctx, 0x08B5C230u));
    call(rt, ctx, 0x08B61A80u, {text, last_value, flags, frame.at(4u)});
    const u32 stream = word(rt, frame.at(0x1Cu));
    const u32 position = word(rt, frame.at(0x20u));
    put(rt, frame.at(0xCu), stream);
    put(rt, frame.at(0x10u), position);
    const u32 data = word(rt, frame.at(8u));
    const u32 header = data - 0xCu;
    give(ctx, 0x08D77498u);
    if (header != 0x08D77498u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08C74884u, {header, frame.at(0u)});
    }
    give_pair(ctx, word(rt, frame.at(0xCu)), word(rt, frame.at(0x10u)));
}

} // namespace st_08C4FD6C
} // namespace gt::game

GT_DECOMP(0x08C64BB4u, gt::game::st_08C4FD6C::func_08C64BB4, gt::ReturnKind::DoubleWord);
