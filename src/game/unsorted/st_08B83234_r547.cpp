// Structured rewrites of functions from 08B83234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B83234_r547 {

using namespace gt::game::structured;

namespace {

// A sound channel is 0x40 bytes: +0 source, +4 length, +8 left volume, +0xC right volume, +0x10 loop start, +0x14 loop end,
// +0x18 flags, +0x1C playing, +0x20 cursor, +0x30 decoder history, +0x34 gain, +0x38 fade length, +0x3C fade position.
// The pending parameters at 0x08D73ED4 are copied over a channel when its fade ends.
static constexpr u32 kChannels_r547 = 0x08D73CD4u;
static constexpr u32 kPending_r547 = 0x08D73ED4u;
static constexpr u32 kEncodedBlock_r547 = 0x08D740E0u;
static constexpr u32 kSampleBuffer_r547 = 0x08D740E4u;

// `mult a, b` then `mult lo, c`: (high_product(a, b) + lo) >> 6 minus the sign of lo (the `mult` sequences in 0x08B83544).
static s32 r547_mul_scaled(s32 value, u32 scale) {
    const u32 lo = static_cast<u32>(value) * scale;
    return signed_of(high_product(static_cast<u32>(value), scale) + lo) / 64 - (value >> 31);
}

// 0x08B83544: adds the 28 samples of the sample buffer to the 28 stereo frames of `row` with the channel's gain, after
// advancing its fade (0x7F when not fading; when the fade reaches its length the pending parameters are applied).
// The loop is entered with the flags word in hand, so a finished fade is seen before the gain is reloaded.
static void r547_mix_channel(Runtime &rt, u32 slot, u32 row) {
    const u32 channel = kChannels_r547 + slot * 0x40u;
    const u32 pending = kPending_r547 + slot * 0x40u;
    const u32 samples = word(rt, kSampleBuffer_r547);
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
        s32 left_level = r547_mul_scaled(signed_of(word(rt, channel + 8u) * gain), 0x81020409);
        s32 right_level = r547_mul_scaled(signed_of(word(rt, channel + 0xCu) * gain), 0x81020409);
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

// 0x08B83B50 on the 16-byte block in the encoded-block buffer, then the cursor +0x20 is moved by the answer: 3 puts the
// end of the loop in +0x14 and returns to its start; 6 records the loop start in +0x10 and steps on; else it steps on.
static void r547_advance_channel(Runtime &rt, AllegrexContext &ctx, u32 channel, u32 slot) {
    const u32 result = call(rt, ctx, 0x08B83B50u, {word(rt, kSampleBuffer_r547), word(rt, kEncodedBlock_r547),
                                                  kChannels_r547 + slot * 0x40u + 0x30u});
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
    const u32 output = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    Saved(rt, ctx, frame, {{31u, 0x44u}, {30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u},
                           {19u, 0x2Cu}, {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    put(rt, frame.at(0u), output);
    u32 pass = 0u;
    put(rt, frame.at(4u), pass);
    while (word(rt, 0x08D72E50u) == 0u) {
        const u32 buffer = 0x08D72ED4u + pass * 0x700u;
        put(rt, frame.at(0x18u), buffer);
        u32 any_playing = 0u;
        put(rt, frame.at(8u), any_playing);
        for (u32 row_index = 0u; row_index < 16u; ++row_index) {
            put(rt, frame.at(0xCu), row_index);
            const u32 row = buffer + row_index * 0x70u;
            put(rt, frame.at(0x14u), row_index * 8u);
            u32 playing = 0u;
            put(rt, frame.at(0x10u), playing);
            for (u32 i = 0u; i < 0x70u; ++i) put8(rt, row + i, 0u);
            u32 channel_address = 0x08D73CD4u;
            put(rt, frame.at(0x1Cu), channel_address);
            for (u32 slot = 0u; slot < 8u; ++slot) {
                const u32 channel = 0x08D73CD4u + slot * 0x40u;
                if (word(rt, channel + 0x1Cu) == 0u) continue;
                const u32 flags = word(rt, channel + 0x18u);
                ++playing;
                put(rt, frame.at(0x10u), playing);
                if ((flags & 0x400u) != 0u) {
                    r547_mix_channel(rt, slot, row);
                } else if ((flags & 0x100u) != 0u) {
                    const u32 source = word(rt, channel);
                    if (source != 0u) {
                        const u32 size = (flags & 0x200u) != 0u ? 0x70u : 0x38u;
                        const u32 offset = word(rt, channel + 0x20u);
                        const u32 length = word(rt, channel + 4u);
                        if ((flags & 1u) == 0u) {
                            if (signed_of(length) >= signed_of(offset + size)) {
                                call(rt, ctx, 0x08B83B24u, {word(rt, 0x08D740E4u), source + offset, size});
                                put(rt, channel + 0x20u, word(rt, channel + 0x20u) + size);
                            } else {
                                call(rt, ctx, 0x08B83B00u, {word(rt, 0x08D740E4u), 0u, 0x70u});
                                const u32 offset_now = word(rt, channel + 0x20u);
                                const u32 length_now = word(rt, channel + 4u);
                                call(rt, ctx, 0x08B83B24u, {word(rt, 0x08D740E4u), source + offset_now, length_now - offset_now});
                                put(rt, channel + 0x20u, 0u);
                                put(rt, channel + 0x1Cu, 0u);
                            }
                        } else if (signed_of(length) < signed_of(size)) {
                            const u32 stage = word(rt, 0x08D740E4u);
                            u32 taken = length - offset;
                            call(rt, ctx, 0x08B83B24u, {stage, source + offset, taken});
                            put(rt, channel + 0x20u, 0u);
                            u32 rest = size - taken;
                            const u32 channel_again = word(rt, frame.at(0x1Cu));
                            for (;;) {
                                const u32 whole = word(rt, channel_again + 4u);
                                if (!(signed_of(whole) < signed_of(rest))) break;
                                call(rt, ctx, 0x08B83B24u, {stage + taken, source, whole});
                                const u32 copied = word(rt, channel_again + 4u);
                                taken += copied;
                                rest -= copied;
                            }
                            call(rt, ctx, 0x08B83B24u, {stage + taken, source, rest});
                            put(rt, channel_again + 0x20u, word(rt, channel_again + 0x20u) + rest);
                        } else if (signed_of(offset + size) < signed_of(length)) {
                            call(rt, ctx, 0x08B83B24u, {word(rt, 0x08D740E4u), source + offset, size});
                            put(rt, channel + 0x20u, word(rt, channel + 0x20u) + size);
                        } else {
                            const u32 stage = word(rt, 0x08D740E4u);
                            const u32 tail = length - offset;
                            call(rt, ctx, 0x08B83B24u, {stage, source + offset, tail});
                            put(rt, channel + 0x20u, 0u);
                            const u32 head = size - tail;
                            call(rt, ctx, 0x08B83B24u, {stage + tail, source, head});
                            put(rt, channel + 0x20u, head);
                        }
                    }
                    r547_mix_channel(rt, slot, row);
                } else if (word(rt, channel) == 0u) {
                    r547_mix_channel(rt, slot, row);
                } else {
                    const u32 stage = word(rt, 0x08D740E4u);
                    for (u32 i = 0u; i < 0x70u; ++i) put8(rt, stage + i, 0u);
                    const u32 mode = u8_at(rt, channel + 0x18u);
                    if (mode == 1u) {
                        const s32 length = s32_at(rt, channel + 4u);
                        if (length >= 0x10) {
                            u32 offset = word(rt, channel + 0x20u);
                            const bool wraps = length < signed_of(offset + 0x10u);
                            if (wraps) {
                                offset = word(rt, channel + 0x10u);
                                put(rt, channel + 0x20u, offset);
                            }
                            for (u32 i = 0u; i < 0x10u; ++i)
                                put8(rt, word(rt, 0x08D740E0u) + i, u8_at(rt, word(rt, channel) + offset + i));
                            r547_advance_channel(rt, ctx, channel, slot);
                        }
                    } else if (mode == 0u || mode == 2u) {
                        const s32 length = s32_at(rt, channel + 4u);
                        const u32 offset = word(rt, channel + 0x20u);
                        if (!(mode == 2u && length < 0x10)) {
                            if (length < signed_of(offset + 0x10u)) {
                                put(rt, channel + 0x20u, 0u);
                                put(rt, channel + 0x1Cu, 0u);
                            } else {
                                for (u32 i = 0u; i < 0x10u; ++i)
                                    put8(rt, word(rt, 0x08D740E0u) + i, u8_at(rt, word(rt, channel) + offset + i));
                                if (mode == 0u) {
                                    put(rt, channel + 0x20u, offset + 0x10u);
                                    call(rt, ctx, 0x08B83B50u, {stage, word(rt, 0x08D740E0u), channel + 0x30u});
                                } else {
                                    r547_advance_channel(rt, ctx, channel, slot);
                                }
                            }
                        }
                    }
                    r547_mix_channel(rt, slot, row);
                }
                channel_address += 0x40u;
                put(rt, frame.at(0x1Cu), channel_address);
            }
            any_playing |= playing;
            put(rt, frame.at(8u), any_playing);
        }
        if (any_playing == 0u) call(rt, ctx, 0x08C7AA10u, {word(rt, 0x08D740E8u), 1u, 0x20u, 0u, 0u});
        call(rt, ctx, 0x08C7ABA0u, {word(rt, output + 4u), 0x8000u, buffer});
        pass ^= 1u;
        put(rt, frame.at(4u), pass);
    }
    call(rt, ctx, 0x08C7ABA0u, {word(rt, output + 4u), 0u, 0u});
    call(rt, ctx, 0x08C7AAA8u, {0u});
    give(ctx, 0u);
}

// Forwards a0..t1 to 0x08C7B090(0x08D74100, a0..t1, 0x80420100) when the module at 0x08D740F8 is up; else (or after the
// call, if the callee is empty) v0 is 0x80420100.
void func_08B84164(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg0 = argument(ctx, 0), arg1 = argument(ctx, 1), arg2 = argument(ctx, 2), arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4), arg5 = argument(ctx, 5);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 status = 0x80420100u;
    if (word(rt, 0x08D740F8u) != 0u) {
        status = call(rt, ctx, 0x08C7B090u, {0x08D74100u, arg0, arg1, arg2, arg3, arg4, arg5, 0x80420100u});
    }
    give(ctx, status);
}

// Allocates a string block for `wanted` characters with `old` capacity: doubles old when wanted exceeds it, rounds page-size
// blocks to a page, calls 0x08A5BC20(size + 0xD, 4) and stores the capacity at +4; answers the block.
void func_08B8543C(Runtime &rt, AllegrexContext &ctx) {
    const u32 wanted = argument(ctx, 0);
    const u32 old = argument(ctx, 1);
    constexpr u32 kLimit = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (wanted > kLimit) call(rt, ctx, 0x08B5ADDCu, {0x08C97B8Cu, wanted, old});
    u32 capacity = wanted;
    u32 padded = capacity + 0x1Du;
    if (old < wanted) {
        const u32 doubled = old << 1;
        if (wanted < doubled) capacity = doubled;
        padded = capacity + 0x1Du;
    }
    u32 size = capacity + 0xDu;
    if (padded >= 0x1001u && old < capacity) {
        capacity += 0x1000u - (padded & 0xFFFu);
        size = capacity + 0xDu;
        if (capacity > kLimit) {
            capacity = kLimit;
            size = 0x40000009u;
        }
    }
    const u32 block = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    put(rt, block + 4u, capacity);
    give(ctx, block);
}

// basic_string::resize(self, size, fill): tail-calls 0x08B86598(self, size - length, fill) when size exceeds the length,
// tail-calls 0x08B8634C(self, size, length - size, 0) when smaller, else returns v0 = 0 (the failed `size < length` test).
void func_08B86674(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 size = argument(ctx, 1);
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    u32 length;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved(rt, ctx, frame, {{31u, 0x0u}});
        length = word(rt, word(rt, self) - 0xCu);
        if (size > 0x3FFFFFFCu) call(rt, ctx, 0x08B5ADDCu, {0x08C97C18u, size, length});
    }
    if (length < size) {
        tail_call(ctx, 0x08B86598u, {self, size - length, fill});
        return;
    }
    if (size < length) {
        give(ctx, 0u);
        tail_call(ctx, 0x08B8634Cu, {self, size, length - size, 0u});
        return;
    }
    give(ctx, 0u);  // the failed `size < length` test
}

// Stores in *out what 0x08B8D8B4 builds from at most `count` bytes of the string at `position`; a position past the end calls
// the error handler 0x08B5AEDC first, and the call's own v0 (not the loaded data) stays in v0 at the end of that path.
void func_08B8D96C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 string = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    Saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 data = word(rt, string);
    const u32 length = word(rt, data - 0xCu);
    if (length < position) {
        give(ctx, 0x08C9C3CCu);  // the error handler leaves its own v0
        call(rt, ctx, 0x08B5AEDCu, {0x08C9C3CCu});
    }
    const u32 rest = length - position;
    if (!(count < rest)) count = rest;
    const u32 result = call(rt, ctx, 0x08B8D8B4u, {data + position, data + count + position, frame.at(0u), count});
    put(rt, out, result);
}

} // namespace st_08B83234_r547
} // namespace gt::game

GT_DECOMP(0x08B83234u, gt::game::st_08B83234_r547::func_08B83234, gt::ReturnKind::Word);
GT_DECOMP(0x08B84164u, gt::game::st_08B83234_r547::func_08B84164, gt::ReturnKind::Word);
GT_DECOMP(0x08B8543Cu, gt::game::st_08B83234_r547::func_08B8543C, gt::ReturnKind::Word);
GT_DECOMP(0x08B86674u, gt::game::st_08B83234_r547::func_08B86674, gt::ReturnKind::Word);
GT_DECOMP(0x08B8D96Cu, gt::game::st_08B83234_r547::func_08B8D96C, gt::ReturnKind::Word);
