// Structured rewrites of functions from 08B1B420 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1B420 {

using namespace gt::game::structured;

// Splits a day count (argument 0) into a calendar date in the Gregorian 400 / 100 / 4 year cycles.
// Returns the year in the low half, then the month and the day of the month as the two high bytes.
void func_08B1B420(Runtime &rt, AllegrexContext &ctx) {
    const s32 day = signed_of(argument(ctx, 0) + 0xFFE5BBAEu);
    GuestFrame frame(ctx, 0x30u);
    const s32 cycle = day / 146097;
    const s32 day_of_cycle = day % 146097;
    s32 century = day_of_cycle / 36524;
    s32 leap_group = 24;
    u32 day_of_group = 1460u;
    if (century == 4) {
        century = 3;
    } else {
        const s32 day_of_century = day_of_cycle % 36524;
        leap_group = day_of_century / 1461;
        day_of_group = static_cast<u32>(day_of_century % 1461);
    }
    const u32 year_starts = 0x08C932A0u;
    const u32 year_in_group = call(rt, ctx, 0x08B1B268u, {day_of_group, year_starts, 5u});
    bool leap = year_in_group == 3u;
    if (leap_group == 24) leap = leap && century == 3;
    const u32 day_of_year = day_of_group - u16_at(rt, year_starts + year_in_group * 2u);
    // 13 month starts for a common year, then 13 for a leap year.
    const u32 month_starts = 0x08C9326Cu + (leap ? 13u * 2u : 0u);
    const u32 centuries = static_cast<u32>(century) + static_cast<u32>(cycle) * 4u;
    const u32 year = (centuries * 25u + static_cast<u32>(leap_group)) * 4u + year_in_group + 1u;
    const u32 month = call(rt, ctx, 0x08B1B268u, {day_of_year, month_starts, 13u});
    const u32 day_of_month = day_of_year - u16_at(rt, month_starts + month * 2u) + 1u;
    give(ctx, (year & 0xFFFFu) | ((month + 1u) & 0xFFu) << 16 | (day_of_month & 0xFFu) << 24);
}

// Advances a ring index of three slots (argument 0: index, +4 the slot to skip, +8 the previous index).
void func_08B1BC20(Runtime &rt, AllegrexContext &ctx) {
    const u32 ring = argument(ctx, 0);
    const u32 current = word(rt, ring);
    const u32 busy = word(rt, ring + 4u);
    put(rt, ring + 8u, current);
    const s32 next = signed_of(current + 1u) % 3;
    put(rt, ring, static_cast<u32>(next));
    if (static_cast<u32>(next) == busy) {
        const s32 after = (next + 1) % 3;
        put(rt, ring, static_cast<u32>(after));
        give(ctx, static_cast<u32>(after));
    } else {
        give(ctx, static_cast<u32>((next + 1) >> 31));
    }
}

// Looks up argument 1 with 0x08B1BE40 and tries 0x08B1C140 on the owner (argument 0) with what it found.
// When that fails, goes on to 0x08B1C158(owner, argument 1); otherwise returns what was found.
void func_08B1C1A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 found = call(rt, ctx, 0x08B1BE40u, {key});
        if (call(rt, ctx, 0x08B1C140u, {owner, found}) != 0u) {
            give(ctx, found);
            return;
        }
    }
    tail_call(ctx, 0x08B1C158u, {owner, key});
}

// Inserts the node (argument 0) into the ordered list of its owner (+8, head at +0xC), ordered by 0x08B7B8C4 of the keys at +4.
// Links: +0x10 previous, +0x14 next.
void func_08B1DE24(Runtime &rt, AllegrexContext &ctx) {
    const u32 node = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 list = word(rt, node + 8u);
    u32 next = word(rt, list + 0xCu);
    u32 previous = 0u;
    if (next == 0u) {
        put(rt, list + 0xCu, node);
        give(ctx, list);
    } else {
        for (;;) {
            if (signed_of(call(rt, ctx, 0x08B7B8C4u, {word(rt, node + 4u), word(rt, next + 4u)})) <= 0) {
                if (previous == 0u) {
                    const u32 owner = word(rt, node + 8u);
                    put(rt, owner + 0xCu, node);
                    give(ctx, owner);
                } else {
                    put(rt, previous + 0x14u, node);
                }
                break;
            }
            const u32 following = word(rt, next + 0x14u);
            previous = next;
            if (following == 0u) {
                next = 0u;
                put(rt, previous + 0x14u, node);
                give(ctx, 0u);
                break;
            }
            next = following;
        }
    }
    put(rt, node + 0x14u, next);
    put(rt, node + 0x10u, previous);
}

