// Structured rewrites of functions from 08AE85E8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"
#include "gt/sound/channels.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, message): looks up the node for message[0] through 0x08AE655C and calls the handler table entry D_08CDFDBC + kind*4 for the
// kind message[0] when kind < 0x16; v1 = (kind < 0x16), v0 = 0 without a node, the entry address for a kind >= 0x16, else the call's.
GT_FUNCTION(0x08AE85E8u, dispatch_record_message, Word, (Game &game, u32 self, Ptr<Object_08AE4568_1> message)) {
    GT_FRAME(0x10u);
    const u32 kind = message->kind;
    const u32 node = get_active_record_2(game, self, text_08C91A1C);
    const Ptr<u32> entry = methods_08CDFDBC + kind * 4u;
    if (node == 0u) {
        return 0u;
    }
    if (kind >= 0x16u) return entry;
    return call_pointer(game, *entry, {node, message}).v0;
}

// (self, amount): walks the parent chain from self+4's node, adds amount to each node's float +0x1C and calls 0x08AE6DCC on it when
// the new sum exceeds its float +0x20, else 0x08AE6920 with the interpolated point. Answers 1 without a chain.
GT_FUNCTION(0x08AE86F8u, advance_fade_nodes, Void, (Game &game, Ptr<Object_08AE86F8> self, float amount)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AE6DCC> first = self->f4;
    Ptr<Object_08AE6DCC> node = signed_of(first->f8) < 0 ? nullptr : first;
    if (node == 0u) {
        return;
    }
    do {
        const float sum = node->current_value + amount;
        const Ptr<Object_08AE6DCC> parent = node->next;
        const Ptr<Object_08AE6DCC> next = signed_of(parent->f8) < 0 ? nullptr : parent;
        const float limit = node->limit;
        if (limit < sum) {
            node->current_value = sum;
            release_fade_node(game, node);
        } else {
            node->current_value = sum;
            const float start = static_cast<float>(node->start);
            const float end = static_cast<float>(node->end);
            const float factor = node->factor;
            const float point = start + psp_mul(psp_mul(end - start, sum), factor);
            const Ptr<s16> field = node->f10;
            const u32 half = static_cast<u32>(node->key);
            const u32 rounded = static_cast<u32>(gt::trunc_word(point));
            set_table_value(game, field, half, rounded);
        }
        node = next;
    } while (node != 0u);
}

// (object): collects the flags of the object's entries (+0x38, 2 bytes apart, signed byte count at +0x36) through 0x08AE9EB8 into a frame
// word, adds 0x40 to it when bit 1 is set, and with a non-negative first entry and +0x28 set runs 0x08AE9EFC and 0x08AE1D6C to
// update +0x3C. Answers the frame word.
GT_FUNCTION(0x08AE8EACu, update_voices_and_collect_flags, Word, (Game &game, Ptr<Object_08AE8EAC> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, flags_at, 0u);
    flags_at = 0u;
    u32 count = 0u;
    if (static_cast<s32>(object->f36) > 0) {
        Ptr<s16> entry = address_of(object->f38);
        s32 value = *entry;
        for (;;) {
            count += 1u;
            ++entry;
            if (value >= 0) {
                const u32 answer = get_record_signed_byte(game, static_cast<u32>(value));
                flags_at = flags_at | answer;
            }
            if (static_cast<s32>(count) >= static_cast<s32>(object->f36)) break;
            value = *entry;
        }
    }
    const u32 flags = flags_at;
    if ((flags & 2u) != 0u) flags_at = flags | 0x40u;
    if (static_cast<s32>(object->f36) > 0) {
        const s32 first = object->f38;
        if (first >= 0 && object->f28 != 0u) {
            const u32 answer_2 = get_record_value_difference(game, static_cast<u32>(first));
            const Ptr<Object_08AE8EAC_link> link = object->link;
            const Ptr<Object_08AE8EAC_owner> owner = link->owner;
            const u32 context = owner->context;
            const u32 value54 = object->f54;
            const u32 value58 = object->f58;
            const Ptr<Object_08AE1D6C_3> value2c = object->f2C;
            const u32 value30 = object->f30;
            const u32 value3c = object->f3C;
            const u32 extra = answer_2;
            const u32 answer_3 = advance_position_queueing_events(game, context, value54, value58, value2c, value30, value3c, extra, &flags_at);
            object->f3C = answer_3;
        }
    }
    return flags_at;
}

// (array, text, fallback): index of the first null-terminated pointer array element whose guest::strcmp(element, text) is 0,
// or fallback when none matches or the array is empty.
GT_FUNCTION(0x08AEA0F0u, find_string_index, Word, (Game &game, Ptr<u32> array, Ptr<u8> text, u32 fallback)) {
    GT_FRAME(0x20u);
    u32 index = 0u;
    if (*array != 0u) {
        for (;;) {
            const Ptr<u8> element = array[index];
            const u32 result = gt_libc_strcmp(game, element, text);
            const u32 current = index;
            index += 1u;
            if (result == 0u) {
                return current;
            }
            if (array[index] == 0u) break;
        }
    }
    return fallback;
}

