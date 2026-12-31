// Functions from 08814000 on, in address order.
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/clock.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Computes the view's scale and offset terms from a record and stores them in the global transform.
GT_FUNCTION(0x088171E4u, set_minimap_transform, Void, (Game &game, u32 source)) {
    GT_FRAME(0x130u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    build_file_record_with_empty_ranges(game, frame.at(0xC0u), source, frame.at(0x48u), 0x38u, 1u);
    u32 from = frame.at(0xC0u);
    u32 to = frame.at(8u);
    do {
        const u32 w0 = word(game, from);
        const u32 w1 = word(game, from + 4u);
        const u32 w2 = word(game, from + 8u);
        const u32 w3 = word(game, from + 0xCu);
        put(game, to, w0);
        from += 0x10u;
        to += 0x10u;
        put(game, to - 0xCu, w1);
        put(game, to - 8u, w2);
        put(game, to - 4u, w3);
    } while (from != frame.at(0xF0u));
    const u32 last2 = word(game, from + 8u);
    const u32 last0 = word(game, from);
    const u32 last1 = word(game, from + 4u);
    put(game, to + 8u, last2);
    put(game, to, last0);
    put(game, to + 4u, last1);
    const u32 answer = word(game, frame.at(8u));
    if (answer != 0u) return;
    func_088FBAD4(game);
    const float width = static_cast<float>(word(game, frame.at(0x58u)));
    const float height = static_cast<float>(word(game, frame.at(0x5Cu)));
    const float angle = hot::psp_mul(float_at(game, frame.at(0x6Cu)), std::bit_cast<float>(0x3C8EFA35u));
    const float a = float_at(game, frame.at(0x60u));
    const float b = float_at(game, frame.at(0x64u));
    const float scale = float_at(game, frame.at(0x68u));
    compute_sine_and_cosine(game, &local_0, &local_4, angle);
    const float sine = local_0;
    const float cosine = local_4;
    const float half_height = hot::psp_mul(height, 0.5f);
    const float sc = hot::psp_mul(scale, cosine);
    const float ss = hot::psp_mul(scale, sine);
    const float half_width = hot::psp_mul(width, 0.5f);
    const float bc = hot::psp_mul(b, sc);
    const float as = hot::psp_mul(a, ss);
    const float bs = hot::psp_mul(b, ss);
    const float ac = hot::psp_mul(a, sc);
    const float sum = as + bc;
    const float difference = ac - bs;
    constexpr u32 kTransform = &g_minimap_transform;
    put_float(game, kTransform + 0xCu, -ss);
    put(game, kTransform + 0x20u, 0u);
    put_float(game, kTransform + 0x1Cu, half_height - sum);
    put_float(game, kTransform + 0x18u, half_width - difference);
    put_float(game, kTransform, sc);
    put_float(game, kTransform + 4u, ss);
    put_float(game, kTransform + 0x10u, sc);
    put(game, kTransform + 8u, 0u);
    put(game, kTransform + 0x14u, 0u);
}

GT_FUNCTION(0x0881739Cu, func_0881739C, Void, (Game &)) {
}

GT_FUNCTION(0x088173A4u, func_088173A4, Void, (Game &)) {
}

// --- 0x088175B8 (a0 = a host object): builds the table of 17 subsystem handles at 0x08CE2A38 once, registers each with the host and
// runs the host's per-subsystem set-up calls ---------------------------------------------------------------------------------------------
GT_FUNCTION(0x088175B8u, register_subsystems, Word, (Game &game, Ptr<Object_088175B8> host)) {
    constexpr u32 kGuard = &g_subsystem_registration_guard;
    constexpr u32 kTable = &g_subsystem_registration_table;
    constexpr u32 kBuilders[] = {0x0884D394u, 0x088586B4u, 0x08854634u, 0x0884C458u, 0x088292D0u, 0x0882462Cu,
                                 0x088350A0u, 0x08846E0Cu, 0x08845754u, 0x088445F0u, 0x088433C0u, 0x08841738u,
                                 0x08835934u, 0x088373F4u, 0x08838D64u, 0x0881A768u, 0x08817918u};
    constexpr u32 kSetups[] = {
        0x0882222Cu, 0x08822920u, 0x08823BBCu, 0x088541F0u, 0x08828D74u, 0x08834670u, 0x08834A8Cu, 0x0885B4CCu, 0x0885B5F8u, 0x0885B724u,
        0x0885B850u, 0x0885B3A0u, 0x088592D0u, 0x088593FCu, 0x088591A4u, 0x0885A7E8u, 0x0885A914u, 0x0885AA40u, 0x0885AB6Cu, 0x0885AC98u,
        0x0885ADC4u, 0x0885B01Cu, 0x0885B274u, 0x0885B148u, 0x0885A590u, 0x0885A464u, 0x0885A338u, 0x08859D5Cu, 0x08859E88u, 0x0885A20Cu,
        0x08859FB4u, 0x0885A0E0u, 0x08859C30u, 0x088598ACu, 0x088599D8u, 0x08859B04u, 0x08859780u, 0x08859654u, 0x08859528u, 0x08859078u,
        0x08858F4Cu, 0x08858E20u};
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_0883A4D8, local_8, 8u);
    if (s8_at(game, kGuard) == 0) {
        if (static_cast<u32>(cxa_guard_acquire(game, kGuard)) != 0u) {
            Ptr<u32> slot = kTable;
            for (const u32 builder : kBuilders) {
                *slot = call_address(game, builder, {}).v0;
                ++slot;
            }
            cxa_guard_release(game, kGuard);
        }
    }
    if (word(game, kTable) != 0u) {
        Ptr<u32> cursor = kTable;  // s1
        u32 previous;         // s2
        do {
            const Ptr<Object_08808D54> object = host->owner;
            previous = cursor;
            if (object == 0u) gt_core_null_object_check(game);
            define_object_by_name(game, object, *cursor);
            ++cursor;
        } while (word(game, previous + 4u) != 0u);
    }
    Ptr<Object_08808D54> object = host->owner;
    if (object == 0u) gt_core_null_object_check(game);
    define_spec_db_class(game, &local_8);
    define_holder_by_name(game, object, pointer_cast<Object_08A7CE50_1>(&local_8));
    gt_core_holder_destroy(game, pointer_cast<u32>(&local_8));
    for (const u32 setup : kSetups) call_address(game, setup, {host});

    object = host->owner;
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, address_of(local_4), 4u);
    call_named_method_with_argument(game, object, text_08C98C80, &local_4);
    gt_core_holder_destroy(game, &local_4);
    object = host->owner;
    if (object == 0u) gt_core_null_object_check(game);
    adhoc_new_integer_object(game, address_of(local_0), 2u);
    call_named_method_with_argument(game, object, text_08C98C8C, &local_0);
    gt_core_holder_destroy(game, &local_0);
    register_five_methods(game, host);
    register_module_class(game, host);
    return register_two_methods(game, host);
}

