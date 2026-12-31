// Functions from 088FC000 on, in address order.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088FC080u, is_record_accepted, Word, (Game &game, Ptr<Object_088FC080> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088FC080_object> object = call_pointer(game, self->method_table->f34, {self}).v0;
    u32 result = 0u;
    if (object != 0u && object->f4->f2C == 0u)
        result = func_08906398(game, address_of(object->f34)) != 0u ? 1u : 0u;
    return result;
}

GT_FUNCTION(0x088FC0D4u, apply_pending_keyframes, Void, (Game &game, Ptr<Object_088FC0D4> self)) {
    u32 answer_2 = 0u;
    u32 r;
    {
        GT_FRAME(0x10u);
        r = call_pointer(game, self->f0->f34, {self}).v0;
        if (r == 0u) return;
        const u32 answer = Ptr<Object_088FC0D4_r>(r)->f4->f2C;
        if (answer != 0u) return;
        answer_2 = func_08906398(game, address_of(Ptr<Object_088FC0D4_r>(r)->f34));
    }
    if (answer_2 != 0u) apply_keyframes_if_ready(game, address_of(Ptr<Object_088FC0D4_r>(r)->f34));
}

// apply_value_to_accepted_record(this, x): as apply_pending_keyframes, ending in func_0890638C(r + 0x34, x).
GT_FUNCTION(0x088FC13Cu, apply_value_to_accepted_record, Void, (Game &game, Ptr<Object_088FBB70> self, float x)) {
    u32 answer_2 = 0u;
    u32 r;
    {
        GT_FRAME(0x20u);
        r = call_pointer(game, self->f0->f34, {self}).v0;
        if (r == 0u) return;
        const u32 answer = Ptr<Object_088FC13C_r>(r)->f4->f2C;
        if (answer != 0u) return;
        answer_2 = func_08906398(game, address_of(Ptr<Object_088FC13C_r>(r)->f34));
    }
    if (answer_2 != 0u) func_0890638C(game, address_of(Ptr<Object_088FC13C_r>(r)->f34), x);
}

// get_accepted_record_member(this) -> record + 0x6C of the virtual +0x30's record when its owner's +0x2C is clear and
// func_08906398(record + 0x34) holds, else 0.
GT_FUNCTION(0x088FC1B4u, get_accepted_record_member, Word, (Game &game, Ptr<Object_088FC1B4> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088FC1B4_record> record = call_pointer(game, self->method_table->f30, {self}).v0;
    u32 result = 0u;
    if (record != 0u && record->f4->f2C == 0u &&
        func_08906398(game, address_of(record->f34)) != 0u)
        result = record + 0x6Cu;
    return result;
}

// Copies a counted reference and adds one to its count.
GT_FUNCTION(0x088FC5FCu, Class_08CC4200_get_shared_reference, Word, (Game &game, Ptr<Object_088FBC1C> out, Ptr<Object_088FC5FC_1> source)) {
    out->method_table = source->method_table;
    const Ptr<Object_088FC5FC_control> control = source->f14;
    out->control = control;
    if (control != 0u) control->reference_count += 1u;
    return out;
}

// Copies the counted reference at +0x2C and adds one to its count.
GT_FUNCTION(0x088FC6C4u, Class_08CC4280_get_linked_shared_reference, Word, (Game &game, Ptr<Object_088FBC04> out, Ptr<Object_088FC6C4_1> object)) {
    const Ptr<Object_088FC6C4_source> source = object->source;
    out->f0 = source->f0;
    const Ptr<Object_088FC6C4_control> control = source->control;
    out->control = control;
    if (control != 0u) control->reference_count += 1u;
    return out;
}

// Constructs the holder `self` (vtable 0x08CC4310) from source, other and flag: allocates its object,
// copies and retains the source's shared members, initializes subobjects, formats a name and registers it.
GT_FUNCTION(0x088FC794u, construct_holder_with_masked_flag, Void, (Game &game, Ptr<Object_088FC794> self, Ptr<Object_088D8B20_1> source, u32 other, u32 flag)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08BC0808_5, local_0, 0u);
    GT_LOCAL(u32[2], local_8, 8u);
    GT_LOCAL(u8, local_10, 0x10u);
    const u32 masked_flag = flag & 0xFFu;
    self->method_table = methods_08CC4310;
    const Ptr<Object_088FC794_object> object = static_cast<u32>(operator_new(game, 0x3Cu));
    (void)RecursiveLock_reset(game, address_of(object->lock));
    object->lock.node.f0 = 0u;
    put8(game, object + 0x30u, 0u);
    object->lock.node.f8.count = 0u;
    object->lock.node.f8.interrupt_state = 0u;
    self->owner.user = pointer_cast<Object_0890A188_user>(object);
    self->f8 = source->f0;
    const Ptr<Object_088D8B20_previous> first = source->first_previous.previous;
    self->first_block = first;
    if (first != 0u) count_up(game, first + 4u);
    self->middle_block = source->middle;
    const Ptr<Object_088D8B20_previous> second = source->second_previous.previous;
    self->second_block = second;
    if (second != 0u) count_up(game, second + 4u);
    const Ptr<Object_0889C2C0_5> member = address_of(self->owner);
    self->flags = masked_flag;
    self->f18 = 0u;
    self->f1C = 0u;
    self->f20 = 0u;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    (void)func_08906A44(game, self + 0x34u, source, other, member);
    self->f3C = methods_08CC5470;
    (void)func_08900A38(game, address_of(self->f6C));
    (void)create_object_pair(game, address_of(self->f528));
    const GuestResult pair = call_virtual(game, other, 0x38u, {other});
    self->pair_v0 = pair.v0;
    self->pair_v1 = pair.v1;
    self->f538 = 0u;
    self->f53C = 0u;
    const Ptr<Object_08961310> list = address_of(self->ring_list);
    list->prev = list;
    self->ring_list.next = list;
    (void)make_shared_named_object(game, address_of(local_8[0]), self, self->pair_v0, self->pair_v1, pointer_cast<u32>(member));
    (void)step_course_data_events(game, local_8[0]);
    release_block(game, local_8[1]);
    const u32 text = get_database_string_for_key(game, self->pair_v0, self->pair_v1);
    (void)gt_libc_snprintf(game, address_of(local_10), 0x40u, text_08CA0F4C, text);
    local_0.f0 = 0u;
    local_0.block = 0u;
    (void)start_load_task(game, self + 0x538u, source, address_of(local_10), member, 0x10u, &local_0);
    release_block(game, local_0.block);
}

