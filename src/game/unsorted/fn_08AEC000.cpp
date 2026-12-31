// Functions from 08AEC000 on, in address order.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/globals/08D42.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/threads.hpp"
#include "gt/sound/echo.hpp"
#include "gt/sound/voices.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Global swaps: func_08AEC01C (0x08D41AD0 + 0x98 is the word), func_08AD9748 (0x08CDFB38), func_08AD9738
// (0x08CDFB34): the word becomes the argument, the old one is returned.
GT_FUNCTION(0x08AEC01Cu, func_08AEC01C, Word, (Game &game, u32 value)) {
    Ptr<Object_08AEC01C_slot> slot = &g_callback_slot;
    const u32 result = slot->f0;
    slot->f0 = value;
    return result;
}

// 0x08AEC61C: platform::wait_semaphore(the word at 0x08D41AD0 + 0x49C, 1, 0), then every 0x6C-byte record of the table at +0x4B0 (count at +0x4B4)
// whose word at +4 is non-zero has the words +4 + 4k copied to +0x38 + 4k for the set bits k = 1..12 of that flag word, the flag
// word or-ed into +0x38 and +4 cleared; platform::signal_semaphore(the same word, 1) ends it and v0 = the word at +0x4BC.
GT_FUNCTION(0x08AEC61Cu, apply_pending_record_changes, Word, (Game &game)) {
    constexpr u32 kTable = &g_08D41AD0;
    GT_FRAME(0x10u);
    platform::wait_semaphore(game, word(game, kTable + 0x49Cu), 1, 0u);
    if (static_cast<s32>(word(game, kTable + 0x4B4u)) > 0) {
        s32 index = 0;
        u32 offset = 0u;
        do {
            const Ptr<Object_08AEC61C_record> record = word(game, kTable + 0x4B0u) + offset;
            const u32 flags = record->flags;
            if (flags != 0u) {
                const Ptr<u32> pending = address_of(record->flags);
                const Ptr<u32> target = address_of(record->f38);
                for (u32 bit = 1u; bit < 13u; ++bit) {
                    if (((flags >> bit) & 1u) != 0u) target[bit] = pending[bit];
                }
                *target |= flags;
                *pending = 0u;
            }
            ++index;
            offset += 0x6Cu;
        } while (index < static_cast<s32>(word(game, kTable + 0x4B4u)));
    }
    const u32 result = word(game, kTable + 0x4BCu);
    platform::signal_semaphore(game, word(game, kTable + 0x49Cu), 1);
    return result;
}

// Tears down the global record table: disposes each active record, frees the record array and its index slot.
GT_FUNCTION(0x08AECD60u, destroy_record_table, Void, (Game &game)) {
    GT_FRAME(0x20u);
    constexpr u32 kTable = &g_08D41AD0;
    if (word(game, kTable + 0x464u) == 0u) return;
    if (static_cast<s32>(word(game, kTable + 0x47Cu)) > 0) {
        u32 offset = 0u;
        s32 done = 0;
        do {
            const Ptr<Object_08AEC6F8> record = word(game, kTable + 0x478u) + offset;
            ++done;
            offset += 0x60B0u;
            if (static_cast<s32>(record->f14) >= 0) {
                record->f10 = 0u;
                platform::signal_semaphore(game, record->stream_semaphore, 1);
                platform::wait_thread_end(game, record->f14, 0u);
                platform::delete_thread(game, record->f14);
                record->f14 = 0xFFFFFFFFu;
            }
            release_atrac_id_2(game, record);
            cancel_requests_by_key(game, record->key);
            const u32 value = record->f2C;
            if (static_cast<s32>(value) >= 0) {
                replace_queued_request(game, record->key, record->f20, value);
                record->f3F = 0u;
                record->f2C = 0xFFFFFFFFu;
            }
            const u32 first = record->write_semaphore;
            if (static_cast<s32>(first) >= 0) {
                platform::delete_semaphore(game, first);
                record->write_semaphore = 0xFFFFFFFFu;
            }
            const u32 second = record->stream_semaphore;
            if (static_cast<s32>(second) >= 0) {
                platform::delete_semaphore(game, second);
                record->stream_semaphore = 0xFFFFFFFFu;
            }
        } while (done < static_cast<s32>(word(game, kTable + 0x47Cu)));
    }
    const u32 records = word(game, kTable + 0x478u);
    if (records != 0u) {
        call_hook_if_non_null(game, records);
        put(game, kTable + 0x478u, 0u);
    }
    const u32 index = word(game, kTable + 0x474u);
    if (static_cast<s32>(index) >= 0) {
        platform::delete_semaphore(game, index);
        put(game, kTable + 0x474u, 0xFFFFFFFFu);
    }
}

