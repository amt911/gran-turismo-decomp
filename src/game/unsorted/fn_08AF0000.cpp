// Functions from 08AF0000 on, in address order.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/globals/08D42.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"
#include "gt/render/transforms.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// (index, kind, buffer, flags): takes a free 64-byte slot from the pool at 0x08D41AD0 under its semaphore, allocates a
// buffer with 0x08AD84B4 when none is given, initialises the slot and links it at the front of the list at 0x08D42018;
// returns the slot's id (+8) or -1 on failure (logging when the flag at 0x08CDFB3C has bit 0).
GT_FUNCTION(0x08AF0508u, allocate_channel_slot, Word, (Game &game, u32 index, u32 kind, Ptr<u8> buffer, u32 flags)) {
    constexpr u32 kPool = &g_08D41AD0;
    constexpr u32 kHead = &g_channel_list_head;
    constexpr u32 kLogFlag = &g_log_flags;
    GT_FRAME(0x20u);
    auto log = [&](u32 line, u32 text, u32 detail) {
        if ((word(game, kLogFlag) & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C91F50, line, text, detail);
        }
    };
    auto fail = [&]() -> u32 {
        call_hook_if_non_null(game, 0u);
        platform::signal_semaphore(game, word(game, kPool + 0x538u), 1);
        return 0xFFFFFFFFu;
    };
    if (kind - 1u >= 2u) {
        log(0x1094u, text_08C92688, kind);
        return 0xFFFFFFFFu;
    }
    platform::wait_semaphore(game, word(game, kPool + 0x538u), 1, 0u);
    u32 entry;
    if (static_cast<s32>(index) < 0) {
        const Ptr<Object_08AF0508_anchor> fallback = word(game, kPool + 0x55Cu);
        entry = signed_of(fallback->f8) < 0 ? 0u : fallback.address;
        if (entry == 0u) {
            log(0x10A2u, text_08C92678, 0u);
            return fail();
        }
    } else {
        if (!(static_cast<s32>(index) < s32_at(game, kPool + 0x544u))) {
            log(0x10B8u, text_08C92658, index);
            return fail();
        }
        entry = word(game, kPool + 0x540u) + (index << 6);
        if ((Ptr<Object_08AF0508_anchor>(entry)->fC & 1u) != 0u) {
            log(0x10AFu, text_08C92638, index);
            return fail();
        }
    }
    if (buffer == 0u) {
        buffer = allocate_aligned_block_2(game, flags, 1u);
        if (buffer == 0u) {
            log(0x10C2u, text_08C92618, flags);
            return fail();
        }
    }
    const Ptr<Object_08AF0508_anchor> first = Ptr<Object_08AF0508_anchor>(entry)->f0;
    flags &= ~3u;
    Ptr<Object_08AF0508_anchor>(entry)->f24 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f30 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f34 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f38 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->fC = 1u;
    Ptr<Object_08AF0508_anchor>(entry)->f10 = kind;
    Ptr<Object_08AF0508_anchor>(entry)->f16 = 0x1000u;
    Ptr<Object_08AF0508_anchor>(entry)->f1C = buffer;
    Ptr<Object_08AF0508_anchor>(entry)->f20 = flags;
    Ptr<Object_08AF0508_anchor>(entry)->f14 = 0x1000u;
    Ptr<Object_08AF0508_anchor>(entry)->f28 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f2C = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f11 = 0u;
    Ptr<Object_08AF0508_anchor>(entry)->f3C = 0u;
    if (first != entry) {
        first->f4 = Ptr<Object_08AF0508_anchor>(entry)->f4;
        const Ptr<Object_08AF0508_anchor> previous = Ptr<Object_08AF0508_anchor>(entry)->f4;
        Ptr<Object_08AF0508_anchor>(entry)->f4 = entry;
        previous->f0 = first;
        Ptr<Object_08AF0508_anchor>(entry)->f0 = entry;
    }
    const Ptr<Object_08AF0508_anchor> head = word(game, kHead);
    Ptr<Object_08AF0508_anchor>(entry)->f4 = kHead;
    head->f4 = entry;
    const Ptr<Object_08AF0508_anchor> anchor = Ptr<Object_08AF0508_anchor>(entry)->f4;
    Ptr<Object_08AF0508_anchor>(entry)->f0 = head;
    anchor->f0 = entry;
    platform::signal_semaphore(game, word(game, kHead - 0x10u), 1);
    return Ptr<Object_08AF0508_anchor>(entry)->f8;
}

// stop_and_free_channel(id, wait): stops the channel get_active_record_3(id, 0) finds: its +0x38 = 1 inside call_enter_hook /
// call_leave_hook; waits (func_08C7A988(10000)) while +0x3C is positive; with wait, while +0x24 is positive the Sony stub
// func_08C7AA10(the handle at 0x08D4200C, 1 << +8, 0x20, 0, 0) waits on it. Then under the semaphore 0x08D42008
// (func_08C7AA20 / func_08C7AA08) its buffer +0x18 is freed (call_hook_if_non_null), the fields +0xC..+0x2C are cleared and the
// node moves from its list to the free list at 0x08D42028.
GT_FUNCTION(0x08AF07C8u, stop_and_free_channel, Word, (Game &game, u32 index, u32 wait)) {
    constexpr u32 kFree = &g_channel_free_list;
    GT_FRAME(0x20u);
    const Ptr<Object_08AEFCF0> channel = get_active_record_3(game, index, 0u);
    if (channel == 0u) return channel;
    call_enter_hook(game);
    channel->stop_flag = 1u;
    call_leave_hook(game);
    while (signed_of(channel->use_count) > 0) platform::delay_thread(game, 10000u);
    if (wait != 0u && signed_of(channel->used_size) > 0) {
        do {
            platform::wait_event_flag(game, g_channel_event_flag, 1u << (channel->event_flag_index & 31u), 0x20u, 0u, 0u);
        } while (signed_of(channel->used_size) > 0);
    }
    platform::wait_semaphore(game, g_channel_semaphore, 1, 0u);
    call_hook_if_non_null(game, channel->hook);
    const Ptr<Object_08AEFCF0> next = channel->next;
    channel->f10 = 0u;
    channel->volume_high = 0u;
    channel->volume_low = 0u;
    for (u32 offset = 0x18u; offset <= 0x2Cu; offset += 4u) put(game, channel + offset, 0u);
    channel->fC = 0u;
    if (next != channel) {
        next->prev = channel->prev;
        const Ptr<Object_08AEFCF0> prev = channel->prev;
        channel->prev = channel;
        prev->next = next;
        channel->next = channel;
    }
    const Ptr<Object_08AEFCF0> head = word(game, kFree);
    channel->prev = kFree;
    head->prev = channel;
    const Ptr<Object_08AEFCF0> back = channel->prev;
    channel->next = head;
    back->next = channel;
    return platform::signal_semaphore(game, g_channel_semaphore, 1);
}

