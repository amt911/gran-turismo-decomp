// Structured rewrites of functions from 088B243C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Marks the object word(a0) when it is not yet marked (byte +0x52D): locks its mutex +0xEC, asks its vtable slot 0x50
// for (object, -1), stores the answer's byte +6 and the object's +0x52D when non-zero; always unlocks the mutex.
GT_FUNCTION(0x088E6B0Cu, mark_current_record, Void, (Game &game, Ptr<Object_088DE24C_2> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088EB410> object = self->f0;
    const s32 marked = object->record_mark;
    if (marked != 0) {
        return;
    }
    gt_libc_page_heap_heap_lock(game, object + 0xECu);
    const Ptr<Object_088EB410> owner = self->f0;
    const Ptr<Object_088E6B0C_answer> answer = call_virtual(game, owner, 0x50u, {owner, 0xFFFFFFFFu}).v0;
    if (answer != 0u) {
        answer->is_marked = 1u;
        self->f0->record_mark = 1u;
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, self->f0 + 0xECu);
}

} // namespace gt::game
