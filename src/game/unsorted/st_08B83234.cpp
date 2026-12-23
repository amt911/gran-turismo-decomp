// Structured rewrites of functions from 08B83234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B83234 {

using namespace gt::game::structured;

namespace {

// A channel is 0x40 bytes: +0 source, +4 length, +8 left volume, +0xC right volume, +0x10 loop start, +0x14 saved cursor,
// +0x18 flags, +0x1C playing, +0x20 cursor, +0x30 decoder history, +0x34 gain (0..127), +0x38 fade length, +0x3C fade position.
static constexpr u32 kSoundChannels_136 = 0x08D73CD4u;
static constexpr u32 kPendingChannels_136 = 0x08D73ED4u;  // the parameters a channel takes when its fade ends
static constexpr u32 kEncodedBlock_136 = 0x08D740E0u;     // pointer to the 16-byte block given to the decoder
static constexpr u32 kSampleBuffer_136 = 0x08D740E4u;     // pointer to the 0x70 bytes of samples to mix

static s32 clamp_sample_136(s32 sample) {
    if (sample > 0x7FFF) return 0x7FFF;
    if (sample < -0x8000) return -0x8000;
    return sample;
}

// Takes the pending parameters of a channel; `volumes` also takes the two volumes.
static void take_pending_136(Runtime &rt, u32 channel, u32 pending, u32 flags, bool volumes) {
    const u32 history_low = u16_at(rt, pending + 0x30u);
    const u32 history_high = u16_at(rt, pending + 0x32u);
    const u32 field_1c = word(rt, pending + 0x1Cu);
    const u32 field_20 = word(rt, pending + 0x20u);
    const u32 left = volumes ? word(rt, pending + 8u) : 0u;
    const u32 right = volumes ? word(rt, pending + 0xCu) : 0u;
    const u32 field_28 = word(rt, pending + 0x28u);
    const u32 field_2c = word(rt, pending + 0x2Cu);
    put(rt, channel + 0x18u, flags);
    put(rt, channel + 0x1Cu, field_1c);
    put(rt, channel + 0x20u, field_20);
    if (volumes) {
        put(rt, channel + 8u, left);
        put(rt, channel + 0xCu, right);
    }
    put16(rt, channel + 0x30u, history_low);
    put16(rt, channel + 0x32u, history_high);
    put(rt, channel + 0x28u, field_28);
    put(rt, channel + 0x2Cu, field_2c);
}

// Advances the fade-out of a channel by one sample and, when it ends, applies what was waiting for it.
static void step_fade_136(Runtime &rt, u32 channel, u32 pending) {
    u32 flags = word(rt, channel + 0x18u);
    if ((flags & 0x100000u) == 0u) {
        put(rt, channel + 0x34u, 127u);
        return;
    }
    const u32 length = word(rt, channel + 0x38u);
    const u32 position = word(rt, channel + 0x3Cu);
    const s32 gain = quotient(signed_of((length - position) * 127u), signed_of(length));
    put(rt, channel + 0x34u, static_cast<u32>(gain));
    if (gain < 0) put(rt, channel + 0x34u, 0u);
    const u32 next = position + 1u;
    put(rt, channel + 0x3Cu, next);
    if (signed_of(next) < signed_of(length)) return;
    flags = with_bit_field(flags, 0u, 20u, 1u);
    put(rt, channel + 0x18u, flags);
    put(rt, channel + 0x3Cu, 0u);
    if ((flags & 0x10000u) != 0u) {
        take_pending_136(rt, channel, pending, with_bit_field(flags, 0u, 16u, 1u), true);
    } else if ((flags & 0x20000u) != 0u) {
        take_pending_136(rt, channel, pending, with_bit_field(flags, 0u, 17u, 1u), false);
    } else if ((flags & 0x40000u) != 0u) {
        const u32 field_1c = word(rt, pending + 0x1Cu);
        put(rt, channel + 0x18u, with_bit_field(flags, 0u, 18u, 1u));
        put(rt, channel + 0x1Cu, field_1c);
    }
}

// Adds the 28 samples of the sample buffer to the 28 stereo frames of `row` with the volumes of the channel.
static void mix_channel_136(Runtime &rt, u32 slot, u32 row) {
    const u32 channel = kSoundChannels_136 + slot * 0x40u;
    const u32 pending = kPendingChannels_136 + slot * 0x40u;
    const u32 samples = word(rt, kSampleBuffer_136);
    for (u32 i = 0u; i < 28u; ++i) {
        step_fade_136(rt, channel, pending);
        const u32 flags = word(rt, channel + 0x18u);
        const u32 gain = word(rt, channel + 0x34u);
        const bool stereo = (flags & 0x100u) != 0u && (flags & 0x200u) != 0u;
        const u32 right_volume = word(rt, channel + 0xCu);
        const u32 left_volume = word(rt, channel + 8u);
        const u32 frame_address = row + i * 4u;
        const s32 left_sample = s16_at(rt, stereo ? samples + i * 4u : samples + i * 2u);
        const s32 right_sample = stereo ? s16_at(rt, samples + i * 4u + 2u) : left_sample;
        const s32 left_level = signed_of(left_volume * gain) / 127;
        const s32 right_level = signed_of(right_volume * gain) / 127;
        const s32 left_part = signed_of(static_cast<u32>(left_level) * static_cast<u32>(left_sample)) / 4096;
        const s32 right_part = signed_of(static_cast<u32>(right_level) * static_cast<u32>(right_sample)) / 4096;
        const s32 left = clamp_sample_136(s16_at(rt, frame_address) + left_part);
        const s32 right = clamp_sample_136(s16_at(rt, frame_address + 2u) + right_part);
        put16(rt, frame_address, static_cast<u32>(left));
        put16(rt, frame_address + 2u, static_cast<u32>(right));
    }
}

// Fills the sample buffer with the next `size` bytes of a PCM channel.
static void stream_pcm_136(Runtime &rt, AllegrexContext &ctx, u32 channel, u32 source, u32 flags, u32 size) {
    const u32 buffer = word(rt, kSampleBuffer_136);
    const s32 chunk = signed_of(size);
    if ((flags & 1u) == 0u) {
        const u32 cursor = word(rt, channel + 0x20u);
        if (signed_of(word(rt, channel + 4u)) < signed_of(cursor + size)) {
            // The last piece of a sound that does not loop: silence, then what is left.
            call(rt, ctx, 0x08B83B00u, {buffer, 0u, 0x70u});
            const u32 position = word(rt, channel + 0x20u);
            const u32 length = word(rt, channel + 4u);
            call(rt, ctx, 0x08B83B24u, {buffer, source + position, length - position, position});
            put(rt, channel + 0x20u, 0u);
            put(rt, channel + 0x1Cu, 0u);
        } else {
            call(rt, ctx, 0x08B83B24u, {buffer, source + cursor, size});
            put(rt, channel + 0x20u, word(rt, channel + 0x20u) + size);
        }
        return;
    }
    const u32 length = word(rt, channel + 4u);
    const u32 cursor = word(rt, channel + 0x20u);
    if (signed_of(length) >= chunk) {
        if (signed_of(cursor + size) < signed_of(length)) {
            call(rt, ctx, 0x08B83B24u, {buffer, source + cursor, size});
            put(rt, channel + 0x20u, word(rt, channel + 0x20u) + size);
            return;
        }
        // Wrap once: the tail of the sound, then its start.
        const u32 tail = length - cursor;
        call(rt, ctx, 0x08B83B24u, {buffer, source + cursor, tail});
        put(rt, channel + 0x20u, 0u);
        const u32 head = size - tail;
        call(rt, ctx, 0x08B83B24u, {buffer + tail, source, head});
        put(rt, channel + 0x20u, head);
        return;
    }
    // A sound shorter than the buffer: repeat it until the buffer is full.
    u32 filled = length - cursor;
    call(rt, ctx, 0x08B83B24u, {buffer, source + cursor, filled});
    put(rt, channel + 0x20u, 0u);
    u32 remaining = size - filled;
    u32 whole = word(rt, channel + 4u);
    while (signed_of(whole) < signed_of(remaining)) {
        call(rt, ctx, 0x08B83B24u, {buffer + filled, source, whole, whole});
        const u32 copied = word(rt, channel + 4u);
        filled += copied;
        remaining -= copied;
        whole = word(rt, channel + 4u);
    }
    call(rt, ctx, 0x08B83B24u, {buffer + filled, source, remaining, whole});
    put(rt, channel + 0x20u, word(rt, channel + 0x20u) + remaining);
}

// Decodes the next 16-byte block of a compressed channel into the sample buffer (cleared first).
static void stream_blocks_136(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 source) {
    const u32 channel = kSoundChannels_136 + slot * 0x40u;
    const u32 history = channel + 0x30u;
    const u32 samples = word(rt, kSampleBuffer_136);
    for (u32 i = 0u; i < 0x70u; ++i) put8(rt, samples + i, 0u);
    const u32 mode = u8_at(rt, channel + 0x18u);
    if (mode > 2u) return;
    u32 cursor;
    if (mode == 1u) {
        const s32 length = s32_at(rt, channel + 4u);
        if (length < 16) return;
        cursor = word(rt, channel + 0x20u);
        const bool wraps = length < signed_of(cursor + 16u);
        if (wraps) cursor = word(rt, channel + 0x10u);
        const u32 block = word(rt, kEncodedBlock_136);
        if (wraps) put(rt, channel + 0x20u, cursor);
        for (u32 i = 0u; i < 16u; ++i) put8(rt, block + i, u8_at(rt, source + cursor + i));
    } else {
        const s32 length = s32_at(rt, channel + 4u);
        if (mode == 2u && length < 16) return;
        cursor = word(rt, channel + 0x20u);
        if (length < signed_of(cursor + 16u)) {
            put(rt, channel + 0x20u, 0u);
            put(rt, channel + 0x1Cu, 0u);
            return;
        }
        const u32 block = word(rt, kEncodedBlock_136);
        for (u32 i = 0u; i < 16u; ++i) put8(rt, block + i, u8_at(rt, source + cursor + i));
    }
    if (mode == 0u) {
        const u32 next = word(rt, channel + 0x20u) + 16u;
        put(rt, channel + 0x20u, next);
        call(rt, ctx, 0x08B83B50u, {samples, word(rt, kEncodedBlock_136), history, next});
        return;
    }
    const u32 status = call(rt, ctx, 0x08B83B50u, {samples, word(rt, kEncodedBlock_136), history, 16u});
    if (status == 3u) {
        // End of the loop: remember where it ended and go back to its start.
        const u32 end = word(rt, channel + 0x20u);
        const u32 start = word(rt, channel + 0x10u);
        put(rt, channel + 0x14u, end);
        put(rt, channel + 0x20u, start);
    } else if (status == 6u) {
        // Start of the loop.
        const u32 start = word(rt, channel + 0x20u);
        put(rt, channel + 0x20u, start + 16u);
        put(rt, channel + 0x10u, start);
    } else {
        put(rt, channel + 0x20u, word(rt, channel + 0x20u) + 16u);
    }
}

} // namespace