GT_FUNCTION(0x08AF09E0u, set_channel_volumes, Word, (Game &game, u32 self, s32 width, s32 height, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08AEFCF0> obj = get_active_record_3(game, self, text_08C92358);
    if (obj == 0u) {
        return obj;
    }
    if ((result = try_add_use(game, obj)) == 0u) {
        return result;
    }
    // min(arg, 0x80), or 0 when the argument is negative; each is shifted left by 5 and stored as a half.
    s32 hi = (width < 0x80 ? width : 0x80);
    if (width < 0) {
        hi = 0;
    }
    s32 lo = (height < 0x80 ? height : 0x80);
    if (height < 0) {
        lo = 0;
    }
    obj->volume_high = static_cast<u32>(hi) << 5;
    obj->volume_low = static_cast<u32>(lo) << 5;
    return release_use(game, obj);
}

// Writes up to `wanted` units from `buffer` (may be null) into the ring of channel `channel`, waiting for free room when `check` is set.
// Errors (logged when bit 0 of [0x08CDFB3C] is set): the record's byte 0x11 is set, or `wanted` exceeds the ring's size.
GT_FUNCTION(0x08AF0B78u, write_to_channel_ring, Void, (Game &game, u32 channel, u32 buffer, u32 wanted, u32 check)) {
    GT_FRAME(0x20u);
    constexpr Ptr<Object_08AF0B78_globals> globals = pointer_cast<Object_08AF0B78_globals>(&g_08D41AD0);
    const Ptr<Object_08AEFCF0> record = get_active_record_3(game, static_cast<s32>(channel), text_08C926C4);
    if (record == 0u) return;
    if (try_add_use(game, record) == 0u) return;
    if (record->start_flag != 0) {
        release_use(game, record);
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C91F50, 0x1178u, text_08C926EC, channel);
        }
        return;
    }
    if (check != 0u) {
        const u32 size = record->buffer_size;
        if (signed_of(size) < signed_of(wanted)) {
            release_use(game, record);
            if ((g_log_flags->flags & 1u) != 0u) {
                const u32 log = g_logger->log_handle;
                log_formatted_message(game, log, text_08C91F50, 0x1183u, text_08C926CC, u32(record->buffer_size), wanted);
            }
            return;
        }
        if (signed_of(size - record->used_size) < signed_of(wanted)) {
            do {
                const u32 flag = 1u << (record->event_flag_index & 31u);
                platform::wait_event_flag(game, globals->event_flag, flag, 0x20u, 0u, 0u);
            } while (signed_of(record->buffer_size - record->used_size) < signed_of(wanted));
        }
    }
    u32 count = wanted;
    if (signed_of(wanted) >= signed_of(get_channel_ring_free_space(game, channel))) count = get_channel_ring_free_space(game, channel);
    u32 done = 0u;
    if (signed_of(count) > 0) {
        do {
            const u32 head = record->head;
            const u32 room = record->buffer_size - head;
            const u32 left = count - done;
            const u32 chunk = signed_of(room) < signed_of(left) ? room : left;
            const Ptr<u8> source = buffer + done;
            done += chunk;
            if (buffer != 0u) gt_libc_memcpy(game, record->buffer + head, source, chunk);
            platform::wait_semaphore(game, globals->f538, 1, 0u);
            const u32 sum = record->head + chunk;
            const u32 size = record->buffer_size;
            record->used_size += chunk;
            record->head = static_cast<u32>(remainder(signed_of(sum), signed_of(size)));
            platform::signal_semaphore(game, globals->f538, 1);
        } while (signed_of(done) < signed_of(count));
    }
    release_use(game, record);
}

// Finds the named object and, if it accepts it, flags and starts it.
GT_FUNCTION(0x08AF0DC8u, set_channel_start_flag, Word, (Game &game, u32 index, u32, u32, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const Ptr<Object_08AEFCF0> object = get_active_record_3(game, index, text_08C92710);
    if (object == 0u) return object;
    if ((result = try_add_use(game, object)) == 0u) return result;
    object->start_flag = 1u;
    return release_use(game, object);
}

// Reads a 64-bit value of an entry under the semaphore.
GT_FUNCTION(0x08AF0E20u, get_channel_long_value, DoubleWord, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AF0E20_found> found = get_active_record_3(game, self, text_08C9271C);
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (found != 0u) {
        platform::wait_semaphore(game, g_channel_semaphore, 1, 0u);
        high = found->value_high;
        low = found->f30;
        platform::signal_semaphore(game, g_channel_semaphore, 1);
    }
    return pair(low, high);
}

// Table interpolation: the low 12 bits of angle are a phase; phase >> 3 indexes a table of signed halfwords at 0x08CE019C
// and phase & 7 blends the two neighbours, low + ((high - low) * fraction >> 3). The table is read as is below 0x800
// (from 0x400 on, from the next entries), negated from 0x800 and read from the far end from 0xC00 on, as the original's
// four ranges do.
GT_FUNCTION(0x08AF0E9Cu, interpolate_sine_table, Word, (Game &game, u32 angle)) {
    constexpr Ptr<u16> table = table_sine_values;
    const u32 phase = angle & 0xFFFu;
    const u32 index = phase >> 3;
    const u32 fraction = phase & 7u;
    u32 low = 0u;
    u32 high = 0u;
    if (phase < 0x400u) {
        low = static_cast<u32>(static_cast<s32>(static_cast<s16>(table[index])));
        high = static_cast<u32>(static_cast<s32>(static_cast<s16>(table[index + 1u])));
    } else if (phase < 0x800u) {
        low = static_cast<u32>(static_cast<s32>(static_cast<s16>(table[0x100u - index])));
        high = static_cast<u32>(static_cast<s32>(static_cast<s16>(table[0xFFu - index])));
    } else if (phase < 0xC00u) {
        low = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(table[index - 0x100u])));
        high = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(table[index - 0xFFu])));
    } else {
        low = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(table[0x200u - index])));
        high = 0u - static_cast<u32>(static_cast<s32>(static_cast<s16>(table[0x1FFu - index])));
    }
    return low + static_cast<u32>(static_cast<s32>(((high - low) * fraction)) >> 3);
}

GT_FUNCTION(0x08AF0F80u, func_08AF0F80, Word, (Game &game, float x, float y, float z)) {
    return render::translate(game, x, y, z);
}

GT_FUNCTION(0x08AF0F88u, func_08AF0F88, Word, (Game &game, float angle)) {
    return render::rotate_x(game, angle);
}

GT_FUNCTION(0x08AF0F90u, func_08AF0F90, Word, (Game &game, float angle)) {
    return render::rotate_y(game, angle);
}

GT_FUNCTION(0x08AF0F98u, func_08AF0F98, Word, (Game &game, float angle)) {
    return render::rotate_z(game, angle);
}

GT_FUNCTION(0x08AF0FA0u, func_08AF0FA0, Word, (Game &game, u32 matrix)) {
    return render::multiply_matrix(game, matrix);
}

GT_FUNCTION(0x08AF0FA8u, func_08AF0FA8, Word, (Game &game)) {
    return render::push_matrix(game);
}

GT_FUNCTION(0x08AF0FB0u, func_08AF0FB0, Word, (Game &game)) {
    return render::pop_matrix(game);
}

// Position of a value inside a symmetric range, mapped to 0..1.
GT_FUNCTION(0x08AF0FB8u, get_normalized_range_position, Float, (Game &game, u32 handle)) {
    GT_FRAME(0x30u);
    render::transform_point_with(game, 4u, frame.at(0xCu), handle, 0u, 0u);
    const float half_range = float_at(game, frame.at(0x18u));
    const float position = float_at(game, frame.at(0x14u));
    float result = 0.0f;
    if (!(position < -half_range)) {
        float ratio = hot::psp_mul(position / half_range, 0.5f) + 0.5f;
        if (!(0.0f < ratio)) ratio = 0.0f;
        result = ratio < 1.0f ? ratio : 1.0f;
    }
    return result;
}

GT_FUNCTION(0x08AF1060u, func_08AF1060, Word, (Game &game, u32 a0)) {
    return render::take_vertices(game, a0);
}

// 0x08AF1068 (a0 = a pair of words, a1 = an argument, mode_byte = a mode byte): a non-zero mode converts the pair with
// 0x08C3EACC(frame + 4, frame, a1, a1), mode 0 with 0x08C3EB78(word, second word, a1).
GT_FUNCTION(0x08AF1068u, call_entries_by_mode, Word, (Game &game, Ptr<Object_08AF1068> self, Ptr<Object_08AF1068_1> argument_value, u32 mode_byte)) {
    const bool mode = (mode_byte & 0xFFu) != 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08C3EACC, local_4, 4u);
    if (mode) {
        local_0 = self->f0;
        local_4.f0 = self->f4;
        return call_entries_in_reverse(game, &local_4, &local_0, argument_value);
    } else {
        return call_each_entry_object(game, self->f0, self->f4, argument_value);
    }
}

