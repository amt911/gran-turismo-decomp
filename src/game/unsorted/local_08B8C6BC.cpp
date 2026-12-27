// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// bound_node(out, _, first, second, third) with the member's vtable: the same bound-call node as batch 104's
// func_08BF3EA4 (its template, named there). func_08A69B3C(sp + 8); a 0x2C-byte object from func_08A5BC20(0x2C, 4)
// initialised by func_08A98220(object, sp + 8) gets the vtable and the three two-word pairs first / second / third at
// +0x14 / +0x1C / +0x24; func_08A69D68(sp + 8) releases the temporary; the object goes into a counted pointer on the
// stack (func_08A5D414), func_08A7C5C8(out, pointer) takes it and func_08A5B9EC releases the pointer (its v0 back).
// The original tests first[0] against 0x08B867AC and first[1] against 0 on the way, and stores the same two words on
// every path.
u32 bound_node_u32(Game &game, u32 a0, u32 a1, u32 first, u32 second, u32 third, u32 vtable) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), a0);
    const u32 f0 = word(game, first);
    const u32 f1 = word(game, first + 4u);
    const u32 s0 = word(game, second);
    const u32 t0 = word(game, third);
    const u32 s1 = word(game, second + 4u);
    const u32 t1 = word(game, third + 4u);
    func_08A69B3C(game, frame.at(8u), a1);
    const u32 object = func_08A5BC20(game, 0x2Cu, 4u);
    func_08A98220(game, object, frame.at(8u));
    put(game, object, vtable);
    put(game, object + 0x18u, f1);
    put(game, object + 0x14u, f0);
    put(game, object + 0x20u, s1);
    put(game, object + 0x1Cu, s0);
    put(game, object + 0x28u, t1);
    put(game, object + 0x24u, t0);
    func_08A69D68(game, frame.at(8u));
    put(game, frame.at(0u), object);
    func_08A5D414(game, frame.at(4u), frame.at(0u));
    func_08A7C5C8(game, word(game, frame.at(0x10u)), frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(4u));
}

// bound_node(out, _, first, second, third) with the member's vtable: the same bound-call node as batch 104's
// func_08BF3EA4 (its template, named there). func_08A69B3C(sp + 8); a 0x2C-byte object from func_08A5BC20(0x2C, 4)
// initialised by func_08A98220(object, sp + 8) gets the vtable and the three two-word pairs first / second / third at
// +0x14 / +0x1C / +0x24; func_08A69D68(sp + 8) releases the temporary; the object goes into a counted pointer on the
// stack (func_08A5D414), func_08A7C5C8(out, pointer) takes it and func_08A5B9EC releases the pointer (its v0 back).
// The original tests first[0] against 0x08B867AC and first[1] against 0 on the way, and stores the same two words on
// every path.
void bound_node_void(Game &game, u32 a0, u32 a1, u32 first, u32 second, u32 third, u32 vtable) {
    Frame frame(game, 0x50u);
    put(game, frame.at(0x10u), a0);
    const u32 f0 = word(game, first);
    const u32 f1 = word(game, first + 4u);
    const u32 s0 = word(game, second);
    const u32 t0 = word(game, third);
    const u32 s1 = word(game, second + 4u);
    const u32 t1 = word(game, third + 4u);
    func_08A69B3C(game, frame.at(8u), a1);
    const u32 object = func_08A5BC20(game, 0x2Cu, 4u);
    func_08A98220(game, object, frame.at(8u));
    put(game, object, vtable);
    put(game, object + 0x18u, f1);
    put(game, object + 0x14u, f0);
    put(game, object + 0x20u, s1);
    put(game, object + 0x1Cu, s0);
    put(game, object + 0x28u, t1);
    put(game, object + 0x24u, t0);
    func_08A69D68(game, frame.at(8u));
    put(game, frame.at(0u), object);
    func_08A5D414(game, frame.at(4u), frame.at(0u));
    func_08A7C5C8(game, word(game, frame.at(0x10u)), frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));
}

} // namespace

// Template of its family (a pending member; the other members are the batch 161 rows below).
GT_FUNCTION(0x08B8C6BCu, func_08B8C6BC, Word, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, a0, a1, first, second, third, 0x08CBE9C8u);
}

GT_FUNCTION(0x08BEA0C8u, func_08BEA0C8, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCDCD8u);
}

GT_FUNCTION(0x08BEA3C0u, func_08BEA3C0, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCDB70u);
}

GT_FUNCTION(0x08BEAA6Cu, func_08BEAA6C, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCDB28u);
}

