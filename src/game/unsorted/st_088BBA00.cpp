// Structured rewrites of functions from 088BBA00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088BBA00 {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_088BBA00
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088BBA00;

// a0 = self (sub = self[0x24], q = self[8], r = self[0x18]), f12 = target: moves sub+0x24 toward target by
// q[0x4F4] * r[0x34] (clamped at target), stores target at sub+0x34, damps the delta into sub+4 and stores the result at
// sub+0x24 (also returned in f0). v0 ends as self[8].
GT_FUNCTION(0x088BC000u, approach_target_value, Word, (Game &game, Ptr<Object_088BBA00_1> self, float target)) {
    const Ptr<Object_088BB57C> sub = self->state;
    const Ptr<Object_088BC000_result> q = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
    const Ptr<Object_088BB664_1> r = self->point;
    const float original = sub->direction;
    const float step = psp_mul(q->step, r->step_factor);
    sub->approach_target = target;
    float value = original;
    if (original < target) {
        value = step + original;
        if (target < value) {
            value = target;
        }
        sub->direction = value;
    } else if (target < original) {
        value = original - step;
        if (value < target) {
            value = target;
        }
        sub->direction = value;
    }
    value = value - original;
    const float previous = sub->current_value;
    const float difference = value - previous;
    const float damped = psp_mul(psp_mul(difference, difference), float_of(0x3A83126Fu));
    const float next = 0.0f < difference ? value - damped : value + damped;
    const float result = next + original;
    sub->current_value = next;
    sub->direction = result;
    return q;
}

// Returns 1.0f when the float argument is at or below the float at a0+0x2C, 0.0f when it is at or above the one at
// a0+0x30, else the linear fraction between the two bounds.
GT_FUNCTION(0x088CF4ACu, get_descending_ramp_fraction, Float, (Game &game, Ptr<Object_088CEA34> self, float value)) {
    const float low = self->ramp_low;
    if (value <= low) {
        return 1.0f;
    }
    const float high = self->ramp_high;
    if (high <= value) {
        return 0.0f;
    }
    const float span = high - low;
    return psp_mul(high - value, 1.0f / span);
}

// Copies the 0x1CC-byte record from src to dst (unaligned-safe), resets fields when flag & 0xFF == 1, then returns
// src + 0x088D06A4(word[src + 0x1C4], word[src + 0x1BC], flag, src + 0x1C0).
GT_FUNCTION(0x088D06ACu, load_record_from_buffer, Void, (Game &game, Ptr<Object_0888C228_1> dst, u32 src, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    for (u32 offset = 0u; offset < 0x1C0u; offset += 0x10u) {
        u32 words[4];
        for (u32 i = 0u; i < 4u; ++i) words[i] = unaligned_word(game, src + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put(game, dst + offset + i * 4u, words[i]);
    }
    const u32 tail_0 = unaligned_word(game, src + 0x1C0u);
    const u32 tail_1 = unaligned_word(game, src + 0x1C4u);
    const u32 tail_2 = unaligned_word(game, src + 0x1C8u);
    bits(dst->f1BC.f4) = tail_0;
    bits(dst->f1BC.fC) = tail_2;
    bits(dst->f1BC.f8) = tail_1;
    if (flag == 1u) {
        dst->time = 0x481907FFu;
        dst->f18 = flag;
        dst->f10 = 0u;
        dst->current_lap = flag;
    }
    func_088D06A4(game);
}

} // namespace gt::game

