// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Under the lock at base + 0xEC (base = the word at `self`): when the flag byte of `index` equals `expected`, writes `value`
// to that byte, both in the array the owner's method +0x50 returns (when it returns one) and in the base's flags at +0x4B4.
void toggle_flag(Game &game, u32 self, u32 index, u32 expected, u32 value) {
    Frame frame(game, 0x10u);
    const u32 base = word(game, self);
    if (u8_at(game, index + base + 0x4B4u) != expected) return;
    gt_libc_page_heap_heap_lock(game, base + 0xECu);
    const u32 owner = word(game, self);
    const u32 slot = call_virtual(game, owner, 0x50u, {owner, 0xFFFFFFFFu}).v0;
    if (slot != 0u) {
        put8(game, slot + index, value);
        put8(game, index + word(game, self) + 0x4B4u, value);
    }
    const u32 mutex = word(game, self) + 0xECu;
    frame.close();
    gt_libc_page_heap_heap_unlock(game, mutex);
}

} // namespace

// Sets the flag of `index` if it is clear.
GT_FUNCTION(0x088E6864u, func_088E6864, Void, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<Object_088E6864_1> index)) {
    toggle_flag(game, self, index, 0u, 1u);
}

// Clears the flag of `index` if it is set.
GT_FUNCTION(0x088E68F8u, func_088E68F8, Void, (Game &game, Ptr<Object_088DE24C_2> self, Ptr<Object_088E6864_1> index)) {
    toggle_flag(game, self, index, 1u, 0u);
}

} // namespace gt::game
