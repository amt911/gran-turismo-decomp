// Structured rewrites of functions from 08BAD7F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BAD7F0 {

using namespace gt::game::structured;

// Destructor of the object at self: installs the two vtable words 0x08CC2460 and 0x08CC2590/0x08CC26B4, destroys the 4
// objects at self + 0x375C (stride -0x14) and the 4 at self + 0x3704 (stride -0x1C) through their first virtual, then
// resets the block at self + 0x3698, calls 0x0889E9F4(self + 4) and returns the new vtable 0x08CC24F0.
void func_08BAD7F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = self + 0x3698u;
    put(rt, self, 0x08CC2460u);
    put(rt, block, 0x08CC2590u);
    put(rt, block + 4u, 0x08CC26B4u);
    if (self + 0x3720u != 0u) {
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 entry = self + 0x375Cu - index * 0x14u;
            call_virtual(rt, ctx, entry, 0u, {entry});
        }
    }
    const u32 first = block + 0x18u;
    if (first != 0u && first != block + 0x88u) {
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 entry = block + 0x6Cu - index * 0x1Cu;
            call_virtual(rt, ctx, entry, 0u, {entry});
        }
    }
    put(rt, block, 0x08CBF428u);
    put(rt, block + 4u, 0x08CC16A0u);
    call(rt, ctx, 0x0889E9F4u, {self + 4u});
    put(rt, self, 0x08CC24F0u);
    give(ctx, 0x08CC24F0u);
}

// Replaces count bytes at position in the buffer *self with the bytes at source. Reports out-of-range cases through
// 0x08B5AEDC / 0x08B5ADDC(0x08CA09E0); tail-calls 0x08B94540 when the source is outside the buffer or it is shared, else
// reallocates with 0x08B943A0 and moves the bytes (memcpy, or a single byte inline). Returns self.
void func_08BAFD74(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, self);
    const u32 length = word(rt, data - 0xCu);
    if (length < position) call(rt, ctx, 0x08B5AEDCu, {0x08CA09E0u});
    if (0x3FFFFFFCu - length < count) call(rt, ctx, 0x08B5ADDCu, {0x08CA09E0u});
    if (source < data || data + length < source || signed_of(word(rt, data - 4u)) > 0) {
        tail_call(ctx, 0x08B94540u, {self, position, 0u, source, count});
        return;
    }
    const u32 distance = source - data;
    call(rt, ctx, 0x08B943A0u, {self, position, 0u, count});
    const u32 new_data = word(rt, self);
    const u32 new_source = new_data + distance;
    const u32 end = new_source + count;
    const u32 destination = new_data + position;
    const auto move = [&](u32 to, u32 from, u32 bytes) {
        if (bytes == 1u) put8(rt, to, u8_at(rt, from));
        else call(rt, ctx, guest::memcpy, {to, from, bytes});
    };
    if (destination < end) {
        const u32 offset = destination - new_source;
        if (new_source < destination) {
            move(destination, new_source, offset);
            move(destination + offset, destination + count, count - offset);
        } else {
            move(destination, end, count);
        }
    } else {
        move(destination, new_source, count);
    }
    give(ctx, self);
}

