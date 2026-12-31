// Functions that share the helpers of this file.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Pair call B: frame+0 = the static pair, frame+8 = a3's pair, frame+16 = a2's pair; calls `callee`
// (self, name, &frame[0], &frame[16], t0 = &frame[8], t1 = a2[0], t2 = a2[1], t3 = pairs[0]); v0 = its result.
void pair_call_b(Game &game, u32 self, u32 name, u32 second, u32 third, u32 pairs, u32 callee) {
    Frame frame(game, 0x30u);
    const u32 third_lo = word(game, third);
    const u32 second_hi = word(game, second + 4u);
    const u32 second_lo = word(game, second);
    const u32 static_hi = word(game, pairs + 4u);
    const u32 static_lo = word(game, pairs);
    const u32 third_hi = word(game, third + 4u);
    put(game, frame.at(0x14u), second_hi);
    put(game, frame.at(0x10u), second_lo);
    put(game, frame.at(0x0Cu), third_hi);
    put(game, frame.at(8u), third_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    call_address(game, callee, {self, name, frame.at(0u), frame.at(0x10u), frame.at(8u), second_lo, second_hi, static_lo});
}

// clamp_step: the two-bound step shared with batches 63 and 65. `limits` holds the bounds (+8 lower, +12 upper) and the words +0 / +4 added to
// the value; the result replaces *p, and is v0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets; the members have the same words as clamp_rect_relocation_step /
// clamp_element_flag_relocation, whose paths were read in batch 63): the word +4 nonzero while +12 is 0 (the bne loads the lower bound +8 in its delay slot, as when +12 is
// set), a value at or above the upper bound with a lower bound below it (word +4 is added), and a lower bound at or above the upper one (r2 = value < lower
// in the delay slot, then word +4 when it holds, else word +0). The routes only take upper != 0 or +4 == 0 with a value below the upper bound.
void clamp_step_void(Game &game, u32 limits, u32 p) {
    const u32 x = word(game, p);
    u32 result = 0u;
    if (x != 0u) {
        const u32 upper = word(game, limits + 12u);
        u32 lower = 0u;
        bool bounded = true;
        if (upper != 0u) {
            lower = word(game, limits + 8u);
        } else if (word(game, limits + 4u) != 0u) {
            lower = word(game, limits + 8u);
        } else {
            bounded = false;
            result = word(game, limits) + x;
        }
        if (bounded) {
            u32 base;
            if (lower < upper) base = x < upper ? word(game, limits) : word(game, limits + 4u);
            else base = x < lower ? word(game, limits + 4u) : word(game, limits);
            result = base + x;
        }
    }
    put(game, p, result);
}

} // namespace

// func_XXXXXXXX (pair call B): the same with a3's pair as well.
GT_FUNCTION(0x08BEA364u, func_08BEA364, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8B894, 0x08BEA244u);
}

GT_FUNCTION(0x08BEA65Cu, func_08BEA65C, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8B8A4, 0x08BEA53Cu);
}

GT_FUNCTION(0x08BEAB8Cu, func_08BEAB8C, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8B8BC, 0x08BEAA6Cu);
}

GT_FUNCTION(0x08BF8080u, func_08BF8080, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8C6D4, 0x08BF7F60u);
}

GT_FUNCTION(0x08BFB06Cu, func_08BFB06C, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8C798, 0x08BFAF4Cu);
}

GT_FUNCTION(0x08C04C00u, func_08C04C00, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8D1E8, 0x08C04AE0u);
}

GT_FUNCTION(0x08C4176Cu, clamp_second_two_step_value, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C4183Cu, clamp_first_two_step_value, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C45D0Cu, clamp_step_for_cell_material_lists, Void, (Game &game, Ptr<Object_08AF7460_1> limits, Ptr<Object_08AFD45C> p)) {
    clamp_step_void(game, limits, p);
}

} // namespace gt::game
