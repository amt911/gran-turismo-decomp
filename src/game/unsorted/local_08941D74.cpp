// Functions that share the helpers of this file.
#include "gt/globals/08CDE.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0894.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

float call_taking_float(Game &game, u32 target, std::initializer_list<u32> arguments, float clamped_value) {
    const GuestResult result = call_address(game, target, arguments, {clamped_value});
    return result.f0;
}

} // namespace

// 0x08941D74 (car_record = array base, a1 = 0xC0-byte source lanes, a2 = the lane count written so far): for three
// blocks of 0x268 bytes at car_record + 0x4A8 + (a2*3 + i)*0x268, fill the 0x18-entry runs from the source's bytes,
// scale them, and finish each group with the 0x08946734/0x089468C0 helpers. Returns 3.
GT_FUNCTION(0x08941D74u, unpack_tyre_parameters, Void, (Game &game, Ptr<CarRecord> car_record, Ptr<Object_08941D74_1> source, u32 a2)) {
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
    constexpr u32 kSettings = &g_settings_table;
    constexpr u32 kLaneFractions = table_tyre_lane_fractions;

    GT_FRAME(0x40u);
    Ptr<Object_08949C24> block = car_record + a2 * 3u * 0x268u + 0x4A8u;

    for (u32 index = 0u; index != 3u; ++index) {
        // The header bytes and the counters of the block and its source lane.
        block->f250 = source->f3;
        block->f254 = 0.0f;
        block->f251 = source->f4;
        block->f258 = 0.0f;
        block->f25C = 0.0f;
        block->f260 = 0.0f;
        block->f264 = 0.0f;
        const u32 header = source->header[0u];
        const u32 count_first = source->count_first;
        source->f20[0u] = 0u;
        source->f40[0u] = header;
        source->f30[0u] = 0u;
        source->f28[0u] = 0u;
        source->f38[0u] = 0u;
        const u32 count_second = source->count_second;
        block->f164 = 0.0f;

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
                    block->f164 = fraction;
                }
                put_float(game, slot + 0x78u, static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x40u)))) / kLevels);
                slot -= 4u;
                lane += 1u;
            }
        }
        const float largest_first = block->f164;
        if (largest_first != 0.0f) {
            const float scaled = hot::psp_mul(largest_first, -kInverseRate);
            const float inverse = kOne / scaled;
            block->f254 = inverse;
            if (block->f250 == 0u) {
                block->f254 = kOne / hot::psp_mul(largest_first, -kInverseOther);
            }
        }

        // The second run walks the same slots upwards and overwrites the fields the first one wrote.
        block->f16C = kOne;
        block->f168 = 0.0f;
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
                    block->f168 = fraction;
                    block->f16C = level;
                }
                put_float(game, slot + 0x78u, static_cast<float>(static_cast<s32>(u8_at(game, (lane + 0x48u)))) / kLevels);
                slot += 4u;
                lane += 1u;
            }
        }
        const float largest_second = block->f168;
        if (largest_second != 0.0f) {
            const float inverse = kOne / hot::psp_mul(largest_second, kInverseRate);
            block->f258 = inverse;
            if (block->f250 == 0u) {
                block->f258 = kOne / hot::psp_mul(largest_second, kInverseOther);
            }
        }

        const u32 entries = count_first + count_second - 1u;
        check_three_conditions_and_clear(game, address_of(block->curve_entries), entries, address_of(block->f104), address_of(block->f130[1u]));
        check_three_conditions_and_clear(game, address_of(block->f170), entries, address_of(block->f104), address_of(block->f17C));

        // The +0x94/+0x9C run, scaled by the global setting (72.0 when unset).
        const u32 setting = u8_at(game, kSettings + 0x167u);
        float scale = kSeventyTwo;
        const u32 count_third = source->count_third;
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
        check_three_conditions_and_clear(game, address_of(block->curve_third), count_third, address_of(block->f1C4[0u]), address_of(block->f1E4[0u]));

        // The +0x10/+0x18 run, its scale in degrees clamped to pi/2.
        float heading = kNinety;
        const u32 angle = source->angle;
        source->f10[0u] = 0u;
        source->f18[0u] = 0u;
        if (angle != 0u) heading = static_cast<float>(static_cast<s32>(angle));
        const float radians = hot::psp_mul(heading, kDegrees);
        const float clamped = (kHalfPi < radians) ? kHalfPi : radians;
        const u32 count_fourth = source->count_fourth;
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
        check_three_conditions_and_clear(game, address_of(block->curve_fourth), count_fourth, address_of(block->f78[0u]), address_of(block->f98[0u]));

        // The +0x50/+0x56 run; the first entry with both bytes clear also records 1/scale and the +0xC4 word.
        block->f253 = 0u;
        const u32 setting_low = u8_at(game, kSettings + 0x167u);
        float low_scale = kSeventyTwo;
        source->f50[0u] = 0u;
        source->f56[0u] = 0u;
        const u32 count_fifth = source->count_fifth;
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
                            block->f264 = float_at(game, slot + 0xC4u);
                            block->f260 = kOne / low_run;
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
        check_three_conditions_and_clear(game, address_of(block->curve_fifth), count_fifth, address_of(block->fC8[0u]), address_of(block->fE0[0u]));

        // A float answer clamped to pi/4, and (from it) the turn rate.
        const float answer = find_curve_peak_angle(game, block);
        block->fB8 = answer;
        if (kQuarterPi < answer) block->fB8 = kQuarterPi;
        const float clamped_answer = block->fB8;
        if (0.0f < clamped_answer) {
            const float rate = kHalfPi / hot::psp_mul(clamped_answer, kInverseRate);
            block->f25C = rate;
            if (block->f251 == 0u) {
                const float other = call_taking_float(game, 0x08B49CC8u, {block}, clamped_answer);
                block->f25C = kOne / hot::psp_mul(other, kInverseOther);
            }
        }

        // The per-block fractions from the global byte table, then 24 scaled lanes.
        const u32 fraction = u8_at(game, kLaneFractions + index);
        u32 limit = source->limit;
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
        block->f4 = hot::psp_mul(static_cast<float>(static_cast<s32>(source->f1)), kScaled);
        block->ratio = ratio;
        if (kOne < ratio) block->ratio = kOne;

        // The +0x5C/+0x60 run, the +0x5C byte zeroed first.
        const u32 count_sixth = source->count_sixth;
        source->f5C[0u] = 0u;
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
        check_three_conditions_and_clear(game, address_of(block->curve_sixth), count_sixth, address_of(block->f230[0u]), address_of(block->f240[0u]));

        const float measured = call_taking_float(game, 0x089468C0u, {block + 0x170u}, 0.0f);
        const float weighted = hot::psp_mul(measured, kGravityStep);
        block->weighted = weighted;
        if (weighted == 0.0f) block->weighted = kGravityStep;

        ++block;
        ++source;
    }
}

} // namespace gt::game