// The sound mixer thread: while the gate at 0x08D72E50 is zero it mixes 8 channels into one of two 16-row buffers and queues it.
// a1 is the output object (its queue at +4). Returns 0.
void func_08B83234(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    u32 pass = 0u;
    while (word(rt, 0x08D72E50u) == 0u) {
        const u32 buffer = 0x08D72ED4u + pass * 0x700u;
        u32 any_playing = 0u;
        for (u32 row_index = 0u; row_index < 16u; ++row_index) {
            const u32 row = buffer + row_index * 0x70u;
            u32 playing = 0u;
            for (u32 i = 0u; i < 0x70u; ++i) put8(rt, row + i, 0u);
            for (u32 slot = 0u; slot < 8u; ++slot) {
                const u32 channel = kSoundChannels_136 + slot * 0x40u;
                if (word(rt, channel + 0x1Cu) == 0u) continue;
                const u32 flags = word(rt, channel + 0x18u);
                ++playing;
                if ((flags & 0x400u) == 0u) {
                    const u32 source = word(rt, channel);
                    if ((flags & 0x100u) != 0u) {
                        if (source != 0u) {
                            stream_pcm_136(rt, ctx, channel, source, flags, (flags & 0x200u) != 0u ? 0x70u : 0x38u);
                        }
                    } else if (source != 0u) {
                        stream_blocks_136(rt, ctx, slot, source);
                    }
                }
                mix_channel_136(rt, slot, row);
            }
            any_playing |= playing;
        }
        if (any_playing == 0u) call(rt, ctx, 0x08C7AA10u, {word(rt, 0x08D740E8u), 1u, 0x20u, 0u, 0u});
        call(rt, ctx, 0x08C7ABA0u, {word(rt, output + 4u), 0x8000u, buffer});
        pass ^= 1u;
    }
    call(rt, ctx, 0x08C7ABA0u, {word(rt, output + 4u), 0u, 0u});
    call(rt, ctx, 0x08C7AAA8u, {0u});
    give(ctx, 0u);
}

