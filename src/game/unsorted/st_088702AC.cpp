// Structured rewrites of functions from 088702AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088702AC {

using namespace gt::game::structured;

namespace {

// Releases the reference to a temporary string (data pointer; its header is 12 bytes below) unless it is the empty one.
static void release_text_r46(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header != 0x08D75298u && signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B93554u, {header, scratch});
    }
}

// Copies three floats, reading all of them before the first store.
static void copy_vector_r46(Runtime &rt, u32 to, u32 from) {
    const float z = float_at(rt, from + 8u);
    const float y = float_at(rt, from + 4u);
    const float x = float_at(rt, from);
    put_float(rt, to, x);
    put_float(rt, to + 8u, z);
    put_float(rt, to + 4u, y);
}

} // namespace

// With flag (a1) zero, calls virtual slot 0x2C of the child at self[0xC][0x80] and clears it; with a non-null `object`
// (a2), stores the result of its virtual slot 0x18 into that slot, sets the child up and tail-calls its virtual slot 0x28.
void func_088702AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    u32 last_child = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        if (flag != 0u) return;
        const u32 current = word(rt, word(rt, self + 0xCu) + 0x80u);
        give(ctx, current);
        if (current != 0u) {
            call_virtual(rt, ctx, current, 0x2Cu, {current});
            const u32 owner = word(rt, self + 0xCu);
            put(rt, owner + 0x80u, 0u);
            give(ctx, owner);
        }
        if (object == 0u) return;
        const u32 holder = word(rt, self + 0xCu);
        const u32 created = call_virtual(rt, ctx, object, 0x18u, {object});
        put(rt, holder + 0x80u, created);
        const u32 owner = word(rt, self + 0xCu);
        const u32 child = word(rt, owner + 0x80u);
        give(ctx, owner);
        if (child == 0u) return;
        const u32 table = word(rt, child);
        const u32 attach = word(rt, table + 8u);
        give(ctx, table);
        const u32 service = call(rt, ctx, 0x0887BD94u, {0xDu});
        call(rt, ctx, attach, {child, service});
        const u32 attached = word(rt, word(rt, self + 0xCu) + 0x80u);
        call_virtual(rt, ctx, attached, 0x14u, {attached, self});
        const u32 parent = word(rt, self + 0xCu);
        const u32 named = word(rt, parent + 0x80u);
        call_virtual(rt, ctx, named, 0x18u, {named, 0x08B964C4u, parent});
        last_child = word(rt, word(rt, self + 0xCu) + 0x80u);
    }
    const u32 table = word(rt, last_child);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x28u), {last_child});
}

// Sets the name (`handle`, a1) and the byte (a2) of the record at object[0xC], rebuilds it (0x08B4E648) and applies the
// 3 floats at `rotation` (t0) and the 3 floats copied to record+0x70 from `position` (a3). With a null handle it copies
// the name at record+0x88 into a temporary and releases it.
void func_088708E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 handle = argument(ctx, 1);
    const u32 byte = argument(ctx, 2) & 0xFFu;
    const u32 position = argument(ctx, 3);
    const u32 rotation = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame,
                      {{22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x2Cu}, {16u, 0x10u}});
    constexpr u32 kEmptyText = 0x08D75298u;
    if (handle != 0u) {
        const u32 record = word(rt, object + 0xCu);
        const u32 length = call(rt, ctx, guest::strlen, {handle});
        call(rt, ctx, 0x08B945C4u, {record + 0x88u, handle, length});
        put8(rt, word(rt, object + 0xCu) + 0x8Cu, byte);
        call(rt, ctx, 0x08B4E648u, {word(rt, object + 0xCu) + 0x40u});
        if (rotation != 0u) {
            call_float(rt, ctx, 0x08B4F174u, {word(rt, object + 0xCu) + 0x40u}, {float_at(rt, rotation + 4u)});
            call_float(rt, ctx, 0x08B4F47Cu, {word(rt, object + 0xCu) + 0x40u}, {float_at(rt, rotation + 8u)});
            call_float(rt, ctx, 0x08B4F2E4u, {word(rt, object + 0xCu) + 0x40u}, {float_at(rt, rotation)});
        }
        if (position != 0u) {
            const u32 for_x = word(rt, object + 0xCu);
            put_float(rt, for_x + 0x70u, float_at(rt, position));
            const float y = float_at(rt, position + 4u);
            const u32 for_y = word(rt, object + 0xCu);
            put_float(rt, for_y + 0x74u, y);
            const u32 for_z = word(rt, object + 0xCu);
            put_float(rt, for_z + 0x78u, float_at(rt, position + 8u));
            give(ctx, for_z);
        }
        return;
    }
    const u32 temporary = frame.at(4u);
    put(rt, temporary, kEmptyText + 0xCu);
    give(ctx, kEmptyText + 0xCu);
    call(rt, ctx, 0x08B958A8u, {temporary, word(rt, object + 0xCu) + 0x88u});
    const u32 data = word(rt, temporary);
    give(ctx, data);
    release_text_r46(rt, ctx, data, frame.at(0u));
}

