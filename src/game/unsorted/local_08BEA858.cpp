// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Bound-call node constructor (0x08BF3848 / 0x08BEA858 / 0x08C06C3C, the family of hot batch 161): a0 = out,
// text = text, a2 / a3 / t0 = three two-word pairs. 0x08A69B3C(stack + 8, text) builds a temporary, 0x08A5BC20(0x2C, 4)
// allocates the node and 0x08A98220(node, temporary) initialises it; the vtable goes in word 0 and the pairs at
// +0x14/+0x18, +0x1C/+0x20, +0x24/+0x28. The original tests the first pair against 0x08B867AC / 0 and stores the same
// words on every path. 0x08A69D68(temporary, pair[0]), the node into the stack word, 0x08A5D414(&slot, &node),
// 0x08A7C5C8(out, &slot) and 0x08A5B9EC(&slot) finish it.
void bound_node(Game &game, u32 self, u32 text, u32 pair_value, u32 third, u32 fourth, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    const u32 first_word = word(game, pair_value);
    const u32 second_word = word(game, pair_value + 4u);
    const u32 third_first = word(game, third);
    const u32 fourth_first = word(game, fourth);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_second = word(game, fourth + 4u);
    Symbol_from_text(game, &local_8, text);
    const u32 node = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, node, address_of(local_8));
    put(game, node, vtable);
    put(game, node + 0x18u, second_word);
    put(game, node + 0x14u, first_word);
    put(game, node + 0x20u, third_second);
    put(game, node + 0x1Cu, third_first);
    put(game, node + 0x28u, fourth_second);
    put(game, node + 0x24u, fourth_first);
    Symbol_release(game, &local_8.symbol);
    local_0 = node;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, self, &local_4);
    gt_core_holder_destroy(game, &local_4.value_holder);
}

} // namespace

GT_FUNCTION(0x08BEA858u, func_08BEA858, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, Ptr<Object_08BEA858_2> pair_value, Ptr<Object_08BEA858_3> third, Ptr<Object_08BEA858_4> fourth)) {
    bound_node(game, self, text, pair_value, third, fourth, methods_08CCDC90);
}

} // namespace gt::game
