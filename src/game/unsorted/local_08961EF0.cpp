// Functions that share the helpers of this file.
#include "gt/globals/08CC6.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08BE.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Takes one more reference of the owner (count at +0x2C); the caller holds the owner's lock.
void add_owner_reference(Game &game, u32 owner) {
    put(game, owner + 0x2Cu, word(game, owner + 0x2Cu) + 1u);
    RecursiveLock_release(game, owner);
}

// Drops one owner reference under the owner's lock (taken by the caller); the last one tears the owner down.
void drop_owner_reference(Game &game, u32 owner) {
    if (word(game, owner + 0x2Cu) == 0u) {
        RecursiveLock_release(game, owner);
        const u32 slot = owner + 0x34u;
        const u32 target = word(game, slot + 0x4u);
        if (target != 0u) {
            call_virtual(game, target, 0u, {target, word(game, owner + 0x34u)});
            put(game, slot + 0x4u, 0u);
            put(game, owner + 0x34u, 0u);
        }
        func_08B28BE0(game);
        operator_delete(game, owner);
        return;
    }
    u32 deleter = 0u;
    u32 object = 0u;
    put(game, owner + 0x2Cu, word(game, owner + 0x2Cu) - 1u);
    if (word(game, owner + 0x2Cu) == 0u) {
        const u32 held = word(game, owner + 0x34u);
        if (held != 0u) {
            deleter = word(game, owner + 0x38u);
            object = held;
            put(game, owner + 0x34u, 0u);
            put(game, owner + 0x38u, 0u);
        }
        if (u8_at(game, owner + 0x30u) != 0u) pulse_first_waiter(game, owner);
    }
    RecursiveLock_release(game, owner);
    if (object != 0u) call_virtual(game, object, 0x8u, {object});
    if (deleter != 0u) call_virtual(game, deleter, 0u, {deleter, object});
}

} // namespace

// Constructs a 0x88-byte job from the source record and the context, wraps it in a counted handle, hands it to the owner's
// queue under the owner's lock and drops the local references. A ninth argument on the stack points to a counted pair.
GT_FUNCTION(0x08961EF0u, queue_load_job, Void, (Game &game, Ptr<Object_0889C2C0_2> source, u32 name, u32 word_a2, u32 word_a3,
            u32 value_58, u32 value_5c, u32 value_60, u32 value_64)) {
    Frame frame(game, 0x50u);
    const Ptr<Object_08961EF0_pair_argument> pair_argument = word(game, frame.at(0x50u));
    const u32 counted = pair_argument->f4;
    put(game, frame.at(0x10u), word_a2);
    put(game, frame.at(0x14u), word_a3);
    const u32 first = pair_argument->f0;
    retain_block(game, counted);

    const Ptr<Object_08BE079C_2> job = static_cast<u32>(operator_new(game, 0x88u));
    Class_08CC3000_construct_2(game, pointer_cast<Object_08AC0640>(job));
    job->f30 = 0x08BE2F7Cu;
    job->method_table = pointer_cast<Object_08BE068C_table>(methods_08CC6868);
    job->f38 = first;
    job->f20 = 0u;
    job->weak_block = 0u;
    job->f28 = 0u;
    job->f2C = 0u;
    job->f34 = 0u;
    job->f3C = counted;
    retain_block(game, counted);

    job->f40 = source->f0;
    const Ptr<Object_08873ADC_node> shared_a = source->first_counted;
    job->f44 = shared_a;
    retain_block(game, shared_a);
    job->f48 = source->f8;
    const Ptr<Object_08873ADC_node> shared_b = source->second_counted;
    job->f4C = shared_b;
    retain_block(game, shared_b);

    String_construct_characters(game, address_of(job->text), name, frame.at(0u));
    job->f58 = value_58;
    job->f54 = word(game, frame.at(0x10u));
    job->f5C = value_5c;
    job->f60 = value_60;
    job->f64 = value_64;
    job->f70 = 0u;
    job->f74 = 0u;
    job->f78 = 0u;
    job->f7C = 0u;
    job->f80 = 0u;
    job->f84 = 0u;
    const Ptr<Object_08961EF0_owner> owner = word(game, word(game, frame.at(0x14u)));

    RecursiveLock_acquire(game, address_of(owner->lock));
    add_owner_reference(game, owner);
    put(game, frame.at(0x4u), job);
    RecursiveLock_acquire(game, address_of(owner->lock));
    add_owner_reference(game, owner);
    RecursiveLock_acquire(game, address_of(owner->lock));
    add_owner_reference(game, owner);

    const Ptr<Object_08BE068C> handle = static_cast<u32>(operator_new(game, 0x14u));
    handle->f4 = 1u;
    handle->f8 = 1u;
    handle->method_table = methods_08CC68A8;
    handle->child = job;
    handle->owner = owner;
    RecursiveLock_acquire(game, address_of(owner->lock));
    add_owner_reference(game, owner);
    put(game, frame.at(0x8u), handle);
    RecursiveLock_acquire(game, address_of(owner->lock));

    drop_owner_reference(game, owner);
    if (word(game, frame.at(0x8u)) == 0u) call_virtual(game, job, 0x4u, {job});

    RecursiveLock_acquire(game, address_of(owner->lock));
    drop_owner_reference(game, owner);

    assign_weak_pointer_3(game, frame.at(0x8u), job + 0x20u, job);
    update_load_state(game, word(game, frame.at(0x4u)));
    release_block(game, word(game, frame.at(0x8u)));

    RecursiveLock_acquire(game, address_of(owner->lock));
    drop_owner_reference(game, owner);

    release_block(game, counted);
}

} // namespace gt::game