// Copies the float at source+4 and the three vectors at source+0x14, +0x20, +0x2C into `self` (a0) at +0x6C, +0x48,
// +0x54, +0x60, calls virtual slot 0x18 of `source` (a1) and stores its float result at self+0x70.
void func_08872548(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    copy_vector_r46(rt, self + 0x48u, source + 0x14u);
    copy_vector_r46(rt, self + 0x54u, source + 0x20u);
    copy_vector_r46(rt, self + 0x60u, source + 0x2Cu);
    const float scalar = float_at(rt, source + 4u);
    put_float(rt, self + 0x6Cu, scalar);
    // A callee that leaves f0 alone hands this value back.
    give_float(ctx, scalar);
    const u32 table = word(rt, source);
    give(ctx, table);
    const float value = call_float(rt, ctx, word(rt, table + 0x18u), {source});
    put_float(rt, self + 0x70u, value);
}

// Releases the shared blocks at object+0x18 and object+0x10 (a0): each drops its count at +4 (calling virtual slot 8
// when it was 1) and then its count at +8 (calling virtual slot 0xC when it was 1); the last one is tail-called.
void func_08873EA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 block = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
        release_block(rt, ctx, word(rt, object + 0x18u));
        block = word(rt, object + 0x10u);
        if (block == 0u) return;
        if (!count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
    }
    const u32 table = word(rt, block);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0xCu), {block});
}

// Object method (a0 = object): formats a temporary string, finds the record for it under 0x08CA0088 when the parsed
// count at frame +0x10 is positive, converts it and passes it on with the parsed value; releases the temporary.
void func_0887894C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(8u);
    call(rt, ctx, 0x08AB85F0u, {text});
    call(rt, ctx, 0x08875658u, {self, frame.at(4u), text, 1u});
    const u32 name = call(rt, ctx, 0x08AB856Cu, {text});
    if (signed_of(word(rt, frame.at(0x10u))) > 0) {
        const u32 found = call(rt, ctx, 0x088756F0u, {self, 0x08CA0088u, name});
        if (found != 0u) {
            const u32 converted = call(rt, ctx, 0x0886A9A0u, {found, 2u});
            if (converted != 0u) call(rt, ctx, 0x08881C38u, {converted, word(rt, frame.at(4u))});
        }
    }
    const u32 data = word(rt, text);
    give(ctx, 0x08D75298u);
    release_text_r46(rt, ctx, data, frame.at(0u));
}

// Object method (a0 = object): formats a temporary string with the parsed floats, adds a record when the parsed
// count at frame +0x18 is at least 3 and calls the node's setter; releases the temporary.
void func_08879720(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(0x10u);
    call(rt, ctx, 0x08AB85F0u, {text});
    call(rt, ctx, 0x088755E4u, {self, frame.at(4u), text, 3u});
    const u32 name = call(rt, ctx, 0x08AB856Cu, {text});
    if (signed_of(word(rt, frame.at(0x18u))) >= 3) {
        const u32 made = call(rt, ctx, 0x088756F0u, {self, 0u, name});
        if (made != 0u) {
            const u32 entry = call(rt, ctx, 0x0886A9A0u, {made, 4u});
            const u32 node = call(rt, ctx, 0x08B93734u, {entry});
            if (node != 0u) {
                call(rt, ctx, 0x0887051Cu, {node}, {float_at(rt, frame.at(4u)), float_at(rt, frame.at(8u)), float_at(rt, frame.at(0xCu))});
            }
        }
    }
    const u32 data = word(rt, text);
    give(ctx, 0x08D75298u);
    release_text_r46(rt, ctx, data, frame.at(0u));
}

} // namespace st_088702AC
} // namespace gt::game

GT_DECOMP(0x088702ACu, gt::game::st_088702AC::func_088702AC, gt::ReturnKind::Word);
GT_DECOMP(0x088708E8u, gt::game::st_088702AC::func_088708E8, gt::ReturnKind::Word);
GT_DECOMP(0x08872548u, gt::game::st_088702AC::func_08872548, gt::ReturnKind::Word);
GT_DECOMP(0x08873EA0u, gt::game::st_088702AC::func_08873EA0, gt::ReturnKind::Word);
GT_DECOMP(0x0887894Cu, gt::game::st_088702AC::func_0887894C, gt::ReturnKind::Word);
GT_DECOMP(0x08879720u, gt::game::st_088702AC::func_08879720, gt::ReturnKind::Word);