GT_FUNCTION(0x08AECEBCu, func_08AECEBC, Word, (Game &game, Ptr<Object_08AEC6F8> self)) {
    const u32 value = self->filled_count;
    return self->ring_size - value;
}

GT_FUNCTION(0x08AECF9Cu, func_08AECF9C, Word, (Game &game, Ptr<Object_08AECF9C> self)) {
    return self->filled_count;
}

GT_FUNCTION(0x08AECFD4u, func_08AECFD4, Word, (Game &game, Ptr<Object_08AECF9C> channel)) {
    const u32 value = channel->read_position;
    return channel + value + 0x20A0u;
}

// Takes the first free 0x60B0-byte entry (byte +0x38 clear) of the 0x08D41AD0 table, initialises it from the arguments and the
// mode's flag pair (the ninth argument, on the stack, is a source handle; negative: the entry's own buffer) and answers its +4 word.
// An unknown mode or a full table reports through 0x08AD83B8 and answers -1.
GT_FUNCTION(0x08AED688u, open_channel_entry, Word, (Game &game, u32 owner, u32 kind, u32 mode, u32 slot, u32 arg20, u32 arg24, u32 arg28, u32 arg3e)) {
    Frame frame(game, 0x40u);
    const u32 source = word(game, frame.at(0x40u));
    // The report's fifth argument is the mode for an unknown one; a full table leaves the function's own there.
    const auto fail = [&](u32 line, u32 message, u32 detail) {
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C91F50, line, message, detail, arg24, arg28, arg3e);
        }
        return 0xFFFFFFFFu;
    };
    u32 flags;
    u32 extra;
    if (mode == 0x34u || mode == 0x42u || mode == 0x69u || mode == 0x84u) {
        flags = 0x1001u;
        extra = 0x2000u;
    } else if (mode == 0x20u || mode == 0x30u || mode == 0x40u || mode == 0x60u || mode == 0x80u || mode == 0xA0u ||
               mode == 0xC0u || mode == 0x100u || mode == 0x140u || mode == 0x160u) {
        flags = 0x1000u;
        extra = 0x4000u;
    } else {
        return fail(0x968u, text_08C92304, mode);
    }
    put(game, frame.at(0u), flags);
    put(game, frame.at(4u), extra);
    const u32 count = g_channel_entry_count;
    if (signed_of(count) <= 0) return fail(0x975u, text_08C92320, arg20);
    Ptr<Object_08AED688_entry> entry = g_channel_entry_base;
    Ptr<Object_08AED688_entry> found = 0u;
    for (u32 index = 0u; index < count; ++index) {
        const u32 occupied = entry->occupied;
        found = entry;
        ++entry;
        if (occupied == 0u) break;
        if (index + 1u == count) return fail(0x975u, text_08C92320, arg20);
    }
    found->owner = owner;
    get_entry_fields(game, owner, 0u, 0u, 0u, 0u, address_of(found->fC), arg28, arg3e);
    found->f20 = arg20;
    found->f24 = arg24;
    found->f28 = arg28;
    found->occupied = 0u;
    found->frame_word0 = word(game, frame.at(0u));
    found->mode = mode;
    found->slot = slot;
    found->kind = kind;
    found->f3E = arg3e;
    found->f42 = 0x1000u;
    found->f2C = 0xFFFFFFFFu;
    found->f34 = 0xFFu;
    found->f37 = 0u;
    found->f39 = 0u;
    found->f3A = 0u;
    found->f3B = 0u;
    found->f3C = 0u;
    found->f3D = 0u;
    found->f40 = 0x1000u;
    if (signed_of(source) < 0) {
        found->aligned_pointer = (found + 0x83u) & ~0x3Fu;
        found->f2088 = 0x2000u;
        found->f208C = 0xFFFFFFFFu;
    } else {
        add_entry_reference(game, source);
        found->f208C = source;
        align_buffer_range(game, source, 0x40u, 0x40u);
        const u32 first = get_buffer_base(game, source);
        found->aligned_pointer = first;
        const u32 second = get_buffer_size(game, source);
        found->f2088 = second;
    }
    found->f209C = 0u;
    found->frame_word1 = word(game, frame.at(4u));
    found->f60A8 = 0u;
    found->f60AC = 0u;
    found->f60A4 = 0x1000u;
    found->occupied = 1u;
    found->f2090 = 0u;
    found->f2094 = 0u;
    found->f60A6 = 0u;
    platform::signal_semaphore(game, found->f18, 1);
    return found->f4;
}