GT_FUNCTION(0x08BEE27Cu, func_08BEE27C, Word, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, a0, a1, first, second, third, 0x08CCE0B0u);
}

GT_FUNCTION(0x08BEFF44u, func_08BEFF44, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCE258u);
}

GT_FUNCTION(0x08BF00C0u, func_08BF00C0, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCE1C8u);
}

GT_FUNCTION(0x08BF1B9Cu, func_08BF1B9C, Word, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, a0, a1, first, second, third, 0x08CCE450u);
}

GT_FUNCTION(0x08BF1D18u, func_08BF1D18, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCE408u);
}

GT_FUNCTION(0x08BF1E94u, func_08BF1E94, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCE330u);
}

GT_FUNCTION(0x08BF2010u, func_08BF2010, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCE2E8u);
}

GT_FUNCTION(0x08BF43B0u, func_08BF43B0, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCE698u);
}

GT_FUNCTION(0x08BF5CF0u, func_08BF5CF0, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCE880u);
}

GT_FUNCTION(0x08BF7F60u, func_08BF7F60, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCE958u);
}

GT_FUNCTION(0x08BF80DCu, func_08BF80DC, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCE8C8u);
}

GT_FUNCTION(0x08BFAF4Cu, func_08BFAF4C, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCEC90u);
}

GT_FUNCTION(0x08BFB0C8u, func_08BFB0C8, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCEC00u);
}

GT_FUNCTION(0x08BFB244u, func_08BFB244, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCEBB8u);
}

GT_FUNCTION(0x08BFB3C0u, func_08BFB3C0, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCEB70u);
}

GT_FUNCTION(0x08BFD5E4u, func_08BFD5E4, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCEE38u);
}

GT_FUNCTION(0x08BFEE30u, func_08BFEE30, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCEF68u);
}

GT_FUNCTION(0x08BFFF08u, func_08BFFF08, Word, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, a0, a1, first, second, third, 0x08CCF0C8u);
}

GT_FUNCTION(0x08C00084u, func_08C00084, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF080u);
}

GT_FUNCTION(0x08C02DC0u, func_08C02DC0, Word, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, a0, a1, first, second, third, 0x08CCF3F8u);
}

GT_FUNCTION(0x08C02F3Cu, func_08C02F3C, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF3B0u);
}

GT_FUNCTION(0x08C030B8u, func_08C030B8, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF368u);
}

GT_FUNCTION(0x08C03608u, func_08C03608, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF2D8u);
}

GT_FUNCTION(0x08C04964u, func_08C04964, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF580u);
}

GT_FUNCTION(0x08C04AE0u, func_08C04AE0, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF538u);
}

GT_FUNCTION(0x08C04DD8u, func_08C04DD8, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF460u);
}

GT_FUNCTION(0x08C06AC0u, func_08C06AC0, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF6E8u);
}

GT_FUNCTION(0x08C06DB8u, func_08C06DB8, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF658u);
}

GT_FUNCTION(0x08C08198u, func_08C08198, Word, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, a0, a1, first, second, third, 0x08CCF868u);
}

GT_FUNCTION(0x08C08490u, func_08C08490, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF7D8u);
}

GT_FUNCTION(0x08C09964u, func_08C09964, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF9A0u);
}

GT_FUNCTION(0x08C09AE0u, func_08C09AE0, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCF958u);
}

GT_FUNCTION(0x08C0B838u, func_08C0B838, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCFBB8u);
}

GT_FUNCTION(0x08C102A8u, func_08C102A8, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CCFEF8u);
}

GT_FUNCTION(0x08C12674u, func_08C12674, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CD0158u);
}

GT_FUNCTION(0x08C1296Cu, func_08C1296C, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CD0080u);
}

GT_FUNCTION(0x08C14CA4u, func_08C14CA4, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CD0308u);
}

GT_FUNCTION(0x08C14E20u, func_08C14E20, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CD02C0u);
}

GT_FUNCTION(0x08C1DB8Cu, func_08C1DB8C, Word, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, a0, a1, first, second, third, 0x08CD1F68u);
}

GT_FUNCTION(0x08C1E9A0u, func_08C1E9A0, Word, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    return bound_node_u32(game, a0, a1, first, second, third, 0x08CD22D0u);
}

GT_FUNCTION(0x08C2CA48u, func_08C2CA48, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CD4418u);
}

GT_FUNCTION(0x08C36E64u, func_08C36E64, Void, (Game &game, u32 a0, Ptr<u8> a1, u32 first, u32 second, u32 third)) {
    bound_node_void(game, a0, a1, first, second, third, 0x08CD5648u);
}

} // namespace gt::game
