// Structured rewrites of functions from 088E672C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E672C {

using namespace gt::game::structured;

// Under the heap lock of the object in *holder, asks it for up to four entries (virtual +0x50) and returns 1 when enough of
// them count (all of them if arg 1 is set, else those with byte +7) and their byte +0xA matches the first one's; 1 also if the gate fails.
void func_088E672C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const bool count_all = (argument(ctx, 1) & 0xFFu) != 0u;
    GuestFrame frame(ctx, 0x20u);
    if (call(rt, ctx, 0x088E511Cu) == 0u) {
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, guest::heap_lock, {word(rt, holder) + 0xECu});
    u32 object = word(rt, holder);
    const u32 first = call_virtual(rt, ctx, object, 0x50u, {object, 0xFFFFFFFFu});
    if (first == 0u) {
        call(rt, ctx, guest::heap_unlock, {word(rt, holder) + 0xECu});
        give(ctx, 0u);
        return;
    }
    const u32 kind = u8_at(rt, first + 0xAu);
    s32 count = 0;
    u32 all_match = 1u;
    object = word(rt, holder);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 entry = call_virtual(rt, ctx, object, 0x50u, {object, index});
        object = word(rt, holder);
        if (entry == 0u) continue;
        if (!count_all && u8_at(rt, entry + 7u) == 0u) continue;
        ++count;
        if (u8_at(rt, object + 0x52Bu) != 0u && s8_at(rt, object + index + 0x4ACu) == 0) continue;
        if (u8_at(rt, entry + 0xAu) != kind) {
            all_match = 0u;
            break;
        }
    }
    const u32 result = count < s32_at(rt, object + 0x550u) ? 0u : all_match;
    call(rt, ctx, guest::heap_unlock, {object + 0xECu});
    give(ctx, result);
}

// Sets the selection (signed byte +0x52E of the object in *holder) to value: under the heap lock, the current record
// (virtual +0x50 with -1) gets value at byte +9 as well. Does nothing when the selection already equals value.
void func_088E6A14(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 lock;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 current_object = word(rt, holder);
        const s32 current = s8_at(rt, current_object + 0x52Eu);
        if (static_cast<u32>(current) == value) {
            give(ctx, static_cast<u32>(current));
            return;
        }
        call(rt, ctx, guest::heap_lock, {current_object + 0xECu});
        const u32 object = word(rt, holder);
        const u32 record = call_virtual(rt, ctx, object, 0x50u, {object, 0xFFFFFFFFu});
        if (record != 0u) {
            put8(rt, record + 9u, value);
            const u32 updated = word(rt, holder);
            give(ctx, updated);
            put8(rt, updated + 0x52Eu, value);
        }
        lock = word(rt, holder) + 0xECu;
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Stores the bytes arg 1 at object+0x2A1 and arg 2 at object+0x2A0; when the child at +0x2E4 exists and word +0x1C is zero,
// copies them to the child's bytes +0x3E and +0x3D.
void func_088E7EDC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 child = word(rt, object + 0x2E4u);
    const u32 second = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    put8(rt, object + 0x2A1u, second);
    put8(rt, object + 0x2A0u, first);
    if (child == 0u) return;
    const u32 field_1C = word(rt, object + 0x1Cu);
    if (field_1C != 0u) {
        give(ctx, field_1C);
        return;
    }
    put8(rt, child + 0x3Du, first);
    const u32 reloaded = word(rt, object + 0x2E4u);
    give(ctx, reloaded);
    put8(rt, reloaded + 0x3Eu, second);
}

