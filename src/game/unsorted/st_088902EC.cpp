// Structured rewrites of functions from 088902EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up self, key, a2 with 0x0888FEF0; when found, notifies 0x088A6DE4(a2, byte-reversed word at found+4). Returns 1 if found, else 0.
GT_FUNCTION(0x088902ECu, send_entry_value_by_id, Word, (Game &game, u32 self, u32 key, Ptr<Object_0881AFA0_1> third)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088902EC_found> found = find_entry_by_id(game, self, key);
    if (found == 0u) {
        return 0u;
    }
    func_088A6DE4(game, third, __builtin_bswap32(found->f4));
    return 1u;
}

// For the three pointers at a0+0x44, +0x48 and +0x4C: each non-null one is passed to 0x0888F3E0 and then 0x08B64654.
GT_FUNCTION(0x08891014u, delete_owned_objects, Void, (Game &game, Ptr<Object_08891014> self)) {
    GT_FRAME(0x20u);
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = self->entries[index];
        if (entry != 0u) {
            func_0888F3E0(game);
            operator_delete(game, entry);
        }
    }
}

// Returns 1 when the type byte at self+0x6C is not 1 or the word at self+0x50+4*self->[0x74] differs from 0x481907FF, else 0.
GT_FUNCTION(0x08891290u, is_current_slot_value_set, Word, (Game &game, Ptr<Object_08891014> self)) {
    if (self->f6C != 1u) {
        return 0u;
    }
    const u32 cell = self->slot_values[self->current_index];
    return cell != 0x481907FFu ? 1u : 0u;
}

// Resets the fields of the object at a0 to their defaults.
GT_FUNCTION(0x08891424u, reset_fields_to_defaults, Void, (Game &game, Ptr<Object_08891014> self)) {
    self->slot_values[1u] = 0x481907FFu;
    self->f6C = 0u;
    self->slot_values[0u] = 0x481907FFu;
    self->slot_limits[0u] = 0u;
    self->slot_limits[1u] = 0u;
    self->f68 = 0u;
    self->f69 = 0u;
}

// Tail-calls 0x08891BF8 with the object pointed to by self.
GT_FUNCTION(0x08891C54u, func_08891C54, Void, (Game &game, Ptr<Object_088916C0> self, u32 size)) {
    allocate_zeroed_buffer(game, self->buffer, size);
}

// Tail-calls 0x08892140 with the object pointed to by self.
GT_FUNCTION(0x088921D8u, func_088921D8, Void, (Game &game, Ptr<Object_08891534> self)) {
    rebuild_entries_from_table(game, self->replay_buffer);
}

} // namespace gt::game
