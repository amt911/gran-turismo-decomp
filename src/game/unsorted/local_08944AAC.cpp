// Functions that share the helpers of this file.
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

static bool nan_result_r3218(float a, float b, float &result) {
    if (!std::isnan(a) && !std::isnan(b)) return false;
    result = float_of(bits_of(std::isnan(a) ? a : b) | 0x00400000u);
    return true;
}
static float multiply_r3218(float a, float b) {
    float result;
    return nan_result_r3218(a, b, result) ? result : psp_mul(a, b);
}
static float divide_r3218(float a, float b) {
    float result;
    return nan_result_r3218(a, b, result) ? result : a / b;
}
static float subtract_r3218(float a, float b) {
    float result;
    return nan_result_r3218(a, b, result) ? result : a - b;
}
static float add_r3218(float a, float b) {
    float result;
    return nan_result_r3218(a, b, result) ? result : a + b;
}
static float clamp_unit_r3218(float value) {
    if (1.0f < value) return 1.0f;
    if (value < 0.0f) return 0.0f;
    return value;
}
static float negate_float_r3218(float value) {
    return float_of(bits_of(value) ^ 0x80000000u);
}

} // namespace

// Writes five performance ratings of an object (argument 0) to the floats at arguments 1 to 5, four of them clamped to [0, 1].
// The ratings come from simulating both sides (index 0 and 1) through their curves. Returns the last output pointer.
GT_FUNCTION(0x08944AACu, func_08944AAC, Void, (Game &game, u32 object, u32 out_first, u32 out_second, u32 out_third, u32 out_fourth, u32 out_fifth)) {
    Frame frame(game, 0x130u);
    put(game, frame.at(0xBCu), out_second);
    put(game, frame.at(0xC0u), out_third);
    put(game, frame.at(0xC4u), out_fourth);
    put(game, frame.at(0xC8u), out_fifth);

    const u32 context = func_08944A70(game);
    func_089466A0(game, context, 0xFFFFFFFFu, 0u);

    // Per side: a mark, an entry looked up, a kind, a divisor, a base, a product and a sample.
    for (u32 side = 0u; side < 2u; ++side) {
        put(game, frame.at(0x08u + 4u * side), side * 2u);
        const u32 entry = func_0894268C(game, object, side * 2u, 0u);
        put_float(game, frame.at(0x28u + 4u * side), float_at(game, object + 0x13D0u + 4u * side));
        put(game, frame.at(0x10u + 4u * side), entry);
        put(game, frame.at(0x18u + 4u * side), 2u);
        put_float(game, frame.at(0x20u + 4u * side), 2.0f);
        const float product = multiply_r3218(float_at(game, entry + 8u), float_at(game, object + 0x1350u + 4u * side));
        const float input = float_at(game, object + 0x1398u + 4u * side);
        put_float(game, frame.at(0x30u + 4u * side), product);
        const float sample = func_08B499B8(game, input);
        put_float(game, frame.at(0x38u + 4u * side), sample);
    }

    // First rating: where object[0x1360] lies between 100/3 and 100.
    const float rating_first =
        divide_r3218(subtract_r3218(float_at(game, object + 0x1360u), float_of(0x42055556u)), float_of(0x42855556u));
    put_float(game, frame.at(0x94u), add_r3218(float_at(game, object + 0x5Cu), float_at(game, object + 0x13F8u)));
    put_float(game, out_first, clamp_unit_r3218(rating_first));

    const u32 record = context + 4u;
    const u32 state = object + 0x270u;
    const u32 entries = object + 0x170u;  // signed halfword count, then one word per entry
    put(game, frame.at(0x84u), record);
    const s32 count = s16_at(game, entries);
    const float base_scale = float_at(game, state + 0x84u);
    put(game, frame.at(0x90u), 0u);
    put_float(game, frame.at(0x80u), base_scale);

    // The best value over all entries is kept at frame 0x90.
    if (count > 0) {
        const float base_first = float_at(game, frame.at(0x28u));
        const float base_second = float_at(game, frame.at(0x2Cu));
        put_float(game, frame.at(0xB8u), base_first);
        const u32 mark_first = word(game, frame.at(0x08u));
        put_float(game, frame.at(0xB4u), base_second);
        put(game, frame.at(0xB0u), mark_first);
        const float product_first = float_at(game, frame.at(0x30u));
        const float product_second = float_at(game, frame.at(0x34u));
        const float sample_first = float_at(game, frame.at(0x38u));
        const float sample_second = float_at(game, frame.at(0x3Cu));
        const u32 table_first = word(game, frame.at(0x10u)) + 0x224u;
        const u32 table_second = word(game, frame.at(0x14u)) + 0x224u;
        const float divisor_first = float_at(game, frame.at(0x20u));
        const float divisor_second = float_at(game, frame.at(0x24u));
        const u32 mark_second = word(game, frame.at(0x0Cu));
        put_float(game, frame.at(0xACu), product_first);
        put_float(game, frame.at(0x50u), product_second);
        put_float(game, frame.at(0x54u), sample_first);
        put_float(game, frame.at(0x58u), sample_second);
        s32 index = 0;
        do {
            const float input = float_at(game, entries + static_cast<u32>(index) * 4u + 0x0Cu);
            put_float(game, frame.at(0x00u), input);
            put_float(game, frame.at(0x04u), 1.0f);
            func_0895BBD8(game, state, frame.at(0x00u), frame.at(0x04u));
            const float first = func_0894BF60(game, entries, float_at(game, frame.at(0x00u)));
            const float second = func_0894BFF4(game, entries, first, float_at(game, frame.at(0x00u)));
            const float scale = float_at(game, frame.at(0x80u));
            const float ratio = divide_r3218(float_at(game, frame.at(0x00u)), scale);
            const float factor_third = float_at(game, object + 0x1404u);
            const float factor_fourth = float_at(game, object + 0x1408u);
            const float factor_second = float_at(game, object + 0x1400u);
            float distance = multiply_r3218(scale, second);
            const float square = multiply_r3218(ratio, ratio);
            const float square_first = multiply_r3218(square, factor_second);
            const float square_second = multiply_r3218(square, factor_third);
            const float square_third = multiply_r3218(square, factor_fourth);
            const float interpolated = func_089467AC(game, word(game, frame.at(0x84u)), ratio);
            const float threshold =
                multiply_r3218(interpolated, float_at(game, word(game, frame.at(0x84u)) + 0x148u));
            if (func_0895BBA4(game, state) != 0u) {
                distance = multiply_r3218(distance, float_at(game, frame.at(0x04u)));
            }

            const float upper = add_r3218(square_second, base_first);
            const float lower = add_r3218(square_third, base_second);
            float carried = 0.0f;
            for (s32 step = 0; step < 3; ++step) {
                const float drop =
                    divide_r3218(multiply_r3218(float_at(game, frame.at(0x94u)), carried), float_at(game, object + 0x18u));
                float near = subtract_r3218(upper, drop);
                const float far = add_r3218(drop, lower);
                if (near < 0.0f) near = 0.0f;
                const float side_second =
                    add_r3218(divide_r3218(far, divisor_second), float_at(game, object + 0x418u));
                const float side_first =
                    add_r3218(divide_r3218(near, divisor_first), float_at(game, object + 0x3A4u));
                const float curve_first = func_08946C58(game, object, mark_first, side_first);
                const float curve_second = func_08946C58(game, object, mark_second, side_second);
                const float weight_first = func_089467AC(game, table_first, curve_first);
                float term_first = multiply_r3218(
                    multiply_r3218(product_first, weight_first), float_at(game, object + 0x137Cu));
                const float weight_second = func_089467AC(game, table_second, curve_second);
                term_first = multiply_r3218(
                    multiply_r3218(divisor_first, multiply_r3218(side_first, term_first)), sample_first);
                float term_second = multiply_r3218(
                    multiply_r3218(product_second, weight_second), float_at(game, object + 0x1380u));
                term_second = multiply_r3218(
                    multiply_r3218(divisor_second, multiply_r3218(side_second, term_second)), sample_second);
                const u32 mode = u8_at(game, state);
                float candidate;
                if (mode == 0u) {
                    candidate = term_second;
                } else if (mode == 1u) {
                    candidate = term_first;
                } else {
                    candidate = add_r3218(term_first, term_second);
                }
                const float limit = subtract_r3218(
                    distance,
                    add_r3218(square_first, multiply_r3218(threshold, add_r3218(side_first, side_second))));
                carried = candidate < limit ? candidate : limit;
            }
            if (float_at(game, frame.at(0x90u)) < carried) put_float(game, frame.at(0x90u), carried);
            ++index;
        } while (index < s16_at(game, entries));
    }

    // Second rating: half of the best over object[0x13CC].
    const float best = float_at(game, frame.at(0x90u));
    const float rating_second = multiply_r3218(divide_r3218(best, float_at(game, object + 0x13CCu)), 0.5f);
    put_float(game, word(game, frame.at(0xBCu)), clamp_unit_r3218(rating_second));

    // Third rating: three steps of both sides together, limited to 16 * object[0x13CC].
    const float scaled_first = multiply_r3218(float_at(game, object + 0x1404u), float_of(0x451C4002u));
    const float scaled_second = multiply_r3218(float_at(game, object + 0x1408u), float_of(0x451C4002u));
    const float full = float_at(game, object + 0x13CCu);
    const float base_first = float_at(game, frame.at(0x28u));
    const u32 mark_first = word(game, frame.at(0x08u));
    put_float(game, frame.at(0x8Cu), scaled_first);
    const float cap = multiply_r3218(full, 16.0f);
    const u32 mark_second = word(game, frame.at(0x0Cu));
    put(game, frame.at(0x64u), mark_first);
    const float start_first = add_r3218(float_at(game, frame.at(0x8Cu)), base_first);
    const float base_second = float_at(game, frame.at(0x2Cu));
    put(game, frame.at(0x60u), mark_second);
    const float start_second = add_r3218(scaled_second, base_second);
    const u32 table_first = word(game, frame.at(0x10u)) + 0x224u;
    const u32 table_second = word(game, frame.at(0x14u)) + 0x224u;
    put_float(game, frame.at(0x9Cu), start_first);
    put_float(game, frame.at(0x98u), start_second);
    const float product_second = float_at(game, frame.at(0x34u));
    const float product_first = float_at(game, frame.at(0x30u));
    const float divisor_first = float_at(game, frame.at(0x20u));
    const float divisor_second = float_at(game, frame.at(0x24u));
    const float sample_first = float_at(game, frame.at(0x38u));
    const float sample_second = float_at(game, frame.at(0x3Cu));
    put_float(game, frame.at(0x5Cu), product_first);
    put_float(game, frame.at(0xA4u), product_second);
    put(game, frame.at(0xA8u), table_first);
    put(game, frame.at(0xA0u), table_second);

    float total = 0.0f;
    for (s32 step = 0; step < 3; ++step) {
        const float drop =
            divide_r3218(multiply_r3218(float_at(game, frame.at(0x94u)), total), float_at(game, object + 0x18u));
        float far = subtract_r3218(float_at(game, frame.at(0x98u)), drop);
        const float near = add_r3218(drop, float_at(game, frame.at(0x9Cu)));
        if (far < 0.0f) far = 0.0f;
        const float side_first =
            add_r3218(divide_r3218(near, divisor_first), float_at(game, object + 0x3A4u));
        const float side_second =
            add_r3218(divide_r3218(far, divisor_second), float_at(game, object + 0x418u));
        const float curve_first =
            func_08946C58(game, object, word(game, frame.at(0x64u)), side_first);
        const float curve_second =
            func_08946C58(game, object, word(game, frame.at(0x60u)), side_second);
        const float weight_first = func_089467AC(game, word(game, frame.at(0xA8u)), curve_first);
        float term_first = multiply_r3218(
            multiply_r3218(float_at(game, frame.at(0x5Cu)), weight_first), float_at(game, object + 0x137Cu));
        const float weight_second = func_089467AC(game, word(game, frame.at(0xA0u)), curve_second);
        float term_second = multiply_r3218(float_at(game, frame.at(0xA4u)), weight_second);
        term_first = multiply_r3218(
            divisor_first, multiply_r3218(side_first, multiply_r3218(term_first, sample_first)));
        term_second = multiply_r3218(
            multiply_r3218(term_second, float_at(game, object + 0x1380u)), sample_second);
        total = add_r3218(
            term_first, multiply_r3218(divisor_second, multiply_r3218(side_second, term_second)));
        if (!(total < cap)) total = cap;
    }
    const float rating_third =
        divide_r3218(subtract_r3218(divide_r3218(total, float_at(game, object + 0x13CCu)), 0.5f), 3.5f);
    const u32 out_third_ptr = word(game, frame.at(0xC0u));
    const u32 kind_first = word(game, frame.at(0x18u));
    put_float(game, out_third_ptr, clamp_unit_r3218(rating_third));

    // The rate only exists when at least one side is of kind 2.
    bool has_first = false;
    float gain = 0.0f;
    if (kind_first == 2u) {
        has_first = true;
        gain = add_r3218(
            multiply_r3218(
                multiply_r3218(float_at(game, object + 0x28u), float_at(game, object + 0x374u)), divisor_first),
            gain);
    }
    const bool second_is_two = word(game, frame.at(0x1Cu)) == 2u;
    if (second_is_two) {
        gain = add_r3218(
            gain,
            multiply_r3218(
                multiply_r3218(float_at(game, object + 0x2Cu), float_at(game, object + 0x3E8u)), divisor_second));
    }
    if (second_is_two || has_first) {
        const float sine = func_08B49CC8(game, float_of(0x3C8EFA35u));
        const float divisor =
            multiply_r3218(multiply_r3218(sine, gain), float_at(game, object + 0x1Cu));
        put_float(game, frame.at(0x88u),
                  divide_r3218(multiply_r3218(float_at(game, frame.at(0x94u)), float_of(0x3C8EFA35u)), divisor));
    } else {
        put(game, frame.at(0x88u), 0u);
    }

    // Fourth rating: three passes over both sides, each starting from the sum of the previous pass.
    const auto spill_cursors = [&](u32 side) {
        put(game, frame.at(0x70u), object + 0x3A4u + 0x74u * side);
        put(game, frame.at(0x6Cu), object + 0x24u - 4u * side);
        put(game, frame.at(0x68u), frame.at(0x40u + 4u * side));
        put(game, frame.at(0x78u), frame.at(0x28u + 4u * side));
        put(game, frame.at(0x74u), frame.at(0x20u + 4u * side));
    };
    float carried = 0.0f;
    put(game, frame.at(0x7Cu), 3u);
    for (u32 pass = 0u; pass < 3u; ++pass) {
        const float inertia = float_at(game, object + 0x1Cu);
        float lateral = 0.0f;
        if (0.0f < inertia) {
            lateral = divide_r3218(multiply_r3218(float_at(game, frame.at(0x94u)), carried), inertia);
        }
        const float spread = multiply_r3218(float_at(game, frame.at(0x88u)), carried);
        const u32 initial_second = word(game, 0x08C8B3B4u);
        const u32 initial_first = word(game, 0x08C8B3B0u);
        put(game, frame.at(0x44u), initial_second);
        put(game, frame.at(0x40u), initial_first);

        for (u32 side = 0u; side < 2u; ++side) {
            const float shift = side == 0u ? float_at(game, frame.at(0x8Cu)) : scaled_second;
            spill_cursors(side);
            const float base = float_at(game, frame.at(0x28u + 4u * side));
            const float divisor = float_at(game, frame.at(0x20u + 4u * side));
            const float offset = multiply_r3218(lateral, float_at(game, object + 0x24u - 4u * side));
            const float center = add_r3218(
                divide_r3218(add_r3218(shift, base), divisor),
                float_at(game, object + 0x3A4u + 0x74u * side));
            if (word(game, frame.at(0x18u + 4u * side)) == 2u) {
                float low = subtract_r3218(center, offset);
                if (low < 0.0f) low = 0.0f;
                const float high = add_r3218(center, offset);
                const u32 mark = word(game, frame.at(0x08u + 4u * side));
                const float low_curve = func_08946C58(game, object, mark, low);
                const float high_curve = func_08946C58(game, object, mark, high);
                const u32 table = word(game, frame.at(0x10u + 4u * side)) + 0x224u;
                const float product = float_at(game, frame.at(0x30u + 4u * side));
                const float low_weight = func_089467AC(game, table, low_curve);
                const u32 curve = object + 0x448u + 12u * side;
                const float low_factor = func_089468C0(
                    game, curve, subtract_r3218(float_at(game, object + 0x136Cu + 4u * side), spread));
                const float high_weight = func_089467AC(game, table, high_curve);
                float high_term = multiply_r3218(product, high_weight);
                const float low_term = multiply_r3218(product, low_weight);
                const float high_factor = func_089468C0(
                    game, curve, add_r3218(spread, float_at(game, object + 0x136Cu + 4u * side)));
                high_term = multiply_r3218(high, multiply_r3218(high_term, high_factor));
                put_float(game, frame.at(0x40u + 4u * side),
                          add_r3218(multiply_r3218(low, multiply_r3218(low_term, low_factor)), high_term));
            } else {
                const float curve = func_08946C58(game, object, word(game, frame.at(0x08u + 4u * side)), center);
                const u32 table = word(game, frame.at(0x10u + 4u * side)) + 0x224u;
                const float product = float_at(game, frame.at(0x30u + 4u * side));
                const float weight = func_089467AC(game, table, curve);
                const float term = multiply_r3218(
                    multiply_r3218(product, weight), float_at(game, object + 0x137Cu + 4u * side));
                put_float(game, frame.at(0x40u + 4u * side),
                          multiply_r3218(divisor, multiply_r3218(center, term)));
            }
        }
        spill_cursors(2u);
        put(game, frame.at(0x7Cu), 2u - pass);
        carried = add_r3218(float_at(game, frame.at(0x40u)), float_at(game, frame.at(0x44u)));
    }
    const float rating_fourth =
        divide_r3218(subtract_r3218(divide_r3218(carried, float_at(game, object + 0x13CCu)), 0.5f), 3.5f);

    // Fifth rating: the step starts of both sides through their curves, the first one counting negative.
    const float start_near = float_at(game, frame.at(0x9Cu));
    const float start_far = float_at(game, frame.at(0x98u));
    const u32 out_fourth_ptr = word(game, frame.at(0xC4u));
    put_float(game, out_fourth_ptr, clamp_unit_r3218(rating_fourth));
    const float side_first =
        add_r3218(divide_r3218(start_near, divisor_first), float_at(game, object + 0x3A4u));
    const float side_second =
        add_r3218(divide_r3218(start_far, divisor_second), float_at(game, object + 0x418u));
    const float curve_first = func_08946C58(game, object, word(game, frame.at(0x64u)), side_first);
    const float curve_second = func_08946C58(game, object, word(game, frame.at(0x60u)), side_second);
    const float weight_first = func_089467AC(game, word(game, frame.at(0xA8u)), curve_first);
    float term_first = multiply_r3218(
        multiply_r3218(weight_first, float_at(game, frame.at(0x5Cu))), float_at(game, object + 0x137Cu));
    const float weight_second = func_089467AC(game, word(game, frame.at(0xA0u)), curve_second);
    term_first = negate_float_r3218(term_first);
    const float term_second = multiply_r3218(
        multiply_r3218(float_at(game, frame.at(0xA4u)), weight_second), float_at(game, object + 0x1380u));
    const float weighted_first = multiply_r3218(
        multiply_r3218(multiply_r3218(side_first, term_first), float_at(game, object + 0x24u)), divisor_first);
    const float weighted_second = multiply_r3218(
        multiply_r3218(multiply_r3218(side_second, term_second), float_at(game, object + 0x20u)), divisor_second);
    // The original's `add.s` keeps the second operand's NaN here, so put it first for the helper.
    const float rating_fifth = add_r3218(
        divide_r3218(add_r3218(weighted_second, weighted_first), float_at(game, object + 0x13CCu)), 0.5f);
    const u32 out_fifth_ptr = word(game, frame.at(0xC8u));
    put_float(game, out_fifth_ptr, clamp_unit_r3218(rating_fifth));
}

} // namespace gt::game