// Insertion sort of the 16-bit index table at object+0x138: the indices select 0x2F8-byte entries at object+0xC0, and
// 0x088E9258(entry, arg 1, previous entry, previous index) says when two neighbours swap. The count comes from 0x088D9F80.
void func_088E9520(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    for (s32 sorted = 1; sorted < signed_of(call(rt, ctx, 0x088D9F80u, {object})); ++sorted) {
        if (sorted <= 0) continue;
        for (u32 index = static_cast<u32>(sorted); index != 0u; --index) {
            const u32 offset = index * 2u;
            const u32 cell = word(rt, object + 0x138u) + offset;
            const u32 previous = u16_at(rt, cell - 2u);
            const u32 current = u16_at(rt, cell);
            const u32 entries = word(rt, object + 0xC0u);
            if (call(rt, ctx, 0x088E9258u,
                     {entries + current * 0x2F8u, context, entries + previous * 0x2F8u, previous}) != 0u) {
                const u32 swap_cell = word(rt, object + 0x138u) + offset;
                const u32 left = u16_at(rt, swap_cell - 2u);
                const u32 right = u16_at(rt, swap_cell);
                put16(rt, swap_cell, left);
                put16(rt, word(rt, object + 0x138u) + offset - 2u, right);
            }
        }
    }
    give(ctx, 0u);
}

// Resets both 16-bit index tables (object+0x138 and +0x140) to 0, 1, 2, ..., clears word +0x144, runs 0x088E9614, then tells
// every entry (0x088DA788 of its index) its position through 0x088D0924.
void func_088E96F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    for (s32 index = 0; index < signed_of(call(rt, ctx, 0x088D9F80u, {object})); ++index) {
        put16(rt, word(rt, object + 0x138u) + index * 2u, static_cast<u32>(index));
        put16(rt, word(rt, object + 0x140u) + index * 2u, static_cast<u32>(index));
    }
    put(rt, object + 0x144u, 0u);
    call(rt, ctx, 0x088E9614u, {object});
    for (s32 index = 0; index < signed_of(call(rt, ctx, 0x088D9F80u, {object})); ++index) {
        const u32 entry_index = u16_at(rt, word(rt, object + 0x138u) + index * 2u);
        const u32 entry = call(rt, ctx, 0x088DA788u, {object, entry_index});
        call(rt, ctx, 0x088D0924u, {entry, static_cast<u32>(index)});
    }
    give(ctx, 0u);
}

// Picks a start index (online: around the middle of the list; else the first index 0x088DB2C8 accepts), then for every
// active entry of kind 1 that 0x088E85E8 accepts calls 0x088E9838(object, start, index).
void func_088E9A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 start;
    if (call(rt, ctx, guest::online_on, {object + 4u}) != 0u) {
        const s32 middle = signed_of(call(rt, ctx, 0x088D9F80u, {object})) / 2 - 1;
        start = call(rt, ctx, 0x088DA170u, {object, static_cast<u32>(middle > 0 ? middle : 0)});
    } else {
        for (s32 index = 0;; ++index) {
            if (!(index < signed_of(call(rt, ctx, 0x088D9F80u, {object})))) {
                give(ctx, 0u);
                return;
            }
            if (call(rt, ctx, 0x088DB2C8u, {object, static_cast<u32>(index)}) != 0u) {
                start = static_cast<u32>(index);
                break;
            }
        }
    }
    if (signed_of(start) < 0) {
        give(ctx, start);
        return;
    }
    for (s32 index = 0; index < signed_of(call(rt, ctx, 0x088D9F80u, {object})); ++index) {
        const u32 entry = word(rt, object + 0xC0u) + index * 0x2F8u;
        if (word(rt, entry + 0xCu) == 0u || word(rt, entry + 4u) != 1u) continue;
        if (call(rt, ctx, 0x088E85E8u, {entry}) != 0u) {
            call(rt, ctx, 0x088E9838u, {object, start, static_cast<u32>(index)});
        }
    }
    give(ctx, 0u);
}

