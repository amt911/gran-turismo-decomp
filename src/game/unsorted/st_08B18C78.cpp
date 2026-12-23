// Structured rewrites of functions from 08B18C78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B18C78 {

using namespace gt::game::structured;

// Forwards to the virtual at +0x18 of `other` with the word at object+4; a null `other` answers 0. Arguments: object, other.
void func_08B18C78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    if (other == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, other);
    const u32 field_4 = word(rt, object + 4u);
    const u32 method = word(rt, table + 0x18u);
    give(ctx, method);
    tail_call(ctx, method, {other, field_4});
}

// Fills the record at `out` through the virtual at +0x14 of `object` (a3), or zeroes it (two words and a byte) without one. Returns out.
void func_08B194E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 third = argument(ctx, 2);
    const u32 object = argument(ctx, 3);
    const u32 fifth = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    if (object != 0u) {
        const u32 table = word(rt, object);
        give(ctx, table);
        call(rt, ctx, word(rt, table + 0x14u), {out, object, third, fifth});
    } else {
        put(rt, out, 0u);
        put(rt, out + 4u, 0u);
        put8(rt, out + 8u, 0u);
    }
    give(ctx, out);
}

// When the byte at object+0x60 is set: clears it, runs 0x08B28C74 on the object, then 0x08B1B99C on the pointer at +0x5C and clears that.
void func_08B19F60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 active = u8_at(rt, object + 0x60u);
    give(ctx, active);
    if (active != 0u) {
        put8(rt, object + 0x60u, 0u);
        call(rt, ctx, 0x08B28C74u, {object});
        call(rt, ctx, 0x08B1B99Cu, {word(rt, object + 0x5Cu)});
        put(rt, object + 0x5Cu, 0u);
    }
}

// Runs 0x08B34888 on the object, sets its byte at +0x2C, then runs 0x08B34CA0 and 0x08B34B24 on it.
void func_08B19FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34888u, {object});
        put8(rt, object + 0x2Cu, 1u);
        give(ctx, 1u);
        call(rt, ctx, 0x08B34CA0u, {object});
    }
    tail_call(ctx, 0x08B34B24u, {object});
}

// Runs the handler at object+0x18, when set, with the word at +0x1C; then 0x08B19FEC on object+0x10.
void func_08B19FF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 slot = object + 0x18u;
        const u32 handler = word(rt, slot);
        give(ctx, slot);
        if (handler != 0u) call(rt, ctx, handler, {word(rt, slot + 4u)});
    }
    tail_call(ctx, 0x08B19FECu, {object + 0x10u});
}

// Under the lock at 0x08D689E4: sets the flag byte at 0x08D68A2D and, when the byte at 0x08D68A2E is clear, runs 0x08B1A9E4.
void func_08B1AB08(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {0x08D689E4u});
        const u32 flag = u8_at(rt, 0x08D68A2Eu);
        put8(rt, 0x08D68A2Du, 1u);
        if (flag == 0u) call(rt, ctx, 0x08B1A9E4u, {flag});
    }
    tail_call(ctx, guest::heap_unlock, {0x08D689E4u});
}

// Resets the object's members and the words at +0x84..+0x90, then tail-calls 0x08B1AFF4(object+0x98, a1 as left, 0x411A, 0).
void func_08B1BC98(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 member = object + 0x98u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B28DCCu, {object});
        call(rt, ctx, 0x08B1BB00u, {object + 0x28u});
        call(rt, ctx, 0x08B1BC10u, {object + 0x78u});
        put(rt, object + 0x84u, 0u);
        put(rt, object + 0x88u, 0u);
        put(rt, object + 0x8Cu, 0u);
        put(rt, object + 0x90u, 0u);
        call(rt, ctx, 0x08B1AFB8u, {member});
    }
    tail_call(ctx, 0x08B1AFF4u, {member, argument(ctx, 1), 0x411Au, 0u});
}

// Under the object's own lock: updates three members and adds 1 to the float counter at +0x90.
void func_08B1BCFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {object});
        call(rt, ctx, 0x08B1B1E4u, {object + 0x98u});
        call(rt, ctx, 0x08B1BC20u, {object + 0x78u});
        call(rt, ctx, 0x08B1BB44u, {object + 0x28u});
        put_float(rt, object + 0x90u, float_at(rt, object + 0x90u) + 1.0f);
    }
    tail_call(ctx, guest::heap_unlock, {object});
}

