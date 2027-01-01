// Functions that share the helpers of this file.
#include "gt/types/08C4.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 entry_index(Game &game, u32 self, u32 value) {
    const u32 base = word(game, word(game, self + 4u));
    const s32 difference = static_cast<s32>(value - base) >> 4;
    const u32 product = static_cast<u32>(difference) * 0xEEEEEEEFu;
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(product)));
}

} // namespace

// 0x08C48EC4 (a0 = self, a1 = a 16-byte record, a2 = a member record): copies the record onto the frame; a null word at
// +0xC of the member record goes to 0x08C48CDC, an equal word at +8 returns as-is, and otherwise the member's words at
// +0xC and +8 are removed from the table at word(self+4) through 0x08C46DAC (the second one as a tail call).
GT_FUNCTION(0x08C48EC4u, remove_member_from_node_table, Void, (Game &game, Ptr<Object_08C48CDC> self, Ptr<Object_08C48EC4_1> record, Ptr<Object_08C48CDC_2> member)) {
    Ptr<Object_08C46DA4> slot = 0u;
    u32 index = 0xFFFFFFFFu;
    {
        GT_FRAME(0x20u);
        const u32 zero = record->zero_value;
        const u32 one = record->one_value;
        const u32 two = record->two_value;
        const u32 three = record->three_value;
        put(game, frame.at(0), zero);
        put(game, frame.at(4), one);
        put(game, frame.at(0xCu), three);
        put(game, frame.at(8), two);
        slot = member->fC;
        if (slot == 0u) {
            func_08C48CDC(game, self, frame.at(0), member);
            return;
        }
        const u32 first = member->f8;
          // 08C48F14: the asm leaves word(a2+8) in v0 (a callee that skips v0 answers it)
        if (first == two) {
            return;
        }
        const Ptr<Object_08C46DA4> member_slot = self->member_slot;
        u32 member_index = 0xFFFFFFFFu;
        if (member_slot != 0u) {
            if (two != 0u) {
                  // the multiply constant the asm leaves in v0
                member_index = entry_index(game, self, two);
            }
            forward_with_short_argument(game, member_slot, member_index, self);
            slot = member->fC;
        }
        const u32 at = self->index;
        if (at != 0u) {
            index = entry_index(game, self, at);
        }
    }
    forward_with_short_argument(game, slot, index, self, self);
}

} // namespace gt::game
