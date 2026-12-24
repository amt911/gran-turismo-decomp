// Structured rewrites of functions from 08B40DD8 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Advances the state machine of every record in the list of the object (a0). Returns 1 when no record has its byte +4 set.
void func_08B40DD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    u32 node = call(rt, ctx, 0x08B3F3C8u, {object + 0x8DCu});
    if (node == 0u) {
        give(ctx, 1u);
        return;
    }
    u32 all_clear = 1u;
    for (; node != 0u; node = word(rt, node + 8u)) {
        const u32 record = word(rt, node);
        const u32 busy = u8_at(rt, record + 4u);
        u32 state = word(rt, record + 0x28u);
        if (busy != 0u) all_clear = 0u;
        if (state == 2u) {
            const u32 name = record + 0x12u;
            call(rt, ctx, 0x08B3FA3Cu, {name, 20000u});
            const u32 holder = word(rt, object + 0xB0u);
            const u32 handle = call_virtual(rt, ctx, holder, 0x44u, {holder, name, 1u});
            if (signed_of(handle) < 0) {
                put(rt, record + 0x28u, 6u);
                put(rt, record + 0xCu, 0xFFFFFFFFu);
                continue;
            }
            put(rt, record + 0xCu, handle);
            state = 3u;
            put(rt, record + 0x28u, state);
        }
        if (state != 3u) continue;
        const u32 handle = word(rt, record + 0xCu);
        if (signed_of(handle) < 0) continue;
        const u32 holder = word(rt, object + 0xB0u);
        const u32 status = call_virtual(rt, ctx, holder, 0x48u, {holder, handle});
        if (status == 1u) {
            const u32 finished = word(rt, record + 0xCu);
            put(rt, record + 0x28u, 4u);
            put(rt, record + 8u, finished);
        } else if (signed_of(status) < 0) {
            put(rt, record + 0xCu, 0xFFFFFFFFu);
            put(rt, record + 0x28u, 6u);
        }
    }
    give(ctx, all_clear);
}

// Asks the device of the object (a0, pointer at +0xB0) for 0x4E9C and, if it answers, sends it request 0x4E9B with a
// block built on the stack. Returns 1 when that request's result is not zero.
void func_08B40FD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x540u);
    const u32 device = word(rt, object + 0xB0u);
    const u32 status = call_virtual(rt, ctx, device, 0x54u, {device, 0x4E9Cu, 0u, 0u});
    u32 accepted = 0u;
    if (signed_of(status) >= 0) {
        const u32 request = frame.at(0u);
        call(rt, ctx, 0x08B47AB8u, {request});
        const u32 target = word(rt, object + 0xB0u);
        put(rt, frame.at(0x14u), 5u);
        const u32 method = word(rt, word(rt, target) + 0x58u);
        const u32 data = call(rt, ctx, 0x08B47BC0u, {request, 0u});
        const u32 size = call(rt, ctx, 0x08B47BB4u, {request});
        const u32 answer = call(rt, ctx, method, {target, data, size, 0x4E9Bu});
        accepted = answer != 0u ? 1u : 0u;
        call(rt, ctx, 0x08B47ACCu, {request});
    }
    give(ctx, accepted);
}

