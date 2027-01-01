// The channels of the output, and the thread that mixes into them.
#include "gt/functions/08B8.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/globals/08D73.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/platform/sound.hpp"
#include "gt/platform/threads.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08B8.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 scaled_coord(u32 value) {
    const s32 shifted = static_cast<s32>(value << 12);
    const s64 product = static_cast<s64>(shifted) * static_cast<s64>(static_cast<s32>(0x81020409u));
    const s32 high = static_cast<s32>(product >> 32);
    const s32 sum = static_cast<s32>(static_cast<u32>(high) + static_cast<u32>(shifted));
    return (sum >> 6) - (shifted >> 31);
}

constexpr u32 kMixerChannels = table_sound_channel_state;       // 8 channels of 0x40 bytes

constexpr u32 kMixerPending = table_sound_channel_requests;        // the changes waiting for a fade to end, one per channel

constexpr u32 kMixerEncodedBlock = &g_channel_data_1;   // holds the address of the 0x10-byte block to decode

constexpr u32 kMixerSampleBuffer = &g_channel_data_2;   // holds the address of the 0x70-byte sample stage

void load_encoded_block(Game &game, u32 from) {
    const u32 to = word(game, kMixerEncodedBlock);
    for (u32 i = 0u; i < 0x10u; ++i) put8(game, to + i, u8_at(game, from + i));
}

// Decodes the loaded block and moves the channel on as the block's flag says (3: back to the loop start, 6: marks the loop start).
void decode_channel_block(Game &game, u32 stage, u32 channel) {
    const u32 result = decode_adpcm_block(game, stage, word(game, kMixerEncodedBlock), channel + 0x30u);
    if (result == 3u) {
        const u32 end = word(game, channel + 0x20u);
        put(game, channel + 0x14u, end);
        put(game, channel + 0x20u, word(game, channel + 0x10u));
    } else if (result == 6u) {
        const u32 start = word(game, channel + 0x20u);
        put(game, channel + 0x20u, start + 0x10u);
        put(game, channel + 0x10u, start);
    } else {
        put(game, channel + 0x20u, word(game, channel + 0x20u) + 0x10u);
    }
}

s32 mixer_scaled(s32 value, u32 scale) {
    const s32 high = high_product_signed(value, signed_of(scale));
    return (signed_of(static_cast<u32>(high) + static_cast<u32>(value)) >> 6) - (value >> 31);
}

// PCM channel (flag 0x100): copies the next 0x38 (mono) or 0x70 (stereo, flag 0x200) bytes to the stage; flag 1 loops.
// `cursor_slot` holds the channel's address in the thread's frame.
void stage_pcm_channel(Game &game, u32 channel, u32 flags, u32 cursor_slot) {
    const u32 source = word(game, channel);
    if (source == 0u) return;
    const u32 stage = word(game, kMixerSampleBuffer);
    const u32 size = (flags & 0x200u) != 0u ? 0x70u : 0x38u;
    if ((flags & 1u) == 0u) {
        const u32 offset = word(game, channel + 0x20u);
        if (signed_of(word(game, channel + 4u)) >= signed_of(offset + size)) {
            copy_bytes_2(game, stage, source + offset, size);
            put(game, channel + 0x20u, word(game, channel + 0x20u) + size);
        } else {
            fill_bytes(game, stage, 0u, 0x70u);
            const u32 offset_now = word(game, channel + 0x20u);
            const u32 length_now = word(game, channel + 4u);
            copy_bytes_2(game, stage, source + offset_now, length_now - offset_now);
            put(game, channel + 0x20u, 0u);
            put(game, channel + 0x1Cu, 0u);
        }
        return;
    }
    const u32 length = word(game, channel + 4u);
    if (signed_of(length) < signed_of(size)) {
        // A loop shorter than the block: repeat it until the block is full.
        const u32 offset = word(game, channel + 0x20u);
        const u32 looped = word(game, cursor_slot);
        u32 taken = length - offset;
        copy_bytes_2(game, stage, source + offset, taken);
        put(game, channel + 0x20u, 0u);
        u32 rest = size - taken;
        for (;;) {
            const u32 whole = word(game, looped + 4u);
            if (!(signed_of(whole) < signed_of(rest))) break;
            copy_bytes_2(game, stage + taken, source, whole);
            const u32 copied = word(game, looped + 4u);
            taken += copied;
            rest -= copied;
        }
        copy_bytes_2(game, stage + taken, source, rest);
        put(game, looped + 0x20u, word(game, looped + 0x20u) + rest);
        return;
    }
    const u32 offset = word(game, channel + 0x20u);
    if (signed_of(offset + size) < signed_of(length)) {
        copy_bytes_2(game, stage, source + offset, size);
        put(game, channel + 0x20u, word(game, channel + 0x20u) + size);
    } else {
        const u32 tail = length - offset;
        copy_bytes_2(game, stage, source + offset, tail);
        put(game, channel + 0x20u, 0u);
        const u32 head = size - tail;
        copy_bytes_2(game, stage + tail, source, head);
        put(game, channel + 0x20u, head);
    }
}