// 0x08AF10C4: writes the record (a1 as a word, f12 as a float) at the cursor word(a0 + 4) and advances the cursor by 8. When the cursor
// equals word(a0 + 8) it calls 0x08C3EBD8 instead; a null cursor is advanced without a write.
GT_FUNCTION(0x08AF10C4u, append_value_weight_pair, Word, (Game &game, Ptr<Object_08AF10C4> self, u32 value, float weight)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C3EBD8_2, local_0, 0u);
    Ptr<Object_08C3EB40_1> cursor = pointer_cast<Object_08C3EB40_1>(self->end);
    const u32 end = self->capacity;
    local_0.weight = bits_of(weight);
    local_0.f0 = value;
    if (cursor == end) {
        return insert_eight_byte_element(game, self, cursor, &local_0);
    }
    const u32 amount = local_0.weight;
    if (cursor != 0u) {
        cursor->f0 = value;
        cursor->weight = amount;
        cursor = pointer_cast<Object_08C3EB40_1>(self->end);
    }
    ++cursor;
    self->end = pointer_cast<Object_08C3E840_1>(cursor);
    return amount;
}

GT_FUNCTION(0x08AF11A0u, func_08AF11A0, Void, (Game &game, Ptr<Object_08AF11A0> self, u32 value)) {
    const Ptr<Object_08AF12D0_result> inner = self->draw_data;
    inner->text = value;
}

// Clears five words of the object at +4.
GT_FUNCTION(0x08AF11ACu, clear_five_words, Word, (Game &game, Ptr<Object_08AF11AC> self)) {
    const Ptr<Object_08AF11AC_result> object = self->f4;
    object->f2A8 = 0u;
    object->f298 = 0u;
    object->f29C = 0u;
    object->f2A0 = 0u;
    object->f2A4 = 0u;
    return object;
}

// Looks a key up in a table of 20-byte entries and returns the entry's value, or 0.
GT_FUNCTION(0x08AF11C8u, lookup_packed_entry_value_by_key, Word, (Game &game, Ptr<Object_08AF11C8> self, u32 key)) {
    const Ptr<Object_08AF11C8_first> first = self->f4;
    const s32 count = static_cast<s32>(first->entry_count);
    u32 result = 0u;
    if (count > 0) {
        if (key == first->entries[0u].f8) {
            result = first->entries[0u].f0;
        } else {
            for (s32 index = 1; index < count; ++index) {
                const u32 entry = self->f4 + static_cast<u32>(index) * 20u;
                if (word(game, entry + 0x20u) == key) {
                    result = word(game, entry + 0x18u);
                    break;
                }
            }
        }
    }
    return result;
}

GT_FUNCTION(0x08AF1248u, func_08AF1248, Word, (Game &game, Ptr<Object_08AF11A0> self)) {
    const Ptr<Object_08AF12D0_result> inner = self->draw_data;
    return word(game, inner + 688u);
}

// func_08AF1254(this, value): this->ptr4's +0x2B0 = value and its byte +0x310 cleared.
GT_FUNCTION(0x08AF1254u, func_08AF1254, Void, (Game &game, Ptr<Object_08AF11A0> self, u32 value)) {
    self->draw_data->f2B0 = value;
    self->draw_data->f310 = 0u;
}

// Field 0x2B4u of the object at +0x4.
GT_FUNCTION(0x08AF1268u, func_08AF1268, Word, (Game &game, Ptr<Object_08AF1268> self)) {
    const Ptr<Object_08AF1268_object> object = self->f4;
    return object->f2B4;
}

GT_FUNCTION(0x08AF1274u, func_08AF1274, Void, (Game &game, Ptr<Object_08AF11A0> self, Ptr<Object_08AF1274_1> shared)) {
    const Ptr<Object_08AF12D0_result> object = self->draw_data;
    object->shared_object = shared;
}

// 0x08AF1280 (found = object): v0 = the word at +0x2B8 of the object the word at +4 points to.
GT_FUNCTION(0x08AF1280u, func_08AF1280, Word, (Game &game, Ptr<Object_08AF1280> found)) {
    const u32 value = found->f4;
    return word(game, value + 0x2B8u);
}

GT_FUNCTION(0x08AF128Cu, func_08AF128C, Void, (Game &game, Ptr<Object_08AF128C> self, u32 value)) {
    const Ptr<Object_08AF128C_inner> inner = self->inner;
    inner->f2B8 = value;
}

GT_FUNCTION(0x08AF1298u, func_08AF1298, Word, (Game &game, Ptr<Object_08AF1298> self)) {
    const u32 value = self->f4;
    return word(game, value + 700u);
}

// Setters through a member pointer: func_08AF12A4 / func_08AF1274 (object at +0x4, +0x2BC / +0x2B4);
// func_08AF2930 / func_08AF2858 / func_08AF284C (object at +0x0, +0x34 / +0x4 / +0x0).
GT_FUNCTION(0x08AF12A4u, func_08AF12A4, Void, (Game &game, Ptr<Object_08885F78_1> self, u32 value)) {
    const Ptr<Object_08AF1C40> object = self->f4;
    object->f2BC = value;
}

// fill_three_bytes(this, v) -> the bytes +0x311, +0x312, +0x313 of the object +0x4 = the byte v.
GT_FUNCTION(0x08AF12B0u, fill_three_bytes, Void, (Game &game, Ptr<Object_08AF11A0> self, u32 fill_byte)) {
    const u32 value = fill_byte & 255u;
    for (const u32 offset : {785u, 786u, 787u}) self->draw_data->f0[offset] = value;
}

// set_three_floats_2(self, x, y, z): the floats +0x314..+0x31C of the object at +4 (read again for each store).
GT_FUNCTION(0x08AF12ECu, set_three_floats_2, Void, (Game &game, Ptr<Object_08AF11A0> self, float x, float y, float z)) {
    self->draw_data->colour[0u] = x;
    self->draw_data->colour[1u] = y;
    self->draw_data->colour[2u] = z;
}

// get_three_floats_2(this, float out[3]): the three floats at +0x314 of the object at +0x4.
GT_FUNCTION(0x08AF1308u, get_three_floats_2, Void, (Game &game, Ptr<Object_08AF11A0> self, Ptr<u32> destination)) {
    for (u32 i = 0; i < 3u; ++i) {
        const Ptr<Object_08AF12D0_result> object = self->draw_data;
        const float component = object->colour[i];
        destination[i] = std::bit_cast<u32>(component);
    }
}

GT_FUNCTION(0x08AF1330u, func_08AF1330, Word, (Game &game, Ptr<Object_08AF1330> self)) {
    const Ptr<Object_08AF1330_inner> inner = self->inner;
    return inner->f311;
}

GT_FUNCTION(0x08AF133Cu, func_08AF133C, Word, (Game &game, Ptr<Object_08AF133C> self)) {
    const Ptr<Object_08AF133C_inner> inner = self->inner;
    return inner->f312;
}

GT_FUNCTION(0x08AF1348u, func_08AF1348, Word, (Game &game, Ptr<Object_08AF1348> self)) {
    const Ptr<Object_08AF1348_inner> inner = self->f4;
    return inner->f313;
}

// Field 0x2A8u of the object at +0x4.
GT_FUNCTION(0x08AF1354u, func_08AF1354, Word, (Game &game, Ptr<Object_08AF1354> self)) {
    const Ptr<Object_08AF1354_object> object = self->f4;
    return object->f2A8;
}

GT_FUNCTION(0x08AF1360u, func_08AF1360, Word, (Game &game, Ptr<Object_08AF1360> self, u32 value)) {
    const Ptr<Object_08AF1360_result> inner = self->inner;
    inner->f2AC = value;
    return self->inner;
}

// Field 0x2ACu of the object at +0x4.
GT_FUNCTION(0x08AF136Cu, func_08AF136C, Word, (Game &game, Ptr<Object_08AF136C> self)) {
    const Ptr<Object_08AF136C_object> object = self->f4;
    return object->f2AC;
}

GT_FUNCTION(0x08AF1430u, func_08AF1430, Word, (Game &game, Ptr<Object_08AF1430> active)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08AF1430> self = active;
        update_matrix_once(game, self->f4);
        return self->f4 + 0x2F0u;
    }
}

GT_FUNCTION(0x08AF1460u, func_08AF1460, Word, (Game &game, Ptr<Object_08AF1460> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08AF1460> self = value;
        update_matrix_once(game, self->f4);
        return self->f4 + 0x300u;
    }
}

