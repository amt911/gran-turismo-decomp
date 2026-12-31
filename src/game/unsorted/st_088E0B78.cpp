// Structured rewrites of functions from 088E0B78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// self = object, value = a1, a2 passed on: when +0x5D0 or +0x5D4 is zero, locks and unlocks +0x5E8 and re-reads +0x5D4;
// then tail-calls 0x088F9C80(word at +0x5D4, value, a2).
GT_FUNCTION(0x088E0BE4u, find_value_after_sync, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const Ptr<Object_08ACD7F4_1> member = address_of(self->race_session);
    Ptr<Object_088DAF78_1> target = self->member_table;
    GT_FRAME(0x10u);
    if (self->list_table == 0u || target == 0u) {
        gt_libc_page_heap_heap_lock(game, member);
        gt_libc_page_heap_heap_unlock(game, member);
        target = self->member_table;
    }
    frame.close();
    return find_signed_table_value(game, target, value);
}

} // namespace gt::game
