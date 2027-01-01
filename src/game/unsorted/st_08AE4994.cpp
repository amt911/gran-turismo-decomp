// Structured rewrites of functions from 08AE4994 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C96.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE4994 {

using namespace gt::game::structured;

namespace {

// The node itself, or null when its word at +8 is negative (the mark that ends these chains).
static u32 node_or_end_112(Game &game, u32 node) { return s32_at(game, node + 8u) < 0 ? 0u : node; }

} // namespace

} // namespace st_08AE4994
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AE4994;

// Walks the global list for nodes with the object's type and offers each of their children, with `value`, to 0x08AE8684.
// Returns 1 as soon as one child accepts it, 0 otherwise. a0 = object, a1 = value.
GT_FUNCTION(0x08AE4994u, has_voice_with_key, Word, (Game &game, Ptr<Object_08AE3678> object, u32 value)) {
    GT_FRAME(0x20u);
    const u32 head = g_voice_list;
    const s32 type = object->current_entry->slots->id;
    for (Ptr<Object_08AE4994_node> node = node_or_end_112(game, head); node != 0u; node = node_or_end_112(game, node->next)) {
        if (node->header->f12 != type) continue;
        for (Ptr<Object_08AE4994_child> child = node_or_end_112(game, node->first_child); child != 0u;
             child = node_or_end_112(game, child->next)) {
            if ((find_key_status(game, static_cast<u32>(child->f1A), value) & 1u) != 0u) {
                return 1u;
            }
        }
    }
    return 0u;
}

// Gets a value from 0x08AE4A7C and sends the object (a0) the three-word block {2, value, 1} when a3 is non-zero,
// {4, value, 0} otherwise.
GT_FUNCTION(0x08AE4AFCu, send_value_to_owner_voices, Void, (Game &game, Ptr<Object_08AE3158> object, Ptr<Object_08AE3678> message, u32 a2, u32 enabled)) {
    GT_FRAME(0x30u);
    const u32 value = func_08AE4A7C(game, object, message, a2);
    const u32 type = enabled != 0u ? 2u : 4u;
    put(game, frame.at(0u), type);
    put(game, frame.at(4u), value);
    put(game, frame.at(8u), enabled != 0u ? 1u : 0u);
    send_command_8_to_owner_voices(game, object, frame.at(0u));
}

// Sends a note command for one channel of the object (a1): a2 = channel, a3 = payload, dropped when the second query is 0.
// A channel set in the mask at +0x58 with no payload sends nothing; one set in +0x56 sends a 0xA marker first.
GT_FUNCTION(0x08AE577Cu, send_channel_note_command, Void, (Game &game, u32, Ptr<Object_08AE3678> object, u32 channel, u32 payload)) {
    GT_FRAME(0x60u);
    const u32 first = call_pointer(game, object->handler, {object, object, channel, payload}).v0;
    const u32 second = call_pointer(game, object->handler, {object}).v0;
    const u32 held = object->held_mask;
    if (second == 0u) payload = 0u;
    if (((held >> (channel & 31u)) & 1u) != 0u && payload == 0u) {
        return;
    }
    if (((u32(object->channel_mask) >> (channel & 31u)) & 1u) != 0u) {
        put(game, frame.at(0u), 0xAu);
        put(game, frame.at(4u), channel);
        dispatch_record_message(game, static_cast<u32>(object->message_id), frame.at(0u));
    }
    const u32 packed = (channel << 24) | first;
    const u32 opcode = payload != 0u ? 5u : 6u;
    put(game, frame.at(0u), opcode);
    if (payload != 0u) {
        put(game, frame.at(0xCu), second << 5);
        put(game, frame.at(8u), first);
    } else {
        put(game, frame.at(8u), 0u);
    }
    put(game, frame.at(4u), packed);
    dispatch_record_message(game, static_cast<u32>(object->message_id), frame.at(0u));
}

// Queries the object (a0) twice through its method at +0x34 and sends it the command {0xD, a1, 5, second answer}.
GT_FUNCTION(0x08AE5BFCu, send_command_13_mode_5, Void, (Game &game, Ptr<Object_08AE3678> object, u32 value)) {
    GT_FRAME(0x50u);
    call_pointer(game, object->handler, {object, value});
    const u32 answer = call_pointer(game, object->handler, {object}).v0;
    const u32 id = static_cast<u32>(object->message_id);
    put(game, frame.at(0u), 0xDu);
    put(game, frame.at(4u), value);
    put(game, frame.at(8u), 5u);
    put(game, frame.at(0xCu), answer);
    dispatch_record_message(game, id, frame.at(0u));
}

