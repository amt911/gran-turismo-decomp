// Functions that share the helpers of this file.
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
    func_08A69B3C(game, text, source);
    func_08969160(game, holder);
    func_08A7BFD0(game, object, holder, text);
    const u32 handle = word(game, holder);
    gt_core_holder_destroy(game, holder);
    func_08A69D68(game, text);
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
GT_FUNCTION(0x08815364u, func_08815364, Void, (Game &game, u32 self, u32 argument, u32 hud)) {
    Frame frame(game, 0x230u);
    put(game, frame.at(0x1DCu), argument);
    const u32 holder = word(game, self + 0xACu);
    if (holder == 0u) return;
    if (u8_at(game, hud + 0x22B0u) == 0u || s8_at(game, hud + 0x0Fu) == 0 || s8_at(game, hud + 0x0Eu) != 0) {
        clear_enabled(game, holder);
        return;
    }

    clear_enabled(game, word(game, self + 0xB0u));
    clear_enabled(game, word(game, self + 0xB4u));
    clear_enabled(game, word(game, self + 0xB8u));
    clear_enabled(game, word(game, self + 0xBCu));

    const s32 count = s16_at(game, hud + 4u);
    put(game, frame.at(0x1D0u), static_cast<u32>(count));
    if (count <= 0) {
        put8(game, self + 0x0Eu, 0u);
        return;
    }

    // In the frame: the animation value (truncated) of the component the HUD's +0x12 names, and how many were animated.
    put(game, frame.at(0x1D8u), 0xFFFFFFFFu);
    put(game, frame.at(0x1D4u), 0u);
    for (s32 i = 0; i == 0 || i != s32_at(game, frame.at(0x1D0u)); i++) {
        const u32 index = static_cast<u32>(s16_at(game, hud + 0x558u + static_cast<u32>(i) * 2u));
        if (index >= 4u) continue;
        const u32 slot = self + index * 8u;
        const u32 component = word(game, self + 0xB0u + index * 4u);
        if ((word(game, slot + 0x2A8u) | word(game, slot + 0x2ACu)) == 0u) {
            const u32 found = func_0885EC28(game, word(game, self), index);
            if (found != 0u) {
                const u32 shown = build_handle(game, component, frame.at(0x04u), frame.at(0x20u), 0x08C98C2Cu);
                const u64 identifier = CarParameter_car_code(game, found);
                put(game, slot + 0x2ACu, static_cast<u32>(identifier >> 32));
                put(game, slot + 0x2A8u, static_cast<u32>(identifier));
                func_0893600C(game, frame.at(0x50u));
                func_08935B10(game, frame.at(0x50u), 0x08C98C2Cu, word(game, slot + 0x2A8u), word(game, slot + 0x2ACu));
                const u32 style = CarParameter_color(game, found);
                func_08932748(game, frame.at(0x50u), style);
                const u32 colour = func_08935F64(game, frame.at(0x50u));
                put(game, frame.at(0x40u), 0xFFFFFFFFu);
                put_float(game, frame.at(0x3Cu), 1.0f);
                put_float(game, frame.at(0x38u), 1.0f);
                put_float(game, frame.at(0x34u), 1.0f);
                put_float(game, frame.at(0x30u), 1.0f);
                func_089641DC(game, frame.at(0x30u), colour | 0xFF000000u);
                call_virtual(game, shown, 0x1BCu, {shown, frame.at(0x30u)});
                func_08932448(game);
            }
            const u32 placed = build_handle(game, component, frame.at(0x00u), frame.at(0x20u), 0x08C98C00u);
            func_0898A0CC(game, placed, hud + 0x588u + index * 128u);
        }

        // The animation value moves towards 16 * handled, and the component's own progress follows it.
        func_0896A35C(game, component, 0u, frame.at(0x24u), 0u, 0u);
        const float current = float_at(game, frame.at(0x24u));
        const float own = func_0896862C(game, component);
        const float distance = static_cast<float>(s32_at(game, frame.at(0x1D4u)) << 4) - current;
        float step = 1.0f;
        if (distance < 0.0f) {
            put_float(game, frame.at(0x24u), current - 2.0f);
            func_0896A9C4(game, component, 0u, frame.at(0x24u), 0u, 0u);
        } else if (0.0f < distance) {
            if (0.0f < own) {
                step = own - 0.25f;
            } else {
                put_float(game, frame.at(0x24u), current + 2.0f);
                func_0896A9C4(game, component, 0u, frame.at(0x24u), 0u, 0u);
                step = 0.0f;
            }
        } else if (own < 1.0f) {
            step = own + 0.25f;
        }
        func_089685BC(game, component, step);
        if (index == static_cast<u32>(s8_at(game, hud + 0x12u))) {
            func_0896A35C(game, component, 0u, frame.at(0x24u), 0u, 0u);
            put(game, frame.at(0x1D8u), truncated_word(float_at(game, frame.at(0x24u))));
        }
        set_enabled(game, component);
        put(game, frame.at(0x1D4u), word(game, frame.at(0x1D4u)) + 1u);
    }

    if (word(game, frame.at(0x1D4u)) == 0u) {
        put8(game, self + 0x0Eu, 0u);
        return;
    }

    if (s8_at(game, self + 0x0Eu) == 1) {
        // Mode 1: the time since the stamp at +0x18 picks how the position at +0x2C8 moves; it wraps at 16 * handled.
        const u32 inner = word(game, word(game, self + 0xC0u) + 0x90u);
        const GuestResult now = call_address(game, 0x08C7AFF8u, {u8_at(game, self + 0x0Eu), 0u});
        const u32 low = now.v0 - word(game, self + 0x18u);
        const u32 borrow = now.v0 < low ? 1u : 0u;
        const u32 high = now.v1 - word(game, self + 0x1Cu) - borrow;
        const u32 elapsed_raw = static_cast<u32>(func_08B702B4(game, low, high, 0x3E8u, 0u));
        const float elapsed = static_cast<float>(elapsed_raw) / 1000.0f;
        s32 scale = 0;  // 16 * handled, read from the frame where each branch of the original does
        u32 position = 0u;
        if (elapsed < 0.1f) {
            scale = s32_at(game, frame.at(0x1D4u)) << 4;
            clear_enabled(game, word(game, self + 0xC0u));
            func_08967538(game, word(game, self + 0xC0u), 1.0f);
            set_enabled(game, word(game, self + 0xCCu));
            func_08A0F114(game, inner);
            position = u16_at(game, self + 0x2C8u);
        } else if (elapsed < 2.0f) {
            scale = s32_at(game, frame.at(0x1D4u)) << 4;
            put_float(game, self + 0x2D0u, 0.05f);
            put(game, self + 0x2CCu, 0u);
            put16(game, self + 0x2C8u, 0u);
        } else if (elapsed < 5.0f) {
            const u32 panel = word(game, self + 0xC0u);
            if (2.3f <= elapsed) {
                clear_enabled(game, word(game, self + 0xC4u));
                set_enabled(game, word(game, self + 0xC8u));
            }
            set_enabled(game, panel);
            if (float_at(game, self + 0x2CCu) < elapsed) {
                func_08ABC4C4(game, 0x08C98C30u, 0x7FFFFFFFu, 0.0f, 1.0f, float_at(game, self + 0x2D4u));
                const float advance = float_at(game, self + 0x2D0u);
                const u32 next = u16_at(game, self + 0x2C8u) + 0x10u;
                put_float(game, self + 0x2CCu, elapsed + advance);
                put16(game, self + 0x2C8u, next);
                put_float(game, self + 0x2D0u, advance + 0.0078125f);
                scale = s32_at(game, frame.at(0x1D4u)) << 4;
                position = next;
            } else {
                scale = s32_at(game, frame.at(0x1D4u)) << 4;
                position = u16_at(game, self + 0x2C8u);
            }
        } else {
            scale = s32_at(game, frame.at(0x1D4u)) << 4;
            put16(game, self + 0x2C8u, static_cast<u32>(remainder(s16_at(game, self + 0x2C8u), scale)));
            call_virtual(game, inner, 0x1B0u, {inner});
            position = u16_at(game, self + 0x2C8u);
            put16(game, self + 0x2CAu, 4u);
            put8(game, self + 0x0Eu, 2u);
        }
        const s32 wrapped_position = remainder(static_cast<s16>(position), scale);
        put_float(game, frame.at(0x24u), static_cast<float>(wrapped_position));
        func_0896A9C4(game, word(game, self + 0xC0u), 0u, frame.at(0x24u), 0u, 0u);
        set_enabled(game, word(game, self + 0xACu));
        return;
    }

    // Modes 0 and 2: the position advances (level < 0) or the animation value is set to the recorded level.
    if (s8_at(game, self + 0x0Eu) != 0) {
        const u32 handle = build_handle(game, word(game, self + 0xC8u), frame.at(0x1Cu), frame.at(0x20u), 0x08C98C38u);
        if (handle != 0u) {
            const u32 panel = word(game, handle + 0x90u);
            call_virtual(game, panel, 0x1B8u, {panel});
            func_08967538(game, handle, 1.0f);
        }
    }
    if (s32_at(game, frame.at(0x1D8u)) < 0) {
        if (s8_at(game, self + 0x0Eu) != 0) {
            func_08ABC4C4(game, 0x08C98778u, 0x7FFFFFFFu, 0.0f, 1.0f, float_at(game, self + 0x2D4u));
            walk_action(game, word(game, word(game, self + 0xC8u) + 0x90u));
            walk_action(game, word(game, word(game, self + 0xCCu) + 0x90u));
        }
        if (s16_at(game, self + 0x2C8u) < 0x1E0) {
            const u32 next = static_cast<u32>(s16_at(game, self + 0x2C8u)) + u16_at(game, self + 0x2CAu);
            const s32 wrapped = static_cast<s16>(next);
            put16(game, self + 0x2C8u, static_cast<u32>(wrapped));
            put_float(game, frame.at(0x24u), static_cast<float>(wrapped));
            func_0896A9C4(game, word(game, self + 0xC0u), 0u, frame.at(0x24u), 0u, 0u);
            const u32 panel = word(game, self + 0xC0u);
            const float value = func_08967530(game, panel);
            func_08967538(game, panel, value - 0.07f);
            put16(game, self + 0x2CAu, u16_at(game, self + 0x2CAu) + 1u);
        } else {
            clear_enabled(game, word(game, self + 0xC0u));
            if (word(game, self + 0xC8u) != 0u) clear_enabled(game, word(game, self + 0xC8u));
            if (word(game, self + 0xCCu) != 0u) clear_enabled(game, word(game, self + 0xCCu));
        }
    } else {
        if (s8_at(game, self + 0x0Eu) != 0) {
            const u32 compare = func_08893684(game, word(game, self + 4u), 0u);
            if (compare == static_cast<u32>(s8_at(game, hud + 0x12u))) {
                func_08ABC4C4(game, 0x08C98C40u, 0x7FFFFFFFu, 0.0f, 1.0f, float_at(game, self + 0x2D4u));
            }
            const u32 handle = build_handle(game, word(game, self + 0xC8u), frame.at(0x18u), frame.at(0x20u), 0x08C98BF4u);
            if (handle != 0u) set_enabled(game, handle);
            const u32 chosen = static_cast<u32>(s8_at(game, hud + 0x12u));
            const u32 shown = build_handle(game, word(game, self + 0xB0u + chosen * 4u), frame.at(0x14u), frame.at(0x20u),
                                           0x08C98C00u);
            const u32 panel = word(game, shown + 0x90u);
            call_virtual(game, panel, 0x1B0u, {panel});
            if (word(game, self + 0x2D8u) != 0u) {
                func_08A98C1C(game, frame.at(0x20u), 2u);
                const u32 first_slot = word(game, word(game, frame.at(0x20u)) + 0x14u);
                adhoc_new_integer_object(game, frame.at(0x10u), 0u);
                if (first_slot != frame.at(0x10u)) gt_core_holder_reset(game, first_slot, word(game, frame.at(0x10u)));
                gt_core_holder_destroy(game, frame.at(0x10u));
                const u32 second_slot = word(game, word(game, frame.at(0x20u)) + 0x14u) + 4u;
                adhoc_new_integer_object(game, frame.at(0x0Cu), static_cast<u32>(s8_at(game, hud + 0x12u)));
                if (second_slot != frame.at(0x0Cu)) gt_core_holder_reset(game, second_slot, word(game, frame.at(0x0Cu)));
                gt_core_holder_destroy(game, frame.at(0x0Cu));
                func_0899C97C(game, frame.at(0x08u), word(game, frame.at(0x1DCu)), word(game, self + 0x17Cu), self + 0x2D8u, frame.at(0x20u));
                func_089A9324(game, word(game, frame.at(0x1DCu)), frame.at(0x08u));
                gt_core_holder_destroy(game, frame.at(0x08u));
                gt_core_holder_destroy(game, frame.at(0x20u));
            }
        }
        put_float(game, frame.at(0x24u), static_cast<float>(s32_at(game, frame.at(0x1D8u))));
        func_0896A9C4(game, word(game, self + 0xC0u), 0u, frame.at(0x24u), 0u, 0u);
    }

    put8(game, self + 0x0Eu, 0u);
    if (s16_at(game, self + 0x2C8u) >= 0x1E0) {
        if (word(game, self + 0xC4u) != 0u) clear_enabled(game, word(game, self + 0xC4u));
        if (word(game, self + 0xC8u) != 0u) clear_enabled(game, word(game, self + 0xC8u));
        if (word(game, self + 0xCCu) != 0u) clear_enabled(game, word(game, self + 0xCCu));
    }
    set_enabled(game, word(game, self + 0xACu));
}

} // namespace gt::game
