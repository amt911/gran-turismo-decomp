// Structured rewrites of functions from 0890A188 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Builds a 0x16C-byte task from (a0 value, a1 four words with two shared blocks, a2 text, a3 value, t0 flag, t1 user holder,
// t2 shared pointer {object, block}), wraps it in a control block while holding the user, and hands it on.
void func_0890A188(Runtime &rt, AllegrexContext &ctx) {
    const u32 field_40 = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 text = argument(ctx, 2);
    const u32 field_58 = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    const u32 user_holder = argument(ctx, 5);
    const u32 shared = argument(ctx, 6);
    GuestFrame frame(ctx, 0x40u);
    const u32 block = word(rt, shared + 4u);
    const u32 object = word(rt, shared);
    retain_block(rt, ctx, block);

    const u32 task = call(rt, ctx, 0x08B62344u, {0x16Cu});
    call(rt, ctx, 0x08AC0640u, {task});
    put(rt, task + 0x30u, 0x08BD8780u);
    put(rt, task, 0x08CC5588u);
    put(rt, task + 0x38u, object);
    for (u32 offset = 0x20u; offset <= 0x2Cu; offset += 4u) put(rt, task + offset, 0u);
    put(rt, task + 0x34u, 0u);
    put(rt, task + 0x3Cu, block);
    retain_block(rt, ctx, block);
    put(rt, task + 0x40u, field_40);
    put(rt, task + 0x44u, word(rt, source));
    const u32 first_block = word(rt, source + 4u);
    put(rt, task + 0x48u, first_block);
    retain_block(rt, ctx, first_block);
    put(rt, task + 0x4Cu, word(rt, source + 8u));
    const u32 second_block = word(rt, source + 0xCu);
    put(rt, task + 0x50u, second_block);
    retain_block(rt, ctx, second_block);
    call(rt, ctx, 0x08B93CD8u, {task + 0x54u, text, frame.at(0u)});
    put(rt, task + 0x58u, field_58);
    put(rt, task + 0x68u, 0u);
    put(rt, task + 0x6Cu, 0u);
    for (u32 offset = 0x140u; offset <= 0x154u; offset += 4u) put(rt, task + offset, 0u);
    for (u32 offset = 0x15Cu; offset <= 0x168u; offset += 4u) put(rt, task + offset, 0u);
    if (flag != 0u) {
        const u32 found = call(rt, ctx, 0x0890AD68u, {task + 0x5Cu, task + 0x6Cu, word(rt, task + 0x54u)});
        put(rt, task + 0x68u, found);
    }

    const u32 user = word(rt, user_holder);
    hold_user_046(rt, ctx, user);
    put(rt, frame.at(4u), task);
    hold_user_046(rt, ctx, user);
    hold_user_046(rt, ctx, user);

    const u32 control = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, control + 4u, 1u);
    put(rt, control + 8u, 1u);
    put(rt, control, 0x08CC55C8u);
    put(rt, control + 0xCu, task);
    put(rt, control + 0x10u, user);
    hold_user_046(rt, ctx, user);
    put(rt, frame.at(8u), control);

    drop_user_046(rt, ctx, user);
    if (word(rt, frame.at(8u)) == 0u) call_virtual(rt, ctx, task, 4u, {task});
    drop_user_046(rt, ctx, user);
    call(rt, ctx, 0x08BD6600u, {frame.at(8u), task + 0x20u, task});
    call(rt, ctx, 0x08BD8780u, {word(rt, frame.at(4u))});
    release_block(rt, ctx, word(rt, frame.at(8u)));
    drop_user_046(rt, ctx, user);
    release_block(rt, ctx, block);
}

// Runs 0x0890EFC0 on the object (a0), then releases the shared block at +4; the final destroy is a tail call.
void func_0890F10C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 block = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0890EFC0u, {self});
        block = word(rt, self + 4u);
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
    }
    const u32 table = word(rt, block);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0xCu), {block});
}

