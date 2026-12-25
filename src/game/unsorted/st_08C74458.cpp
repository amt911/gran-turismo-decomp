// Structured rewrites of functions from 08C74458 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C74458 {

using namespace gt::game::structured;

// Copies a string (a0: length at +0, bytes at +0xC) into a fresh block from 0x08C74398 (a1 = passed on as its third argument,
// a2 = extra length): writes the length, the zero word at block+8 and the terminator. Returns the byte area (block + 0xC).
void func_08C74458(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 allocator = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 block = call(rt, ctx, 0x08C74398u, {word(rt, string) + extra, word(rt, string + 4u), allocator});
    u32 length = word(rt, string);
    const u32 area = block + 0xCu;
    u32 terminator;
    if (length == 1u) {
        const u32 only_byte = u8_at(rt, string + 0xCu);
        terminator = u8_at(rt, 0x08CDBE28u);
        put8(rt, area, only_byte);
        length = word(rt, string);
    } else {
        if (length != 0u) {
            call(rt, ctx, guest::memcpy, {area, string + 0xCu, length});
            length = word(rt, string);
        }
        terminator = u8_at(rt, 0x08CDBE28u);
    }
    put(rt, block, length);
    put(rt, block + 8u, 0u);
    put8(rt, length + area, terminator);
    give(ctx, area);
}

// Grows the string's buffer (a0 = string, a1 = requested length) when it does not fit or is shared: 0x08C74458 copies into a
// new block, then unless the data is the shared empty 0x08D77498, 0x08B60804 drops a reference and, if that was the last,
// 0x08C74884 disposes it. Stores the new block at *a0.
void func_08C75840(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 requested = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 data = word(rt, string);
    if (word(rt, data - 8u) == requested) {
        const u32 flag = word(rt, data - 4u);
        give(ctx, flag);
        if (signed_of(flag) <= 0) return;
    }
    const u32 length = word(rt, data - 0xCu);
    const u32 wanted = requested < length ? length : requested;
    const u32 block = call(rt, ctx, 0x08C74458u, {data - 0xCu, frame.at(0u), wanted - length});
    const u32 header = word(rt, string) - 0xCu;
    give(ctx, 0x08D77498u);
    if (header != 0x08D77498u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {header + 8u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08C74884u, {header, frame.at(0u)});
        }
    }
    put(rt, string, block);
}

// Appends one character (a1, sign-extended from a byte) to the string a0: grows the buffer with 0x08C75840 when the length
// plus one exceeds the capacity or it is shared; writes the byte, clears the flag, sets the length and the terminator.
void func_08C758FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 character = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 1))));
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    u32 data = word(rt, string);
    u32 length = word(rt, data - 0xCu);
    const u32 new_length = length + 1u;
    if (word(rt, data - 8u) < new_length || signed_of(word(rt, data - 4u)) > 0) {
        call(rt, ctx, 0x08C75840u, {string, new_length});
        data = word(rt, string);
        length = word(rt, data - 0xCu);
    }
    put8(rt, data + length, character);
    const u32 block = word(rt, string);
    put(rt, block - 4u, 0u);
    put(rt, block - 0xCu, new_length);
    put8(rt, block + new_length, u8_at(rt, 0x08CDBE28u));
    give(ctx, 0x08CE0000u);
}

} // namespace st_08C74458
} // namespace gt::game

GT_DECOMP(0x08C74458u, gt::game::st_08C74458::func_08C74458, gt::ReturnKind::Word);
GT_DECOMP(0x08C75840u, gt::game::st_08C74458::func_08C75840, gt::ReturnKind::Word);
GT_DECOMP(0x08C758FCu, gt::game::st_08C74458::func_08C758FC, gt::ReturnKind::Word);
