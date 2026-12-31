// Structured rewrites of functions from 088AFBA4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// a0 = the thread object: 2 when its state says no more work (+0xA8), 3 when a 0x08AC03E0 check fails, 4 when a frame
// slot comes back empty, else 1. Drives the handler at +0x38 and builds the two frame slots of the record at +0x48.
GT_FUNCTION(0x088AFBA4u, drive_thread_handler_and_frame_slots, Word, (Game &game, Ptr<Object_088AFBA4> self)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08BAEF98, local_C, 0xCu);
    GT_LOCAL(Object_08963418_1, local_10, 0x10u);
    GT_LOCAL(Object_08BAEF98, local_24, 0x24u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u},
                                       {21u, 0x44u}, {22u, 0x48u}, {31u, 0x4Cu}});
    const Ptr<Object_08AC0248_1> state = self->child;
    if (word(game, state + 0xA8u) != 0u) {
        return 2u;
    }
    const u32 handler = self->handler;
    call_virtual(game, handler, 0x14u, {handler, word(game, state + 0xB8u)});
    const u32 pending_interface = self->handler;
    if (call_virtual(game, pending_interface, 0x18u, {pending_interface}).v0 != 0u) {
        const u32 first_interface = self->handler;
        const Ptr<u32> first = call_virtual(game, first_interface, 0x1Cu, {first_interface}).v0;
        const u32 count_interface = self->handler;
        const u32 count = call_virtual(game, count_interface, 0x18u, {count_interface}).v0;
        if (read_into_buffer(game, self, first, count, 0u) == 0u) {
            return 3u;
        }
    }
    const u32 program_interface = self->handler;
    const Ptr<Object_08909FC8> program = call_virtual(game, program_interface, 0x24u, {program_interface}).v0;
    self->program = program;
    const u32 stack_interface = self->handler;
    const u32 stack = call_virtual(game, stack_interface, 0x28u, {stack_interface}).v0;
    self->stack = stack;
    const u32 current_interface = self->handler;
    const u32 current = call_virtual(game, current_interface, 0x2Cu, {current_interface}).v0;
    self->voice_data.end = current;
    if (current == 0u) {
        const Ptr<Object_08909FC8> program_base = self->program;
        const u32 stack_base = self->stack;
        local_10.first_id = program_base == 0u ? 0u : program_base + 0x100u;
        local_10.second_id = stack_base == 0u ? 0u : stack_base + 0x80u;
        const Ptr<Object_08AC0248_1> holder = pointer_cast<Object_08AC0248_1>(self->pending_entry.f0);  // read before the call below
        construct_shared_object_pair(game, frame.at(0x18u), &local_10);
        const u32 slot_value = word(game, frame.at(0x18u));
        holder->lock.owner_thread = slot_value;
        assign_shared_pointer_retain_release(game, holder + 0x20u, frame.at(0x1Cu));
        holder->lock.depth = word(game, frame.at(0x20u));
        assign_shared_pointer_retain_release(game, holder + 0x28u, &local_24);
        release_shared_blocks_2(game, frame.at(0x18u));
        self->voice_data.end = self->pending_entry.f0 + 0x1Cu;
    }
    {
        const Ptr<Object_08AC0248_1> record = pointer_cast<Object_08AC0248_1>(self->pending_entry.f0);
        const Ptr<Object_088AFBA4_slot> slot = record + 8u;
        const Ptr<Object_088AFBA4_resolved> resolved = func_089624EC(game, self->voice_data.end);
        const Ptr<Object_08BBD3B4> payload = resolved->payload;
        if (payload == 0u) {
            put(game, frame.at(0x08u), 0u);
            local_C.f0 = 0u;
            slot->f0 = 0u;
            assign_shared_pointer_retain_release(game, address_of(slot->shared_pointer), &local_C);
        } else {
            const Ptr<Object_08909FC8> program = self->program;  // read before the lock call, which may change it
            const Ptr<Object_08ACD404_1> payload_lock = address_of(payload->lock);
            RecursiveLock_acquire(game, payload_lock);
            const u32 copied = allocate_aligned_block_3(game, address_of(payload->allocator), program, 0x80u);
            RecursiveLock_release(game, payload_lock);
            const Ptr<Object_088AFBA4_owner_v2> owner = resolved->owner;
            const Ptr<Object_08BBD3B4> parent = resolved->payload;
            retain_block(game, owner);
            put(game, frame.at(0x08u), copied);
            retain_block(game, owner);
            retain_block(game, owner);  // two refs for the node (+0xC and +0x14)
            const Ptr<Object_08BAEEBC> node = static_cast<u32>(operator_new(game, 0x18u));
            node->method_table = methods_08CC2F90;
            node->f4 = 1u;
            node->f8 = 1u;
            node->fC = copied;
            node->f10 = parent;
            node->f14 = owner;
            retain_block(game, owner);
            local_C.f0 = node;
            release_block(game, owner);
            if (node == 0u) {
                const Ptr<Object_08ACD404_1> parent_lock = address_of(parent->lock);
                RecursiveLock_acquire(game, parent_lock);
                free_block_3(game, address_of(parent->allocator), copied);
                const u32 cache = get_largest_free_block_size(game, address_of(parent->allocator));
                if (cache == parent->capacity) move_pending_nodes_to_list(game, parent_lock);
                RecursiveLock_release(game, parent_lock);
            }
            release_block(game, owner);
            ignore_variadic_arguments(game, address_of(local_C), copied, copied);
            release_block(game, owner);
            slot->f0 = word(game, frame.at(0x08u));
            assign_shared_pointer_retain_release(game, address_of(slot->shared_pointer), &local_C);
        }
    }
    release_block(game, local_C.f0);
    const Ptr<Object_0880D054_2> frame_object = self->pending_entry.f0->adjustment;
    if (frame_object == 0u) {
        return 4u;
    }
    const u32 position_interface = self->handler;
    const Ptr<u8> position = call_virtual(game, position_interface, 0x1Cu, {position_interface}).v0;
    const u32 length_interface = self->handler;
    const u32 length = call_virtual(game, length_interface, 0x18u, {length_interface}).v0;
    gt_libc_memcpy(game, frame_object, position, length);
    const u32 base_position_interface = self->handler;
    const Ptr<Object_0880D054_2> base = self->pending_entry.f0->adjustment;
    const u32 base_position = call_virtual(game, base_position_interface, 0x18u, {base_position_interface}).v0;
    const u32 limit_interface = self->handler;
    const u32 limit = call_virtual(game, limit_interface, 0x24u, {limit_interface}).v0;
    const u32 end_position_interface = self->handler;
    const u32 end_position = call_virtual(game, end_position_interface, 0x18u, {end_position_interface}).v0;
    if (read_into_buffer(game, self, base + base_position, limit - end_position, 0u) == 0u) {
        return 3u;
    }
    if (self->stack == 0u) {
        return 1u;
    }
    {
        const Ptr<Object_088AFBA4_slot2> slot2 = self->pending_entry.f0 + 0x10u;
        const Ptr<Object_088AFBA4_resolved2> resolved2 = func_089624F4(game, self->voice_data.end);
        const Ptr<Object_089625E0> payload2 = resolved2->payload;
        if (payload2 == 0u) {
            local_0 = 0u;
            put(game, frame.at(0x04u), 0u);
            slot2->f0 = 0u;
            assign_shared_pointer_retain_release(game, address_of(slot2->shared_pointer), frame.at(0x04u));
        } else {
            const u32 stack = self->stack;
            const u32 copied = get_block_word(game, payload2, stack, 0x80u);
            const u32 owner = resolved2->owner;
            const Ptr<Object_089625E0> parent = resolved2->payload;
            local_0 = copied;
            retain_block(game, owner);
            retain_block(game, owner);
            retain_block(game, owner);
            const Ptr<Object_08BAED0C> node = static_cast<u32>(operator_new(game, 0x18u));
            node->method_table = methods_08CC2FA8;
            node->f4 = 1u;
            node->f8 = 1u;
            node->text = copied;
            node->base_object = parent;
            node->f14 = owner;
            retain_block(game, owner);
            put(game, frame.at(0x04u), node);
            release_block(game, owner);
            if (node == 0u) free_block_4(game, parent, copied);
            release_block(game, owner);
            ignore_variadic_arguments(game, frame.at(0x04u), copied, copied);
            release_block(game, owner);
            slot2->f0 = local_0;
            assign_shared_pointer_retain_release(game, address_of(slot2->shared_pointer), frame.at(0x04u));
        }
    }
    release_block(game, word(game, frame.at(0x04u)));
    const Ptr<u32> second_object = word(game, self->pending_entry.f0 + 0x10u);
    if (second_object == 0u) {
        return 4u;
    }
    const u32 span_interface = self->handler;
    const u32 span = call_virtual(game, span_interface, 0x28u, {span_interface}).v0;
    if (read_into_buffer(game, self, second_object, span, 1u) == 0u) {
        return 3u;
    }
    return 1u;
}

} // namespace gt::game
