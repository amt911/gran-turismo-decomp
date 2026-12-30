// Functions that share the helpers of this file.
#include "gt/globals/08CBE.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- holder constructors (twelve members) -------------------------------------------------------------------------
// a0 = self, a1 = text, a2 / a3 / t0 = three pairs. 0x08A69B3C(&temp, text) builds a temporary, 0x08A5BC20(0x2C, 4)
// allocates the holder and 0x08A98220(holder, &temp) initialises it; the vtable goes in word 0, a2[0] -> +0x14,
// a2[1] -> +0x18, a3[1] -> +0x20, a3[0] -> +0x1C, t0[1] -> +0x28, t0[0] -> +0x24. 0x08A69D68(&temp) finishes the
// temporary, 0x08A5D414(&slot, &temp) moves the holder into the caller's slot, 0x08A7C5C8(self, &slot) takes it and
// 0x08A5B9EC(&slot) releases it. The original's 0x08B867AC / zero test picks values that are both plain copies of a2's
// words (its third branch stores 0 where a2[1] is 0), so the stores below are the plain ones.
void make_holder(Game &game, u32 self, u32 text, u32 pair_value, u32 third, u32 fourth, u32 vtable, u32 upper = 0x00380000u) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    put(game, frame.at(0x10u), self);  // sw a0, 0x10(sp): reloaded into a0 for the last guest call
    const u32 temporary = frame.at(8u);  // s0 = sp + 8
    GT_LOCAL(Object_08A7C5C8_1, slot, 4u);       // s4 = sp + 4
    const u32 first = word(game, pair_value);
    const u32 second = word(game, pair_value + 4u);
    const u32 third_first = word(game, third);
    const u32 fourth_first = word(game, fourth);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_second = word(game, fourth + 4u);
    Symbol_from_text(game, temporary, text);
    const u32 object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, object, temporary);
               // lui a2 (relocated): a2 keeps this value from here on
              // v0 = s3 on every path before the finishing call
    ;     // v1 = a2 + 0x27AC
    put(game, object, vtable);
    put(game, object + 0x18u, second);
    put(game, object + 0x14u, first);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x28u, fourth_second);
    put(game, object + 0x24u, fourth_first);  // the delay slot of the finishing call
    Symbol_release(game, temporary);  // a1 = a2[0] (0x8C4) on every path
    local_0 = object;  // the delay slot of the next call
    func_08A5D414(game, &slot.value_holder, address_of(local_0));
    const u32 self_reloaded = word(game, frame.at(0x10u));  // lw a0, 0x10(sp) in the delay slot
    call_method_with_resolved_value(game, self_reloaded, &slot);
    gt_core_holder_destroy(game, &slot.value_holder);
}

} // namespace

GT_FUNCTION(0x08B8C838u, construct_member_holder, Void, (Game &game, u32 self, u32 text, Ptr<Object_08B8C838_2> pair_value, Ptr<Object_08B8C838_3> third, Ptr<Object_08B8C838_4> fourth)) {
    make_holder(game, self, text, pair_value, third, fourth, methods_08CBE938, 0x08B80000u);
}

} // namespace gt::game
