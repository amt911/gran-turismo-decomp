// Structured rewrites of functions from 08AEDD28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEDD28 {

using namespace gt::game::structured;

namespace {

// add.s / mul.s with the first operand's NaN winning, as the original: the host compiler may swap the operands of + and *.
static float add_r497(float a, float b) { return std::isnan(a) ? a + 0.0f : a + b; }
static float mul_r497(float a, float b) { return std::isnan(a) ? a + 0.0f : psp_mul(a, b); }

// Tail jump with float arguments (f12 on).
static void tail_call_float_r497(AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                                 std::initializer_list<float> floats) {
    unsigned reg = 12u;
    for (const float value : floats) ctx.fpr[reg++] = value;
    tail_call(ctx, address, arguments);
}

// Copies a vector of three words; all are read before the first is written (+8, +0, +4).
static void copy_vector_r497(Runtime &rt, u32 to, u32 from) {
    const u32 z = word(rt, from + 8u), x = word(rt, from), y = word(rt, from + 4u);
    put(rt, to + 8u, z);
    put(rt, to, x);
    put(rt, to + 4u, y);
}

} // namespace

// Mixes the active voices' samples into the output buffer for `frames` frames: fetches each voice's samples (or resamples
// them into 0x08D46040), optionally passes them to the callback at block+0x490, scales by +0x40/+0x42 and mixes or
// overwrites the output, then 0x08AED010 ends the voice. Returns the caller's mode word from stack slot 8.
void func_08AEDD28(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kBlock = 0x08D41AD0u;
    constexpr u32 kTable = 0x08D42040u;
    constexpr u32 kMix = 0x08D46040u;
    const u32 output = argument(ctx, 0);
    const u32 frames_in = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0u), output);
    put(rt, frame.at(4u), frames_in);
    put(rt, frame.at(8u), argument(ctx, 2));
    if (signed_of(word(rt, kBlock + 0x47Cu)) <= 0) {
        give(ctx, word(rt, frame.at(8u)));
        return;
    }
    put(rt, frame.at(0x10u), frames_in - 1u);
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const u32 channel = word(rt, kBlock + 0x478u) + offset;
        if (u8_at(rt, channel + 0x38u) == 0u || s8_at(rt, channel + 0x3Bu) != 0) {
            ++index;
            offset += 0x60B0u;
            if (signed_of(index) >= s32_at(rt, kBlock + 0x47Cu)) break;
            continue;
        }
        const u32 samples = call(rt, ctx, 0x08AECF9Cu, {channel});
        put(rt, frame.at(0xCu), samples);
        if (signed_of(samples) <= 0) {
            put8(rt, channel + 0x39u, 0u);
            ++index;
            offset += 0x60B0u;
            if (signed_of(index) >= s32_at(rt, kBlock + 0x47Cu)) break;
            continue;
        }
        put8(rt, channel + 0x39u, 1u);
        put(rt, frame.at(0xCu), static_cast<u32>(signed_of(samples) >> 2));
        u32 frames = word(rt, frame.at(4u));
        if (word(rt, channel + 0x60A4u) != 0x1000u) {
            const s32 rate = s16_at(rt, channel + 0x60A4u);
            const s32 position = s16_at(rt, channel + 0x60A6u);
            frames = static_cast<u32>((position + signed_of(word(rt, frame.at(0x10u))) * rate + 0xFFF) >> 12) + 1u;
        }
        const u32 available = call(rt, ctx, 0x08AECFA4u, {channel, 0u});
        u32 filled = 0u;
        u32 source = kTable;
        bool direct = false;
        if (signed_of(available) >= signed_of(frames << 2) && word(rt, channel + 0x60A4u) == 0x1000u) {
            source = call(rt, ctx, 0x08AECFD4u, {channel});
            direct = true;
        } else {
            if (signed_of(frames) > 0) {
                for (;;) {
                    const u32 byte_offset = filled << 2;
                    const u32 want = frames - filled;
                    // What is still wanted, or less when the voice has less ready (asked again for the value).
                    u32 take = want;
                    if (!(signed_of(want) < signed_of(call(rt, ctx, 0x08AECFA4u, {channel, byte_offset})) >> 2))
                        take = static_cast<u32>(signed_of(call(rt, ctx, 0x08AECFA4u, {channel, byte_offset})) >> 2);
                    if (signed_of(take) <= 0) break;
                    filled += take;
                    const u32 piece = call(rt, ctx, 0x08AECFE4u, {channel, byte_offset});
                    call(rt, ctx, 0x08B79A88u, {kTable + byte_offset, piece, take << 2});
                    if (signed_of(filled) >= signed_of(frames)) break;
                }
            }
            if (signed_of(filled) < signed_of(frames))
                call(rt, ctx, 0x08B36018u, {kTable + (filled << 2), 0u, (frames - filled) << 2});
        }
        // From here the count is the caller's again; resampling below replaces it.
        frames = word(rt, frame.at(4u));
        if (!direct && word(rt, channel + 0x60A4u) != 0x1000u) {
            const s32 rate = s16_at(rt, channel + 0x60A4u);
            s32 position = s16_at(rt, channel + 0x60A6u);
            s32 remaining = signed_of(word(rt, frame.at(4u)));
            if (remaining > 0) {
                u32 out_at = kMix;
                do {
                    const s32 whole = position >> 12;
                    const s32 fraction = position & 0xFFF;
                    const u32 at = kTable + (static_cast<u32>(whole) << 2);
                    const s32 near_left = s16_at(rt, at);
                    const s32 far_left = s16_at(rt, at + 4u);
                    const s32 complement = 0x1000 - fraction;
                    put16(rt, out_at, static_cast<u32>((near_left * complement + far_left * fraction) >> 12));
                    --remaining;
                    position += rate;
                    out_at += 2u;
                    const s32 far_right = s16_at(rt, at + 6u);
                    const s32 near_right = s16_at(rt, at + 2u);
                    put16(rt, out_at, static_cast<u32>((near_right * complement + far_right * fraction) >> 12));
                    out_at += 2u;
                } while (remaining > 0);
            }
            put16(rt, channel + 0x60A6u, static_cast<u32>(position & 0xFFF));
            source = kMix;
            frames = static_cast<u32>(position >> 12);
        }
        if (word(rt, kBlock + 0x490u) != 0u) {
            if ((call(rt, ctx, 0x08AE0968u, {word(rt, channel + 8u)}) & 1u) != 0u)
                call_pointer(rt, ctx, word(rt, kBlock + 0x490u),
                             {word(rt, channel + 8u), source, word(rt, frame.at(4u))});
        }
        const s32 left = s16_at(rt, channel + 0x40u);
        const s32 right = s16_at(rt, channel + 0x42u);
        u32 out_at = word(rt, frame.at(0u));
        s32 remaining = signed_of(word(rt, frame.at(4u)));
        if (word(rt, frame.at(8u)) == 0u) {
            while (remaining > 0) {
                const s32 in_left = s16_at(rt, source);
                const s32 in_right = s16_at(rt, source + 2u);
                source += 4u;
                --remaining;
                s32 mixed = s16_at(rt, out_at) + ((in_left * left) >> 12);
                if (mixed < -0x8000) mixed = -0x8000; else if (mixed > 0x7FFF) mixed = 0x7FFF;
                put16(rt, out_at, static_cast<u32>(mixed));
                out_at += 2u;
                mixed = s16_at(rt, out_at) + ((in_right * right) >> 12);
                if (mixed < -0x8000) mixed = -0x8000; else if (mixed > 0x7FFF) mixed = 0x7FFF;
                put16(rt, out_at, static_cast<u32>(mixed));
                out_at += 2u;
            }
        } else {
            while (remaining > 0) {
                const s32 in_left = s16_at(rt, source);
                const s32 in_right = s16_at(rt, source + 2u);
                source += 4u;
                --remaining;
                put16(rt, out_at, static_cast<u32>((in_left * left) >> 12));
                out_at += 2u;
                put16(rt, out_at, static_cast<u32>((in_right * right) >> 12));
                out_at += 2u;
            }
        }
        u32 finished = word(rt, frame.at(0xCu));
        if (signed_of(frames) < signed_of(finished)) finished = frames;
        call(rt, ctx, 0x08AED010u, {channel, finished});
        put(rt, frame.at(8u), 0u);
        ++index;
        offset += 0x60B0u;
        if (signed_of(index) >= s32_at(rt, kBlock + 0x47Cu)) break;
    }
    give(ctx, word(rt, frame.at(8u)));
}