// Asks the object held at *a2 (virtual +0x4C) for a value and passes it to the virtual +0x84 of a1, with a0 and a1.
// Returns a0.
void func_08B858C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    const u32 holder = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, target);
    const u32 source = word(rt, holder);
    const u32 handler = word(rt, table + 0x84u);
    if (source == 0u) call(rt, ctx, guest::null_object_check, {0x08C97BA4u, target, holder});
    const u32 value = call_virtual(rt, ctx, source, 0x4Cu, {source});
    call_pointer(rt, ctx, handler, {result, target, value});
    give(ctx, result);
}

// Assigns the pointer at a2 to every holder in [a0, a1) except a2 itself. Returns a1 when the range is not empty.
void func_08B85B5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (first == end) return;
    u32 cursor = first;
    do {
        give(ctx, cursor);
        if (source != cursor) call(rt, ctx, guest::holder_reset, {cursor, word(rt, source)});
        cursor += 4u;
    } while (cursor != end);
    give(ctx, cursor);
}

// Destructor of the object at a0: sets its vtable, releases the counted string at +0x14 unless it is the shared empty one,
// runs the base destructor and frees the 0x18 bytes.
void func_08B86254(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = word(rt, object + 0x14u);
    const u32 header = text - 0xCu;
    put(rt, object, 0x08CB7218u);
    if (header != 0x08D74FD0u) {
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    } else {
        give(ctx, 0x08D74FD0u);
    }
    call(rt, ctx, 0x08A780B0u, {object});
    call(rt, ctx, 0x08A5BC54u, {object, 0x18u, 4u});
}

