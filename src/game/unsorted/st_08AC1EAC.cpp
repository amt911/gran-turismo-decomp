// Structured rewrites of functions from 08AC1EAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructs the object a0 over the data block a1: vtable, member at +4, and a pointer into the block when its header is
// "FSEV" with version 0xFFFE; otherwise the block pointers are cleared.
GT_FUNCTION(0x08AC1EACu, Class_08CD6530_construct_2, Void, (Game &game, Ptr<Object_0887D38C> object, Ptr<Object_08AC1E18_1> data)) {
    GT_FRAME(0x10u);
    object->method_table = pointer_cast<Object_08C3C850_vtable>(methods_08CD6530);
    reset_to_empty(game, address_of(object->f4));
    object->entry_count = 0u;
    const u32 flags = word(game, object + 0x3Cu);
    object->record_table = data;
    put(game, object + 0x3Cu, with_bit_field(flags, 0u, 16, 1));
    object->entry_table = 0u;
    object->accumulator = 0u;
    constexpr u32 magic = 0x45565346u;
    if (data->magic != magic) {
        object->slot_index = 0u;
        object->record_table = 0u;
    } else if (data->f8 != 0xFFFEu) {
        object->slot_index = 0u;
        object->record_table = 0u;
    } else {
        const Ptr<u32> entries = data + data->entries_offset;
        object->slot_index = entries;
    }
}

// Calls the virtual function at slot 0xC of the object a0 with what 0x08AC26BC returns for its field +0x14.
GT_FUNCTION(0x08AC2460u, Class_08CD65F0_call_virtual_with_field_value, Word, (Game &game, Ptr<Object_08AC2460> object)) {
    u32 method = 0u;
    u32 value = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08AC2460_table> table = object->method_table;
        const u32 field_14 = object->f14;
        method = table->method;
        value = func_08AC26BC(game, field_14);
    }
    return call_address(game, method, {object, value}).v0;
}

// Looks the key a2 up in the variable-stride table of a1 (entry: key byte at +0, stride byte at +2) and hands the entry
// found, or 0, to 0x08AC26D4 on the object a0. Returns a0.
GT_FUNCTION(0x08AC2730u, lookup_variable_stride_entry, Void, (Game &game, u32 self, Ptr<Object_08AC2730_1> table, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AC2730_header> header = table->header;
    const s32 count = signed_of(func_08AC26C8(game, pointer_cast<Object_08AC26C8>(table)));
    u32 found = 0u;
    Ptr<u8> entry = address_of(header->entries);
    for (s32 index = 0; index < count; ++index) {
        if (*entry == key) {
            found = entry;
            break;
        }
        entry += entry[2u];
    }
    func_08AC26D4(game, self, found);
}

// Copies to a2 the name of entry a1 (taken modulo the entry count) of the object a0, when the entry has flag 0x2000 and
// the name is shorter than a3. Returns 1 when it was copied, else 0.
GT_FUNCTION(0x08AC39B0u, get_entry_name, Word, (Game &game, Ptr<Object_08AC2D10> self, s32 index, Ptr<u8> out, s32 limit)) {
    const u32 mutex = self + 0x18Cu;
    GT_FRAME(0x180u);
    GT_LOCAL(u32, local_158, 0x158u);
    *out = 0u;
    const s32 count = signed_of(get_open_directory_entry_count(game, self));
    if (count < 0) {
        return 0u;
    }
    if (count > 0) index = remainder(index, count);
    gt_libc_page_heap_heap_lock(game, mutex);
    local_158 = 0u;
    bool copied = false;
    if (read_directory_entry_at(game, self, frame.at(0u), static_cast<u32>(index)) != 0u &&
        (word(game, frame.at(0u)) & 0x2000u) != 0u) {
        const u32 name = frame.at(0x58u);
        if (signed_of(gt_libc_strlen(game, name)) < limit) {
            libc_strcpy(game, out, name);
            copied = true;
        }
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
    return copied ? 1u : 0u;
}

// Under the lock of the object a1, writes to the non-null outputs: a2 the inverted byte +0x25B4, a3 the integer +0x25E4
// scaled to float, t0 zero. A null object goes to 0x08AB9ED0 with the same arguments.
GT_FUNCTION(0x08AC4794u, Class_08CD66B8_get_playback_status, Void, (Game &game, Ptr<u32> a0, Ptr<Object_08AB9E30> object, Ptr<u8> out_flag, Ptr<float> out_time, Ptr<u32> out_word)) {
    const Ptr<Object_08ACD404_1> mutex = object + 8u;
    if (object == 0u) {
        { GT_FRAME(0x20u); }
        Class_08CD5FB8_clear_optional_outputs(game, pointer_cast<Object_08AB9E30>(a0), object, out_flag, pointer_cast<u32>(out_time), out_word);
        return;
    }
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, mutex);
        if (out_flag != 0u) {
            const u32 flag = object->f25B4 ^ 1u;
            *out_flag = flag;
        }
        if (out_time != 0u) {
            const float ticks = static_cast<float>(object->tick_count);
            *out_time = ticks * float_of(0x37BE37C6u);
        }
        if (out_word != 0u) *out_word = 0u;
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
}

// Under the lock of the object a0, sets the rate +0x25AC of a running fade to 1 / f12 (64 for very short times), or clears
// the fade when its level +0x25A0 is not positive or the byte +0x25B1 is set.
GT_FUNCTION(0x08AC4ED4u, start_fade_out, Void, (Game &game, Ptr<Object_08AC4ED4> object, float duration)) {
    const u32 mutex = object + 8u;
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, mutex);
        bool clear = object->fade_alpha <= 0.0f;
        if (!clear) {
            const u32 stopping = object->is_stopping;
            if (stopping != 0u) {
                clear = true;
            } else {
                object->f25A8 = 0.0f;
                const float rate = 0.015625f < duration ? 1.0f / duration : 64.0f;
                object->fade_rate = rate;
            }
        }
        if (clear) {
            object->is_stopping = 0u;
            object->fade_alpha = 0.0f;
            object->f25B2 = 0u;
            object->f25A8 = 0.0f;
            object->fade_rate = 0.0f;
        }
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
}

