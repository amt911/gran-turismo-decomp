// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x08815DBCu, update_race_display, Void, (Game &game, Ptr<Object_0880DBCC> s, Ptr<Object_0880F6B0_1> p)) {
    constexpr u32 kNameThrottleZero = text_08C98778;
    constexpr u32 kNameThrottleSet = text_08C98C48;
    constexpr u32 kLookupName = text_08C98878;
    GT_FRAME(0x30u);

    // The mode.
    s32 mode = static_cast<s32>(p->display_mode);
    if (static_cast<s32>(s->mode) != mode) {
        if (mode == 1) {
            enter_race_display_mode_one(game, s, p);
            mode = static_cast<s32>(p->display_mode);
            if (static_cast<s32>(s->mode) != mode && mode >= 2) {
                enter_race_display_high_mode(game, s, p);
                mode = static_cast<s32>(p->display_mode);
            }
        } else if (mode >= 2) {
            enter_race_display_high_mode(game, s, p);
            mode = static_cast<s32>(p->display_mode);
        }
    }
    s->mode = static_cast<u32>(mode);

    // The throttle.
    for (u32 offset = 0xD0u; offset <= 0xD8u; offset += 4u) {
        update_number_digits(game, s, word(game, s + offset), p->digit_count);
    }
    const s32 throttle = static_cast<s32>(p->digit_count);
    const s32 difference = static_cast<s32>(s->previous_throttle - static_cast<u32>(throttle));
    const s32 negated = static_cast<s32>(0u - static_cast<u32>(difference));
    const s32 moved = difference > negated ? difference : negated;
    if (moved > 0 && throttle == 0) s->f278 = 0u;
    const s32 countdown = static_cast<s32>(s->f278);
    if (countdown > 0) {
        s->f278 = static_cast<u32>(countdown - 1);
    } else if (moved > 0) {
        const s32 product = static_cast<s32>(static_cast<u32>(moved) * p->multiplier);
        const s32 steps = trunc_w_s(static_cast<float>(product) / 10.0f);
        const s32 rearmed = 0xB - steps;
        s->f278 = static_cast<u32>(rearmed);
        if (rearmed < 2) s->f278 = 2u;
        for (u32 index = 0u; index < 3u; ++index) {
            const u32 sound = s->slots[index].f0;
            call_virtual(game, sound, 0x1A8u, {sound, 1u});
            mActor_restart(game, s->slots[index].f0);
        }
        s->previous_throttle = p->digit_count;
        if (static_cast<s32>(p->display_mode) > 0) {
            const u32 name = p->digit_count == 0u ? kNameThrottleZero : kNameThrottleSet;
            play_sound_by_key(game, name, 0x7FFFFFFFu, 0.0f, 1.0f, float(s->scale));
        }
    }

    // The step counter.
    const s32 target = trunc_w_s(float(p->fB0) * 10.0f);
    const s32 current = static_cast<s32>(s->f274);
    const s32 next = static_cast<s32>(static_cast<u32>(current) + 1u);
    if (!(target < next)) {
        if (target <= 0) {
            s->f274 = static_cast<u32>(target);
        } else {
            for (s32 index = 0; index != target; ++index) hide_indexed_widget_group(game, s, static_cast<u32>(index));
            s->f274 = static_cast<u32>(target);
        }
    } else if (target < current && target < 10) {
        s32 index = 9;
        do {
            show_indexed_widget_pair(game, s, static_cast<u32>(index % 10));
            --index;
        } while (index >= target);
        s->f274 = static_cast<u32>(target);
    }

    // The voices and layers.
    const s32 flag_a = static_cast<s32>(p->flag_a);
    const s32 flag_b = static_cast<s32>(p->flag_b);
    const bool clipped = flag_a > 0 && !(flag_a < flag_b);
    const s32 mode_flag = s8(p->mode_flag);
    const u32 level = p->level;
    const Ptr<Object_08815DBC_layer_b> layer_b = pointer_cast<Object_08815DBC_layer_b>(s->color);
    if (mode_flag != 0 && static_cast<s32>(level) <= 0) {
        draw_number_digits(game, s, s->alternate_digit_shape, 0xFFFFFFFFu, pointer_cast<Object_08811684_3>(layer_b));
    } else if (clipped) {
        draw_number_digits(game, s, s->alternate_digit_shape, static_cast<u32>(flag_a), s->color + 0x60u);
    } else {
        draw_number_digits(game, s, s->alternate_digit_shape, static_cast<u32>(flag_a), s->color);
    }
    const u32 second = p->flag_b;
    if (static_cast<s32>(second) > 0) {
        draw_number_digits(game, s, s->digit_shape, second, s->color + 0x60u);
    } else {
        draw_number_digits(game, s, s->digit_shape, second, s->color);
    }

    const u32 flag_byte = p->mode_flag;
    if (flag_byte != 0u) {
        const s32 stored_level = s->level;
        const s32 stored_flag = s->fD;
        const s32 new_level = static_cast<s32>(p->level);
        if (stored_level == new_level && stored_flag == static_cast<s8>(flag_byte)) {
            s->fD = static_cast<u8>(flag_byte);
            return;
        }
        update_count_and_limit_digits(game, s, s->new_level_shape, static_cast<u32>(new_level), 0u, 1u);
        const u32 previous = s->previous;
        s->saved_previous = previous;
        draw_number_and_count(game, s, s->previous_shape, previous, p->flag_b, p->level, 2u);
        const u32 older = s->older;
        s->previous = older;
        draw_number_and_count(game, s, s->older_shape, older, p->flag_b, p->level, 1u);
        const u32 newest = p->newest;
        s->older = newest;
        draw_number_and_count(game, s, s->newest_shape, newest, p->flag_b, p->level, 0u);
        const u32 dictionary = s->dictionary;
        s->counter += p->newest;
        GT_LOCAL(Object_08A69B3C, name_ref, 0u);
        GT_LOCAL(u32, result_ref, 4u);
        Symbol_from_text(game, &name_ref, kLookupName);
        func_08969160(game, &result_ref);
        lookup_named_value_by_key(game, dictionary, address_of(result_ref), address_of(name_ref));
        Ptr<mImageShape> found = result_ref;
        gt_core_holder_destroy(game, &result_ref);
        Symbol_release(game, &name_ref.symbol);
        if (found != 0u) {
            if (static_cast<s32>(p->level) > 0)
                draw_number_digits(game, s, found, s->counter, s->color);
            else
                draw_number_digits(game, s, found, 0xFFFFFFFFu, s->color);
        }
    } else {
        update_count_and_limit_digits(game, s, s->count_limit_shape, p->count, p->limit, 0u);
        const s32 stored_level = s->level;
        const s32 new_level = static_cast<s32>(p->level);
        if (stored_level == new_level) {
            const u32 current_flag = p->mode_flag;
            const s32 stored_flag = s->fD;
            if (stored_flag == static_cast<s8>(current_flag)) {
                s->fD = static_cast<u8>(current_flag);
                return;
            }
        }
        draw_number_and_count(game, s, s->previous_shape, 0u, 0u, 0u, 2u);
        draw_number_and_count(game, s, s->older_shape, 0u, 0u, 0u, 1u);
        draw_number_and_count(game, s, s->newest_shape, 0u, 0u, 0u, 0u);
    }
    s->level = static_cast<u8>(p->level);
    s->fD = static_cast<u8>(p->mode_flag);
}

} // namespace gt::game