// Copies the 16-byte records of [a0, a1) to a2 (a null destination is not written). Returns the end of the destination.
void func_08B891EC(Runtime &rt, AllegrexContext &ctx) {
    u32 source = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    if (source != end) {
        do {
            if (destination != 0u) {
                const u32 first = word(rt, source);
                const u32 second = word(rt, source + 4u);
                const u32 third = word(rt, source + 8u);
                const u32 fourth = word(rt, source + 0xCu);
                put(rt, destination, first);
                put(rt, destination + 4u, second);
                put(rt, destination + 8u, third);
                put(rt, destination + 0xCu, fourth);
            }
            source += 0x10u;
            destination += 0x10u;
        } while (end != source);
    }
    give(ctx, destination);
}

// Creates a 0x18-byte record (base built from a1, vtable 0x08CD45C8, a3 at +0x14), wraps it in a holder and hands the holder
// to 0x08A7C5C8 for the object a0.
void func_08B89F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    call(rt, ctx, 0x08A80214u, {record, name});
    put(rt, record, 0x08CD45C8u);
    const u32 holder = frame.at(4u);
    put(rt, record + 0x14u, value);
    put(rt, frame.at(0u), record);
    call(rt, ctx, 0x08A5D414u, {holder, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {owner, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

// Fills the holders of the array at (*a0)+0x14 with one new long object per 24-byte element of the vector a1, in order when
// the low byte of a2 is set and reversed when it is not. Returns 0, or 0xAAAAAAAB for an empty vector.
void func_08B8A8A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = argument(ctx, 1);
    const u32 forward = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const s32 bytes = signed_of(word(rt, list + 4u) - word(rt, list));
    const u32 count = static_cast<u32>(bytes >> 3) * 0xAAAAAAABu;  // exact division of the size by 24
    if (count == 0u) {
        give(ctx, 0xAAAAAAABu);
        return;
    }
    u32 index = 0u;
    do {
        const u32 elements = word(rt, list);
        const u32 chosen = forward != 0u ? index : count - 1u - index;
        const u32 object = word(rt, self);
        const u32 element = elements + chosen * 24u;
        const u32 slot = word(rt, object + 0x14u) + index * 4u;
        call(rt, ctx, guest::new_long_object, {frame.at(0u), elements, word(rt, element), word(rt, element + 4u)});
        ++index;
        if (slot != frame.at(0u)) call(rt, ctx, guest::holder_reset, {slot, word(rt, frame.at(0u))});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    } while (index < count);
    give(ctx, 0u);
}

} // namespace st_08B83234
} // namespace gt::game

GT_DECOMP(0x08B83234u, gt::game::st_08B83234::func_08B83234, gt::ReturnKind::Word);
GT_DECOMP(0x08B858C8u, gt::game::st_08B83234::func_08B858C8, gt::ReturnKind::Word);
GT_DECOMP(0x08B85B5Cu, gt::game::st_08B83234::func_08B85B5C, gt::ReturnKind::Word);
GT_DECOMP(0x08B86254u, gt::game::st_08B83234::func_08B86254, gt::ReturnKind::Word);
GT_DECOMP(0x08B891ECu, gt::game::st_08B83234::func_08B891EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B89F70u, gt::game::st_08B83234::func_08B89F70, gt::ReturnKind::Word);
GT_DECOMP(0x08B8A8A8u, gt::game::st_08B83234::func_08B8A8A8, gt::ReturnKind::Word);
