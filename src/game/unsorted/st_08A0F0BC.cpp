// Structured rewrites of functions from 08A0F0BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A0F0BC {

using namespace gt::game::structured;

namespace {

// The negated float: `neg.s` flips the sign bit even of a NaN, and keeping it out of line stops the compiler folding
// `x + -y` into `x - y` (which changes a NaN's sign).
[[gnu::noinline]] static float neg_s_578(float value) {
    return std::bit_cast<float>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

// Runs virtual slot `slot` of `self` as a tail call with (self, argument): the target is read after the load of the
// table, which stays in v0 when the callee returns.
static void tail_virtual_578(Runtime &rt, AllegrexContext &ctx, u32 self, u32 slot, u32 argument) {
    const u32 table = word(rt, self);
    give(ctx, table);
    tail_call(ctx, word(rt, table + slot), {self, argument});
}

} // namespace

} // namespace st_08A0F0BC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A0F0BC;

// Runs the virtual +0x1A4 of `self`, then tail-calls its virtual +0x1A8 (read before the call) with (self, answer ^ 1).
GT_FUNCTION(0x08A0F16Cu, mActor_flip, Word, (Game &game, Ptr<Object_089D83F4> self)) {
    u32 tail;
    u32 tail_argument;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089D842C_table> table = self->method_table;
        const u32 method = table->flip_method;
        tail = table->flip_tail;
        const u32 answer = call_pointer(game, method, {self}).v0 ^ 1u;
        low_word_before(game, answer);
        tail_argument = answer & 0xFFu;
    }
    return call_address(game, tail, {self, tail_argument}).v0;
}

// (self): walks the nodes from word(self + 0x4C); the first whose virtual +0x174 answers 0 is tail-called through its
// virtual +0x168 with (node), else the chain continues through the node's +0x4C and 0 is returned when it runs out.
GT_FUNCTION(0x08A0F858u, invoke_first_unflagged_node, Word, (Game &game, Ptr<Object_08A0F858> self)) {
    Ptr<Object_08A0F858_node> node = self->first_node;
    if (node == 0u) {
        return 0u;
    }
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        for (;;) {
            const Ptr<Object_08A0F858_table> table = node->method_table;
            const u32 method = table->method;
            if (call_pointer(game, method, {node}).v0 == 0u) {
                target = node->method_table->f168;
                break;
            }
            node = node->f4C;
            if (node == 0u) break;
        }
    }
    if (node == 0u) {
        return 0u;
    }
    return call_pointer(game, target, {node}).v0;
}

// (out, source): resets the holder `out` to the empty holder 0x08CF6ED8, then tail-calls the cast 0x08A120A4(out, source).
GT_FUNCTION(0x08A12150u, mStream_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, out, &g_empty_holder);
    }
    mStream_take_or_empty(game, out, source);
}

// (self): locks the mutex at self + 0x10, reads the word at +0x1C0 (in the second call's delay slot, so before it),
// unlocks and returns it.
GT_FUNCTION(0x08A135B8u, Class_08CD0418_get_locked_word, Word, (Game &game, Ptr<Object_08A12AE0> self)) {
    const Ptr<Object_08ACD404_1> mutex = address_of(self->lock);
    GT_FRAME(0x10u);
    RecursiveLock_acquire(game, mutex);
    const u32 value = word(game, self + 0x1C0u);
    RecursiveLock_release(game, mutex);
    return value;
}

// (self): runs 0x08B2E924(self), then tail-calls 0x08A14B14(self).
GT_FUNCTION(0x08A14D6Cu, prepare_and_run_load_loop, Word, (Game &game, Ptr<Object_08A14B14> self)) {
    {
        GT_FRAME(0x10u);
        func_08B2E924(game);
    }
    return run_project_load_loop(game, self);
}

// (holder, min_x, min_y, max_x, max_y; five output pointers): rotates the four corners and the midpoints of the box
// (min x, min y) / (max x, max y) by the angle in `holder` (word +0 clear: cosine at +4, negated sine at +8; else
// identity) and grows the box around the rotated points. The box floats are stored at the five output pointers.
// v0 is the frame's end address.
GT_FUNCTION(0x08A153C4u, rotate_box_bounds, Void, (Game &game, Ptr<Vector3> holder, Ptr<float> min_x, Ptr<float> min_y, Ptr<float> max_x, Ptr<float> max_y)) {
    Frame frame(game, 0x20u);
    float cosine = 1.0f;
    float sine = 0.0f;
    if (bits(holder->x) == 0u) {
        cosine = holder->y;
        sine = neg_s_578(holder->z);
    }
    const float x0 = *min_x;
    const float x1 = *max_x;
    const float y0 = *min_y;
    const float y1 = *max_y;
    const float mid_x = psp_mul(x0 + x1, 0.5f);
    const float mid_y = psp_mul(y0 + y1, 0.5f);
    *min_x = 999999.0f;
    *max_x = -999999.0f;
    put_float(game, frame.at(0x8u), x1);
    *min_y = 999999.0f;
    put_float(game, frame.at(0x10u), mid_x);
    put_float(game, frame.at(0x14u), y1);
    put_float(game, frame.at(0x18u), x0);
    put_float(game, frame.at(0x1Cu), mid_y);
    put_float(game, frame.at(0x0u), mid_x);
    *max_y = -999999.0f;
    put_float(game, frame.at(0x4u), y0);
    put_float(game, frame.at(0xCu), mid_y);
    const u32 end = frame.at(0x20u);
    u32 cursor = frame.at(0x0u);
    do {
        const float point_x = float_at(game, cursor);
        const float point_y = float_at(game, cursor + 0x4u);
        const float current_min_x = *min_x;
        float rotated_x = psp_mul(cosine, point_x);
        const float sine_y = psp_mul(sine, point_y);
        float rotated_y = psp_mul(sine, point_x);
        const float cosine_y = psp_mul(cosine, point_y);
        rotated_x = rotated_x - sine_y;
        const bool below = rotated_x < current_min_x;
        rotated_y = rotated_y + cosine_y;
        if (below) *min_x = rotated_x;
        if (*max_x < rotated_x) *max_x = rotated_x;
        if (rotated_y < *min_y) *min_y = rotated_y;
        if (*max_y < rotated_y) *max_y = rotated_y;
        cursor += 0x8u;
    } while (cursor != end);
}

// (holder, first, second): runs 0x08A153C4(holder, first, first+4, first+8, first+0xC), then tail-calls it with the four
// words at `second`.
GT_FUNCTION(0x08A154E4u, rotate_two_box_bounds, Void, (Game &game, Ptr<Vector3> holder, Ptr<Vector4> first, Ptr<Vector4> second)) {
    {
        Frame frame(game, 0x10u);
        rotate_box_bounds(game, holder, address_of(first->x), address_of(first->y), address_of(first->z), address_of(first->w));
    }
    rotate_box_bounds(game, holder, address_of(second->x), address_of(second->y), address_of(second->z), address_of(second->w));
}

} // namespace gt::game

