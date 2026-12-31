// Structured rewrites of functions from 08879FC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/types/0887.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up the object for self's first word; if 0x0886A950 accepts it for the key at 0x08CA008C, 0x0886AB7C is run on it.
// Then continues in 0x08879E14 with the same self and second argument.
GT_FUNCTION(0x08879FC8u, shut_down_match_and_read_record, Void, (Game &game, Ptr<Object_08879FC8> self, u32 second)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0886AB7C> found = func_0886B2F4(game, self->match_id);
        if (found != 0u && compare_object_tag_string(game, found, text_08CA008C) != 0u) {
            shut_down_2(game, found);
        }
    }
    read_record_with_source_setter(game, self, second);
}

} // namespace gt::game