// Refreshes the entries of a list (a1) from a holder (a2), up to the smaller of both counts; a0 + 0x80 keeps the last value
// of each entry, and an unchanged value takes a different update than a changed one.
void func_0890F664(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const u32 holder_total = call_virtual(rt, ctx, holder, 8u, {holder});
    put(rt, frame.at(4u), holder_total);
    const u32 list_total = call(rt, ctx, 0x08AB8718u, {list});
    put(rt, frame.at(0u), list_total);
    const bool list_smaller = signed_of(list_total) < s32_at(rt, frame.at(4u));
    const s32 count = s32_at(rt, list_smaller ? frame.at(0u) : frame.at(4u));
    give(ctx, list_smaller ? 1u : 0u);
    if (count <= 0) return;
    for (u32 index = 0u; index != static_cast<u32>(count); ++index) {
        u32 object = 0u;
        const u32 selected = call_virtual(rt, ctx, holder, 0xCu, {holder, index, 0u});
        if (selected != 0u && signed_of(call_virtual(rt, ctx, selected, 8u, {selected})) > 0) {
            object = call_virtual(rt, ctx, selected, 0xCu, {selected, 0u});
        }
        const u32 value = call_virtual(rt, ctx, object, 0x24u, {object});
        const u32 previous = word(rt, self + 0x80u + index * 4u);
        put(rt, self + 0x80u + index * 4u, value);
        call_virtual(rt, ctx, object, 0x10u, {object, frame.at(8u)});
        call(rt, ctx, 0x08AB8A28u, {list, index, frame.at(8u)});
        call_virtual(rt, ctx, object, 0x14u, {object, frame.at(0x14u)});
        call(rt, ctx, 0x08AB8930u, {list, index, frame.at(0x14u)});
        if (value == previous) {
            call_virtual(rt, ctx, object, 0x18u, {object, frame.at(8u)});
            call(rt, ctx, 0x08AB8A04u, {list, index, frame.at(8u)});
        } else {
            call(rt, ctx, 0x08AB8720u, {list, index});
        }
        call(rt, ctx, 0x08AB897Cu, {list, index, 0u}, {1.0f});
    }
}

// Once only (byte at a0): sets up the object a1 with a2, then records it at a0 + 8 with -1 at a0 + 4.
void func_08910B8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 context = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u || context == 0u) return;
    const u32 done = u8_at(rt, state);
    if (done != 0u) {
        give(ctx, done);
        return;
    }
    call(rt, ctx, 0x08915DECu, {object});
    call(rt, ctx, 0x08916098u, {object, context});
    put8(rt, state, 1u);
    put(rt, state + 8u, object);
    put(rt, state + 4u, 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
}

// Picks the largest positive weight of the a3 floats at a0 + 4, switches to that entry of table t0 when it changed, then
// feeds the object held by a2 the weight and the entry's float at +0x18 times f12.
void func_089128E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    const s32 count = static_cast<s8>(argument(ctx, 3));
    const u32 table = argument(ctx, 4);
    const float scale = float_argument(ctx, 0);
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        u32 best = 0u;
        float largest = 0.0f;
        if (count > 0) {
            for (s32 index = 0; index < count; ++index) {
                const float weight = float_at(rt, self + 4u + static_cast<u32>(index) * 4u);
                if (largest < weight) {
                    largest = weight;
                    best = static_cast<u32>(index);
                }
            }
            give(ctx, self + static_cast<u32>(count) * 4u);
            if (0.0f < largest) {
                const u32 current = static_cast<u32>(s8_at(rt, self));
                give(ctx, best * 4u);
                if (current != best) {
                    const u32 entry = table + best * 4u;
                    give(ctx, entry);
                    put8(rt, self, best);
                    call(rt, ctx, 0x08911F48u, {owner, holder, word(rt, entry), static_cast<u32>(count)}, {scale});
                }
            }
        }
        object = word(rt, holder);
        if (object == 0u) return;
        call_virtual(rt, ctx, object, 0x48u, {object}, {largest});
        const float scaled = psp_mul(float_at(rt, self + best * 4u + 0x18u), scale);
        call_virtual(rt, ctx, object, 0x44u, {object}, {scaled});
    }
    const u32 methods = word(rt, object);
    tail_call(ctx, word(rt, methods + 0x50u), {object});
}