GT_FUNCTION(0x08AEDAC4u, mark_available_record_active, Void, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_08AEDA20_result> found = get_available_record(game, index, text_08C92350);
        if (found != 0u) {
            found->in_use = 1u;
        }
    }
}

// 0x08AEDAF4: for i in [0, table.count): if 0x08AEDA20(i, 0) != 0 then 0x08AEDAC4(i). v0 = 0 at the end.
// count = word(0x08D41AD0 + 0x47C); none when count <= 0 (v0 = the table address then).
GT_FUNCTION(0x08AEDAF4u, process_available_records, Word, (Game &game, u32, u32, u32, u32, u32, u32, u32, u32)) {
    constexpr Ptr<Object_08AEDAF4_result> table = pointer_cast<Object_08AEDAF4_result>(&g_08D41AD0);
    GT_FRAME(0x10u);
    const s32 count = static_cast<s32>(table->record_count);
    if (count <= 0) {
        return table;
    }
    u32 index = 0u;
    s32 limit = count;
    do {
        const u32 current = index;
        const Ptr<Object_08AEDA20_result> found = get_available_record(game, current, 0u);
        index = current + 1u;
        if (found != 0u) {
            mark_available_record_active(game, current);
        }
        limit = static_cast<s32>(table->record_count);
    } while (static_cast<s32>(index) < limit);
    return 0u;
}

// 0x08AEDC78 (index = ?, v0 = a flag word): 0x08AEDA20(index, 0) gives an object (none: 0). Its byte +0x38 must be set and its byte +0x3A clear (else 0);
// then the signed bytes +0x39, +0x3B, +0x3C and +0x3D build the answer: bit 0 always, bit 1 when +0x39 is set, bit 2 when +0x3B is set, bit 4 when
// +0x3C is set and +0x39 clear, bit 5 when +0x3D is set.
GT_FUNCTION(0x08AEDC78u, get_record_state_flags, Word, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AEDA20_result> found = get_available_record(game, index, 0u);
    u32 flags = 0u;
    if (found != 0u && found->f38 != 0u) {
        if (found->in_use != 0u) {
            return 0u;
        }
        const u32 first = static_cast<u32>(static_cast<s32>(static_cast<s8>(found->f39)));
        flags = first != 0u ? 0x3u : 0x1u;
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(found->option))) != 0u) flags |= 0x4u;
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(found->f3C))) != 0u && first == 0u) flags |= 0x10u;
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(found->f3D))) != 0u) flags |= 0x20u;
    }
    return flags;
}

GT_FUNCTION(0x08AEE130u, func_08AEE130, Word, (Game &game, u32 value)) {
    Ptr<Object_08AEE130_slot> slot = &g_slot;
    const u32 result = slot->f0;
    slot->f0 = value;
    return result;
}

GT_FUNCTION(0x08AEE5F0u, func_08AEE5F0, Void, (Game &game, u32 value)) {
    g_08D42004 = value;
}

GT_FUNCTION(0x08AEE5FCu, func_08AEE5FC, Word, (Game &game)) {
    return g_08D42004;
}