// Teardown with vtable 0x08CD9340: 0x08B1C68C(object, a1, -1, -1), 0x08B34DA0 on object+4, then 0x08B64654 on the object.
void func_08B1C764(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CD9340u);
        give(ctx, 0x08CD9340u);
        call(rt, ctx, 0x08B1C68Cu, {object, second, 0xFFFFFFFFu, 0xFFFFFFFFu});
        call(rt, ctx, 0x08B34DA0u, {object + 4u});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Stores vtable 0x08CD9340, runs 0x08B1C68C(object, a1, -1, -1), then 0x08B34DA0 on object+4.
void func_08B1C7E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CD9340u);
        give(ctx, 0x08CD9340u);
        call(rt, ctx, 0x08B1C68Cu, {object, second, 0xFFFFFFFFu, 0xFFFFFFFFu});
    }
    tail_call(ctx, 0x08B34DA0u, {object + 4u});
}

// Bit writer: appends the low `count` (t0) bits of the 64-bit value in a2:a3, most significant first. The stream has the output
// pointer at +4, the byte being filled at +8 and the bits already in it at +0xC. Returns that byte.
void func_08B1CA60(Runtime &rt, AllegrexContext &ctx) {
    const u32 stream = argument(ctx, 0);
    const u32 count = argument(ctx, 4);
    u64 value = (static_cast<u64>(argument(ctx, 3)) << 32 | argument(ctx, 2)) << ((0x40u - count) & 63u);
    u32 pending = u8_at(rt, stream + 8u);
    u32 cursor = word(rt, stream + 4u);
    u32 bits = word(rt, stream + 0xCu);
    s32 left = signed_of(count);
    while (left != 0) {
        const s32 room = signed_of(8u - bits);
        s32 take = left;
        if (room < left) take = room;
        left -= take;
        pending |= static_cast<u32>(value >> ((bits + 0x38u) & 63u));
        bits += static_cast<u32>(take);
        if (bits == 8u) {
            put8(rt, cursor, pending);
            bits = 0u;
            ++cursor;
            pending = 0u;
        }
        value <<= static_cast<u32>(take) & 63u;
    }
    const u32 last = pending & 0xFFu;
    if (bits != 0u) put8(rt, cursor, last);
    put(rt, stream + 0xCu, bits);
    put(rt, stream + 4u, cursor);
    put8(rt, stream + 8u, last);
    give(ctx, last);
}

// Constructor: vtable 0x08CD9350, 0x08B28DCC(object+4, first, second), then first at +0x2C, second at +0x30 and 0 at +0x34.
void func_08B1CF70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, 0x08CD9350u);
    give(ctx, 0x08CD9350u);
    call(rt, ctx, 0x08B28DCCu, {object + 4u, first, second});
    put(rt, object + 0x2Cu, first);
    put(rt, object + 0x30u, second);
    put(rt, object + 0x34u, 0u);
}

} // namespace st_08B18C78
} // namespace gt::game

GT_DECOMP(0x08B18C78u, gt::game::st_08B18C78::func_08B18C78, gt::ReturnKind::Word);
GT_DECOMP(0x08B194E0u, gt::game::st_08B18C78::func_08B194E0, gt::ReturnKind::Word);
GT_DECOMP(0x08B19F60u, gt::game::st_08B18C78::func_08B19F60, gt::ReturnKind::Word);
GT_DECOMP(0x08B19FB0u, gt::game::st_08B18C78::func_08B19FB0, gt::ReturnKind::Word);
GT_DECOMP(0x08B19FF4u, gt::game::st_08B18C78::func_08B19FF4, gt::ReturnKind::Word);
GT_DECOMP(0x08B1AB08u, gt::game::st_08B18C78::func_08B1AB08, gt::ReturnKind::Word);
GT_DECOMP(0x08B1BC98u, gt::game::st_08B18C78::func_08B1BC98, gt::ReturnKind::Word);
GT_DECOMP(0x08B1BCFCu, gt::game::st_08B18C78::func_08B1BCFC, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C764u, gt::game::st_08B18C78::func_08B1C764, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C7E4u, gt::game::st_08B18C78::func_08B1C7E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B1CA60u, gt::game::st_08B18C78::func_08B1CA60, gt::ReturnKind::Word);
GT_DECOMP(0x08B1CF70u, gt::game::st_08B18C78::func_08B1CF70, gt::ReturnKind::Word);