// Builds a 0x234-byte request on the stack (name, payload, kind, sender) and hands it with the flag (arg 1) to the
// manager's virtual +0x28; when accepted, clears the words +0x560..+0x574 and returns 1, else 0.
void func_088EAC34(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x260u);
    const u32 gate_manager = word(rt, object + 0x538u);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    if (call_virtual(rt, ctx, gate_manager, 0x9Cu, {gate_manager}) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, guest::memset, {frame.at(0u), 0u, 0x234u});
    const u32 item = call(rt, ctx, 0x08B08A88u, {word(rt, object + 0xA8u)});
    const u32 source = word(rt, object + 0xA8u);
    put(rt, frame.at(0u), item);
    const u32 head = call(rt, ctx, 0x08B089F8u, {source});
    put8(rt, frame.at(4u), head);
    call(rt, ctx, 0x08B7C830u, {frame.at(5u), 0x08C89F2Cu, 0x20u});
    const u32 size = call(rt, ctx, 0x088D4808u);
    const u32 payload = call(rt, ctx, 0x08B08AC0u, {word(rt, object + 0xA8u)});
    call(rt, ctx, guest::memcpy, {frame.at(0x25u), payload, size});
    const u32 kind_source = word(rt, object + 0xA8u);
    put(rt, frame.at(0x228u), size);
    const u32 kind = call(rt, ctx, 0x08B08A70u, {kind_source});
    const u32 manager = word(rt, object + 0x538u);
    put16(rt, frame.at(0x22Cu), kind);
    put(rt, frame.at(0x230u), object);
    const u32 key = word(rt, object + 0xA8u);
    const u32 table = word(rt, manager);
    const u32 handler = word(rt, table + 0x28u);
    const u32 owner = call(rt, ctx, 0x08B08AC0u, {key});
    if (call(rt, ctx, handler, {manager, frame.at(0u), key, owner, size, flag}) == 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, object + 0x574u, 0u);
    put(rt, object + 0x560u, 0u);
    put(rt, object + 0x564u, 0u);
    put(rt, object + 0x568u, 0u);
    put(rt, object + 0x570u, 0u);
    give(ctx, 1u);
}

// Under the heap lock: the current record (virtual +0x50 with -1) takes the manager's value at +0x1C and two flags saying
// whether its nonzero bytes among +0..+3 reach bytes +8 / +9; the four slots at +0x5A8 give the object's bytes +0x5B8 / +0x5B9.
void func_088EB530(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 lock = object + 0xECu;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 record = call_virtual(rt, ctx, object, 0x50u, {object, 0xFFFFFFFFu});
        call(rt, ctx, guest::heap_lock, {lock});
        if (record != 0u) {
            const u32 manager = word(rt, object + 0x538u);
            put16(rt, record + 0x1Cu, call_virtual(rt, ctx, manager, 0x98u, {manager}));
            s32 used = 0;
            for (u32 i = 0u; i != 4u; ++i) used += u8_at(rt, record + i) != 0u ? 1 : 0;
            const u32 limit_9 = u8_at(rt, record + 9u);
            const u32 limit_8 = u8_at(rt, record + 8u);
            const u32 reaches_9 = used >= signed_of(limit_9) ? 1u : 0u;
            u32 last_loaded = used >= signed_of(limit_8) ? 1u : 0u;  // what v0 holds on the way out
            put8(rt, record + 5u, last_loaded);
            put8(rt, record + 4u, reaches_9);
            u32 flag_5B8 = 1u;
            u32 flag_5B9 = 1u;
            for (u32 i = 0u; i != 4u; ++i) {
                const u32 slot = word(rt, object + 0x5A8u + i * 4u);
                if (slot == 0u) continue;
                last_loaded = u8_at(rt, slot + 6u);
                if (last_loaded != 0u) continue;
                last_loaded = u8_at(rt, slot + 4u);
                if (last_loaded == 0u) {
                    flag_5B8 = 0u;
                    continue;
                }
                last_loaded = u8_at(rt, slot + 5u);
                if (last_loaded == 0u) flag_5B9 = 0u;
            }
            put8(rt, object + 0x5B9u, flag_5B9);
            put8(rt, object + 0x5B8u, flag_5B8);
            give(ctx, last_loaded);
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Once (byte +0x588): fetches four values from the manager at +0x538 into +0x578..+0x584, then registers up to two records
// built on the stack (global 0x08CE9C54, and words +0x590 / +0x594). Returns 1.
void func_088EBD38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    if (u8_at(rt, object + 0x588u) == 0u) {
        u32 manager = word(rt, object + 0x538u);
        put(rt, object + 0x578u, call_virtual(rt, ctx, manager, 0x78u, {manager, 0x08CDD564u, object}));
        manager = word(rt, object + 0x538u);
        put(rt, object + 0x580u, call_virtual(rt, ctx, manager, 0x78u, {manager, 0x08CDD3E8u, object}));
        manager = word(rt, object + 0x538u);
        put(rt, object + 0x57Cu, call_virtual(rt, ctx, manager, 0x7Cu, {manager, 0x08CDD3CCu, object}));
        manager = word(rt, object + 0x538u);
        put(rt, object + 0x584u, call_virtual(rt, ctx, manager, 0x7Cu, {manager, 0x08CDD3B0u, object}));

        const u32 global_value = word(rt, 0x08CE9C54u);
        if (global_value != 0u) {
            manager = word(rt, object + 0x538u);
            put(rt, frame.at(0u), 0x08CA0B24u);
            put(rt, frame.at(4u), global_value);
            put(rt, frame.at(8u), 0x3E8u);
            put(rt, frame.at(0xCu), 6u);
            put8(rt, frame.at(0x11u), 1u);
            put8(rt, frame.at(0x10u), 1u);
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x18u), 0u);
            put(rt, 0x08CDD3ACu, call_virtual(rt, ctx, manager, 0x7Cu, {manager, frame.at(0u), object}));
        }

        const u32 detail = word(rt, object + 0x590u);
        if (detail != 0u) {
            const u32 detail_value = word(rt, object + 0x594u);
            manager = word(rt, object + 0x538u);
            put(rt, frame.at(0u), 0x08CA0B34u);
            put(rt, frame.at(4u), detail);
            put(rt, frame.at(0xCu), 9u);
            put(rt, frame.at(8u), detail_value);
            put8(rt, frame.at(0x10u), 0u);
            put8(rt, frame.at(0x11u), 0u);
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x18u), 0u);
            put(rt, object + 0x58Cu, call_virtual(rt, ctx, manager, 0x7Cu, {manager, frame.at(0u), object}));
        }
    }
    give(ctx, 1u);
    put8(rt, object + 0x588u, 1u);
}