// When the object (a0) reports ready (virtual +0x24), sets up the record held in slot a2 with type byte t1, copies t0
// bytes from a3 into the object. Returns 1 when it ran, 0 when not ready.
void func_08B41084(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 slot = argument(ctx, 2);
    const u32 data = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    const u32 type = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    if (call_virtual(rt, ctx, object, 0x24u, {object}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 record = word(rt, slot);
    call(rt, ctx, 0x08B089A8u, {record, 0x100u, type});
    put8(rt, record + 0x38u, 1u);
    const u32 name = call(rt, ctx, 0x08B08998u, {record, type});
    call(rt, ctx, 0x08B3F7CCu, {name, object + 0xBB8u});
    if (data != 0u && size != 0u) {
        call(rt, ctx, guest::memcpy, {object + 0xBD2u, data, size});
        put(rt, object + 0xCD4u, size);
    }
    put8(rt, object + 0xACu, type);
    const u32 kind = call(rt, ctx, 0x08B08A58u, {slot});
    put8(rt, object + 0x936u, kind);
    give(ctx, 1u);
}

// Hands the record held in slot a1, with type byte a2, to the object (a0, virtual +0x34). Returns 1 when accepted.
void func_08B4115C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    const u32 type = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const u32 record = word(rt, slot);
    const u32 kind = call(rt, ctx, 0x08B08A58u, {slot});
    const u32 table = word(rt, object);
    put8(rt, object + 0x936u, kind);
    const u32 handler = word(rt, table + 0x34u);
    const u32 name = call(rt, ctx, 0x08B08998u, {record, type});
    u32 accepted = 0u;
    if (call(rt, ctx, handler, {object, name}) != 0u) {
        put8(rt, object + 0xACu, type);
        accepted = 1u;
    }
    give(ctx, accepted);
}

// Under the lock of the object (a0): finds the record for a1 and passes it with a2, a3, t0 and byte t1 to 0x08B40950.
// Returns that result, or 0 when there is no record.
void func_08B411D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 data = argument(ctx, 2);
    const u32 size = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    const u32 type = argument(ctx, 5) & 0xFFu;
    const u32 lock = object + 0x12Cu;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 record = call(rt, ctx, 0x08B3EE18u, {object + 0x8DCu, key});
    u32 result = 0u;
    if (record != 0u) result = call(rt, ctx, 0x08B40950u, {object, record, data, size, extra, type});
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, result);
}

// Refills the record held in slot a1 for the object (a0): builds a temporary on the stack, copies it to record +0x10
// and stores the answer of the object's virtual +0x98 at record +0x38.
void func_08B41288(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 temporary = frame.at(0u);
    const u32 record = word(rt, slot);
    call(rt, ctx, 0x08B09F98u, {temporary});
    const u32 source = call(rt, ctx, 0x08B0979Cu);
    call(rt, ctx, 0x08B09528u, {source, temporary});
    call(rt, ctx, 0x08B09298u, {record + 0x10u, temporary});
    call(rt, ctx, 0x08B089A8u, {record, 0x100u, u8_at(rt, object + 0xACu)});
    const u32 answer = call_virtual(rt, ctx, object, 0x98u, {object});
    put8(rt, record + 0x38u, answer);
    const u32 name = call(rt, ctx, 0x08B08998u, {record, u8_at(rt, object + 0xACu)});
    call(rt, ctx, 0x08B3F7CCu, {name, object + 0xBB8u});
    call(rt, ctx, 0x08B09290u, {temporary});
}

// Under the lock of the object (a0): looks up id a1 in its slot table and returns word +4 of what the slot's entry
// points to, or 0 when there is none.
void func_08B415E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 id = argument(ctx, 1);
    const u32 lock = object + 0x12Cu;
    const u32 table = object + 0x454u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 count = word(rt, table + 0x480u);
    const u32 slot = find_slot_by_id_127(rt, table, count, id);
    u32 record = 0u;
    if (slot != count) {
        const u32 entry = word(rt, table + slot * 4u);
        if (entry != 0u) record = word(rt, entry);
    }
    u32 result = 0u;
    if (record != 0u) result = word(rt, record + 4u);
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, result);
}

// Handles a message (a3, total length t0, packet a1) for the object (a0): when the length is consistent and the id at
// message +8 has a slot whose record accepts its sequence (+0x10, +0x14), forwards the data to 0x08B3E670.
void func_08B41834(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 packet = argument(ctx, 1);
    const u32 message = argument(ctx, 3);
    const u32 length = argument(ctx, 4);
    u32 record, data, sequence_low, sequence_high, count, id;
    {
        GuestFrame frame(ctx, 0x10u);
        if (length < 0x18u) {
            give(ctx, 1u);
            return;
        }
        if (word(rt, message + 0xCu) != length - 0x18u) {
            give(ctx, length - 0x18u);
            return;
        }
        data = call(rt, ctx, 0x08B47B54u, {word(rt, packet + 0x10u), 0x18u});
        const u32 table = object + 0x454u;
        count = word(rt, table + 0x480u);
        id = u16_at(rt, message + 8u);
        if (count == 0u) return;
        u32 slot = 0u;
        u32 last_read = 0u;  // v0 when the search fails: the last flag (0) or the last id looked at
        for (; slot != count; ++slot) {
            last_read = u8_at(rt, table + 0x400u + slot);
            if (last_read == 0u) continue;
            last_read = word(rt, table + 0x200u + slot * 4u);
            if (id == last_read) break;
        }
        if (slot == count) {
            give(ctx, last_read);
            return;
        }
        const u32 entry = word(rt, table + slot * 4u);
        give(ctx, entry);
        if (entry == 0u) return;
        record = word(rt, entry);
        if (record == 0u) return;
        const u32 ordered = u8_at(rt, record + 0x15u);
        sequence_low = word(rt, message + 0x10u);
        sequence_high = word(rt, message + 0x14u);
        give(ctx, 0u);
        if (ordered != 0u) {
            const s32 expected_high = s32_at(rt, record + 0x1Cu);
            if (expected_high >= signed_of(sequence_high)) {
                if (expected_high != signed_of(sequence_high)) return;
                if (word(rt, record + 0x18u) >= sequence_low) return;
            }
            give(ctx, 1u);
        }
    }
    tail_call(ctx, 0x08B3E670u, {record, data, sequence_low, sequence_high, count, id});
}

