// Structured rewrites of functions from 08B2F8A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2F8A4 {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_08B2F8A4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B2F8A4;

// Copies a piece found by 0x08B2F854 from the object's vector: locks the vector at object+0x8FC, copies the piece's
// 0x1A0 bytes to dest plus the trailing pair, unlocks. v0 = 1 when the piece existed, 0 otherwise.
GT_FUNCTION(0x08B2F8A4u, copy_entry_by_index, Word, (Game &game, Ptr<Object_08B2F44C> object, u32 index, Ptr<Object_08B2F8A4_2> dest)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B2F8A4_piece> piece = get_entry_by_index_2(game, object, index);
    if (piece == 0u) {
        return 0u;
    }
    const u32 vector = object + 0x8FCu;
    gt_libc_page_heap_heap_lock(game, vector);
    for (u32 offset = 0u; offset < 0x1A0u; offset += 0x10u) {
        const u32 w0 = word(game, piece + offset);
        const u32 w1 = word(game, piece + offset + 4u);
        const u32 w2 = word(game, piece + offset + 8u);
        const u32 w3 = word(game, piece + offset + 0xCu);
        put(game, dest + offset, w0);
        put(game, dest + offset + 4u, w1);
        put(game, dest + offset + 8u, w2);
        put(game, dest + offset + 0xCu, w3);
    }
    const u32 tail_low = piece->f1A0;
    const u32 tail_high = piece->f1A4;
    dest->f1A0 = tail_low;
    dest->f1A4 = tail_high;
    gt_libc_page_heap_heap_unlock(game, vector);
    return 1u;
}

// Claims a free 0x418-byte slot of the table at self+0x12B0 (32 slots, flag word at self+0x16C0+0x418k) when the signed
// argument t1 is below 0x401: locks the vector, zeroes the slot's 0x400 bytes with memset, stores the caller's values
// (a2, a3 at +8/+0xC; t0, t1, t2 at the claim record's +0x408..+0x410), copies t1 bytes from t0 through memcpy, unlocks.
// Returns 1 when a slot was claimed, else 0.
GT_FUNCTION(0x08B30538u, queue_data_in_free_slot, Word, (Game &game, Ptr<Object_08B2F44C> self, u32, u32 value_lo, u32 value_hi, Ptr<u8> data, u32 size, u32 extra)) {
    GT_FRAME(0x30u);
    u32 claimed = 0u;
    if (signed_of(size) < 0x401) {
        const u32 vector = self + 0x8FCu;
        gt_libc_page_heap_heap_lock(game, vector);
        for (u32 index = 0u; index < 0x20u; ++index) {
            const Ptr<Object_08B30538_slot> slot = self + 0x12B0u + index * 0x418u;
            if (word(game, self + 0x16C0u + index * 0x418u) != 0u) continue;
            slot->f8.f0 = 0u;
            slot->f8.f4 = 0u;
            gt_libc_memset(game, address_of(slot->f8.f8), 0u, 0x400u);
            slot->f8.f0 = value_lo;
            slot->f8.f4 = value_hi;
            claimed = 1u;
            const Ptr<Object_08B30538_claim> claim = address_of(slot->f8);
            claim->f408 = 0u;
            claim->f40C = 0u;
            claim->f410 = 0u;
            gt_libc_memcpy(game, slot + 0x10u, data, size);
            claim->f40C = extra;
            claim->f408 = size;
            break;
        }
        gt_libc_page_heap_heap_unlock(game, vector);
    }
    return claimed;
}

// Copies the 0x14-byte record at a1 (word to +4, 8 bytes to +8 through 0x08B7C830, the six bytes at +0xC to +0x10) into
// a stack buffer, clears destination+8 and hands the buffer to platform::net_adhocctl_join (a1 = byte 4, a2 = byte 5 of the record).
// Returns 1 when that call's result is non-negative, else 0.
GT_FUNCTION(0x08B3209Cu, join_adhoc_network, Word, (Game &game, Ptr<Object_08B3209C> destination, Ptr<Object_08B3209C_1> record)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], local_0, 0u);
    put(game, frame.at(8u), 0u);
    local_0[1] = record->f0;
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    local_0[0] = 0u;
    libc_strncpy(game, frame.at(8u), address_of(record->f4), 8u);
    const Ptr<Object_08B3209C_tail> tail = address_of(record->fC);
    const u32 value = tail->f0;
    const u32 byte4 = tail->f4;
    const u32 byte5 = tail->f5;
    destination->f8 = 0u;
    put(game, frame.at(0x10u), value);
    put8(game, frame.at(0x14u), byte4);
    put8(game, frame.at(0x15u), byte5);
    put(game, frame.at(0x18u), 0u);
    const u32 result = platform::net_adhocctl_join(game, address_of(local_0[0]));
    return (result >> 31) ^ 1u;
}

// Virtual calls on the object: slot 0x60, and when that returns 0, slot 0x58. If either is non-zero and the flag at +4
// is clear, sets the flag and runs platform::net_adhocctl_scan; a negative result clears it again. Returns 1 only when that call's result
// is non-negative and the flag was clear, else 0.
GT_FUNCTION(0x08B325E0u, request_adhoc_scan, Word, (Game &game, Ptr<Object_08B325E0> object)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    bool go = call_virtual(game, object, 0x60u, {object}).v0 != 0u;
    if (!go) go = call_virtual(game, object, 0x58u, {object, 2u}).v0 != 0u;
    if (go && object->scan_state != 1u) {
        object->scan_state = 1u;
        const s32 status = platform::net_adhocctl_scan(game);
        if (status >= 0) {
            result = 1u;
        } else {
            object->scan_state = 0u;
        }
    }
    return result;
}

} // namespace gt::game