// Encoded channel: clears the stage and decodes the next block. Mode (byte +0x18) 0 plays once, 1 loops, 2 follows the flags and stops.
void stage_encoded_channel(Game &game, u32 channel) {
    const u32 data = word(game, channel);
    if (data == 0u) return;
    const u32 stage = word(game, kMixerSampleBuffer);
    for (u32 i = 0u; i < 0x70u; ++i) put8(game, stage + i, 0u);
    const u32 mode = u8_at(game, channel + 0x18u);
    if (mode == 1u) {
        const s32 length = s32_at(game, channel + 4u);
        if (length < 0x10) return;
        u32 offset = word(game, channel + 0x20u);
        if (length < signed_of(offset + 0x10u)) {
            offset = word(game, channel + 0x10u);
            put(game, channel + 0x20u, offset);
        }
        load_encoded_block(game, data + offset);
        decode_channel_block(game, stage, channel);
    } else if (mode == 0u) {
        const u32 offset = word(game, channel + 0x20u);
        if (s32_at(game, channel + 4u) < signed_of(offset + 0x10u)) {
            put(game, channel + 0x20u, 0u);
            put(game, channel + 0x1Cu, 0u);
            return;
        }
        load_encoded_block(game, data + offset);
        put(game, channel + 0x20u, word(game, channel + 0x20u) + 0x10u);
        decode_adpcm_block(game, stage, word(game, kMixerEncodedBlock), channel + 0x30u);
    } else if (mode == 2u) {
        const s32 length = s32_at(game, channel + 4u);
        if (length < 0x10) return;
        const u32 offset = word(game, channel + 0x20u);
        if (length < signed_of(offset + 0x10u)) {
            put(game, channel + 0x20u, 0u);
            put(game, channel + 0x1Cu, 0u);
            return;
        }
        load_encoded_block(game, data + offset);
        decode_channel_block(game, stage, channel);
    }
}

// Adds the 0x1C staged stereo samples of a channel to the output row, with its fade (flag 0x100000) and what waits for the fade's end.
void mix_channel_into_row(Game &game, u32 slot, u32 row) {
    const u32 channel = kMixerChannels + slot * 0x40u;
    const u32 pending = kMixerPending + slot * 0x40u;
    const u32 samples = word(game, kMixerSampleBuffer);
    for (u32 i = 0u; i < 0x1Cu; ++i) {
        u32 flags = word(game, channel + 0x18u);
        if ((flags & 0x100000u) == 0u) {
            put(game, channel + 0x34u, 0x7Fu);
        } else {
            const u32 length = word(game, channel + 0x38u);
            const u32 position = word(game, channel + 0x3Cu);
            const s32 fade = quotient(signed_of((length - position) * 0x7Fu), signed_of(length));
            put(game, channel + 0x34u, static_cast<u32>(fade));
            if (fade < 0) put(game, channel + 0x34u, 0u);
            const u32 next = position + 1u;
            put(game, channel + 0x3Cu, next);
            if (!(signed_of(next) < signed_of(length))) {
                flags = with_bit_field(flags, 0u, 20u, 1u);
                put(game, channel + 0x18u, flags);
                put(game, channel + 0x3Cu, 0u);
                if ((flags & 0x10000u) != 0u) {
                    flags = with_bit_field(flags, 0u, 16u, 1u);
                    put(game, channel + 0x18u, flags);
                    put(game, channel + 0x1Cu, word(game, pending + 0x1Cu));
                    put(game, channel + 0x20u, word(game, pending + 0x20u));
                    put(game, channel + 8u, word(game, pending + 8u));
                    put(game, channel + 0xCu, word(game, pending + 0xCu));
                    put16(game, channel + 0x30u, u16_at(game, pending + 0x30u));
                    put16(game, channel + 0x32u, u16_at(game, pending + 0x32u));
                    put(game, channel + 0x28u, word(game, pending + 0x28u));
                    put(game, channel + 0x2Cu, word(game, pending + 0x2Cu));
                } else if ((flags & 0x20000u) != 0u) {
                    flags = with_bit_field(flags, 0u, 17u, 1u);
                    put(game, channel + 0x18u, flags);
                    put(game, channel + 0x1Cu, word(game, pending + 0x1Cu));
                    put(game, channel + 0x20u, word(game, pending + 0x20u));
                    put16(game, channel + 0x30u, u16_at(game, pending + 0x30u));
                    put16(game, channel + 0x32u, u16_at(game, pending + 0x32u));
                    put(game, channel + 0x28u, word(game, pending + 0x28u));
                    put(game, channel + 0x2Cu, word(game, pending + 0x2Cu));
                } else if ((flags & 0x40000u) != 0u) {
                    flags = with_bit_field(flags, 0u, 18u, 1u);
                    put(game, channel + 0x18u, flags);
                    put(game, channel + 0x1Cu, word(game, pending + 0x1Cu));
                }
            }
        }
        const u32 now = word(game, channel + 0x18u);
        const u32 gain = word(game, channel + 0x34u);
        const u32 frame_address = row + i * 4u;
        const s32 left_level = mixer_scaled(signed_of(word(game, channel + 8u) * gain), 0x81020409);
        const s32 right_level = mixer_scaled(signed_of(word(game, channel + 0xCu) * gain), 0x81020409);
        s32 left_part;
        s32 right_part;
        if ((now & 0x300u) == 0x300u) {
            left_part = signed_of(static_cast<u32>(left_level) * static_cast<u32>(s16_at(game, samples + i * 4u))) / 4096;
            right_part = signed_of(static_cast<u32>(right_level) * static_cast<u32>(s16_at(game, samples + i * 4u + 2u))) / 4096;
        } else {
            const s32 sample = s16_at(game, samples + i * 2u);
            left_part = signed_of(static_cast<u32>(left_level) * static_cast<u32>(sample)) / 4096;
            right_part = signed_of(static_cast<u32>(right_level) * static_cast<u32>(sample)) / 4096;
        }
        s32 left = s16_at(game, frame_address) + left_part;
        s32 right = s16_at(game, frame_address + 2u) + right_part;
        if (left > 0x7FFF) left = 0x7FFF;
        if (left < -0x8000) left = -0x8000;
        if (right > 0x7FFF) right = 0x7FFF;
        if (right < -0x8000) right = -0x8000;
        put16(game, frame_address, static_cast<u32>(left));
        put16(game, frame_address + 2u, static_cast<u32>(right));
    }
}

}  // namespace

