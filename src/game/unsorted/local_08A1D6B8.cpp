// Functions that share the helpers of this file.
#include "gt/globals/08CD0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08A1D6B8 (a0 = this): the vtable word is stored, the object at +0x18 is released through the first virtual of its
// vtable (its argument the word at +0x14), both words are cleared, 0x08A780B0(this) runs and 0x08A5BC54(this, 0x1C, 4)
// frees the object as the tail call.
void destroy_then_free(Game &game, u32 self, u32 vtable) {
    {
        GT_FRAME(0x10u);
        put(game, self, vtable);
        const u32 held = word(game, self + 0x18u);
        if (held != 0u) {
            const u32 entry = word(game, word(game, held));
            call_pointer(game, entry, {held, word(game, self + 0x14u)});
            put(game, self + 0x18u, 0u);
            put(game, self + 0x14u, 0u);
        }
        SlotObject_destroy(game, self);
    }
    free_memory(game, self);
}

} // namespace

GT_FUNCTION(0x08A1D6B8u, mSaveDataUtilPSP_destroy_and_free, Void, (Game &game, Ptr<mSaveDataUtilPSP> self)) {
    destroy_then_free(game, self, methods_of_mSaveDataUtilPSP);
}

} // namespace gt::game
