// Functions that share the helpers of this file.
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_result(Game &game, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, to + offset, word(game, from + offset));
}

u32 add_word(Game &game, u32 address, u32 delta) {
    const u32 old = word(game, address);
    put(game, address, old + delta);
    return old;
}

void release(Game &game, u32 count) {
    if (count == 0u) return;
    if (add_word(game, count + 4u, ~0u) != 1u) return;
    call_pointer(game, word(game, word(game, count) + 8u), {count});
    if (add_word(game, count + 8u, ~0u) != 1u) return;
    call_pointer(game, word(game, word(game, count) + 0xCu), {count});
}

void fetch_shared(Game &game, u32 self, u32 size, u32 pointer_slot) {
    constexpr u32 kNodeVtable = methods_08CC2F90;
    const u32 data = word(game, self);
    const u32 manager = func_089624EC(game, data + 0x10u);
    const u32 pool = word(game, manager);
    if (pool == 0u) {
        put(game, pointer_slot, 0u);
        put(game, pointer_slot + 4u, 0u);
        return;
    }
    const u32 lock = pool + 0x6Cu;
    RecursiveLock_acquire(game, lock);
    const u32 block = allocate_aligned_block_3(game, pool + 8u, size, 0x80u);
    RecursiveLock_release(game, lock);

    const u32 owner = word(game, manager + 4u);
    const u32 allocator = word(game, manager);
    if (owner != 0u) (void)add_word(game, owner + 4u, 1u);
    put(game, pointer_slot, block);
    if (owner != 0u) {
        (void)add_word(game, owner + 4u, 1u);
        (void)add_word(game, owner + 4u, 1u);
    }
    const u32 node = static_cast<u32>(operator_new(game, 0x18u));
    put(game, node + 4u, 1u);
    put(game, node, kNodeVtable);
    put(game, node + 8u, 1u);
    put(game, node + 0xCu, block);
    put(game, node + 0x10u, allocator);
    put(game, node + 0x14u, owner);
    if (owner != 0u) (void)add_word(game, owner + 4u, 1u);
    put(game, pointer_slot + 4u, node);
    release(game, owner);
    if (word(game, pointer_slot + 4u) == 0u) (void)free_block_under_lock(game, allocator, block);
    release(game, owner);
    ignore_variadic_arguments(game, pointer_slot + 4u, block, block);
    release(game, owner);
}

} // namespace

