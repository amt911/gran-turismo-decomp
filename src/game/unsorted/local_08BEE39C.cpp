// Functions that share the helpers of this file.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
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

} // namespace

// func_XXXXXXXX (pair call B: the same with a3's pair as well.)
GT_FUNCTION(0x08BEE39Cu, register_value_member_pair, Word, (Game &game, Ptr<Object_08808D54> object, u32 name, u32 second, u32 third)) {
    return pair_call_b(game, object, name, second, third, method_08C8BDE0, 0x08BEE27Cu);
}

GT_FUNCTION(0x08BF1FB4u, func_08BF1FB4, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8C248, 0x08BF1E94u);
}

GT_FUNCTION(0x08BF81FCu, func_08BF81FC, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8C6DC, 0x08BF80DCu);
}

GT_FUNCTION(0x08BFEF50u, register_void_member_2, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8CA88, 0x08BFEE30u);
}

GT_FUNCTION(0x08C00028u, register_member_3, Word, (Game &game, Ptr<Object_08808D54> object, u32 name, u32 second, u32 third)) {
    return pair_call_b(game, object, name, second, third, method_08C8CB7C, 0x08BFFF08u);
}

GT_FUNCTION(0x08C02EE0u, register_member_binding, Word, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CA68A4, u32 second, u32 third)) {
    return pair_call_b(game, destination, text_08CA68A4, second, third, method_08C8CDB8, 0x08C02DC0u);
}

GT_FUNCTION(0x08C03728u, func_08C03728, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8CDF8, 0x08C03608u);
}

GT_FUNCTION(0x08C04A84u, func_08C04A84, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8D1E0, 0x08C04964u);
}

GT_FUNCTION(0x08C06BE0u, func_08C06BE0, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8D384, 0x08C06AC0u);
}

GT_FUNCTION(0x08C06D5Cu, func_08C06D5C, Void, (Game &game, Ptr<Object_08808D54> self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8D38C, 0x08C06C3Cu);
}

GT_FUNCTION(0x08C082B8u, func_08C082B8, Word, (Game &game, Ptr<Object_08808D54> object, u32 name, u32 second, u32 third)) {
    return pair_call_b(game, object, name, second, third, method_08C8D528, 0x08C08198u);
}

GT_FUNCTION(0x08C09C00u, func_08C09C00, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8D6A8, 0x08C09AE0u);
}

GT_FUNCTION(0x08C09D7Cu, func_08C09D7C, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8D6B0, 0x08C09C5Cu);
}

GT_FUNCTION(0x08C0B958u, func_08C0B958, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8D9F4, 0x08C0B838u);
}

} // namespace gt::game