// 0x08AEE608: waits until platform::umd_get_drive_stat's bit 0x20 is set, answering 1 then (naming the assert sites at 0x08C924C4 /
// 0x08C924D4 with the flag at 0x08CDFB3C), and answers 0 when 0x08AD9E64 says so in between; platform::delay_thread waits 0xC350.
GT_FUNCTION(0x08AEE608u, wait_for_disc_ready, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if ((platform::umd_get_drive_stat(game) & 0x20u) != 0u) {
        return 1u;
    }
    if ((g_log_flags->flags & 1u) != 0u)
        log_formatted_message(game, g_logger->log_handle, text_08C91F50, 0xBCBu, text_08C924D4);
    for (;;) {
        if ((platform::umd_get_drive_stat(game) & 0x20u) != 0u) {
            if ((g_log_flags->flags & 1u) != 0u)
                log_formatted_message(game, g_logger->log_handle, text_08C91F50, 0xBD4u, text_08C924C4);
            return 1u;
        }
        if (func_08AD9E64(game) != 0u) {
            return 0u;
        }
        platform::delay_thread(game, 0xC350u);
    }
}

// 0x08AEE8C0: a non-negative a1 goes to platform::close and its result is returned; a negative result (or a negative a1, which returns at once)
// is the assert path: when the low bit of the word at 0x08CDFB3C is set, 0x08AD83B8(word at 0x08CDFB40, 0x08C91F50, 0xC0C, 0x08C924F8, a1) runs.
// v0 is 0x08CE0000 when that path does not call.
GT_FUNCTION(0x08AEE8C0u, close_file_with_error_log, Void, (Game &game, Ptr<Object_08838DA8_1>, u32 value)) {
    GT_FRAME(0x10u);
    if (static_cast<s32>(value) < 0) return;
    const s32 result = platform::close(game, value);
    if (result >= 0) return;
    if ((g_log_flags->flags & 1u) != 0u) {
        log_formatted_message(game, g_logger->log_handle, text_08C91F50, 0xC0Cu, text_08C924F8, value);
    }
}

// A worker thread's loop: waits for a request, takes it from the queue, runs it and signals the requester.
GT_FUNCTION(0x08AEEB08u, run_file_request_worker, Word, (Game &game)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AEEB08_self> self = pointer_cast<Object_08AEEB08_self>(&g_08D41AD0);
    for (;;) {
        platform::wait_semaphore(game, self->wait_semaphore_1, 1, 0u);
        if (self->f4E8 == 0u) break;
        platform::wait_semaphore(game, self->wait_semaphore_2, 1, 0u);
        const u32 index = self->index;
        const Ptr<Object_08AEEB08_base> base = self->base;
        const u32 size = self->f504;
        const Ptr<Object_08AEEB08_base> entry = (index << 5) + base;
        const s32 next = static_cast<s32>(index + 1u);
        for (u32 i = 0u; i < 8u; ++i) self->f514[i] = entry->f0[i];
        s32 wrapped = next;
        if (size != 0u) wrapped = (size == 0xFFFFFFFFu) ? 0 : next % static_cast<s32>(size);
        const u32 pending = self->pending;
        const u32 lock = self->wait_semaphore_2;
        self->index = static_cast<u32>(wrapped);
        self->pending = pending - 1u;
        platform::signal_semaphore(game, lock, 1);
        platform::signal_semaphore(game, self->signal_semaphore, 1);
        const s32 command = static_cast<s32>(self->f514[1u]);
        if (command == 1) {
            close_file_with_error_log(game, self->f514[2u], self->f520.handle);
        } else if (command == 0) {
            open_file_with_retry(game, self->f514[2u], self->f520.handle, self->f524, address_of(self->state));
        } else if (command == 2) {
            read_file_with_retry_2(game, self->f514[2u], address_of(self->f520), self->f524, self->f528, self->f52C, address_of(self->state));
        }
        platform::wait_semaphore(game, self->wait_semaphore_2, 1, 0u);
        const u32 again = self->wait_semaphore_2;
        const u32 slot = self->f514[0u];
        self->f514[0u] = 0xFFFFFFFFu;
        const u32 bit = 1u << (slot & 31u);
        self->f514[1u] = 0xFFFFFFFFu;
        platform::signal_semaphore(game, again, 1);
        platform::set_event_flag(game, self->f4FC, bit);
    }
    if ((g_log_flags->flags & 4u) != 0u) {
        const u32 thread = platform::get_thread_stack_free_size(game, 0);
        print_formatted_message(game, text_08C92538, thread, u32(self->f4E4));
    }
    return 0u;
}

