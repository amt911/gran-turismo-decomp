// Structured rewrites of functions from 0890703C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

namespace {

// Adds one to the count at owner+0x2C, between the calls to 0x08B34888 and 0x08B34B24.
static void add_owner_reference_r2283(Game &game, u32 owner) {
    RecursiveLock_acquire(game, owner);
    put(game, owner + 0x2Cu, word(game, owner + 0x2Cu) + 1u);
    RecursiveLock_release(game, owner);
}

// Drops one from the count at owner+0x2C; a count already at zero tears the owner down instead. The disposer is held in the
// s-register `disposer_index`, the other values in s0.
static void release_owner_reference_r2283(Game &game, VisibleRegisters &registers, u32 owner, unsigned disposer_index) {
    RecursiveLock_acquire(game, owner);
    if (word(game, owner + 0x2Cu) == 0u) {
        const u32 held = owner + 0x34u;
        registers.set(0u, held);
        RecursiveLock_release(game, owner);
        const u32 holder = word(game, held + 4u);
        if (holder != 0u) {
            call_virtual(game, holder, 0u, {holder, word(game, owner + 0x34u)});
            put(game, held + 4u, 0u);
            put(game, owner + 0x34u, 0u);
        }
        func_08B28BE0(game);
        operator_delete(game, owner);
        return;
    }
    put(game, owner + 0x2Cu, word(game, owner + 0x2Cu) - 1u);
    u32 item = 0u;
    u32 disposer = 0u;
    registers.set(disposer_index, disposer);
    registers.set(0u, item);
    if (word(game, owner + 0x2Cu) == 0u) {
        const u32 pending = word(game, owner + 0x34u);
        if (pending != 0u) {
            disposer = word(game, owner + 0x38u);
            item = pending;
            registers.set(disposer_index, disposer);
            registers.set(0u, item);
            put(game, owner + 0x34u, 0u);
            put(game, owner + 0x38u, 0u);
        }
        if (u8_at(game, owner + 0x30u) != 0u) pulse_first_waiter(game, owner);
    }
    RecursiveLock_release(game, owner);
    if (item != 0u) call_virtual(game, item, 8u, {item});
    if (disposer != 0u) call_virtual(game, disposer, 0u, {disposer, item});
}

} // namespace

// Creates the object named by a1 into the shared pointer at a0, wraps it, queues a task for it on the owner *a3, then
// releases the shared references and calls 0x0890A78C with the object's +0x144, the name, a format, 0, the owner and the object.
GT_FUNCTION(0x0890703Cu, func_0890703C, Void, (Game &game, u32 self, u32 name, u32 a2, u32 owner_pointer)) {
    Frame frame(game, 0x30u);
    Saved saved(game, frame,
                {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u}, {22u, 0x28u}, {31u, 0x2Cu}});
    VisibleRegisters registers(game);
    registers.set(4u, self);
    registers.set(5u, name);
    registers.set(6u, owner_pointer);

    const u32 object = operator_new(game, 0x15Cu);
    registers.set(0u, object);
    Class_08CC5488_construct(game, object, name);
    put(game, self, object);
    const u32 object_block = operator_new(game, 0x10u);
    put(game, object_block + 4u, 1u);
    put(game, object_block, methods_08CC5518);
    put(game, object_block + 8u, 1u);
    put(game, object_block + 0xCu, object);
    put(game, self + 4u, object_block);
    if (object_block == 0u && object != 0u) call_virtual(game, object, 4u, {object, object});
    ignore_variadic_arguments(game, self + 4u, object, object);

    const u32 target = word(game, self);
    registers.set(0u, target);
    const u32 task = operator_new(game, 0x88u);
    registers.set(2u, task);
    Class_08CC3000_construct_2(game, task);
    put(game, task + 0x30u, 0x08BD4A8Cu);
    put(game, task + 0x38u, target);
    put(game, task, methods_08CC5530);
    for (const u32 offset : {0x20u, 0x24u, 0x28u, 0x2Cu, 0x34u, 0x80u, 0x84u}) put(game, task + offset, 0u);
    // The task's 13-byte name.
    const u32 text = text_08CA16CC;
    put_unaligned(game, task + 0x3Cu, word(game, text));
    put_unaligned(game, task + 0x40u, word(game, text + 4u));
    put_unaligned(game, task + 0x44u, word(game, text + 8u));
    put8(game, task + 0x48u, u8_at(game, text + 0xCu));

    const u32 owner = word(game, owner_pointer);
    registers.set(1u, owner);
    add_owner_reference_r2283(game, owner);
    put(game, frame.at(8u), task);
    add_owner_reference_r2283(game, owner);
    add_owner_reference_r2283(game, owner);
    const u32 task_block = operator_new(game, 0x14u);
    registers.set(0u, task_block);
    put(game, task_block + 4u, 1u);
    put(game, task_block + 8u, 1u);
    put(game, task_block, methods_08CC5570);
    put(game, task_block + 0xCu, task);
    put(game, task_block + 0x10u, owner);
    add_owner_reference_r2283(game, owner);
    put(game, frame.at(0xCu), task_block);
    release_owner_reference_r2283(game, registers, owner, 3u);
    if (word(game, frame.at(0xCu)) == 0u) call_virtual(game, task, 4u, {task});
    release_owner_reference_r2283(game, registers, owner, 3u);
    assign_counted_reference_2(game, frame.at(0xCu), task + 0x20u, task);
    step_track_load_task(game, word(game, frame.at(8u)));
    registers.set(0u, word(game, frame.at(0xCu)));
    release_block(game, word(game, frame.at(0xCu)));
    release_owner_reference_r2283(game, registers, owner, 2u);

    const u32 made = word(game, self);
    const u32 made_block = word(game, self + 4u);
    put(game, frame.at(4u), made_block);
    put(game, frame.at(0u), made);
    retain_block(game, made_block);
    start_resource_load(game, made + 0x144u, name, text_08CA16DC, 0u, owner_pointer, frame.at(0u));
    registers.set(0u, word(game, frame.at(4u)));
    release_block(game, word(game, frame.at(4u)));
    for (u32 index = 0u; index < 7u; ++index) registers.set(index, word(game, frame.at(0x10u + index * 4u)));
}

} // namespace gt::game
