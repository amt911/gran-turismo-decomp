// Functions that share the helpers of this file.
#include "gt/types/088C.hpp"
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
GT_FUNCTION(0x088CCE44u, scroll_entry_window, Void, (Game &game, Ptr<Object_088CB668> state, Ptr<Object_088CB668_1> object, u32 id, u32 mode, Ptr<Object_088C4D5C> extra, u32 stepper)) {
    const u32 seventh = later_argument(game, 6u);
    const u32 eighth = later_argument(game, 7u);
    {
        GT_FRAME(0x30u);
        const SavedAndReloaded callers(game, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
        const SavedFloats floats(game, frame, 0x20u, 2u);
        VisibleRegisters visible(game);
        visible.set(0u, state);
        visible.set(6u, extra);
        visible.set(5u, object);
        visible.set(4u, mode);
        visible.set(3u, id);

        Ptr<Object_088CB668_state> controller = state->state;
        if (controller == 0u) return;
        visible.set(2u, stepper);

        const float current = call_virtual(game, controller, 0x14u, {controller, object, id, mode, extra, stepper, seventh, eighth}).f0;
        const float half = psp_mul(current, 0.5f);
        float_before(game, 0.5f);

        controller = state->state;
        if (call_virtual(game, controller, 0x18u, {controller, mode}).v0 == 0u) {
            controller = state->state;
            const u32 retry = call_virtual(game, controller, 0x18u, {controller, 6u}).v0;
            visible.set(4u, 6u);
            mode = 6u;
            if (retry == 0u) return;
        }

        u32 changed = 0u;
        if (state->mode != mode) {
            state->mode = mode;
            changed = 1u;
        }
        if (state->id != id) {
            state->id = id;
            changed = 1u;
        }
        visible.set(1u, changed);
        const u32 next_stepper = call_virtual(game, stepper, 0x20u, {stepper, id}).v0;
        if (next_stepper == 0u) return;
        visible.set(2u, next_stepper);

        if (changed != 0u || state->f634 != 0u) {
            gt_libc_page_heap_heap_lock(game, state);
            build_entry_placements(game, state, object, extra);
            state->f634 = 0u;
            gt_libc_page_heap_heap_unlock(game, state);
        }

        const u32 found = call_virtual(game, object, 0x18u, {object, state->id}).v0;
        if (found == 0u) return;
        const float window = call_virtual(game, found, 0x50u, {found}).f0;

        const float high = state->f5E8;
        const float width = state->scale;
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
            const float delta = state->scale;
            const u32 index = state->index;
            const float sample = state->f3C[index].f0;
            const float first = add_ordered(state->f5E0, delta);
            const float second = add_ordered(delta, state->f5E4);
            const float third = add_ordered(state->f5E8, delta);
            const u32 next_count = state->count + 1u;
            state->f5E0 = first;
            state->f5E4 = second;
            state->f5E8 = third;
            state->index = index + 1u;
            state->count = next_count;
            float_before(game, delta);
            low_word_before(game, next_count);
            wrap_angles_and_steps(game, state);
            const u64 queued = set_entry_placement(game, state, mode, 0u, state->index, state->f5F0, state->f5F4, extra, state->f5E0, sample);
            const u32 next = state + state->count * 40u;
            state->f5F0 = static_cast<u32>(queued);
            state->f5F4 = static_cast<u32>(queued >> 32);
            state->f5F8 = word(game, next + 0x50u);
            state->f5FC = word(game, next + 0x54u);
            state->f635 = 1u;
            gt_libc_page_heap_heap_unlock(game, state);
        } else if (value < lower) {
            gt_libc_page_heap_heap_lock(game, state);
            const float delta = state->scale;
            const u32 index = state->count;
            const float sample = state->f3C[index].f0;
            const float first = sub_ordered(state->f5E0, delta);
            const float second = sub_ordered(state->f5E4, delta);
            const float third = sub_ordered(state->f5E8, delta);
            const u32 position = state->index - 1u;
            state->f5E0 = first;
            state->f5E4 = second;
            state->f5E8 = third;
            state->index = position;
            state->count = index - 1u;
            float_before(game, delta);
            low_word_before(game, state + index * 40u);
            wrap_angles_and_steps(game, state);
            const u32 entry = state + state->index * 40u;
            const u32 low_previous = state->f5F8;
            const u32 high_previous = state->f5FC;
            const u32 entry_high = word(game, entry + 0x54u);
            state->f5F0 = word(game, entry + 0x50u);
            state->f5F4 = entry_high;
            const u64 queued = set_entry_placement(game, state, mode, 0u, state->count, low_previous, high_previous, extra, state->f5E4, sample);
            state->f5F8 = static_cast<u32>(queued);
            state->f5FC = static_cast<u32>(queued >> 32);
            state->f635 = 1u;
            gt_libc_page_heap_heap_unlock(game, state);
        }

        gt_libc_page_heap_heap_lock(game, state);
        compute_source_placement_points(game, state, object, next_stepper, extra);
    }
    gt_libc_page_heap_heap_unlock(game, state);
}

} // namespace gt::game
