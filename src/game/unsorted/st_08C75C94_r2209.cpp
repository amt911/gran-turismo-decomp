// Structured rewrites of functions from 08C75C94 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C75C94_r2209 {

using namespace gt::game::structured;

// Appends count (a3) characters from position a2 of the string a1 onto the string a0: a position past the other length throws
// 0x08B5AEDC; the count is cut to what is left; zero returns the string; a shared or too-small buffer grows through
// 0x08C75840 (the other's data is read again after it); then a byte or guest::memcpy, the length, flag and terminator.
void func_08C75C94(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), argument(ctx, 4));
    put(rt, frame.at(0x4u), argument(ctx, 5));
    put(rt, frame.at(0x8u), argument(ctx, 6));
    put(rt, frame.at(0xCu), argument(ctx, 7));
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    u32 source = word(rt, other);
    const u32 other_length = word(rt, source - 0xCu);
    if (other_length < position) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB591Cu});
        call(rt, ctx, 0x08C75D90u);  // no epilogue: falls into the next function
        return;
    }
    const u32 rest = other_length - position;
    const u32 copied = count < rest ? count : rest;
    if (copied == 0u) {
        give(ctx, string);
        return;
    }
    u32 data = word(rt, string);
    const u32 length = word(rt, data - 0xCu);
    const u32 new_length = copied + length;
    bool grow = word(rt, data - 8u) < new_length;
    if (!grow) grow = signed_of(word(rt, data - 4u)) > 0;
    if (grow) {
        call(rt, ctx, 0x08C75840u, {string, new_length});
        source = word(rt, other);
        data = word(rt, string);
    }
    u32 start = data + word(rt, data - 0xCu);
    if (copied == 1u) {
        put8(rt, start, u8_at(rt, source + position));
    } else {
        call(rt, ctx, 0x08B79A88u, {start, source + position, copied});
    }
    data = word(rt, string);
    start = data + new_length;
    put(rt, data - 4u, 0u);
    put(rt, data - 0xCu, new_length);
    put8(rt, start, u8_at(rt, 0x08CDBE28u));
    give(ctx, string);
}

} // namespace st_08C75C94_r2209
} // namespace gt::game

GT_DECOMP(0x08C75C94u, gt::game::st_08C75C94_r2209::func_08C75C94, gt::ReturnKind::Word);
