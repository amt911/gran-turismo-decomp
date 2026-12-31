// Structured rewrites of functions from 0890A188 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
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
    u32 held = 0u;
    u32 owner = 0u;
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
GT_FUNCTION(0x0890A188u, start_cached_resource_load, Void,
            (Game &game, u32 field_40, Ptr<Object_0889C2C0_2> source, u32 text, u32 field_58, u32 flag_word, Ptr<Object_0889C2C0_5> user_holder, Ptr<Object_0890A188_6> shared)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08873ADC_node> block = shared->f4;
    const u32 object = shared->f0;
    retain_block(game, block);

    const Ptr<Object_08BD0B30> task = static_cast<u32>(operator_new(game, 0x16Cu));
    Class_08CC3000_construct_2(game, pointer_cast<Object_08AC0640>(task));
    task->f30 = 0x08BD8780u;
    task->method_table = pointer_cast<Object_08BD5EFC_table>(methods_08CC5588);
    task->f38 = object;
    for (u32 offset = 0x20u; offset <= 0x2Cu; offset += 4u) put(game, task + offset, 0u);
    task->f34 = 0u;
    task->f3C = block;
    retain_block(game, block);
    task->f40 = field_40;
    task->f44 = source->f0;
    const Ptr<Object_08873ADC_node> first_block = source->first_counted;
    task->f48 = first_block;
    retain_block(game, first_block);
    task->f4C = source->f8;
    const Ptr<Object_08873ADC_node> second_block = source->second_counted;
    task->f50 = second_block;
    retain_block(game, second_block);
    String_construct_characters(game, address_of(task->f54), text, frame.at(0u));
    task->f58 = field_58;
    task->f68 = 0u;
    task->f6C.f0 = 0u;
    for (u32 offset = 0x140u; offset <= 0x154u; offset += 4u) put(game, task + offset, 0u);
    for (u32 offset = 0x15Cu; offset <= 0x168u; offset += 4u) put(game, task + offset, 0u);
    if (flag != 0u) {
        const Ptr<Object_0890AD68> found = open_entry_by_key(game, address_of(task->f5C), address_of(task->f6C), task->f54.string_data);
        task->f68 = found;
    }

    const Ptr<Object_0890A188_user> user = user_holder->user;
    hold_user_046(game.rt, game.ctx, user);
    put(game, frame.at(4u), task);
    hold_user_046(game.rt, game.ctx, user);
    hold_user_046(game.rt, game.ctx, user);

    const Ptr<Object_08BD5EFC> control = static_cast<u32>(operator_new(game, 0x14u));
    control->f4 = 1u;
    control->f8 = 1u;
    control->f0 = methods_08CC55C8;
    control->fC = task;
    control->f10 = user;
    hold_user_046(game.rt, game.ctx, user);
    local_8 = control;

    drop_user_046(game.rt, game.ctx, user);
    if (local_8 == 0u) call_virtual(game, task, 4u, {task});
    drop_user_046(game.rt, game.ctx, user);
    assign_counted_task_pointer(game, address_of(local_8), task + 0x20u, task);
    step_cached_resource_load(game, word(game, frame.at(4u)));
    release_block(game, local_8);
    drop_user_046(game.rt, game.ctx, user);
    release_block(game, block);
}

// Runs 0x0890EFC0 on the object (a0), then releases the shared block at +4; the final destroy is a tail call.
GT_FUNCTION(0x0890F10Cu, release_held_and_shared_block, Void, (Game &game, Ptr<Object_0890F10C> self)) {
    Ptr<Object_0890F10C_block> block = 0u;
    {
        GT_FRAME(0x10u);
        release_held_shared_block(game, pointer_cast<Object_0890EFC0>(self));
        block = self->block;
        if (block == 0u || !count_down(game, block + 4u)) return;
        call_virtual(game, block, 8u, {block});
        if (!count_down(game, block + 8u)) return;
    }
    const Ptr<Object_0890F10C_table> table = block->table;
    call_address(game, table->release_method, {block});
}