// Builds the holder object at `self` from the shared source `source`, the object `other` and a byte `flag`.
GT_FUNCTION(0x088FCA30u, construct_holder_for_task, Void, (Game &game, Ptr<Object_088FC794> self, Ptr<Object_088D8B20_1> source, u32 other, u32 flag)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08BC0808_5, local_0, 0u);
    GT_LOCAL(u32[2], local_8, 8u);
    GT_LOCAL(u8, local_10, 0x10u);
    self->method_table = methods_08CC4310;
    const u64 allocated = operator_new(game, 0x3Cu);
    const Ptr<Object_088FC794_object> object = static_cast<u32>(allocated);
    (void)RecursiveLock_reset(game, address_of(object->lock));
    object->lock.node.f0 = 0u;
    put8(game, object + 0x30u, 0u);
    object->lock.node.f8.count = 0u;
    object->lock.node.f8.interrupt_state = 0u;
    self->owner.user = pointer_cast<Object_0890A188_user>(object);
    self->f8 = source->f0;
    const Ptr<Object_088D8B20_previous> first = source->first_previous.previous;
    self->first_block = first;
    if (first != 0u) count_up(game, first + 4u);
    self->middle_block = source->middle;
    const Ptr<Object_088D8B20_previous> second = source->second_previous.previous;
    self->second_block = second;
    if (second != 0u) count_up(game, second + 4u);
    const Ptr<Object_0889C2C0_5> member = address_of(self->owner);
    self->flags = flag;
    self->f18 = 0u;
    self->f1C = 0u;
    self->f20 = 0u;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    func_08906A44(game, self + 0x34u, source, other, member);
    self->f3C = methods_08CC5470;
    func_08900A38(game, address_of(self->f6C));
    create_object_pair(game, address_of(self->f528));
    const GuestResult pair = call_virtual(game, other, 0x38u, {other});
    self->pair_v0 = pair.v0;
    self->pair_v1 = pair.v1;
    self->f538 = 0u;
    self->f53C = 0u;
    const Ptr<Object_08961310> list = address_of(self->ring_list);
    list->prev = list;
    self->ring_list.next = list;
    make_shared_named_object(game, address_of(local_8[0]), self, self->pair_v0, self->pair_v1, pointer_cast<u32>(member));
    step_course_data_events(game, local_8[0]);
    release_block(game, local_8[1]);
    const u32 text = get_database_string_for_key(game, self->pair_v0, self->pair_v1);
    gt_libc_snprintf(game, address_of(local_10), 0x40u, text_08CA0F4C, text);
    local_0.f0 = 0u;
    local_0.block = 0u;
    start_load_task(game, self + 0x538u, source, address_of(local_10), member, 0x10u, &local_0);
    release_block(game, local_0.block);
}

