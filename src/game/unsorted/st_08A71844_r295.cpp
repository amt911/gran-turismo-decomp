// Structured rewrites of functions from 08A71844 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBE.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, arg): when the object at self + 8 exists, tail-calls its virtual +0x108(owner, arg, strlen(arg)).
// Without one it returns with the registers unchanged.
GT_FUNCTION(0x08A7677Cu, forward_string_with_length, Void, (Game &game, Ptr<Object_08A62908_1> self, u32 arg)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A7677C_owner> owner = self->owner;
    if (owner == 0u) return;
    const Ptr<Object_08A7677C_table> table = owner->table;
    const u32 length = gt_libc_strlen(game, arg);
    const u32 target = table->target;
    frame.close();
    call_address(game, target, {owner, arg, length});
}

// Sets the vtable at self+0 to 0x08CBEA58, calls virtual slot +4 of the object at self+0x14 when it is set, then tail-calls
// 0x08A780B0(self) after closing its frame.
GT_FUNCTION(0x08A85278u, hIterator_destroy, Word, (Game &game, Ptr<hIterator> self)) {
    const Ptr<Object_08A84CD0_1> object = self->held_object;
    self->method_table = pointer_cast<Object_08A84CD0_0>(methods_of_hIterator);
    {
        GT_FRAME(0x10u);
        if (object != 0u) call_virtual(game, object, 4u, {object});
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

} // namespace gt::game
