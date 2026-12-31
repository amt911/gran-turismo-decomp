// Structured rewrites of functions from 0888BD14 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// self, index, key, limit, wanted: fetches the limits entry 0x0889410C(self->0xC), tests the limit by its kind (1: unsigned word; 2:
// 0x088DA1C8(self->4, key)+1 signed; 4: 0x088CEF68 of self->4->0x628 signed) and calls the virtual +0x70 (t1 = 0) or +0x6C (t1 = wanted) of
// self with (index, &key, 1, 0, t1).
GT_FUNCTION(0x0888D088u, check_limit_then_call_virtual, Word, (Game &game, Ptr<Object_0888B1F8> self, u32 index, u32 key, u32 limit, u32 wanted_word)) {
    const u32 wanted = wanted_word & 0xFFu;
    GT_FRAME(0x30u);
    const Ptr<Object_0888D088_entry> entry = func_0889410C(game, self->fC);
    put16(game, frame.at(0u), key);
    const u32 kind = entry->kind;
    bool use_seventieth = false;
    if (kind == 1u) {
        u32 bound = entry->bound;
        if (bound == 0u) bound = entry->second_fallback_bound;
        if (bound == 0u) bound = entry->first_fallback_bound;
        use_seventieth = bound != 0u && bound < limit;
    } else if (kind == 2u) {
        const u32 count = find_position_of_id(game, self->entry_list, key) + 1u;
        u32 bound = entry->bound;
        if (bound == 0u) bound = entry->second_fallback_bound;
        if (bound == 0u) bound = entry->first_fallback_bound;
        use_seventieth = static_cast<s32>(bound) > 0 && static_cast<s32>(bound) < static_cast<s32>(count);
    } else if (kind == 4u) {
        const Ptr<Object_088CEA34> inner = pointer_cast<Object_088CEA34>(self->entry_list->race_session.channel.owner_thread);
        u32 count = 0u;
        if (inner != 0u) count = func_088CEF68(game, inner);
        u32 bound = entry->bound;
        if (bound == 0u) bound = entry->second_fallback_bound;
        if (bound == 0u) bound = entry->first_fallback_bound;
        use_seventieth = static_cast<s32>(bound) > 0 && static_cast<s32>(count) < static_cast<s32>(bound);
    }
    const Ptr<Object_0888D088_table> table = self->method_table;
    const u32 method = word(game, table + (use_seventieth ? 0x70u : 0x6Cu));
    const u32 last = use_seventieth ? 0u : wanted;
    low_word_before(game, table);
    return call_address(game, method, {self, index, frame.at(0u), 1u, 0u, last}).v0;
}

} // namespace gt::game
