// Structured rewrites of functions from 089396F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (object, index): float at the record (word(object+0xC)) for half-index index>>1: -f(+0x10) - (f(+0x318) - f(+0x330)) + f(+0xC).
GT_FUNCTION(0x0893C91Cu, get_combined_record_offset, Float, (Game &game, Ptr<Car> self, u32 half_index)) {
    const s32 index = static_cast<s32>(half_index) >> 1;
    const Ptr<CarRecord> base = self->record;
    const u32 scaled = static_cast<u32>(index) * 4u;
    const Ptr<Object_0893C91C_row> row = base + scaled;
    const u32 offset = static_cast<u32>(index) * 0x74u + 0x360u;
    const Ptr<Object_0893C91C_record> record = base + offset;
    const float first = -record->subtracted_offset;
    const float second = row->f318 - row->f330;
    return (first - second) + record->fC;
}

} // namespace gt::game
