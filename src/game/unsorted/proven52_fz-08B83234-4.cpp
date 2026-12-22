// New batch main-1049: functions drafted from tools.disasm that earlier passes skipped. Draft only — the differential
// gate has not run on these.
//  - func_08B83234: the sound-system pump. Two passes over 16 mix rows of 28 stereo samples: zero the row, then for
//    each of the eight channel slots decode/refill its sample ring-buffer and add its 28 samples into the row.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1049_p52 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s64 = std::int64_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same call with float arguments ($f12 on) and the callee's $f0 kept: the answer's v0 and f0 are both wanted.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                     std::initializer_list<float> floats = {}) {
    return call_guest(rt, ctx, target, arguments, floats);
}
u32 hword(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, value); }
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 half_at(Runtime &rt, u32 address) { return static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))); }

void copy_bytes(Runtime &rt, u32 to, u32 from, u32 count) {
    for (u32 i = 0; i != count; ++i) rt.memory().store8(to + i, byte_at(rt, from + i));
}
void fill_bytes(Runtime &rt, u32 to, u32 count, u32 value) {
    for (u32 i = 0; i != count; ++i) rt.memory().store8(to + i, value);
}

// `mult a, b` + `mflo`: the low word of the 64-bit product, i.e. a plain 32-bit multiply.
s32 mul_low(s32 a, s32 b) { return static_cast<s32>(static_cast<u32>(static_cast<s64>(a) * static_cast<s64>(b))); }

// `a` is the low word of an earlier product (kept in $v0). The asm multiplies it by `b` (`mult`; `mfhi`), then
// `addu`s the high word to `a` itself, not to the low word of that second product; `sra 6`; `subu` the sign of `a`.
s32 mul_scaled(s32 a, s32 b) {
    const s64 product = static_cast<s64>(a) * static_cast<s64>(b);
    const s32 high = static_cast<s32>(static_cast<u32>(static_cast<std::uint64_t>(product) >> 32));
    const s32 sum = static_cast<s32>(static_cast<u32>(high) + static_cast<u32>(a));
    return (sum >> 6) - (a >> 31);
}

// `sra 31`; `srl 20`; `addu`; `sra 12`: the value divided by 4096, rounded towards zero.
s32 divide_4096(s32 value) {
    const u32 fix = value < 0 ? 0xFFFu : 0u;
    return static_cast<s32>(static_cast<u32>(value) + fix) >> 12;
}

// `div` quotient (lo) with the Allegrex's answers where the host would trap: x / 0 is -1 (or 1 for a negative x),
// INT_MIN / -1 is INT_MIN.
s32 mips_div(s32 dividend, s32 divisor) {
    if (divisor == 0) return dividend >= 0 ? -1 : 1;
    if (dividend == static_cast<s32>(0x80000000u) && divisor == -1) return static_cast<s32>(0x80000000u);
    return dividend / divisor;
}

s32 clamp16(s32 value) {
    if (value > 0x7FFF) return 0x7FFF;
    if (value < -0x8000) return -0x8000;
    return value;
}

// The sound system's .bss, as this function addresses it.
constexpr u32 kMixGate = 0x08D72E50u;      // non-zero: the mix pass is already queued
constexpr u32 kMixRows = 0x08D72ED4u;      // two halves of 16 rows, 0x70 bytes = 28 stereo samples each
constexpr u32 kChannels = 0x08D73CD4u;     // eight channel slots, 0x40 bytes each
constexpr u32 kReload = 0x08D73ED4u;       // the same eight slots' reload source
constexpr u32 kChannelExtra = 0x08D73D04u; // a second 0x40-byte block per slot, handed to func_08B83B50
constexpr u32 kRingBuffer = 0x08D740E0u;   // word: the 16-byte staging buffer
constexpr u32 kStageBuffer = 0x08D740E4u;  // word: the 0x70-byte sample staging buffer
constexpr u32 kLogContext = 0x08D740E8u;   // word: first argument of the "nothing to mix" log call

// The volume a channel is scaled by (the asm's 0x81020409, negative as a signed word).
constexpr s32 kMixScale = static_cast<s32>(0x81020409u);

