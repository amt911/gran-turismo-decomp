// Functions that share the helpers of this file.
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// Shape A: held_object = *a1; if held_object == 0 return 0; f = first(a0); if match(held_object, f) == 0 return 0; destroy(a0, *a1); return 1.
u32 lookup_then_match(Game &game, u32 self, u32 block, u32 first) {
    GT_FRAME(0x10u);
    const u32 held_object = word(game, block);
    if (held_object == 0u) {
        low_word_before(game, 0u); return 0u;
    }
    const u32 found = call_address(game, first, {self, block}).v0;
    if (gt_game_isInstanceOf(game, held_object, found) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, self, word(game, block));
    return 1u;
}

void release_pair(Game &game, u32 block) {
    const u32 object = word(game, block + 4u);
    if (object == 0u) return;
    const u32 argument_value = word(game, block);
    const u32 table = word(game, object);
    call_pointer(game, word(game, table), {object, argument_value});
    put(game, block + 4u, 0u);
    put(game, block, 0u);
}

} // namespace

GT_FUNCTION(0x088180FCu, mCalendar_take_if_class, Word, (Game &game, u32 self, u32 block)) {
    return lookup_then_match(game, self, block, 0x08817A4Cu);
}

// Vtable store, then release of the member at +0x70 and a tail call with this.
GT_FUNCTION(0x0887E6F0u, destroy_and_release_pair, Word, (Game &game, Ptr<Object_0887E240> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC1058;
        release_pair(game, self + 0x70u);
    }
    return func_0886A858(game, pointer_cast<Object_08854CAC>(self));
}

GT_FUNCTION(0x089B608Cu, mOptionMenu_take_if_class, Word, (Game &game, u32 self, u32 block)) {
    return lookup_then_match(game, self, block, 0x089B57F0u);
}

GT_FUNCTION(0x089EE0D4u, mGraphFace_take_if_class, Word, (Game &game, u32 self, u32 block)) {
    return lookup_then_match(game, self, block, 0x089ED9F0u);
}

GT_FUNCTION(0x08A39078u, mProgress_take_if_class, Word, (Game &game, u32 self, u32 block)) {
    return lookup_then_match(game, self, block, 0x08A38A38u);
}

// Vtable store, a call with the member's value at +0x14, release of that member, tail call with this.
GT_FUNCTION(0x08A3DB0Cu, mGpb_destroy_2, Word, (Game &game, Ptr<mGpb> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD13B0;
        func_08A3D718(game, self->inner.f0);
        release_pair(game, self + 0x14u);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A83084u, hLong_take_if_class, Word, (Game &game, u32 self, u32 block)) {
    return lookup_then_match(game, self, block, 0x08A82A68u);
}

// Call on the member at +0x368, release of the member at +0x360, tail call with this + 0x248.
GT_FUNCTION(0x08AD075Cu, destroy_object_and_release_pair, Word, (Game &game, Ptr<Object_08AD075C> self)) {
    {
        GT_FRAME(0x10u);
        func_08B1A3F4(game, self + 0x368u);
        release_pair(game, self + 0x360u);
    }
    return Class_08CD7B80_destroy(game, address_of(self->f248));
}

} // namespace gt::game