// Refreshes the entries of a list (a1) from a holder (a2), up to the smaller of both counts; a0 + 0x80 keeps the last value
// of each entry, and an unchanged value takes a different update than a changed one.
GT_FUNCTION(0x0890F664u, refresh_entries_from_holder, Void, (Game &game, Ptr<Object_0890F664> self, Ptr<Object_0890F664_1> list, u32 holder)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Vector4, local_14, 0x14u);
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
        const u32 previous = self->previous[index];
        self->previous[index] = value;
        call_virtual(game, object, 0x10u, {object, address_of(local_8)});
        set_second_vector3(game, list, index, &local_8);
        call_virtual(game, object, 0x14u, {object, address_of(local_14)});
        func_08AB8930(game, list, index, &local_14);
        if (value == previous) {
            call_virtual(game, object, 0x18u, {object, address_of(local_8)});
            set_first_vector3(game, list, index, &local_8);
        } else {
            func_08AB8720(game, list);
        }
        func_08AB897C(game, list, index, 0u, 1.0f);
    }
}

// Once only (byte at a0): sets up the object a1 with a2, then records it at a0 + 8 with -1 at a0 + 4.
GT_FUNCTION(0x08910B8Cu, attach_object_once, Void, (Game &game, Ptr<Object_08910B8C> state, Ptr<Object_08910B8C_1> object, Ptr<Object_08898918_1> context)) {
    GT_FRAME(0x10u);
    if (object == 0u || context == 0u) return;
    const u32 done = state->is_attached;
    if (done != 0u) {
        return;
    }
    relocate_moved_pointers(game, object);
    init_float_pairs_in_range(game, object, context);
    state->is_attached = 1u;
    state->attached_object = object;
    state->f4 = 0xFFFFFFFFu;
}

// Relocates an object (a0) that was moved: +4 holds its old address, and each pointer of the range that 0x08915D8C and
// 0x08915D9C give, from +0x14 on, is shifted by the distance and passed to 0x08915DB4.
GT_FUNCTION(0x08915DECu, relocate_moved_pointers, Void, (Game &game, Ptr<Object_08910B8C_1> self)) {
    GT_FRAME(0x20u);
    const s32 first = signed_of(func_08915D8C(game, self));
    const s32 end = signed_of(func_08915D9C(game, self));
    const Ptr<Object_08910B8C_1> previous = self->previous;
    self->previous = self;
    const u32 delta = self - previous;
    if (first >= end) return;
    for (s32 index = first; index != end; ++index) {
        const Ptr<Object_08915DEC_slot> slot = address_of(self->f14[index]);
        const Ptr<u32> moved = slot->address + delta;
        slot->address = moved;
        add_to_each_word(game, slot->address, delta);
    }
}

// Calls 0x08915E94(entry, a1, flag_word & 0xFF) for each entry of the counted list at a0.
GT_FUNCTION(0x0891601Cu, init_all_float_pairs, Void, (Game &game, Ptr<u32> list, Ptr<Object_08898918_1> context, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    const s32 count = signed_of(*list);
    if (count <= 0) {
        return;
    }
    s32 index = 0;
    do {
        init_float_pair_2(game, list[index + 1u], context, flag);
        ++index;
    } while (index < signed_of(*list));
}

// Request handler (a0 = what, a1 = 0xFFFF to act): 1 resets the record at 0x08CF205C and returns it, 0 tail calls
// 0x08B28DC4 on the record's part at 0x08CF2094; every other case returns 0xFFFF.
GT_FUNCTION(0x089161F0u, init_or_destroy_static_record, Word, (Game &game, u32 request, u32 selector)) {
    constexpr Ptr<Object_089161F0_record> record = pointer_cast<Object_089161F0_record>(&g_08CF205C);
    if (request == 1u && selector == 0xFFFFu) {
        GT_FRAME(0x10u);
        record->fC = 0xFFFFFFFFu;
        record->f18 = 0u;
        record->f4 = 0u;
        record->f10 = 0u;
        record->f14 = 0u;
        record->f0 = 0u;
        LightMutex_create(game, &g_static_record_mutex);
        record->f34 = 1.0f;
        for (u32 offset = 0x1Cu; offset <= 0x30u; offset += 4u) put(game, record + offset, 0u);
        for (u32 address = data_static_record_start; address != data_static_record_end; ++address) *Ptr<u8>{address} = 0u;
        return record;
    }
    if (request == 0u && selector == 0xFFFFu) return LightMutex_delete_mutex(game, &g_static_record_mutex);
    return 0xFFFFu;
}

} // namespace gt::game