// Polls the manager at +0x538 (flag = arg 1). While virtual +0xA8 is 0 it counts polls at +0x560: past 60 * index it reports
// error 0x1F. Returns 0 (failed or waiting on +0x38), 1 (still waiting) or 2 (done, poll count cleared).
void func_088EBEB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    const u32 session = call(rt, ctx, 0x08B0979Cu);
    const u32 index = call(rt, ctx, 0x08B099A4u, {session, 0u});
    u32 manager = word(rt, object + 0x538u);
    const u32 limit = index * 60u;
    if (call_virtual(rt, ctx, manager, 0xA8u, {manager}) == 0u) {
        const u32 polls = word(rt, object + 0x560u) + 1u;
        put(rt, object + 0x560u, polls);
        if (limit < polls) {
            call(rt, ctx, 0x08B0A998u, {0x1Fu});
            give(ctx, 0u);
        } else {
            give(ctx, 1u);
        }
        return;
    }
    manager = word(rt, object + 0x538u);
    if (signed_of(call_virtual(rt, ctx, manager, 0xA8u, {manager})) < 0) {
        call(rt, ctx, 0x08B0A998u, {0x20u});
        give(ctx, 0u);
        return;
    }
    manager = word(rt, object + 0x538u);
    if (call_virtual(rt, ctx, manager, 0xA8u, {manager}) != 1u) {
        give(ctx, 1u);
        return;
    }
    manager = word(rt, object + 0x538u);
    if (call_virtual(rt, ctx, manager, 0xA0u, {manager}) == 0u) {
        manager = word(rt, object + 0x538u);
        const u32 key = word(rt, object + 0xA8u);
        if (call_virtual(rt, ctx, manager, 0x38u, {manager, key, flag}) == 0u) {
            give(ctx, 0u);
            return;
        }
    }
    put(rt, object + 0x560u, 0u);
    give(ctx, 2u);
}