// 0x08AEEE1C (a0-available_out): the arguments are shifted (a2 -> available_out, a1 -> a2, a1 = 0, t0 = available_out, t1 = t2 = 0) and push_queue_request
// runs with a 0x10 frame; v0 = its result.
GT_FUNCTION(0x08AEEE1Cu, push_type_zero_request, Void, (Game &game, u32 a0, Ptr<u8> second, u32 third, Ptr<Object_08AEEE1C_3> available_out)) {
    GT_FRAME(0x10u);
    push_queue_request(game, a0, 0u, second, third, available_out, 0u, 0u);
}

// claim_entry_for_source(this, x) -> claim_table_entry in mode 1 (+0x0, +0x14, +0x4..+0x10, x) for a kind-1 source
// (+0x48) of 2 or 3 parts (+0x18), in mode 2 (+0x0, +0x14, -1, 0, 0, 0, x) for 4 parts of kind 1 or 2;
// -1 otherwise.
GT_FUNCTION(0x08AEF0FCu, claim_entry_for_source, Word, (Game &game, Ptr<Object_08AE70C0_4> self, u32 x)) {
    const u32 kind = self->kind_record->f0;
    const auto parts = static_cast<s32>(self->f18);
    GT_FRAME(0x10u);
    if (kind == 1u && parts >= 2 && parts < 4)
        return claim_table_entry(game, 1u, self->f0, self->f14, self->f4, self->f8, self->fC, self->f10, x);
    else if ((kind == 1u || kind == 2u) && parts == 4)
        return claim_table_entry(game, 2u, self->f0, self->f14, 0xFFFFFFFFu, 0u, 0u, 0u, x);
    else
        return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08AEF8E4u, get_record_word_pair, Word, (Game &game, u32 index, Ptr<Object_08AEF8E4_1> object, Ptr<Object_08AEF8E4_2> destination)) {
    constexpr u32 kTable = &g_08D41AD0;
    u32 found = 0u;
    if (static_cast<s32>(index) >= 0 && !(static_cast<s32>(word(game, kTable + 0xA0u) - 1u) < static_cast<s32>(index))) {
        const Ptr<Object_08AEF8E4_record> record = word(game, kTable + 0x9Cu) + index * 56u;
        found = 1u;
        object->f0 = record->f18;
        destination->f0 = record->f1C;
    }
    return found;
}

// 0x08AEF93C: 0x08AE9534: a `lw v0, 0x4540($v1)` getter of the word at 0x08D40A40.
GT_FUNCTION(0x08AEF93Cu, get_global_word, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return func_08AE9534(game);
}

// 0x08AEF958 (index = ?, f0 =): 0x08AEF8E4(index, sp, sp + 4) fills two words; f0 is 0.0 unless it returned non-zero and the first word is 1, in which
// case 0x08B842AC(sp + 4)'s word, shifted right 16 (arithmetic) and converted to float, is multiplied by the float at 0x08CB6158.
GT_FUNCTION(0x08AEF958u, get_record_envelope_height, Float, (Game &game, u32 index)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AEF8E4_1, local_0, 0u);
    GT_LOCAL(Object_08AEF8E4_2, local_4, 4u);
    const u32 found = get_record_word_pair(game, index, &local_0, &local_4);
    if (found != 0u && local_0.f0 == 1u) {
        const u32 scaled = sound::envelope_height(game, local_4.f0);
        const float unscaled_value = static_cast<float>(static_cast<s32>(scaled) >> 16);
        return hot::psp_mul(unscaled_value, g_record_envelope_scale);
    }
    return 0.0f;
}

// 0x08AEF9B0: 0x08AEF958 with the caller's argument registers untouched.
GT_FUNCTION(0x08AEF9B0u, get_record_envelope_height_2, Float, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    return get_record_envelope_height(game, index);
}

// 0x08AEFA40: 0x08AEF9CC with the caller's argument registers untouched.
GT_FUNCTION(0x08AEFA40u, get_record_table_value_2, Float, (Game &game, u32 index, u32 table)) {
    GT_FRAME(0x10u);
    return get_record_table_value(game, index, table);
}

