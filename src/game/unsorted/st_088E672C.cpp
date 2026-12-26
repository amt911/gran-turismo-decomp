// Structured rewrites of functions from 088E672C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Under the heap lock of the object in *holder, asks it for up to four entries (virtual +0x50) and returns 1 when enough of
// them count (all of them if arg 1 is set, else those with byte +7) and their byte +0xA matches the first one's; 1 also if the gate fails.
GT_FUNCTION(0x088E672Cu, func_088E672C, Word, (Game &game, u32 holder, u32 a1)) {
    const bool count_all = (a1 & 0xFFu) != 0u;
    Frame frame(game, 0x20u);
    if (func_088E511C(game, holder) == 0u) {
        return 1u;
    }
    gt_libc_page_heap_heap_lock(game, word(game, holder) + 0xECu);
    u32 object = word(game, holder);
    const u32 first = call_virtual(game, object, 0x50u, {object, 0xFFFFFFFFu}).v0;
    if (first == 0u) {
        gt_libc_page_heap_heap_unlock(game, word(game, holder) + 0xECu);
        return 0u;
    }
    const u32 kind = u8_at(game, first + 0xAu);
    s32 count = 0;
    u32 all_match = 1u;
    object = word(game, holder);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 entry = call_virtual(game, object, 0x50u, {object, index}).v0;
        object = word(game, holder);
        if (entry == 0u) continue;
        if (!count_all && u8_at(game, entry + 7u) == 0u) continue;
        ++count;
        if (u8_at(game, object + 0x52Bu) != 0u && s8_at(game, object + index + 0x4ACu) == 0) continue;
        if (u8_at(game, entry + 0xAu) != kind) {
            all_match = 0u;
            break;
        }
    }
    const u32 result = count < s32_at(game, object + 0x550u) ? 0u : all_match;
    gt_libc_page_heap_heap_unlock(game, object + 0xECu);
    return result;
}