// reset_channels_and_cursor(this): clears the three words of every channel (count +0x298, 20-byte entries from
// +0x10, each through its +0x8 pointer) of the object at +0x4, then resets its cursor (+0xC/+0x10 =
// +0x4/+0x8, +0x14 = 0).
GT_FUNCTION(0x08AF1490u, reset_channels_and_cursor, Void, (Game &game, Ptr<Object_08AF1490> self)) {
    const Ptr<Object_08AF1490_holder> holder = address_of(self->holder);
    Ptr<Object_08AF1490_object> object = holder->f0;
    for (s32 i = 0; i < static_cast<s32>(object->channel_count); ++i) {
        const Ptr<Object_08AF1490_channel> channel = object->channels[i].f0;
        channel->f4 = 0u;
        channel->fC = 0u;
        channel->f8 = 0u;
        object = holder->f0;
    }
    object = holder->f0;
    const u32 answer = object->f4;
    const u32 value = object->f8;
    object->f14 = 0u;
    object->fC = answer;
    object->f10 = value;
}

// Empty loop counting to the owner word at +0x298 (signed).
GT_FUNCTION(0x08AF1500u, run_empty_count_loop, DoubleWord, (Game &game, Ptr<Object_08AF1500> self)) {
    const Ptr<Object_08AF1500_owner> owner = self->owner;
    const u32 count = owner->count;
    return pair(static_cast<s32>(count) > 0 ? count + 1u : 0u, count);
}

// Draws the layers of a scene object (data = self[4]) and restores the view's state afterwards.
// First it clears what the view and the bytes data[0x311..0x313] ask for: colour (to data[0x314..0x31C]), depth (to 1) and the 0x10 bit.
// Then, with both matrices pushed, every layer i < data[0x298] (records of 20 bytes at data + 0x18) whose mask r[8] shares a bit with
// data[0x2AC] is drawn: with a camera and r[0x11] set the camera's two matrices are loaded first; the overlay data[0x2B4] draws when
// r[0x10] is set, then the layer's object r[0].
GT_FUNCTION(0x08AF1524u, Class_08CD7000_draw_layers, Word, (Game &game, Ptr<Object_08AF11A0> self, Ptr<Object_08AF1524_1> view)) {
    GT_SHARED_FRAME(0x140u);
    GT_LOCAL(u32, local_100, 0x100u);
    GT_LOCAL(u32, local_104, 0x104u);
    const u32 saved_owner = func_08AF26E4(game, pointer_cast<Object_08AF26E4>(view));
    const u32 saved_first = func_08AF293C(game, pointer_cast<Object_08AF293C>(view));
    local_100 = saved_first;
    const u32 saved_second = func_08AF2954(game, pointer_cast<Object_08AF2954>(view));
    local_104 = saved_second;
    u32 clears_colour = 0u;
    u32 clears_depth = 0u;
    u32 clears_extra = 0u;
    if (func_08AF2834(game, pointer_cast<Object_08AF2834>(view)) != 0u) clears_colour = self->draw_data->f311 != 0u ? 1u : 0u;
    if (func_08AF2840(game, pointer_cast<Object_08AF2840>(view)) != 0u) clears_depth = self->draw_data->f312 != 0u ? 1u : 0u;
    if (func_08AF2840(game, pointer_cast<Object_08AF2840>(view)) != 0u) clears_extra = self->draw_data->f313 != 0u ? 1u : 0u;
    const Ptr<Object_08AF12D0_result> settings = self->draw_data;
    if (settings->f311 != 0u || settings->f312 != 0u || settings->f313 != 0u) {
        if (clears_colour != 0u) {
            render::set_colour_written(game, 1u, 1u, 1u, 1u);
            const Ptr<Object_08AF12D0_result> colour = self->draw_data;
            render::set_clear_colour(game, colour->colour[0u], colour->colour[1u], colour->colour[2u], 0.0f);
        }
        if (clears_depth != 0u) {
            render::set_depth_written(game, 1u);
            render::set_clear_depth(game, 1.0f);
        }
        call_both_sources(game, pointer_cast<Object_08AF2864>(view));
        const u32 clear_bits = (clears_colour != 0u ? 2u : 0u) | (clears_depth != 0u ? 4u : 0u) | (clears_extra != 0u ? 0x10u : 0u);
        render::clear(game, clear_bits);
    }
    render::select_matrices(game, 1u);
    render::push_matrix(game);
    render::select_matrices(game, 0u);
    render::push_matrix(game);
    const Ptr<Object_08AF1248_result> camera = func_08AF1248(game, self);
    if (camera != 0u) (void)render::get_matrix(game, 6u, frame.at(0x80u), 0u, 0u);
    const Ptr<Object_08AF12D0_result> reset_data = self->draw_data;
    reset_data->f310 = 0u;
    func_08AF2828(game, view, self);
    const Ptr<Object_08AF12D0_result> first_data = self->draw_data;
    const u32 layer_count = first_data->layer_count;
    if (signed_of(layer_count) > 0) {
        Ptr<Object_08AF12D0_result> data = first_data;
        for (u32 i = 0u; i != layer_count;) {
            const Ptr<Object_08AF1524_r> layer = address_of(data->layers[i]);
            const u32 shared = data->shared_mask & layer->mask;
            const u32 mask_word = layer->mask;
            ++i;
            if (shared != 0u) {
                func_08AF2948(game, view, mask_word);
                func_08AF2960(game, view, layer->fC);
                if (camera != 0u && layer->camera_flag != 0u) {
                    const u32 source = frame.at(0x40u);
                    const u32 converted = frame.at(0xC0u);
                    render::select_matrices(game, 1u);
                    call_pointer(game, camera->method_table->f8, {source, camera});
                    copy_matrix4_vfpu(game, converted, source);
                    render::load_matrix(game, converted);
                    render::select_matrices(game, 0u);
                    call_pointer(game, camera->method_table->fC, {frame.at(0u), camera});
                    copy_matrix4_vfpu(game, converted, frame.at(0u));
                    render::load_matrix(game, converted);
                }
                call_both_sources(game, pointer_cast<Object_08AF2864>(view));
                const Ptr<Object_08AF1274_1> overlay = self->draw_data->shared_object;
                if (overlay != 0u && layer->overlay_flag != 0u) (void)call_address(game, overlay->method_table->f8, {overlay, view});
                const Ptr<Object_08AF1524_object> object = layer->f0;
                call_pointer(game, object->method_table->f8, {object, view});
                func_08B5380C(game);
            }
            data = self->draw_data;
        }
    }
    render::select_matrices(game, 1u);
    render::pop_matrix(game);
    render::select_matrices(game, 0u);
    if (camera != 0u) (void)render::load_matrix(game, frame.at(0x80u));
    render::pop_matrix(game);
    func_08AF2828(game, view, saved_owner);
    func_08AF2948(game, view, local_100);
    return func_08AF2960(game, view, local_104);
}

GT_FUNCTION(0x08AF1DC8u, func_08AF1DC8, Void, (Game &game, Ptr<Object_08885F78_1> self, u32 object, u32 mask)) {
    add_to_matching_buckets(game, self->f4, object, mask);
}

// func_08AF1DE0 with other constants:
GT_FUNCTION(0x08AF1DD0u, func_08AF1DD0, Void, (Game &game, Ptr<Object_08AF1DD0> self, u32 object, u32 mask)) {
    const Ptr<Object_08AF1C40> state = self->state;
    add_to_matching_buckets(game, state, object, state->f2A4 & mask);
}

// func_08AF1DE0(self, object, mask): add_to_matching_buckets(self->ptr4, object, ptr4's mask at +0x2A0 & mask).
GT_FUNCTION(0x08AF1DE0u, func_08AF1DE0, Void, (Game &game, Ptr<Object_08AF1DE0> self, u32 object, u32 mask)) {
    const Ptr<Object_08AF1C40> state = self->f4;
    add_to_matching_buckets(game, state, object, state->f2A0 & mask);
}

