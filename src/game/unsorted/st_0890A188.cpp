// Structured rewrites of functions from 0890A188 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890A188 {

using namespace gt::game::structured;

namespace {

// One more hold on `user` (+0x2C) taken under its guard (0x08B34888 enters, 0x08B34B24 leaves).
static void hold_user_046(Runtime &rt, AllegrexContext &ctx, u32 user) {
    call(rt, ctx, 0x08B34888u, {user});
    put(rt, user + 0x2Cu, word(rt, user + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {user});
}

// Drops one hold on `user`. With none left on entry the user is torn down; when the last one goes, the pair at +0x34/+0x38 is
// taken out and its two objects are told after the guard is left.
static void drop_user_046(Runtime &rt, AllegrexContext &ctx, u32 user) {
    call(rt, ctx, 0x08B34888u, {user});
    if (word(rt, user + 0x2Cu) == 0u) {
        give(ctx, 0u);
        call(rt, ctx, 0x08B34B24u, {user});
        const u32 owner = word(rt, user + 0x38u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, user + 0x34u)});
            put(rt, user + 0x38u, 0u);
            put(rt, user + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {user});
        call(rt, ctx, 0x08B64654u, {user});
        return;
    }
    u32 held = 0u, owner = 0u;
    put(rt, user + 0x2Cu, word(rt, user + 0x2Cu) - 1u);
    const u32 remaining = word(rt, user + 0x2Cu);
    give(ctx, remaining);
    if (remaining == 0u) {
        const u32 pending = word(rt, user + 0x34u);
        give(ctx, pending);
        if (pending != 0u) {
            owner = word(rt, user + 0x38u);
            held = pending;
            put(rt, user + 0x34u, 0u);
            put(rt, user + 0x38u, 0u);
        }
        const u32 notify = u8_at(rt, user + 0x30u);
        give(ctx, notify);
        if (notify != 0u) call(rt, ctx, 0x08B34C1Cu, {user});
    }
    call(rt, ctx, 0x08B34B24u, {user});
    if (held != 0u) call_virtual(rt, ctx, held, 8u, {held});
    if (owner != 0u) call_virtual(rt, ctx, owner, 0u, {owner, held});
}

} // namespace

} // namespace st_0890A188
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0890A188;

// Builds a 0x16C-byte task from (a0 value, a1 four words with two shared blocks, a2 text, a3 value, t0 flag, t1 user holder,
// t2 shared pointer {object, block}), wraps it in a control block while holding the user, and hands it on.
GT_FUNCTION(0x0890A188u, func_0890A188, Void,
            (Game &game, u32 field_40, u32 source, u32 text, u32 field_58, u32 a4, u32 user_holder, u32 shared)) {
    const u32 flag = a4 & 0xFFu;
    Frame frame(game, 0x40u);
    const u32 block = word(game, shared + 4u);
    const u32 object = word(game, shared);
    retain_block(game, block);

    const u32 task = static_cast<u32>(func_08B62344(game, 0x16Cu));
    func_08AC0640(game, task);
    put(game, task + 0x30u, 0x08BD8780u);
    put(game, task, 0x08CC5588u);
    put(game, task + 0x38u, object);
    for (u32 offset = 0x20u; offset <= 0x2Cu; offset += 4u) put(game, task + offset, 0u);
    put(game, task + 0x34u, 0u);
    put(game, task + 0x3Cu, block);
    retain_block(game, block);
    put(game, task + 0x40u, field_40);
    put(game, task + 0x44u, word(game, source));
    const u32 first_block = word(game, source + 4u);
    put(game, task + 0x48u, first_block);
    retain_block(game, first_block);
    put(game, task + 0x4Cu, word(game, source + 8u));
    const u32 second_block = word(game, source + 0xCu);
    put(game, task + 0x50u, second_block);
    retain_block(game, second_block);
    func_08B93CD8(game, task + 0x54u, text, frame.at(0u));
    put(game, task + 0x58u, field_58);
    put(game, task + 0x68u, 0u);
    put(game, task + 0x6Cu, 0u);
    for (u32 offset = 0x140u; offset <= 0x154u; offset += 4u) put(game, task + offset, 0u);
    for (u32 offset = 0x15Cu; offset <= 0x168u; offset += 4u) put(game, task + offset, 0u);
    if (flag != 0u) {
        const u32 found = func_0890AD68(game, task + 0x5Cu, task + 0x6Cu, word(game, task + 0x54u));
        put(game, task + 0x68u, found);
    }

    const u32 user = word(game, user_holder);
    hold_user_046(game.rt, game.ctx, user);
    put(game, frame.at(4u), task);
    hold_user_046(game.rt, game.ctx, user);
    hold_user_046(game.rt, game.ctx, user);

    const u32 control = static_cast<u32>(func_08B62344(game, 0x14u));
    put(game, control + 4u, 1u);
    put(game, control + 8u, 1u);
    put(game, control, 0x08CC55C8u);
    put(game, control + 0xCu, task);
    put(game, control + 0x10u, user);
    hold_user_046(game.rt, game.ctx, user);
    put(game, frame.at(8u), control);

    drop_user_046(game.rt, game.ctx, user);
    if (word(game, frame.at(8u)) == 0u) call_virtual(game, task, 4u, {task});
    drop_user_046(game.rt, game.ctx, user);
    func_08BD6600(game, frame.at(8u), task + 0x20u, task);
    func_08BD8780(game, word(game, frame.at(4u)));
    release_block(game, word(game, frame.at(8u)));
    drop_user_046(game.rt, game.ctx, user);
    release_block(game, block);
}

