// Structured rewrites of functions from 089C1E34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCD.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Destructor: stores the vtable 0x08CCD338, releases the member at this+0x240 through its first virtual unless it is the
// inline object at this+0x4D0, destroys this+0x208, calls 0x08978B04(this), then tail-calls
// 0x08A5BC54(this, 0x4D0, 4).
GT_FUNCTION(0x089C6AB4u, mUpdateContextPSP_destroy_and_free, Void, (Game &game, Ptr<Object_089771F4> self)) {
    const u32 inline_member = self + 0x4D0u;
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08977320_table>(methods_of_mUpdateContextPSP);
        const Ptr<Object_08A18764> member = self + 0x240u;
        if (member != 0u && member != inline_member) {
            call_virtual(game, member, 0u, {member});
        }
        Class_08CD9588_destroy(game, address_of(self->f208));
        release_update_context_reference(game, pointer_cast<mUpdateContext>(self));
    }
    free_memory(game, self);
}

} // namespace gt::game