// The channel fields, by offset into the 0x40-byte slot.
constexpr u32 kSource = 0x00u;    // ring-buffer base
constexpr u32 kLength = 0x04u;    // bytes readable from kSource
constexpr u32 kLeftVol = 0x08u;
constexpr u32 kRightVol = 0x0Cu;
constexpr u32 kLoopStart = 0x10u;
constexpr u32 kLoopEnd = 0x14u;
constexpr u32 kFlags = 0x18u;     // low byte: decode state, higher bits: see the mixing loop
constexpr u32 kPlaying = 0x1Cu;   // non-zero: this slot has something to decode
constexpr u32 kOffset = 0x20u;    // read offset inside kSource
constexpr u32 kReload28 = 0x28u;
constexpr u32 kReload2C = 0x2Cu;
constexpr u32 kReload30 = 0x30u;  // halfword
constexpr u32 kReload32 = 0x32u;  // halfword
constexpr u32 kStep = 0x34u;
constexpr u32 kCount = 0x38u;
constexpr u32 kPosition = 0x3Cu;

// One sample pair of one channel into the row buffer (08B83544): the volume at +0x34 scaled by the channel's two
// gains, then 28 samples from the staging buffer (interleaved stereo only when bits 8 and 9 are both set, as the asm
// tests `andi 0x100` before `andi 0x200`; mono otherwise).
void mix_channel(Runtime &rt, u32 slot, u32 row) {
    const u32 chan = kChannels + (slot << 6);
    const u32 reload = kReload + (slot << 6);
    u32 index = 0;
    const u32 stage = word(rt, kStageBuffer); // t9: read once, before the 28-sample loop
    do {
        u32 flags = word(rt, chan + kFlags);
        if ((flags & 0x100000u) == 0u) {
            put(rt, chan + kStep, 0x7Fu);
        } else {
            const s32 count = static_cast<s32>(word(rt, chan + kCount));
            const s32 position = static_cast<s32>(word(rt, chan + kPosition));
            const s32 span = count - position;
            // `div $zero, $t0, $a0` after `sll`/`subu` (a 32-bit wrap): a zero count divides by zero in the original too.
            const s32 numerator = static_cast<s32>(static_cast<u32>(span) * 127u);
            const s32 step = mips_div(numerator, count);
            put(rt, chan + kStep, static_cast<u32>(step));
            if (step < 0) put(rt, chan + kStep, 0u);
            const s32 next = position + 1;
            put(rt, chan + kPosition, static_cast<u32>(next));
            if (next >= count) {
                flags &= ~0x100000u;
                put(rt, chan + kFlags, flags);
                put(rt, chan + kPosition, 0u);
                if ((flags & 0x10000u) != 0u) {
                    put(rt, chan + kFlags, flags & ~0x10000u);
                    put(rt, chan + kPlaying, word(rt, reload + kPlaying));
                    put(rt, chan + kOffset, word(rt, reload + kOffset));
                    put(rt, chan + kLeftVol, word(rt, reload + kLeftVol));
                    put(rt, chan + kRightVol, word(rt, reload + kRightVol));
                    put_half(rt, chan + kReload30, hword(rt, reload + kReload30));
                    put_half(rt, chan + kReload32, hword(rt, reload + kReload32));
                    put(rt, chan + kReload28, word(rt, reload + kReload28));
                    put(rt, chan + kReload2C, word(rt, reload + kReload2C));
                } else if ((flags & 0x20000u) != 0u) {
                    put(rt, chan + kFlags, flags & ~0x20000u);
                    put(rt, chan + kPlaying, word(rt, reload + kPlaying));
                    put(rt, chan + kOffset, word(rt, reload + kOffset));
                    put_half(rt, chan + kReload30, hword(rt, reload + kReload30));
                    put_half(rt, chan + kReload32, hword(rt, reload + kReload32));
                    put(rt, chan + kReload28, word(rt, reload + kReload28));
                    put(rt, chan + kReload2C, word(rt, reload + kReload2C));
                } else if ((flags & 0x40000u) != 0u) {
                    put(rt, chan + kFlags, flags & ~0x40000u);
                    put(rt, chan + kPlaying, word(rt, reload + kPlaying));
                }
            }
        }

        const u32 now = word(rt, chan + kFlags);
        const s32 volume = static_cast<s32>(word(rt, chan + kStep));
        const u32 at = row + (index << 2);
        s32 left;
        s32 right;
        if ((now & 0x300u) == 0x300u) {
            const s32 volume_left = mul_scaled(mul_low(static_cast<s32>(word(rt, chan + kLeftVol)), volume), kMixScale);
            const s32 volume_right = mul_scaled(mul_low(static_cast<s32>(word(rt, chan + kRightVol)), volume), kMixScale);
            left = divide_4096(mul_low(volume_left, half_at(rt, stage + (index << 2))));
            right = divide_4096(mul_low(volume_right, half_at(rt, stage + (index << 2) + 2u)));
        } else {
            const s32 volume_left = mul_scaled(mul_low(static_cast<s32>(word(rt, chan + kLeftVol)), volume), kMixScale);
            const s32 volume_right = mul_scaled(mul_low(static_cast<s32>(word(rt, chan + kRightVol)), volume), kMixScale);
            const s32 sample = half_at(rt, stage + (index << 1));
            left = divide_4096(mul_low(volume_left, sample));
            right = divide_4096(mul_low(volume_right, sample));
        }
        put_half(rt, at, static_cast<u32>(clamp16(half_at(rt, at) + left)) & 0xFFFFu);
        put_half(rt, at + 2u, static_cast<u32>(clamp16(half_at(rt, at + 2u) + right)) & 0xFFFFu);
        ++index;
    } while (index < 0x1Cu);
}

