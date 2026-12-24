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
GT_DECOMP(0x08C75158u, gt::game::st_08C74D38::func_08C75158, gt::ReturnKind::Word);
GT_DECOMP(0x08C751B0u, gt::game::st_08C74D38::func_08C751B0, gt::ReturnKind::Word);
GT_DECOMP(0x08C75648u, gt::game::st_08C74D38::func_08C75648, gt::ReturnKind::Word);
GT_DECOMP(0x08C75C14u, gt::game::st_08C74D38::func_08C75C14, gt::ReturnKind::Word);
GT_DECOMP(0x08C75C54u, gt::game::st_08C74D38::func_08C75C54, gt::ReturnKind::Word);
