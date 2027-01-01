// Functions that share the helpers of this file.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 release_counted(Game &game, u32 control) {
    if (control == 0u) return 0u;
    if (!count_down(game, control + 4u)) return 1u;
    call_virtual(game, control, 8u, {control});
    if (!count_down(game, control + 8u)) return 1u;
    const GuestResult destroyed = call_virtual(game, control, 0xCu, {control});
    return destroyed.v0;
}

} // namespace

// Class_08CC4200_swap_record_and_run_callback(self, first, second): builds a 0x548-byte record and a 0x10-byte counted holder, swaps them into
// self+0x10/+0x14 (releasing the old holder), resolves the member at 0x08C8A4E0 on the new object, and either calls it
// directly or queues a 0x14-byte node on the owner; finally unlocks the owner and releases the holder twice.
GT_FUNCTION(0x088FD0F0u, Class_08CC4200_swap_record_and_run_callback, Word, (Game &game, Ptr<Object_088FBC1C> self, Ptr<Object_088D8B20_1> first, u32 second)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08BCCDE4> block = static_cast<u32>(operator_new(game, 0x548u));
    construct_holder_for_task(game, pointer_cast<Object_088FC794>(block), first, second, 1u);
    block->method_table = pointer_cast<Object_08BBD564_answer>(methods_08CC51A8);
    local_0 = block;
    const Ptr<Object_08BBD564> counter = static_cast<u32>(operator_new(game, 0x10u));
    counter->f4 = 1u;
    counter->method_table = methods_08CC51B8;
    counter->f8 = 1u;
    counter->child_object = block;
    local_4 = counter;
    ignore_variadic_arguments(game, address_of(local_4), block, block, 1u);

    const Ptr<Object_088FBC1C_result> old_object = self->f10;
    const Ptr<Object_088FBC1C_result> new_object = local_0;
    const Ptr<Object_088FC630_counted> old_block = self->counted_block;
    const Ptr<Object_088FC630_counted> new_block = local_4;
    local_0 = old_object;
    self->counted_block = new_block;
    self->f10 = new_object;
    local_4 = old_block;
    if (old_block != 0u) release_counted(game, old_block);
    const Ptr<Object_088FBC1C_result> object = self->f10;

    const u32 pair_high = g_08C8A4E4;
    const u32 pair_low = method_08C8A4E0[0u];
    put(game, frame.at(0xCu), pair_high);
    put(game, frame.at(8u), pair_low);
    const u64 member = func_08BBC08C(game, frame.at(8u));
    const u32 member_low = static_cast<u32>(member);
    const u32 member_high = static_cast<u32>(member >> 32);
    const Ptr<Object_088FC630_counted> shared = self->counted_block;
    put(game, frame.at(0x10u), member_low);
    put(game, frame.at(0x14u), member_high);
    put(game, frame.at(0x20u), member_low);
    put(game, frame.at(0x24u), member_high);
    const Ptr<Object_088FBC1C_result> target = self->f10;
    if (shared != 0u) count_up(game, shared + 4u);
    const Ptr<Object_088FD0F0_owner> owner = pointer_cast<Object_088FD0F0_owner>(object->owner_address.owner);
    const u32 adjustment = word(game, frame.at(0x14u));
    const u32 function = word(game, frame.at(0x10u));
    if (shared != 0u) count_up(game, shared + 4u);
    RecursiveLock_acquire(game, address_of(owner->lock));

    if (owner->lock.node.f0 == 0u) {
        const Ptr<Object_088FD0F0_receiver> receiver = target + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
        u32 function_address = function;
        if ((adjustment & 1u) != 0u) function_address = word(game, receiver->method_table + function);
        call_pointer(game, function_address, {receiver});
    } else {
        const Ptr<Object_088FD0F0_slot> slot = owner + 0x34u;
        if (shared != 0u) count_up(game, shared + 4u);
        const Ptr<Object_08BBD154> node = static_cast<u32>(operator_new(game, 0x14u));
        node->method_table = methods_08CC51D0;
        node->target_object = target;
        node->shared_ref = shared;
        if (shared != 0u) count_up(game, shared + 4u);
        node->adjustment = adjustment;
        node->function_offset = function;
        if (slot->node != node) {
            const u32 previous = slot->previous;
            if (previous == 0u) {
                slot->node = node;
            } else {
                call_virtual(game, previous, 0u, {previous});
                slot->previous = 0u;
                slot->node = 0u;
                slot->node = node;
            }
            if (u8_at(game, &g_task_record_is_ready) == 0u) {
                if (static_cast<u32>(cxa_guard_acquire(game, &g_task_record_is_ready)) != 0u) {
                    g_task_start_methods = methods_08CC51E8;
                    cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_task_record_is_ready));
                }
            }
            slot->previous = &g_task_start_methods;
        }
        if (shared != 0u) release_counted(game, shared);
    }

    const u32 unlocked = static_cast<u32>(RecursiveLock_release(game, address_of(owner->lock)));
    if (shared != 0u) {
        release_counted(game, shared);
        return release_counted(game, shared);
    }
    return unlocked;
}

} // namespace gt::game
