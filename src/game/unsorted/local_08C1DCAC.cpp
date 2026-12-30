// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08C8F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Pair call B: frame+0 = the static pair, frame+8 = a3's pair, frame+16 = a2's pair; calls `callee`
// (destination, text, &frame[0], &frame[16], t0 = &frame[8], t1 = a2[0], t2 = a2[1], t3 = pairs[0]); v0 = its result.
u32 pair_call_b(Game &game, u32 destination, u32 text, u32 second, u32 third, u32 pairs, u32 callee) {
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
    return call_address(game, callee, {destination, text, frame.at(0u), frame.at(0x10u), frame.at(8u), second_lo, second_hi, static_lo}).v0;
}

// Pair call B: frame+0 = the static pair, frame+8 = a3's pair, frame+16 = a2's pair; calls `callee`
// (self, name, &frame[0], &frame[16], t0 = &frame[8], t1 = a2[0], t2 = a2[1], t3 = pairs[0]); v0 = its result.
void pair_call_b_void(Game &game, u32 self, u32 name, u32 second, u32 third, u32 pairs, u32 callee) {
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
// Batch 73's coverage run agrees: upper == 0 (both inner branches and the unbounded sum), lower >= upper and x >= upper never ran.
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

// func_XXXXXXXX (pair call B: the same with a3's pair as well.)
GT_FUNCTION(0x08C1DCACu, register_structure_member_pair, Word, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CAF5B4, u32 second, u32 third)) {
    return pair_call_b(game, destination, text_08CAF5B4, second, third, method_08C8E9B0, 0x08C1DB8Cu);
}

GT_FUNCTION(0x08C1EAC0u, register_array_member_pair, Word, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CAFB88, u32 second, u32 third)) {
    return pair_call_b(game, destination, text_08CAFB88, second, third, method_08C8EA54, 0x08C1E9A0u);
}

GT_FUNCTION(0x08C2A004u, register_pair_member, Word, (Game &game, Ptr<Object_08A84B28> object, u32 name, u32 second, u32 third)) {
    return pair_call_b(game, object, name, second, third, method_08C8F344, 0x08C29EE4u);
}

GT_FUNCTION(0x08C2CB68u, register_h, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8F7AC, 0x08C2CA48u);
}

GT_FUNCTION(0x08C36E08u, register_h_2, Void, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CB3A70, u32 second, u32 third)) {
    pair_call_b_void(game, destination, text_08CB3A70, second, third, method_08C8FFCC, 0x08C36CE8u);
}

GT_FUNCTION(0x08C36F84u, register_h_3, Void, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CB3A68, u32 second, u32 third)) {
    pair_call_b_void(game, destination, text_08CB3A68, second, third, method_08C8FFD4, 0x08C36E64u);
}

// func_XXXXXXXX (clamp step): see clamp_step; the same words as clamp_rect_relocation_step once the relocated internal jumps are masked.
GT_FUNCTION(0x08C4063Cu, func_08C4063C, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C417D4u, clamp_mesh_member_relocation, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

GT_FUNCTION(0x08C41AFCu, clamp_element_step_by_limits, Void, (Game &game, Ptr<Object_08AF7460_1> limits, u32 p)) {
    clamp_step_void(game, limits, p);
}

} // namespace gt::game
