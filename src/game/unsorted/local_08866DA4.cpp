// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Passes `amount` on to apply_amount_to_race_record, or 0 when the owner's byte +0x5B6 is set or func_08866960 holds.
GT_FUNCTION(0x08866DA4u, Class_08CBF5E8_forward_amount_unless_blocked, Word, (Game &game, Ptr<Object_0885DD70> self, float amount)) {
    float value = amount;
    if (self->f5AC->first_busy_flag != 0u) {
        value = 0.0f;
    } else {
        GT_FRAME(0x20u);
        if (func_08866960(game) != 0u) value = 0.0f;
    }
    return apply_amount_to_race_record(game, self, value);
}

// Sets the byte +0x30 of the object at +4.
GT_FUNCTION(0x0886AF54u, func_0886AF54, Word, (Game &game, Ptr<Object_0886AF54> self)) {
    self->f4->f30 = 1u;
    return 1u;
}

// Sets the object's (+0) field +0x10 to `value`.
GT_FUNCTION(0x08889BB4u, func_08889BB4, Word, (Game &game, Ptr<Object_08889BB4> self, u32 value)) {
    const Ptr<Object_08BBB988> object = pointer_cast<Object_08BBB988>(self->f0);
    put(game, object + 16u, value);
    return object;
}

// Address of the record (0x26D0 bytes) selected by the object's signed byte 1, plus 0xFD8.
GT_FUNCTION(0x08893788u, get_voice_table_record, Word, (Game &game, Ptr<Object_08889BB4> holder)) {
    const Ptr<Object_088932A0> object = pointer_cast<Object_088932A0>(holder->f0);
    const u32 index = static_cast<u32>(object->first_index);
    return object + index * 0x26D0u + 0xFD8u;
}

// Address of record `index` (1000 bytes) in the row (0x14C) selected by the object's signed byte 1, plus 0x38.
GT_FUNCTION(0x088937A8u, get_race_session_record, Word, (Game &game, Ptr<Object_08889BB4> holder, u32 index)) {
    const Ptr<Object_088932A0> object = pointer_cast<Object_088932A0>(holder->f0);
    const u32 row = static_cast<u32>(object->first_index);
    return index * 1000u + row * 0x14Cu + object + 0x38u;
}

// Reallocates the object's (+0) buffer to `count` cleared entries of 32 bytes.
GT_FUNCTION(0x08893BACu, reallocate_cleared_entries, Word, (Game &game, Ptr<Object_08893BAC> self, u32 count)) {
    GT_FRAME(0x10u);
    const Ptr<u8> old = self->f0->buffer;
    if (old != 0u) {
        gt_libc_free(game, old);
        self->f0->buffer = 0u;
    }
    self->f0->f0 = count;
    if (count != 0u) {
        const Ptr<Object_08893BAC_result> object = self->f0;
        object->buffer = allocate_aligned_with_retry(game, 16u, count << 5);
        gt_libc_memset(game, self->f0->buffer, 0u, count << 5);
    }
    const Ptr<Object_08893BAC_result> object = self->f0;
    object->f4 = 0u;
    return object;
}

// Clears the 36 bytes of the object at +0.
GT_FUNCTION(0x0889406Cu, clear_block, Word, (Game &game, Ptr<Object_0889406C> self)) {
    const Ptr<Object_0889406C_result> object = self->f0;
    object->f20 = 0u;
    for (u32 offset = 0u; offset < 32u; offset += 4u) put(game, object + offset, 0u);
    return object;
}

// Stores `value` in the first word of the object at +0.
GT_FUNCTION(0x088940F4u, func_088940F4, Word, (Game &game, Ptr<Object_088940E4> self, u32 value)) {
    const Ptr<Object_088940E4_result> object = self->f0;
    object->f0 = value;
    return object;
}

// Re-bases a moved block: its self pointer +4 and the inner pointers +0x10 / +0x14 move by the same delta.
GT_FUNCTION(0x0889D610u, relocate_block, Word, (Game &game, Ptr<Object_0889D610> block)) {
    const u32 delta = block - block->base;
    const u32 first = block->f10;
    block->base = block;
    GT_FRAME(0x10u);
    if (first != 0u) {
        block->f10 = first + delta;
        relocate_moved_object_pointers(game, first + delta, delta, 0u);
    }
    const u32 second = block->f14;
    if (second != 0u) block->f14 = second + delta;
    return second;
}