// Reads one event from the stream (a0, read function at +0x34): tag, 7-bit-group length and up to 256 data bytes.
// Tag 0x2F sets the end flag (+0x55) and returns 1; tag 0x51 stores the 3-byte tempo / the half at +0x3E at +0x50 and
// returns the tempo; other tags return the first data byte.
GT_FUNCTION(0x08AE5C60u, read_stream_event, Void, (Game &game, Ptr<Object_08AE3678> stream, u32 operand)) {
    GT_FRAME(0x120u);
    const u32 tag = call_pointer(game, stream->handler, {stream, operand}).v0;
    u32 length = 0u;
    u32 byte;
    do {
        byte = call_pointer(game, stream->handler, {stream}).v0;
        length = (length << 7) | (byte & 0x7Fu);
    } while ((byte & 0x80u) != 0u);
    const u32 count = length < 0x101u ? length : 0x100u;
    for (u32 i = 0u; i < count; ++i) {
        put8(game, frame.at(i), call_pointer(game, stream->handler, {stream}).v0);
    }
    if (tag == 0x2Fu) {
        stream->stop_flag = 1u;
        return;
    }
    u32 result = u8_at(game, frame.at(0u));
    if (tag == 0x51u) {
        result = (result << 16) | (u8_at(game, frame.at(1u)) << 8) | u8_at(game, frame.at(2u));
        const s32 division = stream->divisor;
        stream->time_scale = static_cast<float>(signed_of(result)) / static_cast<float>(division);
    }
}

