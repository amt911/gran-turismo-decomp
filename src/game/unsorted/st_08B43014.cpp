// Structured rewrites of functions from 08B43014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With virtual +0xA4 nonzero: if virtual +0xA0 is zero calls 0x08B4485C(object, 0) and 0x08B42710(object, 0); else walks the list
// from 0x08B3F3C8(object + 0x8DC) (+0 entry, +8 next) for the first entry with byte +4 zero and stamp +0x30 away from the 64-bit
// time a2:a3. That one is started (0x08B40A40) if its time +0x40 is zero, or sends a 0x58-byte block once 0xBB9 have passed.
GT_FUNCTION(0x08B44948u, service_next_pending_entry, Void, (Game &game, Ptr<Object_08B08450> object, u32 a1, u32 low, u32 high)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(Object_08B3E788, local_8, 8u);
    if (call_virtual(game, object, 0xA4u, {object, a1}).v0 == 0u) return;
    if (call_virtual(game, object, 0xA0u, {object}).v0 == 0u) {
        send_throttled_timestamp_2(game, object, 0u);
        send_throttled_timestamp(game, object, 0u);
        return;
    }
    for (Ptr<Object_08B44948_link> link = func_08B3F3C8(game, address_of(object->slot_map)); link != 0u; link = link->next) {
        const Ptr<Object_08B40A40_1> entry = link->entry;
        const u32 skipped = entry->f4;
        if (skipped != 0u) continue;
        const u32 since_low = low - entry->previous_low;
        const u32 since_borrow = low < since_low ? 1u : 0u;
        const u32 since_high = high - entry->previous_high - since_borrow;
        const u32 shifted = since_low + 0x32C7u;
        const u32 shifted_high = (shifted < since_low ? 1u : 0u) + since_high;
        if (shifted_high == 0u && shifted < 0x658Fu) {
            continue;
        }

        const u32 last_low = entry->f40;
        const u32 last_high = entry->last_high;
        if ((last_low | last_high) == 0u) {
            send_type_four_message(game, object, entry, 0u);
            entry->f40 = low;
            entry->last_high = high;
            return;
        }
        const u32 delta = low - last_low;
        const u32 borrow = low < delta ? 1u : 0u;
        const u32 delta_high = high - last_high - borrow;
        const u32 sign = static_cast<u32>(signed_of(delta_high) >> 31);
        const u32 folded_low = sign ^ delta;
        const u32 folded_high = sign ^ delta_high;
        const u32 distance_low = folded_low - sign;
        const u32 distance_borrow = folded_low < distance_low ? 1u : 0u;
        const u32 distance_high = folded_high - sign - distance_borrow;
        if (signed_of(distance_high) <= 0) {
            if (distance_high != 0u) {
                return;
            }
            if (distance_low < 0xBB9u) {
                return;
            }
        }
        const Ptr<Object_08B46270> holder = object->owner;
        call_virtual(game, holder, 0x50u, {holder, entry + 0x12u});
        reset_both_records(game, &local_8);
        gt_libc_memset(game, &local_0, 0u, 0x58u);
        copy_record_fields(game, &local_8, pointer_cast<Object_08B3E7FC_1>(entry));
        remove_group_and_entry(game, object, entry->f0);
        send_command_to_entries(game, object, 0x4E25u, &local_0, 0x58u, 0u, 1u, 0u, 0u);
        return;
    }
}

} // namespace gt::game
