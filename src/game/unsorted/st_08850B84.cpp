// Structured rewrites of functions from 08850B84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08850B84 {

using namespace gt::game::structured;

namespace {

// The script value made from `source`: 0x088547C4 puts it in the holder at `slot`, 0x08854678 takes what the caller needs
// from it, and the holder is destroyed again.
static u32 converted_value_r530(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 source) {
    call(rt, ctx, 0x088547C4u, {slot, source});
    const u32 holder = word(rt, slot);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
    const u32 converted = call(rt, ctx, 0x08854678u, {holder});
    call(rt, ctx, guest::holder_destroy, {slot});
    return converted;
}

// Adds one to the count at owner+0x2C, between the calls to 0x08B34888 and 0x08B34B24.
static void add_owner_reference_r530(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {owner});
}

// Drops one from the count at owner+0x2C; a count already at zero tears the owner down instead.
static void release_owner_reference_r530(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) == 0u) {
        call(rt, ctx, 0x08B34B24u, {owner});
        const u32 held = owner + 0x34u;
        const u32 holder = word(rt, held + 4u);
        if (holder != 0u) {
            call_virtual(rt, ctx, holder, 0u, {holder, word(rt, owner + 0x34u)});
            put(rt, held + 4u, 0u);
            put(rt, owner + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {owner});
        call(rt, ctx, 0x08B64654u, {owner});
        return;
    }
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
    u32 item = 0u;
    u32 disposer = 0u;
    if (word(rt, owner + 0x2Cu) == 0u) {
        const u32 pending = word(rt, owner + 0x34u);
        if (pending != 0u) {
            disposer = word(rt, owner + 0x38u);
            item = pending;
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
        }
        if (u8_at(rt, owner + 0x30u) != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
    }
    call(rt, ctx, 0x08B34B24u, {owner});
    if (item != 0u) call_virtual(rt, ctx, item, 8u, {item});
    if (disposer != 0u) call_virtual(rt, ctx, disposer, 0u, {disposer, item});
}

} // namespace

// Creates the object named by a1 into the shared pointer at `self` (a0), queues a task for it on the owner at *a3,
// then calls 0x0890A78C with the object's +0x144, the name, a format string and the owner.
void func_0890703C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 owner_pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);

    const u32 object = call(rt, ctx, 0x08B62344u, {0x15Cu});
    call(rt, ctx, 0x08BD5870u, {object, name});
    put(rt, self, object);
    const u32 object_block = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, object_block + 4u, 1u);
    put(rt, object_block, 0x08CC5518u);
    put(rt, object_block + 8u, 1u);
    put(rt, object_block + 0xCu, object);
    put(rt, self + 4u, object_block);
    if (object_block == 0u && object != 0u) call_virtual(rt, ctx, object, 4u, {object, object});
    call(rt, ctx, 0x08B8E380u, {self + 4u, object, object});

    const u32 target = word(rt, self);
    const u32 task = call(rt, ctx, 0x08B62344u, {0x88u});
    call(rt, ctx, 0x08AC0640u, {task});
    put(rt, task + 0x30u, 0x08BD4A8Cu);
    put(rt, task + 0x38u, target);
    put(rt, task, 0x08CC5530u);
    for (const u32 offset : {0x20u, 0x24u, 0x28u, 0x2Cu, 0x34u, 0x80u, 0x84u}) put(rt, task + offset, 0u);
    // The task's 13-byte name.
    const u32 text = 0x08CA16CCu;
    const u32 first = word(rt, text), second = word(rt, text + 4u), third = word(rt, text + 8u);
    put_unaligned(rt, task + 0x3Cu, first);
    put_unaligned(rt, task + 0x40u, second);
    put_unaligned(rt, task + 0x44u, third);
    put8(rt, task + 0x48u, u8_at(rt, text + 0xCu));

    const u32 owner = word(rt, owner_pointer);
    add_owner_reference_r530(rt, ctx, owner);
    put(rt, frame.at(8u), task);
    add_owner_reference_r530(rt, ctx, owner);
    add_owner_reference_r530(rt, ctx, owner);
    const u32 task_block = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, task_block + 4u, 1u);
    put(rt, task_block + 8u, 1u);
    put(rt, task_block, 0x08CC5570u);
    put(rt, task_block + 0xCu, task);
    put(rt, task_block + 0x10u, owner);
    add_owner_reference_r530(rt, ctx, owner);
    put(rt, frame.at(0xCu), task_block);
    release_owner_reference_r530(rt, ctx, owner);
    if (word(rt, frame.at(0xCu)) == 0u) call_virtual(rt, ctx, task, 4u, {task});
    release_owner_reference_r530(rt, ctx, owner);
    call(rt, ctx, 0x08BD368Cu, {frame.at(0xCu), task + 0x20u, task});
    call(rt, ctx, 0x08BD4A8Cu, {word(rt, frame.at(8u))});
    release_block(rt, ctx, word(rt, frame.at(0xCu)));
    release_owner_reference_r530(rt, ctx, owner);

    const u32 made = word(rt, self);
    const u32 made_block = word(rt, self + 4u);
    put(rt, frame.at(4u), made_block);
    put(rt, frame.at(0u), made);
    give(ctx, made);
    retain_block(rt, ctx, made_block);
    call(rt, ctx, 0x0890A78Cu, {made + 0x144u, name, 0x08CA16DCu, 0u, owner_pointer, frame.at(0u)});
    release_block(rt, ctx, word(rt, frame.at(4u)));
}

} // namespace st_08850B84
} // namespace gt::game

GT_DECOMP(0x0890703Cu, gt::game::st_08850B84::func_0890703C, gt::ReturnKind::Word);
