// Structured rewrites of functions from 08A6BBE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a string from name, converts it, hands the result to 0x08A8220C on the object held at holder[0], then destroys both
// temporaries. Returns what 0x08A8220C returned.
GT_FUNCTION(0x08A6BBE8u, get_or_insert_value_by_text, Word, (Game &game, Ptr<u32> holder, u32 name)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, converted, 8u);
    const Ptr<Object_08A8220C> object = *holder;
    if (object == 0u) gt_core_null_object_check(game);
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), name, frame.at(0x1u));
    StringObject_make(game, &converted, &text);
    const u32 result = get_or_insert_value(game, object, address_of(converted));
    gt_core_holder_destroy(game, &converted);

    const u32 characters = text;
    const u32 body = characters - 0xCu;
    if (body != &g_empty_string_sentinel) {  // not the shared empty string
        const s32 references = signed_of(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
        if (references <= 0) String_free_block(game, body);
    }
    return result;
}

} // namespace gt::game
