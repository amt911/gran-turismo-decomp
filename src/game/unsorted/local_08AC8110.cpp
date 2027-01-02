// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 new_node(Game &game, u32 pool, u32 item) {
    const u32 node = allocate_aligned_block_3(game, pool, 0xCu, 0x10u);
    if (node != 0u) {
        put(game, node, item);
        put(game, node + 4u, 0u);
        put(game, node + 8u, 0u);
    }
    return node;
}

struct Insertion {
    bool existing;  // the key already had a node: nothing was stored
    u32 v0;         // v0 as the original leaves it
};

Insertion insert_node(Game &game, u32 table, u32 slots, u32 key, u32 node) {
    const u32 keys = table + 4u * slots;
    const u32 used = table + 8u * slots;
    const u32 capacity_at = table + 9u * slots;
    const u32 capacity = word(game, capacity_at);
    s32 index = -1;
    if (capacity != 0u) {
        for (u32 i = 0u; i != capacity; ++i) {
            if (u8_at(game, used + i) != 0u && word(game, keys + 4u * i) == key) {
                if (word(game, table + 4u * i) != 0u) return {true, table + 4u * i};
                break;
            }
        }
        u32 i = 0u;
        if (u8_at(game, used) != 0u) {
            for (i = 1u; i != capacity && u8_at(game, used + i) != 0u; ++i) {
            }
        }
        if (i != capacity) {
            put8(game, used + i, 1u);
            index = static_cast<s32>(i);
        }
    }
    const u32 slot = static_cast<u32>(index);
    const u32 count = word(game, capacity_at + 4u) + 1u;
    put(game, keys + 4u * slot, key);
    put(game, capacity_at + 4u, count);
    put(game, table + 4u * slot, node);
    put(game, node + 4u, 0u);
    if (index > 0) {
        const s32 limit = static_cast<s32>(word(game, capacity_at));
        for (s32 j = index - 1; j >= 0; --j) {
            if (j >= limit || u8_at(game, used + static_cast<u32>(j)) == 0u) continue;
            const u32 previous = word(game, table + 4u * static_cast<u32>(j));
            if (previous == 0u) continue;
            put(game, previous + 8u, node);
            put(game, node + 4u, previous);
            break;
        }
    }
    const s32 next = index + 1;
    put(game, node + 8u, 0u);
    if (static_cast<u32>(next) < slots) {
        const s32 limit = static_cast<s32>(word(game, capacity_at));
        for (s32 j = next; j != static_cast<s32>(slots); ++j) {
            if (j >= limit || j < 0 || u8_at(game, used + static_cast<u32>(j)) == 0u) continue;
            const u32 following = word(game, table + 4u * static_cast<u32>(j));
            if (following == 0u) continue;
            put(game, following + 4u, node);
            put(game, node + 8u, following);
            return {false, following};
        }
    }
    return {false, 0u};
}

u32 start_thread(Game &game, u32 functor, u32 routine, u32 player) {
    put(game, functor, routine);
    put(game, functor + 4u, player);
    const u32 priority = get_ranged_priority(game, 6u, 0u);
    const u32 value = func_08B2E134(game, priority);
    return dispatch_to_free_worker(game, functor, value);
}

void release(Game &game, u32 block) {
    const u32 strong = word(game, block + 4u);
    put(game, block + 4u, strong - 1u);
    if (strong != 1u) return;
    call_pointer(game, word(game, word(game, block) + 8u), {block});
    const u32 weak = word(game, block + 8u);
    put(game, block + 8u, weak - 1u);
    if (weak != 1u) return;
    call_pointer(game, word(game, word(game, block) + 0xCu), {block});
}

void add_reference(Game &game, u32 block) {
    put(game, block + 4u, word(game, block + 4u) + 1u);
}

} // namespace