// Creates a task object, swaps it into the owner's shared pointer and runs (or queues) the owner's callback.
GT_FUNCTION(0x088FCCCCu, Class_08CC4280_create_task_and_run_callback, Void, (Game &game, Ptr<Object_088FBC04> owner, Ptr<Object_088D8B20_1> parameter, u32 option)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_088FC6FC_result> holder = pointer_cast<Object_088FC6FC_result>(owner->slots.source_slot);
    const Ptr<Object_08BCD6A8> task = static_cast<u32>(operator_new(game, 0x548u));
    construct_holder_for_task(game, pointer_cast<Object_088FC794>(task), parameter, option, 1u);
    task->method_table = pointer_cast<Object_08BBD51C_table>(methods_08CC4300);
    local_0 = task;
    const Ptr<Object_08BBD51C> control = static_cast<u32>(operator_new(game, 0x10u));
    control->method_table = methods_08CC4370;
    control->f4 = 1u;
    control->child = task;
    control->f8 = 1u;
    local_4 = control;
    ignore_variadic_arguments(game, address_of(local_4), task, task, 1u);

    const Ptr<Object_088FBC04_result> previous_object = holder->previous_object;
    const Ptr<Object_088FBC04_result> new_object = local_0;
    local_0 = previous_object;
    holder->previous_object = new_object;
    const Ptr<Object_088FC6FC_block> new_control = local_4;
    local_4 = holder->block;
    holder->block = new_control;

    // The original's ll/sc loops: atomic add, returning the old value.
    const auto add = [&game](Ptr<Object_088FCCCC_address_add> address, s32 delta) {
        const u32 old = address->f0;
        address->f0 = old + static_cast<u32>(delta);
        return old;
    };
    const auto release = [&](Ptr<Object_088FC6FC_block> block) {
        if (add(address_of(block->reference_count), -1) == 1u) {
            call_pointer(game, block->f0->f8, {block});
            if (add(address_of(block->weak_count), -1) == 1u) call_pointer(game, block->f0->destroy, {block});
        }
    };

    const Ptr<Object_088FC6FC_block> previous_control = local_4;
    if (previous_control != 0u) release(previous_control);

    const Ptr<Object_088FBC04_result> current = owner->slots.source_slot->f0;
    const u32 constant_second = g_08C8A4DC;
    const u32 constant_first = method_08C8A4D8[0u];
    put(game, frame.at(0xCu), constant_second);
    const Ptr<Object_088FCCCC_slot> slot = address_of(current->slot);
    put(game, frame.at(8u), constant_first);
    const u64 both = func_08BBC08C(game, frame.at(8u));
    put(game, frame.at(0x10u), static_cast<u32>(both));
    put(game, frame.at(0x14u), static_cast<u32>(both >> 32));
    put(game, frame.at(0x20u), static_cast<u32>(both));
    put(game, frame.at(0x24u), static_cast<u32>(both >> 32));

    const Ptr<Object_088FC6FC_result> pair_value = pointer_cast<Object_088FC6FC_result>(owner->slots.source_slot);
    const Ptr<Object_088FC6FC_block> shared_control = pair_value->block;
    const Ptr<Object_088FBC04_result> shared_object = pair_value->previous_object;
    if (shared_control != 0u) add(address_of(shared_control->reference_count), 1);
    const Ptr<Object_088FCCCC_queue> queue = slot->f0;
    const u32 adjustment = word(game, frame.at(0x14u));
    const u32 function = word(game, frame.at(0x10u));
    if (shared_control != 0u) add(address_of(shared_control->reference_count), 1);
    RecursiveLock_acquire(game, address_of(queue->lock));

    if (queue->lock.node.f0 == 0u) {
        const Ptr<Object_088FCCCC_self> self = shared_object + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
        const u32 target = (adjustment & 1u) == 0u ? function : word(game, self->method_table + function);
        call_pointer(game, target, {self});
    } else {
        const Ptr<Object_088FCCCC_callback_slot> callback_slot = queue + 0x34u;
        if (shared_control != 0u) add(address_of(shared_control->reference_count), 1);
        const Ptr<Object_08BBD210> callback = static_cast<u32>(operator_new(game, 0x14u));
        callback->method_table = methods_08CC4388;
        callback->base_object = shared_object;
        callback->shared_control = shared_control;
        if (shared_control != 0u) add(address_of(shared_control->reference_count), 1);
        callback->adjustment = adjustment;
        callback->function = function;
        const Ptr<Object_08BBD210> stored = callback_slot->f0;
        if (stored != callback) {
            const Ptr<Object_088FCCCC_deleter> deleter = callback_slot->deleter;
            if (deleter == 0u) {
                callback_slot->f0 = callback;
            } else {
                call_pointer(game, *deleter->callback, {deleter, stored});
                callback_slot->deleter = 0u;
                callback_slot->f0 = 0u;
                callback_slot->f0 = callback;
            }
            if (g_task_callback_is_ready == 0 &&
                static_cast<u32>(cxa_guard_acquire(game, &g_task_callback_is_ready)) != 0u) {
                g_task_callback_methods = methods_08CC43A0;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_task_callback_is_ready));
            }
            callback_slot->deleter = pointer_cast<Object_088FCCCC_deleter>(&g_task_callback_methods);
        }
        if (shared_control != 0u) release(shared_control);
    }

    RecursiveLock_release(game, address_of(queue->lock));
    if (shared_control != 0u) {
        release(shared_control);
        release(shared_control);
    }
}

