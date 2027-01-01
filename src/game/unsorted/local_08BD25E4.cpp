// Functions that share the helpers of this file.
#include "gt/globals/08CC5.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void lock_drop_use(Game &game, u32 owner) {
    if (word(game, owner + 0x2Cu) == 0u) {
        RecursiveLock_release(game, owner);
        const u32 weak = owner + 0x34u;
        const u32 holder = word(game, weak + 4u);
        if (holder != 0u) {
            call_virtual(game, holder, 0u, {holder, word(game, owner + 0x34u)});
            put(game, weak + 4u, 0u);
            put(game, owner + 0x34u, 0u);
        }
        func_08B28BE0(game);
        operator_delete(game, owner);
        return;
    }
    u32 dropped_second = 0u;
    u32 dropped_first = 0u;
    put(game, owner + 0x2Cu, word(game, owner + 0x2Cu) - 1u);
    if (word(game, owner + 0x2Cu) == 0u) {
        const u32 weak_object = word(game, owner + 0x34u);
        if (weak_object != 0u) {
            dropped_second = word(game, owner + 0x38u);
            dropped_first = weak_object;
            put(game, owner + 0x34u, 0u);
            put(game, owner + 0x38u, 0u);
        }
        if (u8_at(game, owner + 0x30u) != 0u) pulse_first_waiter(game, owner);
    }
    RecursiveLock_release(game, owner);
    if (dropped_first != 0u) call_virtual(game, dropped_first, 8u, {dropped_first});
    if (dropped_second != 0u) call_virtual(game, dropped_second, 0u, {dropped_second, dropped_first});
}

} // namespace

// create_shared_object_2(result, a, b, c, shared_ptr): builds a 0xA4-byte object (operator_new + Class_08CC3000_construct_2; vtable 0x08CC53A0, words
// set to 0 / a / 0x08BD0C84, two libc_strcpy calls with b and c) and its 0x14-byte control block (vtable 0x08CC53E0, counts 1,
// object, the owner s3 = *shared_ptr), stores {object, control} to result[0..1] under the owner's lock (RecursiveLock_acquire /
// RecursiveLock_release, use count +0x2C counted up for each of the four holders) and finishes with assign_shared_pointer_with_owner_refcount(result + 4, object +
// 0x20, object). Each lock section drops one use: when the count reaches 0 the owner's weak state (+0x34 / +0x38) is
// released (virtual slots 8 and 0), pulse_first_waiter if byte +0x30 is set. Returns result.
GT_FUNCTION(0x08BD25E4u, create_shared_object_2, Void, (Game &game, Ptr<Object_08BD25E4> result, Ptr<Object_08898918_1> first, u32 second, u32 third, Ptr<Object_08BD25E4_4> owner_at)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08BCF958> pair = address_of(result->pair);
    const Ptr<Object_08BCF958_2> object = static_cast<u32>(operator_new(game, 0xA4u));
    Class_08CC3000_construct_2(game, pointer_cast<Object_08AC0640>(object));
    const Ptr<Object_08BCF958_1> inner = address_of(object->inner_object);
    object->inner_object.f0 = 0u;
    inner->next.f0 = 0u;
    object->method_table = pointer_cast<Object_08BCF828_table>(methods_08CC53A0);
    object->f30 = 0x08BD0C84u;
    object->f38 = first;
    for (const u32 offset : {0x28u, 0x2Cu, 0x34u, 0x80u, 0x84u, 0x88u, 0x8Cu, 0x94u, 0x98u, 0x9Cu, 0xA0u}) put(game, object + offset, 0u);
    libc_strcpy(game, object + 0x3Cu, second);
    libc_strcpy(game, object + 0x5Cu, third);
    const Ptr<Object_08BD25E4_owner> owner = owner_at->owner;
    {
        RecursiveLock_acquire(game, address_of(owner->lock));
        owner->lock.node.f0 += 1u;
        RecursiveLock_release(game, address_of(owner->lock));
    }
    result->f0 = object;
    RecursiveLock_acquire(game, address_of(owner->lock));
    owner->lock.node.f0 += 1u;
    RecursiveLock_release(game, address_of(owner->lock));
    {
        RecursiveLock_acquire(game, address_of(owner->lock));
        owner->lock.node.f0 += 1u;
        RecursiveLock_release(game, address_of(owner->lock));
    }
    const Ptr<Object_08BCF828> control = static_cast<u32>(operator_new(game, 0x14u));
    control->f4 = 1u;
    control->reference_count = 1u;
    control->method_table = pointer_cast<Object_08BCF958_vtable>(methods_08CC53E0);
    control->fC = object;
    control->owner = owner;
    RecursiveLock_acquire(game, address_of(owner->lock));
    owner->lock.node.f0 += 1u;
    RecursiveLock_release(game, address_of(owner->lock));
    pair->control = control;
    RecursiveLock_acquire(game, address_of(owner->lock));
    lock_drop_use(game, owner);
    if (pair->control == 0u) call_virtual(game, object, 4u, {object});
    RecursiveLock_acquire(game, address_of(owner->lock));
    lock_drop_use(game, owner);
    assign_shared_pointer_with_owner_refcount(game, pair, inner, object);
    RecursiveLock_acquire(game, address_of(owner->lock));
    lock_drop_use(game, owner);
}

} // namespace gt::game
