// Functions that share the helpers of this file.
#include "gt/globals/08CCF.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The holder constructor of 0x08C04C5C. The register state at its `jal 0x08A69D68` is the original's: a1 = first (the
// `addu a1, s2` before the branch; every path leaves a1 = first), v0 = second (every path ends with v0 = s3), a2 = 0x08B80000
// and v1 = 0x08B867AC (the `lui`/`addiu` pair at 0x08CD0-0x08CDC). The store of the object to sp+0 is the delay slot of the
// `jal 0x08A5D414`, so it runs after the 0x08A69D68 call, not before it.
void make_holder_08C04C5C(Game &game, u32 self, u32 text, u32 pair_value, u32 third, u32 fourth, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 temporary = frame.at(8u);  // s0 = sp + 8
    GT_LOCAL(Object_08A7C5C8_1, slot, 4u);       // s4 = sp + 4
    put(game, frame.at(0x10u), self);  // spilled to sp + 0x10 before the loads, reloaded below
    const u32 first = word(game, pair_value);
    const u32 second = word(game, pair_value + 4u);
    const u32 third_first = word(game, third);
    const u32 fourth_first = word(game, fourth);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_second = word(game, fourth + 4u);
    Symbol_from_text(game, temporary, text);
    const u32 object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, object, temporary);
    put(game, object, vtable);
    put(game, object + 0x14u, first);
    put(game, object + 0x18u, second);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x28u, fourth_second);
    put(game, object + 0x24u, fourth_first);  // the delay slot of the finishing call
                        // v0 = s3 on every path
    ;               // v1
                   // a2 (lui)
    Symbol_release(game, temporary);
    local_0 = object;  // the delay slot of the `jal 0x08A5D414`
    func_08A5D414(game, &slot.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, word(game, frame.at(0x10u)), &slot);  // a0 reloaded from the stack
    gt_core_holder_destroy(game, &slot.value_holder);
}

} // namespace

GT_FUNCTION(0x08C04C5Cu, create_bound_holder, Void, (Game &game, u32 self, u32 text, Ptr<Object_08C04C5C_2> pair_value, Ptr<Object_08C04C5C_3> third, Ptr<Object_08C04C5C_4> fourth)) {
    make_holder_08C04C5C(game, self, text, pair_value, third, fourth, methods_08CCF4F0);
}

} // namespace gt::game
