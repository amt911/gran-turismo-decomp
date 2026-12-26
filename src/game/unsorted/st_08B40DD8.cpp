// Structured rewrites of functions from 08B40DD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B40DD8 {

using namespace gt::game::structured;

namespace {

// The slot table of these functions: entry pointers at +0, ids at +0x200, live flags at +0x400, the slot count at +0x480.
static u32 find_slot_by_id_127(Runtime &rt, u32 table, u32 count, u32 id) {
    for (u32 slot = 0u; slot != count; ++slot) {
        if (u8_at(rt, table + 0x400u + slot) != 0u && word(rt, table + 0x200u + slot * 4u) == id) return slot;
    }
    return count;
}

static u32 find_first_slot_127(Runtime &rt, u32 table, u32 count) {
    for (u32 slot = 0u; slot != count; ++slot) {
        if (u8_at(rt, table + 0x400u + slot) != 0u) return slot;
    }
    return count;
}

// The entry of the first live slot from `first` to the last of the 128 that has one, or 0.
static u32 next_entry_127(Runtime &rt, u32 table, u32 first, u32 count) {
    for (u32 slot = first; slot < 0x80u; ++slot) {
        if (signed_of(slot) >= signed_of(count) || u8_at(rt, table + 0x400u + slot) == 0u) continue;
        const u32 entry = word(rt, table + slot * 4u);
        if (entry != 0u) return entry;
    }
    return 0u;
}

} // namespace

} // namespace st_08B40DD8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B40DD8;

// Advances the state machine of every record in the list of the object (a0). Returns 1 when no record has its byte +4 set.
GT_FUNCTION(0x08B40DD8u, func_08B40DD8, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    u32 node = func_08B3F3C8(game, object + 0x8DCu);
    if (node == 0u) {
        return 1u;
    }
    u32 all_clear = 1u;
    for (; node != 0u; node = word(game, node + 8u)) {
        const u32 record = word(game, node);
        const u32 busy = u8_at(game, record + 4u);
        u32 state = word(game, record + 0x28u);
        if (busy != 0u) all_clear = 0u;
        if (state == 2u) {
            const u32 name = record + 0x12u;
            func_08B3FA3C(game, name, 20000u);
            const u32 holder = word(game, object + 0xB0u);
            const u32 handle = call_virtual(game, holder, 0x44u, {holder, name, 1u}).v0;
            if (signed_of(handle) < 0) {
                put(game, record + 0x28u, 6u);
                put(game, record + 0xCu, 0xFFFFFFFFu);
                continue;
            }
            put(game, record + 0xCu, handle);
            state = 3u;
            put(game, record + 0x28u, state);
        }
        if (state != 3u) continue;
        const u32 handle = word(game, record + 0xCu);
        if (signed_of(handle) < 0) continue;
        const u32 holder = word(game, object + 0xB0u);
        const u32 status = call_virtual(game, holder, 0x48u, {holder, handle}).v0;
        if (status == 1u) {
            const u32 finished = word(game, record + 0xCu);
            put(game, record + 0x28u, 4u);
            put(game, record + 8u, finished);
        } else if (signed_of(status) < 0) {
            put(game, record + 0xCu, 0xFFFFFFFFu);
            put(game, record + 0x28u, 6u);
        }
    }
    return all_clear;
}

// Asks the device of the object (a0, pointer at +0xB0) for 0x4E9C and, if it answers, sends it request 0x4E9B with a
// block built on the stack. Returns 1 when that request's result is not zero.
GT_FUNCTION(0x08B40FD4u, func_08B40FD4, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x540u);
    const u32 device = word(game, object + 0xB0u);
    const u32 status = call_virtual(game, device, 0x54u, {device, 0x4E9Cu, 0u, 0u}).v0;
    u32 accepted = 0u;
    if (signed_of(status) >= 0) {
        const u32 request = frame.at(0u);
        func_08B47AB8(game, request);
        const u32 target = word(game, object + 0xB0u);
        put(game, frame.at(0x14u), 5u);
        const u32 method = word(game, word(game, target) + 0x58u);
        const u32 data = func_08B47BC0(game, request, 0u);
        const u32 size = func_08B47BB4(game, request);
        const u32 answer = call_address(game, method, {target, data, size, 0x4E9Bu}).v0;
        accepted = answer != 0u ? 1u : 0u;
        func_08B47ACC(game);
    }
    return accepted;
}

