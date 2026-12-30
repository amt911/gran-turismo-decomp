// Functions that share the helpers of this file.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct Registration {
    u32 name;
    u32 label;
    u32 source;
    u32 offset;
};

constexpr Registration kRegistrations[] = {
    {data_08CF5724, text_08CA78EC, method_08C8D680, 0x68u},
    {data_08CF5714, text_08CA78F8, method_08C8D678, 0x60u},
    {data_08CF5704, text_08CA7904, method_08C8D670, 0x58u},
    {data_08CF56F4, text_08CA7918, method_08C8D668, 0x50u},
    {data_08CF56E4, text_08CA7924, method_08C8D660, 0x48u},
    {data_08CF56D4, text_08CA7930, method_08C8D658, 0x40u},
    {data_08CF56C4, text_08CA7940, method_08C8D650, 0x38u},
    {data_08CF56B4, text_08CA7950, method_08C8D648, 0x30u},
    {data_08CF56A4, text_08CA795C, method_08C8D640, 0x28u},
    {data_08CF5694, text_08CA7968, method_08C8D638, 0x20u},
    {data_08CF5684, text_08CA7978, method_08C8D630, 0x18u},
    {data_08CF5674, text_08CA7980, method_08C8D628, 0x10u},
    {data_08CF5664, text_08CA7994, method_08C8D620, 0x08u},
    {data_08CF5654, text_08CA79A4, method_08C8D618, 0x00u},
};

u32 insert_bits(u32 target, u32 value, unsigned pos, unsigned size) {
    const u32 mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((value << pos) & mask);
}

struct DoubleWord {
    u32 low;
    u32 high;
};

DoubleWord double_operation(Game &game, u32 function, DoubleWord left, DoubleWord right) {
    const GuestResult result = call_address(game, function, {left.low, left.high, right.low, right.high});
    return DoubleWord{result.v0, result.v1};
}

} // namespace

// 0x089E519C (a0 = mode, a1 = 0xFFFF for the wildcard): mode 1 with 0xFFFF sets two objects up (0x08B28DCC twice, then
// 0x08A92114 and 0x0897D534 with their tables) and registers the fourteen descriptors; mode 1 with any other a1 returns
// 0xFFFF. Mode 0 with 0xFFFF shuts the two objects down (0x08B28DC4 on the second, then a tail call on the first); any
// other mode returns 0xFFFF (mode out of range: the same, as the branch's delay slot sets v0 either way).
GT_FUNCTION(0x089E519Cu, mIconBox_enlist_class, Word, (Game &game, u32 mode, u32 argument_value)) {
    GT_FRAME(0x80u);
    if (mode == 1u) {
        if (argument_value != 0xFFFFu) return 0xFFFFu;
        LightMutex_create(game, &g_m_icon_box_items_mutex);
        LightMutex_create(game, &g_m_icon_box_grid_mutex);
        ClassRecord_enlist(game, &g_icon_box_class_record, text_08CA78E0, 0x1F0u, 0x089E4D24u, 0x089E94F8u, 0x089E4D48u);
        u32 result = func_0897D534(game, &g_icon_box_class_info, text_08CA78E0, 0x089E67DCu, 0x089E6798u);
        for (const Registration &registration : kRegistrations) {
            put(game, frame.at(registration.offset), word(game, registration.source));
            put(game, frame.at(registration.offset + 4u), word(game, registration.source + 4u));
            result = init_and_push_m_2(game, registration.name, registration.label, frame.at(registration.offset));
        }
        return result;
    }
    if (mode != 0u) return 0xFFFFu;
    if (argument_value != 0xFFFFu) return 0xFFFFu;
    LightMutex_delete_mutex(game, &g_m_icon_box_grid_mutex);
    frame.close();
    return LightMutex_delete_mutex(game, &g_m_icon_box_items_mutex);
}