// Destructor: sets the vtable at +0 to 0x08CC2F78, releases the shared pointers at +0x28, +0x20, +0x14 and +0xC, then
// tail-calls the base destructor 0x08B64654(self).
void func_08BB017C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC2F78u);
        release_block(rt, ctx, word(rt, self + 0x28u));
        release_block(rt, ctx, word(rt, self + 0x20u));
        release_block(rt, ctx, word(rt, self + 0x14u));
        release_block(rt, ctx, word(rt, self + 0xCu));
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Destructor: sets the vtable at +0 to 0x08CC2FC0, disposes the member at +0x58 (unless it is 0x08D75298, through
// 0x08B60804(holder - 4, -1) and 0x08B93554(holder - 0xC, sp)), releases the shared pointers at +0x54, +0x4C, +0x3C and
// +0x2C, releases the second count of the one at +0x24, sets vtable 0x08CC3000 and calls 0x08B64654(self) for the result.
void func_08BB0860(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 holder = word(rt, self + 0x58u);
    const u32 object = holder - 0xCu;
    put(rt, self, 0x08CC2FC0u);
    if (object != 0x08D75298u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {holder - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B93554u, {object, frame.at(0u)});
    }
    release_block(rt, ctx, word(rt, self + 0x54u));
    release_block(rt, ctx, word(rt, self + 0x4Cu));
    release_block(rt, ctx, word(rt, self + 0x3Cu));
    put(rt, self, 0x08CC2FE0u);
    release_block(rt, ctx, word(rt, self + 0x2Cu));
    const u32 last = word(rt, self + 0x24u);
    if (last != 0u && count_down(rt, ctx, last + 8u)) call_virtual(rt, ctx, last, 0xCu, {last});
    put(rt, self, 0x08CC3000u);
    give(ctx, call(rt, ctx, 0x08B64654u, {self}));
}

// Inserts the item *value at at in the array self {begin +0, end +4, capacity +8}: when full or at is not the end calls
// 0x08BB35FC(self, at, value), else appends in place. Returns the address of the item at the original index.
void func_08BB3AE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 at = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 begin = word(rt, self);
    const u32 end = word(rt, self + 4u);
    const u32 capacity = word(rt, self + 8u);
    const s32 index = signed_of(at - begin) >> 2;
    if (end == capacity || end != at) {
        call(rt, ctx, 0x08BB35FCu, {self, at, value});
        begin = word(rt, self);
    } else {
        u32 next = end + 4u;
        if (end != 0u) {
            put(rt, end, word(rt, value));
            begin = word(rt, self);
            next = word(rt, self + 4u) + 4u;
        }
        put(rt, self + 4u, next);
    }
    give(ctx, begin + static_cast<u32>(index) * 4u);
}

// Tail-calls the virtual method at slot 8 of the object in a1, if not null; otherwise returns with v0 untouched.
void func_08BB9044(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    tail_call(ctx, word(rt, word(rt, object) + 8u), {object});
}

// Allocates a 0x14-byte object (0x08B62344), sets its vtable to 0x08CC3D88, copies the words at +0x10, +4, +8 and +0xC
// of source into it and returns it.
void func_08BB9A54(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, object, 0x08CC3D88u);
    put(rt, object + 0x10u, word(rt, source + 0x10u));
    put(rt, object + 4u, word(rt, source + 4u));
    put(rt, object + 8u, word(rt, source + 8u));
    put(rt, object + 0xCu, word(rt, source + 0xCu));
    give(ctx, object);
}

// Allocates an 8-byte object (0x08B62344) with vtable 0x08CC3CC8 and a copy of the float at +4 of self; returns it.
void func_08BB9AA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {8u});
    put(rt, object, 0x08CC3CC8u);
    put(rt, object + 4u, bits_of(float_at(rt, self + 4u)));
    give(ctx, object);
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC3D88 and the four words of source, swaps it into *slot and
// destroys the old holder through its virtual at +4 (tail call). Returns the new holder when the old one was null.
void func_08BB9B04(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, object, 0x08CC3D88u);
        put(rt, object + 8u, word(rt, source + 4u));
        put(rt, object + 4u, word(rt, source));
        put(rt, object + 0xCu, word(rt, source + 8u));
        put(rt, object + 0x10u, word(rt, source + 0xCu));
        const u32 old = word(rt, slot);
        put(rt, slot, object);
        if (old == 0u) {
            give(ctx, object);
            return;
        }
        tail_call(ctx, word(rt, word(rt, old) + 4u), {old});
    }
}

} // namespace st_08BAD7F0
} // namespace gt::game

GT_DECOMP(0x08BAD7F0u, gt::game::st_08BAD7F0::func_08BAD7F0, gt::ReturnKind::Word);
GT_DECOMP(0x08BAFD74u, gt::game::st_08BAD7F0::func_08BAFD74, gt::ReturnKind::Word);
GT_DECOMP(0x08BB017Cu, gt::game::st_08BAD7F0::func_08BB017C, gt::ReturnKind::Word);
GT_DECOMP(0x08BB0860u, gt::game::st_08BAD7F0::func_08BB0860, gt::ReturnKind::Word);
GT_DECOMP(0x08BB3AE4u, gt::game::st_08BAD7F0::func_08BB3AE4, gt::ReturnKind::Word);
GT_DECOMP(0x08BB9044u, gt::game::st_08BAD7F0::func_08BB9044, gt::ReturnKind::Word);
GT_DECOMP(0x08BB9A54u, gt::game::st_08BAD7F0::func_08BB9A54, gt::ReturnKind::Word);
GT_DECOMP(0x08BB9AA8u, gt::game::st_08BAD7F0::func_08BB9AA8, gt::ReturnKind::Word);
GT_DECOMP(0x08BB9B04u, gt::game::st_08BAD7F0::func_08BB9B04, gt::ReturnKind::Word);
