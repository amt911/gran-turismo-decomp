// Structured rewrites of functions from 08907874 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Adds the delta (a1) to the pointer and count fields of the object (a0) at +0x34..+0x58, +0x64, +0x68 and +0x70, and
// adds the delta to the word at +0x6C (which becomes the new delta). v0 / v1 end at the new +0x70 / +0x34 values.
GT_FUNCTION(0x08908098u, relocate_rep4_resource_entry, Void, (Game &game, Ptr<Object_08908098> self, u32 delta)) {
    const u32 fields[] = {0x34u, 0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x4Cu, 0x50u, 0x54u, 0x58u, 0x64u, 0x68u, 0x70u};
    u32 updated[13];
    for (u32 i = 0; i < 13u; ++i) updated[i] = word(game, self + fields[i]) + delta;
    const u32 next = delta + self->f6C;
    for (u32 i = 0; i < 13u; ++i) put(game, self + fields[i], updated[i]);
    self->f6C = next;
}

// Smallest squared distance from the point a1 (three floats) to the `count` points of 12 bytes each (count = halfword +2
// of self, points pointer at self+0xC). f0 and f6 = that distance, the largest float when there are none; v0 = the pointer
// past the last point.
GT_FUNCTION(0x08908DD0u, get_min_squared_distance, Float, (Game &game, Ptr<Object_08908DD0> self, Ptr<Vector3> point)) {
    const u32 count = self->count;
    const Ptr<Vector3> points = self->points;
    float best = float_of(0x7F7FFFFFu);
    Ptr<Vector3> cursor = points;
    if (static_cast<s32>(count) > 0) {
        const float x = point->x;
        const float y = point->y;
        const float z = point->z;
        u32 index = 0u;
        do {
            const float dx = x - cursor->x;
            const float dy = y - cursor->y;
            const float dz = z - cursor->z;
            const float distance = dx * dx + dy * dy + dz * dz;
            ++index;
            if (distance < best) best = distance;
            ++cursor;
        } while (index != count);
    }
    return best;
}

// Resets the record at a0: unless its key (word at a0) already equals new_key, stores key = new_key, zeroes +0x10 and puts the
// largest float (0x7F7FFFFF) at +4, +8 and +0xC. f0 = that float on every path; v0 = the old key.
GT_FUNCTION(0x089099B8u, reset_record_for_new_key, Word, (Game &game, Ptr<Object_089099B8> self, u32 new_key)) {
    const u32 key = self->key;
    const float largest = float_of(0x7F7FFFFFu);
    if (key == new_key) return key;
    self->f4 = largest;
    self->key = new_key;
    self->f10 = 0u;
    self->fC = largest;
    self->f8 = largest;
    return key;
}

// Looks up index a1 in the table at word(sub+0x10) (halfword count at +0, halfword entries from +2); returns the entry
// (0 when the table is null or the index is not below the count).
GT_FUNCTION(0x089099FCu, get_table_entry_by_index, Word, (Game &game, Ptr<Object_089099A0> sub, u32 index)) {
    const Ptr<u16> table = sub->table;
    u32 entry = 0u;
    if (table != 0u && index < u32(*table)) entry = table[index + 1u];
    return entry;
}

// Whether bit `bit` (bit_index) of the word at *state is set.
GT_FUNCTION(0x0890B014u, is_bit_set, Word, (Game &game, Ptr<Object_0890B014> state, u32 bit_index)) {
    const u32 mask = 1u << (bit_index & 31u);
    const Ptr<Object_0890B014_word_address> word_address = state->word_address;
    return (word_address->f0 & mask) != 0u ? 1u : 0u;
}

// Sets (low byte of `enable` non-zero) or clears bit `bit` of the word that `holder` points to.
GT_FUNCTION(0x0890B030u, set_bit_value, Void, (Game &game, Ptr<Object_0890B014> holder, u32 bit, u32 enable)) {
    const u32 mask = 1u << (bit & 31u);
    const bool on = (enable & 0xFFu) != 0u;
    const Ptr<Object_0890B014_word_address> target = holder->word_address;
    const u32 current = target->f0;
    target->f0 = on ? current | mask : current & ~mask;
}

// Calls 0x0890B19C with 1 and 0xFFFF; takes no arguments of its own.
GT_FUNCTION(0x0890B20Cu, func_0890B20C, Void, (Game &game)) {
    sort_static_string_table(game, 1u, 0xFFFFu);
}

} // namespace gt::game