// (holder, vector): calls 0x08AF2724(*holder) for a vector and returns their dot product in f0 (0.0f when the result is null).
void func_08AF2758(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 vector = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 other = call(rt, ctx, 0x08AF2724u, {word(rt, holder)});
    float dot = 0.0f;
    if (other != 0u) {
        const float product0 = mul_r497(float_at(rt, vector), float_at(rt, other));
        const float product1 = mul_r497(float_at(rt, vector + 4u), float_at(rt, other + 4u));
        const float sum = add_r497(product0, product1);
        dot = add_r497(sum, mul_r497(float_at(rt, vector + 8u), float_at(rt, other + 8u)));
    }
    give_float(ctx, dot);
}

// Copies the 4-float vector at a1 to a0, then runs the transform chosen by mode (a3) on a0 with the vector at a2: mode 0 calls
// 0x08B4C030 (z), 0x08B4BF18 (y) and ends in 0x08B4BE00 (x); modes 1..5 end in one function taking (x, y, z). Other modes only copy.
void func_08AF56D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 vector = argument(ctx, 2);
    const u32 mode = argument(ctx, 3);
    u32 target = 0x08B4BE00u;
    float x_last = 0.0f;
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{16u, 0u}, {17u, 4u}, {31u, 8u}});
        const float x = float_at(rt, source);
        const float y = float_at(rt, source + 4u);
        const float z = float_at(rt, source + 8u);
        const float w = float_at(rt, source + 0xCu);
        put_float(rt, self, x);
        put_float(rt, self + 4u, y);
        put_float(rt, self + 8u, z);
        put_float(rt, self + 0xCu, w);
        if (mode >= 6u) {
            give(ctx, 0u);
            return;
        }
        give(ctx, 0x08C92734u + mode * 4u);  // the jump table slot stays in v0
        if (mode == 0u) {
            call(rt, ctx, 0x08B4C030u, {self}, {float_at(rt, vector + 8u)});
            call(rt, ctx, 0x08B4BF18u, {self}, {float_at(rt, vector + 4u)});
            x_last = float_at(rt, vector);
        }
    }
    if (mode == 0u) {
        tail_call_float_r497(ctx, target, {self}, {x_last});
        return;
    }
    switch (mode) {
    case 1u: target = 0x08B4CB74u; break;
    case 2u: target = 0x08B4CCBCu; break;
    case 3u: target = 0x08B4C8E4u; break;
    case 4u: target = 0x08B4CA2Cu; break;
    default: target = 0x08B4CE04u; break;
    }
    tail_call_float_r497(ctx, target, {self}, {float_at(rt, vector), float_at(rt, vector + 4u), float_at(rt, vector + 8u)});
}

