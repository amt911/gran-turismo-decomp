// Structured rewrites of functions from 08AEC8C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AEC8C0 {

using namespace gt::game::structured;

// Shifts the argument registers down (a2 = a1, a3 = a2, t0 = a3, t2 = t0, t3 = t1), zeroes a1 and t1, puts -1 on the
// stack, and calls 0x08AED688 with all eight argument registers set.
void func_08AED98C(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg0 = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4);
    const u32 arg5 = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), 0xFFFFFFFFu);
    call(rt, ctx, 0x08AED688u, {arg0, 0u, arg1, arg2, arg3, 0u, arg4, arg5});
}

// (index, complain): returns the voice record word(0x08D41AD0 + 0x478) + 0x60B0 * index when 0 <= index < count (+0x47C)
// and its byte +0x3A is zero; otherwise logs when complain is set and bit 0 of 0x08CDFB3C is set, and returns 0.
void func_08AEDA20(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kBlock = 0x08D41AD0u;
    const s32 index = signed_of(argument(ctx, 0));
    const u32 complain = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (index >= 0 && index < signed_of(word(rt, kBlock + 0x47Cu))) {
        const u32 record = word(rt, kBlock + 0x478u) + static_cast<u32>(index) * 0x60B0u;
        if (record != 0u && u8_at(rt, record + 0x3Au) == 0u) {
            give(ctx, record);
            return;
        }
    }
    if (complain != 0u && (word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0x9D4u, 0x08C92334u, complain,
                                    static_cast<u32>(index), argument(ctx, 6), argument(ctx, 7)});
        give(ctx, 0u);
        return;
    }
    give(ctx, 0u);
}

// (object, x, y): looks up the record for object; when its flag +0xC has 0x80, scales x and y by 0x16A2 / 4096, clamps each
// to -0x1000..0x1000 and stores them at +0x42 (x) and +0x40 (y).
void func_08AEDB60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 input_x = argument(ctx, 1);
    const u32 input_y = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08AEDA20u, {object, 0x08C92358u, input_y});
    if (record == 0u) return;
    s32 x = signed_of(input_x);
    s32 y = signed_of(input_y);
    if ((word(rt, record + 0xCu) & 0x80u) != 0u) {
        x = static_cast<s32>(input_x * 0x16A2u) >> 12;
        y = static_cast<s32>(input_y * 0x16A2u) >> 12;
    }
    if (x < -0x1000) x = -0x1000; else if (x > 0x1000) x = 0x1000;
    if (y < -0x1000) y = -0x1000; else if (y > 0x1000) y = 0x1000;
    put16(rt, record + 0x42u, static_cast<u32>(x));
    put16(rt, record + 0x40u, static_cast<u32>(y));
}

// (output, frames, overwrite): mixes the active voices' samples into the output table; each voice's samples are fetched
// through 0x08AECF9C/0x08AECFA4/0x08AECFE4/0x08AECFD4 (or resampled into 0x08D46040), optionally passed to the callback at
// +0x490, scaled by +0x40/+0x42 and mixed or written to output; then 0x08AED010 ends the voice and the flag is cleared.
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
    for (u32 index = 0u, offset = 0u;; ++index, offset += 0x60B0u) {
        const u32 channel = word(rt, kBlock + 0x478u) + offset;
        if (u8_at(rt, channel + 0x38u) == 0u || u8_at(rt, channel + 0x3Bu) != 0u) {
            if (index + 1u >= word(rt, kBlock + 0x47Cu)) break;
            continue;
        }
        const u32 samples = call(rt, ctx, 0x08AECF9Cu, {channel});
        put(rt, frame.at(0xCu), samples);
        if (signed_of(samples) <= 0) {
            put8(rt, channel + 0x39u, 0u);
            if (index + 1u >= word(rt, kBlock + 0x47Cu)) break;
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
            direct = false;
            if (signed_of(frames) > 0) {
                for (;;) {
                    const u32 byte_offset = filled << 2;
                    u32 take = static_cast<u32>(signed_of(call(rt, ctx, 0x08AECFA4u, {channel, byte_offset})) >> 2);
                    const u32 want = frames - filled;
                    if (signed_of(want) >= signed_of(take))
                        take = static_cast<u32>(signed_of(call(rt, ctx, 0x08AECFA4u, {channel, byte_offset})) >> 2);
                    else
                        take = want;
                    if (signed_of(take) <= 0) break;
                    filled += take;
                    const u32 piece = call(rt, ctx, 0x08AECFE4u, {channel, byte_offset});
                    call(rt, ctx, 0x08B79A88u, {kTable + byte_offset, piece, take << 2});
                    if (signed_of(filled) >= signed_of(frames)) break;
                }
            }
            if (signed_of(filled) < signed_of(frames)) call(rt, ctx, 0x08B36018u, {kTable + (filled << 2), 0u, (frames - filled) << 2});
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
                    const s32 near_right = s16_at(rt, at + 2u);
                    const s32 far_left = s16_at(rt, at + 4u);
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
        if (word(rt, kBlock + 0x490u) != 0u && (call(rt, ctx, 0x08AE0968u, {word(rt, channel + 8u)}) & 1u) != 0u)
            call_pointer(rt, ctx, word(rt, kBlock + 0x490u), {word(rt, channel + 8u), source, word(rt, frame.at(4u))});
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
        if (index + 1u >= word(rt, kBlock + 0x47Cu)) break;
    }
    give(ctx, word(rt, frame.at(8u)));
}