// Releases slot `index` of the object (arg 2): 0x08B0A340 gets the record at +0x5A8 (name +0xB, word +0x38), then under the
// heap lock the id at +0x598 becomes -1 and the record pointer null.
void func_088EC3C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 object = argument(ctx, 2);
    const u32 slot = object + index * 4u;
    const u32 lock = object + 0xECu;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 session = call(rt, ctx, 0x08B0979Cu);
        const u32 record = word(rt, slot + 0x5A8u);
        call(rt, ctx, 0x08B0A340u, {session, record + 0xBu, word(rt, record + 0x38u)});
        call(rt, ctx, guest::heap_lock, {lock});
        give(ctx, 0xFFFFFFFFu);
        put(rt, slot + 0x598u, 0xFFFFFFFFu);
        put(rt, slot + 0x5A8u, 0u);
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Creates a session entry: fills a description on the stack (virtual +0x18 pair, names), asks the manager at +0x538 for a new
// id (virtual +0x68), its slot (+0x90) and its record (+0x70), and stores them at +0x598 / +0x5A8 under the heap lock.
void func_088EC42C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x90u);
    const u32 options = frame.at(0x28u);
    const u32 lock = object + 0xECu;
    call(rt, ctx, guest::memset, {options, 0u, 0x40u});
    const u32 pair_low = call_virtual(rt, ctx, object, 0x18u, {object, 0u});
    const u32 pair_high = given_high(ctx);
    put(rt, frame.at(0x48u), pair_low);
    give(ctx, 0xFFFFFFFFu);
    put(rt, frame.at(0x4Cu), pair_high);
    put8(rt, frame.at(0x32u), 0xFFu);
    const u32 session = call(rt, ctx, 0x08B0979Cu);
    const u32 text = call(rt, ctx, 0x08B09974u, {session});
    call(rt, ctx, 0x08B7C830u, {frame.at(0x33u), text, 0x11u});
    call(rt, ctx, 0x08B09F98u, {frame.at(0u)});
    call(rt, ctx, 0x08B09528u, {session, frame.at(0u)});
    const u32 value_60 = call(rt, ctx, 0x08B09530u, {frame.at(0u)});
    u32 manager = word(rt, object + 0x538u);
    put(rt, frame.at(0x60u), value_60);
    const u32 field_584 = static_cast<u32>(s16_at(rt, object + 0x584u));
    const u32 id = call_virtual(rt, ctx, manager, 0x68u, {manager, field_584, 0x08CA0AC0u, 0u, options, 0u});
    manager = word(rt, object + 0x538u);
    const u32 index = call_virtual(rt, ctx, manager, 0x90u, {manager});
    manager = word(rt, object + 0x538u);
    const u32 slot = object + index * 4u;
    const u32 record = call_virtual(rt, ctx, manager, 0x70u, {manager, id});
    call(rt, ctx, guest::heap_lock, {lock});
    put(rt, slot + 0x5A8u, record);
    put(rt, slot + 0x598u, id);
    call(rt, ctx, guest::heap_unlock, {lock});
    call(rt, ctx, 0x08B09290u, {frame.at(0u)});
}

} // namespace st_088E672C
} // namespace gt::game

GT_DECOMP(0x088E672Cu, gt::game::st_088E672C::func_088E672C, gt::ReturnKind::Word);
GT_DECOMP(0x088E6A14u, gt::game::st_088E672C::func_088E6A14, gt::ReturnKind::Word);
GT_DECOMP(0x088E7EDCu, gt::game::st_088E672C::func_088E7EDC, gt::ReturnKind::Word);
GT_DECOMP(0x088E9520u, gt::game::st_088E672C::func_088E9520, gt::ReturnKind::Word);
GT_DECOMP(0x088E96F4u, gt::game::st_088E672C::func_088E96F4, gt::ReturnKind::Word);
GT_DECOMP(0x088E9A6Cu, gt::game::st_088E672C::func_088E9A6C, gt::ReturnKind::Word);
GT_DECOMP(0x088EAC34u, gt::game::st_088E672C::func_088EAC34, gt::ReturnKind::Word);
GT_DECOMP(0x088EB530u, gt::game::st_088E672C::func_088EB530, gt::ReturnKind::Word);
GT_DECOMP(0x088EBD38u, gt::game::st_088E672C::func_088EBD38, gt::ReturnKind::Word);
GT_DECOMP(0x088EBEB8u, gt::game::st_088E672C::func_088EBEB8, gt::ReturnKind::Word);
GT_DECOMP(0x088EC3C4u, gt::game::st_088E672C::func_088EC3C4, gt::ReturnKind::Word);
GT_DECOMP(0x088EC42Cu, gt::game::st_088E672C::func_088EC42C, gt::ReturnKind::Word);
