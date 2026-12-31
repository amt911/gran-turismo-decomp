// Structured rewrites of functions from 08AF2AEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AF.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF2AEC {

using namespace gt::game::structured;

namespace {

// The FPU square root: a negative argument gives the PSP's default NaN, not the host's.
static float square_root_620(float value) { return value < 0.0f ? float_of(0x7FC00000u) : std::sqrt(value); }

// Copies a vector of three floats (bit for bit).
static void copy_vector_620(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

// Copies a column of a 4x4 matrix (three floats, 0x10 apart) into a vector.
static void copy_column_620(Runtime &rt, u32 to, u32 column) {
    for (u32 row = 0u; row < 3u; ++row) put(rt, to + row * 4u, word(rt, column + row * 0x10u));
}

// Builds the view matrix at `destination` (0x08B509EC) from the eye, target and up vectors; up.z goes on the stack.
static void look_at_620(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 eye, u32 target, u32 up, u32 stack) {
    const float up_z = float_at(rt, up + 8u);
    const float eye_x = float_at(rt, eye), eye_y = float_at(rt, eye + 4u), eye_z = float_at(rt, eye + 8u);
    const float target_x = float_at(rt, target), target_y = float_at(rt, target + 4u), target_z = float_at(rt, target + 8u);
    const float up_x = float_at(rt, up), up_y = float_at(rt, up + 4u);
    put_float(rt, stack, up_z);
    call(rt, ctx, 0x08B509ECu, {destination},
         {eye_x, eye_y, eye_z, target_x, target_y, target_z, up_x, up_y});
}

// Widens the two x/-z, y/-z ranges at `extents` (two minima, two maxima) with a projected point, and keeps the points that
// set them: the minimum points at extents + 0x10 and the maximum points at extents + 0x28, 12 bytes per axis.
static void keep_extreme_points_620(Runtime &rt, u32 projected, u32 extents) {
    for (u32 axis = 0u; axis < 2u; ++axis) {
        const float depth = -float_at(rt, projected + 8u);
        const float ratio = float_at(rt, projected + axis * 4u) / depth;
        const u32 minimum = extents + axis * 4u;
        if (ratio < float_at(rt, minimum)) {
            put_float(rt, minimum, ratio);
            copy_vector_620(rt, extents + 0x10u + axis * 12u, projected);
        }
        if (float_at(rt, minimum + 8u) < ratio) {
            put_float(rt, minimum + 8u, ratio);
            copy_vector_620(rt, extents + 0x28u + axis * 12u, projected);
        }
    }
}

} // namespace

} // namespace st_08AF2AEC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AF2AEC;

// Pushes a 16-byte entry (the four values) on the stack of the object `self` points to (count at +0xA4, entries from +0x64).
// Returns the entry's address minus 4.
GT_FUNCTION(0x08AF2AECu, push_stack_entry, Word, (Game &game, Ptr<Object_08AF2AEC> self, u32 first, u32 second, u32 third, u32 fourth)) {
    const Ptr<Object_08AF2AEC_stack> stack = self->stack;
    const u32 count = stack->fA4;
    const u32 before_entry = stack + count * 16u + 0x60u;
    stack->fA4 = count + 1u;
    stack->f60[count].f4 = first;
    stack->f70[count].f0 = fourth;
    stack->f60[count].f8 = second;
    stack->f60[count].fC = third;
    return before_entry;
}

// Pops the top 16-byte entry of the stack `owner` points to into the four words `out_first` to `out_fourth`.
GT_FUNCTION(0x08AF2B20u, pop_stack_entry_2, Void, (Game &game, Ptr<Object_08AF2B20> owner, Ptr<u32> out_first, Ptr<u32> out_second, Ptr<u32> out_third, Ptr<Object_08AF2B20_4> out_fourth)) {
    const Ptr<Object_08AF2B20_stack> stack = owner->stack;
    const u32 top = stack->count - 1u;
    stack->count = top;
    *out_first = stack->entries[top].f0;
    *out_second = stack->entries[top].f4;
    *out_third = stack->entries[top].f8;
    out_fourth->f0 = stack->entries[top].fC;
}

// Jumps to 0x08AF3300 when the low byte of `selector` is set, else to 0x08AF3870; same arguments.
GT_FUNCTION(0x08AF3E2Cu, fit_view_to_points, Void, (Game &game, Ptr<Object_08AF3300> self, u32 camera, u32 count, u32 points, u32 transform, u32 selector)) {
    static_cast<void>(game.rt);
    if ((selector & 0xFFu) != 0u) {
        fit_camera_to_points(game, self, camera, count, points, transform);
    } else {
        fit_view_and_projection_to_points(game, self, camera, count, points, transform);
    }
}

// Passes a1 to the virtual +0x30 of the object at a0+8; without an object, keeps a1 at a0+4.
GT_FUNCTION(0x08AF4060u, forward_or_store_value, Word, (Game &game, Ptr<Object_08AF4060> self, u32 value)) {
    const Ptr<Object_08AF4060_object> object = self->f8;
    if (object == 0u) {
        self->f4 = value;
        return 0u;
    }
    const Ptr<Object_08AF4060_table> table = object->method_table;
    const u32 method = table->method;
    low_word_before(game, table);
    return call_address(game, method, {object, value}).v0;
}

// Calls the virtual +0x14 of a1's object (+4, else +8) with (a0, object); with neither, zeroes the three words at a0.
// Returns a0.
GT_FUNCTION(0x08AF4130u, get_child_vector, Word, (Game &game, Ptr<Object_08AF4130> result, Ptr<Object_08AF4130_1> owner)) {
    GT_FRAME(0x10u);
    u32 object = owner->f4;
    if (object == 0u) object = owner->fallback_object;
    if (object == 0u) {
        result->f0 = 0u;
        result->f4 = 0u;
        result->f8 = 0u;
    } else {
        call_virtual(game, object, 0x14u, {result, object});
    }
    return result;
}

} // namespace gt::game