GT_FUNCTION(0x08817918u, mCalendar_the_class, Word, (Game &game)) {
    return g_mcalendar_class;
}

GT_FUNCTION(0x08817960u, store_queried_value, Word, (Game &game, Ptr<u32> value)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    {
        const Ptr<u32> self = value;
        *self = (result = func_08817924(game));
    }
    return result;
}

GT_FUNCTION(0x08817988u, func_08817988, Void, (Game &game, Ptr<Object_08817988> self)) {
    const Ptr<Object_08817988_next_a0> destination = address_of(self->next);
    destination->fC = 0u;
    destination->f4 = 0u;
    destination->f8 = 0u;
}

// 0x08817A0C (self = object): v0 = the word at +0 plus one, stored back at +0.
GT_FUNCTION(0x08817A0Cu, Calendar_incDate, Word, (Game &game, Ptr<Object_08817A0C> self)) {
    const u32 counter = self->date_counter + 1u;
    self->date_counter = counter;
    return counter;
}

GT_FUNCTION(0x08817A1Cu, mCalendar_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mcalendar_class = result;
    return result;
}

GT_FUNCTION(0x08817A40u, mCalendar_forget_class, Word, (Game &game)) {
    g_mcalendar_class = 0u;
    return ((data_calendar_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08817A4Cu, mCalendar_holder_class, Word, (Game &game)) {
    return mCalendar_the_class(game);
}

GT_FUNCTION(0x08817A54u, func_08817A54, Word, (Game &game, Ptr<Object_08817A54> self)) {
    return self->f14;
}

GT_FUNCTION(0x08817A5Cu, func_08817A5C, Word, (Game &game)) {
    return g_named_entry_kind_0b;
}

GT_FUNCTION(0x08817B08u, func_08817B08, Word, (Game &)) {
    return 14808u;
}

GT_FUNCTION(0x08817DC8u, func_08817DC8, Word, (Game &game, Ptr<Object_08817DC8> self)) {
    return self->f14;
}

GT_FUNCTION(0x08817DD0u, get_record_at_index, Word, (Game &game, Ptr<Object_08817DD0> owner, u32 index)) {
    const Ptr<Object_08817DD0_base> base = address_of(owner->base);
    if (static_cast<s32>(index) < 0) return 0u;
    if (!(static_cast<s32>(index) < static_cast<s32>(base->count))) {
        return 0u;
    }
    u32 slot = base->base_slot + index;
    if (slot >= 0x64u) slot -= 0x64u;
    return base + slot * 148u + 0x10u;
}

GT_FUNCTION(0x08817E24u, func_08817E24, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08817E2Cu, func_08817E2C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08817E34u, func_08817E34, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08817E3Cu, func_08817E3C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

// mCarCollection_serialize_to_new_holder with other constants:
GT_FUNCTION(0x08817E44u, mCalendar_make_unrolled_record_array, Word, (Game &game, Ptr<mCalendar> self, Ptr<Object_08817DC8> x)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08817B10> value = func_08817DC8(game, x);
    const u32 size = func_08817B08(game);
    (void)make_holder_from_source(game, address_of(local_0), 0u, size, 16u);
    (void)unroll_record_ring(game, value, word(game, local_0 + 20u));
    (void)Holder_copy_3(game, self, &local_0);
    (void)gt_core_holder_destroy(game, &local_0);
    return self;
}

GT_FUNCTION(0x08817F20u, mCalendar_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08817F20_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mCalendar_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08817FCCu, mCalendar_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mCalendar_take_or_empty(game, out, source);
}

// Brings the display of the race up to date with the record of this frame: which pieces are seen, their numbers and their places.
GT_FUNCTION(0x088162F4u, update_race_hud, Void, (Game &game, Ptr<Object_0880DBCC> self, u32 argument)) {
    GT_FRAME(0x30u);
    if (u8_at(game, self + 8u) == 0u) return;
    if (word(game, self + 4u) == 0u) return;

    const auto piece = [&](u32 offset) { return word(game, self + offset); };
    const auto show = [&](u32 offset, bool seen) {
        const u32 flags = piece(offset) + 0xE0u;
        put(game, flags, (word(game, flags) & ~0x4000u) | (seen ? 0x4000u : 0u));
    };
    const auto colour = [&](u32 offset) { return word(game, self + 0x23Cu) + offset; };
    const auto set_colour = [&](u32 offset, u32 value) {
        const u32 shape = piece(offset);
        call_virtual(game, shape, 0x1BCu, {shape, value});
    };
    enum class Side { X, Y, Width };
    const auto place = [&](u32 offset, Side side, float value) {
        const u32 number = frame.at(0u);
        put_float(game, number, value);
        set_bounds_2(game, piece(offset), side == Side::X ? number : 0u, side == Side::Y ? number : 0u, side == Side::Width ? number : 0u, 0u);
    };

    const u64 now = platform::rtc_get_accumulative_time(game);
    put(game, self + 0x10u, static_cast<u32>(divide_unsigned_int64(game, static_cast<u32>(now), static_cast<u32>(now >> 32), 16666u, 0u)));
    const u32 record = get_screen_widget_record(game, piece(4u), 0u);
    const u32 hud = get_voice_table_record(game, piece(4u));
    const auto flag = [&](u32 offset) { return s8_at(game, record + offset) != 0; };
    const auto number = [&](u32 offset) { return word(game, record + offset); };
    const auto real = [&](u32 offset) { return float_at(game, record + offset); };
    const auto short_number = [&](u32 offset) { return static_cast<float>(s16_at(game, record + offset)); };

    if (func_08892C1C(game) != 0u) {
        set_four_float_values(game, piece(0x160u), 0.0f, 0.0f, 480.0f, 272.0f);
        put8(game, self + 9u, 1u);
    } else if (u8_at(game, self + 9u) != 0u) {
        put8(game, self + 9u, 0u);
    }

    // Which pieces are seen.
    const u32 state = u16_at(game, record);
    const bool racing = (state & 2u) != 0u && flag(0x143u) && !flag(0x147u);
    const bool named = (state & 0x4000u) != 0u;
    const u32 covered = func_08892C1C(game);
    const bool uncovered = ((covered ^ 1u) & 1u) != 0u;
    const bool shown = racing && covered == 0u;
    show(0x12Cu, shown);
    show(0x158u, flag(0x144u) && !flag(0x147u) && covered == 0u);
    show(0x164u, !flag(0x147u) && covered == 0u && named);
    show(0x10Cu, !flag(0x147u) && covered == 0u && named);
    const bool special = flag(0x146u);
    for (const u32 offset : {0x128u, 0x54u, 0x58u}) show(offset, !special && shown);
    if (flag(0x124u)) {
        show(0x168u, shown);
        for (const u32 offset : {0x54u, 0x58u, 0x140u}) show(offset, false);
    } else {
        const bool marked = s8_at(game, hud + 0xFu) != 0;
        show(0x168u, false);
        show(0x140u, shown && !marked);
    }
    if (flag(0x146u)) {
        show(0x134u, false);
        show(0x138u, false);
        show(0x13Cu, uncovered);
        show(0x144u, false);
        show(0x148u, uncovered);
    } else {
        const bool second = s8_at(game, hud + 0x26C8u) > 0;
        show(0x134u, !second && uncovered);
        show(0x138u, second && uncovered);
        show(0x13Cu, false);
        show(0x144u, uncovered);
        show(0x148u, false);
    }
    if (flag(0x146u)) {
        const bool mode = flag(0x108u);
        show(0x154u, !mode && shown);
        show(0x150u, mode && shown);
        show(0x14Cu, false);
        show(0x88u, mode && shown);
        if (mode) place(0x88u, Side::Y, mWidget_get_visible(game, piece(0x178u)) != 0u ? 171.0f : 200.0f);
    } else if (s8_at(game, hud + 0x10u) != 0) {
        show(0x154u, false);
        show(0x150u, shown);
        show(0x14Cu, false);
        show(0x88u, false);
    } else if (flag(0x124u)) {
        show(0x154u, false);
        show(0x150u, false);
        show(0x88u, false);
        show(0x14Cu, s8_at(game, record + 0x124u) == 2 && shown);
    } else {
        const bool limited = shown && s16_at(game, hud + 0xAu) > 0;
        show(0x154u, false);
        show(0x150u, limited);
        show(0x14Cu, limited);
        show(0x88u, false);
    }
    place(0x178u, Side::Y, mWidget_get_visible(game, piece(0xC0u)) != 0u ? 150.0f : 200.0f);

    // The clock, the gauges and the pedals.
    draw_current_clock_time(game, pointer_cast<Object_08812CEC>(self));
    layout_five_window_cells(game, pointer_cast<Object_0880E6EC>(self), real(0x18u), real(0x1Cu), real(0x20u));
    set_colour(0x34u, colour(flag(0x13Cu) ? 0x40u : 0xA0u));
    if (flag(0x13Du)) {
        set_colour(0x2Cu, colour(0xC0u));
        const u32 actor = word(game, piece(0x2Cu) + 0x90u);
        call_virtual(game, actor, 0x1B0u, {actor});
    } else {
        set_colour(0x2Cu, colour(0xA0u));
        mActor_reset(game, word(game, piece(0x2Cu) + 0x90u));
    }
    if (piece(0x30u) != 0u) {
        const u32 bit = func_08893684(game, piece(4u), 0u) & 31u;
        show(0x30u, ((s32_at(game, hud + 0x14u) >> bit) & 1) == 0);
    }
    draw_three_digit_number(game, pointer_cast<Object_08812720>(self), whole_number(real(0x10u) + 0.5f));
    layout_ratio_window_cells(game, pointer_cast<Object_0880E6EC>(self), real(8u), short_number(0xCu), short_number(0xEu));
    update_gauge_shape(game, pointer_cast<Object_0880E400>(self), real(0x30u));
    const auto small = [&](u32 offset) { return static_cast<u32>(static_cast<s32>(s8_at(game, record + offset))); };
    draw_keyboard_key(game, pointer_cast<Object_08812A8C>(self), small(0x138u), small(0x137u), small(0x135u), small(0x13Bu));
    show(0x44u, short_number(0xCu) <= real(8u));
    show(0x4Cu, flag(0x141u) && !(real(0x10u) <= 2.0f) && racing);
    set_effect_frame(game, pointer_cast<Object_088102A8>(self), number(0x10Cu));

    // The laps.
    const auto lap_time = [&](u32 offset, u32 time, u32 positive, u32 negative, u32 mode) {
        draw_lap_time(game, pointer_cast<Object_08811684>(self), piece(offset), time, positive, negative, mode);
    };
    if (flag(0x146u)) {
        update_race_display(game, self, record, hud);
    } else {
        lap_time(0x50u, number(0x114u), colour(0u), colour(0x40u), 2u);
        if (s8_at(game, hud + 0x26C8u) > 0) lap_time(0x5Cu, number(0x11Cu), colour(0x60u), colour(0x60u), 0u);
        const u32 lap = number(0x110u);
        if (static_cast<u32>(static_cast<s32>(s8_at(game, self + 0xCu))) != lap) {
            const s32 limit = s16_at(game, hud + 0xAu);
            if (s8_at(game, hud + 0x10u) != 0) {
                update_count_and_limit_digits(game, self, piece(0x8Cu), lap, static_cast<u32>(limit), 1u);
                lap_time(0x5Cu, number(0x11Cu), colour(0x60u), colour(0x60u), 0u);
                // The last four laps move one place.
                const auto move = [&](u32 to, u32 time, u32 shape, u32 row) {
                    put(game, self + to, time);
                    draw_time_and_count(game, pointer_cast<Object_088107A4>(self), piece(shape), time, number(0x11Cu), number(0x110u), row);
                };
                move(0x2A4u, piece(0x2A0u), 0x6Cu, 3u);
                move(0x2A0u, piece(0x29Cu), 0x68u, 2u);
                move(0x29Cu, piece(0x298u), 0x64u, 1u);
                move(0x298u, number(0x118u), 0x60u, 0u);
            } else {
                const s32 seen = limit > 0 ? std::min(signed_of(lap), limit) : signed_of(lap);
                update_count_and_limit_digits(game, self, piece(0x8Cu), static_cast<u32>(seen), static_cast<u32>(limit), 1u);
                lap_time(0x5Cu, number(0x11Cu), colour(0x60u), colour(0x60u), 0u);
                const u32 last = number(0x118u);
                lap_time(0x60u, last, colour(last == number(0x11Cu) ? 0x60u : 0u), colour(0x40u), 0u);
            }
            put8(game, self + 0xCu, number(0x110u));
        }
    }

    // The three numbers of a trial: times (1), only names (2) or plain numbers.
    if (flag(0x124u)) {
        const auto dimmed = [&](u32 shape) { return mWidget_get_insensitive(game, shape) != 0u; };
        const bool dim[3] = {dimmed(piece(0x70u)), dimmed(piece(0x74u)), dimmed(piece(0x78u))};
        const s32 kind = s8_at(game, record + 0x124u);
        for (u32 row = 0u; row < 3u && kind != 2; ++row) {
            const u32 tint = colour(dim[row] ? 0xE0u : 0u), offset = 0x70u + row * 4u, value = number(0x128u + row * 4u);
            if (kind == 1) {
                lap_time(offset, value, tint, colour(0u), 0u);
            } else {
                draw_number_digits(game, self, piece(offset), value, tint);
            }
        }
        for (const u32 offset : {0x70u, 0x74u, 0x78u}) show(offset, kind != 2);
        for (const u32 offset : {0x7Cu, 0x80u, 0x84u}) {
            show(offset, kind == 2);
            if (kind != 2) continue;
            const u32 text = piece(offset);
            mTextFace_set_text_color(game, text, colour(dimmed(text) ? 0xE0u : 0u));
        }
        for (u32 row = 0u; row < 3u; ++row) show(0x16Cu + row * 4u, number(0x128u + row * 4u) != 0u);
    }
    update_elapsed_time_display(game, pointer_cast<Object_08811E30>(self), number(0x120u));
    place_list_markers(game, pointer_cast<Object_0880E1E0>(self), hud);
    draw_matched_entry_number(game, pointer_cast<Object_08813044>(self), hud);
    update_panel_group(game, pointer_cast<Object_08815364>(self), argument, hud);

    // Another kind of screen: its pieces go to other places.
    const s32 layout = s8_at(game, record + 2u);
    if (s8_at(game, self + 0xBu) != layout) {
        const u32 wide = (static_cast<u32>(layout - 2) & 0xFFu) < 2u ? 0u : 1u;
        const auto measure = [&](u32 row, u32 column) { return static_cast<float>(s16_at(game, 0x08CDC5DCu + row * 4u + column * 2u)); };
        put8(game, self + 0xBu, static_cast<u32>(layout));
        place(0x104u, Side::X, measure(0u, wide));
        place(0x108u, Side::X, measure(1u, wide));
        place(0x10Cu, Side::X, measure(2u, wide));
        place(0x10Cu, Side::Y, measure(3u, wide));
        place(0x114u, Side::X, measure(4u, wide));
        place(0x118u, Side::X, measure(4u, wide));
        set_colour(0x110u, colour(wide != 0u ? 0xA0u : 0x20u));
        const bool open = (word(game, piece(0xA4u) + 0xE0u) & 0x4000u) != 0u;
        show(0x11Cu, open && wide != 0u);
        place(0x124u, Side::Width, measure(5u, open ? 0u : wide));
        place(0x120u, Side::X, measure(6u, wide));
        place(0x120u, Side::Width, measure(7u, wide));
    }
    put8(game, self + 0xAu, u16_at(game, record));
}

// The method of the object that holds the display.
GT_FUNCTION(0x088171DCu, update_held_race_hud, Void, (Game &game, u32 holder, u32 argument)) {
    update_race_hud(game, word(game, holder + 0xE8u), argument);
}

} // namespace gt::game
