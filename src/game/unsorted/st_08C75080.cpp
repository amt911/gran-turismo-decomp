// Structured rewrites of functions from 08C75080 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C75080 {

using namespace gt::game::structured;

// String member (a0 = string, a1 = position, a2 = count, a3 unused, t0 = a signed byte): cuts count to what the string has
// past position and tail-calls 0x08C74FAC(a0, position, min(count, rest), a3, (s32)(s8)t0); a position past the length throws.
void func_08C75080(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 unused = argument(ctx, 3);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 4))));
    GuestFrame frame(ctx, 0x10u);
    const u32 length = word(rt, word(rt, string) - 0xCu);
    if (length < position) {
        give(ctx, 1u);  // the failed `length < position` test
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58D8u});
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    give(ctx, count < rest ? 1u : 0u);  // the failed `count < rest` test
    tail_call(ctx, 0x08C74FACu, {string, position, taken, unused, filler});
}

// Appends count (a3) characters from position a2 of the string a1 onto the string a0: a position past the other length throws
// 0x08B5AEDC; the count is cut to what is left; zero returns the string; a shared or too-small buffer grows through
// 0x08C75840 (the other's data is read again after it); then a byte or guest::memcpy, the length, flag and terminator.
void func_08C75C94(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    u32 source = word(rt, other);
    const u32 other_length = word(rt, source - 0xCu);
    if (other_length < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB591Cu});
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

} // namespace st_08C75080
} // namespace gt::game

GT_DECOMP(0x08C75080u, gt::game::st_08C75080::func_08C75080, gt::ReturnKind::Word);
GT_DECOMP(0x08C75C94u, gt::game::st_08C75080::func_08C75C94, gt::ReturnKind::Word);