// When 0x08D41AD0 + 0x4DC is set, tears down the sound session: stops the handle +0x4EC (0x08C7AA08 / 0x08C7A9D8 /
// 0x08C7AAA0, clearing +0x4E8), closes the handles +0x4FC..+0x4F0 (0x08C7A9C8 / 0x08C7A9E0) and frees +0x500 (0x08AD85C8);
// then zeroes the 8 words at +0x514 and returns that address.
void func_08AEE490(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kBlock = 0x08D41AD0u;
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, kBlock + 0x4DCu) == 0u) {
        give(ctx, 0x08D40000u);
        return;
    }
    if (signed_of(word(rt, kBlock + 0x4ECu)) >= 0) {
        put(rt, kBlock + 0x4E8u, 0u);
        call(rt, ctx, 0x08C7AA08u, {word(rt, kBlock + 0x4F0u), 1u});
        call(rt, ctx, 0x08C7A9D8u, {word(rt, kBlock + 0x4ECu), 0u});
        call(rt, ctx, 0x08C7AAA0u, {word(rt, kBlock + 0x4ECu)});
        put(rt, kBlock + 0x4ECu, 0xFFFFFFFFu);
    }
    if (signed_of(word(rt, kBlock + 0x4FCu)) >= 0) {
        call(rt, ctx, 0x08C7A9C8u, {word(rt, kBlock + 0x4FCu)});
        put(rt, kBlock + 0x4FCu, 0xFFFFFFFFu);
    }
    if (signed_of(word(rt, kBlock + 0x4F8u)) >= 0) {
        call(rt, ctx, 0x08C7A9E0u, {word(rt, kBlock + 0x4F8u)});
        put(rt, kBlock + 0x4F8u, 0xFFFFFFFFu);
    }
    if (signed_of(word(rt, kBlock + 0x4F4u)) >= 0) {
        call(rt, ctx, 0x08C7A9E0u, {word(rt, kBlock + 0x4F4u)});
        put(rt, kBlock + 0x4F4u, 0xFFFFFFFFu);
    }
    if (signed_of(word(rt, kBlock + 0x4F0u)) >= 0) {
        call(rt, ctx, 0x08C7A9E0u, {word(rt, kBlock + 0x4F0u)});
        put(rt, kBlock + 0x4F0u, 0xFFFFFFFFu);
    }
    if (word(rt, kBlock + 0x500u) != 0u) {
        call(rt, ctx, 0x08AD85C8u, {word(rt, kBlock + 0x500u)});
        put(rt, kBlock + 0x500u, 0u);
    }
    const u32 cleared = kBlock + 0x514u;
    put(rt, cleared, 0u);
    put(rt, cleared + 4u, 0u);
    put(rt, cleared + 8u, 0u);
    put(rt, cleared + 0xCu, 0u);
    put(rt, cleared + 0x10u, 0u);
    put(rt, cleared + 0x14u, 0u);
    put(rt, cleared + 0x18u, 0u);
    put(rt, cleared + 0x1Cu, 0u);
    give(ctx, cleared);
}

// Polls the word at a0 up to ten times, calling 0x08C7A988(100000) between polls; returns the word when it turns non-zero,
// else the last wait's answer.
void func_08AEE6E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 pointer = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (u32 tries = 0u;;) {
        const u32 value = word(rt, pointer);
        ++tries;
        if (value != 0u) {
            give(ctx, value);
            return;
        }
        call(rt, ctx, 0x08C7A988u, {100000u});
        if (tries >= 10u) return;
    }
}

} // namespace st_08AEC8C0
} // namespace gt::game

GT_DECOMP(0x08AED98Cu, gt::game::st_08AEC8C0::func_08AED98C, gt::ReturnKind::Word);
GT_DECOMP(0x08AEDA20u, gt::game::st_08AEC8C0::func_08AEDA20, gt::ReturnKind::Word);
GT_DECOMP(0x08AEDB60u, gt::game::st_08AEC8C0::func_08AEDB60, gt::ReturnKind::Word);
GT_DECOMP(0x08AEDD28u, gt::game::st_08AEC8C0::func_08AEDD28, gt::ReturnKind::Word);
GT_DECOMP(0x08AEE490u, gt::game::st_08AEC8C0::func_08AEE490, gt::ReturnKind::Word);
GT_DECOMP(0x08AEE6E0u, gt::game::st_08AEC8C0::func_08AEE6E0, gt::ReturnKind::Word);