// Handles an open request (a1: word at +0, name at +0x1A) for the object (a0): creates a new record, or refreshes the
// records that match the name. Returns 0 when the named record is in state 3 or 4 or the creation fails, else 1.
void func_08B41954(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    const u32 name = request + 0x1Au;
    const u32 records = object + 0x8DCu;
    GuestFrame frame(ctx, 0x30u);
    const u32 existing = call(rt, ctx, 0x08B3F144u, {records, name});
    if (existing != 0u && word(rt, existing + 0x28u) - 3u < 2u) {
        give(ctx, 0u);
        return;
    }
    if (call_virtual(rt, ctx, object, 0xA0u, {object}) != 0u) {
        const u32 handle = call(rt, ctx, 0x08B402E4u, {object, name, word(rt, request), 0u, 0xFFFFFFFFu});
        if (signed_of(handle) <= 0) {
            give(ctx, 0u);
            return;
        }
        const u32 record = call(rt, ctx, 0x08B3EE8Cu, {records, handle});
        put(rt, record + 0x28u, 4u);
        const u32 device = word(rt, object + 0xB0u);
        const u32 now_low = call_virtual(rt, ctx, device, 0x20u, {device});
        const u32 now_high = given_high(ctx);
        const u32 delay_low = word(rt, object + 0x920u);
        const u32 delay_high = word(rt, object + 0x924u);
        const u32 low = now_low + delay_low;
        const u32 carry = low < now_low ? 1u : 0u;
        put(rt, record + 0x48u, low);
        put(rt, record + 0x4Cu, carry + now_high + delay_high);
    } else {
        for (u32 node = call(rt, ctx, 0x08B3F3C8u, {records, name}); node != 0u; node = word(rt, node + 8u)) {
            const u32 record = word(rt, node);
            const u32 record_name = record + 0x12u;
            if (call(rt, ctx, 0x08B3F980u, {record_name, name}) != 0u) {
                put(rt, record + 8u, word(rt, request));
                call(rt, ctx, 0x08B3F7CCu, {record_name, name});
                if (word(rt, record + 0x28u) != 3u) put(rt, record + 0x28u, 4u);
            }
        }
    }
    call(rt, ctx, 0x08B402ACu, {object});
    give(ctx, 1u);
}