// When the object (a0) reports ready (virtual +0x24), sets up the record held in slot a2 with type byte t1, copies t0
// bytes from a3 into the object. Returns 1 when it ran, 0 when not ready.
GT_FUNCTION(0x08B41084u, func_08B41084, Word, (Game &game, u32 object, u32 a1, u32 slot, u32 data, u32 size, u32 a5)) {
    const u32 type = a5 & 0xFFu;
    Frame frame(game, 0x20u);
    if (call_virtual(game, object, 0x24u, {object, a1}).v0 == 0u) {
        return 0u;
    }
    const u32 record = word(game, slot);
    func_08B089A8(game, record, 0x100u, type);
    put8(game, record + 0x38u, 1u);
    const u32 name = func_08B08998(game, record, type);
    func_08B3F7CC(game, name, object + 0xBB8u);
    if (data != 0u && size != 0u) {
        gt_libc_memcpy(game, object + 0xBD2u, data, size);
        put(game, object + 0xCD4u, size);
    }
    put8(game, object + 0xACu, type);
    const u32 kind = func_08B08A58(game, slot);
    put8(game, object + 0x936u, kind);
    return 1u;
}

// Hands the record held in slot a1, with type byte a2, to the object (a0, virtual +0x34). Returns 1 when accepted.
GT_FUNCTION(0x08B4115Cu, func_08B4115C, Word, (Game &game, u32 object, u32 slot, u32 a2)) {
    const u32 type = a2 & 0xFFu;
    Frame frame(game, 0x10u);
    const u32 record = word(game, slot);
    const u32 kind = func_08B08A58(game, slot);
    const u32 table = word(game, object);
    put8(game, object + 0x936u, kind);
    const u32 handler = word(game, table + 0x34u);
    const u32 name = func_08B08998(game, record, type);
    u32 accepted = 0u;
    if (call_address(game, handler, {object, name}).v0 != 0u) {
        put8(game, object + 0xACu, type);
        accepted = 1u;
    }
    return accepted;
}