// Takes an object from the pool at 0x08CFFCF4 and sets it up with owner a0, name a1, flag byte flag_word, time f12 and the value
// f13. Returns the object, or 0 when there is no name or no object.
GT_FUNCTION(0x08AC683Cu, Class_08CD66B8_start_player_from_pool, Word, (Game &game, Ptr<u32> owner, Ptr<u8> name, u32 flag_word, float duration, float value)) {
    const u32 flag = flag_word & 0xFFu;
    constexpr u32 mutex = pointer_cast<Object_08ACD404_1>(&g_mp3_pool_lock);
    constexpr Ptr<Object_08AD6334> pool = &g_mp3_pool;
    GT_FRAME(0x30u);
    if (name == 0u) {
        return 0u;
    }
    Ptr<Object_08AC4E60> object = 0u;
    gt_libc_page_heap_heap_lock(game, mutex);
    const u32 available = pool->free_count;
    if (available != 0u) {
        object = pop_free_node(game, pool);
        if (object != 0u) initialize_player_state(game, object);
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
    if (object == 0u) {
        return 0u;
    }
    object->owner = owner;
    libc_strncpy(game, object + 0x5Cu, name, 0x3FFu);
    start_fade_in(game, object, duration);
    object->f2598 = value;
    object->f25B0 = flag;
    start_thread_3(game, object);
    return object;
}

// Under the lock of the object a0, reads three words for its handle +0x2C into the outputs a1, a2 and a3. Returns 1 on
// success; on failure sets the byte +0x28 and returns 0.
GT_FUNCTION(0x08AC7384u, get_stream_data_info, Word, (Game &game, Ptr<Object_08AC6FE0> object, Ptr<Object_08AC7384_1> out_first, Ptr<Object_08AC7384_2> out_second, Ptr<Object_08AC7384_3> out_third)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    gt_libc_page_heap_heap_lock(game, object);
    const s32 status = platform::atrac_get_stream_data_info(game, object->stream_handle, address_of(local_0), address_of(local_4), frame.at(8u));
    u32 success = 0u;
    if (status >= 0) {
        const u32 second = local_4;
        const u32 third = word(game, frame.at(8u));
        const u32 first = local_0;
        success = 1u;
        out_first->f0 = first;
        out_second->f0 = second;
        out_third->f0 = third;
    } else {
        object->f28 = 1u;
    }
    gt_libc_page_heap_heap_unlock(game, object);
    return success;
}

// Under the lock of the object a0, calls platform::atrac_decode_data on its handle +0x2C with a1 and a2. Returns 0 on success (byte +0x29
// gets the flag), 1 for two specific error codes (*a2 cleared), 2 for any other error (byte +0x28 set).
GT_FUNCTION(0x08AC7548u, decode_atrac_data, Word, (Game &game, Ptr<Object_08AC6FE0> object, Ptr<u8> buffer, Ptr<u32> destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    gt_libc_page_heap_heap_lock(game, object);
    const u32 handle = object->stream_handle;
    local_0 = 0u;
    put(game, frame.at(4u), 0u);
    const u32 status = platform::atrac_decode_data(game, handle, buffer, destination, address_of(local_0), frame.at(4u));
    u32 answer = 0u;
    if (signed_of(status) >= 0) {
        object->is_decode_finished = local_0 != 0u ? 1u : 0u;
    } else if (status + 0x7F9CFFDDu < 2u) {
        *destination = 0u;
        answer = 1u;
    } else {
        object->f28 = 1u;
        answer = 2u;
    }
    gt_libc_page_heap_heap_unlock(game, object);
    return answer;
}

// Under the lock of the object a0, stores the byte flag_word at +0x565 when the float +0x560 is zero.
GT_FUNCTION(0x08AC766Cu, set_flag_unless_fading_out_2, Word, (Game &game, Ptr<Object_08AC766C> object, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08ACD404_1> mutex = address_of(object->mutex);
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, mutex);
        if (float_at(game, object + 0x560u) == 0.0f) put8(game, object + 0x565u, flag);
    }
    return static_cast<u32>(RecursiveLock_release(game, mutex));
}

// Under the lock of the object a0, sets the rate +0x560 of a running fade to 1 / f12 (64 for very short times), or clears
// the fade when its level +0x558 is not positive or the byte +0x565 is set.
GT_FUNCTION(0x08AC76E8u, start_fade_out_2, Void, (Game &game, Ptr<Object_08AC766C> object, float duration)) {
    const Ptr<Object_08ACD404_1> mutex = address_of(object->mutex);
    {
        GT_FRAME(0x20u);
        RecursiveLock_acquire(game, mutex);
        bool clear = float_at(game, object + 0x558u) <= 0.0f;
        if (!clear) {
            const u32 stopping = u8_at(game, object + 0x565u);
            if (stopping != 0u) {
                clear = true;
            } else {
                put_float(game, object + 0x55Cu, 0.0f);
                const float rate = 0.015625f < duration ? 1.0f / duration : 64.0f;
                put_float(game, object + 0x560u, rate);
            }
        }
        if (clear) {
            put(game, object + 0x558u, 0u);
            put(game, object + 0x55Cu, 0u);
            put(game, object + 0x560u, 0u);
            set_flag_unless_fading_out_2(game, object, 0u);
        }
    }
    RecursiveLock_release(game, mutex);
}

// Under the lock of the object a0, advances the position +0x5A8 by a1; on reaching the end +0x5B4 it counts a loop at
// +0x5B8 and takes off the end plus the word +0x5B0.
GT_FUNCTION(0x08AC793Cu, advance_looping_position, Void, (Game &game, Ptr<Object_08AC6F3C> object, u32 amount)) {
    const Ptr<Object_08ACD404_1> mutex = address_of(object->queue_lock);
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, mutex);
        const u32 current = word(game, object + 0x5A8u);
        const u32 end = word(game, object + 0x5B4u);
        u32 position = current + amount;
        if (signed_of(position) < signed_of(end)) {
        } else {
            const u32 loops = word(game, object + 0x5B8u) + 1u;
            const u32 length = end + word(game, object + 0x5B0u);
            position -= length;
            put(game, object + 0x5B8u, loops);
        }
        put(game, object + 0x5A8u, position);
    }
    RecursiveLock_release(game, mutex);
}

} // namespace gt::game
