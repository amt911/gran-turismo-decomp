// Structured rewrites of functions from 08B83234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B83234_r2242 {

using namespace gt::game::structured;

namespace {

static constexpr u32 kChannels_r2242 = 0x08D73CD4u;
static constexpr u32 kPending_r2242 = 0x08D73ED4u;
static constexpr u32 kEncodedBlock_r2242 = 0x08D740E0u;
static constexpr u32 kSampleBuffer_r2242 = 0x08D740E4u;

// value / 127 as the compiler open-coded it: (the signed high word of value * scale, plus value) >> 6, plus one for negatives.
static s32 mul_scaled_r2242(s32 value, u32 scale) {
    const s32 high = high_product_signed(value, signed_of(scale));
    return (signed_of(static_cast<u32>(high) + static_cast<u32>(value)) >> 6) - (value >> 31);
}

// 0x08B83544: adds the 28 samples of the sample buffer to the 28 stereo frames of `row` with the channel's gain, after
// advancing its fade (0x7F when not fading; when the fade reaches its length the pending parameters are applied).
// The loop is entered with the flags word in hand, so a finished fade is seen before the gain is reloaded.
static void mix_channel_r2242(Runtime &rt, u32 slot, u32 row) {
    const u32 channel = kChannels_r2242 + slot * 0x40u;
    const u32 pending = kPending_r2242 + slot * 0x40u;
    const u32 samples = word(rt, kSampleBuffer_r2242);
    for (u32 i = 0u; i < 0x1Cu; ++i) {
        u32 flags = word(rt, channel + 0x18u);
        if ((flags & 0x100000u) == 0u) {
            put(rt, channel + 0x34u, 0x7Fu);
        } else {
            const u32 length = word(rt, channel + 0x38u);
            const u32 position = word(rt, channel + 0x3Cu);
            const s32 gain = quotient(signed_of((length - position) * 0x7Fu), signed_of(length));
            put(rt, channel + 0x34u, static_cast<u32>(gain));
            if (gain < 0) put(rt, channel + 0x34u, 0u);
            const u32 next = position + 1u;
            put(rt, channel + 0x3Cu, next);
            if (!(signed_of(next) < signed_of(length))) {
                flags = with_bit_field(flags, 0u, 20u, 1u);
                put(rt, channel + 0x18u, flags);
                put(rt, channel + 0x3Cu, 0u);
                if ((flags & 0x10000u) != 0u) {
                    flags = with_bit_field(flags, 0u, 16u, 1u);
                    put(rt, channel + 0x18u, flags);
                    put(rt, channel + 0x1Cu, word(rt, pending + 0x1Cu));
                    put(rt, channel + 0x20u, word(rt, pending + 0x20u));
                    put(rt, channel + 8u, word(rt, pending + 8u));
                    put(rt, channel + 0xCu, word(rt, pending + 0xCu));
                    put16(rt, channel + 0x30u, u16_at(rt, pending + 0x30u));
                    put16(rt, channel + 0x32u, u16_at(rt, pending + 0x32u));
                    put(rt, channel + 0x28u, word(rt, pending + 0x28u));
                    put(rt, channel + 0x2Cu, word(rt, pending + 0x2Cu));
                } else if ((flags & 0x20000u) != 0u) {
                    flags = with_bit_field(flags, 0u, 17u, 1u);
                    put(rt, channel + 0x18u, flags);
                    put(rt, channel + 0x1Cu, word(rt, pending + 0x1Cu));
                    put(rt, channel + 0x20u, word(rt, pending + 0x20u));
                    put16(rt, channel + 0x30u, u16_at(rt, pending + 0x30u));
                    put16(rt, channel + 0x32u, u16_at(rt, pending + 0x32u));
                    put(rt, channel + 0x28u, word(rt, pending + 0x28u));
                    put(rt, channel + 0x2Cu, word(rt, pending + 0x2Cu));
                } else if ((flags & 0x40000u) != 0u) {
                    flags = with_bit_field(flags, 0u, 18u, 1u);
                    put(rt, channel + 0x18u, flags);
                    put(rt, channel + 0x1Cu, word(rt, pending + 0x1Cu));
                }
            }
        }
        const u32 now = word(rt, channel + 0x18u);
        const u32 gain = word(rt, channel + 0x34u);
        const u32 frame_address = row + i * 4u;
        s32 left_level = mul_scaled_r2242(signed_of(word(rt, channel + 8u) * gain), 0x81020409);
        s32 right_level = mul_scaled_r2242(signed_of(word(rt, channel + 0xCu) * gain), 0x81020409);
        s32 left_part;
        s32 right_part;
        if ((now & 0x300u) == 0x300u) {
            left_part = signed_of(static_cast<u32>(left_level) * static_cast<u32>(s16_at(rt, samples + i * 4u))) / 4096;
            right_part = signed_of(static_cast<u32>(right_level) * static_cast<u32>(s16_at(rt, samples + i * 4u + 2u))) / 4096;
        } else {
            const s32 sample = s16_at(rt, samples + i * 2u);
            left_part = signed_of(static_cast<u32>(left_level) * static_cast<u32>(sample)) / 4096;
            right_part = signed_of(static_cast<u32>(right_level) * static_cast<u32>(sample)) / 4096;
        }
        s32 left = s16_at(rt, frame_address) + left_part;
        s32 right = s16_at(rt, frame_address + 2u) + right_part;
        if (left > 0x7FFF) left = 0x7FFF;
        if (left < -0x8000) left = -0x8000;
        if (right > 0x7FFF) right = 0x7FFF;
        if (right < -0x8000) right = -0x8000;
        put16(rt, frame_address, static_cast<u32>(left));
        put16(rt, frame_address + 2u, static_cast<u32>(right));
    }
}

// Copies the channel's next 16 encoded bytes into the encoded-block buffer.
static void load_block_r2242(Runtime &rt, u32 from) {
    const u32 to = word(rt, kEncodedBlock_r2242);
    for (u32 i = 0u; i < 0x10u; ++i) put8(rt, to + i, u8_at(rt, from + i));
}

// Decodes the loaded block with 0x08B83B50 and moves the cursor +0x20 by the answer: 3 puts the end of the loop in +0x14 and
// returns to its start; 6 records the loop start in +0x10 and steps on; else it steps on.
static void decode_block_r2242(Runtime &rt, AllegrexContext &ctx, u32 stage, u32 channel) {
    const u32 result = call(rt, ctx, 0x08B83B50u, {stage, word(rt, kEncodedBlock_r2242), channel + 0x30u});
    if (result == 3u) {
        const u32 end = word(rt, channel + 0x20u);
        put(rt, channel + 0x14u, end);
        put(rt, channel + 0x20u, word(rt, channel + 0x10u));
    } else if (result == 6u) {
        const u32 start = word(rt, channel + 0x20u);
        put(rt, channel + 0x20u, start + 0x10u);
        put(rt, channel + 0x10u, start);
    } else {
        put(rt, channel + 0x20u, word(rt, channel + 0x20u) + 0x10u);
    }
}

} // namespace