// 0x08B82420 (no arguments): a one-shot initializer of the memory-pool globals. A non-zero word at 0x08D72E4C means it
// already ran and the function answers 0x80440001. Otherwise it stores the pool descriptors 0x08D72E54 and 0x08D72EC4 at
// 0x08D740E4 / 0x08D740E0, clears 0x1FF bytes at 0x08D73CD4 and 0x1FF at 0x08D73ED4 (the loop stops one short of 0x200),
// creates the 0x1C0-byte block at 0x08D740D8 with func_08C7ABB0(-1, 0x1C0, 0) and three 0x100-byte blocks at
// 0x08D740EC + 4*i. A negative answer unwinds: the blocks 0..i-1 and then the first one are released with func_08C7ABB8,
// and the answer is 0x80440001 as well. Success stores 1 at 0x08D72E4C and answers 0.
GT_FUNCTION(0x08B82420u, SoundLibrary_start_channels, Word, (Game &game)) {
    GT_FRAME(0x20u);
    constexpr u32 kSentinels = &g_channel_thread_state;
    constexpr u32 kFailure = 0x80440000u | 1u;
    if (word(game, kSentinels) != 0u) {
        return kFailure;
    }
    g_channel_data_2 = data_channel_data_2;
    g_channel_data_1 = data_channel_data_1;
    for (u32 index = 0u; index < 0x200u; ++index) table_sound_channel_state[index] = 0u;
    for (u32 index = 0u; index < 0x200u; ++index) table_sound_channel_requests[index] = 0u;
    const s32 first = platform::audio_ch_reserve(game, -1, 0x1C0, 0);
    g_first_audio_channel = first;
    if (first < 0) {
        return kFailure;
    }
    for (u32 index = 0u;; ++index) {
        const s32 block = platform::audio_ch_reserve(game, -1, 0x100, 0);
        put(game, table_sound_channel_handles + 4u * index, block);
        if (block < 0) {
            for (s32 release = static_cast<s32>(index) - 1; release >= 0; --release)
                platform::audio_ch_release(game, release);
            platform::audio_ch_release(game, g_first_audio_channel);
            return kFailure;
        }
        if (index + 1u >= 3u) break;
    }
    put(game, kSentinels, 1u);
    return 0u;
}