GT_FUNCTION(0x08AC8110u, run_atrac_stream_loop, Word, (Game &game, Ptr<Object_08AC7E5C> self)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08AC7384_1, local_0, 0u);
    GT_LOCAL(Object_08AC7384_2, local_4, 4u);
    GT_LOCAL(Object_08AC7384_3, local_8, 8u);
    GT_LOCAL(u32[2], local_C, 0xCu);
    GT_LOCAL(u32[2], local_14, 0x14u);
    const u32 source = self + 0x34u;
    const u32 buffer = self + 0x640u;
    const Ptr<Object_08ACD404_1> mutex = address_of(self->lock);
    const u32 file = self + 0x438u;
    const Ptr<Object_08AC6FE0> decoder = address_of(self->decoder);
    for (;;) {
        const u32 opened = func_08B0C99C(game, file, source, 0u, 0u);
        if (static_cast<s32>(opened) < 0) break;
        local_14[0] = buffer;
        local_14[1] = 0x20000u;  // the read size; the asm sets it in the delay slot of the test of `opened`
        u32 position = forward_value_with_flag(game, file, address_of(local_14[0]));
        if (static_cast<s32>(position) < 0) self->is_running = 0u;
        u32 blocks = 0u;
        if (self->is_running != 0u) {
            if (set_atrac_data(game, decoder, buffer, 0x20000u) != 0u) {
                blocks = decoder->f30;
                const u32 a = decoder->f3C;
                const u32 b = decoder->f40;
                const u32 c = decoder->f44;
                self->a = a;
                self->b = b;
                self->c = c;
                self->f5A8 = 0u;
                self->f5B8 = 0u;
            } else {
                self->is_running = 0u;
            }
        }
        if (static_cast<s32>(self->position) < 0 && self->is_running != 0u) {
            RecursiveLock_acquire(game, mutex);
            self->block_bytes = blocks << 11;
            const u32 handle = allocate_channel_slot(game, 0xFFFFFFFFu, blocks, self + 0x26680u, blocks << 11);
            self->position = handle;
            self->f568 = 1u;
            const u32 thread = start_thread(game, frame.at(0x24u), 0x08AC7E54u, self);
            self->second_thread = thread;
            RecursiveLock_release(game, mutex);
        }
        u32 finished = 0u;
        if (self->is_running != 0u) {
            self->f567 = 1u;
            const u32 thread = start_thread(game, frame.at(0x1Cu), 0x08AC7D2Cu, self);
            self->first_thread = thread;
        }
        while (self->is_running != 0u && finished == 0u) {
            finished = is_decode_finished(game, decoder);
            if (is_remaining_frame_count_low(game, decoder) == 0u) {
                sleep_microseconds(game, 0x4E20u);
                continue;
            }
            if (get_stream_data_info(game, decoder, &local_0, &local_4, &local_8) == 0u) {
                self->is_running = 0u;
                break;
            }
            u32 length = local_4.f0;
            if (length == 0u) continue;
            const u32 offset = local_8.f0;
            if (position != offset) {
                const u64 seek = seek_file(game, file, 0u, offset, 0u);
                if (static_cast<s32>(static_cast<u32>(seek >> 32)) < 0) self->is_running = 0u;
                if (self->is_running == 0u) break;
                length = local_4.f0;
                position = offset;
            }
            local_C[0] = local_0.f0;
            local_C[1] = length;
            const u32 read = forward_value_with_flag(game, file, address_of(local_C[0]));
            position += read;
            if (read != local_4.f0) self->is_running = 0u;
            if (self->is_running == 0u) break;
            if (add_stream_data(game, decoder, read) == 0u) self->is_running = 0u;
            if (self->is_running == 0u) break;
        }
        const u32 reader = self->first_thread;
        self->f567 = 0u;
        if (reader != 0u) {
            wait_for_matching_entry_signal(game, reader);
            self->first_thread = 0u;
        }
        release_atrac_id(game, decoder);
        close_and_release_file(game, file);
        RecursiveLock_acquire(game, mutex);
        u32 again = 0u;
        if (self->is_running != 0u) again = self->loop_flag;
        RecursiveLock_release(game, mutex);
        if (again == 0u) break;
    }
    wait_while_busy_3(game, self);
    RecursiveLock_acquire(game, mutex);
    const u32 player_thread = self->second_thread;
    self->f568 = 0u;
    self->second_thread = 0u;
    RecursiveLock_release(game, mutex);
    if (player_thread != 0u) (void)wait_for_matching_entry_signal(game, player_thread);
    stop_and_free_channel(game, self->position, 1u);
    self->f569 = 1u;
    return 1u;
}