// Ends the owner's info when its byte +0x4CC is set, then destroys the object at +4 and clears both words.
GT_FUNCTION(0x088A7548u, release_info_and_object, Word, (Game &game, Ptr<Object_0881AFA0_1> self)) {
    const Ptr<Object_088A5450> owner = self->car_parameter[0u].f0;
    GT_FRAME(0x10u);
    u32 left = owner->f4CC;
    if (left != 0u) {
        owner->f4CC = 0u;
        left = CarParameter_end_info(game, self);
    }
    const Ptr<Object_08BAE120> object = self->info_object;
    if (object == 0u) return left;
    const u32 result = call_pointer(game, *object->method_table, {object, self->car_parameter[0u].f0}).v0;
    self->car_parameter[0u].f0 = 0u;
    self->info_object = 0u;
    return result;
}

// `index`, or the wrapped index before it, skipping records whose signed byte +2 is -127 or below.
GT_FUNCTION(0x088C52A0u, skip_marked_records_backward, Word, (Game &game, Ptr<u32> self, u32 index)) {
    GT_FRAME(0x10u);
    if (!(Ptr<Object_088C52A0_given_v2>(func_088C50C4(game, pointer_cast<Object_088C50C4>(self), index))->f2 < -126)) return index;
    u32 found = index - 1u;
    if (signed_of(found) < 0) found += *self;
    if (Ptr<Object_088C52A0_given>(func_088C50C4(game, pointer_cast<Object_088C50C4>(self), found))->f2 != -127) return found;
    --found;
    if (signed_of(found) < 0) found += *self;
    return found;
}

// func_088E43A8 on the object at +0x640 with the byte +0x5B5, or without it divide_unsigned_int64 of the word +0x98 * 50.
GT_FUNCTION(0x088D9C70u, get_time_milliseconds, DoubleWord, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DE24C_2> object = self->race_session.channel.node.f4;
    if (object != 0u) return func_088E43A8(game, object, self->ready_flag);
    const u64 product = static_cast<u64>(self->elapsed_ticks) * 50u;
    GT_FRAME(0x10u);
    return divide_unsigned_int64(game, static_cast<u32>(product), static_cast<u32>(product >> 32), 3u, 0u);
}

// Clears +4 and +8, then adds each 268-byte record of the array +0xC (count +0x10) to the list at +8.
GT_FUNCTION(0x088F5BD8u, reset_node_lists, Word, (Game &game, Ptr<Object_088F5AFC> self)) {
    const s32 count = signed_of(self->count);
    self->node_list.head = 0u;
    self->free_node_list.head = 0u;
    if (count <= 0) return static_cast<u32>(count);
    GT_FRAME(0x20u);
    s32 i = 0;
    do {
        push_node_front(game, self, address_of(self->free_node_list), self->node_array + 268u * static_cast<u32>(i));
        ++i;
    } while (i < signed_of(self->count));
    return 0u;
}

// Virtual +0x44(i, k, first, second) of both objects k of each of the four entries whose mask bit (+0x2C) is clear.
GT_FUNCTION(0x088F9190u, Class_08CC3EC8_forward_event_to_all_objects, Word, (Game &game, Ptr<u32> self, u32, u32, u32, u32 first, u32 second)) {
    GT_FRAME(0x30u);
    Ptr<u32> left = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        left = address_of(self[(i >> 5) + 11u]);
        if (((*left >> (i & 31u)) & 1u) != 0u) continue;
        for (u32 k = 0u; k < 2u; ++k) {
            const Ptr<u32> object = word(game, self + 8u * i + 4u + 4u * k);
            left = object;
            if (object != 0u) left = call_slot(game, object, 0x44u, {object, i, k, first, second}).v0;
        }
    }
    return left;
}

