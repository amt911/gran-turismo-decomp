// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The holder constructors: 0x08A69B3C(&temp, text); object = 0x08A5BC20(0x2C, 4); 0x08A98220(object, &temp); word 0 is the
// vtable, +0x14 = a2[0], +0x18 = a2[1], +0x1C/+0x20 = a3[0]/a3[1], +0x24/+0x28 = t0[0]/t0[1]; 0x08A69D68(&temp, a2[0]) finishes
// the temporary; the object goes to a stack slot (0x08A5D414), 0x08A7C5C8(self, &slot) takes it, 0x08A5B9EC(&slot) releases it.
u32 make_holder(Game &game, u32 self, u32 text, u32 pair_value, u32 third, u32 fourth, u32 vtable) {
    Frame frame(game, 0x50u);
    const u32 temp = frame.at(0x8u);
    const u32 slot = frame.at(0x4u);
    const u32 first = word(game, pair_value);
    const u32 second = word(game, pair_value + 4u);
    const u32 third_first = word(game, third);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_first = word(game, fourth);
    const u32 fourth_second = word(game, fourth + 4u);
    func_08A69B3C(game, temp, text);
    const u32 object = func_08A5BC20(game, 0x2Cu, 4u);
    func_08A98220(game, object, temp);
    put(game, object, vtable);
    put(game, object + 0x14u, first);
    put(game, object + 0x18u, second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x24u, fourth_first);
    put(game, object + 0x28u, fourth_second);
    func_08A69D68(game, temp);
    put(game, frame.at(0u), object);
    func_08A5D414(game, slot, frame.at(0u));
    func_08A7C5C8(game, self, slot);
    return gt_core_holder_destroy(game, slot);
}

// The holder constructors: 0x08A69B3C(&temp, text); object = 0x08A5BC20(0x2C, 4); 0x08A98220(object, &temp); word 0 is the
// vtable, +0x14 = a2[0], +0x18 = a2[1], +0x1C/+0x20 = a3[0]/a3[1], +0x24/+0x28 = t0[0]/t0[1]; 0x08A69D68(&temp, a2[0]) finishes
// the temporary; the object goes to a stack slot (0x08A5D414), 0x08A7C5C8(self, &slot) takes it, 0x08A5B9EC(&slot) releases it.
void make_holder_void(Game &game, u32 self, u32 text, u32 pair_value, u32 third, u32 fourth, u32 vtable) {
    Frame frame(game, 0x50u);
    const u32 temp = frame.at(0x8u);
    const u32 slot = frame.at(0x4u);
    const u32 first = word(game, pair_value);
    const u32 second = word(game, pair_value + 4u);
    const u32 third_first = word(game, third);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_first = word(game, fourth);
    const u32 fourth_second = word(game, fourth + 4u);
    func_08A69B3C(game, temp, text);
    const u32 object = func_08A5BC20(game, 0x2Cu, 4u);
    func_08A98220(game, object, temp);
    put(game, object, vtable);
    put(game, object + 0x14u, first);
    put(game, object + 0x18u, second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x24u, fourth_first);
    put(game, object + 0x28u, fourth_second);
    func_08A69D68(game, temp);
    put(game, frame.at(0u), object);
    func_08A5D414(game, slot, frame.at(0u));
    func_08A7C5C8(game, self, slot);
    gt_core_holder_destroy(game, slot);
}

} // namespace

GT_FUNCTION(0x08C127F0u, func_08C127F0, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u8> text, u32 pair_value, u32 third, u32 fourth)) {
    make_holder_void(game, self, text, pair_value, third, fourth, 0x08CD0110u);
}

GT_FUNCTION(0x08C14B28u, func_08C14B28, Void, (Game &game, Ptr<Object_08808D54> self, Ptr<u8> text, u32 pair_value, u32 third, u32 fourth)) {
    make_holder_void(game, self, text, pair_value, third, fourth, 0x08CD0350u);
}

GT_FUNCTION(0x08C29EE4u, func_08C29EE4, Word, (Game &game, Ptr<Object_08808D54> self, Ptr<u8> text, Ptr<Object_08C29EE4_2> pair_value, Ptr<Object_08C29EE4_3> third, Ptr<Object_08C29EE4_4> fourth)) {
    return make_holder(game, self, text, pair_value, third, fourth, 0x08CD4228u);
}

} // namespace gt::game