// Creates a mutex-guarded thread and starts it; returns 0 on success, else an error code.
GT_FUNCTION(0x08B82568u, start_mixer_thread, Word, (Game &game, u32 argument_value)) {
    GT_FRAME(0x20u);
    u32 result = 0x80440003u;
    if (g_channel_thread_state == 1u) {
        const s32 semaphore = platform::create_event_flag(game, text_08C95D18, 0x200u, 0u, 0u);
        g_mixer_event_flag = semaphore;
        if (semaphore < 0) {
            result = semaphore;
        } else {
            g_mixer_thread_stop_flag = 0u;
            const s32 thread = platform::create_thread(game, text_08C95D28, 0x08B83234u, argument_value, 0x200, 0u, 0u);
            u32 error = thread != 0x80020193u ? 0x80440003u : 0x80440012u;
            g_mixer_thread_handle = thread;
            bool started = false;
            if (thread >= 0) {
                g_mixer_thread_argument = argument_value;
                started = platform::start_thread(game, thread, 0xC, &g_mixer_thread_handle) == 0;
                error = 0x80440003u;
            }
            if (started) {
                platform::delay_thread(game, 0x2710u);
                g_channel_thread_state = 3u;
                result = 0u;
            } else {
                platform::delete_event_flag(game, g_mixer_event_flag);
                g_mixer_event_flag = 0xFFFFFFFFu;
                result = error;
            }
        }
    }
    return result;
}

// In state 3: resets eight entries, frees the handle and moves to state 1; answers 0 on success, 0x80440004 otherwise.
GT_FUNCTION(0x08B826A0u, shut_down_channel_thread, Word, (Game &game)) {
    GT_FRAME(0x20u);
    if (g_channel_thread_state != 3u) {
        return 0x80440004u;
    }
    for (u32 index = 0u; index < 8u; ++index) stop_channel(game, index);
    const u32 handle = g_mixer_event_flag;
    g_mixer_thread_stop_flag = 1u;
    platform::set_event_flag(game, handle, 1u);
    platform::wait_thread_end(game, g_mixer_thread_handle, 0u);
    platform::delete_thread(game, g_mixer_thread_handle);
    const u32 last = g_mixer_event_flag;
    g_mixer_thread_stop_flag = 0u;
    g_channel_thread_state = 1u;
    platform::delete_event_flag(game, last);
    g_mixer_event_flag = 0xFFFFFFFFu;
    return 0u;
}

// Stores an 8-entry record (index 0..7, 0x40 bytes each, table 0x08D73CD4) from two pointers (or one shared handle when
// flags & 0x400) and flags; answers a 0x8044000x status on failure, 0 after writing the record.
GT_FUNCTION(0x08B82764u, set_channel_data, Word, (Game &game, u32 index, u32 first, u32 second, u32 flags)) {
    GT_FRAME(0x20u);
    if (index >= 8u) {
        return 0x80440005u;
    }
    if (second > 0x01800000u) {
        return 0x80440007u;
    }
    // The callee gets the failed range test (0) and the status prefix left in the second and third argument registers.
    if (is_channel_playing(game, index) != 0u) {
        return 0x80440009u;
    }
    const bool shared = (flags & 0x400u) != 0u;
    if (shared ? first != 0u : first == 0u) {
        return 0x80440006u;
    }
    if (shared ? second != 0u : second == 0u) {
        return 0x80440007u;
    }
    const Ptr<Object_08B82764_record> record = table_sound_channel_state + index * 0x40u;
    record->f0 = shared ? 0u : first;
    record->f4 = shared ? 0u : second;
    record->f8 = 0x1000u;
    record->fC = 0x1000u;
    record->f10 = 0u;
    record->f14 = 0u;
    record->flags = flags;
    record->f1C = 0u;
    record->f20 = 0u;
    record->f24 = 0u;
    record->f28 = 0u;
    record->f2C = 0u;
    record->f30 = 0u;
    record->f32 = 0u;
    record->f38 = 0x70u;
    record->f3C = 0u;
    return 0u;
}

// Sets the stick position of one of eight channels, scaled from 0..127; returns an error code or 0.
GT_FUNCTION(0x08B828ACu, set_channel_volume, Word, (Game &game, u32 channel, u32 first, u32 second)) {
    u32 result = 0u;
    if (channel >= 8u) {
        result = 0x80440005u;
    } else if (first >= 0x80u || second >= 0x80u) {
        result = 0x8044000Au;
    } else {
        const Ptr<Object_08B828AC_entry> entry = table_sound_channel_state + (channel << 6);
        entry->second_volume = static_cast<u32>(static_cast<s32>(second << 12) / 127);
        entry->first_volume = static_cast<u32>(static_cast<s32>(first << 12) / 127);
    }
    return result;
}

