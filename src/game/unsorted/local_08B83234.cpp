// Functions that share the helpers of this file.
#include "gt/types/08B8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kMixerChannels = 0x08D73CD4u;       // 8 channels of 0x40 bytes
constexpr u32 kMixerPending = 0x08D73ED4u;        // the changes waiting for a fade to end, one per channel
constexpr u32 kMixerEncodedBlock = 0x08D740E0u;   // holds the address of the 0x10-byte block to decode
constexpr u32 kMixerSampleBuffer = 0x08D740E4u;   // holds the address of the 0x70-byte sample stage

void load_encoded_block(Game &game, u32 from) {
    const u32 to = word(game, kMixerEncodedBlock);
    for (u32 i = 0u; i < 0x10u; ++i) put8(game, to + i, u8_at(game, from + i));
}

// Decodes the loaded block and moves the channel on as the block's flag says (3: back to the loop start, 6: marks the loop start).
void decode_channel_block(Game &game, u32 stage, u32 channel) {
    const u32 result = func_08B83B50(game, stage, word(game, kMixerEncodedBlock), channel + 0x30u);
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
            func_08B83B24(game, stage, source + offset, size);
            put(game, channel + 0x20u, word(game, channel + 0x20u) + size);
        } else {
            func_08B83B00(game, stage, 0u, 0x70u);
            const u32 offset_now = word(game, channel + 0x20u);
            const u32 length_now = word(game, channel + 4u);
            func_08B83B24(game, stage, source + offset_now, length_now - offset_now);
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
        func_08B83B24(game, stage, source + offset, taken);
        put(game, channel + 0x20u, 0u);
        u32 rest = size - taken;
        for (;;) {
            const u32 whole = word(game, looped + 4u);
            if (!(signed_of(whole) < signed_of(rest))) break;
            func_08B83B24(game, stage + taken, source, whole);
            const u32 copied = word(game, looped + 4u);
            taken += copied;
            rest -= copied;
        }
        func_08B83B24(game, stage + taken, source, rest);
        put(game, looped + 0x20u, word(game, looped + 0x20u) + rest);
        return;
    }
    const u32 offset = word(game, channel + 0x20u);
    if (signed_of(offset + size) < signed_of(length)) {
        func_08B83B24(game, stage, source + offset, size);
        put(game, channel + 0x20u, word(game, channel + 0x20u) + size);
    } else {
        const u32 tail = length - offset;
        func_08B83B24(game, stage, source + offset, tail);
        put(game, channel + 0x20u, 0u);
        const u32 head = size - tail;
        func_08B83B24(game, stage + tail, source, head);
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
        func_08B83B50(game, stage, word(game, kMixerEncodedBlock), channel + 0x30u);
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

} // namespace

// The sound mixer thread: while the gate at 0x08D72E50 is zero it mixes 8 channels into one of two 16-row buffers and
// queues it. `output` is the output object (its queue at +4). Returns 0.
GT_FUNCTION(0x08B83234u, func_08B83234, Word, (Game &game, u32, u32 output)) {
    Frame frame(game, 0x50u);
    // The loop state lives in the frame and is read back from there, as the original does after its calls.
    const u32 output_slot = frame.at(0u);
    const u32 pass_slot = frame.at(4u);
    const u32 any_slot = frame.at(8u);
    const u32 row_index_slot = frame.at(0xCu);
    const u32 playing_slot = frame.at(0x10u);
    const u32 pass_times_8_slot = frame.at(0x14u);
    const u32 row_offset_slot = frame.at(0x18u);
    const u32 cursor_slot = frame.at(0x1Cu);
    put(game, output_slot, output);
    put(game, pass_slot, 0u);
    while (word(game, 0x08D72E50u) == 0u) {
        const u32 pass = word(game, pass_slot);
        put(game, any_slot, 0u);
        put(game, pass_times_8_slot, pass * 8u);
        put(game, row_offset_slot, (pass * 8u - pass) * 0x100u);
        put(game, row_index_slot, 0u);
        s32 next_row;
        do {
            const Ptr<Object_08B83234_row> row = word(game, row_offset_slot) + 0x08D72ED4u;
            put(game, playing_slot, 0u);
            for (u32 i = 0u; i < 0x70u; ++i) put8(game, row + i, 0u);
            put(game, cursor_slot, kMixerChannels);
            for (u32 slot = 0u; slot < 8u; ++slot) {
                const Ptr<Object_08B83234_channel> channel = kMixerChannels + slot * 0x40u;
                if (channel->f1C != 0u) {
                    const u32 playing = word(game, playing_slot);
                    const u32 flags = channel->f18;
                    put(game, playing_slot, playing + 1u);
                    if ((flags & 0x400u) == 0u) {
                        if ((flags & 0x100u) != 0u) {
                            stage_pcm_channel(game, channel, flags, cursor_slot);
                        } else {
                            stage_encoded_channel(game, channel);
                        }
                    }
                    mix_channel_into_row(game, slot, row);
                }
                put(game, cursor_slot, word(game, cursor_slot) + 0x40u);
            }
            next_row = signed_of(word(game, row_index_slot) + 1u);
            const u32 any = word(game, any_slot) | word(game, playing_slot);
            const u32 next_offset = word(game, row_offset_slot) + 0x70u;
            put(game, row_index_slot, static_cast<u32>(next_row));
            put(game, any_slot, any);
            put(game, row_offset_slot, next_offset);
        } while (next_row < 16);
        if (word(game, any_slot) == 0u) call_address(game, 0x08C7AA10u, {word(game, 0x08D740E8u), 1u, 0x20u, 0u, 0u});
        const u32 buffer = (word(game, pass_times_8_slot) - word(game, pass_slot)) * 0x100u + 0x08D72ED4u;
        call_address(game, 0x08C7ABA0u, {word(game, word(game, output_slot) + 4u), 0x8000u, buffer});
        put(game, pass_slot, word(game, pass_slot) ^ 1u);
    }
    call_address(game, 0x08C7ABA0u, {word(game, word(game, output_slot) + 4u), 0u, 0u});
    call_address(game, 0x08C7AAA8u, {0u});
    return 0u;
}

} // namespace gt::game
