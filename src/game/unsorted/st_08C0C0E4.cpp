// Structured rewrites of functions from 08C0C0E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Appends the float at *a2 to the vector at a0 (begin +0, end +4, capacity +8) when the element at a1 is the end
// and there is room, otherwise 0x08C13880 grows it. Returns the element at index (a1 - begin) / 4 of the begin.
GT_FUNCTION(0x08C139E8u, insert_float, Void, (Game &game, Ptr<Object_08C13880> self, Ptr<Object_08BEF140> position, Ptr<float> source)) {
    GT_FRAME(0x10u);
    Ptr<Object_08A09824_end> end = self->end;
    const u32 capacity = self->capacity;
    if (end == capacity || end != position) {
        insert_float_into_vector(game, self, position, source);
    } else if (end == 0u) {
        self->end = 4u;
    } else {
        end->f0 = *source;
        end = self->end;
        self->end = end + 4u;
    }
}

} // namespace gt::game
