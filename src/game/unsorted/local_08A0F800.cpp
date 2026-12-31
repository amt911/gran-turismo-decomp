// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08A0.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (target & ~mask) | ((value << position) & mask);
}

} // namespace

// 0x08A0F800 (a0 = self, a1 = holder): 0x08B20920(frame, 0x08C8E004); v0 = 0x08B20A54(frame, *holder, 0);
// self+0x60 gets v0's low four bits inserted at bit 24.
GT_FUNCTION(0x08A0F800u, mActor_set_focus_leave_action_name, Word, (Game &game, Ptr<mActor> self, Ptr<Object_08A0F800_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, local_0, 0u);
    set_entries_and_count_2(game, &local_0, data_focus_action_names);
    const u32 value = get_value_or_default(game, pointer_cast<Object_08B209C4>(&local_0), holder->action_name, 0u);
    self->flags = insert_bits(self->flags, value, 24u, 4u);
    return value;
}

} // namespace gt::game
