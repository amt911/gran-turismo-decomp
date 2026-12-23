// Structured rewrites of functions from 08C74D38 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C74D38 {

using namespace gt::game::structured;

// String fill-and-copy: runs 0x08C74B68(destination, offset, length, count), then copies `count` bytes from source to
// word(destination)+offset (a single byte when count is 1); returns destination.
void func_08C74D38(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 offset = argument(ctx, 1);
    const u32 length = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 count = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08C74B68u, {self, offset, length, count});
    if (count == 0u) {
        give(ctx, self);
        return;
    }
    const u32 destination = word(rt, self) + offset;
    if (count == 1u) {
        put8(rt, destination, u8_at(rt, source));
        give(ctx, self);
        return;
    }
    call(rt, ctx, guest::memcpy, {destination, source, count});
    give(ctx, self);
}

// String member (a0 = string, a1 = pointer to the string data, a2 = position, a3 = count): cuts count to what the string
// has past position and tail-calls 0x08C74DD8(a0, data + position, min(count, rest), count); a position past the length throws.
void func_08C74F24(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 data = word(rt, argument(ctx, 1));
    const u32 position = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 length = word(rt, data - 0xCu);
    if (length < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58A0u});
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    give(ctx, count < rest ? 1u : 0u);
    tail_call(ctx, 0x08C74DD8u, {string, data + position, taken, count});
}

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
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58D8u});
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    give(ctx, count < rest ? 1u : 0u);
    tail_call(ctx, 0x08C74FACu, {string, position, taken, unused, filler});
}

// String member (a0 = string, a1 = position, a2 = value, a3 = a signed byte): tail-calls 0x08C74FAC(a0, position, 0, value,
// (s32)(s8)a3); a position past the length throws.
void func_08C75118(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    GuestFrame frame(ctx, 0x10u);
    const u32 length = word(rt, word(rt, string) - 0xCu);
    if (length < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58F0u});
        return;
    }
    tail_call(ctx, 0x08C74FACu, {string, position, 0u, value, filler});
}

// String member (a0 = string, a1 = value, a2 = a signed byte): tail-calls 0x08C74FAC(a0, 0, length, value, (s32)(s8)a2).
void func_08C75158(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    const u32 length = word(rt, word(rt, string) - 0xCu);
    tail_call(ctx, 0x08C74FACu, {string, 0u, length, value, filler});
}

// String member (a0 = string, a1 = end position, a2 = value, a3 = a signed byte): tail-calls 0x08C74FAC(a0, a1 - data, 0,
// value, (s32)(s8)a3) with the string data.
void func_08C751B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    const u32 data = word(rt, string);
    tail_call(ctx, 0x08C74FACu, {string, end - data, 0u, value, filler});
}

// String member (a0 = string, a1 = position, a2 = count): cuts count to what is left past position, calls
// 0x08C74B68(string, position, taken, 0) and returns the string; a position past the length throws.
void func_08C75268(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 length = word(rt, word(rt, string) - 0xCu);
    if (length < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5908u});
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    call(rt, ctx, 0x08C74B68u, {string, position, taken, 0u});
    give(ctx, string);
}

// String member (a0 = string, a1 = position, a2 = pointer to the string data, a3 = count, t0 = limit): cuts limit to what
// the data has past count and tail-calls 0x08C752BC(a0, a1, data + count, min(limit, rest), limit, count); count past the size throws.
void func_08C754BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 data = word(rt, argument(ctx, 2));
    const u32 count = argument(ctx, 3);
    const u32 limit = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    const u32 size = word(rt, data - 0xCu);
    if (size < count) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58F0u});
        return;
    }
    const u32 rest = size - count;
    const u32 taken = limit < rest ? limit : rest;
    give(ctx, limit < rest ? 1u : 0u);
    tail_call(ctx, 0x08C752BCu, {string, position, data + count, taken, limit, count});
}

// String member (a0 = string): if the signed word before the data is non-negative, calls 0x08C75524(string); returns word(string).
void func_08C75648(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 data = word(rt, self);
    GuestFrame frame(ctx, 0x10u);
    if (s32_at(rt, data - 4u) >= 0) {
        call(rt, ctx, 0x08C75524u, {self});
        give(ctx, word(rt, self));
        return;
    }
    give(ctx, data);
}

// String resize (a0 = string, a1 = new length, a2 = a signed byte filler): above 0x3FFFFFFC throws the length error
// (0x08B5ADDC); longer tail-calls 0x08C7598C(a0, new - length, filler); shorter tail-calls 0x08C74B68(a0, new, length - new, 0);
// equal returns 0.
void func_08C75A68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 new_length = argument(ctx, 1);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    GuestFrame frame(ctx, 0x10u);
    if (0x3FFFFFFCu < new_length) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CB5934u});
        return;
    }
    const u32 length = word(rt, word(rt, self) - 0xCu);
    if (length < new_length) {
        tail_call(ctx, 0x08C7598Cu, {self, new_length - length, filler});
        return;
    }
    if (!(new_length < length)) {
        give(ctx, 0u);
        return;
    }
    tail_call(ctx, 0x08C74B68u, {self, new_length, length - new_length, 0u});
}

// String assign (a0 = string, a1 = source): length = strlen(source), then tail-calls 0x08C75AF8(a0, source, length).
void func_08C75C14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 length = call(rt, ctx, guest::strlen, {source});
    tail_call(ctx, 0x08C75AF8u, {self, source, length});
}

// String append (a0 = string, a1 = source): length = strlen(source), then tail-calls 0x08C75AF8(a0, source, length).
void func_08C75C54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 length = call(rt, ctx, guest::strlen, {source});
    tail_call(ctx, 0x08C75AF8u, {self, source, length});
}

} // namespace st_08C74D38
} // namespace gt::game

GT_DECOMP(0x08C74D38u, gt::game::st_08C74D38::func_08C74D38, gt::ReturnKind::Word);
GT_DECOMP(0x08C74F24u, gt::game::st_08C74D38::func_08C74F24, gt::ReturnKind::Word);
GT_DECOMP(0x08C75080u, gt::game::st_08C74D38::func_08C75080, gt::ReturnKind::Word);
GT_DECOMP(0x08C75118u, gt::game::st_08C74D38::func_08C75118, gt::ReturnKind::Word);
GT_DECOMP(0x08C75158u, gt::game::st_08C74D38::func_08C75158, gt::ReturnKind::Word);
GT_DECOMP(0x08C751B0u, gt::game::st_08C74D38::func_08C751B0, gt::ReturnKind::Word);
GT_DECOMP(0x08C75268u, gt::game::st_08C74D38::func_08C75268, gt::ReturnKind::Word);
GT_DECOMP(0x08C754BCu, gt::game::st_08C74D38::func_08C754BC, gt::ReturnKind::Word);
GT_DECOMP(0x08C75648u, gt::game::st_08C74D38::func_08C75648, gt::ReturnKind::Word);
GT_DECOMP(0x08C75A68u, gt::game::st_08C74D38::func_08C75A68, gt::ReturnKind::Word);
GT_DECOMP(0x08C75C14u, gt::game::st_08C74D38::func_08C75C14, gt::ReturnKind::Word);
GT_DECOMP(0x08C75C54u, gt::game::st_08C74D38::func_08C75C54, gt::ReturnKind::Word);