// 0x08AEFA5C (index = ?, f0 =): 0x08AEF8E4(index, sp, sp + 4) fills two words; f0 is 0.0 unless it returned non-zero, in which case the signed half at
// 0x08D41AD0 + 0x3A4 + 2 * ((first << 5) + second) (first = sp + 0, second = sp + 4) is converted to float and multiplied by the float at
// 0x08CB6160.
GT_FUNCTION(0x08AEFA5Cu, get_record_scaled_value, Float, (Game &game, u32 index)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AEF8E4_1, local_0, 0u);
    GT_LOCAL(Object_08AEF8E4_2, local_4, 4u);
    const u32 found = get_record_word_pair(game, index, &local_0, &local_4);
    if (found != 0u) {
        const u32 first = local_0.f0;
        const u32 second = local_4.f0;
        const Ptr<Object_08AEFA5C_entry> entry = &g_08D41AD0 + ((first << 5) + second) * 2u;
        const float unscaled_value = static_cast<float>(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(entry->unscaled_value)))));
        return hot::psp_mul(unscaled_value, g_record_value_scale);
    }
    return 0.0f;
}

// get_record_scaled_value_2: a call that passes the caller's arguments through; v0 is its result.
GT_FUNCTION(0x08AEFABCu, get_record_scaled_value_2, Float, (Game &game, u32 index)) {
    GT_FRAME(0x10u);
    return get_record_scaled_value(game, index);
}

// Index of the active entry with the given id.
GT_FUNCTION(0x08AEFAD8u, find_active_entry_by_id, Word, (Game &game, u32 id)) {
    const Ptr<Object_08AEFAD8_manager> manager = pointer_cast<Object_08AEFAD8_manager>(&g_08D41AD0);
    const s32 count = static_cast<s32>(manager->entry_count);
    s32 found = -1;
    for (s32 i = 0; i < count; ++i) {
        const Ptr<Object_08AEFAD8_entry> entry = static_cast<u32>(i) * 0x60B0u + manager->entries;
        if (entry->f38 != 0u && entry->f8 == id) {
            found = i;
            break;
        }
    }
    return static_cast<u32>(found);
}

// apply_reverb_preset(-, selector = a1): the sound effect presets (the unit of sound::switch_echo and its siblings). A selector of 10 or more returns (v0 = 0); 0 switches the unit off (sound::switch_echo(1, 0), sound::set_echo_volume(0, 0)); 1..9 set the effect type selector - 1 (sound::set_echo_type), switch it on (sound::switch_echo(1, 1)) and pass the preset words D_08D41AD0 + 0x4A0 / 0x4A4 to sound::set_echo_volume and + 0x4A8 / 0x4AC to sound::set_echo_delay. The selector jumps through the table at 0x08C92590 (ten entries).
// Branches the routes do not take (checked against the asm by hand): selectors of 10 or more and selector 0 (the switch-off arm); every compared case is a preset 1..9.
GT_FUNCTION(0x08AEFB40u, apply_reverb_preset, Void, (Game &game, u32, u32 selector)) {
    GT_FRAME(0x10u);
    if (selector >= 10u) return;
    if (selector == 0u) {
        sound::switch_echo(game, 1u, 0u);
        sound::set_echo_volume(game, 0u, 0u);
        return;
    }
    constexpr Ptr<Object_08AEFB40_presets> presets = pointer_cast<Object_08AEFB40_presets>(&g_08D41AD0);
    sound::set_echo_type(game, selector - 1u);
    sound::switch_echo(game, 1u, 1u);
    sound::set_echo_volume(game, presets->echo_volume_1, presets->echo_volume_2);
    sound::set_echo_delay(game, presets->echo_delay_1, presets->echo_delay_2);
}

// set_clamped_reverb_volume(_, x, y): the two sizes (clamped to 0..128, in 32nds) kept at 0x08D41F70 / +0x4 and passed
// to sound::set_echo_volume.
GT_FUNCTION(0x08AEFC14u, set_clamped_reverb_volume, Void, (Game &game, u32, u32 requested_x, u32 requested_y)) {
    const auto clamp = [](u32 v) { const auto s = static_cast<s32>(v); return s < 0 ? 0u : (s < 128 ? v : 128u); };
    const u32 x = clamp(requested_x) << 5;
    const u32 y = clamp(requested_y) << 5;
    g_clamped_reverb_volume_x = x;
    g_clamped_reverb_volume_y = y;
    GT_FRAME(0x10u);
    sound::set_echo_volume(game, x, y);
}

