// Functions that share the helpers of this file.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/types/08AA.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Pair call B: frame+0 = the static pair, frame+8 = a3's pair, frame+16 = a2's pair; calls `callee`
// (a0, name, &frame[0], &frame[16], t0 = &frame[8], t1 = a2[0], t2 = a2[1], t3 = pairs[0]); v0 = its result.
u32 pair_call_b(Game &game, u32 a0, u32 name, u32 second, u32 third, u32 pairs, u32 callee) {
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
    return call_address(game, callee, {a0, name, frame.at(0u), frame.at(0x10u), frame.at(8u), second_lo, second_hi, static_lo}).v0;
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

u32 checked_holder(Game &game, u32 holder) {
    if (holder == 0u) {
        GT_FRAME(0x10u);
        (void)gt_core_null_object_check(game);
    }
    return holder;
}

} // namespace

// Tail call of func_08C31384 with the holder of `self` (checked for null) in place of `self`.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null holder.
GT_FUNCTION(0x08AA9100u, forward_three_to_held_2, Void, (Game &game, Ptr<Object_08AA9100> self, Ptr<Object_08AA9100> first, u32 second, u32 third)) {
    const u32 holder = checked_holder(game, self->holder);
    func_08C31384(game, holder, first, second, third);
}

// forward_signed_halfword_to_held(this, h): the same with a signed halfword, tail call func_08C3131C.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null holder, as above.
GT_FUNCTION(0x08AA93F0u, forward_signed_halfword_to_held, Void, (Game &game, Ptr<Object_08AA93F0> self, u32 value)) {
    const u32 holder = checked_holder(game, self->holder);
    func_08C3131C(game, holder, static_cast<u32>(static_cast<s32>(static_cast<s16>((value)))));
}

// Passes `value`, taken as a signed byte, to func_08C31304 on the holder in self->f4.
// A null holder goes through the null object check first and is still passed on.
GT_FUNCTION(0x08AA9510u, forward_signed_byte_to_held, Void, (Game &game, Ptr<Object_08AA9510> self, u32 value)) {
    const Ptr<Object_08AA195C> holder = checked_holder(game, self->holder);
    func_08C31304(game, holder, static_cast<u32>(static_cast<s32>(static_cast<s8>(value))));
}

// func_XXXXXXXX (pair call B): the same with a3's pair as well.
GT_FUNCTION(0x08BEA1E8u, func_08BEA1E8, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8B88C, 0x08BEA0C8u);
}

GT_FUNCTION(0x08BEA978u, func_08BEA978, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8B8B4, 0x08BEA858u);
}

GT_FUNCTION(0x08BF1E38u, func_08BF1E38, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8C240, 0x08BF1D18u);
}

GT_FUNCTION(0x08BF3968u, register_scroll_area_member, Word, (Game &game, Ptr<Object_0899B224> self, u32 name, Ptr<Object_08BF3968_2> second, Ptr<Object_08BF3968_3> third)) {
    return pair_call_b(game, self, name, second, third, method_08C8C3B8, 0x08BF3848u);
}

GT_FUNCTION(0x08BF5E10u, func_08BF5E10, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8C608, 0x08BF5CF0u);
}

GT_FUNCTION(0x08C0305Cu, register_member_binding_2, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8CDC0, 0x08C02F3Cu);
}

GT_FUNCTION(0x08C031D8u, func_08C031D8, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8CDC8, 0x08C030B8u);
}

GT_FUNCTION(0x08C08434u, func_08C08434, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8D530, 0x08C08314u);
}

GT_FUNCTION(0x08C09A84u, func_08C09A84, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8D6A0, 0x08C09964u);
}

GT_FUNCTION(0x08C103C8u, register_color_object_bound_member, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8DC90, 0x08C102A8u);
}

} // namespace gt::game
