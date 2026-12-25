// Structured rewrites of functions from 08B86674 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B86674 {

using namespace gt::game::structured;

// basic_string::resize(self, size, fill): appends size - length copies of fill, or cuts the tail down to size;
// a size above 0x3FFFFFFC is the length error (0x08B5ADDC does not return).
void func_08B86674(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 size = argument(ctx, 1);
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    u32 length;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{31u, 0x0u}});
        length = word(rt, word(rt, self) - 0xCu);
        if (size > 0x3FFFFFFCu) {
            give(ctx, 1u);
            const GuestResult result = call_full(rt, ctx, 0x08B5ADDCu,
                                                 {0x08C97C18u, size, length, argument(ctx, 3), fill});
            size = result.a1;  // should the error return, the original goes on with a1 as the callee left it
        }
    }
    if (length < size) {
        give(ctx, 1u);
        tail_call(ctx, 0x08B86598u, {self, size - length, fill});
        return;
    }
    give(ctx, 0u);
    if (size < length) tail_call(ctx, 0x08B8634Cu, {self, size, length - size, 0u});
}

// Assigns the `count` bytes at `begin` to the string at `self`. A source outside its buffer, or a buffer whose word at -4 is
// positive, is handed to 0x08B94540; otherwise the bytes are copied in place and self is returned.
void func_08B945C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 begin = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    u32 data = word(rt, self);
    {
        GuestFrame frame(ctx, 0x10u);
        u32 length = word(rt, data - 0xCu);
        if (count > 0x3FFFFFFCu) {
            // The call throws. Should it return, the original goes on with the a0, a1 and v1 it leaves.
            const u32 left_a1 = call_full(rt, ctx, 0x08B5ADDCu, {0x08C9F6DCu}).a1;
            data = argument(ctx, 0);
            begin = left_a1;
            length = given_high(ctx);
        }
        const bool outside = begin < data || data + length < begin;
        if (!outside && s32_at(rt, data - 4u) <= 0) {
            const u32 offset = begin - data;
            u32 target = data;
            if (offset >= count) {
                if (count == 1u) {
                    put8(rt, data, u8_at(rt, begin));
                } else {
                    call(rt, ctx, guest::memcpy, {data, begin, count});
                }
                target = word(rt, self);
            } else if (offset != 0u) {
                if (count == 1u) {
                    put8(rt, data, u8_at(rt, begin));
                } else {
                    call(rt, ctx, guest::memmove, {data, begin, count});
                }
                target = word(rt, self);
            }
            put(rt, target - 4u, 0u);
            put(rt, target - 0xCu, count);
            put8(rt, target + count, u8_at(rt, 0x08CBF760u));
            give(ctx, self);
            return;
        }
        give(ctx, outside ? 1u : static_cast<u32>(s32_at(rt, data - 4u)));
    }
    tail_call(ctx, 0x08B94540u, {self, 0u, word(rt, data - 0xCu), begin, count});
}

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

} // namespace st_08B86674
} // namespace gt::game

GT_DECOMP(0x08B86674u, gt::game::st_08B86674::func_08B86674, gt::ReturnKind::Word);
GT_DECOMP(0x08B945C4u, gt::game::st_08B86674::func_08B945C4, gt::ReturnKind::Word);
GT_DECOMP(0x08BAFD74u, gt::game::st_08B86674::func_08BAFD74, gt::ReturnKind::Word);