// The `func_08B83B50` answer that says how the staging buffer moved (+0x20 / +0x10 of the channel).
void advance_channel(Runtime &rt, u32 chan, u32 result) {
    if (result == 3u) {
        const u32 at = word(rt, chan + kOffset);
        put(rt, chan + kLoopEnd, at);
        put(rt, chan + kOffset, word(rt, chan + kLoopStart));
    } else if (result == 6u) {
        const u32 at = word(rt, chan + kOffset);
        put(rt, chan + kOffset, at + 0x10u);
        put(rt, chan + kLoopStart, at);
    } else {
        put(rt, chan + kOffset, word(rt, chan + kOffset) + 0x10u);
    }
}

// Bits 0 / 9 of the flags pick how much of the source a pass stages: 0x38 or 0x70 bytes.
constexpr u32 kChunkShort = 0x38u;
constexpr u32 kChunkLong = 0x70u;

// Bit 8 set (08B838F4): move the ring buffer through the stage buffer in whole chunks, then mix. `saved_chan` is the
// frame word at 0x1C(sp) (the slot's address, re-read from memory by the short-source loop, as the asm does).
void playback_channel(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 row, u32 flags, u32 source, u32 saved_chan) {
    const u32 chan = kChannels + (slot << 6);
    if (source == 0u) {
        mix_channel(rt, slot, row);
        return;
    }
    const u32 stage = word(rt, kStageBuffer);
    const u32 chunk = (flags & 0x200u) != 0u ? kChunkLong : kChunkShort;
    if ((flags & 0x1u) == 0u) {
        const u32 offset = word(rt, chan + kOffset);
        const s32 length = static_cast<s32>(word(rt, chan + kLength));
        if (length >= static_cast<s32>(offset + chunk)) {
            call(rt, ctx, 0x08B83B24u, {stage, source + offset, chunk});
            put(rt, chan + kOffset, word(rt, chan + kOffset) + chunk);
        } else {
            call(rt, ctx, 0x08B83B00u, {stage, 0u, 0x70u});
            const u32 offset_again = word(rt, chan + kOffset);
            const u32 length_again = word(rt, chan + kLength);
            call(rt, ctx, 0x08B83B24u, {stage, source + offset_again, length_again - offset_again});
            put(rt, chan + kOffset, 0u);
            put(rt, chan + kPlaying, 0u); // 08B8396C: j 08B837DC clears the slot's playing flag
        }
        mix_channel(rt, slot, row);
        return;
    }
    const s32 length = static_cast<s32>(word(rt, chan + kLength));
    if (length < static_cast<s32>(chunk)) {
        // 08B83A08 / 08B83AAC: the source is shorter than a chunk: drain it, then top up from its start while it
        // still fits; the channel's address comes from the frame word, its length from memory every turn.
        const u32 offset = word(rt, chan + kOffset);
        const u32 pointer = word(rt, saved_chan);
        u32 taken = static_cast<u32>(length) - offset;
        call(rt, ctx, 0x08B83B24u, {stage, source + offset, taken});
        put(rt, chan + kOffset, 0u);
        u32 rest = chunk - taken;
        for (;;) {
            const u32 have = word(rt, pointer + kLength);
            if (!(static_cast<s32>(have) < static_cast<s32>(rest))) break;
            call(rt, ctx, 0x08B83B24u, {stage + taken, source, have});
            const u32 more = word(rt, pointer + kLength);
            taken += more;
            rest -= more;
        }
        call(rt, ctx, 0x08B83B24u, {stage + taken, source, rest});
        put(rt, pointer + kOffset, word(rt, pointer + kOffset) + rest);
        mix_channel(rt, slot, row);
        return;
    }
    const u32 offset = word(rt, chan + kOffset);
    if (static_cast<s32>(offset + chunk) < length) {
        call(rt, ctx, 0x08B83B24u, {stage, source + offset, chunk});
        put(rt, chan + kOffset, word(rt, chan + kOffset) + chunk);
        mix_channel(rt, slot, row);
        return;
    }
    const u32 taken = static_cast<u32>(length) - offset;
    call(rt, ctx, 0x08B83B24u, {stage, source + offset, taken});
    put(rt, chan + kOffset, 0u);
    const u32 rest = chunk - taken;
    call(rt, ctx, 0x08B83B24u, {stage + taken, source, rest});
    put(rt, chan + kOffset, rest);
    mix_channel(rt, slot, row);
}

