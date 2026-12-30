// Functions that share the helpers of this file.
#include "gt/globals/08CD7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08AFBB50 and 0x08AFBC0C (a0 = this, a1..a3, count..t2 passed on): vtable 0x08CD78F8, 0x08CD7954 at +0xD4, zeros at
// +0xD8 / +0xDC; 0x08AFB4E8(this), 0x08AFB4B4(sp) and 0x08AFB0F8(sp) run, then 0x08AFA88C(this, a1, a2, value, count, extra1, extra2).
u32 draft_08AFB_group(Game &game, u32 self, u32 a1, u32 a2, u32 value, u32 count, u32 extra1, u32 extra2) {
    GT_FRAME(0x100u);
    GT_LOCAL(Object_08AFA5C0, local_0, 0u);
    Class_08CD77F0_construct_2(game, self);
    put(game, self, methods_08CD78F8);
    put(game, self + 0xD4u, methods_08CD7954);
    put(game, self + 0xD8u, 0u);
    put(game, self + 0xDCu, 0u);
    Class_08CD77F0_construct(game, &local_0);
    Class_08CD77F0_destroy(game, &local_0);
    return start_query_2(game, self, a1, a2, value, count, extra1, extra2);
}

} // namespace

GT_FUNCTION(0x08AFBB50u, func_08AFBB50, Word, (Game &game, Ptr<Object_08AFA88C> self, u32 a1, u32 a2, u32 value, u32 count, u32 extra1, u32 extra2)) {
    return draft_08AFB_group(game, self, a1, a2, value, count, extra1, extra2);
}

GT_FUNCTION(0x08AFBC0Cu, func_08AFBC0C, Word, (Game &game, Ptr<Object_08AFA88C> self, u32 a1, u32 a2, u32 value, u32 count, u32 extra1, u32 extra2)) {
    return draft_08AFB_group(game, self, a1, a2, value, count, extra1, extra2);
}

} // namespace gt::game