// set_reverb_param(_, channel, level): channel 0 or 1 stores level (clamped to 0..127) in the pair at
// 0x08D41F78 / 0x08D41F7C and hands both to sound::set_echo_delay; other channels are ignored.
GT_FUNCTION(0x08AEFC74u, set_reverb_param, Void, (Game &game, u32, u32 channel, u32 value)) {
    constexpr Ptr<Object_08AEFC74_kPair> kPair = &g_reverb_param_pair;
    const auto level = static_cast<s32>(value);
    if (channel > 1u) {
        return;
    }
    kPair->channel_levels[channel] = static_cast<u32>(level < 0 ? 0 : std::min(level, 127));
    GT_FRAME(0x10u);
    sound::set_echo_delay(game, kPair->channel_levels[0u], kPair->channel_levels[1u]);
}

GT_FUNCTION(0x08AEFCF0u, try_add_use, Word, (Game &game, Ptr<Object_08AEFCF0> self)) {
    GT_FRAME(0x10u);
    u32 first = 0u;
    call_enter_hook(game);
    if (self->stop_flag == 0u) {
        self->use_count += 1u;
        first = 1u;
    }
    call_leave_hook(game);
    return first;
}

// 0x08AEB808(self), then the counter at +0x3C is decremented when it was above zero, then 0x08AEB82C.
GT_FUNCTION(0x08AEFD48u, release_use, Word, (Game &game, Ptr<Object_08AEFCF0> self)) {
    GT_FRAME(0x10u);
    call_enter_hook(game);
    u32 remaining = 0u;
    if (static_cast<s32>(self->use_count) - 1 > 0) remaining = self->use_count - 1u;
    self->use_count = remaining;
    return call_leave_hook(game);
}

GT_FUNCTION(0x08AEFD90u, get_active_record_3, Word, (Game &game, s32 index, u32 report)) {
    GT_FRAME(0x10u);
    if (index >= 0) {
        const s32 last = static_cast<s32>(g_active_record_count->count - 1u);
        if (!(last < index)) {
            const Ptr<Object_08AEFD90_result> record = g_active_record_block + (static_cast<u32>(index) << 6);
            if ((record->flags & 1u) != 0u) {
                return record;
            }
        }
    }
    if (report != 0u && (g_log_flags->flags & 1u) != 0u)
        log_formatted_message(game, g_logger->log_handle, text_08C91F50, 0xF1Fu, text_08C925B8, report, static_cast<u32>(index));
    return 0u;
}

// 0x08AEFF5C: 0x08AF0910(0), then releases the two ids at 0x08D41AD0 + 0x538 / +0x53C when either is non-negative
// (storing -1 back), and the pointer at +0x540 when set (clearing +0x540 and +0x544). v0 ends as the last word read
// from +0x540 when that pointer is null, as the original leaves it.
GT_FUNCTION(0x08AEFF5Cu, shut_down_channels, Void, (Game &game)) {
    GT_FRAME(0x10u);
    stop_all_channels_2(game, 0u);
    constexpr u32 kGlobal = &g_08D41AD0;
    const u32 first = word(game, kGlobal + 0x538u);
    if (static_cast<s32>(first) >= 0) {
        platform::delete_semaphore(game, first);
        put(game, kGlobal + 0x538u, 0xFFFFFFFFu);
    }
    const u32 second = word(game, kGlobal + 0x53Cu);
    if (static_cast<s32>(second) >= 0) {
        platform::delete_event_flag(game, second);
        put(game, kGlobal + 0x53Cu, 0xFFFFFFFFu);
    }
    const u32 third = word(game, kGlobal + 0x540u);
    if (third != 0u) {
        call_hook_if_non_null(game, third);
        put(game, kGlobal + 0x544u, 0u);
        put(game, kGlobal + 0x540u, 0u);
    }
}