// The sound mixer thread: while the gate at 0x08D72E50 is zero it mixes 8 channels into one of two 16-row buffers and
// queues it. a1 is the output object (its queue at +4). Returns 0.
void func_08B83234(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    Saved(rt, ctx, frame, {{31u, 0x44u}, {30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u},
                           {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    // The loop state lives in the frame and is read back from there, as the original does after its calls.
    const u32 output_slot = frame.at(0u);
    const u32 pass_slot = frame.at(4u);
    const u32 any_slot = frame.at(8u);
    const u32 row_index_slot = frame.at(0xCu);
    const u32 playing_slot = frame.at(0x10u);
    const u32 pass_times_8_slot = frame.at(0x14u);
    const u32 row_offset_slot = frame.at(0x18u);
    const u32 cursor_slot = frame.at(0x1Cu);
    put(rt, output_slot, argument(ctx, 1));
    put(rt, pass_slot, 0u);
    while (word(rt, 0x08D72E50u) == 0u) {
        const u32 pass = word(rt, pass_slot);
        put(rt, any_slot, 0u);
        put(rt, pass_times_8_slot, pass * 8u);
        put(rt, row_offset_slot, (pass * 8u - pass) * 0x100u);
        put(rt, row_index_slot, 0u);
        s32 next_row;
        do {
            const u32 row = word(rt, row_offset_slot) + 0x08D72ED4u;
            put(rt, playing_slot, 0u);
            for (u32 i = 0u; i < 0x70u; ++i) put8(rt, row + i, 0u);
            put(rt, cursor_slot, kChannels_r2242);
            for (u32 slot = 0u; slot < 8u; ++slot) {
                const u32 channel = kChannels_r2242 + slot * 0x40u;
                if (word(rt, channel + 0x1Cu) != 0u) {
                    const u32 playing = word(rt, playing_slot);
                    const u32 flags = word(rt, channel + 0x18u);
                    put(rt, playing_slot, playing + 1u);
                    if ((flags & 0x400u) == 0u) {
                        if ((flags & 0x100u) != 0u) {
                            const u32 source = word(rt, channel);
                            if (source != 0u) {
                                const u32 stage = word(rt, kSampleBuffer_r2242);
                                const u32 size = (flags & 0x200u) != 0u ? 0x70u : 0x38u;
                                if ((flags & 1u) == 0u) {
                                    const u32 offset = word(rt, channel + 0x20u);
                                    if (signed_of(word(rt, channel + 4u)) >= signed_of(offset + size)) {
                                        call(rt, ctx, 0x08B83B24u, {stage, source + offset, size});
                                        put(rt, channel + 0x20u, word(rt, channel + 0x20u) + size);
                                    } else {
                                        call(rt, ctx, 0x08B83B00u, {stage, 0u, 0x70u});
                                        const u32 offset_now = word(rt, channel + 0x20u);
                                        const u32 length_now = word(rt, channel + 4u);
                                        call(rt, ctx, 0x08B83B24u, {stage, source + offset_now, length_now - offset_now});
                                        put(rt, channel + 0x20u, 0u);
                                        put(rt, channel + 0x1Cu, 0u);
                                    }
                                } else {
                                    const u32 length = word(rt, channel + 4u);
                                    if (signed_of(length) < signed_of(size)) {
                                        // A loop shorter than the block: repeat it until the block is full.
                                        const u32 offset = word(rt, channel + 0x20u);
                                        const u32 looped = word(rt, cursor_slot);
                                        u32 taken = length - offset;
                                        call(rt, ctx, 0x08B83B24u, {stage, source + offset, taken});
                                        put(rt, channel + 0x20u, 0u);
                                        u32 rest = size - taken;
                                        for (;;) {
                                            const u32 whole = word(rt, looped + 4u);
                                            if (!(signed_of(whole) < signed_of(rest))) break;
                                            call(rt, ctx, 0x08B83B24u, {stage + taken, source, whole});
                                            const u32 copied = word(rt, looped + 4u);
                                            taken += copied;
                                            rest -= copied;
                                        }
                                        call(rt, ctx, 0x08B83B24u, {stage + taken, source, rest});
                                        put(rt, looped + 0x20u, word(rt, looped + 0x20u) + rest);
                                    } else {
                                        const u32 offset = word(rt, channel + 0x20u);
                                        if (signed_of(offset + size) < signed_of(length)) {
                                            call(rt, ctx, 0x08B83B24u, {stage, source + offset, size});
                                            put(rt, channel + 0x20u, word(rt, channel + 0x20u) + size);
                                        } else {
                                            const u32 tail = length - offset;
                                            call(rt, ctx, 0x08B83B24u, {stage, source + offset, tail});
                                            put(rt, channel + 0x20u, 0u);
                                            const u32 head = size - tail;
                                            call(rt, ctx, 0x08B83B24u, {stage + tail, source, head});
                                            put(rt, channel + 0x20u, head);
                                        }
                                    }
                                }
                            }
                        } else {
                            const u32 data = word(rt, channel);
                            if (data != 0u) {
                                const u32 stage = word(rt, kSampleBuffer_r2242);
                                for (u32 i = 0u; i < 0x70u; ++i) put8(rt, stage + i, 0u);
                                const u32 mode = u8_at(rt, channel + 0x18u);
                                if (mode == 1u) {
                                    const s32 length = s32_at(rt, channel + 4u);
                                    if (length >= 0x10) {
                                        u32 offset = word(rt, channel + 0x20u);
                                        if (length < signed_of(offset + 0x10u)) {
                                            offset = word(rt, channel + 0x10u);
                                            put(rt, channel + 0x20u, offset);
                                        }
                                        load_block_r2242(rt, data + offset);
                                        decode_block_r2242(rt, ctx, stage, channel);
                                    }
                                } else if (mode == 0u) {
                                    const u32 offset = word(rt, channel + 0x20u);
                                    if (s32_at(rt, channel + 4u) < signed_of(offset + 0x10u)) {
                                        put(rt, channel + 0x20u, 0u);
                                        put(rt, channel + 0x1Cu, 0u);
                                    } else {
                                        load_block_r2242(rt, data + offset);
                                        put(rt, channel + 0x20u, word(rt, channel + 0x20u) + 0x10u);
                                        call(rt, ctx, 0x08B83B50u, {stage, word(rt, kEncodedBlock_r2242), channel + 0x30u});
                                    }
                                } else if (mode == 2u) {
                                    const s32 length = s32_at(rt, channel + 4u);
                                    if (length >= 0x10) {
                                        const u32 offset = word(rt, channel + 0x20u);
                                        if (length < signed_of(offset + 0x10u)) {
                                            put(rt, channel + 0x20u, 0u);
                                            put(rt, channel + 0x1Cu, 0u);
                                        } else {
                                            load_block_r2242(rt, data + offset);
                                            decode_block_r2242(rt, ctx, stage, channel);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    mix_channel_r2242(rt, slot, row);
                }
                put(rt, cursor_slot, word(rt, cursor_slot) + 0x40u);
            }
            next_row = signed_of(word(rt, row_index_slot) + 1u);
            const u32 any = word(rt, any_slot) | word(rt, playing_slot);
            const u32 next_offset = word(rt, row_offset_slot) + 0x70u;
            put(rt, row_index_slot, static_cast<u32>(next_row));
            put(rt, any_slot, any);
            put(rt, row_offset_slot, next_offset);
        } while (next_row < 16);
        if (word(rt, any_slot) == 0u) call(rt, ctx, 0x08C7AA10u, {word(rt, 0x08D740E8u), 1u, 0x20u, 0u, 0u});
        const u32 buffer = (word(rt, pass_times_8_slot) - word(rt, pass_slot)) * 0x100u + 0x08D72ED4u;
        call(rt, ctx, 0x08C7ABA0u, {word(rt, word(rt, output_slot) + 4u), 0x8000u, buffer});
        put(rt, pass_slot, word(rt, pass_slot) ^ 1u);
    }
    call(rt, ctx, 0x08C7ABA0u, {word(rt, word(rt, output_slot) + 4u), 0u, 0u});
    call(rt, ctx, 0x08C7AAA8u, {0u});
    give(ctx, 0u);
}

} // namespace st_08B83234_r2242
} // namespace gt::game

GT_DECOMP(0x08B83234u, gt::game::st_08B83234_r2242::func_08B83234, gt::ReturnKind::Word);