// Installs a new member into self when the source passes the check and other accepts it, then returns whether it succeeded.
// Arguments are self (object to update), source and other (objects checked and paired).
GT_FUNCTION(0x088FD508u, try_start_task, Word, (Game &game, Ptr<Object_088FD508> self, Ptr<Object_088D8B20_1> source, u32 other)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);

    if (has_first_or_third_word(game, source) == 0u || other == 0u) return 0u;
    const GuestResult accepted = call_virtual(game, other, 0x38u, {other});
    if (accepted.v0 == 0xFFFFFFFFu && accepted.v1 == 0xFFFFFFFFu) return 0u;

    const Ptr<Object_08BCCDE4> object = static_cast<u32>(operator_new(game, 0x548u));
    construct_holder_for_task(game, pointer_cast<Object_088FC794>(object), source, other, 0u);
    object->method_table = pointer_cast<Object_08BBD564_answer>(methods_08CC51A8);
    local_0 = object;

    const Ptr<Object_08BBD564> made = static_cast<u32>(operator_new(game, 0x10u));
    made->f4 = 1u;
    made->method_table = methods_08CC51B8;
    made->f8 = 1u;
    made->child_object = object;
    local_4 = made;
    ignore_variadic_arguments(game, address_of(local_4), object, object, 1u);

    const Ptr<Object_088FC630_counted> previous = self->previous;
    const Ptr<Object_088FBC1C_result> installed_object = local_0;
    const Ptr<Object_088FC630_counted> installed_holder = local_4;
    local_0 = self->f10;
    self->previous = installed_holder;
    self->f10 = installed_object;
    local_4 = previous;
    release_block(game, previous);

    const Ptr<Object_088FBC1C_result> current_object = previous == 0u ? installed_object : Ptr<Object_088FBC1C_result>(self->f10);
    const Ptr<Object_088FD508_owner_address> owner_address = address_of(current_object->owner_address);
    const u32 pair_second = g_08C8A4EC;
    const u32 pair_first = method_08C8A4E8[0u];
    put(game, frame.at(0xCu), pair_second);
    put(game, frame.at(8u), pair_first);
    const u64 member = func_08BBC08C(game, frame.at(8u));
    const Ptr<Object_088FC630_counted> keep = self->previous;
    put(game, frame.at(0x10u), static_cast<u32>(member));
    put(game, frame.at(0x14u), static_cast<u32>(member >> 32));
    put(game, frame.at(0x20u), static_cast<u32>(member));
    put(game, frame.at(0x24u), static_cast<u32>(member >> 32));
    const Ptr<Object_088FBC1C_result> target_object = self->f10;
    retain_block(game, keep);
    const Ptr<Object_088FD508_owner> owner = owner_address->owner;
    const u32 adjustment = word(game, frame.at(0x14u));
    const u32 member_function = word(game, frame.at(0x10u));
    retain_block(game, keep);
    RecursiveLock_acquire(game, address_of(owner->lock));

    if (owner->lock.node.f0 == 0u) {
        const Ptr<Object_088FD508_argument> argument = target_object + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
        const u32 target = (adjustment & 1u) != 0u ? word(game, argument->method_table + member_function) : member_function;
        call_pointer(game, target, {argument});
    } else {
        const Ptr<Object_088FD508_slot> slot = owner + 0x34u;
        retain_block(game, keep);
        const Ptr<Object_08BBD154> node = static_cast<u32>(operator_new(game, 0x14u));
        node->method_table = methods_08CC51D0;
        node->target_object = target_object;
        node->shared_ref = keep;
        retain_block(game, keep);
        node->adjustment = adjustment;
        node->function_offset = member_function;
        if (slot->node != node) {
            const Ptr<Object_088FD508_old_node> old_node = slot->old_node;
            if (old_node == 0u) {
                slot->node = node;
            } else {
                call_pointer(game, *old_node->callback, {old_node});
                slot->old_node = 0u;
                slot->node = 0u;
                slot->node = node;
            }
            if (static_cast<s32>(g_task_record_is_ready) == 0 &&
                static_cast<u32>(cxa_guard_acquire(game, &g_task_record_is_ready)) != 0u) {
                g_task_start_methods = methods_08CC51E8;
                cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_task_record_is_ready));
            }
            slot->old_node = pointer_cast<Object_088FD508_old_node>(&g_task_start_methods);
        }
        release_block(game, keep);
    }

    RecursiveLock_release(game, address_of(owner->lock));
    release_block(game, keep);
    release_block(game, keep);
    return 1u;
}

GT_FUNCTION(0x088FD968u, func_088FD968, Word, (Game &game)) {
    return g_current_table_index;
}

// func_088FD974(v): the global 0x08CE9EF8 = v.
GT_FUNCTION(0x088FD974u, func_088FD974, Void, (Game &game, u32 value)) {
    g_current_table_index = value;
}

// A byte of the block, less 0x80, when its magic matches.
GT_FUNCTION(0x088FD980u, get_gcif_biased_byte, Word, (Game &game, Ptr<Object_088FD980> block)) {
    const u32 magic = __builtin_bswap32(block->f0);
    u32 result = 0u;
    if (magic == 0x47636966u) result = block->biased_byte - 0x80u;
    return result;
}

