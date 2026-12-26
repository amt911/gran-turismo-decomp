// Functions that share the helpers of this file.
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08BAF4A8 and eight copies: the destructor of an object whose vtable word is set to `first_vtable` and later to 0x08CC3000. The object held at
// +0x2C is dropped — a lock-free decrement of its count at +4; at zero its virtual +8, and when its count at +8 reaches zero too, its virtual +0xC —
// the one at +0x24 (count at +8) runs its virtual +0xC. v0 ends at 0x08CC3000, as in the asm.
u32 release_held_members(Game &game, u32 object, u32 first_vtable) {
    Frame frame(game, 0x10u);
    // a lock-free decrement of the count at `at` (the asm's ll/sc loop): true when it reached zero
    auto release = [&](u32 at) {
        const u32 count = word(game, at);
        put(game, at, count - 0x1u);
        return count == 0x1u;
    };
    const u32 first_held = word(game, object + 0x2Cu);
    put(game, object, first_vtable);
    // the second held object is read where the asm's branch delays read it: after the first one's virtual +8 call
    u32 second_held;
    if (first_held == 0u || !release(first_held + 0x4u)) {
        second_held = word(game, object + 0x24u);
    } else {
        call_pointer(game, word(game, word(game, first_held) + 0x8u), {first_held});
        second_held = word(game, object + 0x24u);
        if (release(first_held + 0x8u)) call_pointer(game, word(game, word(game, first_held) + 0xCu), {first_held});
    }
    if (second_held != 0u && release(second_held + 0x8u)) call_pointer(game, word(game, word(game, second_held) + 0xCu), {second_held});
    put(game, object, 0x08CC3000u);
    return 0x08CC3000u;
}

} // namespace

// 0x08BAF4A8 (a0 = the object; v0 = 0x08CC3000): the object's destructor. Its vtable word becomes 0x08CC2FE0, the object held at +0x2C is dropped
// (a lock-free decrement of its count at +4; at zero its virtual +8, then when its count at +8 reaches zero too, its virtual +0xC), the one at +0x24
// (count at +8) runs its virtual +0xC, and the vtable word becomes 0x08CC3000.
GT_FUNCTION(0x08BAF4A8u, func_08BAF4A8, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, 0x08CC2FE0u);
}

GT_FUNCTION(0x08BC03C8u, func_08BC03C8, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, 0x08CC5220u);
}

GT_FUNCTION(0x08BD0230u, func_08BD0230, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, 0x08CC53C0u);
}

GT_FUNCTION(0x08BD3B5Cu, func_08BD3B5C, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, 0x08CC5550u);
}

GT_FUNCTION(0x08BD6CA4u, func_08BD6CA4, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, 0x08CC55A8u);
}

GT_FUNCTION(0x08BD6D84u, func_08BD6D84, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, 0x08CC55A8u);
}

GT_FUNCTION(0x08BD72A8u, func_08BD72A8, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, 0x08CC5628u);
}

GT_FUNCTION(0x08BE0CF8u, func_08BE0CF8, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, 0x08CC6888u);
}

GT_FUNCTION(0x08BE12FCu, func_08BE12FC, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, 0x08CC68F0u);
}

} // namespace gt::game
