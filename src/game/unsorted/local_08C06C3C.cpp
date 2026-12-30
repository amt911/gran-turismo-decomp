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

// func_08C06C3C only: make_holder with the registers the asm leaves set, and the entry a0 spilled at sp + 0x10 and
// reloaded for the 0x08A7C5C8 call. Asm: `lw fp, 0(t0)` (fp is the fourth pair's first word, not sp), s2 = first word of
// a2, s4 = sp + 4 (the slot), s6 = word(t0 + 4), `sw a0, 0x10(sp)` before the first call and `lw a0, 0x10(sp)` before 0x08A7C5C8.
void make_holder_spilled(Game &game, u32 self, u32 text, u32 pair_value, u32 third, u32 fourth, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 temp = frame.at(0x8u);
    GT_LOCAL(Object_08A7C5C8_1, slot, 4u);
    const u32 first = word(game, pair_value);
    const u32 second = word(game, pair_value + 4u);
    const u32 third_first = word(game, third);
    const u32 fourth_first = word(game, fourth);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_second = word(game, fourth + 4u);
    put(game, frame.at(0x10u), self);
    Symbol_from_text(game, temp, text);
    const u32 object = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, object, temp);
    put(game, object, vtable);
    put(game, object + 0x14u, first);
    put(game, object + 0x18u, second);
    put(game, object + 0x20u, third_second);
    put(game, object + 0x1Cu, third_first);
    put(game, object + 0x28u, fourth_second);
    put(game, object + 0x24u, fourth_first);
    Symbol_release(game, temp);
    local_0 = object;
    func_08A5D414(game, &slot.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, word(game, frame.at(0x10u)), &slot);
    gt_core_holder_destroy(game, &slot.value_holder);
}

} // namespace

GT_FUNCTION(0x08C06C3Cu, func_08C06C3C, Void, (Game &game, u32 self, u32 text, Ptr<Object_08C06C3C_2> pair_value, Ptr<Object_08C06C3C_3> third, Ptr<Object_08C06C3C_4> fourth)) {
    make_holder_spilled(game, self, text, pair_value, third, fourth, methods_08CCF6A0);
}

} // namespace gt::game