// Writes the two sizes of entry a0 in 32-unit blocks to *a1 and *a2; returns 0 or an error code.
GT_FUNCTION(0x08B82940u, get_channel_volume, Word, (Game &game, u32 index, Ptr<u32> first, Ptr<u32> second)) {
    if (index >= 8u) {
        return 0x80440005u;
    }
    if (first == 0 || second == 0) {
        return 0x8044000Au;
    }
    const Ptr<Object_08B82940_entry> entry = table_sound_channel_state + (index << 6);
    const s32 head = static_cast<s32>(entry->f8);
    s32 head_blocks = 0;
    if (head > 0) head_blocks = head < 0x80 ? head / 32 : (head - 1) / 32;
    *first = static_cast<u32>(head_blocks);
    const s32 tail = static_cast<s32>(entry->tail_volume);
    s32 tail_blocks = 0;
    if (tail > 0) tail_blocks = tail < 0x80 ? tail / 32 : (tail - 1) / 32;
    *second = static_cast<u32>(tail_blocks);
    return 0u;
}

// Stores capacity a1 and a2 into slot a0 when both are at most 0x1000.
GT_FUNCTION(0x08B82A1Cu, set_channel_volume_raw, Word, (Game &game, u32 slot, u32 first, u32 second)) {
    u32 result = 0x80440005u;
    if (slot < 8u) {
        result = 0x8044000Au;
        if (first < 0x1001u && second < 0x1001u) {
            const Ptr<Object_08B82A1C_entry> entry = table_sound_channel_state + (slot << 6);
            entry->second_raw_volume = second;
            result = 0u;
            entry->f8 = first;
        }
    }
    return result;
}

// Reads back the two values of slot a0 into *a1 and *a2.
GT_FUNCTION(0x08B82A70u, get_channel_volume_raw, Word, (Game &game, u32 slot, Ptr<Object_08B82A70_1> first, Ptr<Object_08B82A70_2> second)) {
    u32 result = 0x80440005u;
    if (slot < 8u) {
        result = 0x8044000Au;
        if (first != 0u && second != 0u) {
            const Ptr<Object_08B82A70_entry> entry = table_sound_channel_state + (slot << 6);
            result = 0u;
            first->first_raw_volume = entry->f8;
            second->second_raw_volume = entry->fC;
        }
    }
    return result;
}

// Bytes a slot has consumed.
GT_FUNCTION(0x08B82AC4u, get_channel_consumed_bytes, Word, (Game &game, u32 index, Ptr<u32> out)) {
    u32 status = 0x80440005u;
    if (index < 0x8u) {
        const Ptr<Object_08B82AC4_entry> entry = (index << 6) + table_sound_channel_state;
        status = 0x8044000Cu;
        if (out != 0u) {
            if (entry->f1C == 0u || (entry->flags & 0x400u) != 0u) {
                *out = 0u;
            } else {
                const u32 start = entry->f20;
                const u32 end = entry->end;
                *out = end - start;
            }
            status = 0u;
        }
    }
    return status;
}

// Returns the word at +0x1C of entry `index` (64-byte entries, 8 of them) of the table at 0x08D73CD4, or 0x80440005 out of range.
GT_FUNCTION(0x08B82B28u, is_channel_playing, Word, (Game &game, u32 index)) {
    if (index >= 8u) {
        return 0x80440005u;
    }
    return word(game, table_sound_channel_state + index * 0x40u + 0x1Cu);
}

// 0x08B82B54: seed one of the eight 0x40-byte grid cells (and its 0x08D73ED4 twin) with two scaled coordinates.
GT_FUNCTION(0x08B82B54u, play_channel, Word, (Game &game, u32 index, u32 x, u32 y)) {
    GT_FRAME(0x10u);
    if (index >= 8u) { return (0x8044u << 16) | 5u;  }
    if (x >= 0x80u) { return (0x8044u << 16) | 0xAu;  }
    if (y >= 0x80u) { return (0x8044u << 16) | 0xAu;  }
    const Ptr<Object_08B82B54_cell> cell = table_sound_channel_state + (index << 6);
    if (cell->f0 == 0u && (cell->f18 & 0x400u) == 0u) {
        return (0x8044u << 16) | 6u;
    }
    if (cell->f1C != 0u) {
        const Ptr<Object_08B82B54_twin> twin = table_sound_channel_requests + (index << 6);
        twin->f1C = 1u;
        twin->f2C = 0u;
        twin->f20 = 0u;
        twin->f30 = 0u;
        twin->f32 = 0u;
        cell->f18 |= 0x00110000u;
        twin->f8 = static_cast<u32>(scaled_coord(x));
        twin->y_coord = static_cast<u32>(scaled_coord(y));
        twin->f28 = 0u;
        return 0u;
    }
    const u32 owner = g_mixer_event_flag;
    cell->f30 = 0u;
    cell->f1C = 1u;
    cell->f2C = 0u;
    cell->f20 = 0u;
    cell->f32 = 0u;
    cell->x_coord = static_cast<u32>(scaled_coord(x));
    cell->y_coord = static_cast<u32>(scaled_coord(y));
    cell->f28 = 0u;
    platform::set_event_flag(game, owner, 1u);
    return 0u;
}