// A decode state other than 0/1/2 with a source and bit 10 clear (08B83468): mix straight away.
// Decode state 0 (08B837E4): stage the next 16 bytes at +0x20 and hand the channel to func_08B83B50.
void refill_state0(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 row) {
    const u32 chan = kChannels + (slot << 6);
    const u32 offset = word(rt, chan + kOffset);
    if (static_cast<s32>(word(rt, chan + kLength)) < static_cast<s32>(offset + 0x10u)) {
        put(rt, chan + kOffset, 0u);
        put(rt, chan + kPlaying, 0u); // 08B837DC: the slot stops
        mix_channel(rt, slot, row);
        return;
    }
    copy_bytes(rt, word(rt, kRingBuffer), word(rt, chan + kSource) + offset, 0x10u);
    put(rt, chan + kOffset, offset + 0x10u);
    call(rt, ctx, 0x08B83B50u,
         {word(rt, kStageBuffer), word(rt, kRingBuffer), kChannelExtra + (slot << 6)});
    mix_channel(rt, slot, row);
}

// Decode state 2 (08B83730): the same, but when the source runs out the offset restarts at 0 and nothing is staged.
void refill_state2(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 row) {
    const u32 chan = kChannels + (slot << 6);
    if (static_cast<s32>(word(rt, chan + kLength)) < 0x10) {
        mix_channel(rt, slot, row);
        return;
    }
    const u32 offset = word(rt, chan + kOffset);
    if (static_cast<s32>(word(rt, chan + kLength)) < static_cast<s32>(offset + 0x10u)) {
        put(rt, chan + kOffset, 0u);
        put(rt, chan + kPlaying, 0u); // 08B837DC: the slot stops
        mix_channel(rt, slot, row);
        return;
    }
    copy_bytes(rt, word(rt, kRingBuffer), word(rt, chan + kSource) + offset, 0x10u);
    const u32 result =
        call(rt, ctx, 0x08B83B50u, {word(rt, kStageBuffer), word(rt, kRingBuffer), kChannelExtra + (slot << 6)});
    advance_channel(rt, chan, result);
    mix_channel(rt, slot, row);
}

// Decode state 1 (08B83858): like state 2, but a source that ran out continues from +0x10.
void refill_state1(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 row) {
    const u32 chan = kChannels + (slot << 6);
    if (static_cast<s32>(word(rt, chan + kLength)) < 0x10) {
        mix_channel(rt, slot, row);
        return;
    }
    const u32 offset = word(rt, chan + kOffset);
    if (static_cast<s32>(word(rt, chan + kLength)) < static_cast<s32>(offset + 0x10u)) {
        const u32 restart = word(rt, chan + kLoopStart);
        put(rt, chan + kOffset, restart);
        copy_bytes(rt, word(rt, kRingBuffer), word(rt, chan + kSource) + restart, 0x10u);
    } else {
        copy_bytes(rt, word(rt, kRingBuffer), word(rt, chan + kSource) + offset, 0x10u);
    }
    const u32 result =
        call(rt, ctx, 0x08B83B50u, {word(rt, kStageBuffer), word(rt, kRingBuffer), kChannelExtra + (slot << 6)});
    advance_channel(rt, chan, result);
    mix_channel(rt, slot, row);
}

