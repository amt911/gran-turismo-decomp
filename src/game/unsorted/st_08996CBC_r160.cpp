// Structured rewrites of functions from 08996CBC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Compares two 4-float vectors (a0, a1); if any component differs, runs 0x089C1EAC (with the float argument) on each
// component pair; the last call is a tail call after the frame is closed.
GT_FUNCTION(0x089C1F00u, approach_vector_by_fraction, Void, (Game &game, Ptr<Vector4> left, Ptr<Vector4> right, float amount)) {
    {
        GT_FRAME(0x20u);
        if (left->x == right->x &&
            left->y == right->y &&
            left->z == right->z &&
            left->w == right->w) {
            return;
        }
        approach_value_by_fraction(game, address_of(left->x), address_of(right->x), amount);
        approach_value_by_fraction(game, address_of(left->y), address_of(right->y), amount);
        approach_value_by_fraction(game, address_of(left->z), address_of(right->z), amount);
    }
    approach_value_by_fraction(game, address_of(left->w), address_of(right->w), amount);  // f12 still holds `amount`
}

// Stores float f12 into the entry self->vtable[0x1D4](self, index) + 0x1C; with the byte at self+0x8C set the index counts
// from the end: count(self) - index - 1. Leaves the entry in v0.
GT_FUNCTION(0x089D8474u, mInterpolator_setSlope, Word, (Game &game, Ptr<Object_089D8474> self, u32 index, float value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089D8474_vtable> vtable = self->method_table;
    const u32 reversed = self->reverse_flag;
    const u32 entry_at = vtable->entry_at_method;
    if (reversed != 0u) {
        const u32 count = call_pointer(game, vtable->count_method, {self, index}).v0;
        index = count - index - 1u;
    }
    const Ptr<Object_089D8474_result> entry = call_pointer(game, entry_at, {self, index}).v0;
    entry->f1C = value;
    return entry;
}

} // namespace gt::game
