// Functions that share the helpers of this file.
#include "gt/globals/08CB9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08809FDC and 0x0880BD5C (a0 = this): two vtable words are stored (at +0 and +0x38), the helper at `offset` is
// released through the first virtual of its vtable with the word at `offset` as its argument, both words are cleared and
// `tail` finishes with this as its only argument.
u32 release_held_then_base(Game &game, u32 self, u32 first_vtable, u32 offset, u32 second_vtable, u32 tail) {
    {
        GT_FRAME(0x10u);
        put(game, self, first_vtable);
        put(game, self + 0x38u, second_vtable);
        const u32 held = word(game, self + offset + 4u);
        if (held != 0u) {
            const u32 entry = word(game, word(game, held));
            call_pointer(game, entry, {held, word(game, self + offset)});
            put(game, self + offset + 4u, 0u);
            put(game, self + offset, 0u);
        }
    }
    return call_address(game, tail, {self}).v0;
}

} // namespace

GT_FUNCTION(0x08809FDCu, mRenderControl_destroy_2, Word, (Game &game, Ptr<mRenderControl> self)) {
    return release_held_then_base(game, self, methods_of_mRenderControl, 0x118u, methods_08CB9ED0, 0x08A0298Cu);
}

} // namespace gt::game