// Sets the selection (signed byte +0x52E of the object in *holder) to value: under the heap lock, the current record
// (virtual +0x50 with -1) gets value at byte +9 as well. Does nothing when the selection already equals value.
GT_FUNCTION(0x088E6A14u, func_088E6A14, Void, (Game &game, u32 holder, u32 value)) {
    u32 lock;
    {
        Frame frame(game, 0x10u);
        const u32 current_object = word(game, holder);
        const s32 current = s8_at(game, current_object + 0x52Eu);
        if (static_cast<u32>(current) == value) {
            return;
        }
        gt_libc_page_heap_heap_lock(game, current_object + 0xECu);
        const u32 object = word(game, holder);
        const u32 record = call_virtual(game, object, 0x50u, {object, 0xFFFFFFFFu}).v0;
        if (record != 0u) {
            put8(game, record + 9u, value);
            const u32 updated = word(game, holder);
            put8(game, updated + 0x52Eu, value);
        }
        lock = word(game, holder) + 0xECu;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Stores the bytes arg 1 at object+0x2A1 and arg 2 at object+0x2A0; when the child at +0x2E4 exists and word +0x1C is zero,
// copies them to the child's bytes +0x3E and +0x3D.
GT_FUNCTION(0x088E7EDCu, func_088E7EDC, Void, (Game &game, u32 object, u32 second, u32 first)) {
    const u32 child = word(game, object + 0x2E4u);
    put8(game, object + 0x2A1u, second);
    put8(game, object + 0x2A0u, first);
    if (child == 0u) return;
    const u32 field_1C = word(game, object + 0x1Cu);
    if (field_1C != 0u) {
        return;
    }
    put8(game, child + 0x3Du, first);
    const u32 reloaded = word(game, object + 0x2E4u);
    put8(game, reloaded + 0x3Eu, second);
}

// Insertion sort of the 16-bit index table at object+0x138: the indices select 0x2F8-byte entries at object+0xC0, and
// 0x088E9258(entry, arg 1, previous entry, previous index) says when two neighbours swap. The count comes from 0x088D9F80.
GT_FUNCTION(0x088E9520u, func_088E9520, Void, (Game &game, u32 object, u32 context)) {
    Frame frame(game, 0x20u);
    for (s32 sorted = 1; sorted < signed_of(func_088D9F80(game, object)); ++sorted) {
        if (sorted <= 0) continue;
        for (u32 index = static_cast<u32>(sorted); index != 0u; --index) {
            const u32 offset = index * 2u;
            const u32 cell = word(game, object + 0x138u) + offset;
            const u32 previous = u16_at(game, cell - 2u);
            const u32 current = u16_at(game, cell);
            const u32 entries = word(game, object + 0xC0u);
            if (func_088E9258(game, entries + current * 0x2F8u, context, entries + previous * 0x2F8u) != 0u) {
                const u32 swap_cell = word(game, object + 0x138u) + offset;
                const u32 left = u16_at(game, swap_cell - 2u);
                const u32 right = u16_at(game, swap_cell);
                put16(game, swap_cell, left);
                put16(game, word(game, object + 0x138u) + offset - 2u, right);
            }
        }
    }
}

// Resets both 16-bit index tables (object+0x138 and +0x140) to 0, 1, 2, ..., clears word +0x144, runs 0x088E9614, then tells
// every entry (0x088DA788 of its index) its position through 0x088D0924.
GT_FUNCTION(0x088E96F4u, func_088E96F4, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    for (s32 index = 0; index < signed_of(func_088D9F80(game, object)); ++index) {
        put16(game, word(game, object + 0x138u) + index * 2u, static_cast<u32>(index));
        put16(game, word(game, object + 0x140u) + index * 2u, static_cast<u32>(index));
    }
    put(game, object + 0x144u, 0u);
    func_088E9614(game, object);
    for (s32 index = 0; index < signed_of(func_088D9F80(game, object)); ++index) {
        const u32 entry_index = u16_at(game, word(game, object + 0x138u) + index * 2u);
        const u32 entry = func_088DA788(game, object, entry_index);
        func_088D0924(game, entry, static_cast<u32>(index));
    }
}

// Picks a start index (online: around the middle of the list; else the first index 0x088DB2C8 accepts), then for every
// active entry of kind 1 that 0x088E85E8 accepts calls 0x088E9838(object, start, index).
GT_FUNCTION(0x088E9A6Cu, func_088E9A6C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    u32 start;
    if (RaceParameter_online_on(game, object + 4u) != 0u) {
        const s32 middle = signed_of(func_088D9F80(game, object)) / 2 - 1;
        start = func_088DA170(game, object, static_cast<u32>(middle > 0 ? middle : 0));
    } else {
        for (s32 index = 0;; ++index) {
            if (!(index < signed_of(func_088D9F80(game, object)))) {
                return;
            }
            if (func_088DB2C8(game, object, static_cast<u32>(index)) != 0u) {
                start = static_cast<u32>(index);
                break;
            }
        }
    }
    if (signed_of(start) < 0) {
        return;
    }
    for (s32 index = 0; index < signed_of(func_088D9F80(game, object)); ++index) {
        const u32 entry = word(game, object + 0xC0u) + index * 0x2F8u;
        if (word(game, entry + 0xCu) == 0u || word(game, entry + 4u) != 1u) continue;
        if (func_088E85E8(game, entry) != 0u) {
            func_088E9838(game, object, start, static_cast<u32>(index));
        }
    }
}

// Builds a 0x234-byte request on the stack (name, payload, kind, sender) and hands it with the flag (arg 1) to the
// manager's virtual +0x28; when accepted, clears the words +0x560..+0x574 and returns 1, else 0.
GT_FUNCTION(0x088EAC34u, func_088EAC34, Word, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x260u);
    const u32 gate_manager = word(game, object + 0x538u);
    const u32 flag = a1 & 0xFFu;
    if (call_virtual(game, gate_manager, 0x9Cu, {gate_manager}).v0 == 0u) {
        return 0u;
    }
    gt_libc_memset(game, frame.at(0u), 0u, 0x234u);
    const u32 item = func_08B08A88(game, word(game, object + 0xA8u));
    const u32 source = word(game, object + 0xA8u);
    put(game, frame.at(0u), item);
    const u32 head = func_08B089F8(game, source);
    put8(game, frame.at(4u), head);
    func_08B7C830(game, frame.at(5u), 0x08C89F2Cu, 0x20u);
    const u32 size = func_088D4808(game);
    const u32 payload = func_08B08AC0(game, word(game, object + 0xA8u));
    gt_libc_memcpy(game, frame.at(0x25u), payload, size);
    const u32 kind_source = word(game, object + 0xA8u);
    put(game, frame.at(0x228u), size);
    const u32 kind = func_08B08A70(game, kind_source);
    const u32 manager = word(game, object + 0x538u);
    put16(game, frame.at(0x22Cu), kind);
    put(game, frame.at(0x230u), object);
    const u32 key = word(game, object + 0xA8u);
    const u32 table = word(game, manager);
    const u32 handler = word(game, table + 0x28u);
    const u32 owner = func_08B08AC0(game, key);
    if (call_address(game, handler, {manager, frame.at(0u), key, owner, size, flag}).v0 == 0u) {
        return 0u;
    }
    put(game, object + 0x574u, 0u);
    put(game, object + 0x560u, 0u);
    put(game, object + 0x564u, 0u);
    put(game, object + 0x568u, 0u);
    put(game, object + 0x570u, 0u);
    return 1u;
}

// Under the heap lock: the current record (virtual +0x50 with -1) takes the manager's value at +0x1C and two flags saying
// whether its nonzero bytes among +0..+3 reach bytes +8 / +9; the four slots at +0x5A8 give the object's bytes +0x5B8 / +0x5B9.
GT_FUNCTION(0x088EB530u, func_088EB530, Void, (Game &game, u32 object)) {
    const u32 lock = object + 0xECu;
    {
        Frame frame(game, 0x10u);
        const u32 record = call_virtual(game, object, 0x50u, {object, 0xFFFFFFFFu}).v0;
        gt_libc_page_heap_heap_lock(game, lock);
        if (record != 0u) {
            const u32 manager = word(game, object + 0x538u);
            put16(game, record + 0x1Cu, call_virtual(game, manager, 0x98u, {manager}).v0);
            s32 used = 0;
            for (u32 i = 0u; i != 4u; ++i) used += u8_at(game, record + i) != 0u ? 1 : 0;
            const u32 limit_9 = u8_at(game, record + 9u);
            const u32 limit_8 = u8_at(game, record + 8u);
            const u32 reaches_9 = used >= signed_of(limit_9) ? 1u : 0u;
            u32 last_loaded = used >= signed_of(limit_8) ? 1u : 0u;  // what v0 holds on the way out
            put8(game, record + 5u, last_loaded);
            put8(game, record + 4u, reaches_9);
            u32 flag_5B8 = 1u;
            u32 flag_5B9 = 1u;
            for (u32 i = 0u; i != 4u; ++i) {
                const u32 slot = word(game, object + 0x5A8u + i * 4u);
                if (slot == 0u) continue;
                last_loaded = u8_at(game, slot + 6u);
                if (last_loaded != 0u) continue;
                last_loaded = u8_at(game, slot + 4u);
                if (last_loaded == 0u) {
                    flag_5B8 = 0u;
                    continue;
                }
                last_loaded = u8_at(game, slot + 5u);
                if (last_loaded == 0u) flag_5B9 = 0u;
            }
            put8(game, object + 0x5B9u, flag_5B9);
            put8(game, object + 0x5B8u, flag_5B8);
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Once (byte +0x588): fetches four values from the manager at +0x538 into +0x578..+0x584, then registers up to two records
// built on the stack (global 0x08CE9C54, and words +0x590 / +0x594). Returns 1.
GT_FUNCTION(0x088EBD38u, func_088EBD38, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x30u);
    if (u8_at(game, object + 0x588u) == 0u) {
        u32 manager = word(game, object + 0x538u);
        put(game, object + 0x578u, call_virtual(game, manager, 0x78u, {manager, 0x08CDD564u, object}).v0);
        manager = word(game, object + 0x538u);
        put(game, object + 0x580u, call_virtual(game, manager, 0x78u, {manager, 0x08CDD3E8u, object}).v0);
        manager = word(game, object + 0x538u);
        put(game, object + 0x57Cu, call_virtual(game, manager, 0x7Cu, {manager, 0x08CDD3CCu, object}).v0);
        manager = word(game, object + 0x538u);
        put(game, object + 0x584u, call_virtual(game, manager, 0x7Cu, {manager, 0x08CDD3B0u, object}).v0);

        const u32 global_value = word(game, 0x08CE9C54u);
        if (global_value != 0u) {
            manager = word(game, object + 0x538u);
            put(game, frame.at(0u), 0x08CA0B24u);
            put(game, frame.at(4u), global_value);
            put(game, frame.at(8u), 0x3E8u);
            put(game, frame.at(0xCu), 6u);
            put8(game, frame.at(0x11u), 1u);
            put8(game, frame.at(0x10u), 1u);
            put(game, frame.at(0x14u), 0u);
            put(game, frame.at(0x18u), 0u);
            put(game, 0x08CDD3ACu, call_virtual(game, manager, 0x7Cu, {manager, frame.at(0u), object}).v0);
        }

        const u32 detail = word(game, object + 0x590u);
        if (detail != 0u) {
            const u32 detail_value = word(game, object + 0x594u);
            manager = word(game, object + 0x538u);
            put(game, frame.at(0u), 0x08CA0B34u);
            put(game, frame.at(4u), detail);
            put(game, frame.at(0xCu), 9u);
            put(game, frame.at(8u), detail_value);
            put8(game, frame.at(0x10u), 0u);
            put8(game, frame.at(0x11u), 0u);
            put(game, frame.at(0x14u), 0u);
            put(game, frame.at(0x18u), 0u);
            put(game, object + 0x58Cu, call_virtual(game, manager, 0x7Cu, {manager, frame.at(0u), object}).v0);
        }
    }
    put8(game, object + 0x588u, 1u);
    return 1u;
}

// Polls the manager at +0x538 (flag = arg 1). While virtual +0xA8 is 0 it counts polls at +0x560: past 60 * index it reports
// error 0x1F. Returns 0 (failed or waiting on +0x38), 1 (still waiting) or 2 (done, poll count cleared).
GT_FUNCTION(0x088EBEB8u, func_088EBEB8, Word, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 flag = a1 & 0xFFu;
    const u32 session = func_08B0979C(game);
    const u32 index = func_08B099A4(game, session, 0u);
    u32 manager = word(game, object + 0x538u);
    const u32 limit = index * 60u;
    if (call_virtual(game, manager, 0xA8u, {manager}).v0 == 0u) {
        const u32 polls = word(game, object + 0x560u) + 1u;
        put(game, object + 0x560u, polls);
        if (limit < polls) {
            func_08B0A998(game, 0x1Fu);
            return 0u;
        } else {
            return 1u;
        }
    }
    manager = word(game, object + 0x538u);
    if (signed_of(call_virtual(game, manager, 0xA8u, {manager}).v0) < 0) {
        func_08B0A998(game, 0x20u);
        return 0u;
    }
    manager = word(game, object + 0x538u);
    if (call_virtual(game, manager, 0xA8u, {manager}).v0 != 1u) {
        return 1u;
    }
    manager = word(game, object + 0x538u);
    if (call_virtual(game, manager, 0xA0u, {manager}).v0 == 0u) {
        manager = word(game, object + 0x538u);
        const u32 key = word(game, object + 0xA8u);
        if (call_virtual(game, manager, 0x38u, {manager, key, flag}).v0 == 0u) {
            return 0u;
        }
    }
    put(game, object + 0x560u, 0u);
    return 2u;
}

// Releases slot `index` of the object (arg 2): 0x08B0A340 gets the record at +0x5A8 (name +0xB, word +0x38), then under the
// heap lock the id at +0x598 becomes -1 and the record pointer null.
GT_FUNCTION(0x088EC3C4u, func_088EC3C4, Word, (Game &game, u32 index, u32, u32 object)) {
    const u32 slot = object + index * 4u;
    const u32 lock = object + 0xECu;
    {
        Frame frame(game, 0x10u);
        const u32 session = func_08B0979C(game);
        const u32 record = word(game, slot + 0x5A8u);
        func_08B0A340(game, session, record + 0xBu, word(game, record + 0x38u));
        gt_libc_page_heap_heap_lock(game, lock);
        put(game, slot + 0x598u, 0xFFFFFFFFu);
        put(game, slot + 0x5A8u, 0u);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Creates a session entry: fills a description on the stack (virtual +0x18 pair, names), asks the manager at +0x538 for a new
// id (virtual +0x68), its slot (+0x90) and its record (+0x70), and stores them at +0x598 / +0x5A8 under the heap lock.
GT_FUNCTION(0x088EC42Cu, func_088EC42C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x90u);
    const u32 options = frame.at(0x28u);
    const u32 lock = object + 0xECu;
    gt_libc_memset(game, options, 0u, 0x40u);
    const GuestResult both = call_virtual(game, object, 0x18u, {object, 0u});
    const u32 pair_low = both.v0;
    const u32 pair_high = both.v1;
    put(game, frame.at(0x48u), pair_low);
    put(game, frame.at(0x4Cu), pair_high);
    put8(game, frame.at(0x32u), 0xFFu);
    const u32 session = func_08B0979C(game);
    const u32 text = func_08B09974(game, session);
    func_08B7C830(game, frame.at(0x33u), text, 0x11u);
    func_08B09F98(game, frame.at(0u));
    func_08B09528(game);
    const u32 value_60 = func_08B09530(game, frame.at(0u));
    u32 manager = word(game, object + 0x538u);
    put(game, frame.at(0x60u), value_60);
    const u32 field_584 = static_cast<u32>(s16_at(game, object + 0x584u));
    const u32 id = call_virtual(game, manager, 0x68u, {manager, field_584, 0x08CA0AC0u, 0u, options, 0u}).v0;
    manager = word(game, object + 0x538u);
    const u32 index = call_virtual(game, manager, 0x90u, {manager}).v0;
    manager = word(game, object + 0x538u);
    const u32 slot = object + index * 4u;
    const u32 record = call_virtual(game, manager, 0x70u, {manager, id}).v0;
    gt_libc_page_heap_heap_lock(game, lock);
    put(game, slot + 0x5A8u, record);
    put(game, slot + 0x598u, id);
    gt_libc_page_heap_heap_unlock(game, lock);
    func_08B09290(game);
}

} // namespace gt::game
