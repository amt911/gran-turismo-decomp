// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/types/shared.hpp"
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
    GT_FRAME(0x10u);
    // a lock-free decrement of the count at `at` (the asm's ll/sc loop): true when it reached zero
    auto release = [&](u32 at) {
        const u32 count = word(game, at);
        put(game, at, count - 0x1u);
        return count == 0x1u;
    };
    const u32 first_held = word(game, object + 0x2Cu);
    put(game, object, first_vtable);
    if (first_held != 0u && release(first_held + 0x4u)) {
        call_pointer(game, word(game, word(game, first_held) + 0x8u), {first_held});
        if (release(first_held + 0x8u)) call_pointer(game, word(game, word(game, first_held) + 0xCu), {first_held});
    }
    const u32 second_held = word(game, object + 0x24u);
    if (second_held != 0u && release(second_held + 0x8u)) call_pointer(game, word(game, word(game, second_held) + 0xCu), {second_held});
    put(game, object, methods_08CC3000);
    return methods_08CC3000;
}

} // namespace

// 0x08BAF4A8 (a0 = the object; v0 = 0x08CC3000): the object's destructor. Its vtable word becomes 0x08CC2FE0, the object held at +0x2C is dropped
// (a lock-free decrement of its count at +4; at zero its virtual +8, then when its count at +8 reaches zero too, its virtual +0xC), the one at +0x24
// (count at +8) runs its virtual +0xC, and the vtable word becomes 0x08CC3000.
GT_FUNCTION(0x08BAF4A8u, Class_08CC2FE0_destroy, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, methods_08CC2FE0);
}

GT_FUNCTION(0x08BC03C8u, Class_08CC5220_destroy, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, methods_08CC5220);
}

GT_FUNCTION(0x08BD0230u, Class_08CC53C0_destroy, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, methods_08CC53C0);
}

GT_FUNCTION(0x08BD3B5Cu, Class_08CC5550_destroy, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, methods_08CC5550);
}

GT_FUNCTION(0x08BD6CA4u, Class_08CC55A8_destroy, Word, (Game &game, Ptr<Object_08BAEC24> object)) {
    return release_held_members(game, object, methods_08CC55A8);
}

GT_FUNCTION(0x08BD6D84u, release_held_members_2, Word, (Game &game, Ptr<Object_08BD0B30> object)) {
    return release_held_members(game, object, methods_08CC55A8);
}

GT_FUNCTION(0x08BD72A8u, Class_08CC5628_destroy, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, methods_08CC5628);
}

GT_FUNCTION(0x08BE0CF8u, Class_08CC6888_destroy, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, methods_08CC6888);
}

GT_FUNCTION(0x08BE12FCu, Class_08CC68F0_destroy, Word, (Game &game, u32 object)) {
    return release_held_members(game, object, methods_08CC68F0);
}

} // namespace gt::game