GT_FUNCTION(0x088FF228u, load_resources_by_name, Void, (Game &game, Ptr<Object_088CEF14_4> self, Ptr<u8> name)) {
    constexpr u32 kPathFormat1 = text_08CA1228;
    constexpr u32 kPathFormat2 = text_08CA1234;
    constexpr u32 kPathFormat3 = text_08CA1240;
    constexpr u32 kPathFormat4 = text_08CA124C;
    constexpr u32 kPathFormat5 = text_08CA1254;
    const u32 lock = self + 0x10u;
    GT_FRAME(0x300u);
    GT_LOCAL(Object_08BCF9E4_5, local_14, 0x14u);
    GT_LOCAL(Object_08BAEC80, local_20, 0x20u);
    GT_LOCAL(Object_08B10170, local_200, 0x200u);
    gt_libc_page_heap_heap_lock(game, lock);
    if (self->shared_sources_ready == 0u || self->fA != 0u) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return;
    }

    const u32 full_length = frame.at(0x0u);
    const u32 length_slot = frame.at(0x4u);
    const u32 request_slot = frame.at(0x8u);
    const u32 key = frame.at(0xCu);
    GT_LOCAL(u32[2], shared, 0x34u);        // {pointer, count}
    const u32 first_path = frame.at(0x3Cu);
    const u32 second_path = frame.at(0x7Cu);
    const u32 third_path = frame.at(0xBCu);
    GT_LOCAL(u8, name_path, 0xFCu);
    const u32 first_result = frame.at(0x140u);
    const u32 second_result = frame.at(0x180u);

    put(game, full_length, 4u);
    self->fA = 1u;
    const u32 length = gt_libc_strlen(game, name);
    put(game, length_slot, length);
    put(game, length_slot, word(game, length < 4u ? length_slot : full_length));
    gt_libc_memcpy(game, key, name, word(game, length_slot));
    put8(game, key + word(game, length_slot), 0u);
    gt_libc_sprintf(game, first_path, kPathFormat1, key);
    gt_libc_sprintf(game, second_path, kPathFormat2, key);
    gt_libc_sprintf(game, third_path, kPathFormat3, key);
    gt_libc_snprintf(game, address_of(name_path), 0x40u, kPathFormat4, name);

    if (gt_libc_strcmp(game, &name_path, address_of(self->f0->f44)) == 0u) {
        self->f8 = 1u;
        self->fA = 0u;
        self->fC = 0u;
        gt_libc_page_heap_heap_unlock(game, lock);
        return;
    }
    if (self->fC != 0u) (void)release_shared_slots(game, self);
    self->f9 = 1u;
    self->f8 = 0u;
    get_file_status(game, frame.at(0x1C0u), first_path);
    copy_result(game, second_result, frame.at(0x1C0u));

    if (word(game, second_result) == 0u) {
        const u32 size = word(game, frame.at(0x190u));
        put(game, frame.at(0x2C0u), size);
        fetch_shared(game, self, size, address_of(shared[0]));
        build_file_record_with_empty_ranges(game, &local_200, first_path, shared[0], word(game, frame.at(0x2C0u)), 1u);
        copy_result(game, first_result, address_of(local_200));
        if (word(game, first_result) == 0u) {
            {
                u32 temp = frame.at(0x2Cu);
                const Ptr<Object_088FF228_target> target = address_of(self->f0->resource_table);
                const u32 count = shared[1];
                const u32 pointer = shared[0];
                put(game, temp + 4u, count);
                put(game, temp, pointer);
                if (count != 0u) (void)add_word(game, count + 4u, 1u);
                target->f0 = word(game, temp);
                assign_shared_pointer_retain_release(game, address_of(target->f4), temp + 4u);
                release(game, word(game, temp + 4u));
            }
            relocate_and_swap_header(game, self->f0->resource_table.f0);
        } else {
            {
                Ptr<Object_08898918_1> data = self->f0;
                const u32 count = data->resource_table.f4.f0;
                data->resource_table.f0 = 0u;
                data->resource_table.f4.f0 = 0u;
                release(game, count);
            }
        }
        release_shared_reference_2(game, pointer_cast<Object_08BAEC80>(&shared[1]));
    }

    get_file_status(game, frame.at(0x240u), second_path);
    copy_result(game, first_result, frame.at(0x240u));
    const u32 second_size = word(game, frame.at(0x150u));
    if (word(game, first_result) == 0u) {
        fetch_shared(game, self, second_size, address_of(shared[0]));
        build_file_record_with_empty_ranges(game, frame.at(0x280u), second_path, shared[0], second_size, 1u);
        copy_result(game, second_result, frame.at(0x280u));
        if (word(game, second_result) == 0u) {
            {
                u32 temp = frame.at(0x24u);
                const Ptr<Object_088FF228_target_v2> target = address_of(self->f0->second_resource_table);
                const u32 count = shared[1];
                const u32 pointer = shared[0];
                put(game, temp + 4u, count);
                put(game, temp, pointer);
                if (count != 0u) (void)add_word(game, count + 4u, 1u);
                target->f0 = word(game, temp);
                assign_shared_pointer_retain_release(game, address_of(target->f4), temp + 4u);
                release(game, word(game, temp + 4u));
            }
            rebase_big_endian_object_2(game, self->f0->second_resource_table.f0);
        } else {
            {
                Ptr<Object_08898918_1> data = self->f0;
                const u32 count = data->second_resource_table.f4.f0;
                data->second_resource_table.f0 = 0u;
                data->second_resource_table.f4.f0 = 0u;
                release(game, count);
            }
        }
        release(game, shared[1]);
    }

    const Ptr<Object_088FF228_request> request = static_cast<u32>(operator_new(game, 0x3Cu));
    RecursiveLock_reset(game, address_of(request->lock));
    request->lock.node.f0 = 0u;
    put8(game, request + 0x30u, 0u);
    request->lock.node.f8.count = 0u;
    request->lock.node.f8.interrupt_state = 0u;
    put(game, request_slot, request);
    create_shared_object_2(game, frame.at(0x1Cu), self->f0, address_of(name_path), third_path, request_slot);
    advance_state_machine(game, word(game, frame.at(0x1Cu)));
    release_shared_reference_2(game, &local_20);
    gt_libc_snprintf(game, second_result, 0x40u, kPathFormat5, key);
    local_14.f0 = 0u;
    local_14.block = 0u;
    const Ptr<Object_08898918_1> data = self->f0;
    create_load_task_holding_block(game, data + 0x3Cu, data + 0x10u, second_result, request_slot, 0x10u, &local_14);
    release(game, local_14.block);

    const Ptr<Object_088FF228_submitted> submitted = word(game, request_slot);
    RecursiveLock_acquire(game, address_of(submitted->lock));
    if (submitted->lock.node.f0 != 0u && u8_at(game, submitted + 0x30u) == 0u) {
        put8(game, submitted + 0x30u, 1u);
        wait_releasing_lock(game, address_of(submitted->lock));
        put8(game, submitted + 0x30u, 0u);
    }
    RecursiveLock_release(game, address_of(submitted->lock));
    if (self->f0->f3C != 0u) (void)relocate_entry_table(game, self->f0->f3C);

    if (self->f0->owner == 0u || self->f9 == 0u) {
        self->f9 = 1u;
    } else {
        libc_strncpy(game, address_of(self->f0->f44), &name_path, 0x20u);
        const Ptr<Object_08898918_1> block = self->f0;
        if (block->resource_table.f0 != 0u) {
            const Ptr<Object_088FE3A4_owner> model = block->owner;
            const Ptr<Object_088FE3A4_inner> parts = model != 0u ? Ptr<Object_088FE3A4_inner>(model->inner) : nullptr;
            const u32 first_part = find_first_list_value_by_key(game, block->resource_table.f0, 1u);
            const Ptr<Object_088FE3A4_owner> first_model = self->f0->owner;
            const Ptr<Object_088FE3A4_inner> first_source = first_model != 0u ? Ptr<Object_088FE3A4_inner>(first_model->inner) : nullptr;
            const u32 first = func_08BCF6F4(game, first_part, first_source->f64);
            parts->f64 = first;
            const Ptr<Object_08898918_1> again = self->f0;
            const Ptr<Object_088FE3A4_owner> second_model = again->owner;
            const Ptr<Object_088FE3A4_inner> second_parts = second_model != 0u ? Ptr<Object_088FE3A4_inner>(second_model->inner) : nullptr;
            const u32 second_part = find_first_list_value_by_key(game, again->resource_table.f0, 4u);
            const Ptr<Object_088FE3A4_owner> third_model = self->f0->owner;
            const Ptr<Object_088FE3A4_inner> second_source = third_model != 0u ? Ptr<Object_088FE3A4_inner>(third_model->inner) : nullptr;
            const u32 second = func_08BCF6F4(game, second_part, second_source->f68);
            second_parts->f68 = second;
        }
        self->f8 = 1u;
    }

    const Ptr<Object_088FF228_pending> pending = word(game, request_slot);
    RecursiveLock_acquire(game, address_of(pending->lock));
    if (pending->lock.node.f0 == 0u) {
        RecursiveLock_release(game, address_of(pending->lock));
        const Ptr<Object_088FF228_callback_pair> callback_pair = pending + 0x34u;
        const Ptr<Object_088FF228_callback> callback = callback_pair->callback;
        if (callback != 0u) {
            call_pointer(game, *callback->f0, {callback, pending->lock.node.f8.count});
            callback_pair->callback = 0u;
            pending->lock.node.f8.count = 0u;
        }
        func_08B28BE0(game);
        operator_delete(game, pending);
    } else {
        Ptr<Object_088FF228_object> object = 0u;
        Ptr<Object_088FF228_owner> owner = 0u;
        pending->lock.node.f0 -= 1u;
        if (pending->lock.node.f0 == 0u) {
            const Ptr<Object_088FF228_object> queued = pending->lock.node.f8.count;
            if (queued != 0u) {
                owner = pending->lock.node.f8.interrupt_state;
                object = queued;
                pending->lock.node.f8.count = 0u;
                pending->lock.node.f8.interrupt_state = 0u;
            }
            if (u8_at(game, pending + 0x30u) != 0u) (void)pulse_first_waiter(game, address_of(pending->lock));
        }
        RecursiveLock_release(game, address_of(pending->lock));
        if (object != 0u) (void)call_pointer(game, object->method_table->f8, {object});
        if (owner != 0u) (void)call_pointer(game, *owner->function_pointer, {owner, object});
    }
    self->fA = 0u;
    self->fC = 0u;
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