// Takes an item from the object's source (+0xC) or, unless the byte at 0x08D68AE0 is set, from its virtual +0xC,
// and hands it to its virtual +8.
void func_08B1E14C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 item;
    {
        GuestFrame frame(ctx, 0x10u);
        item = call(rt, ctx, 0x08B1E048u, {word(rt, object + 0xCu)});
        if (item == 0u) {
            if (u8_at(rt, 0x08D68AE0u) != 0u) {
                give(ctx, 0x08D70000u);
                return;
            }
            item = call_virtual(rt, ctx, object, 0xCu, {object, 0u});
            if (item == 0u) return;
        }
    }
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 8u), {object, item});
}

// Static constructor / destructor of the object at 0x08D68AE8: argument 0 is 1 to build and 0 to tear down,
// argument 1 is the priority, which must be 0xFFFF.
void func_08B1E484(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    const u32 object = 0x08D68AE8u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (construct == 1u) {
            if (priority != 0xFFFFu) {
                give(ctx, 0xFFFFu);
                return;
            }
            call(rt, ctx, 0x08B28DCCu, {0x08D68B00u});
            const u32 table = 0x08D68AECu;
            put(rt, object + 0x10u, table);
            put(rt, object + 0x14u, 0u);
            put(rt, object + 4u, 0u);
            put(rt, object + 8u, 0u);
            put(rt, object + 0xCu, table);
            give(ctx, object);
            return;
        }
        if (construct != 0u) {
            give(ctx, 1u);
            return;
        }
        if (priority != 0xFFFFu) {
            give(ctx, 0xFFFFu);
            return;
        }
        give(ctx, 0xFFFFu);
        call(rt, ctx, 0x08C4E874u, {object, word(rt, object + 8u)});
    }
    tail_call(ctx, 0x08B28DC4u, {0x08D68B00u});
}

// Restarts the object (argument 0): notifies the old target, rebuilds it with 0x08B38568 (argument 1 passed on) under a
// guard, and gives it a table of 8-byte entries of -1, one per count at +4. Returns whether a target was built.
void func_08B1EB50(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 setting = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 old_target = word(rt, object);
    if (old_target != 0u) call_virtual(rt, ctx, old_target, 4u, {old_target, setting});
    const u32 old_table = word(rt, object + 8u);
    give(ctx, 1u);
    if (old_table != 0u) call(rt, ctx, 0x08B61FC0u, {old_table});
    give(ctx, 1u);
    put(rt, object + 4u, 1u);
    put(rt, object + 8u, 0u);
    put(rt, frame.at(4u), object);
    for (u32 offset = 8u; offset <= 0x20u; offset += 4u) put(rt, frame.at(offset), 0u);
    call(rt, ctx, 0x08C4F32Cu, {frame.at(0x18u), 100u});
    const u32 target = call(rt, ctx, 0x08B38568u, {frame.at(4u), setting});
    put(rt, object, target);
    if (target != 0u) {
        const u32 count = word(rt, object + 4u);
        const u32 table = call(rt, ctx, 0x08B6461Cu, {count * 8u});
        for (u32 i = 0u; i != count; ++i) {
            put(rt, table + i * 8u, 0xFFFFFFFFu);
            put(rt, table + i * 8u + 4u, 0xFFFFFFFFu);
        }
        put(rt, object + 8u, table);
    }
    const u32 current = word(rt, object);
    const u32 built = current != 0u ? 1u : 0u;
    give(ctx, current);
    call(rt, ctx, 0x08C4F218u, {word(rt, frame.at(0x18u)), word(rt, frame.at(0x1Cu)), frame.at(0u)});
    const u32 guard_block = word(rt, frame.at(0x18u));
    give(ctx, built);
    if (guard_block != 0u) {
        call(rt, ctx, guest::free, {guard_block});
        give(ctx, built);
    }
}

// Calls 0x08B1FCD4(object, argument 1) with the object's mutex (+0xC) held and returns its result.
void func_08B1F7B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 lock = object + 0xCu;
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 result = call(rt, ctx, 0x08B1FCD4u, {object, value});
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, result);
}

// Builds the object (argument 0) from a record (argument 1) whose kind is the halfword at +2: kinds 1..7 and the 8 groups
// of 7 from 0x10 pick a slot; a scratch entry is filled and passed to 0x08B215B8. Returns the object.
void func_08B20A78(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 kind = u16_at(rt, record + 2u);
    const u32 index = kind - 1u;
    const u32 grouped = kind - 0x10u;
    u32 slot = 0u;
    if (index < 7u) {
        slot = index;
    } else if (grouped < 0x38u) {
        slot = grouped % 7u;
    }
    const u32 source = call(rt, ctx, 0x08B21894u, {record, record, grouped});
    call(rt, ctx, 0x08B217A0u, {frame.at(0u)});
    const u32 flags = grouped < 0x38u ? 0x4Bu : 0u;
    put8(rt, frame.at(4u), 0x4Bu);
    if (slot != 0u) {
        call(rt, ctx, 0x08B217ACu, {frame.at(0u), source, 0x4Bu, flags, 0u});
    } else if (kind == 0x48u) {
        call(rt, ctx, 0x08B217ACu, {frame.at(0u), source, 0x4Bu, 0u, 0u});
    }
    call(rt, ctx, 0x08B215B8u, {object, slot, record + 4u, frame.at(0u), 0u});
    give(ctx, object);
}

