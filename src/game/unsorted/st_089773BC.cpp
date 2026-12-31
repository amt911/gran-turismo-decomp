// Structured rewrites of functions from 089773BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089773BC {

using namespace gt::game::structured;

namespace {

// Allocates an effect object of `size` bytes and constructs it (0x089D6378) from the effect source, its state, a word of the table at
// 0x08CDE768, the row and the two floats the frame holds at +0x18 / +0x1C.
static u32 build_effect_765(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame, u32 size, u32 table_index, u32 effect, u32 state, u32 row) {
    const float x = float_at(rt, frame.at(0x18u));
    const float y = float_at(rt, frame.at(0x1Cu));
    const u32 table_word = word(rt, table_direction_key_entries + table_index * 4u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {size, 4u});
    call(rt, ctx, 0x089D6378u, {object, effect, state, table_word, row | 0x210u, 0u}, {x, y});
    return object;
}

// Wraps the object stored in `slot` into `holder` (0x089D5E8C), hands the holder to the grid (0x0897783C) and releases it.
static void append_effect_765(Runtime &rt, AllegrexContext &ctx, u32 grid, u32 holder, u32 slot) {
    call(rt, ctx, 0x089D5E8Cu, {holder, slot});
    call(rt, ctx, 0x0897783Cu, {grid, holder});
    call(rt, ctx, guest::holder_destroy, {holder});
}

} // namespace

} // namespace st_089773BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089773BC;

// Stores a byte in the two-wide byte grid at +0x154 of the object: (object, row, column, value).
GT_FUNCTION(0x089773BCu, func_089773BC, Void, (Game &game, Ptr<Object_089771F4> grid, u32 row, u32 column, u32 value)) {
    put8(game, row * 2u + grid + column + 0x154u, value);
}

// Returns the unsigned word at +0x1B0 of the object as a float divided by 60.
GT_FUNCTION(0x089775D8u, get_time_after_last_input, Float, (Game &game, Ptr<Object_089775D8> self)) {
    const u32 ticks = self->idle_ticks;
    return static_cast<float>(ticks) / 60.0f;
}

// Unless the byte at +0x1B4 of the object is set, takes the target from 0x08977260 and, when its byte at +0x6E is set, runs its
// virtual +0x16C with the float argument.
GT_FUNCTION(0x0897767Cu, mUpdateContext_forward_value_to_target, Word, (Game &game, Ptr<mUpdateContext> self, float value)) {
    u32 target;
    u32 method;
    {
        GT_FRAME(0x20u);
        const u32 busy = u8_at(game, self + 0x1B4u);
        if (busy != 0u) return busy;
        target = func_08977260(game, pointer_cast<Object_08977260>(self));
        const u32 enabled = Ptr<Object_0897767C_target>(target)->f6E;
        if (enabled == 0u) return enabled;
        const Ptr<Object_0897767C_table> table = Ptr<Object_0897767C_target>(target)->f0;
        method = table->method;
        low_word_before(game, table);
    }
    return call_address(game, method, {target}, {value}).v0;
}

// Calls 0x089776D8 with (1, 0xFFFF).
GT_FUNCTION(0x08977754u, mUpdateContext_enlist_at_start, Void, (Game &game)) {
    mUpdateContext_enlist_class(game, 1u, 0xFFFFu);
}

// Counts the nonzero words among the four at +0x19C of the object.
GT_FUNCTION(0x08977760u, count_nonzero_slots, Word, (Game &game, Ptr<Object_08977760> self)) {
    const Ptr<u32> slots = address_of(self->f19C);
    u32 used = 0u;
    for (u32 index = 0u; index < 4u; ++index) {
        if (slots[index] != 0u) ++used;
    }
    return used;
}

// Unless the byte at +0x1B4 of the object is set, takes the target from 0x08977260 and, when its byte at +0x6E is set, passes it
// and the float argument to 0x089AA708.
GT_FUNCTION(0x08977790u, mUpdateContext_advance_target_position, Void, (Game &game, Ptr<mUpdateContext> self, float value)) {
    u32 target;
    {
        GT_FRAME(0x20u);
        const u32 busy = self->busy;
        if (busy != 0u) return;
        target = func_08977260(game, pointer_cast<Object_08977260>(self));
        if (Ptr<Object_089A8920>(target)->f6E == 0u) return;
    }
    move_position_toward_target(game, target, value);
}

// As 0x08977790, but through the target's virtual +0x168.
GT_FUNCTION(0x089777E0u, mUpdateContext_forward_value_to_target_alternate, Word, (Game &game, Ptr<mUpdateContext> self, float value)) {
    u32 target;
    u32 method;
    {
        GT_FRAME(0x20u);
        const u32 busy = u8_at(game, self + 0x1B4u);
        if (busy != 0u) return busy;
        target = func_08977260(game, pointer_cast<Object_08977260>(self));
        const u32 enabled = Ptr<Object_089777E0_target>(target)->f6E;
        if (enabled == 0u) return enabled;
        const Ptr<Object_089777E0_table> table = Ptr<Object_089777E0_target>(target)->f0;
        method = table->method;
        low_word_before(game, table);
    }
    return call_address(game, method, {target}, {value}).v0;
}

