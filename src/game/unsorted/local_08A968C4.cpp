// Functions that share the helpers of this file.
#include "gt/globals/08D6E.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08B7.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;

// Stores into `destination` a new bool object: the signed byte at self+0x14 is less than what virtual slot 0x34 of the first
// object in `list` returns.
GT_FUNCTION(0x08A968C4u, is_less_than_argument, Word, (Game &game, Ptr<Object_08A968C4> self, u32 destination, u32, Ptr<Object_08A968C4_3> list)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = list->f0;
    const s32 field = self->f14;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, object, 0x34u, {object}).v0;
    adhoc_new_bool_object(game, address_of(local_0), field < signed_of(value) ? 1u : 0u);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Heap sort of the words at record+8 (their count at record+4); sift_down_heap sifts one entry down, `context` and `compare`
// being passed through to it.
GT_FUNCTION(0x08B76274u, heap_sort_entries, Word, (Game &game, Ptr<Object_08B76150> context, u32 compare, Ptr<Object_08B76274_2> record)) {
    GT_FRAME(0x20u);
    const u32 count = record->count;
    const u32 half = count >> 1;
    const Ptr<Object_08B76150_2> items = address_of(record->items);
    for (s32 root = signed_of(half - 1u); root >= 0; --root) {
        sift_down_heap(game, context, compare, items, static_cast<u32>(root), signed_of(count));
    }
    const u32 remaining = count - 1u;
    u32 result = remaining * 4u;
    if (signed_of(remaining) <= 0) return result;
    u32 last = items + remaining * 4u;
    for (u32 done = 0u; done != remaining; ++done, last -= 4u) {
        const u32 bottom = Ptr<Object_08B76150_child_slot>(last)->f0[0u];
        const u32 top = items->child_slots[0u].f0[0u];
        items->child_slots[0u].f0[0u] = bottom;
        Ptr<Object_08B76150_child_slot>(last)->f0[0u] = top;
        low_word_before(game, bottom);
        result = sift_down_heap(game, context, compare, items, 0u, signed_of(remaining - done));
    }
    return result;
}

} // namespace gt::game
