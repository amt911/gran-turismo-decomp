// Functions that share the helpers of this file.
#include "gt/globals/08C98.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/clock.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Bit 14 of the word at +0xE0 of an object, cleared or set.
void clear_enabled(Game &game, u32 object) {
    put(game, object + 0xE0u, word(game, object + 0xE0u) & ~0x4000u);
}
void set_enabled(Game &game, u32 object) {
    put(game, object + 0xE0u, word(game, object + 0xE0u) | 0x4000u);
}
// Makes a string from `source` at `text`, looks it up under `object` through the holder at `holder` and returns the handle found.
u32 build_handle(Game &game, u32 object, u32 text, u32 holder, u32 source) {
    Symbol_from_text(game, text, source);
    func_08969160(game, holder);
    lookup_named_value_by_key(game, object, holder, text);
    const u32 handle = word(game, holder);
    gt_core_holder_destroy(game, holder);
    Symbol_release(game, text);
    return handle;
}
// Calls virtual function +0x1B0 on every node of the list linked at +0x54.
void walk_action(Game &game, u32 node) {
    while (node != 0u) {
        call_virtual(game, node, 0x1B0u, {node});
        node = word(game, node + 0x54u);
    }
}

} // namespace

// Per-frame update of a HUD panel group: `self` is the group, `argument` the frame's argument, `hud` the HUD description.
// Fills and animates the listed components, then runs the group's scroll mode (+0xE); bit 14 of the +0xAC holder shows it.
GT_FUNCTION(0x08815364u, update_panel_group, Void, (Game &game, Ptr<Object_08815364> self, u32 argument, Ptr<Object_08815364_2> hud)) {
    GT_FRAME(0x230u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(float, local_24, 0x24u);
    GT_LOCAL(Object_0892C9F0, local_50, 0x50u);
    GT_LOCAL(u32, local_1D0, 0x1D0u);
    GT_LOCAL(u32, local_1D4, 0x1D4u);
    put(game, frame.at(0x1DCu), argument);
    const Ptr<Object_08808D54> holder = self->holder;
    if (holder == 0u) return;
    if (hud->f22B0 == 0u || hud->fF == 0 || hud->fE != 0) {
        clear_enabled(game, holder);
        return;
    }

    clear_enabled(game, self->fB0[0u]);
    clear_enabled(game, self->fB0[1u]);
    clear_enabled(game, self->fB8);
    clear_enabled(game, self->fBC);

    const s32 count = hud->count;
    local_1D0 = static_cast<u32>(count);
    if (count <= 0) {
        self->fE = 0u;
        return;
    }

    // In the frame: the animation value (truncated) of the component the HUD's +0x12 names, and how many were animated.
    put(game, frame.at(0x1D8u), 0xFFFFFFFFu);
    local_1D4 = 0u;
    for (s32 i = 0; i == 0 || i != s32_at(game, address_of(local_1D0)); i++) {
        const u32 index = static_cast<u32>(hud->indices[i]);
        if (index >= 4u) continue;
        const Ptr<Object_08808D54> component = self->fB0[index];
        if ((self->f2A8[index].f0 | self->f2A8[index].f4) == 0u) {
            const u32 found = get_entry_car_parameter(game, self->car_parameters, index);
            if (found != 0u) {
                const u32 shown = build_handle(game, component, frame.at(0x04u), address_of(local_20), text_08C98C2C);
                const u64 identifier = CarParameter_car_code(game, found);
                self->f2A8[index].f4 = static_cast<u32>(identifier >> 32);
                self->f2A8[index].f0 = static_cast<u32>(identifier);
                func_0893600C(game, &local_50);
                dispatch_by_lookup_key(game, address_of(local_50), text_08C98C2C, self->f2A8[index].f0, self->f2A8[index].f4);
                const u32 style = CarParameter_color(game, found);
                set_color_index(game, &local_50, style);
                const u32 colour = get_selected_color_rgb(game, pointer_cast<Object_08935F44>(&local_50));
                put(game, frame.at(0x40u), 0xFFFFFFFFu);
                put_float(game, frame.at(0x3Cu), 1.0f);
                put_float(game, frame.at(0x38u), 1.0f);
                put_float(game, frame.at(0x34u), 1.0f);
                put_float(game, frame.at(0x30u), 1.0f);
                func_089641DC(game, frame.at(0x30u), colour | 0xFF000000u);
                call_virtual(game, shown, 0x1BCu, {shown, frame.at(0x30u)});
                func_08932448(game);
            }
            const Ptr<Object_08969B48> placed = build_handle(game, component, frame.at(0x00u), address_of(local_20), text_08C98C00);
            set_text_from_chars(game, placed, hud + 0x588u + index * 128u);
        }

        // The animation value moves towards 16 * handled, and the component's own progress follows it.
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(component), 0u, &local_24, 0u, 0u);
        const float current = local_24;
        const float own = mWidget_get_scale_y(game, component);
        const float distance = static_cast<float>(s32_at(game, address_of(local_1D4)) << 4) - current;
        float step = 1.0f;
        if (distance < 0.0f) {
            local_24 = current - 2.0f;
            set_bounds_2(game, component, 0u, &local_24, 0u, 0u);
        } else if (0.0f < distance) {
            if (0.0f < own) {
                step = own - 0.25f;
            } else {
                local_24 = current + 2.0f;
                set_bounds_2(game, component, 0u, &local_24, 0u, 0u);
                step = 0.0f;
            }
        } else if (own < 1.0f) {
            step = own + 0.25f;
        }
        mWidget_set_scale_y(game, component, step);
        if (index == static_cast<u32>(hud->f12)) {
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(component), 0u, &local_24, 0u, 0u);
            put(game, frame.at(0x1D8u), truncated_word(local_24));
        }
        set_enabled(game, component);
        local_1D4 = local_1D4 + 1u;
    }

    if (local_1D4 == 0u) {
        self->fE = 0u;
        return;
    }

    if (self->fE == 1) {
        // Mode 1: the time since the stamp at +0x18 picks how the position at +0x2C8 moves; it wraps at 16 * handled.
        const Ptr<Object_089D83F4> inner = pointer_cast<Object_089D83F4>(self->fC0->children.first_child);
        const u64 passed = platform::rtc_get_accumulative_time(game) - pair(self->start_time_low, self->start_time_high);
        const u32 elapsed_raw = static_cast<u32>(divide_unsigned_int64(game, static_cast<u32>(passed), static_cast<u32>(passed >> 32), 0x3E8u, 0u));
        const float elapsed = static_cast<float>(elapsed_raw) / 1000.0f;
        s32 scale = 0;  // 16 * handled, read from the frame where each branch of the original does
        u32 position = 0u;
        if (elapsed < 0.1f) {
            scale = s32_at(game, address_of(local_1D4)) << 4;
            clear_enabled(game, self->fC0);
            mWidget_set_opacity(game, self->fC0, 1.0f);
            set_enabled(game, self->fCC);
            mActor_reset(game, inner);
            position = self->position;
        } else if (elapsed < 2.0f) {
            scale = s32_at(game, address_of(local_1D4)) << 4;
            self->f2D0 = 0.05f;
            self->f2CC = 0.0f;
            self->position = 0u;
        } else if (elapsed < 5.0f) {
            const Ptr<Object_08808D54> panel = self->fC0;
            if (2.3f <= elapsed) {
                clear_enabled(game, self->fC4);
                set_enabled(game, self->fC8);
            }
            set_enabled(game, panel);
            if (self->f2CC < elapsed) {
                play_sound_by_key(game, text_08C98C30, 0x7FFFFFFFu, 0.0f, 1.0f, self->f2D4);
                const float advance = self->f2D0;
                const u32 next = self->position + 0x10u;
                self->f2CC = elapsed + advance;
                self->position = next;
                self->f2D0 = advance + 0.0078125f;
                scale = s32_at(game, address_of(local_1D4)) << 4;
                position = next;
            } else {
                scale = s32_at(game, address_of(local_1D4)) << 4;
                position = self->position;
            }
        } else {
            scale = s32_at(game, address_of(local_1D4)) << 4;
            self->position = static_cast<u32>(remainder(s16(self->position), scale));
            call_virtual(game, inner, 0x1B0u, {inner});
            position = self->position;
            self->f2CA = 4u;
            self->fE = 2u;
        }
        const s32 wrapped_position = remainder(static_cast<s16>(position), scale);
        local_24 = static_cast<float>(wrapped_position);
        set_bounds_2(game, self->fC0, 0u, &local_24, 0u, 0u);
        set_enabled(game, self->holder);
        return;
    }

    // Modes 0 and 2: the position advances (level < 0) or the animation value is set to the recorded level.
    if (self->fE != 0) {
        const Ptr<Object_08808D54> handle = build_handle(game, self->fC8, frame.at(0x1Cu), address_of(local_20), text_08C98C38);
        if (handle != 0u) {
            const Ptr<Object_089D83F4> panel = pointer_cast<Object_089D83F4>(handle->children.first_child);
            call_virtual(game, panel, 0x1B8u, {panel});
            mWidget_set_opacity(game, handle, 1.0f);
        }
    }
    if (s32_at(game, frame.at(0x1D8u)) < 0) {
        if (self->fE != 0) {
            play_sound_by_key(game, text_08C98778, 0x7FFFFFFFu, 0.0f, 1.0f, self->f2D4);
            walk_action(game, self->fC8->children.first_child);
            walk_action(game, self->fCC->children.first_child);
        }
        if (s16(self->position) < 0x1E0) {
            const u32 next = static_cast<u32>(s16(self->position)) + self->f2CA;
            const s32 wrapped = static_cast<s16>(next);
            self->position = static_cast<u32>(wrapped);
            local_24 = static_cast<float>(wrapped);
            set_bounds_2(game, self->fC0, 0u, &local_24, 0u, 0u);
            const Ptr<Object_08808D54> panel = self->fC0;
            const float value = mWidget_get_opacity(game, panel);
            mWidget_set_opacity(game, panel, value - 0.07f);
            self->f2CA += 1u;
        } else {
            clear_enabled(game, self->fC0);
            if (self->fC8 != 0u) clear_enabled(game, self->fC8);
            if (self->fCC != 0u) clear_enabled(game, self->fCC);
        }
    } else {
        if (self->fE != 0) {
            const u32 compare = func_08893684(game, self->f4, 0u);
            if (compare == static_cast<u32>(hud->f12)) {
                play_sound_by_key(game, text_08C98C40, 0x7FFFFFFFu, 0.0f, 1.0f, self->f2D4);
            }
            const Ptr<Object_08808D54> handle = build_handle(game, self->fC8, frame.at(0x18u), address_of(local_20), text_08C98BF4);
            if (handle != 0u) set_enabled(game, handle);
            const u32 chosen = static_cast<u32>(hud->f12);
            const Ptr<Object_08815364_shown_v2> shown = build_handle(game, self->fB0[chosen], frame.at(0x14u), address_of(local_20), text_08C98C00);
            const u32 panel = shown->f90;
            call_virtual(game, panel, 0x1B0u, {panel});
            if (self->script_event_handle != 0u) {
                ArrayObject_make(game, &local_20, 2u);
                const u32 first_slot = word(game, local_20 + 0x14u);
                adhoc_new_integer_object(game, address_of(local_10), 0u);
                if (first_slot != address_of(local_10)) gt_core_holder_reset(game, first_slot, local_10);
                gt_core_holder_destroy(game, &local_10);
                const u32 second_slot = word(game, local_20 + 0x14u) + 4u;
                adhoc_new_integer_object(game, address_of(local_C), static_cast<u32>(hud->f12));
                if (second_slot != address_of(local_C)) gt_core_holder_reset(game, second_slot, local_C);
                gt_core_holder_destroy(game, &local_C);
                add_new_script_event_2(game, address_of(local_8), word(game, frame.at(0x1DCu)), self->script_event_id, address_of(self->script_event_handle), address_of(local_20));
                func_089A9324(game, word(game, frame.at(0x1DCu)), &local_8);
                gt_core_holder_destroy(game, &local_8);
                gt_core_holder_destroy(game, &local_20);
            }
        }
        local_24 = static_cast<float>(s32_at(game, frame.at(0x1D8u)));
        set_bounds_2(game, self->fC0, 0u, &local_24, 0u, 0u);
    }

    self->fE = 0u;
    if (s16(self->position) >= 0x1E0) {
        if (self->fC4 != 0u) clear_enabled(game, self->fC4);
        if (self->fC8 != 0u) clear_enabled(game, self->fC8);
        if (self->fCC != 0u) clear_enabled(game, self->fCC);
    }
    set_enabled(game, self->holder);
}

} // namespace gt::game
