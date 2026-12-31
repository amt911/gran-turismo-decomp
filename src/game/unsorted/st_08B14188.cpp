// Structured rewrites of functions from 08B14188 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up the slot of the object at self+0x1E0 under 0x08B344E0 / 0x08B3457C. With 0xB0000 set in 0x08B2DDF4's answer
// the record at self+0x258..0x260 is reset to -1; otherwise 0x08B3412C gives the slot and, when it differs from the stored
// one, the record is rewritten through 0x08B11E3C and (for a positive slot) 0x08B144F0. Returns the slot.
GT_FUNCTION(0x08B14724u, refresh_verified_slot, Word, (Game &game, Ptr<Object_08B0CE24> self)) {
    const Ptr<Object_08ACD7F4_1> object = self + 0x1E0u;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, object);
    const u32 flags = func_08B2DDF4(game);
    u32 slot = 0xFFFFFFFFu;
    if ((flags & 0xB0000u) != 0u) {
        put(game, self + 0x260u, 0xFFFFFFFFu);
        put8(game, self + 0x258u, 0u);
        put(game, self + 0x25Cu, 0xFFFFFFFFu);
    } else {
        slot = func_08B3412C(game);
        if (slot != word(game, self + 0x25Cu)) {
            put(game, self + 0x260u, 0xFFFFFFFFu);
            put(game, self + 0x25Cu, slot);
            put8(game, self + 0x258u, 0u);
            clear_two_buffers(game, self);
            if (signed_of(slot) > 0) {
                const u32 ok = is_key_block_valid(game, self);
                put8(game, self + 0x258u, ok);
                if (ok != 0u) put(game, self + 0x260u, slot);
            }
        }
        slot = word(game, self + 0x260u);
    }
    gt_libc_page_heap_heap_unlock(game, object);
    return slot;
}

// Calls virtual +0xA0 of self, passes the result to 0x08B17A98, then calls virtual +0xB8 when record+0x7C is 8 else
// virtual +0xBC (with that result as a1 and a2), stores its answer at record+0xA8 and tail-calls 0x08B17AA8 on the +0xA0 result.
GT_FUNCTION(0x08B16B1Cu, update_value_by_kind_eight, Word, (Game &game, u32 self, Ptr<Object_08B16B1C_1> record)) {
    u32 handle;
    {
        GT_FRAME(0x10u);
        handle = call_virtual(game, self, 0xA0u, {self}).v0;
        const u32 second = func_08B17A98(game, handle);
        const u32 kind = record->f7C;
        u32 answer;
        if (kind == 8u) {
            answer = call_virtual(game, self, 0xB8u, {self, second, second}).v0;
        } else {
            answer = call_virtual(game, self, 0xBCu, {self, second, second}).v0;
        }
        record->answer = answer;
    }
    return func_08B17AA8(game, handle);
}

// Compares the two lists `first` (a0) and `second` (a1): 0x08B1F4E8/0x08B1F6D8 prepare the second, then the loop walks
// both through 0x08B1F67C and 0x08B1F4F4, and 0x08B1F5DC reports; returns the last 0x08B1F5DC result.
GT_FUNCTION(0x08B1F1C4u, enqueue_node_lock_free, Void, (Game &game, Ptr<Object_08B1F1C4> first, Ptr<Object_08B19FF4> second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B1F67C_1, local_0, 0u);
    GT_LOCAL(Object_08B1F67C_1, local_4, 4u);
    const u32 size = func_08B1F4E8(game, second);
    set_pair(game, second, 0u, size);
    for (;;) {
        const Ptr<Object_08B1F1C4> p = get_pair(game, first, &local_0);
        const u32 q = get_pair(game, p, &local_4);
        const u32 slot = local_0.slot;
        if ((is_pair_equal(game, first, p, slot) & 0xFFu) == 0u) continue;
        if (q != 0u) {
            const u32 current = local_0.slot;
            compare_and_swap_pair(game, first, p, q, current, current + 1u);
            continue;
        }
        const u32 slot4 = local_4.slot;
        const u32 done = compare_and_swap_pair(game, p, 0u, second, slot4, slot4 + 1u);
        if ((done & 0xFFu) == 0u) continue;
        const u32 last_slot = local_0.slot;
        compare_and_swap_pair(game, first, p, second, last_slot, last_slot + 1u);
        break;
    }
}

} // namespace gt::game