// (container, out, key, group, two words, vector, kind; on the stack two words, a second vector and the position): gets or creates the group's
// entry in *out, then finds or builds the element for the key in it and writes its three vectors. Returns the element or 0.
void func_08B01D1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 key = argument(ctx, 2);
    const u32 group = argument(ctx, 3);
    const u32 first_word = argument(ctx, 4);
    const u32 second_word = argument(ctx, 5);
    const u32 first_vector = argument(ctx, 6);
    const u32 kind = argument(ctx, 7);
    GuestFrame frame(ctx, 0x40u);
    u32 entry = word(rt, out);
    const u32 second_vector = word(rt, frame.at(0x48u));
    const u32 position = word(rt, frame.at(0x4Cu));
    put(rt, frame.at(0u), key);
    if (entry == 0u) {
        entry = call(rt, ctx, 0x08B01804u, {container, group, kind});
        put(rt, out, entry);
        if (entry != 0u) {
            if ((u16_at(rt, entry) & 1u) == 0u) {
                call(rt, ctx, 0x08B01154u, {entry, container});
                entry = word(rt, out);
            }
        } else {
            entry = call(rt, ctx, 0x08B01934u, {container, group, kind});
            put(rt, out, entry);
            if (entry == 0u) {
                give(ctx, 0u);
                return;
            }
            const u32 base = word(rt, container) + group * 240u;
            put16(rt, entry + 6u, u16_at(rt, base + 0xECu));
            const s32 entry_index = signed_of(word(rt, out) - word(rt, container + 0x44u)) >> 3;
            put16(rt, base + 0xECu, static_cast<u32>(entry_index));
            entry = word(rt, out);
        }
    }
    u32 element = call(rt, ctx, 0x08B011F0u,
                       {entry, container, word(rt, frame.at(0u)), first_word, second_word, word(rt, frame.at(0x40u)),
                        word(rt, frame.at(0x44u))});
    if (element == 0u) {
        element = call(rt, ctx, 0x08B01B2Cu,
                       {container, word(rt, frame.at(0u)), first_word, second_word, word(rt, frame.at(0x40u)),
                        word(rt, frame.at(0x44u))});
        if (element == 0u) {
            give(ctx, 0u);
            return;
        }
        // The new element goes at the head of the entry's chain.
        const u32 head_entry = word(rt, out);
        put16(rt, element + 0x52u, u16_at(rt, head_entry + 4u));
        const u32 pool = word(rt, container + 0x60u);
        const u32 linked = word(rt, out);
        // Exact division of the byte offset by the element size 84 (the inverse of 21 modulo 2^32).
        const u32 number = static_cast<u32>(signed_of(element - pool) >> 2) * 0x3CF3CF3Du;
        put16(rt, linked + 4u, number);
    }
    put8(rt, element + 0x51u, 1u);
    // Copy the three vectors: first_vector/second_vector go to +0xC/+0x18, the position to +0.
    copy_vector_r497(rt, element + 0xCu, first_vector);
    copy_vector_r497(rt, element + 0x18u, second_vector);
    copy_vector_r497(rt, element, position);
    give(ctx, element);
}

} // namespace st_08AEDD28
} // namespace gt::game

GT_DECOMP(0x08AEDD28u, gt::game::st_08AEDD28::func_08AEDD28, gt::ReturnKind::Word);
GT_DECOMP(0x08AF2758u, gt::game::st_08AEDD28::func_08AF2758, gt::ReturnKind::Float);
GT_DECOMP(0x08AF56D8u, gt::game::st_08AEDD28::func_08AF56D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B01D1Cu, gt::game::st_08AEDD28::func_08B01D1C, gt::ReturnKind::Word);