// reset_and_free_nodes(this): after reset_channels_and_cursor, the +0x4 block's list is emptied (+0x4..+0x14 cleared) and its
// nodes freed (gt_libc_free, next +0x84) along with the first node's chain (next +0x80); then the
// block's +0x2B0..+0x2BC are cleared.
GT_FUNCTION(0x08AF1DF0u, reset_and_free_nodes, Void, (Game &game, Ptr<Object_08AF1DF0> self)) {
    GT_FRAME(0x10u);
    (void)reset_channels_and_cursor(game, pointer_cast<Object_08AF1490>(self));
    const Ptr<Object_08AF1DF0_block> block = self->block;
    Ptr<Object_08AF1DF0_next> node = block->f4;
    for (const u32 at : {20u, 8u, 4u, 16u, 12u}) put(game, block + at, 0u);
    if (node != 0u) {
        for (Ptr<Object_08AF1DF0_link> link = node->f80; link != 0u;) {
            const Ptr<Object_08AF1DF0_link> next = link->next;
            (void)gt_libc_free(game, link);
            link = next;
        }
        while (node != 0u) {
            const Ptr<Object_08AF1DF0_next> next = node->next;
            (void)gt_libc_free(game, node);
            node = next;
        }
    }
    for (const u32 at : {688u, 692u, 696u, 700u}) put(game, self->block + at, 0u);
}

// 0x08AF1E98 (a0 = self): vtable 0x08CD7000; a 0x330-byte block from 0x08B62344 with +4..+0x14 zero, 0x20 records of
// three zero words at +0x18 (step 0x14), -1 at +0x2AC, 1 at +0x313, 0x08CB4AA8 at +0x320, the zero words down to
// +0x2BC and the bytes / words at +0x310..+0x31C; stored at self+4, self+8 = 0x08D77278. The guarded 0x08D77270 global
// (vtable 0x08CD7018 at 0x08D77278) initialized once. v0: the `lui` half 0x08D70000, or 0x08B64494's answer when it
// initialized (the `lui 0x4D` value is overwritten by that call).
GT_FUNCTION(0x08AF1E98u, func_08AF1E98, Word, (Game &game, Ptr<Object_08AF11A0> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD7000;
    const Ptr<Object_08AF12D0_result> block = static_cast<u32>(operator_new(game, 0x330u));
    block->f4 = 0u;
    block->f8 = 0u;
    block->fC = 0u;
    block->f10 = 0u;
    block->f14 = 0u;
    Ptr<Object_08AF1524_r> record = address_of(block->layers[0u]);
    for (u32 i = 0x20u; i != 0u; i -= 1u) {
        record->f0 = 0u;
        record->slot.f0 = 0u;
        record->mask = 0u;
        ++record;
    }
    block->shared_mask = 0xFFFFFFFFu;
    block->f313 = 1u;
    block->text = text_08CB4AA8;
    block->layer_count = 0u;
    block->f29C = 0u;
    block->f2A0 = 0u;
    block->f2A4 = 0u;
    block->f2A8 = 0u;
    block->f2B0 = 0u;
    block->shared_object = 0u;
    block->f2B8 = 0u;
    block->f2BC = 0u;
    block->f310 = 0u;
    block->f311 = 1u;
    block->f312 = 1u;
    block->colour[2u] = 0.0f;
    block->colour[1u] = 0.0f;
    block->colour[0u] = 0.0f;
    self->draw_data = block;
    u32 answer = ((0x08D77278u + 0x8000u) & 0xFFFF0000u);
    if (g_list_state_holder_is_ready == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, &g_list_state_holder_is_ready)) != 0u) {
            g_list_state_holder = methods_08CD7018;
            answer = static_cast<u32>(cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_list_state_holder_is_ready)));
        }
    }
    self->owner = &g_list_state_holder;
    return answer;
}

GT_FUNCTION(0x08AF20E8u, func_08AF20E8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFE70;
    return methods_08CBFE70;
}

GT_FUNCTION(0x08AF20F8u, func_08AF20F8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFE70;
    return methods_08CBFE70;
}

GT_FUNCTION(0x08AF2108u, func_08AF2108, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBFE70;
    operator_delete(game, self);
}

// Jumps to the float formatter with swapped arguments and a zero value.
GT_FUNCTION(0x08AF2118u, func_08AF2118, Word, (Game &game, u32 first, Ptr<Object_08909B30_1> object)) {
    const float zero = 0.0f;
    return append_weighted_value(game, object, first, zero);
}

// func_089293E4 with other constants:
GT_FUNCTION(0x08AF212Cu, func_08AF212C, Void, (Game &game, u32, Ptr<Object_08AF212C_1> out)) {
    out->f8 = 0u;
    out->f0 = 0u;
    out->f4 = 0u;
}

// append_dot_weighted_value(a, b): the virtual +0x10 of a fills a local, dot_with_object_vector(b, &local) gives x, then
// append_weighted_value(b, a, x).
GT_FUNCTION(0x08AF213Cu, append_dot_weighted_value, Word, (Game &game, Ptr<Object_08AF213C> a, Ptr<Object_08909B30_1> b)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector3, local_0, 0u);
    call_pointer(game, a->method_table->f10, {a, address_of(local_0)});
    const float x = dot_with_object_vector(game, b, &local_0);
    return append_weighted_value(game, b, a, x);
}

GT_FUNCTION(0x08AF2194u, func_08AF2194, Void, (Game &)) {
}

// Class_08CD7098_draw_with_depth_range(this, x): Class_08CD70E0_apply_record_with_render_state(this, x) at the offset +0x18/+0x1C — directly when it is (0, 1),
// else with the offset applied around it: to the camera func_08AF2840(x) gives (func_08AFA404, restored
// after), or to the GU offset (render::set_depth_range, the previous one from render::get_depth_range restored after).
GT_FUNCTION(0x08AF22A4u, Class_08CD7098_draw_with_depth_range, Void, (Game &game, Ptr<Object_08AF22A4> self, Ptr<Object_08AF1068_1> x)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (self->depth_min == 0.0f && self->depth_max == 1.0f) {
        Class_08CD70E0_apply_record_with_render_state(game, pointer_cast<Object_08AF23FC>(self), x);
        return;
    }
    const Ptr<Object_08AFA404> camera = func_08AF2840(game, pointer_cast<Object_08AF2840>(x));
    if (camera == 0u) {
        (void)render::get_depth_range(game, &local_0, &local_4);
        (void)render::set_depth_range(game, self->depth_min, self->depth_max);
        (void)Class_08CD70E0_apply_record_with_render_state(game, pointer_cast<Object_08AF23FC>(self), x);
        render::set_depth_range(game, float_of(local_0), float_of(local_4));
        return;
    }
    const float saved_x = camera->x, saved_y = camera->y;
    (void)func_08AFA404(game, camera, self->depth_min, self->depth_max);
    (void)render::set_depth_range(game, self->depth_min, self->depth_max);
    (void)Class_08CD70E0_apply_record_with_render_state(game, pointer_cast<Object_08AF23FC>(self), x);
    func_08AFA404(game, camera, saved_x, saved_y);
}

// Stores two bytes at +0x14 and +0x15.
GT_FUNCTION(0x08AF23B4u, func_08AF23B4, Void, (Game &game, Ptr<Object_08AF23B4> self, u32 value, u32 a2)) {
    self->f15 = static_cast<u8>(a2);
    self->f14 = static_cast<u8>(value);
}

// Class_08CD70B0_call_first_method_on_list(this, arg) -> call_first_method_on_nodes(&{+0x4, 0}, &{0, +0x8}, arg): two local pairs built from
// this.
GT_FUNCTION(0x08AF23C0u, Class_08CD70B0_call_first_method_on_list, Word, (Game &game, Ptr<Object_08AF23C0> self, Ptr<Object_08AF1068_1> arg)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), self->f8);
    put(game, frame.at(0x8u), self->f4);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x0u), 0u);
    return call_first_method_on_nodes(game, frame.at(0x8u), frame.at(0x0u), arg);
}

// Class_08CD70E0_apply_record_with_render_state(this, x): set_up_render_state(this) when func_08AF2A98(x) is non-zero, Class_08CD70B0_apply_keyed_record_to_target(this, x), then reset_current_pending_object (tail call).
GT_FUNCTION(0x08AF24B0u, Class_08CD70E0_apply_record_with_render_state, Void, (Game &game, Ptr<Object_08AF23FC> self, Ptr<Object_08AF1068_1> x)) {
    {
        GT_FRAME(0x10u);
        if (func_08AF2A98(game, x) != 0u) (void)set_up_render_state(game);
        (void)Class_08CD70B0_apply_keyed_record_to_target(game, self, x);
    }
    reset_current_pending_object(game);
}

