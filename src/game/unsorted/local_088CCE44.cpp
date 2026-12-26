// Functions that share the helpers of this file.
#include "gt/functions/088C.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The FPU's add and subtract with the first NaN operand (made quiet) as the result, whatever order the host compiler picks.
static float add_ordered(float a, float b) {
    if (std::isnan(a)) return float_of(bits_of(a) | 0x00400000u);
    if (std::isnan(b)) return float_of(bits_of(b) | 0x00400000u);
    return a + b;
}
static float sub_ordered(float a, float b) {
    if (std::isnan(a)) return float_of(bits_of(a) | 0x00400000u);
    if (std::isnan(b)) return float_of(bits_of(b) | 0x00400000u);
    return a - b;
}

} // namespace

// Advances the float window of a control state one 40-byte entry up or down and queues the new entry through 0x088CC988.
// Arguments: state, object with a +0x18 method, id, mode, extra argument for the queue calls, stepper.
GT_FUNCTION(0x088CCE44u, func_088CCE44, Void, (Game &game, u32 state, u32 object, u32 id, u32 mode, u32 extra, u32 stepper)) {
    const u32 seventh = later_argument(game, 6u);
    const u32 eighth = later_argument(game, 7u);
    {
        Frame frame(game, 0x30u);
        const SavedAndReloaded callers(game, frame,
            {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
        const SavedFloats floats(game, frame, 0x20u, 2u);
        VisibleRegisters visible(game);
        visible.set(0u, state);
        visible.set(6u, extra);
        visible.set(5u, object);
        visible.set(4u, mode);
        visible.set(3u, id);

        u32 controller = word(game, state + 0x63Cu);
        if (controller == 0u) return;
        visible.set(2u, stepper);

        const float current = call_virtual(game, controller, 0x14u, {controller, object, id, mode, extra, stepper, seventh, eighth}).f0;
        const float half = psp_mul(current, 0.5f);
        float_before(game, 0.5f);

        controller = word(game, state + 0x63Cu);
        if (call_virtual(game, controller, 0x18u, {controller, mode}).v0 == 0u) {
            controller = word(game, state + 0x63Cu);
            const u32 retry = call_virtual(game, controller, 0x18u, {controller, 6u}).v0;
            visible.set(4u, 6u);
            mode = 6u;
            if (retry == 0u) return;
        }

        u32 changed = 0u;
        if (word(game, state + 0x30u) != mode) {
            put(game, state + 0x30u, mode);
            changed = 1u;
        }
        if (word(game, state + 0x2Cu) != id) {
            put(game, state + 0x2Cu, id);
            changed = 1u;
        }
        visible.set(1u, changed);
        const u32 next_stepper = call_virtual(game, stepper, 0x20u, {stepper, id}).v0;
        if (next_stepper == 0u) return;
        visible.set(2u, next_stepper);

        if (changed != 0u || u8_at(game, state + 0x634u) != 0u) {
            gt_libc_page_heap_heap_lock(game, state);
            func_088CCBCC(game, state, object, extra);
            put8(game, state + 0x634u, 0u);
            gt_libc_page_heap_heap_unlock(game, state);
        }

        const u32 found = call_virtual(game, object, 0x18u, {object, word(game, state + 0x2Cu)}).v0;
        if (found == 0u) return;
        const float window = call_virtual(game, found, 0x50u, {found}).f0;

        const float high = float_at(game, state + 0x5E8u);
        const float width = float_at(game, state + 0x608u);
        const float upper = add_ordered(high, width);
        const float lower = sub_ordered(high, width);
        float value = window;
        if (add_ordered(half, window) < upper) {
            value = add_ordered(value, current);
            float_before(game, width);
        } else {
            const float reach_low = add_ordered(half, lower);
            if (reach_low < value) value = sub_ordered(value, current);
            float_before(game, reach_low);
        }

        if (upper <= value) {
            gt_libc_page_heap_heap_lock(game, state);
            const float delta = float_at(game, state + 0x608u);
            const u32 index = word(game, state + 0x5D8u);
            const float sample = float_at(game, state + index * 40u + 0x3Cu);
            const float first = add_ordered(float_at(game, state + 0x5E0u), delta);
            const float second = add_ordered(delta, float_at(game, state + 0x5E4u));
            const float third = add_ordered(float_at(game, state + 0x5E8u), delta);
            const u32 next_count = word(game, state + 0x5DCu) + 1u;
            put_float(game, state + 0x5E0u, first);
            put_float(game, state + 0x5E4u, second);
            put_float(game, state + 0x5E8u, third);
            put(game, state + 0x5D8u, index + 1u);
            put(game, state + 0x5DCu, next_count);
            float_before(game, delta);
            low_word_before(game, next_count);
            func_088CBEB0(game, state);
            const u64 queued = func_088CC988(game, state, mode, 0u, word(game, state + 0x5D8u), word(game, state + 0x5F0u),
                word(game, state + 0x5F4u), extra, float_at(game, state + 0x5E0u), sample);
            const u32 next = state + word(game, state + 0x5DCu) * 40u;
            put(game, state + 0x5F0u, static_cast<u32>(queued));
            put(game, state + 0x5F4u, static_cast<u32>(queued >> 32));
            put(game, state + 0x5F8u, word(game, next + 0x50u));
            put(game, state + 0x5FCu, word(game, next + 0x54u));
            put8(game, state + 0x635u, 1u);
            gt_libc_page_heap_heap_unlock(game, state);
        } else if (value < lower) {
            gt_libc_page_heap_heap_lock(game, state);
            const float delta = float_at(game, state + 0x608u);
            const u32 index = word(game, state + 0x5DCu);
            const float sample = float_at(game, state + index * 40u + 0x3Cu);
            const float first = sub_ordered(float_at(game, state + 0x5E0u), delta);
            const float second = sub_ordered(float_at(game, state + 0x5E4u), delta);
            const float third = sub_ordered(float_at(game, state + 0x5E8u), delta);
            const u32 position = word(game, state + 0x5D8u) - 1u;
            put_float(game, state + 0x5E0u, first);
            put_float(game, state + 0x5E4u, second);
            put_float(game, state + 0x5E8u, third);
            put(game, state + 0x5D8u, position);
            put(game, state + 0x5DCu, index - 1u);
            float_before(game, delta);
            low_word_before(game, state + index * 40u);
            func_088CBEB0(game, state);
            const u32 entry = state + word(game, state + 0x5D8u) * 40u;
            const u32 low_previous = word(game, state + 0x5F8u);
            const u32 high_previous = word(game, state + 0x5FCu);
            const u32 entry_high = word(game, entry + 0x54u);
            put(game, state + 0x5F0u, word(game, entry + 0x50u));
            put(game, state + 0x5F4u, entry_high);
            const u64 queued = func_088CC988(game, state, mode, 0u, word(game, state + 0x5DCu), low_previous, high_previous, extra,
                float_at(game, state + 0x5E4u), sample);
            put(game, state + 0x5F8u, static_cast<u32>(queued));
            put(game, state + 0x5FCu, static_cast<u32>(queued >> 32));
            put8(game, state + 0x635u, 1u);
            gt_libc_page_heap_heap_unlock(game, state);
        }

        gt_libc_page_heap_heap_lock(game, state);
        func_088CB7F0(game, state, object, next_stepper, extra);
    }
    gt_libc_page_heap_heap_unlock(game, state);
}

} // namespace gt::game