// Mixes the voice list into `frames` stereo s16 frames at `out`; the list (0x08D42018: next +4; a voice whose +8 id is
// negative ends it) is walked between the import calls platform::wait_semaphore and platform::signal_semaphore, and the ids seen go as a bit mask to
// platform::set_event_flag. While `fresh` a voice overwrites the output and clears the rest (gt_libc_memset); later voices add and clamp.
GT_FUNCTION(0x08AEFFE0u, mix_voices_into_buffer, Word, (Game &game, Ptr<Object_08AEC210> out, u32 frames_arg, u32 fresh_arg)) {
    const s32 frames = static_cast<s32>(frames_arg);
    u32 fresh = fresh_arg;
    constexpr u32 kList = &g_channel_list_head;
    const auto next_voice = [&](Ptr<Object_08AEFFE0_voice> voice) {
        const Ptr<Object_08AEFFE0_next> next = voice->next;
        return static_cast<s32>(next->f8) < 0 ? 0u : next.address;
    };
    if (next_voice(kList) == 0u) return fresh;
    platform::wait_semaphore(game, g_channel_semaphore, 1, 0u);
    u32 mask = 0u;
    const auto clamp = [](s32 value) {
        return static_cast<u32>(std::min(std::max(value, -0x8000), 0x7FFF));
    };
    for (Ptr<Object_08AEFFE0_voice> voice = next_voice(kList); voice != 0u; voice = next_voice(voice)) {
        const s32 channels = voice->channels;
        const s32 frame_bytes = channels != 2 ? 2 : 4;
        mask |= 1u << (voice->bit_index & 31u);
        const s32 queued = static_cast<s32>(voice->queued);
        s32 wanted = frames;
        if (voice->f11 != 0u) {
            const s32 rounded = static_cast<s32>(static_cast<u32>(queued) + static_cast<u32>(frame_bytes) - 1u);
            wanted = std::min(frames, quotient(rounded, frame_bytes));
        } else if (quotient(queued, frame_bytes) < frames) {
            continue;
        }
        const s32 left = voice->f14;
        const s32 right = voice->f16;
        const bool unity = left == 0x1000 && right == 0x1000;
        s32 done = 0;
        while (done < wanted) {
            const s32 size = static_cast<s32>(voice->f20);
            const s32 offset = static_cast<s32>(voice->f2C);
            const s32 available = static_cast<s32>(static_cast<u32>(size) - static_cast<u32>(offset));
            const s32 count = std::min(quotient(available, frame_bytes), wanted - done);
            u32 from = voice->base_offset + static_cast<u32>(offset);
            Ptr<Object_08AEC210> to = out + static_cast<u32>(done) * 4u;
            for (s32 i = 0; i < count && (channels == 1 || channels == 2); ++i, ++to) {
                s32 in_left = s16_at(game, from);
                s32 in_right = channels == 2 ? s16_at(game, from + 2u) : in_left;
                from += static_cast<u32>(frame_bytes);
                if (!unity) {
                    in_left = (in_left * left) >> 12;
                    in_right = (in_right * right) >> 12;
                }
                if (fresh != 0u) {
                    to->left = static_cast<u32>(in_left);
                    to->right = static_cast<u32>(in_right);
                } else {
                    to->left = clamp(to->left + in_left);
                    to->right = clamp(to->right + in_right);
                }
            }
            const s32 bytes = count * frame_bytes;
            voice->queued -= static_cast<u32>(bytes);
            const u64 played = ((static_cast<u64>(voice->played_high) << 32) | voice->played_low) +
                               static_cast<u64>(static_cast<s64>(count));
            voice->played_low = static_cast<u32>(played);
            voice->played_high = static_cast<u32>(played >> 32);
            const s32 moved = static_cast<s32>(static_cast<u32>(offset) + static_cast<u32>(bytes));
            voice->f2C = static_cast<u32>(remainder(moved, size));
            done += count;
        }
        if (fresh != 0u && done < frames) {
            const u32 rest = static_cast<u32>(frames - done) * 4u;
            gt_libc_memset(game, out + static_cast<u32>(done) * 4u, 0u, rest);
        }
        fresh = 0u;
    }
    platform::signal_semaphore(game, g_channel_semaphore, 1);
    platform::set_event_flag(game, g_channel_event_flag, mask);
    return fresh;
}

} // namespace gt::game
