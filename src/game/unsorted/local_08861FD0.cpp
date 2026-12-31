// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;


// Commits the four records of the owner at *self into the unused one of its two blocks and makes that block current.
// Takes the object pointer self; returns the value the last helper leaves in v0.
GT_FUNCTION(0x08861FD0u, commit_session_entries, Word, (Game &game, Ptr<Object_0885E41C> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0885DDD8> owner = self->owner;
    u32 carried = 0u;
    if (owner->f3FDB != 0u) {
        carried = owner->f3FD9;
        start_session(game, self, address_of(owner->race_parameters->course_codes[0u]), owner->f3FD8, carried, owner->f3FDA, 1u);
    }
    for (u32 i = 0u; i < 8u; ++i) owner->slot_tables[i].f0 = 0xFFu;
    const u32 side = owner->bank ^ 1u;
    const Ptr<Object_08865F04_2> settings = owner->race_parameters;
    owner->bank = side;
    const Ptr<Object_0889365C> base = owner + side * 7224u + 0x600u;
    const Ptr<Object_0888A9B8> block = address_of(base->f8);
    call_address(game, 0x0888AB4Cu, {block, u8_at(game, settings + 0x27u) ^ 1u, settings});
    owner->table->f34 = block;
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_0885F938_entry> record = address_of(owner->entries[i]);
        const Ptr<Object_08861FD0_target> target = base + 0x1578u + i * 0x1B0u;
        if (record->is_active == 0u) continue;
        u32 key_low = 0xFFFFFFFFu;
        u32 key_high = 0xFFFFFFFFu;
        if (record->f1A != 0u) {
            key_low = record->key_low;
            key_high = record->key_high;
        }
        initialize_entry(game, block, i, address_of(record->name), carried, key_low, key_high, 1u);
        put_unaligned(game, target + 8u, unaligned_word(game, record));
        const u32 first = record->f38;
        const u32 second = record->f3C;
        target->f0 = first;
        target->f4 = second;
        const Ptr<Object_08861FD0_object> object = func_0885E41C(game, self, i, first, second);
        object->fA = 0u;
        object->index = i;
    }
    const u32 value = func_0885E4B8(game, self);
    block->entry_count = value;
    return value;
}

} // namespace gt::game