// Under the lock of the object (a0): removes the entry with id a1 (-1: the chain from the first live slot) from the slot
// table, relinking its neighbours, and destroys its record. Returns 1 when a record was removed, else 0.
void func_08B41AF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 id = argument(ctx, 1);
    const u32 lock = object + 0x12Cu;
    const u32 table = object + 0x454u;
    const u32 pool = object + 0xCCu;
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 slots = word(rt, table + 0x480u);
    const u32 start = id != 0xFFFFFFFFu ? find_slot_by_id_127(rt, table, slots, id) : find_first_slot_127(rt, table, slots);
    u32 entry = start != slots ? word(rt, table + start * 4u) : 0u;
    u32 record = entry != 0u ? word(rt, entry) : 0u;
    if (record == 0u) {
        call(rt, ctx, guest::heap_unlock, {lock});
        give(ctx, 0u);
        return;
    }
    while (true) {
        const s32 pending = s16_at(rt, record + 0x28u);
        if (pending >= 0) {
            const u32 holder = call(rt, ctx, 0x08B3EBD0u, {object + 0x154u, static_cast<u32>(pending)});
            if (holder != 0u && word(rt, holder + 0x10u) != 0u) {
                const u32 channel = static_cast<u32>(s16_at(rt, record + 0x16u));
                call(rt, ctx, 0x08B3ED24u, {holder, channel, static_cast<u32>(s16_at(rt, record))});
            }
        }
        const u32 count = word(rt, table + 0x480u);
        const u32 record_id = static_cast<u32>(s16_at(rt, record));
        const u32 slot = find_slot_by_id_127(rt, table, count, record_id);
        if (slot != count) {
            const u32 used = word(rt, table + 0x484u) - 1u;
            put(rt, table + slot * 4u, 0u);
            put8(rt, table + 0x400u + slot, 0u);
            put(rt, table + 0x484u, used);
            u32 previous = 0u;
            for (s32 before = signed_of(slot) - 1; before >= 0; --before) {
                const u32 index = static_cast<u32>(before);
                if (before >= signed_of(count) || u8_at(rt, table + 0x400u + index) == 0u) continue;
                previous = word(rt, table + index * 4u);
                if (previous != 0u) break;
            }
            const u32 next = next_entry_127(rt, table, slot + 1u, count);
            if (previous != 0u) {
                if (next != 0u) put(rt, next + 4u, previous);
                put(rt, previous + 8u, next);
            } else if (next != 0u) {
                put(rt, next + 4u, 0u);
            }
        }
        call(rt, ctx, 0x08B3E5F8u, {record});
        call(rt, ctx, 0x08B2CE7Cu, {pool, record});
        if (id != 0xFFFFFFFFu) break;
        const u32 following = word(rt, entry + 8u);
        call(rt, ctx, 0x08B2CE7Cu, {pool, entry});
        if (following == 0u) break;
        record = word(rt, following);
        if (record == 0u) break;
        entry = following;
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, 1u);
}

// Under the lock of the object (a0): removes (0x08B41AF4) every record of group a1 (signed halfword) whose byte +8 is
// clear, walking the chain from the first live slot. Returns 0 when a removal fails, else 1.
void func_08B41E58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 group = static_cast<s16>(argument(ctx, 1));
    const u32 lock = object + 0x12Cu;
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 table = object + 0x454u;
    const u32 count = word(rt, table + 0x480u);
    u32 result = 1u;
    const u32 slot = find_first_slot_127(rt, table, count);
    if (slot != count) {
        for (u32 entry = word(rt, table + slot * 4u); entry != 0u; entry = word(rt, entry + 8u)) {
            const u32 record = word(rt, entry);
            if (record == 0u || s16_at(rt, record + 0x16u) != group || u8_at(rt, record + 8u) != 0u) continue;
            const u32 id = static_cast<u32>(s16_at(rt, record));
            if (call(rt, ctx, 0x08B41AF4u, {object, id}) == 0u) result = 0u;
        }
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, result);
}

} // namespace st_08B40DD8
} // namespace gt::game

GT_DECOMP(0x08B40DD8u, gt::game::st_08B40DD8::func_08B40DD8, gt::ReturnKind::Word);
GT_DECOMP(0x08B40FD4u, gt::game::st_08B40DD8::func_08B40FD4, gt::ReturnKind::Word);
GT_DECOMP(0x08B41084u, gt::game::st_08B40DD8::func_08B41084, gt::ReturnKind::Word);
GT_DECOMP(0x08B4115Cu, gt::game::st_08B40DD8::func_08B4115C, gt::ReturnKind::Word);
GT_DECOMP(0x08B411D4u, gt::game::st_08B40DD8::func_08B411D4, gt::ReturnKind::Word);
GT_DECOMP(0x08B41288u, gt::game::st_08B40DD8::func_08B41288, gt::ReturnKind::Word);
GT_DECOMP(0x08B415E4u, gt::game::st_08B40DD8::func_08B415E4, gt::ReturnKind::Word);
GT_DECOMP(0x08B41834u, gt::game::st_08B40DD8::func_08B41834, gt::ReturnKind::Word);
GT_DECOMP(0x08B41954u, gt::game::st_08B40DD8::func_08B41954, gt::ReturnKind::Word);
GT_DECOMP(0x08B41AF4u, gt::game::st_08B40DD8::func_08B41AF4, gt::ReturnKind::Word);
GT_DECOMP(0x08B41E58u, gt::game::st_08B40DD8::func_08B41E58, gt::ReturnKind::Word);