// Builds a list of four float objects from the four floats 0x089772F4 reads off the source of the second argument, converts the
// list (0x08A983E8) and stores the result in the holder `out` (first argument).
GT_FUNCTION(0x089795ACu, MUpdateContext_getProjectionArea, Word, (Game &game, u32 out, u32 context_holder)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_089772F4_2, local_1C, 0x1Cu);
    GT_LOCAL(Object_089772F4_3, local_20, 0x20u);
    GT_LOCAL(Object_089772F4_4, local_24, 0x24u);
    GT_LOCAL(u32, source_slot, 0x14u);
    const u32 result_slot = frame.at(0u);
    GT_LOCAL(u32, list_slot, 0x28u);
    mUpdateContext_holder_from(game, &source_slot, context_holder);
    const Ptr<Object_089772F4> source = source_slot;
    if (source == 0u) gt_core_null_object_check(game);
    get_projection_area(game, source, frame.at(0x18u), &local_1C, &local_20, &local_24);
    ArrayObject_make(game, &list_slot, 4u);

    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_089795AC_list> list = list_slot;
        const float number = float_at(game, frame.at(0x18u + index * 4u));
        const u32 number_slot = frame.at(0x10u - index * 4u);
        const u32 element = list->element_base + index * 4u;
        adhoc_new_float_object(game, number_slot, number);
        if (element != number_slot) gt_core_holder_reset(game, element, word(game, number_slot));
        gt_core_holder_destroy(game, number_slot);
    }

    func_08A983E8(game, result_slot, address_of(list_slot));
    if (out != result_slot) gt_core_holder_reset(game, out, word(game, result_slot));
    gt_core_holder_destroy(game, result_slot);
    gt_core_holder_destroy(game, &list_slot);
    return gt_core_holder_destroy(game, &source_slot);
}

// When the third argument is positive, takes the source of the second argument, reads a value from it with 0x089797C0 (fourth
// argument) and stores it as an integer object in the holder `out` (first argument).
GT_FUNCTION(0x08979820u, MUpdateContext_addTickCallback, Void, (Game &game, u32 out, u32 context_holder, s32 count, Ptr<Object_089797C0_1> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, source_slot, 0u);
    GT_LOCAL(u32, number_slot, 4u);
    if (count <= 0) return;
    mUpdateContext_holder_from(game, &source_slot, context_holder);
    const u32 source = source_slot;
    if (source == 0u) gt_core_null_object_check(game);
    const u32 number = add_tick_callback(game, source, key);
    adhoc_new_integer_object(game, address_of(number_slot), number);
    if (out != address_of(number_slot)) gt_core_holder_reset(game, out, number_slot);
    gt_core_holder_destroy(game, &number_slot);
    gt_core_holder_destroy(game, &source_slot);
}

// Calls 0x08979D50 on the object the global at 0x08CF4060 points to.
GT_FUNCTION(0x0897A238u, mUpdateContext_fill_class, Word, (Game &game)) {
    return mUpdateContext_register_members(game, g_update_context_class);
}

// Spawns the effects of one cell of the grid: (grid, row, column, effect source). The cell's current kind (0x08977904) and its
// next one (0x089773A8) pick the table words; returns 1 when an effect was added, else 0.
GT_FUNCTION(0x0897C134u, push_cell_key_events, Word, (Game &game, Ptr<Object_089771F4> grid, u32 row, u32 column, Ptr<Object_08809BB0_1> effect)) {
    Frame frame(game, 0x60u);
    if (grid->f203 != 0u && grid->f202 != 0u && column == 1u) {
        return 0u;
    }
    get_locked_float_pair(game, effect, frame.at(0x18u), frame.at(0x1Cu));
    const Ptr<Object_08968668> state = mRenderContext_getRootWindow(game, effect);
    if (state == 0u) {
        return 0u;
    }
    const u32 width = (word(game, state + 0x138u) & 0x20u) != 0u ? 8u : 4u;
    const s32 current = signed_of(get_stick_direction_with_repeat(game, grid, row, column, width));
    const s32 next = signed_of(func_089773A8(game, grid, row, column));
    const Ptr<u8> cell = row * 2u + grid + column + 0x14Au;

    if (current < 0) {
        if (*cell != 0u || next < 0) {
            return 0u;
        }
        const Ptr<mKeyReleaseEvent> object = build_effect_765(game.rt, game.ctx, frame, 0x3Cu, column * 8u + static_cast<u32>(next), effect, state, row);
        object->method_table = methods_of_mKeyReleaseEvent;
        put(game, frame.at(0u), object);
        append_effect_765(game.rt, game.ctx, grid, frame.at(0xCu), frame.at(0u));
    } else {
        u32 added = 0u;
        if (next >= 0 && current != next) {
            const Ptr<mKeyReleaseEvent> object = build_effect_765(game.rt, game.ctx, frame, 0x3Cu, column * 8u + static_cast<u32>(next), effect, state, row);
            object->method_table = methods_of_mKeyReleaseEvent;
            put(game, frame.at(8u), object);
            append_effect_765(game.rt, game.ctx, grid, frame.at(0x14u), frame.at(8u));
            *cell = 1u;
            added = 1u;
        }
        const u32 mark = *cell;
        if (mark == 0u) {
            return added;
        }
        const Ptr<mKeyPressEvent> object = build_effect_765(game.rt, game.ctx, frame, 0x40u, column * 8u + static_cast<u32>(current), effect, state, row);
        object->method_table = methods_of_mKeyPressEvent;
        object->f3C = mark < 2u ? 0u : 1u;
        put(game, frame.at(4u), object);
        append_effect_765(game.rt, game.ctx, grid, frame.at(0x10u), frame.at(4u));
    }
    func_089773BC(game, grid, row, column, static_cast<u32>(current));
    return 1u;
}

// Calls 0x0897D580 with (1, 0xFFFF).
GT_FUNCTION(0x0897D5C4u, func_0897D5C4, Word, (Game &game)) {
    return run_static_constructor(game, 1u, 0xFFFFu);
}

} // namespace gt::game
