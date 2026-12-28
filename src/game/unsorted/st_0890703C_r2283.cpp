// Structured rewrites of functions from 0890703C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890703C_r2283 {

using namespace gt::game::structured;

namespace {

// The s-register `index` as the original holds it across its calls. The callees save these on their stacks, and a constructor
// further on copies never-written stack words into the object, so what they hold shows in memory.
static void hold_r2283(AllegrexContext &ctx, unsigned index, u32 value) { ctx.gpr[16u + index] = value; }

// Adds one to the count at owner+0x2C, between the calls to 0x08B34888 and 0x08B34B24.
static void add_owner_reference_r2283(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    call(rt, ctx, 0x08B34888u, {owner});
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {owner});
}

// Drops one from the count at owner+0x2C; a count already at zero tears the owner down instead. The disposer is held in the
// s-register `disposer_index`, the other values in s0.
static void release_owner_reference_r2283(Runtime &rt, AllegrexContext &ctx, u32 owner, unsigned disposer_index) {
    call(rt, ctx, 0x08B34888u, {owner});
    if (word(rt, owner + 0x2Cu) == 0u) {
        const u32 held = owner + 0x34u;
        hold_r2283(ctx, 0u, held);
        call(rt, ctx, 0x08B34B24u, {owner});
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
    hold_r2283(ctx, disposer_index, disposer);
    hold_r2283(ctx, 0u, item);
    if (word(rt, owner + 0x2Cu) == 0u) {
        const u32 pending = word(rt, owner + 0x34u);
        if (pending != 0u) {
            disposer = word(rt, owner + 0x38u);
            item = pending;
            hold_r2283(ctx, disposer_index, disposer);
            hold_r2283(ctx, 0u, item);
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

// Creates the object named by a1 into the shared pointer at a0, wraps it, queues a task for it on the owner *a3, then
// releases the shared references and calls 0x0890A78C with the object's +0x144, the name, a format, 0, the owner and the object.
void func_0890703C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 owner_pointer = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const Saved saved(rt, ctx, frame,
                      {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {31u, 0x2Cu}});
    hold_r2283(ctx, 4u, self);
    hold_r2283(ctx, 5u, name);
    hold_r2283(ctx, 6u, owner_pointer);

    const u32 object = call(rt, ctx, 0x08B62344u, {0x15Cu});
    hold_r2283(ctx, 0u, object);
    call(rt, ctx, 0x08BD5870u, {object, name});
    put(rt, self, object);
    const u32 object_block = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, object_block + 4u, 1u);
    put(rt, object_block, methods_08CC5518);
    put(rt, object_block + 8u, 1u);
    put(rt, object_block + 0xCu, object);
    put(rt, self + 4u, object_block);
    if (object_block == 0u && object != 0u) call_virtual(rt, ctx, object, 4u, {object, object});
    call(rt, ctx, 0x08B8E380u, {self + 4u, object, object});

    const u32 target = word(rt, self);
    hold_r2283(ctx, 0u, target);
    const u32 task = call(rt, ctx, 0x08B62344u, {0x88u});
    hold_r2283(ctx, 2u, task);
    call(rt, ctx, 0x08AC0640u, {task});
    put(rt, task + 0x30u, 0x08BD4A8Cu);
    put(rt, task + 0x38u, target);
    put(rt, task, methods_08CC5530);
    for (const u32 offset : {0x20u, 0x24u, 0x28u, 0x2Cu, 0x34u, 0x80u, 0x84u}) put(rt, task + offset, 0u);
    // The task's 13-byte name.
    const u32 text = text_08CA16CC;
    put_unaligned(rt, task + 0x3Cu, word(rt, text));
    put_unaligned(rt, task + 0x40u, word(rt, text + 4u));
    put_unaligned(rt, task + 0x44u, word(rt, text + 8u));
    put8(rt, task + 0x48u, u8_at(rt, text + 0xCu));

    const u32 owner = word(rt, owner_pointer);
    hold_r2283(ctx, 1u, owner);
    add_owner_reference_r2283(rt, ctx, owner);
    put(rt, frame.at(8u), task);
    add_owner_reference_r2283(rt, ctx, owner);
    add_owner_reference_r2283(rt, ctx, owner);
    const u32 task_block = call(rt, ctx, 0x08B62344u, {0x14u});
    hold_r2283(ctx, 0u, task_block);
    put(rt, task_block + 4u, 1u);
    put(rt, task_block + 8u, 1u);
    put(rt, task_block, methods_08CC5570);
    put(rt, task_block + 0xCu, task);
    put(rt, task_block + 0x10u, owner);
    add_owner_reference_r2283(rt, ctx, owner);
    put(rt, frame.at(0xCu), task_block);
    release_owner_reference_r2283(rt, ctx, owner, 3u);
    if (word(rt, frame.at(0xCu)) == 0u) call_virtual(rt, ctx, task, 4u, {task});
    release_owner_reference_r2283(rt, ctx, owner, 3u);
    call(rt, ctx, 0x08BD368Cu, {frame.at(0xCu), task + 0x20u, task});
    call(rt, ctx, 0x08BD4A8Cu, {word(rt, frame.at(8u))});
    hold_r2283(ctx, 0u, word(rt, frame.at(0xCu)));
    release_block(rt, ctx, word(rt, frame.at(0xCu)));
    release_owner_reference_r2283(rt, ctx, owner, 2u);

    const u32 made = word(rt, self);
    const u32 made_block = word(rt, self + 4u);
    put(rt, frame.at(4u), made_block);
    put(rt, frame.at(0u), made);
    give(ctx, made);
    retain_block(rt, ctx, made_block);
    call(rt, ctx, 0x0890A78Cu, {made + 0x144u, name, text_08CA16DC, 0u, owner_pointer, frame.at(0u)});
    hold_r2283(ctx, 0u, word(rt, frame.at(4u)));
    release_block(rt, ctx, word(rt, frame.at(4u)));
    for (u32 index = 0u; index < 7u; ++index) hold_r2283(ctx, index, word(rt, frame.at(0x10u + index * 4u)));
}

} // namespace st_0890703C_r2283
} // namespace gt::game

GT_DECOMP(0x0890703Cu, gt::game::st_0890703C_r2283::func_0890703C, gt::ReturnKind::Word);
