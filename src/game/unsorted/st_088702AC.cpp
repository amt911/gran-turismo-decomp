// Structured rewrites of functions from 088702AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_088702AC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088702AC;

// With flag (a1) zero, calls virtual slot 0x2C of the child at self[0xC][0x80] and clears it; with a non-null `object`
// (a2), stores the result of its virtual slot 0x18 into that slot, sets the child up and tail-calls its virtual slot 0x28.
GT_FUNCTION(0x088702ACu, func_088702AC, Void, (Game &game, u32 self, u32 flag, u32 object)) {
    u32 last_child = 0u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        if (flag != 0u) return;
        const u32 current = word(game, word(game, self + 0xCu) + 0x80u);
        if (current != 0u) {
            call_virtual(game, current, 0x2Cu, {current});
            const u32 owner = word(game, self + 0xCu);
            put(game, owner + 0x80u, 0u);
        }
        if (object == 0u) return;
        const u32 holder = word(game, self + 0xCu);
        const u32 created = call_virtual(game, object, 0x18u, {object}).v0;
        put(game, holder + 0x80u, created);
        const u32 owner = word(game, self + 0xCu);
        const u32 child = word(game, owner + 0x80u);
        if (child == 0u) return;
        const u32 table = word(game, child);
        const u32 attach = word(game, table + 8u);
        const u32 service = func_0887BD94(game, 0xDu);
        call_address(game, attach, {child, service});
        const u32 attached = word(game, word(game, self + 0xCu) + 0x80u);
        call_virtual(game, attached, 0x14u, {attached, self});
        const u32 parent = word(game, self + 0xCu);
        const u32 named = word(game, parent + 0x80u);
        call_virtual(game, named, 0x18u, {named, 0x08B964C4u, parent});
        last_child = word(game, word(game, self + 0xCu) + 0x80u);
    }
    const u32 table = word(game, last_child);
    call_address(game, word(game, table + 0x28u), {last_child});
}

// Sets the name (`handle`, a1) and the byte (a2) of the record at object[0xC], rebuilds it (0x08B4E648) and applies the
// 3 floats at `rotation` (t0) and the 3 floats copied to record+0x70 from `position` (a3). With a null handle it copies
// the name at record+0x88 into a temporary and releases it.
GT_FUNCTION(0x088708E8u, func_088708E8, Void, (Game &game, u32 object, u32 handle, u32 a2, u32 position, u32 rotation)) {
    const u32 byte = a2 & 0xFFu;
    Frame frame(game, 0x30u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {31u, 0x2Cu}, {16u, 0x10u}});
    constexpr u32 kEmptyText = 0x08D75298u;
    if (handle != 0u) {
        const u32 record = word(game, object + 0xCu);
        const u32 length = gt_libc_strlen(game, handle);
        func_08B945C4(game, record + 0x88u, handle, length);
        put8(game, word(game, object + 0xCu) + 0x8Cu, byte);
        func_08B4E648(game, word(game, object + 0xCu) + 0x40u);
        if (rotation != 0u) {
            func_08B4F174(game, word(game, object + 0xCu) + 0x40u, float_at(game, rotation + 4u));
            func_08B4F47C(game, word(game, object + 0xCu) + 0x40u, float_at(game, rotation + 8u));
            func_08B4F2E4(game, word(game, object + 0xCu) + 0x40u, float_at(game, rotation));
        }
        if (position != 0u) {
            const u32 for_x = word(game, object + 0xCu);
            put_float(game, for_x + 0x70u, float_at(game, position));
            const float y = float_at(game, position + 4u);
            const u32 for_y = word(game, object + 0xCu);
            put_float(game, for_y + 0x74u, y);
            const u32 for_z = word(game, object + 0xCu);
            put_float(game, for_z + 0x78u, float_at(game, position + 8u));
        }
        return;
    }
    const u32 temporary = frame.at(4u);
    put(game, temporary, kEmptyText + 0xCu);
    func_08B958A8(game, temporary, word(game, object + 0xCu) + 0x88u);
    const u32 data = word(game, temporary);
    release_text_r46(game.rt, game.ctx, data, frame.at(0u));
}

// Releases the shared blocks at object+0x18 and object+0x10 (a0): each drops its count at +4 (calling virtual slot 8
// when it was 1) and then its count at +8 (calling virtual slot 0xC when it was 1); the last one is tail-called.
GT_FUNCTION(0x08873EA0u, func_08873EA0, Void, (Game &game, u32 object)) {
    u32 block = 0u;
    {
        Frame frame(game, 0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{17u, 0x4u}, {31u, 0x8u}, {16u, 0x0u}});
        release_block(game, word(game, object + 0x18u));
        block = word(game, object + 0x10u);
        if (block == 0u) return;
        if (!count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const u32 table = word(game, block);
    call_address(game, word(game, table + 0xCu), {block});
}

// Object method (a0 = object): formats a temporary string, finds the record for it under 0x08CA0088 when the parsed
// count at frame +0x10 is positive, converts it and passes it on with the parsed value; releases the temporary.
GT_FUNCTION(0x0887894Cu, func_0887894C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(8u);
    func_08AB85F0(game, text, a1);
    func_08875658(game, self, frame.at(4u), text, 1u);
    const u32 name = func_08AB856C(game, text);
    if (signed_of(word(game, frame.at(0x10u))) > 0) {
        const u32 found = func_088756F0(game, self, 0x08CA0088u, name);
        if (found != 0u) {
            const u32 converted = func_0886A9A0(game, found, 2u);
            if (converted != 0u) func_08881C38(game, converted, word(game, frame.at(4u)));
        }
    }
    const u32 data = word(game, text);
    release_text_r46(game.rt, game.ctx, data, frame.at(0u));
}

// Object method (a0 = object): formats a temporary string with the parsed floats, adds a record when the parsed
// count at frame +0x18 is at least 3 and calls the node's setter; releases the temporary.
GT_FUNCTION(0x08879720u, func_08879720, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x30u);
    const u32 text = frame.at(0x10u);
    func_08AB85F0(game, text, a1);
    func_088755E4(game, self, frame.at(4u), text, 3u);
    const u32 name = func_08AB856C(game, text);
    if (signed_of(word(game, frame.at(0x18u))) >= 3) {
        const u32 made = func_088756F0(game, self, 0u, name);
        if (made != 0u) {
            const u32 entry = func_0886A9A0(game, made, 4u);
            const u32 node = func_08B93734(game, entry);
            if (node != 0u) {
                func_0887051C(game, node, float_at(game, frame.at(4u)), float_at(game, frame.at(8u)), float_at(game, frame.at(0xCu)));
            }
        }
    }
    const u32 data = word(game, text);
    release_text_r46(game.rt, game.ctx, data, frame.at(0u));
}

} // namespace gt::game

GT_DECOMP(0x08872548u, gt::game::st_088702AC::func_08872548, gt::ReturnKind::Word);