// Claims a 64-byte request slot for a transfer and wakes its worker; returns zero or an error code.
GT_FUNCTION(0x08B82CCCu, play_channel_raw_volume, Word, (Game &game, u32 channel, u32 buffer, u32 size)) {
    GT_FRAME(0x10u);
    if (!(channel < 0x8u)) {
        return 0x80440005u;
    }
    if (!(buffer < 0x1001u) || !(size < 0x1001u)) {
        return 0x8044000Au;
    }
    const Ptr<Object_08B82CCC_entry> entry = table_sound_channel_state + (channel << 6);
    if (entry->f0 == 0u && (entry->f18 & 0x400u) == 0u) {
        return 0x80440006u;
    }
    const u32 waiting = entry->waiting;
    const Ptr<Object_08B82CCC_request> request = table_sound_channel_requests + (channel << 6);
    if (waiting != 0u) {
        const u32 flags = entry->f18;
        request->buffer = buffer;
        request->f1C = 1u;
        request->size = size;
        entry->f18 = flags | 0x00110000u;
        request->f2C = 0u;
        request->f20 = 0u;
        request->f30 = 0u;
        request->f32 = 0u;
        request->f28 = 0u;
    } else {
        const u32 semaphore = g_mixer_event_flag;
        entry->f30 = 0u;
        entry->waiting = 1u;
        entry->buffer = buffer;
        entry->size = size;
        entry->f2C = 0u;
        entry->f20 = 0u;
        entry->f32 = 0u;
        entry->f28 = 0u;
        platform::set_event_flag(game, semaphore, 1u);
    }
    return 0u;
}

GT_FUNCTION(0x08B82DD4u, stop_channel, Void, (Game &game, u32 index)) {
    // Stops one of the eight channels; returns an error code for a bad index.
    const Ptr<Object_08B82DD4_channel> channel = (index << 6) + table_sound_channel_state;
    if (!(index < 8)) {
        return;
    }
    const u32 busy = channel->f1C;
    const Ptr<Object_08B82DD4_shadow> shadow = (index << 6) + table_sound_channel_requests;
    if (busy != 0) {
        const u32 flags = channel->f18;
        shadow->f2C = 0;
        shadow->busy = 0;
        channel->f18 = flags | 0x120000u;
        shadow->f20 = 0;
        shadow->f30 = 0;
        shadow->f32 = 0;
        shadow->f28 = 0;
    } else {
        channel->f2C = 0;
        channel->f20 = 0;
        channel->f30 = 0;
        channel->f32 = 0;
        channel->f28 = 0;
    }
}

// 0x08B82E54 (a0 = an index, a1 = a length in samples; v0 = a state word): with the index above 3 the answer is 0x80440010; otherwise 0x80440011 unless
// the length minus 0x40 is above 0xFF80 or its low six bits are set; else sceAudioSetChannelDataLen (platform::audio_set_channel_data_len) gets the channel, from the table
// at 0x08D740EC indexed by a0, and the length, and its result is the answer.
GT_FUNCTION(0x08B82E54u, SoundLibrary_set_channel_length, Void, (Game &game, u32 channel, u32 length)) {
    GT_FRAME(0x10u);
    if (channel < 4u) {
        if (length - 0x40u <= 0xFF80u && (length & 0x3Fu) == 0u)
            platform::audio_set_channel_data_len(game, word(game, table_sound_channel_handles + 4u * channel), length);
    }
}

// 0x08B82EC4 (a0 = an index, a1 / a2 = two unsigned bounds; v0 = a state word): with the index above 3, or either bound above 0x8000, the answer is
// the constant 0x80440010 (index out of range) or 0x8044000A; otherwise sceAudioChangeChannelVolume (platform::audio_change_channel_volume) gets the entry of the table at
// 0x08D740EC indexed by a0 and both bounds, and its result is the answer.
GT_FUNCTION(0x08B82EC4u, SoundLibrary_set_channel_volume, Void, (Game &game, u32 channel, u32 left, u32 right)) {
    GT_FRAME(0x10u);
    u32 result = 0x80440010u;
    if (channel < 4u) {
        result = 0x8044000Au;
        if (left <= 0x8000u && right <= 0x8000u) 
            result = platform::audio_change_channel_volume(game, word(game, table_sound_channel_handles + 4u * channel), left, right);
    }
}

