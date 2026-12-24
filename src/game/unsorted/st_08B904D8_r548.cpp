// Structured rewrites of functions from 08B904D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B904D8_r548 {

using namespace gt::game::structured;

namespace {

// A move of `bytes` bytes: a single byte inline, else through 0x08B79A88.
static void move_bytes_r548(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from, u32 bytes) {
    if (bytes == 1u) put8(rt, to, u8_at(rt, from));
    else call(rt, ctx, 0x08B79A88u, {to, from, bytes});
}

} // namespace

// reserve(vector, count) for 16-byte elements (begin, end, capacity end): moves the elements to a new block of `count` if the
// capacity is smaller. More than 0x0FFFFFFF elements raises the length error.
void func_08B904D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 vector = self;
    u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (0x0FFFFFFFu < count) {
        call(rt, ctx, 0x08B5ADDCu, {0x08C9F59Cu});  // throws
        // Should it return, the original goes on with whatever it left in the argument registers.
        vector = argument(ctx, 0);
        count = argument(ctx, 1);
    }
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const u32 capacity = static_cast<u32>(signed_of(capacity_end - begin) >> 4);
    if (!(capacity < count)) {
        give(ctx, 0u);  // the failed `capacity < count` test
        return;
    }
    const u32 end = word(rt, vector + 4u);
    const u32 used = static_cast<u32>(signed_of(end - begin) >> 4);
    u32 block = 0u;
    u32 bytes = 0u;
    if (count != 0u) {
        bytes = count * 16u;
        block = call(rt, ctx, 0x08B35DA0u, {bytes});
    }
    call(rt, ctx, 0x08B9045Cu, {begin, end, block, frame.at(0u)});
    const u32 old_begin = word(rt, self);
    const u32 old_end = word(rt, self + 4u);
    call(rt, ctx, 0x08B8FE44u, {old_begin, old_end, frame.at(1u)});
    const u32 old_block = word(rt, self);
    if (old_block != 0u) call(rt, ctx, 0x08B35254u, {old_block});
    put(rt, self + 8u, block + bytes);
    put(rt, self + 4u, block + used * 16u);
    put(rt, self, block);
    give(ctx, block + used * 16u);
}

// Clones the 0x20-byte object at `source` into a new block from 0x08B62344(0x20) with vtable 0x08CC0308; fields +4..+0x1C
// are copied and the new block is returned in v0.
void func_08B9ED9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {0x20u});
    put(rt, copy, 0x08CC0308u);
    // All fields are read before the first is written: the two objects may overlap.
    const u32 field_1C = word(rt, source + 0x1Cu);
    const u32 field_4 = word(rt, source + 4u);
    const u32 field_8 = word(rt, source + 8u);
    const u32 field_C = word(rt, source + 0xCu);
    const u32 field_10 = word(rt, source + 0x10u);
    const u32 field_14 = word(rt, source + 0x14u);
    const u32 field_18 = word(rt, source + 0x18u);
    put(rt, copy + 0x1Cu, field_1C);
    put(rt, copy + 4u, field_4);
    put(rt, copy + 8u, field_8);
    put(rt, copy + 0xCu, field_C);
    put(rt, copy + 0x10u, field_10);
    put(rt, copy + 0x14u, field_14);
    put(rt, copy + 0x18u, field_18);
}

// Destroys the object at a0: 0x08CC1918 vtable, clears the three records from +0x40 down to +0x28 through 08BA76B8 and
// frees each held pointer with guest::free, releases the node at +0x1C, calls 08B8E5D8(+8, +0xC, sp), frees +8, then sets
// the 0x08CBF518 vtable and calls 08B64654.
void func_08BA7990(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08CC1918u);
    const u32 first = self + 0x28u;
    if (first != 0u) {
        for (u32 node = self + 0x40u;; node -= 0xCu) {
            call(rt, ctx, 0x08BA76B8u, {word(rt, node), word(rt, node + 4u), frame.at(1u)});
            const u32 held = word(rt, node);
            if (held != 0u) call(rt, ctx, guest::free, {held});
            if (node == first) break;
        }
    }
    const u32 element = word(rt, self + 0x1Cu);
    put(rt, self, 0x08CC18E0u);
    if (element != 0u) release_block(rt, ctx, element);
    call(rt, ctx, 0x08B8E5D8u, {word(rt, self + 8u), word(rt, self + 0xCu), frame.at(0u)});
    const u32 member = word(rt, self + 8u);
    if (member != 0u) call(rt, ctx, guest::free, {member});
    put(rt, self, 0x08CBF518u);
    give(ctx, 0x08CBF518u);
    call(rt, ctx, 0x08B64654u, {self});
}