// func_08AF2640(this) -> erase_word_range_3(this + 4, the words at +0x4 and +0x8).
GT_FUNCTION(0x08AF2640u, func_08AF2640, Void, (Game &game, Ptr<Object_08AF2640> self)) {
    erase_word_range_3(game, address_of(self->word_range), self->word_range.f0, self->word_range.end);
}

GT_FUNCTION(0x08AF26A8u, func_08AF26A8, Void, (Game &)) {
}

GT_FUNCTION(0x08AF26C0u, func_08AF26C0, Void, (Game &game, Ptr<Object_08AF1068_1> self, float f0)) {
    const Ptr<Object_08AF26C0_object> object = pointer_cast<Object_08AF26C0_object>(self->state);
    object->f50 = f0;
}

GT_FUNCTION(0x08AF26CCu, func_08AF26CC, Word, (Game &game, Ptr<Object_08AF26CC> self)) {
    const Ptr<Object_08AF26CC_inner> inner = self->f0;
    return inner->f54;
}

GT_FUNCTION(0x08AF26D8u, func_08AF26D8, Word, (Game &game, Ptr<Object_08AF26D8> self, u32 value)) {
    const Ptr<Object_08AF26D8_result> result = self->f0;
    result->f54 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x08AF26E4u, func_08AF26E4, Word, (Game &game, Ptr<Object_08AF26E4> self)) {
    return self->f0->f10;
}

// get_active_object_vector() -> func_08AF1430(the active object), or 0 when there is none.
GT_FUNCTION(0x08AF26F0u, get_active_object_vector, Word, (Game &game, u32 self)) {
    u32 active;
    {
        GT_FRAME(0x10u);
        active = func_08AF26E4(game, self);
    }
    if (active != 0u) {
        return func_08AF1430(game, active);
    }
    return 0u;
}

GT_FUNCTION(0x08AF27B4u, func_08AF27B4, Word, (Game &game, Ptr<Object_08AF27B4> self)) {
    return self->f0->f10;
}

// query_found_object() -> func_08AF1298(func_08AF27B4()), or 0 when there is no object.
GT_FUNCTION(0x08AF27C0u, query_found_object, Word, (Game &game, Ptr<Object_0889BAB0_1> self)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08AF27B4(game, pointer_cast<Object_08AF27B4>(self));
    }
    if (object != 0u) {
        return func_08AF1298(game, object);
    }
    return 0u;
}

// 0x08AF27F4 (self = object): 0x08AF27B4(self) gives an object whose word +4 has the answer at +0x2B8 via 0x08AF1280;
// a null answer gives v0 = 0.
GT_FUNCTION(0x08AF27F4u, get_found_object_value, Word, (Game &game, u32 self)) {
    u32 found;
    {
        GT_FRAME(0x10u);
        found = func_08AF27B4(game, self);
    }
    if (found == 0u) {
        return 0u;
    }
    return func_08AF1280(game, found);
}

GT_FUNCTION(0x08AF2828u, func_08AF2828, Void, (Game &game, Ptr<Object_08AF1524_1> self, u32 value)) {
    const Ptr<Object_08AF1524_result> inner = self->inner;
    inner->f10 = value;
}

GT_FUNCTION(0x08AF2834u, func_08AF2834, Word, (Game &game, Ptr<Object_08AF2834> self)) {
    return self->f0->f0;
}

GT_FUNCTION(0x08AF2840u, func_08AF2840, Word, (Game &game, Ptr<Object_08AF2840> self)) {
    return self->f0->f4;
}

GT_FUNCTION(0x08AF284Cu, func_08AF284C, Void, (Game &game, Ptr<Object_0889973C_1> graphics, u32 value)) {
    const Ptr<Object_08AF284C_object> object = graphics->f0;
    object->f0 = value;
}

GT_FUNCTION(0x08AF2858u, func_08AF2858, Void, (Game &game, Ptr<Object_0889973C_1> graphics, u32 value)) {
    const Ptr<Object_08AF284C_object> object = graphics->f0;
    object->f4 = value;
}

GT_FUNCTION(0x08AF28F4u, func_08AF28F4, Word, (Game &game, Ptr<Object_08AF28F4> self)) {
    return self->f0->f8;
}

GT_FUNCTION(0x08AF2900u, func_08AF2900, Word, (Game &game, Ptr<Object_08AF2900> self, u32 value)) {
    const Ptr<Object_08AF2900_result> inner = self->f0;
    inner->f8 = value;
    return self->f0;
}

GT_FUNCTION(0x08AF290Cu, func_08AF290C, Word, (Game &game, Ptr<Object_08AF290C> self)) {
    return self->f0->fC;
}

GT_FUNCTION(0x08AF2918u, func_08AF2918, Word, (Game &game, Ptr<Object_08AF2918> self, u32 value)) {
    const Ptr<Object_08AF2918_result> inner = self->f0;
    inner->fC = value;
    return self->f0;
}

GT_FUNCTION(0x08AF2924u, func_08AF2924, Word, (Game &game, Ptr<Object_08AF2924> self)) {
    return self->f0->f34;
}

GT_FUNCTION(0x08AF2930u, func_08AF2930, Void, (Game &game, Ptr<Object_0889973C_1> graphics, u32 value)) {
    const Ptr<Object_08AF284C_object> object = graphics->f0;
    object->f34 = value;
}

GT_FUNCTION(0x08AF293Cu, func_08AF293C, Word, (Game &game, Ptr<Object_08AF293C> self)) {
    return self->f0->f38;
}

GT_FUNCTION(0x08AF2948u, func_08AF2948, Void, (Game &game, Ptr<Object_08AF1524_1> self, u32 value)) {
    const Ptr<Object_08AF1524_result> inner = self->inner;
    inner->f38 = value;
}

GT_FUNCTION(0x08AF2954u, func_08AF2954, Word, (Game &game, Ptr<Object_08AF2954> self)) {
    return self->f0->f3C;
}

GT_FUNCTION(0x08AF2960u, func_08AF2960, Word, (Game &game, Ptr<Object_08AF1524_1> self, u32 value)) {
    const Ptr<Object_08AF1524_result> inner = self->inner;
    inner->f3C = value;
    return self->inner;
}

GT_FUNCTION(0x08AF296Cu, func_08AF296C, Word, (Game &game, Ptr<Object_08AF1068_1> self)) {
    return self->state + 64u;
}

// ---- 0x08AF2978: 0x08AF296C(*(self)), then tail-call 0x08AF10C4(that, a1) with the original $f12. ----
GT_FUNCTION(0x08AF2978u, append_weighted_value, Word, (Game &game, Ptr<Object_08909B30_1> self, u32 second, float f)) {
    const Ptr<Object_08AF1068_1> object = self->f0;
    u32 value;
    {
        GT_FRAME(0x20u);
        value = func_08AF296C(game, object);
    }
    return append_value_weight_pair(game, value, second, f);
}

GT_FUNCTION(0x08AF29B8u, func_08AF29B8, Void, (Game &game, Ptr<Object_08AF1068_1> self, u32 value)) {
    const Ptr<Object_08AF29B8_answer> answer = self->state;
    answer->f4C = static_cast<u8>(value);
}

GT_FUNCTION(0x08AF29C4u, func_08AF29C4, Word, (Game &game, Ptr<Object_08AF1068_1> self)) {
    const Ptr<Object_08AF29B8_answer> inner = self->state;
    return u8_at(game, inner + 76u);
}

GT_FUNCTION(0x08AF29D0u, func_08AF29D0, Word, (Game &game, Ptr<Object_08AF29D0> self)) {
    return self->f0->f14;
}

GT_FUNCTION(0x08AF29DCu, func_08AF29DC, Word, (Game &game, Ptr<Object_08AF29DC> self, u32 value)) {
    const Ptr<Object_08AF29DC_result> inner = self->f0;
    inner->f14 = value;
    return self->f0;
}

GT_FUNCTION(0x08AF29E8u, func_08AF29E8, Float, (Game &game, Ptr<Object_08AF29E8> self)) {
    return self->f0->f18;
}