// get_current_entry_byte() -> the byte at +0x10 of what get_current_table_word() returns.
GT_FUNCTION(0x088FD9D0u, get_current_entry_byte, Word, (Game &game, Ptr<Object_088FD9AC> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088FD9D0_object> object = get_current_table_word(game, self);
    return object->f10;
}

// 0x088FD9F0 (a0 = a header {count, base}, a1 = an addend): the base word at +4 is a big-endian offset, its own value plus the
// addend, and then for every index below a big-endian count the big-endian word of the table at base + index * 4 is increased by
// the addend (the engine's out-of-order record array; entries that are zero stay zero).
GT_FUNCTION(0x088FD9F0u, rebase_big_endian_offsets, Void, (Game &game, Ptr<Object_088FD9F0> self, u32 addend)) {
    self->offset = __builtin_bswap32((__builtin_bswap32(self->offset) + addend));
    u32 count_word = self->count_word;
    for (u32 index = 0u; __builtin_bswap32(count_word) > index; ++index) {
        const Ptr<u32> at = index * 4u + __builtin_bswap32(self->offset);
        const u32 entry = __builtin_bswap32(*at);
        if (entry == 0u) continue;
        *at = __builtin_bswap32((addend + entry));
        count_word = self->count_word;
    }
      // the loop test's `sltu` result on the way out
}

// get_current_entry_first_word() -> the byte-reversed word get_current_table_word() points at.
GT_FUNCTION(0x088FDA60u, get_current_entry_first_word, Word, (Game &game, Ptr<Object_088FD9AC> self)) {
    GT_FRAME(0x10u);
    const Ptr<u32> object = get_current_table_word(game, self);
    return __builtin_bswap32(*object);
}

// A byte-swapped word of the block when its magic matches.
GT_FUNCTION(0x088FDB00u, get_gcif_first_word, Word, (Game &game, Ptr<Object_088FDB00> block)) {
    const u32 magic = __builtin_bswap32(block->magic);
    u32 result = 0u;
    if (magic == 0x47636966u) result = __builtin_bswap32(block->f18);
    return result;
}

// get_gcif_first_word with other constants:
GT_FUNCTION(0x088FDB2Cu, get_gcif_second_word, Word, (Game &game, Ptr<Object_088FDB2C> block)) {
    const u32 magic = __builtin_bswap32(block->magic);
    u32 result = 0u;
    if (magic == 0x47636966u) result = __builtin_bswap32(block->f20);
    return result;
}

// Reads one value of a big-endian "Gcif" table; 0 when the magic is wrong.
GT_FUNCTION(0x088FDB58u, get_gcif_second_table_float, Float, (Game &game, Ptr<Object_088FDB58> self, u32 index)) {
    const u32 magic = __builtin_bswap32(self->magic);
    const u32 offset = index << 2;
    if (magic != 0x47636966u) return 0.0f;
    const Ptr<u32> entry = __builtin_bswap32(self->second_table) + offset;
    const Ptr<u32> where = __builtin_bswap32(*entry);
    const u32 bits = __builtin_bswap32(*where);
    return std::bit_cast<float>(bits);
}

// get_tagged_float_difference(a0, a1) -> get_second_tagged_float(a0, a1) - get_first_tagged_float(a0, a1) (floats; f20 holds the first across the call).
GT_FUNCTION(0x088FDCF4u, get_tagged_float_difference, Float, (Game &game, Ptr<Object_088FD9AC> first, u32 second)) {
    GT_FRAME(0x20u);
    const float minuend = get_second_tagged_float(game, first, second);
    const float answer_2 = get_first_tagged_float(game, first, second);
    return minuend - answer_2;
}

// 0x088FDD40 (self = object): v0 = 0x088FD9AC(self); f0 = the byte-swapped word at +0xC of v0 (v1 holds it too).
GT_FUNCTION(0x088FDD40u, get_current_entry_fourth_float, Float, (Game &game, Ptr<Object_088FD9AC> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088FDD40_result> result = get_current_table_word(game, self);
    const u32 value = __builtin_bswap32(result->fC);
    return std::bit_cast<float>(value);
}

// get_gcif_second_table_float with other constants:
GT_FUNCTION(0x088FDD90u, get_gcif_first_table_float, Float, (Game &game, Ptr<Object_088FDD90> self, u32 index)) {
    const u32 magic = __builtin_bswap32(self->f0);
    const u32 offset = index << 2;
    if (magic != 0x47636966u) return 0.0f;
    const Ptr<u32> entry = __builtin_bswap32(self->first_table) + offset;
    const Ptr<u32> where = __builtin_bswap32(*entry);
    const u32 bits = __builtin_bswap32(*where);
    return std::bit_cast<float>(bits);
}

GT_FUNCTION(0x088FDF80u, func_088FDF80, Void, (Game &game, Ptr<Object_088FDF80> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

// func_088FDF8C(this): +0x4 = +0x0 = 0.
GT_FUNCTION(0x088FDF8Cu, func_088FDF8C, Void, (Game &game, Ptr<Object_088FDF8C> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x088FDFD0u, func_088FDFD0, Void, (Game &game, u32 self)) {
    free_held_block(game, self);
}

GT_FUNCTION(0x088FDFD8u, func_088FDFD8, Void, (Game &game, u32 self)) {
    free_held_block(game, self);
}

// 0x088FDFE0: a0 is a node of a circular list whose word at +0 is the link. Nothing happens when a0 is 0 or linked to itself
// (v0 = the link then). Otherwise delta = a0 - link, the words at +4..+0x14 each get delta added, and the link becomes a0.
// v0 and v1 end as the new +0x14 and +4 words.
GT_FUNCTION(0x088FDFE0u, relocate_node_pointers, Void, (Game &game, Ptr<Object_088FDFE0> node)) {
    if (node == 0u) return;
    const Ptr<Object_088FDFE0> link = node->f0;
    if (link == node) return;
    const u32 delta = node - link;
    const u32 forward = node->forward;
    const u32 a1_value = node->a1_value;
    const u32 a0_value = node->a0_value;
    const u32 a2_value = node->f10;
    const u32 last_pointer = node->last_pointer;
    node->f0 = node;
    node->last_pointer = delta + last_pointer;
    node->forward = delta + forward;
    node->a0_value = delta + a0_value;
    node->a1_value = delta + a1_value;
    node->f10 = delta + a2_value;
}

// Calls 0x088FDF98 with (this, value); stores value at *this in its delay slot; then if value != 0, tail call 0x088FDFE0 with value,
// else return the callee's v0.
GT_FUNCTION(0x088FE03Cu, replace_held_block, Void, (Game &game, Ptr<Object_088FE03C> self, Ptr<Object_088FDFE0> value)) {
    GT_FRAME(0x10u);
    free_held_block(game, pointer_cast<Object_088FDF98>(self));
    self->held_block = value;
    if (value != 0u) { frame.close(); relocate_node_pointers(game, value); }
}

GT_FUNCTION(0x088FE2A4u, func_088FE2A4, Word, (Game &game, Ptr<Object_088FE2A4> self)) {
    return self->f8;
}

// func_088FE2AC(this) -> the byte +0xA.
GT_FUNCTION(0x088FE2ACu, func_088FE2AC, Word, (Game &game, Ptr<Object_088CEF14_4> self)) {
    return self->fA;
}

// refresh_value_and_clear_flag(this): byte +0xC = func_088FE2A4(this), byte +0x8 = 0.
GT_FUNCTION(0x088FE2B4u, refresh_value_and_clear_flag, Void, (Game &game, Ptr<Object_088FE2B4> self)) {
    GT_FRAME(0x10u);
    const u32 value = func_088FE2A4(game, pointer_cast<Object_088FE2A4>(self));
    self->fC = value;
    self->f8 = 0u;
}

// func_08835150 with other constants:
GT_FUNCTION(0x088FE2E0u, func_088FE2E0, Word, (Game &game, Ptr<Object_088FE2E0> self)) {
    return self->f9 ^ 0x1u;
}

GT_FUNCTION(0x088FE2ECu, func_088FE2EC, Void, (Game &game, Ptr<Object_088CEF14_4> self)) {
    self->f9 = 0u;
}

GT_FUNCTION(0x088FE2F4u, func_088FE2F4, Void, (Game &)) {
}

// func_088FE2FC(this) -> the word +0x34 of the object +0x0.
GT_FUNCTION(0x088FE2FCu, func_088FE2FC, Word, (Game &game, Ptr<Object_088CEF14_4> self)) {
    const Ptr<Object_08898918_1> inner = self->f0;
    return word(game, inner + 52u);
}

// 0x088FE308 (a0 = an object): 0x08B344E0(object + 0x10), byte +0xB = 0, 0x0896275C(object->+0x10), 0x08B36018 of
// object->+0x44 with (0, 0x20), then a tail call 0x08B3457C(object + 0x10).
GT_FUNCTION(0x088FE308u, reset_contents_under_lock, Void, (Game &game, Ptr<Object_088CEF14_4> self)) {
    const u32 area = self + 0x10u;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, area);
        self->shared_sources_ready = 0u;
        destroy_two_shared_pointer_members(game, self->f0 + 0x10u);
        gt_libc_memset(game, address_of(self->f0->f44), 0u, 0x20u);
    }
    gt_libc_page_heap_heap_unlock(game, area);
}

GT_FUNCTION(0x088FE364u, func_088FE364, Word, (Game &game, Ptr<Object_088FE364> self)) {
    return self->f0 + static_cast<std::uint32_t>(16);
}

GT_FUNCTION(0x088FE370u, func_088FE370, Word, (Game &game, Ptr<Object_088FE370> self, u32 value)) {
    const Ptr<Object_088FE370_result> inner = self->f0;
    inner->f30 = value;
    return self->f0;
}

GT_FUNCTION(0x088FE37Cu, func_088FE37C, Word, (Game &game, Ptr<Object_088FE37C> self)) {
    return self->f0->f30;
}

GT_FUNCTION(0x088FE388u, func_088FE388, Word, (Game &game, Ptr<Object_088CEF14_4> self)) {
    return get_point_count(game, self->f0);
}

GT_FUNCTION(0x088FE390u, func_088FE390, Word, (Game &game, Ptr<Object_088FE390> self)) {
    return get_second_table_count(game, self->second_table);
}

GT_FUNCTION(0x088FE398u, func_088FE398, Word, (Game &game, Ptr<Object_088CEF14_4> self)) {
    return self->f0->f3C;
}

GT_FUNCTION(0x088FE3A4u, get_inner_second_word, Word, (Game &game, Ptr<Object_088CEF14_4> self)) {
    const Ptr<Object_088FE3A4_owner> owner = self->f0->owner;
    const Ptr<Object_088FE3A4_inner> inner = owner == 0u ? nullptr : Ptr<Object_088FE3A4_inner>(owner->inner);
    return inner->f68;
}

// get_point_pose(this, i, float pos[3], float rot[3]) -> whether i is a valid point of the path (+0x0,
// count get_point_count): its position (get_point_address) and heading + pi (get_point_fourth_float) as a rotation.
GT_FUNCTION(0x088FE3C0u, get_point_pose, Word, (Game &game, Ptr<Object_088CEF14_4> self, u32 point_index, Ptr<Object_088D2FC8> pos, Ptr<Object_088FE3C0_3> rot)) {
    const auto i = static_cast<s32>(point_index);
    GT_FRAME(0x20u);
    const auto count = static_cast<s32>(get_point_count(game, self->f0));
    if (i < 0 || !(i < count)) return 0u;
    const u32 point = get_point_address(game, self->f0, point_index);
    for (u32 k = 0u; k < 12u; k += 4u) put(game, pos + k, word(game, point + k));
    rot->f0 = 0u;
    const float heading = get_point_fourth_float(game, self->f0, point_index);
    rot->f8 = 0u;
    rot->heading = heading + std::bit_cast<float>(0x40490FDBu);
    return 1u;
}

// Entry lookup: count = 0x088FAF74(word(a0)). For index a1 with 0 <= index < count, 0x088FAF9C(word(a0), index) gives the
// entry; its three words are copied to a2, a3 gets 0 at +0 and +8 and (fourth float of the entry + pi) at +4.
// Returns 1; otherwise nothing is written and 0 is returned.
GT_FUNCTION(0x088FE470u, get_second_table_pose, Word, (Game &game, Ptr<Object_088CEF14_4> list, s32 index, Ptr<Object_088FE470_2> out, Ptr<Object_088FE3C0_3> pad)) {
    GT_FRAME(0x20u);
    const s32 count = static_cast<s32>(get_second_table_count(game, list->f0));
    if (index >= 0 && index < count) {
        const Ptr<Object_088FE470_entry> entry = get_second_table_entry(game, list->f0, static_cast<u32>(index));
        out->f0 = entry->f0;
        out->f4 = entry->f4;
        out->f8 = entry->f8;
        pad->f0 = 0u;
        const float pi = std::bit_cast<float>(0x40490FDBu);
        const float fourth = entry->fC;
        pad->f8 = 0u;
        const float heading = fourth + pi;
        pad->heading = heading;
        return 1u;
    } else {
        return 0u;
    }
}

// func_088FE518(holder) -> the object it points to when that object's word at +0x20 is set, else 0.
GT_FUNCTION(0x088FE518u, func_088FE518, Word, (Game &game, Ptr<Object_088FE518> self)) {
    const Ptr<Object_088FE518_object> object = self->f0;
    return object->f20 != 0u ? object.address : 0u;
}

// update_race_table_result(self, index): when self->+0->+0x28 (a table, count byte-swapped at +0x18) has index < count:
// r = func_08BCF6F4(get_second_list_value_at(table, index), find_first_list_value_by_key(table, 1)) is stored at +0x64 of self->+0->+0x20->+0x48.
GT_FUNCTION(0x088FE528u, update_race_table_result, Void, (Game &game, Ptr<Object_088CEF14_4> self, u32 index)) {
    const Ptr<Object_08898918_1> base = self->f0;
    const Ptr<Object_08907694> table = base->resource_table.f0;
    if (table == 0u || !(signed_of(index) < signed_of(__builtin_bswap32(table->second_list_count)))) return;
    GT_FRAME(0x10u);
    const Ptr<Object_088FE3A4_owner> owner = base->owner;
    const Ptr<Object_088FE3A4_inner> target = owner != 0u ? Ptr<Object_088FE3A4_inner>(owner->inner) : nullptr;
    const u32 first = get_second_list_value_at(game, table, index);
    const u32 second = find_first_list_value_by_key(game, self->f0->resource_table.f0, 1u);
    target->f64 = func_08BCF6F4(game, first, second);
}

// get_element_index_by_key(self) -> 0 when self->+0->+0x20 is 0; -1 when its +0x48->+0x18 (a list) is 0; 0 when find_48_byte_element_by_key(list)
// is 0; otherwise the position of that element: (element - list->+0x30) / 16 divided exactly by 3 (the multiply by the
// inverse 0xAAAAAAAB keeps the low word), halved toward zero.
GT_FUNCTION(0x088FE620u, get_element_index_by_key, Word, (Game &game, Ptr<Object_088CEF14_4> self, u32 key)) {
    const Ptr<Object_088FE3A4_owner> owner = self->f0->owner;
    if (owner == 0u) {
        return 0u;
    }
    const Ptr<Object_08899AB0_1> list = owner->inner->f18;
    if (list == 0u) {
        return 0xFFFFFFFFu;
    }
    GT_FRAME(0x10u);
    const u32 element = find_48_byte_element_by_key(game, list, key);
    if (element == 0u) {
        return 0u;
    }
    const u32 units = static_cast<u32>(signed_of(element - list->entry_list) >> 4);
    const u32 thirds = units * 0xAAAAAAABu;
    return static_cast<u32>(signed_of(thirds + (thirds >> 31)) >> 1);
}

// get_inner_first_word / get_inner_second_word(this) -> the word +0x64 / +0x68 of the object +0x48 of the object +0x20 of the object
// +0x0 (reading from address 0x64 / 0x68 without one).
GT_FUNCTION(0x088FE6A0u, get_inner_first_word, Word, (Game &game, Ptr<Object_088CEF14_4> self)) {
    const Ptr<Object_088FE3A4_owner> owner = self->f0->owner;
    const Ptr<Object_088FE3A4_inner> inner = owner == 0u ? nullptr : Ptr<Object_088FE3A4_inner>(owner->inner);
    return inner->f64;
}

// Takes the lock at self + 0x10, clears the flag bytes (+9, +8, +0xC), then empties the five (word, shared block) pairs
// of the record at word(self), releasing each non-null block and re-reading the record after each release; then unlocks.
GT_FUNCTION(0x088FE6BCu, release_shared_slots, Void, (Game &game, Ptr<Object_088CEF14_4> self)) {
    const u32 lock = self + 0x10u;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    self->f9 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    const u32 pairs[4][2] = {{0x28u, 0x2Cu}, {0x20u, 0x24u}, {8u, 0xCu}, {0x34u, 0x38u}};
    for (const auto &entry : pairs) {
        const Ptr<Object_08898918_1> record = self->f0;
        if (word(game, record + entry[0]) == 0u) continue;
        const u32 block = word(game, record + entry[1]);
        put(game, record + entry[0], 0u);
        put(game, record + entry[1], 0u);
        if (block != 0u) release_block(game, block);
    }
    const Ptr<Object_08898918_1> record = self->f0;
    const u32 last = record->last;
    record->f3C = 0u;
    record->last = 0u;
    if (last != 0u) release_block(game, last);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, lock);
}

// 0x088FEA18: resets the record at a0+0x10 and a0+0xB, then, when the object at a0+4 is set, calls its vtable slot 0 and clears the pair.
GT_FUNCTION(0x088FEA18u, shut_down_and_free_buffer, Word, (Game &game, Ptr<Object_088CEF14_4> self)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self + 0x10u);
    self->shared_sources_ready = static_cast<u8>(0);
    release_shared_slots(game, self);
    reset_contents_under_lock(game, self);
    gt_libc_page_heap_heap_unlock(game, self + 0x10u);
    u32 result = LightMutex_delete_mutex(game, self + 0x10u);
    const Ptr<Object_088FE99C_helper> obj = self->helper;
    if (obj != 0u) {
        const Ptr<Object_088FE99C_table> vtable = obj->f0;
        const u32 fn = vtable->function_pointer;
        result = call_pointer(game, fn, {obj, self->f0}).v0;
        self->f0 = 0u;
        self->helper = 0u;
    }
    return result;
}

// 0x088FEB9C(self, source): w = self[0]; w[0x10] = source[0]; when it differs from w[0x14], that member becomes
// source[4] through the counted assignment; w[0x18] = source[8]; when it differs from w[0x1C], that member becomes
// source[0xC] the same way; self[0xB] (byte) = 1, v0 = 1.
GT_FUNCTION(0x088FEB9Cu, set_shared_sources, Void, (Game &game, Ptr<Object_088CEF14_4> self, Ptr<Object_088D8B20_1> source)) {
    const Ptr<Object_08898918_1> w = self->f0;
    const Ptr<Object_088D8B20_1> members = w + 0x10u;
    const Ptr<Object_088D8B20_previous> old_first = members->first_previous.previous;
    members->f0 = source->f0;
    const Ptr<Object_088D8B20_previous> first = source->first_previous.previous;
    if (first != old_first) {
        Ptr<Object_088FEB9C_slot> slot = address_of(members->first_previous);
        if (first != 0u) first->strong_reference_count += 1u;
        const Ptr<Object_088D8B20_previous> old = slot->previous;
        if (old != 0u) {
            const u32 strong = old->strong_reference_count;
            old->strong_reference_count = strong - 1u;
            if (strong == 1u) {
                call_pointer(game, old->table->f8, {old});
                const u32 weak = old->weak_reference_count;
                old->weak_reference_count = weak - 1u;
                if (weak == 1u) (void)call_pointer(game, old->table->destroy, {old});
            }
        }
        slot->previous = first;
    }
    const Ptr<Object_088D8B20_previous> old_second = members->second_previous.previous;
    members->middle = source->middle;
    const Ptr<Object_088D8B20_previous> second = source->second_previous.previous;
    if (second != old_second) {
        Ptr<Object_088FEB9C_slot> slot = address_of(members->second_previous);
        if (second != 0u) second->strong_reference_count += 1u;
        const Ptr<Object_088D8B20_previous> old = slot->previous;
        if (old != 0u) {
            const u32 strong = old->strong_reference_count;
            old->strong_reference_count = strong - 1u;
            if (strong == 1u) {
                call_pointer(game, old->table->f8, {old});
                const u32 weak = old->weak_reference_count;
                old->weak_reference_count = weak - 1u;
                if (weak == 1u) (void)call_pointer(game, old->table->destroy, {old});
            }
        }
        slot->previous = second;
    }
    self->shared_sources_ready = 1u;
}

// Assigns a counted pointer {pointer, control} from `source` to `dest`, releasing dest's old control block. A temporary reference
// to source's control is held meanwhile; its last release ends in a jump to slot 0xC. Returns what that leaves in v0.
GT_FUNCTION(0x088FEFC0u, assign_counted_pointer_virtual, Word, (Game &game, Ptr<Object_088FEFC0> source, Ptr<Object_088FEFC0_1> dest)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088FEFC0_result> control = source->f4;
    const u32 pointer = source->f0;
    retain_block(game, control);
    const Ptr<Object_088FEFC0_result> old_control = dest->control;
    dest->f0 = pointer;
    Ptr<Object_088FEFC0_result> result = old_control;
    if (control != old_control) {
        retain_block(game, control);
        const Ptr<Object_088FEFC0_result> held = dest->control;
        if (held != 0u) {
            result = 1u;
            if (count_down(game, held + 4u)) {
                call_virtual(game, held, 8u, {held});
                if (count_down(game, held + 8u)) result = call_virtual(game, held, 0xCu, {held}).v0;
            }
        }
        dest->control = control;
    }
    if (control == 0u) return result;
    if (!count_down(game, control + 4u)) return 1u;
    call_virtual(game, control, 8u, {control});
    if (!count_down(game, control + 8u)) return 1u;
    const Ptr<Object_088FEFC0_table> table = control->table;
    const u32 destroy = table->fC;
    frame.close();
    low_word_before(game, table);
    return call_address(game, destroy, {control}).v0;
}

} // namespace gt::game