// 0x08B82F2C (a0 = index, a1, a2): index >= 4 gives 0x80440010; index < 4 gives 0x8044000A, and when a1 and a2 are both
// <= 0x8000 (unsigned) v0 = platform::audio_output_panned(word(0x08D740EC + 4 * index)).
GT_FUNCTION(0x08B82F2Cu, output_panned_audio, Word, (Game &game, u32 index, u32 x, u32 y, u32 buffer)) {
    GT_FRAME(0x10u);
    u32 result = 0x80440010u;
    if (index < 4u) {
        result = 0x8044000Au;
        if (x <= 0x8000u && y <= 0x8000u) {
            const u32 entry = table_sound_channel_handles[index];
            result = platform::audio_output_panned(game, entry, x, y, buffer);
        }
    }
    return result;
}

// 0x08B82F94 (a0 = an index, a1 / a2 = two unsigned bounds; v0 = a state word): with the index above 3, or either bound above 0x8000, the answer is
// the constant 0x80440010 (index out of range) or 0x8044000A; otherwise the entry of the table at 0x08D740EC indexed by a0 is passed to
// platform::audio_output_panned_blocking and its result is the answer.
GT_FUNCTION(0x08B82F94u, SoundLibrary_play_and_wait, Void, (Game &game, u32 channel, u32 left, u32 right, Ptr<Object_08AEC210> buffer)) {
    GT_FRAME(0x10u);
    u32 result = 0x80440010u;
    if (channel < 4u) {
        result = 0x8044000Au;
        if (left <= 0x8000u && right <= 0x8000u) result = platform::audio_output_panned_blocking(game, word(game, table_sound_channel_handles + 4u * channel), left, right, buffer);
    }
}

// When the word at 0x08D72E4C is 1, frees the handle at 0x08D740D8 and the three at 0x08D740EC with platform::audio_ch_release(handle, 1),
// then clears three words; answers 0x80440002 unless it ran, then 0.
GT_FUNCTION(0x08B82FFCu, SoundLibrary_release_channels, Void, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_channel_thread_state == 1u) {
        platform::audio_ch_release(game, g_first_audio_channel);
        const Ptr<Object_08B82FFC_table> table = pointer_cast<Object_08B82FFC_table>(table_sound_channel_handles);
        platform::audio_ch_release(game, table->f0);
        platform::audio_ch_release(game, table->f4);
        platform::audio_ch_release(game, table->f8);
        g_channel_data_2 = 0u;
        g_channel_thread_state = 0u;
        g_channel_data_1 = 0u;
    }
}

// Sets the low byte of slot a0's field +0x18 to a1 (1 or 2); returns 0 or an error code.
GT_FUNCTION(0x08B83080u, set_channel_mode, Word, (Game &game, u32 slot, u32 value)) {
    u32 result = 0x80440005u;
    if (slot < 8u) {
        const Ptr<Object_08B83080_entry> entry = table_sound_channel_state + (slot << 6);
        result = 0x80440008u;
        if (value - 1u < 2u) {
            const u32 flags = entry->flags;
            result = 0u;
            entry->flags = (flags & ~0xFFu) | value;
        }
    }
    return result;
}

// 0x08B830D0 (a0 = a slot number): slots 0-7 of a table of 64-byte records. A record whose word +0x1C is nonzero gets 0x00140000 ORed
// into its word +0x18 and the companion word +0x1C (0x08D73ED4 + slot * 64) cleared. Returns 0 for a valid slot (the result register is
// zeroed in a delay slot whatever the record holds) and 0x80440005 for a slot number of 8 or more.
GT_FUNCTION(0x08B830D0u, set_slot_record_flags, Word, (Game &game, u32 slot)) {
    constexpr u32 kRecords = table_sound_channel_state;
    constexpr u32 kCompanions = table_sound_channel_requests;
    const u32 offset = slot << 6;
    u32 result = 0x80440005u;
    if (slot < 8u) {
        result = 0u;
        const Ptr<Object_08B830D0_record> record = kRecords + offset;
        if (record->f1C != 0u) {
            const u32 flags = record->flags;
            put(game, kCompanions + offset + 0x1Cu, 0u);
            record->flags = flags | 0x00140000u;
        }
    }
    return result;
}

// Releases one of the eight slots once, signalling the shared semaphore.
GT_FUNCTION(0x08B83124u, activate_channel, Word, (Game &game, u32 index)) {
    const Ptr<Object_08B83124_entry> entry = (index << 6) + table_sound_channel_state;
    GT_FRAME(0x10u);
    if (!(index < 0x8u)) {
        return 0x80440005u;
    }
    if (entry->f1C == 0u) {
        const u32 semaphore = g_mixer_event_flag;
        entry->f1C = 1u;
        platform::set_event_flag(game, semaphore, 1u);
    }
    return 0u;
}