// func_08B83234 (08B83234, 0x8CC bytes): the sound-system pump. It answers 0 on every exit.
void func_08B83234(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const auto at = [&frame](u32 offset) { return frame.at(offset); };
    // Prologue saves, then the frame variables the asm keeps in memory (a callee can change them, so every read goes
    // back to memory): 0 = a1, 4 = the pass, 8 = rows that decoded anything, 0xC = the row, 0x10 = slots decoded in
    // this row, 0x14 = pass << 3, 0x18 = the row buffer's offset, 0x1C = the current channel slot's address.
    put(rt, at(0x44u), ctx.gpr[31]);
    put(rt, at(0x40u), ctx.gpr[30]);
    put(rt, at(0x3Cu), ctx.gpr[23]);
    put(rt, at(0x38u), ctx.gpr[22]);
    put(rt, at(0x34u), ctx.gpr[21]);
    put(rt, at(0x30u), ctx.gpr[20]);
    put(rt, at(0x2Cu), ctx.gpr[19]);
    put(rt, at(0x28u), ctx.gpr[18]);
    put(rt, at(0x24u), ctx.gpr[17]);
    put(rt, at(0x20u), ctx.gpr[16]);
    put(rt, at(0x0u), ctx.gpr[5]);
    put(rt, at(0x4u), 0u);
    if (word(rt, kMixGate) == 0u) {
        for (;;) {
            const u32 pass = word(rt, at(0x4u));
            const u32 pass_again = word(rt, at(0x4u));
            put(rt, at(0x8u), 0u);
            const u32 pass_shift = pass << 3;                          // a3
            const u32 pass_offset = (pass_shift - pass_again) << 8;    // v1
            put(rt, at(0x14u), pass_shift);
            put(rt, at(0x18u), pass_offset);
            put(rt, at(0xCu), 0u);
            for (;;) {
                const u32 row_buffer = word(rt, at(0x18u)) + kMixRows; // s4
                put(rt, at(0x10u), 0u);
                fill_bytes(rt, row_buffer, 0x70u, 0u);
                put(rt, at(0x1Cu), kChannels);
                for (u32 slot = 0; slot != 8u; ++slot) {
                    const u32 chan = kChannels + (slot << 6);
                    if (word(rt, chan + kPlaying) != 0u) {
                        const u32 decoded = word(rt, at(0x10u));
                        const u32 flags = word(rt, chan + kFlags);
                        put(rt, at(0x10u), decoded + 1u);
                        if ((flags & 0x400u) != 0u) {
                            mix_channel(rt, slot, row_buffer);
                        } else if ((flags & 0x100u) != 0u) {
                            const u32 source = word(rt, chan + kSource);
                            playback_channel(rt, ctx, slot, row_buffer, flags, source, at(0x1Cu));
                        } else if (word(rt, chan + kSource) == 0u) {
                            mix_channel(rt, slot, row_buffer);
                        } else {
                            fill_bytes(rt, word(rt, kStageBuffer), 0x70u, 0u);
                            switch (byte_at(rt, chan + kFlags)) {
                            case 0: refill_state0(rt, ctx, slot, row_buffer); break;
                            case 1: refill_state1(rt, ctx, slot, row_buffer); break;
                            case 2: refill_state2(rt, ctx, slot, row_buffer); break;
                            default: mix_channel(rt, slot, row_buffer); break;
                            }
                        }
                    }
                    put(rt, at(0x1Cu), word(rt, at(0x1Cu)) + 0x40u);
                }
                // 08B83304: the row, the "any decoded" word and the next row's offset, all through memory.
                const u32 row = word(rt, at(0xCu));
                const u32 any = word(rt, at(0x8u));
                const u32 offset = word(rt, at(0x18u));
                const u32 decoded = word(rt, at(0x10u));
                put(rt, at(0xCu), row + 1u);
                put(rt, at(0x8u), any | decoded);
                put(rt, at(0x18u), offset + 0x70u);
                if (!(static_cast<s32>(row + 1u) < 0x10)) break;
            }
            if (word(rt, at(0x8u)) == 0u) {
                call(rt, ctx, 0x08C7AA10u, {word(rt, kLogContext), 1u, 0x20u, 0u, 0u});
            }
            const u32 pass_now = word(rt, at(0x4u));
            const u32 shift_now = word(rt, at(0x14u));
            const u32 output_now = word(rt, at(0x0u));
            const u32 queue = word(rt, output_now + 4u);
            call(rt, ctx, 0x08C7ABA0u, {queue, 0x8000u, ((shift_now - pass_now) << 8) + kMixRows});
            const u32 pass_last = word(rt, at(0x4u));
            const u32 gate = word(rt, kMixGate);
            put(rt, at(0x4u), pass_last ^ 1u);
            if (gate != 0u) break;
        }
    }
    const u32 output = word(rt, at(0x0u));
    call(rt, ctx, 0x08C7ABA0u, {word(rt, output + 4u), 0u, 0u});
    call(rt, ctx, 0x08C7AAA8u, {0u});
    ctx.gpr[31] = word(rt, at(0x44u));
    ctx.gpr[30] = word(rt, at(0x40u));
    ctx.gpr[23] = word(rt, at(0x3Cu));
    ctx.gpr[22] = word(rt, at(0x38u));
    ctx.gpr[21] = word(rt, at(0x34u));
    ctx.gpr[20] = word(rt, at(0x30u));
    ctx.gpr[19] = word(rt, at(0x2Cu));
    ctx.gpr[18] = word(rt, at(0x28u));
    ctx.gpr[17] = word(rt, at(0x24u));
    ctx.gpr[16] = word(rt, at(0x20u));
    ctx.gpr[2] = 0u;
}