// The cosine of the double `low`/`high`, corrected by the second double: the three-range polynomial described at the top.
GT_FUNCTION(0x08B6C158u, compute_cosine_kernel_2, DoubleWord, (Game &game, u32 low, u32 high, u32 tail_low, u32 tail_high)) {
    const DoubleWord value{low, high};
    const DoubleWord tail{tail_low, tail_high};
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const u32 magnitude = insert_bits(value.high, 0u, 31u, 1u);  // the high word without its sign
    const bool tiny = !(0x3E3FFFFFu < magnitude);
    // A tiny value for which 0x08B71DC8 answers zero returns the constant pair at 0x08CB6818 unchanged.
    if (tiny && convert_double_to_int(game, value.low, value.high) == 0u) {
        const DoubleWord one = (DoubleWord{g_cosine_one_low, g_cosine_one_high});
        return pair(one.low, one.high);
    }
    // The polynomial in value*value.
    const DoubleWord square = double_operation(game, 0x08B71394u, value, value);
    DoubleWord series = double_operation(game, 0x08B71394u, square, (DoubleWord{g_cosine_square_factor_low, g_cosine_square_factor_high}));
    series = double_operation(game, 0x08B71328u, series, (DoubleWord{g_cosine_series_add1_low, g_cosine_series_add1_high}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B712B0u, series, (DoubleWord{g_cosine_series_sub1_low, g_cosine_series_sub1_high}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B71328u, series, (DoubleWord{g_cosine_series_add2_low, g_cosine_series_add2_high}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B712B0u, series, (DoubleWord{g_cosine_series_sub2_low, g_cosine_series_sub2_high}));
    series = double_operation(game, 0x08B71394u, square, series);
    series = double_operation(game, 0x08B71328u, series, (DoubleWord{g_cosine_series_add3_low, g_cosine_series_add3_high}));
    series = double_operation(game, 0x08B71394u, square, series);
    DoubleWord result;
    if (magnitude <= 0x3FD33332u) {
        // The small-magnitude branch.
        const DoubleWord half_square = double_operation(game, 0x08B71394u, square, (DoubleWord{g_cosine_halfsq_factor_low, g_cosine_halfsq_factor_high}));
        const DoubleWord higher_terms = double_operation(game, 0x08B71394u, square, series);
        const DoubleWord cross = double_operation(game, 0x08B71394u, value, tail);
        const DoubleWord correction = double_operation(game, 0x08B712B0u, higher_terms, cross);
        const DoubleWord below_one = double_operation(game, 0x08B712B0u, half_square, correction);
        result = double_operation(game, 0x08B712B0u, (DoubleWord{g_cosine_one_low, g_cosine_one_high}), below_one);
    } else {
        // The other two ranges share their tail; only the part taken from half the square and what is left of one differ.
        DoubleWord remainder_of_one;
        DoubleWord shift;
        if (magnitude <= 0x3FE90000u) {
            // The shift is the value's high word with the exponent lowered by 2; it goes through the frame.
            local_8 = 0u;
            local_C = magnitude + 0xFFE00000u;
            shift = DoubleWord{local_8, local_C};
            remainder_of_one = double_operation(game, 0x08B712B0u, (DoubleWord{g_cosine_one_low, g_cosine_one_high}), shift);
        } else {
            shift = (DoubleWord{g_cosine_shift_low, g_cosine_shift_high});
            remainder_of_one = (DoubleWord{g_cosine_remainder_one_low, g_cosine_remainder_one_high});
        }
        const DoubleWord half_square = double_operation(game, 0x08B71394u, square, (DoubleWord{g_cosine_halfsq_factor_low, g_cosine_halfsq_factor_high}));
        const DoubleWord shifted_half = double_operation(game, 0x08B712B0u, half_square, shift);
        const DoubleWord higher_terms = double_operation(game, 0x08B71394u, square, series);
        const DoubleWord cross = double_operation(game, 0x08B71394u, value, tail);
        const DoubleWord correction = double_operation(game, 0x08B712B0u, higher_terms, cross);
        const DoubleWord below = double_operation(game, 0x08B712B0u, shifted_half, correction);
        result = double_operation(game, 0x08B712B0u, remainder_of_one, below);
    }
    return pair(result.low, result.high);
}

} // namespace gt::game