// Virtual +0x48(value) of both objects of each of the four entries whose mask bit (+0x2C) is clear.
GT_FUNCTION(0x088F927Cu, Class_08CC3EC8_forward_value_to_all_objects, Word, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x30u);
    Ptr<u32> left = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        left = address_of(self[(i >> 5) + 11u]);
        if (((*left >> (i & 31u)) & 1u) != 0u) continue;
        for (u32 k = 0u; k < 2u; ++k) {
            const Ptr<u32> object = word(game, self + 8u * i + 4u + 4u * k);
            left = object;
            if (object != 0u) left = call_slot(game, object, 0x48u, {object, value}).v0;
        }
    }
    return left;
}

// Sets the byte +0x158 of the object at +0.
GT_FUNCTION(0x08906378u, func_08906378, Word, (Game &game, Ptr<Object_08906378> self)) {
    self->f0->f158 = 1u;
    return 1u;
}

// update_rolling_average when +0x20 is set, then updates every item (count +8) whose record has +8 set.
GT_FUNCTION(0x0894DAD0u, update_active_entry_forces, Word, (Game &game, Ptr<World> self, u32 sample)) {
    GT_FRAME(0x10u);
    u32 left = self->remaining_count;
    if (left != 0u) left = update_rolling_average(game, self, sample);
    s32 count = signed_of(self->car_slot_count);
    if (count <= 0) return left;
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08BDFFB0> record = static_cast<u32>(func_0894CF40(game, self, static_cast<u32>(i)));
        if (record->present == 0u) continue;
        const Ptr<Car> item = get_entry_member_2010(game, self, static_cast<u32>(i));
        save_interpolation_snapshot(game, item);
        update_drive_and_slope_forces(game, item);
        count = signed_of(self->car_slot_count);
    }
    return 0u;
}