// Runs the per-slot routine for slots 0 to 7.
GT_FUNCTION(0x08B83184u, stop_all_channels, Word, (Game &game)) {
    GT_FRAME(0x10u);
    for (s32 slot = 0; slot < 0x8; ++slot) stop_channel(game, static_cast<u32>(slot));
    return 0u;
}

// Calls platform::audio_change_channel_config(table[index]) on the table of pointers at 0x08D740EC when index (a0) < 4 (unsigned); v0 is then the
// callee's result (0x80440010 if it leaves v0 alone), and 0x80440010 when the index is out of range.
GT_FUNCTION(0x08B831BCu, SoundLibrary_set_channel_format, Void, (Game &game, u32 channel, u32 format)) {
    GT_FRAME(0x10u);
    if (channel >= 4u) {
        return;
    }
    const u32 entry = table_sound_channel_handles[channel];
    platform::audio_change_channel_config(game, entry, format);
}

// Calls the system routine on one of four handles; an error code for a bad index.
GT_FUNCTION(0x08B831F8u, get_output_remaining_samples, Word, (Game &game, u32 index)) {
    const Ptr<u32> slot = table_sound_channel_handles + index * 4u;
    GT_FRAME(0x10u);
    if (index < 0x4u) return platform::audio_get_channel_rest_length(game, *slot);
    return 0x80440010u;
}

// The sound mixer thread: while the gate at 0x08D72E50 is zero it mixes 8 channels into one of two 16-row buffers and
// queues it. `output` is the output object (its queue at +4). Returns 0.
GT_FUNCTION(0x08B83234u, run_mixer_thread, Word, (Game &game, u32, u32 output)) {
    GT_FRAME(0x50u);
    // The loop state lives in the frame and is read back from there, as the original does after its calls.
    GT_LOCAL(u32, output_slot, 0u);
    GT_LOCAL(u32, pass_slot, 4u);
    GT_LOCAL(u32, any_slot, 8u);
    GT_LOCAL(u32, row_index_slot, 0xCu);
    GT_LOCAL(u32, playing_slot, 0x10u);
    GT_LOCAL(u32, pass_times_8_slot, 0x14u);
    GT_LOCAL(u32, row_offset_slot, 0x18u);
    GT_LOCAL(u32, cursor_slot, 0x1Cu);
    output_slot = output;
    pass_slot = 0u;
    while (g_mixer_thread_stop_flag == 0u) {
        const u32 pass = pass_slot;
        any_slot = 0u;
        pass_times_8_slot = pass * 8u;
        row_offset_slot = (pass * 8u - pass) * 0x100u;
        row_index_slot = 0u;
        s32 next_row;
        do {
            const Ptr<Object_08B83234_row> row = row_offset_slot + data_mixer_base_offset;
            playing_slot = 0u;
            for (u32 i = 0u; i < 0x70u; ++i) put8(game, row + i, 0u);
            cursor_slot = kMixerChannels;
            for (u32 slot = 0u; slot < 8u; ++slot) {
                const Ptr<Object_08B83234_channel> channel = kMixerChannels + slot * 0x40u;
                if (channel->f1C != 0u) {
                    const u32 playing = playing_slot;
                    const u32 flags = channel->flags;
                    playing_slot = playing + 1u;
                    if ((flags & 0x400u) == 0u) {
                        if ((flags & 0x100u) != 0u) {
                            stage_pcm_channel(game, channel, flags, address_of(cursor_slot));
                        } else {
                            stage_encoded_channel(game, channel);
                        }
                    }
                    mix_channel_into_row(game, slot, row);
                }
                cursor_slot = cursor_slot + 0x40u;
            }
            next_row = signed_of(row_index_slot + 1u);
            const u32 any = any_slot | playing_slot;
            const u32 next_offset = row_offset_slot + 0x70u;
            row_index_slot = static_cast<u32>(next_row);
            any_slot = any;
            row_offset_slot = next_offset;
        } while (next_row < 16);
        if (any_slot == 0u) platform::wait_event_flag(game, g_mixer_event_flag, 1u, 0x20u, 0u, 0u);
        const u32 buffer = (pass_times_8_slot - pass_slot) * 0x100u + data_mixer_base_offset;
        platform::audio_output_blocking(game, word(game, output_slot + 4u), 0x8000u, buffer);
        pass_slot = pass_slot ^ 1u;
    }
    platform::audio_output_blocking(game, word(game, output_slot + 4u), 0u, 0u);
    platform::exit_thread(game, 0);
    return 0u;
}

}  // namespace gt::game
