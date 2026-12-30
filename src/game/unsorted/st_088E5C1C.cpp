// Structured rewrites of functions from 088E5C1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards to the handler at +8 with the id at +4; returns -1 when there is no handler.
GT_FUNCTION(0x088E70C0u, Class_08CC3778_query_linked_slot, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    const Ptr<Object_08865F04_2> object = self->owner;
    if (object == 0u) {
        return 0xFFFFFFFFu;
    }
    return query_slot_by_index(game, object, self->entry_index);
}

// Forwards to the handler at +8 with the id at +4; returns -1 when there is no handler.
GT_FUNCTION(0x088E7154u, Class_08CC3778_find_linked_position, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    const Ptr<Object_08865F04_2> object = self->owner;
    if (object == 0u) {
        return 0xFFFFFFFFu;
    }
    return find_position_of_id(game, object, self->entry_index);
}

// Forwards to the handler at +8 with the id at +4; returns 0 when there is no handler.
GT_FUNCTION(0x088E7260u, Class_08CC3778_get_entry_data_word, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    const Ptr<Object_08865F04_2> object = self->owner;
    if (object == 0u) {
        return 0u;
    }
    return get_entry_data_word(game, object, self->entry_index);
}

// Forwards to the handler at +8 with the id at +4; returns -1 when there is no handler.
GT_FUNCTION(0x088E7544u, Class_08CC3778_get_linked_control_type, Word, (Game &game, Ptr<Object_088E70C0> self)) {
    const Ptr<Object_08865F04_2> object = self->owner;
    if (object == 0u) {
        return 0xFFFFFFFFu;
    }
    return get_entry_control_type(game, object, self->entry_index);
}

// Returns 0 when both +0x4 and +0x2C4 of the object are 3, else 1.
GT_FUNCTION(0x088E7F6Cu, has_state_other_than_three, Word, (Game &game, Ptr<Object_088E7E94> self)) {
    u32 result = 0u;
    if (self->entry_type != 3u || self->state != 3u) result = 1u;
    return result;
}

} // namespace gt::game
