// Structured rewrites of functions from 088DFF0C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DFF0C {

using namespace gt::game::structured;

} // namespace st_088DFF0C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088DFF0C;

// Under the lock at self + 0x5E8: 0 unless entry = 0x088FE5B4(self->+0x14, key) and the words at +0x5D0 and +0x5D4 are
// all set; then 0x088F9CE4(self->+0x5D4, entry, key, a2, a3, t0, t1, 1). Returns that result.
GT_FUNCTION(0x088E0984u, add_item_for_key, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 key, Ptr<Vector3> third, u32 fourth, Ptr<Vector3> fifth, Ptr<Vector3> sixth)) {
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->race_session);
    GT_FRAME(0x30u);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 result = 0u;
    const Ptr<Object_088A82F8_2> entry = find_value_for_entry(game, word(game, self + 0x14u), key);
    if (entry != 0u && self->list_table != 0u && self->member_table != 0u) {
        result = add_item_and_record_id(game, self->member_table, entry, key, third, fourth, fifth, sixth, 1u);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// object = a0: when +0x5D0 and +0x5D4 are both set, locks +0x5E8, runs 0x088F9F00(word at +0x5D4), then tail-calls
// 0x08B3457C(+0x5E8); otherwise returns 0 with the first zero word in v0.
GT_FUNCTION(0x088E0C50u, release_all_entries_locked, Word, (Game &game, Ptr<Object_08865F04_2> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0887ACD0_1> first = object->list_table;
    if (first == 0u) {
        return first;
    }
    const Ptr<Object_088DAF78_1> second = object->member_table;
    if (second == 0u) {
        return second;
    }
    const Ptr<Object_08ACD7F4_1> part = address_of(object->race_session);
    gt_libc_page_heap_heap_lock(game, part);
    release_all_entries(game, object->member_table);
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, part));
}

} // namespace gt::game

