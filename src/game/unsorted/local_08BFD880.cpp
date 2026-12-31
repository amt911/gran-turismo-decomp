// Functions that share the helpers of this file.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08C8E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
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

} // namespace

// func_XXXXXXXX (pair call B: the same with a3's pair as well.)
GT_FUNCTION(0x08BFD880u, register_member, Void, (Game &game, Ptr<Object_08808D54> object, u32 text_08CA57DC, u32 second, u32 third)) {
    pair_call_b(game, object, text_08CA57DC, second, third, method_08C8C948, 0x08BFD760u);
}

GT_FUNCTION(0x08BFF0CCu, register_member_2, Void, (Game &game, Ptr<Object_08808D54> object, u32 text_08CA5C70, u32 second, u32 third)) {
    pair_call_b(game, object, text_08CA5C70, second, third, method_08C8CA90, 0x08BFEFACu);
}

GT_FUNCTION(0x08C001A4u, register_void_member_3, Void, (Game &game, Ptr<Object_08808D54> object, u32 text_08CA6114, u32 second, u32 third)) {
    pair_call_b(game, object, text_08CA6114, second, third, method_08C8CB84, 0x08C00084u);
}

GT_FUNCTION(0x08C04D7Cu, func_08C04D7C, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8D1F0, 0x08C04C5Cu);
}

GT_FUNCTION(0x08C04EF8u, func_08C04EF8, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8D1F8, 0x08C04DD8u);
}

GT_FUNCTION(0x08C05158u, func_08C05158, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8D200, 0x08C05038u);
}

GT_FUNCTION(0x08C06ED8u, register_m_3, Void, (Game &game, Ptr<Object_08808D54> object, u32 text_08CA7440, u32 second, u32 third)) {
    pair_call_b(game, object, text_08CA7440, second, third, method_08C8D394, 0x08C06DB8u);
}

GT_FUNCTION(0x08C085B0u, func_08C085B0, Void, (Game &game, Ptr<Object_08808D54> object, u32 text_08CA76EC, u32 second, u32 third)) {
    pair_call_b(game, object, text_08CA76EC, second, third, method_08C8D538, 0x08C08490u);
}

GT_FUNCTION(0x08C0B7DCu, func_08C0B7DC, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8D9EC, 0x08C0B6BCu);
}

GT_FUNCTION(0x08C0F43Cu, register_composite_actor_bound_member, Void, (Game &game, Ptr<Object_08808D54> object, u32 text_08CA89CC, u32 second, u32 third)) {
    pair_call_b(game, object, text_08CA89CC, second, third, method_08C8DB8C, 0x08C0F31Cu);
}

GT_FUNCTION(0x08C0FA48u, register_composite_bound_member, Void, (Game &game, Ptr<Object_08808D54> object, u32 text_08CA8AA0, u32 second, u32 third)) {
    pair_call_b(game, object, text_08CA8AA0, second, third, method_08C8DC10, 0x08C0F928u);
}

GT_FUNCTION(0x08C12794u, func_08C12794, Void, (Game &game, Ptr<Object_08808D54> object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8DE80, 0x08C12674u);
}

GT_FUNCTION(0x08C12910u, register_holder_member, Void, (Game &game, Ptr<Object_08808D54> object, u32 text_08CA9174, u32 second, u32 third)) {
    pair_call_b(game, object, text_08CA9174, second, third, method_08C8DE88, 0x08C127F0u);
}

GT_FUNCTION(0x08C12A8Cu, func_08C12A8C, Void, (Game &game, Ptr<Object_08808D54> object, u32 text_08CA9158, u32 second, u32 third)) {
    pair_call_b(game, object, text_08CA9158, second, third, method_08C8DE90, 0x08C1296Cu);
}

GT_FUNCTION(0x08C14C48u, func_08C14C48, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8E158, 0x08C14B28u);
}

GT_FUNCTION(0x08C14DC4u, func_08C14DC4, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8E160, 0x08C14CA4u);
}

GT_FUNCTION(0x08C14F40u, func_08C14F40, Void, (Game &game, u32 object, u32 name, u32 second, u32 third)) {
    pair_call_b(game, object, name, second, third, method_08C8E168, 0x08C14E20u);
}

} // namespace gt::game