// Stops the voices of the matching groups in the chain at a0+0x1C. a1 = query {kind, key, release}: the group's word +8
// (shifted by 24 unless kind is 6) must equal key; with release set each voice is also freed and its slot set to -1.
GT_FUNCTION(0x08AE7E28u, stop_matching_group_voices, Word, (Game &game, Ptr<Object_08AE7E28> self, Ptr<Object_08AE7E28_1> query, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    Ptr<Object_08AE7E28_candidate> candidate = self->candidate;
    const u32 shift = query->f0 == 6u ? 0u : 0x18u;
    const u32 release = query->f8;
    Ptr<Object_08AE7E28_node> node = node_or_end_112(game, candidate);
    const u32 key = query->key;
    while (node != 0u) {
        if (static_cast<u32>(node->f8 >> shift) == key) {
            for (s32 i = 0; i < node->count; ++i) {
                const Ptr<s16> slot = address_of(node->slots[i]);
                const s32 voice = *slot;
                if (voice < 0) continue;
                dispatch_channel_event(game, static_cast<u32>(voice), 2u, 0u, 0u);
                if (release != 0u) {
                    clear_entry_flag(game, static_cast<u32>(*slot));
                    *slot = 0xFFFFu;
                }
            }
        }
        candidate = node->candidate;
        node = node_or_end_112(game, candidate);
    }
    return candidate->f8 < 0 ? 1u : 0u;
}

// Sends a 32-bit value (from 0x08ADC094 for the object's kind and record+8) as two halves to every voice of the groups
// whose word +8 equals record+4. a0 = object, a1 = record. Bracketed by 0x08ADC1CC / 0x08ADC230.
GT_FUNCTION(0x08AE8204u, send_value_to_group_voices, Word, (Game &game, Ptr<Object_08AE8204> self, Ptr<Object_08AE8204_1> record)) {
    u32 result = 0u;
    GT_FRAME(0x20u);
    const u32 span = record->f8;
    const u32 group = record->group;
    const u32 kind = static_cast<u32>(self->kind_record->f12);
    if ((result = try_add_record_reference(game, kind)) == 0u) return result;
    const u32 handle =
        get_table_word_2(game, static_cast<u32>(self->kind_record->f12), span);
    u32 candidate = self->candidate_head;
    Ptr<Object_08AE8204_node> node = node_or_end_112(game, candidate);
    while (node != 0u) {
        if (node->group == group) {
            for (s32 i = 0; i < node->f36; ++i) {
                const s32 voice = node->voices[i];
                if (voice >= 0) {
                    dispatch_channel_event(game, static_cast<u32>(voice), 7u, handle >> 16, handle & 0xFFFFu);
                }
            }
        }
        candidate = node->next;
        node = node_or_end_112(game, candidate);
    }
    return release_record_reference(game, kind);
}

// Sets or clears flag 4 of the word at a0+0xC according to the word at a1+4; when that changes it, sends command 6 with
// that word to every voice of the groups chained at a0+0x1C.
GT_FUNCTION(0x08AE850Cu, set_flag_and_notify_voices_2, Word, (Game &game, Ptr<Object_08AE850C> object, Ptr<Object_08AE850C_1> record, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AEDBF8_1> enabled = record->f4;
    const u32 old_flags = object->flags;
    const u32 new_flags = enabled != 0u ? (old_flags | 4u) : (old_flags & ~4u);
    if (old_flags == new_flags) {
        return old_flags;
    }
    Ptr<Object_08AE850C_candidate> candidate = object->candidate_head;
    object->flags = new_flags;
    Ptr<Object_08AE850C_node> node = node_or_end_112(game, candidate);
    while (node != 0u) {
        for (s32 i = 0; i < node->voice_count; ++i) {
            const s32 voice = node->voices[i];
            if (voice >= 0) dispatch_channel_event(game, static_cast<u32>(voice), 6u, enabled, 0u);
        }
        candidate = node->next;
        node = node_or_end_112(game, candidate);
    }
    return candidate->f8 < 0 ? 1u : 0u;
}

// Formats into a local buffer with 0x08AEA178(a0, ...) and stores through a1 (if not null) the value of that text:
// a3 when empty, 0x08B77BFC(text) when it is only signs, dots and class-4 characters, else 0x08AEA0F0(a2, text, a3).
// Returns what 0x08AEA178 returned.
GT_FUNCTION(0x08AEA27Cu, parse_number_or_name, Word, (Game &game, Ptr<s8> source, Ptr<Object_08AEA27C_1> out, Ptr<u32> table, u32 fallback)) {
    GT_FRAME(0x40u);
    const u32 length = copy_token_or_default(game, source, frame.at(0u), 0x20u, table_script_default_token);
    u32 byte = u8_at(game, frame.at(0u));
    if (byte == 0u) {
        if (out != 0u) out->fallback_value = fallback;
        return length;
    }
    u32 cursor = frame.at(0u);
    do {
        const s32 letter = static_cast<s8>(byte);
        const u32 letter_class = u8_at(game, table_character_classes + static_cast<u32>(letter));
        ++cursor;
        if ((letter_class & 4u) == 0u && letter != '-' && letter != '+' && letter != '.') {
            if (out != 0u) {
                const u32 parsed = find_string_index(game, table, frame.at(0u), fallback);
                out->fallback_value = parsed;
            }
            return length;
        }
        byte = u8_at(game, cursor);
    } while (byte != 0u);
    if (out != 0u) {
        const u32 number = func_08B77BFC(game, frame.at(0u));
        out->fallback_value = number;
    }
    return length;
}

// Takes a slot from platform::atrac_get_atrac_id for the object (a0) by its code at +0x30 (0x1000 or 0x1001) while that code's count is
// below its limit, stores it at +0x34 and counts it under the semaphore. Returns 1 if it did, else 0.
GT_FUNCTION(0x08AEC6F8u, acquire_atrac_id, Word, (Game &game, Ptr<Object_08AEC6F8> self)) {
    const Ptr<Object_08AEC6F8_pool> pool = pointer_cast<Object_08AEC6F8_pool>(&g_08D41AD0);
    GT_FRAME(0x10u);
    release_atrac_id_2(game, self);
    const s32 code = self->atrac_code;
    bool available = false;
    if (code == 0x1000) {
        available = signed_of(pool->count_1000) < pool->f484;
    } else if (code == 0x1001) {
        available = signed_of(pool->count_1001) < pool->limit_1001;
    }
    if (!available) {
        return 0u;
    }
    const s32 slot = platform::atrac_get_atrac_id(game, static_cast<u32>(code));
    if (slot < 0) {
        return 0u;
    }
    self->slot = slot;
    platform::wait_semaphore(game, pool->semaphore, 1, 0u);
    const s32 counted = self->atrac_code;
    if (counted == 0x1000) {
        pool->count_1000 += 1u;
    } else if (counted == 0x1001) {
        pool->count_1001 += 1u;
    }
    platform::signal_semaphore(game, pool->semaphore, 1);
    return 1u;
}

// Consumes a1 words of the ring buffer a0: adds a1 to the 64-bit total at +0x60A8, advances the position at +0x2094 by
// a1 * 4 modulo the size at +0x2098 and, under the semaphore at +0x1C, takes a1 * 4 off the fill count at +0x209C.
GT_FUNCTION(0x08AED010u, consume_ring_words, Void, (Game &game, Ptr<Object_08AECF9C> self, u32 amount)) {
    GT_FRAME(0x10u);
    const u32 bytes = amount * 4u;
    const u32 position = self->read_position + bytes;
    const u32 size = self->ring_size;
    u64 total = static_cast<u64>(self->total_high) << 32 | self->total_low;
    total += static_cast<u64>(static_cast<s64>(signed_of(amount)));
    self->total_low = static_cast<u32>(total);
    self->total_high = static_cast<u32>(total >> 32);
    if (size == 0u) {
        game.rt.unsupported(0x08AED068u, 0x000001CDu, "special? not lowered yet");
        return;
    }
    const u32 semaphore = self->semaphore;
    self->read_position = static_cast<u32>(remainder(signed_of(position), signed_of(size)));
    platform::wait_semaphore(game, semaphore, 1, 0u);
    const u32 filled = self->filled_count;
    const u32 lock = self->semaphore;
    self->filled_count = filled - bytes;
    platform::signal_semaphore(game, lock, 1);
}

} // namespace gt::game
