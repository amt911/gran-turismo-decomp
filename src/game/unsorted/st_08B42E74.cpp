// Structured rewrites of functions from 08B42E74 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B42E74 {

using namespace gt::game::structured;

} // namespace st_08B42E74
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B42E74;

// With index (short) below 0x20 and value (short) non-negative: asks the object's virtual +0xA0 and sends a 0xC-byte block on
// the stack (inverse of that answer, -1, index, value) to 0x08B42A90(this, 0x4E2B, block, 0xC, 1, 1, 0, 0). Else v0 = 0.
GT_FUNCTION(0x08B43370u, send_indexed_value_command, Void, (Game &game, Ptr<Object_08B08450> self, u32 index, u32 value)) {
    GT_FRAME(0x20u);
    const u32 small = static_cast<u32>(static_cast<s32>(static_cast<s16>(index)));
    const u32 length = static_cast<u32>(static_cast<s32>(static_cast<s16>(value)));
    if (signed_of(small) < 0x20 && signed_of(length) >= 0) {
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        put(game, frame.at(8u), 0u);
        const u32 answer = call_virtual(game, self, 0xA0u, {self}).v0;
        put8(game, frame.at(0u), answer ^ 1u);
        put(game, frame.at(4u), 0xFFFFFFFFu);
        put16(game, frame.at(8u), small);
        put16(game, frame.at(0xAu), length);
        send_command_to_entries(game, self, 0x4E2Bu, frame.at(0u), 0xCu, 1u, 1u, 0u, 0u);
    }
}

// When t0 is 0xC, the record's half +8 (unsigned) is below 0x20 and its half +0xA is non-negative and self's entry at
// self + 0x948 + 2*half is zero: calls 0x08B40B48(self, half+8, half+0xA) and tail-calls 0x08B43370(self, the halves).
// Otherwise v0 = 0xC, 2*half or that entry.
GT_FUNCTION(0x08B434D0u, handle_entry_claim_message, Void, (Game &game, Ptr<Object_08B08450> self, u32, u32, Ptr<Object_08B434D0_3> record, u32 tag)) {
    GT_FRAME(0x10u);
    if (tag != 0x0Cu) return;
    const u32 index = record->index;
    const u32 doubled = index << 1;
    if (index >= 0x20u) return;
    const s32 length = record->length;
    if (length < 0) return;
    const u32 entry = static_cast<u32>(s16_at(game, self + doubled + 0x948u));
    if (entry != 0u) return;
    set_table_entry(game, self, index & 0xFFFFu, static_cast<u32>(length));
    frame.close();
    send_indexed_value_command(game, self, static_cast<u32>(s16(record->index)), static_cast<u32>(record->length));
}

// With raw_index (short) below 0x20 and the table half at self + 0x948 + 2*raw_index equal to the virtual +0x90 answer: when the
// virtual +0xA0 answers nonzero calls 0x08B40B48 and 0x08B43370 and returns 1; else sends 0x08B429D0(self, 0xA, block, 0xC, 1).
// Otherwise returns 0. a0 = self.
GT_FUNCTION(0x08B44348u, Class_08CDA9A0_release_table_entry, Word, (Game &game, Ptr<Object_08B08450> self, u32 raw_index)) {
    const u32 index = static_cast<u32>(static_cast<s32>(static_cast<s16>(raw_index)));
    GT_FRAME(0x30u);
    if (signed_of(index) >= 0x20) {
        return 0u;
    }
    const u32 expected = static_cast<u32>(self->table_entries[index]);
    if (expected != call_virtual(game, self, 0x90u, {self}).v0) {
        return 0u;
    }
    const u32 available = call_virtual(game, self, 0xA0u, {self}).v0;
    if (available != 0u) {
        set_table_entry(game, self, index, 0u);
        send_indexed_value_command(game, self, index, static_cast<u32>(self->table_entries[index]));
        return 1u;
    }
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0u), 0u);
    put16(game, frame.at(8u), index);
    put(game, frame.at(4u), 0u);
    put16(game, frame.at(0xAu), 0u);
    const u32 answer = send_to_flagged_record(game, self, 0xAu, frame.at(0u), 0xCu, 1u);
    return answer;
}

// Looks up the record of the block at this + 0x8DC for word(request) (0x08B3F210) or request + 0x1A (0x08B3F144); a
// record whose word +8 differs from word(request) returns 0. With virtual +0xA0 nonzero and a record, the three words go
// into a 0x58-byte frame block (0x08B3F478/0x08B36018/0x08B3E7FC) sent to 0x08B42A90(this, 0x4E25, ...) and its half +0
// to 0x08B41F70. Then 0x08B402AC, 0x08B43A38 and 1.
GT_FUNCTION(0x08B44698u, remove_requested_entry, Word, (Game &game, Ptr<Object_08B08450> self, Ptr<Object_08B44698_1> request)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u8, local_0, 0u);
    GT_LOCAL(Object_08B3E788, local_8, 8u);
    const Ptr<Object_08B3EBF4> block = address_of(self->slot_map);
    Ptr<Object_08B42618_1> entry = find_element_by_primary_key(game, block, request->primary_key);
    if (entry == 0u) entry = find_record_by_key_2(game, block, request + 0x1Au);
    if (entry != 0u) {
        const u32 key = request->primary_key;
        const Ptr<Object_08B42618_1> found = entry->next;
        if (found != key) {
            return 0u;
        }
    }
    const bool ready = call_virtual(game, self, 0xA0u, {self}).v0 != 0u;
    if (ready) {
        if (entry != 0u) {
            reset_both_records(game, &local_8);
            gt_libc_memset(game, &local_0, 0u, 0x58u);
            copy_record_fields(game, &local_8, pointer_cast<Object_08B3E7FC_1>(entry));
            send_command_to_entries(game, self, 0x4E25u, &local_0, 0x58u, 0u, 1u, 0u, 0u);
            remove_group_and_entry(game, self, entry->id);
        }
    } else if (entry != 0u) {
        remove_group_and_entry(game, self, entry->id);
    }
    update_cached_byte(game, self);
    update_state(game, self);
    return 1u;
}

} // namespace gt::game