GT_FUNCTION(0x08AF29F4u, func_08AF29F4, Word, (Game &game, Ptr<Object_08AF29F4> self, float value)) {
    const Ptr<Object_08AF29F4_result> inner = self->inner;
    inner->f18 = value;
    return self->inner;
}

GT_FUNCTION(0x08AF2A00u, func_08AF2A00, Float, (Game &game, Ptr<Object_08AF2A00> self)) {
    return self->f0->f1C;
}

GT_FUNCTION(0x08AF2A0Cu, func_08AF2A0C, Word, (Game &game, Ptr<Object_08AF2A0C> self, float value)) {
    const Ptr<Object_08AF2A0C_result> inner = self->inner;
    inner->f1C = value;
    return self->inner;
}

GT_FUNCTION(0x08AF2A18u, func_08AF2A18, Float, (Game &game, Ptr<Object_08AF2A18> self)) {
    return self->f0->f20;
}

GT_FUNCTION(0x08AF2A24u, func_08AF2A24, Word, (Game &game, Ptr<Object_08AF2A24> self, float value)) {
    const Ptr<Object_08AF2A24_result> inner = self->inner;
    inner->f20 = value;
    return self->inner;
}

GT_FUNCTION(0x08AF2A30u, func_08AF2A30, Word, (Game &game, Ptr<Object_08AF2A30> self)) {
    return self->f0->f24;
}

GT_FUNCTION(0x08AF2A3Cu, func_08AF2A3C, Word, (Game &game, Ptr<Object_08AF2A3C> self, u32 value)) {
    const Ptr<Object_08AF2A3C_result> inner = self->inner;
    inner->f24 = value;
    return self->inner;
}

// Copies three floats of the object behind a0 into three outputs.
GT_FUNCTION(0x08AF2A48u, get_three_floats_3, Void, (Game &game, Ptr<Object_08AF2A48> self, Ptr<Object_08AF2A48_1> out_x, Ptr<Object_08AF2A48_2> out_y, Ptr<float> out_z)) {
    out_x->x = self->f0->f28;
    out_y->y = self->f0->f2C;
    const Ptr<Object_08AF2A48_object> object = self->f0;
    const float z = object->z;
    *out_z = z;
}

// set_held_three_floats with other constants:
GT_FUNCTION(0x08AF2A70u, set_three_floats_3, Word, (Game &game, Ptr<Object_08AF2A70> self, float x, float y, float z)) {
    const Ptr<Object_08AF2A70_result> holder = self->f0;
    holder->x = x;
    holder->y = y;
    holder->z = z;
    return holder;
}

GT_FUNCTION(0x08AF2A8Cu, func_08AF2A8C, Word, (Game &game, Ptr<Object_08AF2A8C> self, u32 value)) {
    const Ptr<Object_08AF2A8C_result> result = self->f0;
    result->f55 = static_cast<u8>(value);
    return result;
}

GT_FUNCTION(0x08AF2A98u, func_08AF2A98, Word, (Game &game, Ptr<Object_08AF1068_1> self)) {
    const Ptr<Object_08AF29B8_answer> inner = self->state;
    return u8_at(game, inner + 85u);
}

GT_FUNCTION(0x08AF2AA4u, func_08AF2AA4, Float, (Game &game, Ptr<Object_08AF2AA4> self)) {
    return self->f0->f58;
}

GT_FUNCTION(0x08AF2AB0u, func_08AF2AB0, Word, (Game &game, Ptr<Object_08AF2AB0> self, float value)) {
    const Ptr<Object_08AF2AB0_result> inner = self->f0;
    inner->f58 = value;
    return self->f0;
}

GT_FUNCTION(0x08AF2ABCu, func_08AF2ABC, Float, (Game &game, Ptr<Object_08AF2ABC> self)) {
    return self->f0->f5C;
}

GT_FUNCTION(0x08AF2AC8u, func_08AF2AC8, Word, (Game &game, Ptr<Object_08AF2AC8> self, float value)) {
    const Ptr<Object_08AF2AC8_result> inner = self->f0;
    inner->f5C = value;
    return self->f0;
}

GT_FUNCTION(0x08AF2AD4u, func_08AF2AD4, Float, (Game &game, Ptr<Object_08AF2AD4> self)) {
    return self->f0->f60;
}

GT_FUNCTION(0x08AF2AE0u, func_08AF2AE0, Word, (Game &game, Ptr<Object_08AF2AE0> self, float value)) {
    const Ptr<Object_08AF2AE0_result> inner = self->f0;
    inner->f60 = value;
    return self->f0;
}

GT_FUNCTION(0x08AF2B64u, func_08AF2B64, Float, (Game &game, Ptr<Object_0889BAB0_1> scene)) {
    const Ptr<Object_08AF2B64_object> object = scene->f0;
    return object->f50;
}

// Resets the state block behind the object.
GT_FUNCTION(0x08AF2B9Cu, reset_state_block_defaults, Word, (Game &game, Ptr<Object_08AF2B9C> self, u32 first, u32 second)) {
    const Ptr<Object_08AF2B9C_result> state = self->state;
    state->f18 = 0.5f;
    state->f0 = first;
    state->f4 = second;
    state->f5C = 1.0f;
    state->f60 = 2000.0f;
    state->f4C = 1u;
    state->fA4 = 0u;
    state->f8 = 0u;
    state->fC = 0u;
    state->f10 = 0u;
    state->f14 = 0u;
    state->f1C = 0u;
    state->f20 = 0u;
    state->f24 = 0u;
    state->f34 = 0u;
    state->f55 = 1u;
    state->f58 = 1.0f;
    state->f38 = 0u;
    state->f3C = 0u;
    return state;
}

// reset_track_state(this, source, b): resets the +0x0 track state — gain 0.5, scale 1, length 2000, flags +0x4C /
// +0x55 set, the rest cleared — taking +0x0 / +0x4 from source's +0x8 / +0xC; then +0x8 = source, +0xC = b.
GT_FUNCTION(0x08AF2C0Cu, reset_track_state, Void, (Game &game, Ptr<Object_08AF1068_1> self, Ptr<Object_0890B92C_1> source, u32 value)) {
    const Ptr<Object_08AF29B8_answer> state = self->state;
    const u32 one = std::bit_cast<u32>(1.0f);
    const u32 first = source != 0u ? u32(source->f8) : 0u;
    const u32 second = source != 0u ? u32(source->fC) : 0u;
    state->f18 = std::bit_cast<u32>(0.5f);
    state->f0 = first;
    state->f4 = second;
    state->f5C = one;
    state->f60 = std::bit_cast<u32>(2000.0f);
    state->f4C = 1u;
    for (const u32 at : {8u, 12u, 16u, 20u, 28u, 32u, 36u, 52u}) put(game, state + at, 0u);
    state->f55 = 1u;
    state->f58 = one;
    for (const u32 at : {56u, 60u, 164u}) put(game, state + at, 0u);
    state->fC = value;
    state->source = source;
}

// 0x08AF2CF4: *this = a1; r = 0x08AF296C(a1); tail call 0x08BD3210(r, r[0], r[1]).
GT_FUNCTION(0x08AF2CF4u, bind_target_and_clear_elements, Word, (Game &game, Ptr<Object_08AF2CF4> self, Ptr<Object_08AF1068_1> value)) {
    GT_FRAME(0x10u);
    self->target = value;
    const Ptr<Object_08AF2CF4_result> result = func_08AF296C(game, value);
    const u32 first = result->f0;
    const u32 second = result->f4;
    frame.close();
    return erase_8byte_element_range(game, pointer_cast<Object_08BD3210>(result), first, second);
}

