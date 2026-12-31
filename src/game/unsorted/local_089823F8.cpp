// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void own_set(Runtime &rt, u32 self, u32 offset, float value) {
    put_float(rt, self + offset, value);
}

void next_state(Runtime &rt, u32 self) {
    put8(rt, self + 0x206u, static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(rt, self + 0x206u))) + 1));
}

void release_handle(Game &game, u32 handle, u32 scratch) {
    constexpr u32 kEmptyHandle = &g_empty_string_sentinel;
    const u32 object = handle - 0xCu;
    if (object == kEmptyHandle) return;
    if (static_cast<s32>(exchange_and_add(game, handle - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, object);
}

bool count_timer(Game &game, u32 self, u32 context) {
    float timer = float_at(game, self + 0x23Cu);
    timer -= func_089A8E8C(game, context);
    own_set(game, self, 0x23Cu, timer);
    return timer < 0.0f;
}

void rest_timers(Runtime &rt, u32 self, float leg, float target) {
    own_set(rt, self, 0x214u, leg);
    own_set(rt, self, 0x21Cu + 8u, leg);
    own_set(rt, self, 0x21Cu + 4u, 0.0f);
    put(rt, self + 0x21Cu, 0u);
    own_set(rt, self, 0x228u + 8u, target);
    own_set(rt, self, 0x228u + 4u, 0.0f);
    put(rt, self + 0x228u, 0u);
}

} // namespace

GT_FUNCTION(0x089823F8u, update_scrolling_text, Word, (Game &game, Ptr<mToolTipFace> self, Ptr<Object_08809BB0_1> context, float hold, float reset, float step)) {
    constexpr u32 kFrameClock = &g_game_global;
    GT_FRAME(0x40u);
    const s32 state = static_cast<s8>(u8_at(game, self + 0x206u));
    switch (static_cast<u32>(state) < 0x15u ? state : -1) {
    case 0: {
        {
            apply_text_draw_settings(game, self + 0xF0u);
            const float speed = float_at(game, word(game, kFrameClock) + 0x20u) * 14.0f;
            own_set(game, self, 0x234u, speed);
            if (speed <= 0.0f) own_set(game, self, 0x234u, 8.0f);
            get_text_locked(game, frame.at(4u), self);
            const float now = measure_text_height(game, word(game, kFrameClock), word(game, frame.at(4u)));
            own_set(game, self, 0x208u, now);
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, self + 0x20Cu, self + 0x210u);
        }
        const float width = float_at(game, self + 0x20Cu);
        const float value = float_at(game, self + 0x208u);
        const u32 mode = word(game, self + 0x1ECu);
        if (value <= width * 0.9f) {
            put8(game, self + 0x204u, 1u);
            const float leg = (width - value) * 0.5f;
            own_set(game, self, 0x214u, leg);
            own_set(game, self, 0x218u, mode == 5u ? 0.0f : float_at(game, self + 0x210u));
            rest_timers(game, self, float_at(game, self + 0x214u), float_at(game, self + 0x218u));
        } else {
            put8(game, self + 0x204u, 0u);
            own_set(game, self, 0x214u, width * 0.05f);
            own_set(game, self, 0x218u, mode == 5u ? 0.0f : float_at(game, self + 0x210u));
            rest_timers(game, self, float_at(game, self + 0x214u), float_at(game, self + 0x218u));
        }
        own_set(game, self, 0x23Cu, hold);
        next_state(game, self);
        release_handle(game, word(game, frame.at(4u)), frame.at(1u));
        if (count_timer(game, self, context)) {
            put8(game, self + 0x205u, 1u);
            next_state(game, self);
        }
        break;
    }
    case 1:
        if (count_timer(game, self, context)) {
            put8(game, self + 0x205u, 1u);
            next_state(game, self);
        }
        break;
    case 2: {
        float target = float_at(game, self + 0x218u);
        if (0.0f < target) {
            target -= step * func_089A8E8C(game, context);
            own_set(game, self, 0x218u, target);
        }
        if (target <= 0.0f) {
            own_set(game, self, 0x218u, 0.0f);
            if (u8_at(game, self + 0x204u) != 0u && word(game, self + 0x1ECu) != 4u) {
                put8(game, self + 0x206u, 0x64u);
            } else {
                own_set(game, self, 0x23Cu, 1.0f);
                next_state(game, self);
            }
        }
        break;
    }
    case 3:
        if (count_timer(game, self, context)) {
            const u32 mode = word(game, self + 0x1ECu);
            put8(game, self + 0x206u, mode == 2u ? 4u : mode == 0x64u ? 0x64u : 0xAu);
        }
        break;
    case 4: {
        const float before = float_at(game, self + 0x214u);
        float speed = self->scroll_rate * self->duration;
        speed *= func_089A8E8C(game, context);
        const float limit = -(float_at(game, self + 0x208u) - float_at(game, self + 0x20Cu));
        const float moved = before - speed;
        own_set(game, self, 0x214u, moved);
        if (moved < limit) {
            next_state(game, self);
            const float width = float_at(game, self + 0x20Cu);
            own_set(game, self, 0x23Cu, width * 0.75f / self->scroll_rate / self->duration);
        }
        break;
    }
    case 5:
        if (count_timer(game, self, context)) next_state(game, self);
        break;
    case 6: {
        float value = float_at(game, self + 0x218u);
        float target = float_at(game, self + 0x210u);
        if (value < target) {
            value += func_089A8E8C(game, context) * step;
            own_set(game, self, 0x218u, value);
            target = float_at(game, self + 0x210u);
        }
        if (target <= value) {
            own_set(game, self, 0x218u, target);
            const float leg = float_at(game, self + 0x20Cu) * 0.05f;
            own_set(game, self, 0x214u, leg);
            own_set(game, self, 0x21Cu + 8u, leg);
            own_set(game, self, 0x21Cu + 4u, 0.0f);
            self->first_pair.f0 = 0u;
            own_set(game, self, 0x228u + 8u, float_at(game, self + 0x218u));
            own_set(game, self, 0x228u + 4u, 0.0f);
            self->second_pair.f0 = 0u;
            own_set(game, self, 0x23Cu, reset);
            put8(game, self + 0x206u, 1u);
        }
        break;
    }
    case 10:
    case 11: {
        const float before = float_at(game, self + 0x214u);
        float speed = self->scroll_rate * self->duration;
        speed *= func_089A8E8C(game, context);
        float limit = float_at(game, self + 0x208u);
        if (state == 10) limit -= float_at(game, self + 0x20Cu);
        limit = -(limit + 20.0f);
        const float moved = before - speed;
        own_set(game, self, 0x214u, moved);
        if (moved < limit) {
            next_state(game, self);
            if (state == 10) {
                func_08982268(game, self, context);
            } else {
                own_set(game, self, 0x23Cu, reset);
            }
        }
        break;
    }
    case 12:
        if (count_timer(game, self, context)) {
            if (u8_at(game, self + 0x204u) != 0u) {
                const float eased = (float_at(game, self + 0x20Cu) - float_at(game, self + 0x208u)) * 0.5f;
                own_set(game, self, 0x218u, float_at(game, self + 0x210u));
                own_set(game, self, 0x21Cu, 0.0f);
                own_set(game, self, 0x228u, 0.0f);
                own_set(game, self, 0x214u, eased);
                own_set(game, self, 0x21Cu + 8u, eased);
                own_set(game, self, 0x21Cu + 4u, 0.0f);
                own_set(game, self, 0x228u + 4u, 0.0f);
                own_set(game, self, 0x228u + 8u, float_at(game, self + 0x218u));
            } else {
                const float eased = float_at(game, self + 0x20Cu) * 0.05f;
                own_set(game, self, 0x218u, float_at(game, self + 0x210u));
                own_set(game, self, 0x214u, eased);
                own_set(game, self, 0x21Cu + 8u, eased);
                own_set(game, self, 0x21Cu + 4u, 0.0f);
                own_set(game, self, 0x21Cu, 0.0f);
                own_set(game, self, 0x228u + 4u, 0.0f);
                own_set(game, self, 0x228u + 8u, float_at(game, self + 0x218u));
                own_set(game, self, 0x228u, 0.0f);
                own_set(game, self, 0x23Cu, reset);
            }
            if (u8_at(game, self + 0x1FCu) != 0u) {
                put8(game, self + 0x206u, 0x64u);
            } else {
                const u32 mode = word(game, self + 0x1ECu);
                put8(game, self + 0x206u, mode == 3u || mode == 5u ? 0x14u : 1u);
            }
            func_08982330(game, self, context);
        }
        break;
    case 20: {
        {
            apply_text_draw_settings(game, self + 0xF0u);
            const float speed = float_at(game, word(game, kFrameClock) + 0x20u) * 14.0f;
            own_set(game, self, 0x234u, speed);
            if (speed <= 0.0f) own_set(game, self, 0x234u, 8.0f);
            get_text_locked(game, frame.at(4u), self);
            const float now = measure_text_height(game, word(game, kFrameClock), word(game, frame.at(4u)));
            own_set(game, self, 0x208u, now);
            get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, self + 0x20Cu, self + 0x210u);
        }
        const float leg = float_at(game, self + 0x20Cu) + 20.0f;
        own_set(game, self, 0x218u, 0.0f);
        own_set(game, self, 0x214u, leg);
        own_set(game, self, 0x21Cu + 8u, leg);
        own_set(game, self, 0x21Cu + 4u, 0.0f);
        own_set(game, self, 0x228u + 4u, 0.0f);
        own_set(game, self, 0x228u + 8u, float_at(game, self + 0x218u));
        put8(game, self + 0x204u, 0u);
        put8(game, self + 0x206u, 0xAu);
        own_set(game, self, 0x21Cu, 0.0f);
        own_set(game, self, 0x23Cu, 0.0f);
        put8(game, self + 0x205u, 1u);
        own_set(game, self, 0x228u, 0.0f);
        release_handle(game, word(game, frame.at(4u)), frame.at(0u));
        break;
    }
    default:
        break;
    }
    blend_value_toward_target(game, address_of(self->first_pair), float_at(game, self + 0x214u), 0.1f);
    return blend_value_toward_target(game, address_of(self->second_pair), float_at(game, self + 0x218u), 0.3f);
}

} // namespace gt::game