// Moves the 0xAC-byte records from source up to the end at self+4 down to destination (word at +0xA4 not copied), calls
// 08BAAD78 with the new end and the old one, lowers self+4 by the aligned distance and returns destination (a1).
void func_08BAAD9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 words = signed_of(word(rt, self + 4u) - source) >> 2;
    const s32 records = signed_of(static_cast<u32>(words) * 0x2FA0BE83u);
    u32 to = destination;
    u32 from = source;
    for (s32 i = 0; i < records; ++i) {
        const bool misaligned = ((from | to) & 3u) != 0u;
        for (u32 chunk = 0u; chunk < 0xA0u; chunk += 0x10u) {
            u32 block[4];
            for (u32 k = 0u; k < 4u; ++k) {
                const u32 at = from + chunk + k * 4u;
                block[k] = misaligned ? unaligned_word(rt, at) : word(rt, at);
            }
            for (u32 k = 0u; k < 4u; ++k) {
                const u32 at = to + chunk + k * 4u;
                if (misaligned) put_unaligned(rt, at, block[k]);
                else put(rt, at, block[k]);
            }
        }
        if (misaligned) put_unaligned(rt, to + 0xA0u, unaligned_word(rt, from + 0xA0u));
        else put(rt, to + 0xA0u, word(rt, from + 0xA0u));
        put(rt, to + 0xA8u, word(rt, from + 0xA8u));
        from += 0xACu;
        to += 0xACu;
    }
    call(rt, ctx, 0x08BAAD78u, {to, word(rt, self + 4u), frame.at(0u)});
    put(rt, self + 4u, word(rt, self + 4u) - ((source - destination) & ~3u));
    give(ctx, destination);
}

// Replaces count bytes at position in the buffer *self with the bytes at source. Reports out-of-range cases through
// 0x08B5AEDC / 0x08B5ADDC(0x08CA09E0); tail-calls 0x08B94540(self, position, 0, source, count) when the source is outside
// the buffer or it is shared, else reallocates with 0x08B943A0(self, position, 0, count) and moves the bytes. Returns self.
void func_08BAFD74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    u32 status;
    u32 replacement = source;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 data = word(rt, self);
        u32 length = word(rt, data - 0xCu);
        // What the range checks read is not preserved across the error calls.
        u32 checked_source = source;
        u32 checked_count = count;
        if (length < position) {
            give_pair(ctx, 1u, length);
            call(rt, ctx, 0x08B5AEDCu, {0x08CA09E0u, position, source, count, source});
            length = given_high(ctx);
            checked_source = argument(ctx, 2);
            checked_count = argument(ctx, 3);
            replacement = argument(ctx, 4);
        }
        const bool too_long = 0x3FFFFFFCu - length < checked_count;
        status = checked_source < data ? 1u : 0u;
        if (too_long) {
            give_pair(ctx, status, length);
            call(rt, ctx, 0x08B5ADDCu, {0x08CA09E0u, argument(ctx, 1), checked_source, checked_count, replacement});
            status = given(ctx);
            length = given_high(ctx);
            checked_source = argument(ctx, 2);
            replacement = argument(ctx, 4);
        }
        if (status == 0u) {
            status = data + length < checked_source ? 1u : 0u;
            if (status == 0u) {
                status = word(rt, data - 4u);
                if (signed_of(status) <= 0) {
                    const u32 distance = replacement - data;
                    give_pair(ctx, status, length);
                    call(rt, ctx, 0x08B943A0u, {self, position, 0u, count, replacement});
                    const u32 new_data = word(rt, self);
                    const u32 new_source = new_data + distance;
                    const u32 end = new_source + count;
                    const u32 destination = new_data + position;
                    if (destination >= end) {
                        move_bytes_r548(rt, ctx, destination, new_source, count);
                    } else if (new_source >= destination) {
                        move_bytes_r548(rt, ctx, destination, end, count);
                    } else {
                        const u32 offset = destination - new_source;
                        move_bytes_r548(rt, ctx, destination, new_source, offset);
                        move_bytes_r548(rt, ctx, destination + offset, destination + count, count - offset);
                    }
                    give(ctx, self);
                    return;
                }
            }
        }
    }
    give(ctx, status);
    tail_call(ctx, 0x08B94540u, {self, position, 0u, replacement, count});
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC3D88 and the four words of source, swaps it into *slot and
// destroys the old holder through its virtual at +4 (tail call). Returns the new holder when the old one was null.
void func_08BB9B04(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 old;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, object, 0x08CC3D88u);
        // All words are read before the first is written: the two may overlap.
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 fourth = word(rt, source + 0xCu);
        const u32 third = word(rt, source + 8u);
        put(rt, object + 8u, second);
        put(rt, object + 4u, first);
        put(rt, object + 0xCu, third);
        put(rt, object + 0x10u, fourth);
        old = word(rt, slot);
        put(rt, slot, object);
        if (old == 0u) return;
    }
    const u32 table = word(rt, old);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 4u), {old});
}

} // namespace st_08B904D8_r548
} // namespace gt::game

GT_DECOMP(0x08B904D8u, gt::game::st_08B904D8_r548::func_08B904D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B9ED9Cu, gt::game::st_08B904D8_r548::func_08B9ED9C, gt::ReturnKind::Word);
GT_DECOMP(0x08BA7990u, gt::game::st_08B904D8_r548::func_08BA7990, gt::ReturnKind::Word);
GT_DECOMP(0x08BAAD9Cu, gt::game::st_08B904D8_r548::func_08BAAD9C, gt::ReturnKind::Word);
GT_DECOMP(0x08BAFD74u, gt::game::st_08B904D8_r548::func_08BAFD74, gt::ReturnKind::Word);
GT_DECOMP(0x08BB9B04u, gt::game::st_08B904D8_r548::func_08BB9B04, gt::ReturnKind::Word);
