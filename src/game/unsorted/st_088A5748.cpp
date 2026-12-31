// Structured rewrites of functions from 088A5748 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/0892.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases the object held at self + 0x4C0: 0x0892FBE0 on it, then its second virtual function if it is still there, and clears the field.
GT_FUNCTION(0x088A5748u, release_and_clear_held_object, Void, (Game &game, Ptr<Object_088A5450> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0892C4B8_1> object = self->level_record;
    if (object == 0u) return;
    release_and_reset(game, object);
    const Ptr<Object_0892C4B8_1> current = self->level_record;
    if (current != 0u) {
        const Ptr<Object_088A5748_table> table = current->method_table;
        const u32 method = table->method;
        low_word_before(game, table);  // v0 holds the table, not the target, when the method starts
        call_address(game, method, {current});
    }
    self->level_record = 0u;
}

} // namespace gt::game
