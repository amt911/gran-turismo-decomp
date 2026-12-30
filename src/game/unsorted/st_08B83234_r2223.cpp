// Structured rewrites of functions from 08B83234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D73.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B83234_r2223 {

using namespace gt::game::structured;

namespace {

static constexpr u32 kChannels_r2223 = table_08D73CD4;
static constexpr u32 kPending_r2223 = table_08D73ED4;
static constexpr u32 kEncodedBlock_r2223 = &g_08D740E0;
static constexpr u32 kSampleBuffer_r2223 = &g_08D740E4;

// value / 127 as the compiler open-coded it: (the signed high word of value * scale, plus value) >> 6, plus one for negatives.
static s32 mul_scaled_r2223(s32 value, u32 scale) {
    const s32 high = high_product_signed(value, signed_of(scale));
    return (signed_of(static_cast<u32>(high) + static_cast<u32>(value)) >> 6) - (value >> 31);
}

// 0x08B83544: adds the 28 samples of the sample buffer to the 28 stereo frames of `row` with the channel's gain, after
// advancing its fade (0x7F when not fading; when the fade reaches its length the pending parameters are applied).
// The loop is entered with the flags word in hand, so a finished fade is seen before the gain is reloaded.
static void mix_channel_r2223(Runtime &rt, u32 slot, u32 row) {
    const u32 channel = kChannels_r2223 + slot * 0x40u;
    const u32 pending = kPending_r2223 + slot * 0x40u;
    const u32 samples = word(rt, kSampleBuffer_r2223);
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
        s32 left_level = mul_scaled_r2223(signed_of(word(rt, channel + 8u) * gain), 0x81020409);
        s32 right_level = mul_scaled_r2223(signed_of(word(rt, channel + 0xCu) * gain), 0x81020409);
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
static void advance_channel_r2223(Runtime &rt, AllegrexContext &ctx, u32 channel, u32 slot) {
    const u32 result = call(rt, ctx, 0x08B83B50u, {word(rt, kSampleBuffer_r2223), word(rt, kEncodedBlock_r2223),
                                                  kChannels_r2223 + slot * 0x40u + 0x30u});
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

} // namespace st_08B83234_r2223
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B83234_r2223;

// Forwards voice..t1 to platform::sas_set_adsr_mode(0x08D74100, voice..t1, 0x80420000) when the module at 0x08D740F8 is up and returns its
// answer; otherwise returns the error 0x80420100.
GT_FUNCTION(0x08B84164u, set_voice_adsr_mode, Word, (Game &game, u32 voice, u32 flags, u32 attack_mode, u32 value, u32 sustain_mode, u32 release_mode)) {
    const u32 arg0 = voice, arg1 = flags, arg2 = attack_mode, arg3 = value;
    const u32 arg4 = sustain_mode, arg5 = release_mode;
    Frame frame(game, 0x10u);
    Saved(game.rt, game.ctx, frame, {{31u, 0x0u}});
    u32 result = 0x80420100u;
    if (g_08D740F8 != 0u) {
          // what an empty callee hands back
        result = platform::sas_set_adsr_mode(game, data_08D74100, arg0, arg1, arg2, arg3, arg4, arg5);
    }
    return result;
}

} // namespace gt::game