// --- func_088F4C70 (0x8C8 bytes): the two draw-list entries of a scene element ------------
// The frame slots this function uses as vectors (three floats each) and matrices (four words each).
constexpr u32 kScratchOut = 0x54u;  // a copy of the item's position
constexpr u32 kScratchIn = 0x60u;   // the item's position, jittered in place
constexpr u32 kRefAxis = 0x3Cu;     // the (0, 1, 0) axis of the first entry
constexpr u32 kFromScene = 0x18u;   // the three floats func_089551E0 fills at +0x6C
constexpr u32 kVec24 = 0x24u;
constexpr u32 kVec30 = 0x30u;
constexpr u32 kVec48 = 0x48u;
constexpr u32 kAnswer = 0x6Cu;
constexpr u32 kMatrix1 = 0x7Cu;
constexpr u32 kMatrix2 = 0x8Cu;
constexpr u32 kMatrix3 = 0x9Cu;
constexpr u32 kExtraSlot = 0xB4u;

// The three constants the asm loads as bit patterns.
constexpr float kThreePointSix = std::bit_cast<float>(0x40666666u);
constexpr float kFive = std::bit_cast<float>(0x40A00000u);
constexpr float kThousand = std::bit_cast<float>(0x447A0000u);
constexpr float kTenMillion = std::bit_cast<float>(0x4B189680u);
constexpr float kTwoTo31 = std::bit_cast<float>(0x4F000000u);
constexpr float kTiny = std::bit_cast<float>(0x3E84816Fu);
constexpr float kHalf = std::bit_cast<float>(0x3F000000u);
constexpr float kTenth = std::bit_cast<float>(0x3DCCCCCDu);
constexpr float kNineteenHundredths = std::bit_cast<float>(0x3D4CCCCDu);
constexpr float kMinusNineteenHundredths = std::bit_cast<float>(0xBD4CCCCDu);

// `trunc.w.s` + `mfc1`: a plain float -> signed word conversion.
s32 trunc_signed(float value) { return gt::trunc_word(value); }

// The compiler's float -> unsigned word: `trunc.w.s`; `c.le.s 2^31`; the `sub.s` + `or 0x80000000` fixup.
u32 trunc_unsigned(float value) {
    if (value >= kTwoTo31) return static_cast<u32>(gt::trunc_word(value - kTwoTo31)) | 0x80000000u;
    return static_cast<u32>(gt::trunc_word(value));
}


} // namespace

#define NEW1049(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1049_p52::name, gt::ReturnKind::kind)
NEW1049(0x08B83234u, func_08B83234, Word);

} // namespace new_batch_main_1049_p52
} // namespace gt::game
