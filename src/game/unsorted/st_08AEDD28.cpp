// Structured rewrites of functions from 08AEDD28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEDD28 {

using namespace gt::game::structured;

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
            if (index >= word(rt, kBlock + 0x47Cu)) break;
            continue;
        }
        const u32 samples = call(rt, ctx, 0x08AECF9Cu, {channel});
        if (signed_of(samples) <= 0) {
            put8(rt, channel + 0x39u, 0u);
            ++index;
            offset += 0x60B0u;
            if (index >= word(rt, kBlock + 0x47Cu)) break;
            continue;
        }
        put(rt, frame.at(0xCu), samples);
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
                    u32 take = static_cast<u32>(signed_of(call(rt, ctx, 0x08AECFA4u, {channel, byte_offset})) >> 2);
                    if (signed_of(want) < signed_of(take)) {
                        take = call(rt, ctx, 0x08AECFA4u, {channel, byte_offset});
                        take = static_cast<u32>(signed_of(take) >> 2);
                    } else {
                        take = want;
                    }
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
                    const s32 near_right = s16_at(rt, at + 2u);
                    const s32 far_right = s16_at(rt, at + 6u);
                    const s32 complement = 0x1000 - fraction;
                    put16(rt, out_at, static_cast<u32>((near_left * complement + far_left * fraction) >> 12));
                    --remaining;
                    position += rate;
                    out_at += 2u;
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
        if (index >= word(rt, kBlock + 0x47Cu)) break;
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
        const float product0 = float_at(rt, vector) * float_at(rt, other);
        const float product1 = float_at(rt, vector + 4u) * float_at(rt, other + 4u);
        dot = product0 + product1;
        dot = dot + float_at(rt, vector + 8u) * float_at(rt, other + 8u);
    }
    give_float(ctx, dot);
}

} // namespace st_08AEDD28
} // namespace gt::game

GT_DECOMP(0x08AEDD28u, gt::game::st_08AEDD28::func_08AEDD28, gt::ReturnKind::Word);
GT_DECOMP(0x08AF2758u, gt::game::st_08AEDD28::func_08AF2758, gt::ReturnKind::Float);