// Under the lock of the object (a0): finds the record for a1 and passes it with a2, a3, t0 and byte t1 to 0x08B40950.
// Returns that result, or 0 when there is no record.
GT_FUNCTION(0x08B411D4u, func_08B411D4, Word, (Game &game, u32 object, u32 key, u32 data, u32 size, u32 extra, u32 a5)) {
    const u32 type = a5 & 0xFFu;
    const u32 lock = object + 0x12Cu;
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 record = func_08B3EE18(game, object + 0x8DCu, key);
    u32 result = 0u;
    if (record != 0u) result = func_08B40950(game, object, record, data, size, extra, type);
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// Refills the record held in slot a1 for the object (a0): builds a temporary on the stack, copies it to record +0x10
// and stores the answer of the object's virtual +0x98 at record +0x38.
GT_FUNCTION(0x08B41288u, func_08B41288, Void, (Game &game, u32 object, u32 slot)) {
    Frame frame(game, 0x40u);
    const u32 temporary = frame.at(0u);
    const u32 record = word(game, slot);
    func_08B09F98(game, temporary);
    func_08B0979C(game);
    func_08B09528(game);
    func_08B09298(game, record + 0x10u, temporary);
    func_08B089A8(game, record, 0x100u, u8_at(game, object + 0xACu));
    const u32 answer = call_virtual(game, object, 0x98u, {object}).v0;
    put8(game, record + 0x38u, answer);
    const u32 name = func_08B08998(game, record, u8_at(game, object + 0xACu));
    func_08B3F7CC(game, name, object + 0xBB8u);
    func_08B09290(game);
}

// Under the lock of the object (a0): looks up id a1 in its slot table and returns word +4 of what the slot's entry
// points to, or 0 when there is none.
GT_FUNCTION(0x08B415E4u, func_08B415E4, Word, (Game &game, u32 object, u32 id)) {
    const u32 lock = object + 0x12Cu;
    const u32 table = object + 0x454u;
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 count = word(game, table + 0x480u);
    const u32 slot = find_slot_by_id_127(game, table, count, id);
    u32 record = 0u;
    if (slot != count) {
        const u32 entry = word(game, table + slot * 4u);
        if (entry != 0u) record = word(game, entry);
    }
    u32 result = 0u;
    if (record != 0u) result = word(game, record + 4u);
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// Handles a message (a3, total length t0, packet a1) for the object (a0): when the length is consistent and the id at
// message +8 has a slot whose record accepts its sequence (+0x10, +0x14), forwards the data to 0x08B3E670.
GT_FUNCTION(0x08B41834u, func_08B41834, Void, (Game &game, u32 object, u32 packet, u32, u32 message, u32 length)) {
    u32 record, data, sequence_low, sequence_high, count, id;
    {
        Frame frame(game, 0x10u);
        if (length < 0x18u) {
            return;
        }
        if (word(game, message + 0xCu) != length - 0x18u) {
            return;
        }
        data = func_08B47B54(game, word(game, packet + 0x10u), 0x18u);
        const u32 table = object + 0x454u;
        count = word(game, table + 0x480u);
        id = u16_at(game, message + 8u);
        if (count == 0u) return;
        u32 slot = 0u;
        u32 last_read = 0u;  // v0 when the search fails: the last flag (0) or the last id looked at
        for (; slot != count; ++slot) {
            last_read = u8_at(game, table + 0x400u + slot);
            if (last_read == 0u) continue;
            last_read = word(game, table + 0x200u + slot * 4u);
            if (id == last_read) break;
        }
        if (slot == count) {
            return;
        }
        const u32 entry = word(game, table + slot * 4u);
        if (entry == 0u) return;
        record = word(game, entry);
        if (record == 0u) return;
        const u32 ordered = u8_at(game, record + 0x15u);
        sequence_low = word(game, message + 0x10u);
        sequence_high = word(game, message + 0x14u);
        if (ordered != 0u) {
            const s32 expected_high = s32_at(game, record + 0x1Cu);
            if (expected_high >= signed_of(sequence_high)) {
                if (expected_high != signed_of(sequence_high)) return;
                if (word(game, record + 0x18u) >= sequence_low) return;
            }
        }
    }
    func_08B3E670(game, record, data, sequence_low, sequence_high);
}

// Handles an open request (a1: word at +0, name at +0x1A) for the object (a0): creates a new record, or refreshes the
// records that match the name. Returns 0 when the named record is in state 3 or 4 or the creation fails, else 1.
GT_FUNCTION(0x08B41954u, func_08B41954, Word, (Game &game, u32 object, u32 request, u32, u32, u32, u32, u32, u32)) {
    const u32 name = request + 0x1Au;
    const u32 records = object + 0x8DCu;
    Frame frame(game, 0x30u);
    const u32 existing = func_08B3F144(game, records, name);
    if (existing != 0u && word(game, existing + 0x28u) - 3u < 2u) {
        return 0u;
    }
    if (call_virtual(game, object, 0xA0u, {object}).v0 != 0u) {
        const u32 handle = func_08B402E4(game, object, name, word(game, request), 0u, 0xFFFFFFFFu);
        if (signed_of(handle) <= 0) {
            return 0u;
        }
        const u32 record = func_08B3EE8C(game, records, handle);
        put(game, record + 0x28u, 4u);
        const u32 device = word(game, object + 0xB0u);
        const GuestResult both = call_virtual(game, device, 0x20u, {device});
        const u32 now_low = both.v0;
        const u32 now_high = both.v1;
        const u32 delay_low = word(game, object + 0x920u);
        const u32 delay_high = word(game, object + 0x924u);
        const u32 low = now_low + delay_low;
        const u32 carry = low < now_low ? 1u : 0u;
        put(game, record + 0x48u, low);
        put(game, record + 0x4Cu, carry + now_high + delay_high);
    } else {
        for (u32 node = func_08B3F3C8(game, records); node != 0u; node = word(game, node + 8u)) {
            const u32 record = word(game, node);
            const u32 record_name = record + 0x12u;
            if (func_08B3F980(game, record_name, name) != 0u) {
                put(game, record + 8u, word(game, request));
                func_08B3F7CC(game, record_name, name);
                if (word(game, record + 0x28u) != 3u) put(game, record + 0x28u, 4u);
            }
        }
    }
    func_08B402AC(game, object);
    return 1u;
}

// Under the lock of the object (a0): removes the entry with id a1 (-1: the chain from the first live slot) from the slot
// table, relinking its neighbours, and destroys its record. Returns 1 when a record was removed, else 0.
GT_FUNCTION(0x08B41AF4u, func_08B41AF4, Word, (Game &game, u32 object, u32 id)) {
    const u32 lock = object + 0x12Cu;
    const u32 table = object + 0x454u;
    const u32 pool = object + 0xCCu;
    Frame frame(game, 0x30u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 slots = word(game, table + 0x480u);
    const u32 start = id != 0xFFFFFFFFu ? find_slot_by_id_127(game, table, slots, id) : find_first_slot_127(game, table, slots);
    u32 entry = start != slots ? word(game, table + start * 4u) : 0u;
    u32 record = entry != 0u ? word(game, entry) : 0u;
    if (record == 0u) {
        gt_libc_page_heap_heap_unlock(game, lock);
        return 0u;
    }
    while (true) {
        const s32 pending = s16_at(game, record + 0x28u);
        if (pending >= 0) {
            const u32 holder = func_08B3EBD0(game, object + 0x154u, static_cast<u32>(pending));
            if (holder != 0u && word(game, holder + 0x10u) != 0u) {
                const u32 channel = static_cast<u32>(s16_at(game, record + 0x16u));
                func_08B3ED24(game, holder, channel, static_cast<u32>(s16_at(game, record)));
            }
        }
        const u32 count = word(game, table + 0x480u);
        const u32 record_id = static_cast<u32>(s16_at(game, record));
        const u32 slot = find_slot_by_id_127(game, table, count, record_id);
        if (slot != count) {
            const u32 used = word(game, table + 0x484u) - 1u;
            put(game, table + slot * 4u, 0u);
            put8(game, table + 0x400u + slot, 0u);
            put(game, table + 0x484u, used);
            u32 previous = 0u;
            for (s32 before = signed_of(slot) - 1; before >= 0; --before) {
                const u32 index = static_cast<u32>(before);
                if (before >= signed_of(count) || u8_at(game, table + 0x400u + index) == 0u) continue;
                previous = word(game, table + index * 4u);
                if (previous != 0u) break;
            }
            const u32 next = next_entry_127(game, table, slot + 1u, count);
            if (previous != 0u) {
                if (next != 0u) put(game, next + 4u, previous);
                put(game, previous + 8u, next);
            } else if (next != 0u) {
                put(game, next + 4u, 0u);
            }
        }
        func_08B3E5F8(game, record);
        func_08B2CE7C(game, pool, record);
        if (id != 0xFFFFFFFFu) break;
        const u32 following = word(game, entry + 8u);
        func_08B2CE7C(game, pool, entry);
        if (following == 0u) break;
        record = word(game, following);
        if (record == 0u) break;
        entry = following;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    return 1u;
}

// Under the lock of the object (a0): removes (0x08B41AF4) every record of group a1 (signed halfword) whose byte +8 is
// clear, walking the chain from the first live slot. Returns 0 when a removal fails, else 1.
GT_FUNCTION(0x08B41E58u, func_08B41E58, Void, (Game &game, u32 object, u32 a1)) {
    const s32 group = static_cast<s16>(a1);
    const u32 lock = object + 0x12Cu;
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 table = object + 0x454u;
    const u32 count = word(game, table + 0x480u);
    u32 result = 1u;
    const u32 slot = find_first_slot_127(game, table, count);
    if (slot != count) {
        for (u32 entry = word(game, table + slot * 4u); entry != 0u; entry = word(game, entry + 8u)) {
            const u32 record = word(game, entry);
            if (record == 0u || s16_at(game, record + 0x16u) != group || u8_at(game, record + 8u) != 0u) continue;
            const u32 id = static_cast<u32>(s16_at(game, record));
            if (func_08B41AF4(game, object, id) == 0u) result = 0u;
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
