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

// Only this holder reloads a0 from its frame: the original keeps self at sp+0x10 (sw a0, 0x10(sp)) and loads it back
// before 0x08A7C5C8, because 0x08A69B3C / 0x08A98220 / 0x08A69D68 get &temp (sp+8) and may write past it. The C keeps
// self in the frame too, so the reload sees what the original sees.
void make_holder_self_reload(Game &game, u32 self, u32 text, u32 pair_value, u32 third, u32 fourth, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    put(game, frame.at(0x10u), self);  // sw a0, 0x10(sp)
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
    put(game, object, vtable);
    put(game, object + 0x14u, first);
    put(game, object + 0x18u, second);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x28u, fourth_second);
    put(game, object + 0x24u, fourth_first);  // the delay slot of the finishing call
    Symbol_release(game, temporary);
    local_0 = object;  // sw s1, 0(sp), the delay slot of 0x08A5D414's jal
    func_08A5D414(game, &slot.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, word(game, frame.at(0x10u)), &slot);  // lw a0, 0x10(sp)
    gt_core_holder_destroy(game, &slot.value_holder);
}

} // namespace

GT_FUNCTION(0x08C08314u, func_08C08314, Void, (Game &game, u32 self, u32 text, Ptr<Object_08C08314_2> pair_value, Ptr<Object_08C08314_3> third, Ptr<Object_08C08314_4> fourth)) {
    make_holder_self_reload(game, self, text, pair_value, third, fourth, methods_08CCF820);
}

} // namespace gt::game
