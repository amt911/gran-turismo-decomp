// Functions that share the helpers of this file.
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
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
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A69B3C, temp, 8u);
    GT_LOCAL(Object_08A7C5C8_1, slot, 4u);
    const u32 first = word(game, pair_value);
    const u32 second = word(game, pair_value + 4u);
    const u32 third_first = word(game, third);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_first = word(game, fourth);
    const u32 fourth_second = word(game, fourth + 4u);
    Symbol_from_text(game, &temp, text);
    const u32 object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, object, address_of(temp));
    put(game, object, vtable);
    put(game, object + 0x14u, first);
    put(game, object + 0x18u, second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x24u, fourth_first);
    put(game, object + 0x28u, fourth_second);
    Symbol_release(game, &temp.symbol);
    local_0 = object;
    func_08A5D414(game, &slot.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, self, &slot);
    return gt_core_holder_destroy(game, &slot.value_holder);
}

// The holder constructors: 0x08A69B3C(&temp, text); object = 0x08A5BC20(0x2C, 4); 0x08A98220(object, &temp); word 0 is the
// vtable, +0x14 = a2[0], +0x18 = a2[1], +0x1C/+0x20 = a3[0]/a3[1], +0x24/+0x28 = t0[0]/t0[1]; 0x08A69D68(&temp, a2[0]) finishes
// the temporary; the object goes to a stack slot (0x08A5D414), 0x08A7C5C8(self, &slot) takes it, 0x08A5B9EC(&slot) releases it.
void make_holder_void(Game &game, u32 self, u32 text, u32 pair_value, u32 third, u32 fourth, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A69B3C, temp, 8u);
    GT_LOCAL(Object_08A7C5C8_1, slot, 4u);
    const u32 first = word(game, pair_value);
    const u32 second = word(game, pair_value + 4u);
    const u32 third_first = word(game, third);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_first = word(game, fourth);
    const u32 fourth_second = word(game, fourth + 4u);
    Symbol_from_text(game, &temp, text);
    const u32 object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, object, address_of(temp));
    put(game, object, vtable);
    put(game, object + 0x14u, first);
    put(game, object + 0x18u, second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x24u, fourth_first);
    put(game, object + 0x28u, fourth_second);
    Symbol_release(game, &temp.symbol);
    local_0 = object;
    func_08A5D414(game, &slot.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, self, &slot);
    gt_core_holder_destroy(game, &slot.value_holder);
}

} // namespace

GT_FUNCTION(0x08C127F0u, construct_holder_node, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, u32 pair_value, u32 third, u32 fourth)) {
    make_holder_void(game, self, text, pair_value, third, fourth, methods_08CD0110);
}

GT_FUNCTION(0x08C14B28u, make_void_holder, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, u32 pair_value, u32 third, u32 fourth)) {
    make_holder_void(game, self, text, pair_value, third, fourth, methods_08CD0350);
}

GT_FUNCTION(0x08C29EE4u, make_bound_holder, Word, (Game &game, Ptr<Object_08808D54> self, u32 text, Ptr<Object_08C29EE4_2> pair_value, Ptr<Object_08C29EE4_3> third, Ptr<Object_08C29EE4_4> fourth)) {
    return make_holder(game, self, text, pair_value, third, fourth, methods_08CD4228);
}

} // namespace gt::game