// Copy from `source`: base copy, then the flag bits 0..3 (+0x110), the name (+0x104) and the children (+0xE8).
GT_FUNCTION(0x08A013D8u, mComposite_copy_from, Void, (Game &game, Ptr<Object_08A013D8> self, Ptr<Object_0896E9F4_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0880B184_2, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mWidget_copy_from(game, pointer_cast<Object_08808D54>(self), source);
    if (source == 0u) return;
    put(game, self + 272u, (word(game, self + 272u) & ~1u) | (source->style.f20 & 1u));
    String_assign(game, address_of(self->mask_path), source + 260u);
    u32 flags = word(game, self + 272u);
    for (u32 bit = 1u; bit < 4u; ++bit) {
        flags = (flags & ~(1u << bit)) | (((source->style.f20 >> bit) & 1u) << bit);
        put(game, self + 272u, flags);
    }
    func_089B8BA0(game, address_of(self->child));
    const Ptr<Object_08808D54> count = self->child.head;
    for (Ptr<Object_08808D54> child = source->style.f4; child != 0u; child = func_08968E68(game, child)) {
        clone_object(game, pointer_cast<Object_08A77444>(&local_0), pointer_cast<Object_08A77444_1>(child));
        mWidget_holder_from(game, address_of(local_4), &local_0);
        gt_core_holder_destroy(game, &local_0.f0);
        insert_child_before(game, address_of(self->child), local_4, count);
        gt_core_holder_destroy(game, &local_4);
    }
}

// set_second_float_pair(target, x, y), with x and y swapped when **holder is set.
GT_FUNCTION(0x08A17B68u, set_second_float_pair_oriented, Void, (Game &game, Ptr<Object_08A17B68> holder, Ptr<Object_08966DA4> target, float x, float y)) {
    const bool swapped = *holder->swapped_flag != 0u;
    set_second_float_pair(game, pointer_cast<Object_08965BE0>(target), swapped ? y : x, swapped ? x : y);
}

// Resets the 2048 entries (16 bytes) of `table`: two words cleared, a shared key and a fresh value.
GT_FUNCTION(0x08AAD7A0u, reset_cache_entries, Word, (Game &game, Ptr<Object_08AAD7A0> table)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    u32 left = 0u;
    for (u32 i = 0u; i < 2048u; ++i) {
        const Ptr<Object_08AAD7A0> entry = table + 16u * i;
        entry->f0 = 0u;
        entry->f4 = 0u;
        assign_reference_2(game, address_of(entry->f8), pointer_cast<Object_08A6A23C_1>(&g_empty_symbol));
        func_08A5D414(game, &local_0, &g_empty_holder);
        if (entry + 12u != address_of(local_0)) gt_core_holder_reset(game, entry + 12u, local_0);
        left = gt_core_holder_destroy(game, &local_0);
    }
    return left;
}

// Stores `value` at +0x288 of the object at +0.
GT_FUNCTION(0x08AB87E0u, func_08AB87E0, Word, (Game &game, Ptr<Object_08AB87E0> self, float value)) {
    const Ptr<Object_08AB87E0_result> object = self->f0;
    object->f288 = value;
    return object;
}

// Stores `value` at +0x284 of the object at +0.
GT_FUNCTION(0x08AB87F8u, func_08AB87F8, Word, (Game &game, Ptr<Object_08AB87F8> self, float value)) {
    const Ptr<Object_08AB87F8_result> object = self->f0;
    object->f284 = value;
    return object;
}

// Stores `value` in the object held at +0x29C.
GT_FUNCTION(0x08AD1D20u, func_08AD1D20, Word, (Game &game, Ptr<Object_08AD1D20> self, float value)) {
    const Ptr<float> object = self->f29C;
    *object = value;
    return object;
}

// Relocates a loaded sound bank: the base +4, its two tables and their entries' non-null pointers move by the same delta.
GT_FUNCTION(0x08AD35C8u, relocate_sound_bank, Word, (Game &game, Ptr<Object_08AD35C8> bank)) {
    const u32 delta = bank - bank->base_address;
    bank->base_address = bank;
    if (delta == 0u) return bank;
    Ptr<Object_08AD35C8_entries> left = 0u;
    for (u32 table = bank; table != bank + 16u; table += 8u) {
        put(game, table + 16u, delta + word(game, table + 16u));
        const u32 count = word(game, table + 12u);
        const Ptr<Object_08AD35C8_entries> entries = word(game, table + 16u);
        left = entries;
        for (u32 i = 0u; i != count; ++i) {
            const Ptr<Object_08AD35C8_entries> pointer = entries[i].fC;
            left = pointer;
            if (pointer != 0u) entries[i].fC = delta + pointer;
        }
    }
    return left;
}

// Frees a voice: deferred (+0x55) while the sound system is busy, else releases its handles and moves it to the free list.
GT_FUNCTION(0x08AE34A8u, free_voice, DoubleWord, (Game &game, Ptr<Object_08AE34A8> voice)) {
    constexpr Ptr<Object_08AE34A8_system> system = &g_voice_system;
    const u32 busy = word(game, system + 68u);
    if (busy != 0u) {
        voice->busy_flag = 1u;
        return pair(1u, busy);
    }
    {
        GT_FRAME(0x10u);
        if (voice->entry_reference >= 0) release_entry_reference(game, static_cast<u32>(voice->entry_reference));
        if (voice->record_id >= 0) release_record_and_fades(game, static_cast<u32>(voice->record_id));
        if (voice->record_reference >= 0) release_record_reference(game, static_cast<u32>(voice->record_reference));
    }
    const Ptr<Object_08AE34A8> next = voice->next;
    voice->fC = 0u;
    if (next != voice) {
        next->link = voice->link;
        const Ptr<Object_08AE34A8> previous = voice->link;
        voice->link = voice;
        previous->next = next;
        voice->next = voice;
    }
    const Ptr<Object_08AE34A8> head = address_of(system->f2C);
    const Ptr<Object_08AE34A8> first = head->next;
    voice->link = head;
    first->link = voice;
    const Ptr<Object_08AE34A8> back = voice->link;
    voice->next = first;
    back->next = voice;
    return pair(back, first);
}

// Sets the bytes +0x311..+0x313 of the object at +4.
GT_FUNCTION(0x08AF12D0u, set_three_bytes, Word, (Game &game, Ptr<Object_08AF11A0> self, u32 first, u32 second, u32 third)) {
    self->draw_data->f311 = first & 255u;
    self->draw_data->f312 = second & 255u;
    const Ptr<Object_08AF12D0_result> object = self->draw_data;
    object->f313 = third & 255u;
    return object;
}

// Calls virtual +8 with `argument` on every element of the vector of pointers +4..+8.
GT_FUNCTION(0x08AF2570u, Class_08CD70F8_forward_argument_to_items, Void, (Game &game, Ptr<Object_08869D1C_1> list, u32 argument)) {
    const u32 end = list->end;
    GT_FRAME(0x10u);
    for (Ptr<u32> at = list->begin; at != end; ++at) {
        const u32 element = *at;
        call_virtual(game, element, 8u, {element, argument});
    }
}

// The first object's virtual +0x18 (or func_08B55098 without one, when +4 is set), then the second's virtual +0x1C.
GT_FUNCTION(0x08AF2864u, call_both_sources, Word, (Game &game, Ptr<Object_08AF2864> self)) {
    const Ptr<Object_08AF2864_sources> sources = self->sources;
    {
        GT_FRAME(0x10u);
        const u32 first = sources->first_source;
        if (first != 0u) {
            call_virtual(game, first, 0x18u, {first});
        } else {
            if (sources->second_source == 0u) return 0u;
            func_08B55098(game);
        }
    }
    const u32 second = self->sources->second_source;
    if (second == 0u) return 0u;
    return call_virtual(game, second, 0x1Cu, {second}).v0;
}

// Unless func_08AF6D14 takes over: sweeps both item pools, finishes each 152-byte part and tags the object 'tXS3'.
GT_FUNCTION(0x08AF7B0Cu, place_all_textures, Word, (Game &game, Ptr<Object_0890153C> self, u32 flag)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32[4], local_0, 0u);
    const u32 taken = func_08AF6D14(game, pointer_cast<Object_08AF6D14>(self));
    if (taken != 0u) return taken;
    const Ptr<Object_08AF6D2C_rows> entries = pointer_cast<Object_08AF6D2C_rows>(self->texture_rows.array);
    put(game, frame.at(16u), 0x08AF72A4u);
    put(game, frame.at(20u), 0u);
    u64 swept = call_method_on_entry_rows(game, entries, entries + (u32(self->row_count) << 5), frame.at(16u));
    put(game, frame.at(24u), static_cast<u32>(swept));
    put(game, frame.at(28u), static_cast<u32>(swept >> 32));
    put(game, frame.at(32u), static_cast<u32>(swept));
    put(game, frame.at(36u), static_cast<u32>(swept >> 32));
    const Ptr<Object_08AF7148_1> small = self->flag_records.f0;
    if (small != 0u) {
        local_0[1] = 0u;
        local_0[0] = 0x08AF7398u;
        swept = call_method_on_record_entries(game, small, small + self->flag_record_count * 12u, address_of(local_0[0]));
        local_0[2] = static_cast<u32>(swept);
        local_0[3] = static_cast<u32>(swept >> 32);
        put(game, frame.at(32u), static_cast<u32>(swept));
        put(game, frame.at(36u), static_cast<u32>(swept >> 32));
    }
    for (u32 i = 0u; i < u32(self->texture_count); ++i) place_object_texture(game, self, self->texture_entries.f0 + i * 152u, flag);
    reset_records_by_kind(game, self, 0xFFFFFFFFu);
    self->magic = 0x74585333u;
    return 0x74585333u;
}

// Initialises the range state (+0x28..+0x4C) from the pair align_range_to_step makes of `value`.
GT_FUNCTION(0x08B2B918u, init_range_state, Word, (Game &game, Ptr<Object_08B2B918> self, Ptr<Object_08B2B918_1> value)) {
    self->allocator.channel.waiters = 1u;
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B3A410, local_0, 0u);
    align_range_to_step(game, &local_0, value, 4u);
    const Ptr<Object_08B2BEE0_1> start = local_0.f0;
    const u32 length = local_0.length;
    self->allocator.channel.first_node = 0u;
    self->allocator.channel.tail = length;
    self->allocator.channel.id = start + length;
    self->allocator.channel.f4 = pointer_cast<Object_08B34748_answer>(start);
    self->allocator.channel.head = length;
    self->allocator.channel.last_node = pointer_cast<Object_08B34748_answer>(start);
    self->allocator.channel.owner_thread = 0u;
    self->allocator.channel.depth = 0u;
    self->allocator.channel.handover_count = 0u;
    return length;
}

} // namespace gt::game
