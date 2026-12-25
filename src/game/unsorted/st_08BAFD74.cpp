// Structured rewrites of functions from 08BAFD74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BAFD74 {

using namespace gt::game::structured;

// Replaces count bytes at position in the buffer *self with the bytes at source; reports out-of-range cases through
// 0x08B5AEDC / 0x08B5ADDC(0x08CA09E0), tail-calls 0x08B94540(self, position, 0, count, count) when the source is outside
// the buffer or it is shared, else reallocates with 0x08B943A0(self, position, 0, count) and moves the bytes.
void func_08BAFD74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, self);
    const u32 length = word(rt, data - 0xCu);
    u32 remaining = length;
    if (remaining < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CA09E0u, position, source, count});
        remaining = given_high(ctx);
    }
    if (0x3FFFFFFCu - remaining < count) {
        call(rt, ctx, 0x08B5ADDCu, {0x08CA09E0u});
        remaining = given_high(ctx);
    }
    if (source < data) {
        give(ctx, self);
        tail_call(ctx, 0x08B94540u, {self, position, 0u, count, count}, {});
        return;
    }
    if (data + remaining < source) {
        give(ctx, self);
        tail_call(ctx, 0x08B94540u, {self, position, 0u, count, count}, {});
        return;
    }
    if (signed_of(word(rt, data - 4u)) > 0) {
        give(ctx, self);
        tail_call(ctx, 0x08B94540u, {self, position, 0u, count, count}, {});
        return;
    }
    const u32 distance = source - data;
    call(rt, ctx, 0x08B943A0u, {self, position, 0u, count, source});
    const u32 new_data = word(rt, self);
    const u32 new_source = new_data + distance;
    const u32 end = new_source + count;
    const u32 destination = new_data + position;
    const auto move = [&](u32 to, u32 from, u32 bytes) {
        if (bytes == 1u) put8(rt, to, u8_at(rt, from));
        else call(rt, ctx, 0x08B79A88u, {to, from, bytes});
    };
    if (destination < end) {
        if (new_source >= destination) {
            move(destination, end, count);
        } else {
            const u32 offset = destination - new_source;
            move(destination, new_source, offset);
            move(destination + offset, destination + count, count - offset);
        }
    } else {
        move(destination, new_source, count);
    }
    give(ctx, self);
}

} // namespace st_08BAFD74
} // namespace gt::game

GT_DECOMP(0x08BAFD74u, gt::game::st_08BAFD74::func_08BAFD74, gt::ReturnKind::Word);