// Relocates an object (a0) that was moved: +4 holds its old address, and each pointer of the range that 0x08915D8C and
// 0x08915D9C give, from +0x14 on, is shifted by the distance and passed to 0x08915DB4.
void func_08915DEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const s32 first = signed_of(call(rt, ctx, 0x08915D8Cu, {self}));
    const s32 end = signed_of(call(rt, ctx, 0x08915D9Cu, {self}));
    const u32 previous = word(rt, self + 4u);
    put(rt, self + 4u, self);
    const u32 delta = self - previous;
    give(ctx, previous);
    if (first >= end) return;
    for (s32 index = first; index != end; ++index) {
        const u32 slot = self + 0x14u + static_cast<u32>(index) * 4u;
        const u32 moved = word(rt, slot) + delta;
        put(rt, slot, moved);
        give(ctx, moved);
        call(rt, ctx, 0x08915DB4u, {word(rt, slot), delta});
    }
}

// Calls 0x08915E94(entry, a1, a2 & 0xFF) for each entry of the counted list at a0.
void func_0891601C(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const s32 count = s32_at(rt, list);
    if (count <= 0) {
        give(ctx, static_cast<u32>(count));
        return;
    }
    s32 index = 0;
    do {
        call(rt, ctx, 0x08915E94u, {word(rt, list + 4u + static_cast<u32>(index) * 4u), context, flag});
        ++index;
    } while (index < s32_at(rt, list));
    give(ctx, 0u);
}

// Request handler (a0 = what, a1 = 0xFFFF to act): 1 resets the record at 0x08CF205C and returns it, 0 tail calls
// 0x08B28DC4 on the record's part at 0x08CF2094; every other case returns 0xFFFF.
void func_089161F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 request = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    constexpr u32 record = 0x08CF205Cu;
    if (request == 1u && selector == 0xFFFFu) {
        GuestFrame frame(ctx, 0x10u);
        put(rt, record + 0xCu, 0xFFFFFFFFu);
        put(rt, record + 0x18u, 0u);
        put(rt, record + 4u, 0u);
        put(rt, record + 0x10u, 0u);
        put(rt, record + 0x14u, 0u);
        put(rt, record, 0u);
        call(rt, ctx, 0x08B28DCCu, {0x08CF2094u});
        put_float(rt, record + 0x34u, 1.0f);
        for (u32 offset = 0x1Cu; offset <= 0x30u; offset += 4u) put(rt, record + offset, 0u);
        for (u32 address = 0x08CF2064u; address != 0x08CF2068u; ++address) put8(rt, address, 0u);
        give(ctx, record);
        return;
    }
    give(ctx, 0xFFFFu);
    if (request == 0u && selector == 0xFFFFu) tail_call(ctx, 0x08B28DC4u, {0x08CF2094u});
}

} // namespace st_0890A188
} // namespace gt::game

GT_DECOMP(0x0890A188u, gt::game::st_0890A188::func_0890A188, gt::ReturnKind::Word);
GT_DECOMP(0x0890F10Cu, gt::game::st_0890A188::func_0890F10C, gt::ReturnKind::Word);
GT_DECOMP(0x0890F664u, gt::game::st_0890A188::func_0890F664, gt::ReturnKind::Word);
GT_DECOMP(0x08910B8Cu, gt::game::st_0890A188::func_08910B8C, gt::ReturnKind::Word);
GT_DECOMP(0x089128E8u, gt::game::st_0890A188::func_089128E8, gt::ReturnKind::Word);
GT_DECOMP(0x08915DECu, gt::game::st_0890A188::func_08915DEC, gt::ReturnKind::Word);
GT_DECOMP(0x0891601Cu, gt::game::st_0890A188::func_0891601C, gt::ReturnKind::Word);
GT_DECOMP(0x089161F0u, gt::game::st_0890A188::func_089161F0, gt::ReturnKind::Word);
