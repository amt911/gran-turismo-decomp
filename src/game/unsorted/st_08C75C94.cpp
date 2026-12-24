// Structured rewrites of functions from 08C75C94 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C75C94 {

using namespace gt::game::structured;

// Appends a3 characters from position a2 of the string a1 onto the string a0: a position past the other length throws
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
        give(ctx, 1u);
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

// Clamps `count` to what is left of the string at *a3 past `position` (t0) and tail calls 0x08C75FF8(a0, a1, a2, data, length).
// A position past the end goes to the error report 0x08B5AEDC, which is taken not to return.
void func_08C762D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 position = argument(ctx, 4);
    const u32 count = argument(ctx, 5);
    u32 data = 0u;
    u32 length = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{31u, 0x0u}});
        const u32 text = word(rt, argument(ctx, 3));
        const u32 size = word(rt, text - 0xCu);
        if (size < position) {
            give(ctx, 1u);  // the `size < position` test
            call(rt, ctx, 0x08B5AEDCu, {0x08CB58D8u});
            return;
        }
        const u32 remaining = size - position;
        const bool fits = count < remaining;
        data = text + position;
        length = fits ? count : remaining;
        give(ctx, fits ? 1u : 0u);
    }
    tail_call(ctx, 0x08C75FF8u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), data, length, count, position});
}

// File buffer open(buffer = a0, name = a1, mode = a2): returns the buffer, or 0 when already open, when the open fails or
// when the seek to the end asked by mode bit 1 fails (the file is then closed again).
void func_08C7835C(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const Saved callers(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {31u, 0x50u}});
    const u32 file = buffer + 0x24u;
    if (call(rt, ctx, 0x08B61534u, {file}) != 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B615E0u, {file, name, mode, 0x1B4u});
    if (call(rt, ctx, 0x08B61534u, {file}) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08C76AA4u, {buffer});
    const u32 start = word(rt, buffer + 0x78u);
    u32 area[6];
    for (u32 i = 0u; i < 6u; ++i) area[i] = word(rt, buffer + 0x30u + i * 4u);
    put(rt, buffer + 0xCu, start);
    for (u32 i = 0u; i < 6u; ++i) put(rt, buffer + 0x60u + i * 4u, area[i]);
    put(rt, buffer + 0x2Cu, mode);
    put8(rt, buffer + 0x81u, 0u);
    put8(rt, buffer + 0x82u, 0u);
    put(rt, buffer + 4u, start);
    put(rt, buffer + 8u, start);
    put(rt, buffer + 0x14u, 0u);
    put(rt, buffer + 0x10u, 0u);
    put(rt, buffer + 0x18u, 0u);
    for (u32 i = 0u; i < 6u; ++i) put(rt, buffer + 0x48u + i * 4u, area[i]);
    if ((mode & 2u) != 0u) {
        // seekoff(result, buffer, offset 0, from the end = 2, mode)
        call_virtual(rt, ctx, buffer, 0x10u, {frame.at(0x20u), buffer, 0u, 0u, 2u, mode});
        const u32 fields[8] = {word(rt, frame.at(0x20u)), word(rt, frame.at(0x24u)), word(rt, frame.at(0x28u)),
                               word(rt, frame.at(0x2Cu)), word(rt, frame.at(0x30u)), word(rt, frame.at(0x34u)),
                               word(rt, frame.at(0x38u)), word(rt, frame.at(0x3Cu))};
        for (u32 i = 0u; i < 8u; ++i) put(rt, frame.at(i * 4u), fields[i]);
        const u32 position = fields[0];
        const u32 state = fields[1];
        if (position == 0xFFFFFFFFu && state == 0xFFFFFFFFu) {
            call(rt, ctx, 0x08C78130u, {buffer});
            give(ctx, 0u);
            return;
        }
    }
    give(ctx, buffer);
}

} // namespace st_08C75C94
} // namespace gt::game

GT_DECOMP(0x08C75C94u, gt::game::st_08C75C94::func_08C75C94, gt::ReturnKind::Word);
GT_DECOMP(0x08C762D4u, gt::game::st_08C75C94::func_08C762D4, gt::ReturnKind::Word);
GT_DECOMP(0x08C7835Cu, gt::game::st_08C75C94::func_08C7835C, gt::ReturnKind::Word);