// Static constructor / destructor of the two objects at 0x08D68B50 and 0x08D68B60: argument 0 is 1 to build and 0 to
// destroy (in reverse order), argument 1 is the priority, which must be 0xFFFF.
void func_08B212D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    const u32 first = 0x08D68B50u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (construct != 1u) {
            give(ctx, 0xFFFFu);
            if (construct == 0u && priority == 0xFFFFu) {
                for (u32 object = first + 0x10u;; object -= 0x10u) {
                    call_virtual(rt, ctx, object, 0u, {object});
                    if (object == first) break;
                }
            }
            return;
        }
        if (priority != 0xFFFFu) {
            give(ctx, 0xFFFFu);
            return;
        }
        give(ctx, 0xFFFFu);
        call(rt, ctx, 0x08B20D10u, {first, 0u});
    }
    tail_call(ctx, 0x08B20D10u, {first + 0x10u, 1u});
}

// Constructor of the object in argument 0: its vtable, the members at +4, +0x34 and +0x40, and an empty holder at +0x5C.
void func_08B21B8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, object, 0x08CD9538u);
    give(ctx, 0x08CD9538u);
    call(rt, ctx, 0x08B28DCCu, {object + 4u});
    put(rt, object + 0x2Cu, 0u);
    put(rt, object + 0x30u, 0u);
    call(rt, ctx, 0x08C4FB18u, {object + 0x34u, object});
    call(rt, ctx, 0x08C4FB30u, {object + 0x40u});
    const u32 table = 0x08D68B7Cu;
    put(rt, object + 0x60u, table);
    put(rt, object + 0x6Cu, 0u);
    put(rt, object + 0x5Cu, table);
    put(rt, object + 0x64u, 0u);
    put(rt, object + 0x68u, 0u);
    give(ctx, table);
}

// Under the container's mutex (+4): when the stamp (argument 3 signed high part, argument 2 unsigned low part) is past the
// one kept at +0x44 / +0x40 and there is an entry at +0x38, asks 0x08B23FA0(argument 1, entry). Returns 1 if it agreed.
void func_08B23DA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 0);
    const u32 handler = argument(ctx, 1);
    const u32 low = argument(ctx, 2);
    const s32 high = signed_of(argument(ctx, 3));
    GuestFrame frame(ctx, 0x20u);
    const u32 lock = container + 4u;
    call(rt, ctx, guest::heap_lock, {lock});
    u32 accepted = 0u;
    const u32 entry = word(rt, container + 0x38u);
    if (entry != 0u) {
        const s32 limit = s32_at(rt, container + 0x44u);
        if (limit < high || (limit == high && word(rt, container + 0x40u) < low)) {
            accepted = call(rt, ctx, 0x08B23FA0u, {handler, entry}) != 0u ? 1u : 0u;
        }
    }
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, accepted);
}

} // namespace st_08B1B420
} // namespace gt::game

GT_DECOMP(0x08B1B420u, gt::game::st_08B1B420::func_08B1B420, gt::ReturnKind::Word);
GT_DECOMP(0x08B1BC20u, gt::game::st_08B1B420::func_08B1BC20, gt::ReturnKind::Word);
GT_DECOMP(0x08B1C1A4u, gt::game::st_08B1B420::func_08B1C1A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B1DE24u, gt::game::st_08B1B420::func_08B1DE24, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E14Cu, gt::game::st_08B1B420::func_08B1E14C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1E484u, gt::game::st_08B1B420::func_08B1E484, gt::ReturnKind::Word);
GT_DECOMP(0x08B1EB50u, gt::game::st_08B1B420::func_08B1EB50, gt::ReturnKind::Word);
GT_DECOMP(0x08B1F7B4u, gt::game::st_08B1B420::func_08B1F7B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B20A78u, gt::game::st_08B1B420::func_08B20A78, gt::ReturnKind::Word);
GT_DECOMP(0x08B212D8u, gt::game::st_08B1B420::func_08B212D8, gt::ReturnKind::Word);
GT_DECOMP(0x08B21B8Cu, gt::game::st_08B1B420::func_08B21B8C, gt::ReturnKind::Word);
GT_DECOMP(0x08B23DA8u, gt::game::st_08B1B420::func_08B23DA8, gt::ReturnKind::Word);
