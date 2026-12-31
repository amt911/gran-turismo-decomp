// Structured rewrites of functions from 08AD7E28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Writes a float at +8 of entry index (self a0 + 4 + 16 * index): the unsigned +8 word of its record (picked by the entry's s8
// at +5) times 1/4096, and, when the byte at self+0x44 is zero, also times level (integer) divided by the record's s16 at +0.
GT_FUNCTION(0x08AD7E28u, compute_level_scaled_entry_value, Void, (Game &game, Ptr<Object_08AD7E28> self, u32 index, u32 level)) {
    const Ptr<Object_08AD7E28_entry> entry = self + 0x4u + index * 16u;
    const Ptr<Object_08AD7E28_record> record = self->record_table + static_cast<u32>(entry->next_index) * 16u;
    const u32 raw = record->f8;
    const float numerator = static_cast<float>(signed_of(level));
    float value;
    if (signed_of(raw) < 0) {
        const float halved = static_cast<float>(signed_of((raw >> 1) | (raw & 1u)));
        value = halved + halved;
    } else {
        value = static_cast<float>(signed_of(raw));
    }
    const s32 skip_ratio = self->skip_ratio;
    const float unit = float_of(0x39800000u);
    const float scaled = value * unit;
    if (skip_ratio != 0) {
        entry->f8 = scaled;
        return;
    }
    const float divisor = static_cast<float>(record->divisor);
    const float result = scaled * (numerator / divisor);
    entry->f8 = result;
}

} // namespace gt::game
