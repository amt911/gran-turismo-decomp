// Functions that share the helpers of this file.
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 entry_index(Runtime &rt, u32 self, u32 value) {
    const u32 base = word(rt, word(rt, self + 4u));
    const s32 difference = static_cast<s32>(value - base) >> 4;
    const u32 product = static_cast<u32>(difference) * 0xEEEEEEEFu;
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(product)));
}

} // namespace

// 0x08C48EC4 (a0 = self, a1 = a 16-byte record, a2 = a member record): copies the record onto the frame; a null word at
// +0xC of the member record goes to 0x08C48CDC, an equal word at +8 returns as-is, and otherwise the member's words at
// +0xC and +8 are removed from the table at word(self+4) through 0x08C46DAC (the second one as a tail call).
GT_FUNCTION(0x08C48EC4u, func_08C48EC4, Void, (Game &game, u32 self, u32 record, u32 member)) {
    u32 slot = 0u;
    u32 index = 0xFFFFFFFFu;
    {
        Frame frame(game, 0x20u);
        const u32 zero = word(game, record);
        const u32 one = word(game, record + 4u);
        const u32 two = word(game, record + 8u);
        const u32 three = word(game, record + 0xCu);
        put(game, frame.at(0), zero);
        put(game, frame.at(4), one);
        put(game, frame.at(0xCu), three);
        put(game, frame.at(8), two);
        slot = word(game, member + 0xCu);
        if (slot == 0u) {
            func_08C48CDC(game, self, frame.at(0), member);
            return;
        }
        const u32 first = word(game, member + 8u);
          // 08C48F14: the asm leaves word(a2+8) in v0 (a callee that skips v0 answers it)
        if (first == two) {
            return;
        }
        const u32 member_slot = word(game, self + 0xCu);
        u32 member_index = 0xFFFFFFFFu;
        if (member_slot != 0u) {
            if (two != 0u) {
                  // the multiply constant the asm leaves in v0
                member_index = entry_index(game, self, two);
            }
            func_08C46DAC(game, member_slot, member_index, self);
            slot = word(game, member + 0xCu);
        }
        const u32 at = word(game, self + 8u);
        if (at != 0u) {
            index = entry_index(game, self, at);
        }
    }
    func_08C46DAC(game, slot, index, self, self);
}

} // namespace gt::game
