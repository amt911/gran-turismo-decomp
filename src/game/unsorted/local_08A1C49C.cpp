// Functions that share the helpers of this file.
#include "gt/globals/08CD0.hpp"
#include "gt/types/08A1.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_member(Game &game, u32 self, u32 offset) {
    const u32 object = word(game, self + offset + 4u);
    if (object == 0u) return;
    const u32 function = word(game, word(game, object));
    call_pointer(game, function, {object, word(game, self + offset)});
    put(game, self + offset + 4u, 0u);
    put(game, self + offset, 0u);
}

} // namespace

// 0x08A1C49C (a0 = this): vtable 0x08CD0B38, the object held at +0x14 released (object at +0x18), 0x08A780B0(this) finishes.
GT_FUNCTION(0x08A1C49Cu, mUsbPspCommPSP_destroy_2, Word, (Game &game, Ptr<mUsbPspCommPSP> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mUsbPspCommPSP;
        release_member(game, self, 0x14u);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

} // namespace gt::game
