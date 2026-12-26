// Structured rewrites of functions from 08AF2AEC on, in address order (each was a register-style body before; same address, same behaviour).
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

// Pushes a 16-byte entry (a1, a2, a3, t0) on the stack of the object a0 points to (count at +0xA4, entries from +0x64).
// Returns the entry's address minus 4.
GT_FUNCTION(0x08AF2AECu, func_08AF2AEC, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const u32 stack = word(game, a0);
    const u32 count = word(game, stack + 0xA4u);
    const u32 slot = stack + count * 16u + 0x60u;
    put(game, stack + 0xA4u, count + 1u);
    put(game, slot + 4u, a1);
    put(game, slot + 0x10u, a4);
    put(game, slot + 8u, a2);
    put(game, slot + 0xCu, a3);
    return slot;
}

// Pops the top 16-byte entry of the stack a0 points to into the four words at a1, a2, a3 and t0.
GT_FUNCTION(0x08AF2B20u, func_08AF2B20, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const u32 stack = word(game, a0);
    const u32 count = word(game, stack + 0xA4u) - 1u;
    put(game, stack + 0xA4u, count);
    const u32 slot = stack + count * 16u + 0x60u;
    put(game, a1, word(game, slot + 4u));
    put(game, a2, word(game, slot + 8u));
    put(game, a3, word(game, slot + 0xCu));
    const u32 last = word(game, slot + 0x10u);
    put(game, a4, last);
}

// Jumps to 0x08AF3300 when the low byte of the sixth argument (t1) is set, else to 0x08AF3870; same arguments.
GT_FUNCTION(0x08AF3E2Cu, func_08AF3E2C, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    static_cast<void>(game.rt);
    if ((a5 & 0xFFu) != 0u) {
        func_08AF3300(game, a0, a1, a2, a3, a4);
    } else {
        func_08AF3870(game, a0, a1, a2, a3, a4);
    }
}

// Passes a1 to the virtual +0x30 of the object at a0+8; without an object, keeps a1 at a0+4.
GT_FUNCTION(0x08AF4060u, func_08AF4060, Word, (Game &game, u32 self, u32 value)) {
    const u32 object = word(game, self + 8u);
    if (object == 0u) {
        put(game, self + 4u, value);
        return 0u;
    }
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x30u);
    low_word_before(game, table);
    return call_address(game, method, {object, value}).v0;
}

// Calls the virtual +0x14 of a1's object (+4, else +8) with (a0, object); with neither, zeroes the three words at a0.
// Returns a0.
GT_FUNCTION(0x08AF4130u, func_08AF4130, Word, (Game &game, u32 result, u32 owner)) {
    Frame frame(game, 0x10u);
    u32 object = word(game, owner + 4u);
    if (object == 0u) object = word(game, owner + 8u);
    if (object == 0u) {
        put(game, result, 0u);
        put(game, result + 4u, 0u);
        put(game, result + 8u, 0u);
    } else {
        call_virtual(game, object, 0x14u, {result, object});
    }
    return result;
}

} // namespace gt::game