GT_FUNCTION(0x08B3EE94u, insert_item, Void, (Game &game, Ptr<Object_08B3EBF4> table, Ptr<u16> item)) {
    GT_FRAME(0x10u);
    const u32 pool = table->pool;
    const u32 key = *item;
    const Ptr<Object_08B3EE94_node> node = new_node(game, pool, item);
    (void)(insert_node(game, table, 4u, key, node).v0);
}

GT_FUNCTION(0x08BE476Cu, make_shared_pool_object, Void, (Game &game, Ptr<Object_08BE476C> out, Ptr<Object_08BE476C_1> pair_value, u32 size, u32 alignment)) {
    constexpr u32 kBlockVtable = methods_08CC2F90;
    constexpr u32 kObjectHolderVtable = methods_08CC6928;
    GT_FRAME(0x30u);
    Ptr<Object_08BE476C_owner> owner = pair_value->owner;
    if (owner == 0u) {
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), 0u);
    } else {
        const Ptr<Object_08ACD404_1> owner_mutex = address_of(owner->mutex);
        RecursiveLock_acquire(game, owner_mutex);
        const u32 memory = allocate_aligned_block_3(game, address_of(owner->allocator), size, alignment);
        RecursiveLock_release(game, owner_mutex);
        const Ptr<Object_08BE476C_counted> counted = pair_value->counted;
        const Ptr<Object_08BE476C_owner> pool_owner = pair_value->owner;
        if (counted != 0u) add_reference(game, counted);
        put(game, frame.at(8u), memory);
        if (counted != 0u) {
            add_reference(game, counted);
            add_reference(game, counted);
        }
        const Ptr<Object_08BE476C_block> block = static_cast<u32>(operator_new(game, 0x18u));
        block->f4 = 1u;
        block->f0 = kBlockVtable;
        block->f8 = 1u;
        block->memory = memory;
        block->f10 = pool_owner;
        block->counted = counted;
        if (counted != 0u) add_reference(game, counted);
        put(game, frame.at(0xCu), block);
        if (counted != 0u) release(game, counted);
        if (word(game, frame.at(0xCu)) == 0u) {
            const Ptr<Object_08ACD404_1> mutex = address_of(pool_owner->mutex);
            const Ptr<Object_08B2C2E0> pool = address_of(pool_owner->allocator);
            RecursiveLock_acquire(game, mutex);
            free_block_3(game, pool, memory);
            if (get_largest_free_block_size(game, pool) == pool_owner->f68) {
                move_pending_nodes_to_list(game, mutex);
            }
            RecursiveLock_release(game, mutex);
        }
        if (counted != 0u) release(game, counted);
        ignore_variadic_arguments(game, frame.at(0xCu), memory, memory);
        if (counted != 0u) release(game, counted);
    }
    copy_and_add_ref(game, frame.at(0u), frame.at(8u));
    const Ptr<Object_08BE45C4> object = static_cast<u32>(operator_new(game, 0xA0u));
    construct_shared_pool_owner(game, object, frame.at(0u), size);
    out->f0 = object;
    const Ptr<Object_08BE476C_holder> holder = static_cast<u32>(operator_new(game, 0x10u));
    holder->f4 = 1u;
    holder->method_table = kObjectHolderVtable;
    holder->f8 = 1u;
    holder->fC = object;
    out->holder = holder;
    if (holder == 0u && object != 0u) {
        clear_node_list(game, object + 0x98u);
        func_08B28BE0(game);
        Class_08CDA710_destroy(game, address_of(object->member));
        const Ptr<Object_08BE476C_counted> counted = object->counted;
        if (counted != 0u) release(game, counted);
        operator_delete(game, object);
    }
    ignore_variadic_arguments(game, out + 4u, object, object);
    const Ptr<Object_08BE476C_counted> first = word(game, frame.at(4u));
    if (first != 0u) release(game, first);
    const Ptr<Object_08BE476C_counted> second = word(game, frame.at(0xCu));
    if (second != 0u) release(game, second);
}

} // namespace gt::game