// Class_08CD7138_construct(out = a0, first = a1, second = a2): a 0xA8-byte block (0x08B62344) taking (first, second) at +0/+4,
// 0.5f at +0x18, 2000.0f at +0x60, 1.0f at +0x50/+0x58/+0x5C, bytes 1 at +0x4C/+0x54/+0x55 and its words zeroed,
// stored at *out; the static 0x08D77288 (vtable 0x08CD7138) behind the guard 0x08D77280 goes at out + 4.
GT_FUNCTION(0x08AF2D98u, Class_08CD7138_construct, Word, (Game &game, Ptr<Object_08AF2D98> out, u32 first, u32 second)) {
    constexpr u32 kGuard = &g_08D77280;
    constexpr u32 kStatic = &g_08D77288;
    GT_FRAME(0x20u);
    const Ptr<Object_08AF2D98_block> block = static_cast<u32>(operator_new(game, 0xA8u));
    block->f0 = first;
    block->f4 = second;
    block->f8 = 0u;
    block->fC = 0u;
    block->f10 = 0u;
    block->f14 = 0u;
    block->f18 = 0.5f;
    block->f1C = 0u;
    block->f20 = 0u;
    block->f24 = 0u;
    block->f28 = 0u;
    block->f2C = 0u;
    block->f30 = 0u;
    block->f34 = 0u;
    block->f38 = 0u;
    block->f3C = 0u;
    block->f40 = 0u;
    block->f44 = 0u;
    block->f48 = 0u;
    block->f4C = 1u;
    block->f50 = 1.0f;
    block->f54 = 1u;
    block->f55 = 1u;
    block->f58 = 1.0f;
    block->f5C = 1.0f;
    block->f60 = 2000.0f;
    block->fA4 = 0u;
    out->block = block;
    const s32 guard_byte = s8_at(game, kGuard);
    u32 result = static_cast<u32>(guard_byte);
    if (guard_byte == 0) {
        const u32 granted = static_cast<u32>(cxa_guard_acquire(game, kGuard)); result = granted;
        if (granted != 0u) {
            put(game, kStatic, methods_08CD7138);
            result = static_cast<u32>(cxa_guard_release(game, kGuard));
        }
    }
    out->kind = kStatic;
    return result;
}

GT_FUNCTION(0x08AF3084u, Class_08CD7168_get_adjusted_projection_matrix, Word, (Game &game, Ptr<u32> out, Ptr<Object_08AF3084_1> record)) {
    constexpr float kHalfDegreesToRadians = std::bit_cast<float>(0x3C0EFA35u);
    GT_FRAME(0x60u);
    Ptr<Object_08AF3084_object> object = record->primary_object;
    if (object == 0u) object = record->fallback_object;
    if (object == 0u) {
        (void)Class_08CD7240_get_source_projection_matrix(game, out, record);
        return out;
    }
    call_pointer(game, object->method_table->f8, {frame.at(0u), object});
    const float angle = record->angle;
    float scale = record->y;
    if (!(angle == 0.0f)) {
        const float root = compute_tangent_2(game, hot::psp_mul(angle, kHalfDegreesToRadians));
        scale = hot::psp_mul(scale, hot::psp_mul(root, float_at(game, frame.at(0x14u))));
    }
    const float negated = std::bit_cast<float>(bits(record->x) ^ 0x80000000u);
    const float shift = hot::psp_mul(negated / scale, float_at(game, frame.at(0u)));
    const float second = record->f18;
    put_float(game, frame.at(0x24u), float_at(game, frame.at(0x24u)) + (second + second));
    put_float(game, frame.at(0x20u), float_at(game, frame.at(0x20u)) + shift);
    (void)copy_matrix4_vfpu(game, out, frame.at(0u));
    return out;
}

// Class_08CD71A8_build_offset_projection_matrix(out, source) -> out: the matrix the source's object (+0x4, else +0x8) builds (virtual +0x8)
// with its translation moved by twice (+0xC + +0x14 m00, +0x10 + +0x18 m11), copied by copy_matrix4_vfpu;
// Class_08CD7240_get_source_projection_matrix(out, source) without an object.
GT_FUNCTION(0x08AF3170u, Class_08CD71A8_build_offset_projection_matrix, Word, (Game &game, Ptr<u32> out, Ptr<Object_08AF3084_1> source)) {
    GT_FRAME(0x50u);
    Ptr<Object_08AF3084_object> object = source->primary_object;
    if (object == 0u) object = source->fallback_object;
    if (object == 0u) {
        (void)Class_08CD7240_get_source_projection_matrix(game, out, source);
        return out;
    }
    call_pointer(game, object->method_table->f8, {frame.at(0u), object});
    const float x = source->x + hot::psp_mul(source->angle, float_at(game, frame.at(0u)));
    const float y = source->y + hot::psp_mul(source->f18, float_at(game, frame.at(20u)));
    put(game, frame.at(32u), std::bit_cast<u32>(float_at(game, frame.at(32u)) + (x + x)));
    put(game, frame.at(36u), std::bit_cast<u32>(float_at(game, frame.at(36u)) + (y + y)));
    (void)copy_matrix4_vfpu(game, out, frame.at(0u));
    return out;
}

GT_FUNCTION(0x08AF32A8u, Class_08CD71E8_get_view_matrix, Word, (Game &game, Ptr<u32> self, u32 object)) {
    GT_FRAME(0x10u);
    copy_matrix4_vfpu(game, self, object + 0x60u);
    return self;
}

GT_FUNCTION(0x08AF32D4u, Class_08CD71E8_get_projection_matrix, Word, (Game &game, Ptr<u32> self, u32 object)) {
    GT_FRAME(0x10u);
    copy_matrix4_vfpu(game, self, object + 0x20u);
    return self;
}

// Fills the output matrix from a source (copy through its virtual, or scale a measured one) and returns it.
GT_FUNCTION(0x08AF3E48u, Class_08CD7200_build_scaled_projection_matrix, Word, (Game &game, Ptr<u32> out, Ptr<Object_08AF3084_1> source)) {
    GT_FRAME(0x90u);
    Ptr<Object_08AF3084_object> object = source->primary_object;
    if (object == 0u && source->fallback_object == 0u) {
        Class_08CD7240_get_source_projection_matrix(game, out, source);
        return out;
    }
    if (source->x == 0.0f && source->y == 1.0f) {
        if (object == 0u) object = source->fallback_object;
        call_pointer(game, object->method_table->f8, {out, object, object});
        return out;
    }
    if (object == 0u) object = source->fallback_object;
    call_pointer(game, object->method_table->f8, {frame.at(0x0u), object, object});
    const float wanted = source->x;
    const float height = float_at(game, frame.at(0x14u));
    const float width = float_at(game, frame.at(0x0u));
    const float aspect = height / width;
    const float scale_y = source->y;
    float scale_x = 1.0f;
    if (!(wanted == 0.0f)) scale_x = aspect / wanted;
    scale_x = hot::psp_mul(scale_x, scale_y);
    put_float(game, frame.at(0x40u), scale_x);
    put_float(game, frame.at(0x54u), scale_y);
    put_float(game, frame.at(0x7Cu), 1.0f);
    put(game, frame.at(0x50u), 0u);
    put(game, frame.at(0x60u), 0u);
    put(game, frame.at(0x70u), 0u);
    put(game, frame.at(0x44u), 0u);
    put(game, frame.at(0x64u), 0u);
    put(game, frame.at(0x74u), 0u);
    put(game, frame.at(0x48u), 0u);
    put(game, frame.at(0x58u), 0u);
    put_float(game, frame.at(0x68u), 1.0f);
    put(game, frame.at(0x78u), 0u);
    put(game, frame.at(0x4Cu), 0u);
    put(game, frame.at(0x5Cu), 0u);
    put(game, frame.at(0x6Cu), 0u);
    func_08B4E9D4(game, frame.at(0x0u), frame.at(0x40u));
    copy_matrix4_vfpu(game, out, frame.at(0x0u));
    return out;
}

// Class_08CD7240_get_first_matrix(value) -> value, after render::get_matrix(0, value, 0, 0).
GT_FUNCTION(0x08AF3FA0u, Class_08CD7240_get_first_matrix, Word, (Game &game, Ptr<u32> value)) {
    GT_FRAME(0x10u);
    (void)render::get_matrix(game, 0u, value, 0u, 0u);
    return value;
}

// Class_08CD7240_get_second_matrix(value) -> value, after render::get_matrix(1, value, 0, 0).
GT_FUNCTION(0x08AF3FD8u, Class_08CD7240_get_second_matrix, Word, (Game &game, Ptr<u32> value)) {
    GT_FRAME(0x10u);
    (void)render::get_matrix(game, 1u, value, 0u, 0u);
    return value;
}

} // namespace gt::game