// Runs 0x0890EFC0 on the object (a0), then releases the shared block at +4; the final destroy is a tail call.
GT_FUNCTION(0x0890F10Cu, func_0890F10C, Void, (Game &game, u32 self)) {
    u32 block = 0u;
    {
        Frame frame(game, 0x10u);
        func_0890EFC0(game, self);
        block = word(game, self + 4u);
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const u32 table = word(game, block);
    call_address(game, word(game, table + 0xCu), {block});
}

// Refreshes the entries of a list (a1) from a holder (a2), up to the smaller of both counts; a0 + 0x80 keeps the last value
// of each entry, and an unchanged value takes a different update than a changed one.
GT_FUNCTION(0x0890F664u, func_0890F664, Void, (Game &game, u32 self, u32 list, u32 holder)) {
    Frame frame(game, 0x60u);
    const u32 holder_total = call_virtual(game, holder, 8u, {holder}).v0;
    put(game, frame.at(4u), holder_total);
    const u32 list_total = func_08AB8718(game);
    put(game, frame.at(0u), list_total);
    const bool list_smaller = signed_of(list_total) < s32_at(game, frame.at(4u));
    const s32 count = s32_at(game, list_smaller ? frame.at(0u) : frame.at(4u));
    if (count <= 0) return;
    for (u32 index = 0u; index != static_cast<u32>(count); ++index) {
        u32 object = 0u;
        const u32 selected = call_virtual(game, holder, 0xCu, {holder, index, 0u}).v0;
        if (selected != 0u && signed_of(call_virtual(game, selected, 8u, {selected}).v0) > 0) {
            object = call_virtual(game, selected, 0xCu, {selected, 0u}).v0;
        }
        const u32 value = call_virtual(game, object, 0x24u, {object}).v0;
        const u32 previous = word(game, self + 0x80u + index * 4u);
        put(game, self + 0x80u + index * 4u, value);
        call_virtual(game, object, 0x10u, {object, frame.at(8u)});
        func_08AB8A28(game, list, index, frame.at(8u));
        call_virtual(game, object, 0x14u, {object, frame.at(0x14u)});
        func_08AB8930(game, list, index, frame.at(0x14u));
        if (value == previous) {
            call_virtual(game, object, 0x18u, {object, frame.at(8u)});
            func_08AB8A04(game, list, index, frame.at(8u));
        } else {
            func_08AB8720(game, list);
        }
        func_08AB897C(game, list, index, 0u, 1.0f);
    }
}

// Once only (byte at a0): sets up the object a1 with a2, then records it at a0 + 8 with -1 at a0 + 4.
GT_FUNCTION(0x08910B8Cu, func_08910B8C, Void, (Game &game, u32 state, u32 object, u32 context)) {
    Frame frame(game, 0x10u);
    if (object == 0u || context == 0u) return;
    const u32 done = u8_at(game, state);
    if (done != 0u) {
        return;
    }
    func_08915DEC(game, object);
    func_08916098(game, object, context);
    put8(game, state, 1u);
    put(game, state + 8u, object);
    put(game, state + 4u, 0xFFFFFFFFu);
}

// Relocates an object (a0) that was moved: +4 holds its old address, and each pointer of the range that 0x08915D8C and
// 0x08915D9C give, from +0x14 on, is shifted by the distance and passed to 0x08915DB4.
GT_FUNCTION(0x08915DECu, func_08915DEC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const s32 first = signed_of(func_08915D8C(game, self));
    const s32 end = signed_of(func_08915D9C(game, self));
    const u32 previous = word(game, self + 4u);
    put(game, self + 4u, self);
    const u32 delta = self - previous;
    if (first >= end) return;
    for (s32 index = first; index != end; ++index) {
        const u32 slot = self + 0x14u + static_cast<u32>(index) * 4u;
        const u32 moved = word(game, slot) + delta;
        put(game, slot, moved);
        func_08915DB4(game, word(game, slot), delta);
    }
}

// Calls 0x08915E94(entry, a1, a2 & 0xFF) for each entry of the counted list at a0.
GT_FUNCTION(0x0891601Cu, func_0891601C, Void, (Game &game, u32 list, u32 context, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x20u);
    const s32 count = s32_at(game, list);
    if (count <= 0) {
        return;
    }
    s32 index = 0;
    do {
        func_08915E94(game, word(game, list + 4u + static_cast<u32>(index) * 4u), context, flag);
        ++index;
    } while (index < s32_at(game, list));
}

// Request handler (a0 = what, a1 = 0xFFFF to act): 1 resets the record at 0x08CF205C and returns it, 0 tail calls
// 0x08B28DC4 on the record's part at 0x08CF2094; every other case returns 0xFFFF.
GT_FUNCTION(0x089161F0u, func_089161F0, Word, (Game &game, u32 request, u32 selector)) {
    constexpr u32 record = 0x08CF205Cu;
    if (request == 1u && selector == 0xFFFFu) {
        Frame frame(game, 0x10u);
        put(game, record + 0xCu, 0xFFFFFFFFu);
        put(game, record + 0x18u, 0u);
        put(game, record + 4u, 0u);
        put(game, record + 0x10u, 0u);
        put(game, record + 0x14u, 0u);
        put(game, record, 0u);
        func_08B28DCC(game, 0x08CF2094u);
        put_float(game, record + 0x34u, 1.0f);
        for (u32 offset = 0x1Cu; offset <= 0x30u; offset += 4u) put(game, record + offset, 0u);
        for (u32 address = 0x08CF2064u; address != 0x08CF2068u; ++address) put8(game, address, 0u);
        return record;
    }
    if (request == 0u && selector == 0xFFFFu) return func_08B28DC4(game, 0x08CF2094u);
    return 0xFFFFu;
}

} // namespace gt::game