// (a0, target, value): runs 0x08AEA178(a0, frame[0x20], 0x20, 0x08C91D1C) and, when target is not null, stores value there, or the
// result of 0x08B77BFC(frame[0x20]) when the frame byte is set. Answers the result of 0x08AEA178.
GT_FUNCTION(0x08AEA204u, parse_next_value, Word, (Game &game, Ptr<s8> arg, Ptr<Object_08AEA204_1> target, u32 value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(s8, local_0, 0u);
    const u32 result = copy_token_or_default(game, arg, &local_0, 0x20u, table_script_default_token);
    if (target != 0u) {
        u32 stored = value;
        if (local_0 != 0) stored = func_08B77BFC(game, &local_0);
        target->f0 = stored;
    }
    return result;
}

// Tears down the game-state block 0x08D41AD0 when its first word is set: 0x08AE94DC, the +0x8C entries at +0x3C (stride 0x28)
// through 0x08AEBCB8, 0x08AECD60 / 0x08AEC1A4 per +0x468 / +0x498, 0x08AEFF5C, 0x08AEE490, 0x08B82FFC, closes +0x10 and the +0xC
// handle, and zeroes the 0x568 bytes with guest::memset.
GT_FUNCTION(0x08AEB3BCu, shut_down_sound_system, Void, (Game &game)) {
    constexpr u32 kBase = &g_08D41AD0;
    GT_FRAME(0x20u);
    if (word(game, kBase) == 0u) {
        return;
    }
    release_sound_system_global(game);
    put(game, kBase + 0x90u, 0u);
    if (signed_of(word(game, kBase + 0x8Cu)) > 0) {
        u32 index = 0u;
        Ptr<Object_08AEBCB8> entry = kBase + 0x3Cu;
        do {
            stop_thread(game, entry);
            index += 1u;
            ++entry;
        } while (signed_of(index) < signed_of(word(game, kBase + 0x8Cu)));
    }
    if (word(game, kBase + 0x468u) != 0u) destroy_record_table(game);
    if (word(game, kBase + 0x498u) != 0u) shut_down_sas(game);
    shut_down_channels(game);
    shut_down_sound_session(game);
    sound::release_channels(game);
    platform::delete_lw_mutex(game, kBase + 0x10u);
    const s32 handle = signed_of(word(game, kBase + 0xCu));
    if (handle >= 0) {
        platform::delete_semaphore(game, handle);
        put(game, kBase + 0xCu, 0xFFFFFFFFu);
    }
    gt_libc_memset(game, kBase, 0u, 0x568u);
}

// Calls platform::lock_lw_mutex(0x08D41AE0, 1, 0).
GT_FUNCTION(0x08AEB7BCu, lock_global_mutex, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return platform::lock_lw_mutex(game, data_global_mutex, 1, 0u);
}

// (record, handle, name, value, count, t1, t2): fills the task record, allocates its buffer (count*8 + 0x40 through 0x08AD84B4), creates
// the thread platform::create_thread and starts it with platform::start_thread(thread, 0x28, record); answers 1 when started, else reports and cleans up.
GT_FUNCTION(0x08AEBB0Cu, start_task_thread, Word,
            (Game &game, Ptr<Object_08AEBB0C> record, u32 handle_in, u32 name, u32 value_a3, u32 count, u32 value_t1, u32 value_t2)) {
    GT_FRAME(0x10u);
    record->f4 = handle_in;
    record->fC = 0xFFFFFFFFu;
    record->f14 = value_a3;
    record->f18 = value_t1;
    record->f1C = value_t2;
    record->f8 = name;
    record->f10 = count;
    const auto report = [&](u32 line, u32 message) {
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C91F50, line, message);
        }
    };
    const u32 buffer = allocate_aligned_block_2(game, (count << 3) + 0x40u, 1u);
    record->f20 = buffer;
    if (buffer != 0u) {
        record->f24 = (buffer + 0x3Fu) & ~0x3Fu;
        const s32 thread = platform::create_thread(game, text_08C91FC8, 0x08AEBD10u, name, g_08D41B64, 0u, 0u);
        record->fC = thread;
        if (thread < 0) {
            report(0x43Au, text_08C91FF4);
        } else {
            if (platform::start_thread(game, thread, 0x28, record) == 0) {
                record->f0 = 1u;
                return 1u;
            }
            report(0x440u, text_08C91FD8);
        }
    } else {
        report(0x42Au, text_08C91FAC);
    }
    if (record->f20 != 0u) {
        call_hook_if_non_null(game, record->f20);
        record->f24 = 0u;
        record->f20 = 0u;
    }
    const u32 thread = record->fC;
    if (signed_of(thread) >= 0) {
        platform::delete_thread(game, thread);
        record->fC = 0xFFFFFFFFu;
    }
    return 0u;
}

// (owner, param_1..t3): shifts the arguments up one register (a1 = 1, t3 on the stack) and calls 0x08AED688(owner, 1, a1, a2, a3, t0, t1, t2).
GT_FUNCTION(0x08AED9D0u, open_channel_entry_mode_one, Word,
            (Game &game, u32 owner, u32 param_1, u32 param_2, u32 param_3, u32 value_t0, u32 value_t1, u32 value_t2, u32 value_t3)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), value_t3);
    return open_channel_entry(game, owner, 1u, param_1, param_2, param_3, value_t0, value_t1, value_t2);
}

} // namespace gt::game
