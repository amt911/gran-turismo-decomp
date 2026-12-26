// Functions that share the helpers of this file.
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

float call_taking_float(Game &game, u32 target, std::initializer_list<u32> arguments, float f12) {
    const GuestResult result = call_address(game, target, arguments, {f12});
    return result.f0;
}

} // namespace

// 0x08941D74 (a0 = array base, a1 = 0xC0-byte source lanes, a2 = the lane count written so far): for three
// blocks of 0x268 bytes at a0 + 0x4A8 + (a2*3 + i)*0x268, fill the 0x18-entry runs from the source's bytes,
// scale them, and finish each group with the 0x08946734/0x089468C0 helpers. Returns 3.
GT_FUNCTION(0x08941D74u, func_08941D74, Void, (Game &game, u32 a0, u32 source, u32 a2)) {
    constexpr float kScaled = std::bit_cast<float>(0x3C23D70Au);      // 0.01
    constexpr float kNegFull = std::bit_cast<float>(0xC37F0000u);     // -255.0
    constexpr float kFull = std::bit_cast<float>(0x437F0000u);        // 255.0
    constexpr float kLevels = std::bit_cast<float>(0x43480000u);      // 200.0
    constexpr float kHundred = std::bit_cast<float>(0x42C80000u);     // 100.0
    constexpr float kNinety = std::bit_cast<float>(0x42B40000u);      // 90.0
    constexpr float kSeventyTwo = std::bit_cast<float>(0x42480000u);  // 72.0
    constexpr float kDegrees = std::bit_cast<float>(0x3C8EFA35u);     // pi/180
    constexpr float kHalfPi = std::bit_cast<float>(0x3FC90FDBu);      // pi/2
    constexpr float kQuarterPi = std::bit_cast<float>(0x3F490FDBu);   // pi/4
    constexpr float kInverseLevels = std::bit_cast<float>(0x3E8E38E4u);  // 1/3.6
    constexpr float kInverseRate = std::bit_cast<float>(0x415E38E4u);    // 1000/72
    constexpr float kInverseOther = std::bit_cast<float>(0x41B1C71Du);   // 200/9
    constexpr float kGravityStep = std::bit_cast<float>(0x411CCCCDu);    // 9.8
    constexpr float kTwenty = std::bit_cast<float>(0x41A00000u);      // 20.0
    constexpr float kOne = 1.0f;
    constexpr u32 kSettings = 0x08CDE508u;
    constexpr u32 kLaneFractions = 0x08CDE613u;

    Frame frame(game, 0x40u);
    u32 block = a0 + a2 * 3u * 0x268u + 0x4A8u;

    for (u32 index = 0u; index != 3u; ++index) {
        // The header bytes and the counters of the block and its source lane.
        put8(game, block + 0x250u, u8_at(game, source + 3u));
        put(game, block + 0x254u, 0u);
        put8(game, block + 0x251u, u8_at(game, source + 4u));
        put(game, block + 0x258u, 0u);
        put(game, block + 0x25Cu, 0u);
        put(game, block + 0x260u, 0u);
        put(game, block + 0x264u, 0u);
        const u32 header = u8_at(game, source + 0x48u);
        const u32 count_first = u8_at(game, source + 9u);
        put8(game, source + 0x20u, 0u);
        put8(game, source + 0x40u, header);
        put8(game, source + 0x30u, 0u);
        put8(game, source + 0x28u, 0u);
        put8(game, source + 0x38u, 0u);
        const u32 count_second = u8_at(game, source + 0xAu);
        put(game, block + 0x164u, 0u);

        // The first run walks its slots downwards (the asm's `addiu v0, v0, -4`) and keeps the largest of the
        // +0x30 fractions, with the +0x00 one that produced it.
        if (static_cast<s32>(count_first) > 0) {
            float largest = 0.0f;
            u32 slot = block + 0x100u + count_first * 4u;
            u32 lane = source;
            for (u32 entry = 0u; entry != count_first; ++entry) {
                const float fraction = static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x20u)))) / kNegFull;
                put_float(game, slot, fraction);
                const float level = static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x30u)))) / kLevels;
                put_float(game, slot + 0x30u, level);
                if (largest < level) {
                    largest = level;
                    put_float(game, block + 0x164u, fraction);
                }
                put_float(game, slot + 0x78u, static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x40u)))) / kLevels);
                slot -= 4u;
                lane += 1u;
            }
        }
        const float largest_first = float_at(game, block + 0x164u);
        if (largest_first != 0.0f) {
            const float scaled = hot::psp_mul(largest_first, -kInverseRate);
            const float inverse = kOne / scaled;
            put_float(game, block + 0x254u, inverse);
            if (u8_at(game, block + 0x250u) == 0u) {
                put_float(game, block + 0x254u, kOne / hot::psp_mul(largest_first, -kInverseOther));
            }
        }

        // The second run walks the same slots upwards and overwrites the fields the first one wrote.
        put_float(game, block + 0x16Cu, kOne);
        put(game, block + 0x168u, 0u);
        if (static_cast<s32>(count_second) > 0) {
            float largest = 0.0f;
            u32 slot = block + 0x100u + count_first * 4u;
            u32 lane = source;
            for (u32 entry = 0u; entry != count_second; ++entry) {
                const float fraction = static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x28u)))) / kFull;
                put_float(game, slot, fraction);
                const float level = static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x38u)))) / kLevels;
                put_float(game, slot + 0x30u, level);
                if (largest < level) {
                    largest = level;
                    put_float(game, block + 0x168u, fraction);
                    put_float(game, block + 0x16Cu, level);
                }
                put_float(game, slot + 0x78u, static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x48u)))) / kLevels);
                slot += 4u;
                lane += 1u;
            }
        }
        const float largest_second = float_at(game, block + 0x168u);
        if (largest_second != 0.0f) {
            const float inverse = kOne / hot::psp_mul(largest_second, kInverseRate);
            put_float(game, block + 0x258u, inverse);
            if (u8_at(game, block + 0x250u) == 0u) {
                put_float(game, block + 0x258u, kOne / hot::psp_mul(largest_second, kInverseOther));
            }
        }

        const u32 entries = count_first + count_second - 1u;
        func_08946734(game, block + 0xF8u, entries, block + 0x104u, block + 0x134u);
        func_08946734(game, block + 0x170u, entries, block + 0x104u, block + 0x17Cu);

        // The +0x94/+0x9C run, scaled by the global setting (72.0 when unset).
        const u32 setting = u8_at(game, kSettings + 0x167u);
        float scale = kSeventyTwo;
        const u32 count_third = u8_at(game, source + 0xFu);
        if (setting != 0u) scale = static_cast<float>(static_cast<s32>(setting));
        const float run_scale = hot::psp_mul(scale, kInverseLevels);
        if (static_cast<s32>(count_third) > 0) {
            u32 slot = block;
            u32 lane = source;
            for (u32 entry = 0u; entry != count_third; ++entry) {
                put_float(game, slot + 0x1C4u, hot::psp_mul(run_scale, static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x94u))))) / kFull);
                put_float(game, slot + 0x1E4u, static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x9Cu)))) / kLevels);
                slot += 4u;
                lane += 1u;
            }
        }
        func_08946734(game, block + 0x1ACu, count_third, block + 0x1C4u, block + 0x1E4u);

        // The +0x10/+0x18 run, its scale in degrees clamped to pi/2.
        float heading = kNinety;
        const u32 angle = u8_at(game, source + 2u);
        put8(game, source + 0x10u, 0u);
        put8(game, source + 0x18u, 0u);
        if (angle != 0u) heading = static_cast<float>(static_cast<s32>(angle));
        const float radians = hot::psp_mul(heading, kDegrees);
        const float clamped = (kHalfPi < radians) ? kHalfPi : radians;
        const u32 count_fourth = u8_at(game, source + 8u);
        if (static_cast<s32>(count_fourth) > 0) {
            u32 slot = block;
            u32 lane = source;
            for (u32 entry = 0u; entry != count_fourth; ++entry) {
                put_float(game, slot + 0x78u, hot::psp_mul(clamped, static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x10u))))) / kFull);
                put_float(game, slot + 0x98u, static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x18u)))) / kLevels);
                slot += 4u;
                lane += 1u;
            }
        }
        func_08946734(game, block + 0x6Cu, count_fourth, block + 0x78u, block + 0x98u);

        // The +0x50/+0x56 run; the first entry with both bytes clear also records 1/scale and the +0xC4 word.
        put8(game, block + 0x253u, 0u);
        const u32 setting_low = u8_at(game, kSettings + 0x167u);
        float low_scale = kSeventyTwo;
        put8(game, source + 0x50u, 0u);
        put8(game, source + 0x56u, 0u);
        const u32 count_fifth = u8_at(game, source + 0xCu);
        if (setting_low != 0u) low_scale = static_cast<float>(static_cast<s32>(setting_low));
        const float low_run = hot::psp_mul(low_scale, kInverseLevels);
        if (static_cast<s32>(count_fifth) > 0) {
            u32 slot = block;
            u32 lane = source;
            u32 seen = 0u;
            u32 armed = 1u;
            for (u32 entry = 0u; entry != count_fifth; ++entry) {
                put_float(game, slot + 0xC8u, hot::psp_mul(low_run, static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x50u))))) / kFull);
                put_float(game, slot + 0xE0u, static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x56u)))) / kLevels);
                if (armed != 0u) {
                    if (seen > 0u) {
                        if (u8_at(game, lane + 0x55u) == 0u && u8_at(game, lane + 0x56u) != 0u) {
                            put_float(game, block + 0x264u, float_at(game, slot + 0xC4u));
                            put_float(game, block + 0x260u, kOne / low_run);
                            armed = 0u;
                        }
                    } else {
                        armed = 1u;
                    }
                }
                ++seen;
                slot += 4u;
                lane += 1u;
            }
        }
        func_08946734(game, block + 0xBCu, count_fifth, block + 0xC8u, block + 0xE0u);

        // A float answer clamped to pi/4, and (from it) the turn rate.
        const float answer = func_08949C24(game, block);
        put_float(game, block + 0xB8u, answer);
        if (kQuarterPi < answer) put_float(game, block + 0xB8u, kQuarterPi);
        const float clamped_answer = float_at(game, block + 0xB8u);
        if (0.0f < clamped_answer) {
            const float rate = kHalfPi / hot::psp_mul(clamped_answer, kInverseRate);
            put_float(game, block + 0x25Cu, rate);
            if (u8_at(game, block + 0x251u) == 0u) {
                const float other = call_taking_float(game, 0x08B49CC8u, {block}, clamped_answer);
                put_float(game, block + 0x25Cu, kOne / hot::psp_mul(other, kInverseOther));
            }
        }

        // The per-block fractions from the global byte table, then 24 scaled lanes.
        const u32 fraction = u8_at(game, kLaneFractions + index);
        u32 limit = u8_at(game, source);
        float limit_value = kHundred;
        const float fraction_scaled = hot::psp_mul(static_cast<float>(static_cast<s32>(fraction)), kScaled);
        if (limit != 0u) limit_value = static_cast<float>(static_cast<s32>(limit));
        const float limit_scaled = hot::psp_mul(limit_value, kScaled);
        {
            u32 slot = block;
            u32 lane = source;
            for (u32 entry = 0u; entry != 0x18u; ++entry) {
                const u32 factor = u8_at(game, lane + 0x64u);
                if (factor == 0u) {
                    put_float(game, slot + 8u, limit_scaled);
                } else {
                    put_float(game, slot + 8u, hot::psp_mul(limit_scaled, hot::psp_mul(static_cast<float>(static_cast<s32>(factor)), kScaled)));
                }
                slot += 4u;
                lane += 1u;
            }
        }
        const float ratio = fraction_scaled / limit_scaled;
        put_float(game, block + 4u, hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (source + 1u)))), kScaled));
        put_float(game, block + 0x68u, ratio);
        if (kOne < ratio) put_float(game, block + 0x68u, kOne);

        // The +0x5C/+0x60 run, the +0x5C byte zeroed first.
        const u32 count_sixth = u8_at(game, source + 0xBu);
        put8(game, source + 0x5Cu, 0u);
        if (static_cast<s32>(count_sixth) > 0) {
            u32 slot = block;
            u32 lane = source;
            for (u32 entry = 0u; entry != count_sixth; ++entry) {
                put_float(game, slot + 0x230u, hot::psp_mul(hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x5Cu)))), kTwenty), kGravityStep));
                put_float(game, slot + 0x240u, static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x60u)))) / kLevels);
                slot += 4u;
                lane += 1u;
            }
        }
        func_08946734(game, block + 0x224u, count_sixth, block + 0x230u, block + 0x240u);

        const float measured = call_taking_float(game, 0x089468C0u, {block + 0x170u}, 0.0f);
        const float weighted = hot::psp_mul(measured, kGravityStep);
        put_float(game, block, weighted);
        if (weighted == 0.0f) put_float(game, block, kGravityStep);

        block += 0x268u;
        source += 0xC0u;
    }
}

} // namespace gt::game
