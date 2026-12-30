// Functions that share the helpers of this file.
#include "gt/globals/08C88.hpp"
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08C8C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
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
GT_FUNCTION(0x08B8C7DCu, register_paired_member, Word, (Game &game, Ptr<Object_08808D54> destination, u32 text_08C9B5F4, u32 second, u32 third)) {
    return pair_call_b(game, destination, text_08C9B5F4, second, third, method_08C880AC, 0x08B8C6BCu);
}

GT_FUNCTION(0x08B8C958u, register_paired_member_2, Void, (Game &game, Ptr<Object_08808D54> destination, u32 text_08C9B5EC, u32 second, u32 third)) {
    pair_call_b_void(game, destination, text_08C9B5EC, second, third, method_08C880B4, 0x08B8C838u);
}

GT_FUNCTION(0x08BEA4E0u, func_08BEA4E0, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8B89C, 0x08BEA3C0u);
}

GT_FUNCTION(0x08BF0064u, register_void_member_pair, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8C118, 0x08BEFF44u);
}

GT_FUNCTION(0x08BF01E0u, register_void_member_pair_2, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8C120, 0x08BF00C0u);
}

GT_FUNCTION(0x08BF1CBCu, func_08BF1CBC, Word, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CA42F4, u32 second, u32 third)) {
    return pair_call_b(game, destination, text_08CA42F4, second, third, method_08C8C238, 0x08BF1B9Cu);
}

GT_FUNCTION(0x08BF2130u, func_08BF2130, Void, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CA4300, u32 second, u32 third)) {
    pair_call_b_void(game, destination, text_08CA4300, second, third, method_08C8C250, 0x08BF2010u);
}

GT_FUNCTION(0x08BF3FC4u, func_08BF3FC4, Word, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CA4778, u32 second, u32 third)) {
    return pair_call_b(game, destination, text_08CA4778, second, third, method_08C8C43C, 0x08BF3EA4u);
}

GT_FUNCTION(0x08BF44D0u, register_scale_bar_member, Void, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CA48AC, u32 second, u32 third)) {
    pair_call_b_void(game, destination, text_08CA48AC, second, third, method_08C8C4CC, 0x08BF43B0u);
}

GT_FUNCTION(0x08BF5F8Cu, func_08BF5F8C, Void, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CA4C38, u32 second, u32 third)) {
    pair_call_b_void(game, destination, text_08CA4C38, second, third, method_08C8C610, 0x08BF5E6Cu);
}

GT_FUNCTION(0x08BF6108u, func_08BF6108, Void, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CA4C28, u32 second, u32 third)) {
    pair_call_b_void(game, destination, text_08CA4C28, second, third, method_08C8C618, 0x08BF5FE8u);
}

GT_FUNCTION(0x08BFB1E8u, func_08BFB1E8, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8C7A0, 0x08BFB0C8u);
}

GT_FUNCTION(0x08BFB364u, func_08BFB364, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8C7A8, 0x08BFB244u);
}

GT_FUNCTION(0x08BFB4E0u, func_08BFB4E0, Void, (Game &game, u32 self, u32 name, u32 second, u32 third)) {
    pair_call_b_void(game, self, name, second, third, method_08C8C7B0, 0x08BFB3C0u);
}

GT_FUNCTION(0x08BFD704u, register_void_member, Void, (Game &game, Ptr<Object_08808D54> destination, u32 text_08CA57E8, u32 second, u32 third)) {
    pair_call_b_void(game, destination, text_08CA57E8, second, third, method_08C8C940, 0x08BFD5E4u);
}

} // namespace gt::game
