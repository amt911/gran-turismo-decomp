// Functions that share the helpers of this file.
#include "gt/globals/08CCE.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// --- holder constructors (3 functions) ------------------------------------------------------------------------------------
// a0 = self, a1 = text, a2 = a pair of words, a3 / t0 = two more pairs. 0x08A5BC20(0x2C, 4) allocates the holder,
// 0x08A98220(holder, &temp) initialises it, the vtable goes in word 0, a2[0] -> +0x14, a2[1] -> +0x18, a3[1] -> +0x20,
// a3[0] -> +0x1C, t0[1] -> +0x28, t0[0] -> +0x24; 0x08A69D68(&temp) finishes the temporary, the holder is stored into the
// caller's slot (a stack word) by 0x08A5D414(&slot, &temp), 0x08A7C5C8(self, &slot) takes it and 0x08A5B9EC(&slot) releases
// it. Before 0x08A69D68 the asm leaves a1 = a2[0], a2 = 0x08B80000, v1 = 0x08B867AC and v0 = a2[1].
void make_holder(Game &game, u32 self, u32 text, u32 pair_value, u32 third, u32 fourth, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 temp = frame.at(0x8u);
    GT_LOCAL(Object_08A7C5C8_1, slot, 4u);
    put(game, frame.at(0x10u), self);  // the asm spills a0 here and reloads it for the last call
    const u32 first = word(game, pair_value);
    const u32 second = word(game, pair_value + 4u);
    const u32 third_first = word(game, third);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_first = word(game, fourth);
    const u32 fourth_second = word(game, fourth + 4u);
    Symbol_from_text(game, temp, text);
    const u32 object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, object, temp);
    put(game, object, vtable);
    put(game, object + 0x14u, first);
    put(game, object + 0x18u, second);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x24u, fourth_first);
    put(game, object + 0x28u, fourth_second);
            // a1 = s2 (set by the asm before the branch, read by the callee)
      // a2 = the lui half of 0x08B867AC
    ;  // v1 = a2 + 0x27AC
           // v0 = s3 on every path of the branch
    Symbol_release(game, temp);
    local_0 = object;
    func_08A5D414(game, &slot.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, word(game, frame.at(0x10u)), &slot);
    gt_core_holder_destroy(game, &slot.value_holder);
}

} // namespace

// --- holder wrappers ---------------------------------------------------------------------------------------------------------
GT_FUNCTION(0x08BFEFACu, make_member_holder_2, Void, (Game &game, u32 self, u32 text, Ptr<Object_08BFEFAC_2> pair_value, Ptr<Object_08BFEFAC_3> third, Ptr<Object_08BFEFAC_4> fourth)) {
    make_holder(game, self, text, pair_value, third, fourth, methods_08CCEF20);
}

} // namespace gt::game
