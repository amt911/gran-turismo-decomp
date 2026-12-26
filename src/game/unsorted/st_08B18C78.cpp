// Structured rewrites of functions from 08B18C78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B18C78 {

using namespace gt::game::structured;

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

} // namespace st_08B18C78
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B18C78;

// Forwards to the virtual at +0x18 of `other` with the word at object+4; a null `other` answers 0. Arguments: object, other.
GT_FUNCTION(0x08B18C78u, func_08B18C78, Word, (Game &game, u32 object, u32 other)) {
    if (other == 0u) {
        return 0u;
    }
    const u32 table = word(game, other);
    const u32 field_4 = word(game, object + 4u);
    const u32 method = word(game, table + 0x18u);
    return call_pointer(game, method, {other, field_4}).v0;
}

// Fills the record at `out` through the virtual at +0x14 of `object` (a3), or zeroes it (two words and a byte) without one. Returns out.
GT_FUNCTION(0x08B194E0u, func_08B194E0, Void, (Game &game, u32 out, u32, u32 third, u32 object, u32 fifth)) {
    Frame frame(game, 0x10u);
    if (object != 0u) {
        const u32 table = word(game, object);
        call_address(game, word(game, table + 0x14u), {out, object, third, fifth});
    } else {
        put(game, out, 0u);
        put(game, out + 4u, 0u);
        put8(game, out + 8u, 0u);
    }
}

// When the byte at object+0x60 is set: clears it, runs 0x08B28C74 on the object, then 0x08B1B99C on the pointer at +0x5C and clears that.
GT_FUNCTION(0x08B19F60u, func_08B19F60, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 active = u8_at(game, object + 0x60u);
    if (active != 0u) {
        put8(game, object + 0x60u, 0u);
        func_08B28C74(game, object);
        func_08B1B99C(game, word(game, object + 0x5Cu));
        put(game, object + 0x5Cu, 0u);
    }
}

// Runs 0x08B34888 on the object, sets its byte at +0x2C, then runs 0x08B34CA0 and 0x08B34B24 on it.
GT_FUNCTION(0x08B19FB0u, func_08B19FB0, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, object);
        put8(game, object + 0x2Cu, 1u);
        func_08B34CA0(game, object);
    }
    func_08B34B24(game, object);
}

// Runs the handler at object+0x18, when set, with the word at +0x1C; then 0x08B19FEC on object+0x10.
GT_FUNCTION(0x08B19FF4u, func_08B19FF4, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const u32 slot = object + 0x18u;
        const u32 handler = word(game, slot);
        low_word_before(game, slot);
        if (handler != 0u) call_address(game, handler, {word(game, slot + 4u)});
    }
    func_08B19FEC(game, object + 0x10u);
}

// Under the lock at 0x08D689E4: sets the flag byte at 0x08D68A2D and, when the byte at 0x08D68A2E is clear, runs 0x08B1A9E4.
GT_FUNCTION(0x08B1AB08u, func_08B1AB08, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, 0x08D689E4u);
        const u32 flag = u8_at(game, 0x08D68A2Eu);
        put8(game, 0x08D68A2Du, 1u);
        if (flag == 0u) func_08B1A9E4(game);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08D689E4u));
}

// Resets the object's members and the words at +0x84..+0x90, then tail-calls 0x08B1AFF4(object+0x98, a1 as left, 0x411A, 0).
GT_FUNCTION(0x08B1BC98u, func_08B1BC98, Void, (Game &game, u32 object)) {
    const u32 member = object + 0x98u;
    {
        Frame frame(game, 0x10u);
        func_08B28DCC(game, object);
        func_08B1BB00(game, object + 0x28u);
        func_08B1BC10(game, object + 0x78u);
        put(game, object + 0x84u, 0u);
        put(game, object + 0x88u, 0u);
        put(game, object + 0x8Cu, 0u);
        put(game, object + 0x90u, 0u);
        func_08B1AFB8(game, member);
    }
    func_08B1AFF4(game, member, 0u, 0x411Au, 0u);
}

// Under the object's own lock: updates three members and adds 1 to the float counter at +0x90.
GT_FUNCTION(0x08B1BCFCu, func_08B1BCFC, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, object);
        func_08B1B1E4(game, object + 0x98u);
        func_08B1BC20(game, object + 0x78u);
        func_08B1BB44(game, object + 0x28u);
        put_float(game, object + 0x90u, float_at(game, object + 0x90u) + 1.0f);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, object));
}

// Bit writer: appends the low `count` (t0) bits of the 64-bit value in a2:a3, most significant first. The stream has the output
// pointer at +4, the byte being filled at +8 and the bits already in it at +0xC. Returns that byte.
GT_FUNCTION(0x08B1CA60u, func_08B1CA60, Void, (Game &game, u32 stream, u32, u32 a2, u32 a3, u32 count)) {
    u64 value = (static_cast<u64>(a3) << 32 | a2) << ((0x40u - count) & 63u);
    u32 pending = u8_at(game, stream + 8u);
    u32 cursor = word(game, stream + 4u);
    u32 bits = word(game, stream + 0xCu);
    s32 left = signed_of(count);
    while (left != 0) {
        const s32 room = signed_of(8u - bits);
        s32 take = left;
        if (room < left) take = room;
        left -= take;
        pending |= static_cast<u32>(value >> ((bits + 0x38u) & 63u));
        bits += static_cast<u32>(take);
        if (bits == 8u) {
            put8(game, cursor, pending);
            bits = 0u;
            ++cursor;
            pending = 0u;
        }
        value <<= static_cast<u32>(take) & 63u;
    }
    const u32 last = pending & 0xFFu;
    if (bits != 0u) put8(game, cursor, last);
    put(game, stream + 0xCu, bits);
    put(game, stream + 4u, cursor);
    put8(game, stream + 8u, last);
}

// Constructor: vtable 0x08CD9350, 0x08B28DCC(object+4, first, second), then first at +0x2C, second at +0x30 and 0 at +0x34.
GT_FUNCTION(0x08B1CF70u, func_08B1CF70, Word, (Game &game, u32 object, u32 first, u32 second)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, object, 0x08CD9350u);
    result = func_08B28DCC(game, object + 4u);
    put(game, object + 0x2Cu, first);
    put(game, object + 0x30u, second);
    put(game, object + 0x34u, 0u);
    return result;
}

} // namespace gt::game

GT_DECOMP(0x08B1C764u, gt::game::st_08B18C78::func_08B1C764, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C7E4u, gt::game::st_08B18C78::func_08B1C7E4, gt::ReturnKind::Word);
