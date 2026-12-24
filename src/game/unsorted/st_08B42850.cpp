// Structured rewrites of functions from 08B42850 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B42850 {

using namespace gt::game::structured;

// Fills the next record of a stack builder with `bounds` (+8/+0xC), the object's 64-bit value (virtual +0x8C) and their difference, then applies it
// through 0x08B42618. Arguments: object, a1 and (t2, t3) for the count query, a3 = bounds; t0 must be 0x10.
void func_08B42850(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 bounds = argument(ctx, 3);
    GuestFrame frame(ctx, 0x550u);
    if (argument(ctx, 4) != 0x10u) {
        give(ctx, 0x10u);
        return;
    }
    const u32 count = call(rt, ctx, 0x08B3F098u, {object + 0x8DCu, argument(ctx, 1), argument(ctx, 6), argument(ctx, 7)});
    if (count == 0u) return;

    const u32 low = call_virtual(rt, ctx, object, 0x8Cu, {object, 0u});
    const u32 high = given_high(ctx);
    const u32 builder = frame.at(0u);
    call(rt, ctx, 0x08B47AB8u, {builder});
    put(rt, frame.at(0x14u), 0x2712u);
    give(ctx, 0x2712u);
    call(rt, ctx, 0x08B47AD4u, {builder, 0x20u});
    const u32 record = call(rt, ctx, 0x08B47B40u, {builder, 0u});

    put(rt, record + 0x8u, 0u);
    put(rt, record + 0xCu, 0u);
    put(rt, record + 0x10u, 0u);
    put(rt, record + 0x14u, 0u);
    put(rt, record + 0x18u, 0u);
    put(rt, record + 0x1Cu, 0u);
    put(rt, record, 0u);
    put(rt, record + 0x4u, 0u);
    const u32 start_low = word(rt, bounds + 0x8u);
    const u32 start_high = word(rt, bounds + 0xCu);
    put(rt, record + 0x10u, low);
    put(rt, record + 0x14u, high);
    put(rt, record + 0x8u, start_low);
    put(rt, record + 0xCu, start_high);
    // 64-bit (high:low) - bounds, read again after the stores.
    const u32 base_low = word(rt, bounds + 0x8u);
    const u32 base_high = word(rt, bounds + 0xCu);
    const u32 difference_low = low - base_low;
    const u32 borrow = low < difference_low ? 1u : 0u;
    const u32 difference_high = high - base_high - borrow;
    put(rt, record + 0x18u, difference_low);
    put(rt, record + 0x1Cu, difference_high);
    call(rt, ctx, 0x08B42618u, {object, count, builder, 1u});
    call(rt, ctx, 0x08B47ACCu, {builder});
}

// Sends message 0x4E28 to the object with an 8-byte record: the inverted answer of virtual +0xA0 and the halfword a1.
void func_08B42D10(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0u), 0u);
    put16(rt, frame.at(8u), value);
    put(rt, frame.at(4u), 0u);
    const u32 answer = call_virtual(rt, ctx, object, 0xA0u, {object});
    put8(rt, frame.at(0u), answer ^ 1u);
    put(rt, frame.at(4u), 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
    call(rt, ctx, 0x08B42A90u, {object, 0x4E28u, frame.at(0u), 0xCu, 1u, 1u, 0u, 0u});
}

// For a record (a3, size t0 = 0xC): when entry +8 (< 0x20, with +0xA >= 0) is the one the object holds at +0x948 and matches the current
// selection, runs 0x08B40B48 and then 0x08B43370(object, entry, value). a1 and (t2, t3) go to the selection query.
void func_08B4341C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 3);
    u32 entry = 0u;
    u32 value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (argument(ctx, 4) != 0xCu) {
            give(ctx, 0xCu);
            return;
        }
        if (u16_at(rt, record + 8u) >= 0x20u) {
            give(ctx, 0u);
            return;
        }
        const s32 requested = s16_at(rt, record + 0xAu);
        if (requested < 0) {
            give(ctx, static_cast<u32>(requested));
            return;
        }
        const u32 selection = call(rt, ctx, 0x08B3F098u, {object + 0x8DCu, argument(ctx, 1), argument(ctx, 6), argument(ctx, 7)});
        if (selection == 0u) return;
        const u32 index = u16_at(rt, record + 8u);
        const u32 selected = u16_at(rt, selection);
        const u32 slot = index * 2u + object;
        give(ctx, slot);
        if (selected != static_cast<u32>(s16_at(rt, slot + 0x948u))) return;
        call(rt, ctx, 0x08B40B48u, {object, static_cast<u32>(static_cast<s16>(index)), 0u, selected});
        value = static_cast<u32>(s16_at(rt, record + 0xAu));
        entry = static_cast<u32>(s16_at(rt, record + 8u));
    }
    tail_call(ctx, 0x08B43370u, {object, entry, value});
}

// Sends message 0x4E2A to the object with a record: the inverted answer of virtual +0xA0 and the two halfword ids a1, a2.
void func_08B43554(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(8u), 0u);
    const u32 answer = call_virtual(rt, ctx, object, 0xA0u, {object});
    put8(rt, frame.at(0u), answer ^ 1u);
    put16(rt, frame.at(8u), first);
    put16(rt, frame.at(0xAu), second);
    put(rt, frame.at(4u), 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
    call(rt, ctx, 0x08B42A90u, {object, 0x4E2Au, frame.at(0u), 0xCu, 1u, 1u, 0u, 0u});
}

// Update step of the object: refreshes +0x940 from its +0x8DC block, handles the case with no current selection, and when virtual +0xA4
// and 0x08B40DD8 both answer, continues in 0x08B439A4 (flag +0x936) or in virtual +0x40.
void func_08B43A38(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 flag = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 block = object + 0x8DCu;
        const u32 current = call(rt, ctx, 0x08B3EBF4u, {block});
        const u32 table = word(rt, object);
        put(rt, object + 0x940u, current);
        bool missing = true;
        if (call_pointer(rt, ctx, word(rt, table + 0xA4u), {object}) != 0u) {
            const u32 source = word(rt, object + 0xB0u);
            const u32 low = call_virtual(rt, ctx, source, 0x3Cu, {source});
            const u32 high = given_high(ctx);
            // a1 is not set here: it is what the virtual left.
            missing = call(rt, ctx, 0x08B3F098u, {block, argument(ctx, 1), low, high}) == 0u;
        }
        if (missing && u8_at(rt, object + 0xB6u) == 0u && s32_at(rt, object + 0xC0u) >= 0) {
            call(rt, ctx, 0x08B408B0u, {object});
        }
        const u32 step = call(rt, ctx, 0x08B40DD8u, {object});
        if (call_virtual(rt, ctx, object, 0xA4u, {object}) == 0u) return;
        if (step == 0u) return;
        flag = u8_at(rt, object + 0x936u);
    }
    if (flag != 0u) {
        give(ctx, flag);
        tail_call(ctx, 0x08B439A4u, {object});
    } else {
        const u32 table = word(rt, object);
        give(ctx, table);
        tail_call(ctx, word(rt, table + 0x40u), {object});
    }
}

// Selects entry a1 (< 0x20) of the object: 0 when it is the current id or already in use, else applies it (virtual +0xA0 true: 0x08B40B48
// and 0x08B43370, answer 1) or reports it through 0x08B429D0.
void func_08B44420(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 index = static_cast<s16>(argument(ctx, 1));
    GuestFrame frame(ctx, 0x30u);
    const u32 slot = static_cast<u32>(index) * 2u + object + 0x948u;
    if (index >= 0x20) {
        give(ctx, 0u);
        return;
    }
    const u32 table = word(rt, object);
    const s32 held = s16_at(rt, slot);
    if (static_cast<u32>(held) == call_pointer(rt, ctx, word(rt, table + 0x90u), {object})) {
        give(ctx, 0u);
        return;
    }
    if (call_virtual(rt, ctx, object, 0xA0u, {object}) != 0u) {
        if (s16_at(rt, slot) != 0) {
            give(ctx, 0u);
            return;
        }
        const u32 current = call_virtual(rt, ctx, object, 0x90u, {object});
        call(rt, ctx, 0x08B40B48u, {object, static_cast<u32>(index), static_cast<u32>(static_cast<s16>(current))});
        call(rt, ctx, 0x08B43370u, {object, static_cast<u32>(index), static_cast<u32>(s16_at(rt, slot))});
        give(ctx, 1u);
        return;
    }
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0u), 0u);
    put16(rt, frame.at(8u), static_cast<u32>(index));
    put(rt, frame.at(4u), 0u);
    const u32 current = call_virtual(rt, ctx, object, 0x90u, {object});
    put16(rt, frame.at(0xAu), current);
    call(rt, ctx, 0x08B429D0u, {object, 9u, frame.at(0u), 0xCu, 1u});
}

// Adds a request (a3, size t0 = 0x58) to the manager: takes a pool record, fills it, drops it when its id is already listed, else sets its
// state (+0x28) from the clock and the listed entry, registers it and notifies the manager.
void func_08B44C10(Runtime &rt, AllegrexContext &ctx) {
    const u32 manager = argument(ctx, 0);
    const u32 request = argument(ctx, 3);
    GuestFrame frame(ctx, 0x80u);
    if (argument(ctx, 4) != 0x58u) {
        give(ctx, 0x58u);
        return;
    }
    const u32 pool = manager + 0xCCu;
    const u32 record = call(rt, ctx, 0x08B2CB18u, {pool, 0x50u, 0x10u});
    if (record != 0u) call(rt, ctx, 0x08B3F478u, {record});
    call(rt, ctx, 0x08B3E7FCu, {record, request + 8u});
    const u32 id = u16_at(rt, record);
    const u32 table = manager + 0x8DCu;
    put(rt, record + 0xCu, 0xFFFFFFFFu);
    put(rt, record + 0x28u, 0u);
    put(rt, record + 0x8u, 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
    if (call(rt, ctx, 0x08B3EE8Cu, {table, id}) != 0u) {
        call(rt, ctx, 0x08B2CE7Cu, {pool, record});
        return;
    }

    bool search = false;
    if (u8_at(rt, record + 0x4u) == 0u) {
        const u32 source = word(rt, manager + 0xB0u);
        const u32 want_low = word(rt, record + 0x38u);
        const u32 source_table = word(rt, source);
        const u32 method = word(rt, source_table + 0x3Cu);
        const u32 want_high = word(rt, record + 0x3Cu);
        const u32 now_low = call_pointer(rt, ctx, method, {source});
        if (now_low != want_low || given_high(ctx) != want_high) search = word(rt, manager + 0x944u) == 0u;
    }
    if (!search) {
        put(rt, record + 0x28u, 4u);
    } else {
        const u32 source = word(rt, manager + 0xB0u);
        const u32 low = call_virtual(rt, ctx, source, 0x3Cu, {source});
        const u32 high = given_high(ctx);
        // a1 is not set here: it is what the virtual left.
        const u32 found = call(rt, ctx, 0x08B3F098u, {table, argument(ctx, 1), low, high});
        bool newer = false;
        if (found != 0u) {
            const u32 found_high = word(rt, found + 0x4Cu);
            const u32 record_high = word(rt, record + 0x4Cu);
            if (record_high >= found_high) {
                newer = found_high != record_high || word(rt, record + 0x48u) >= word(rt, found + 0x48u);
            }
        }
        if (!newer) {
            put(rt, record + 0x28u, 1u);
        } else {
            // Clears 0x58 bytes and copies the listed entry at +8 of them.
            const u32 copy = frame.at(0x8u);
            call(rt, ctx, 0x08B3F478u, {copy});
            call(rt, ctx, guest::memset, {frame.at(0u), 0u, 0x58u});
            call(rt, ctx, 0x08B3E7FCu, {copy, found});
            call(rt, ctx, 0x08B40A74u, {manager, u16_at(rt, record), 8u, frame.at(0u), 0x58u, 1u});
        }
    }

    const u32 source = word(rt, manager + 0xB0u);
    const u32 issued = call_virtual(rt, ctx, source, 0x84u, {source, 0u, record + 0x12u, 0u});
    put(rt, record + 0x8u, issued);
    call(rt, ctx, 0x08B3EE94u, {table, record});
    const u32 clock = word(rt, manager + 0xB0u);
    const u32 mark_low = word(rt, record + 0x38u);
    const u32 clock_table = word(rt, clock);
    const u32 method = word(rt, clock_table + 0x3Cu);
    const u32 mark_high = word(rt, record + 0x3Cu);
    const u32 now_low = call_pointer(rt, ctx, method, {clock});
    if (now_low == mark_low && given_high(ctx) == mark_high) {
        put(rt, manager + 0x93Cu, u16_at(rt, record));
        put(rt, record + 0x8u, 0xFFFFFFFFu);
    }
    const bool flagged = u8_at(rt, record + 0x4u) != 0u;
    give(ctx, 1u);
    if (flagged) {
        put8(rt, manager + 0xB7u, 1u);
        call(rt, ctx, 0x08B42710u, {manager, 1u});
    }
    call(rt, ctx, 0x08B402ACu, {manager});
}

// Marks the entry of id a1 for the request a3 (size t0 = 0x58) as state 2 if its state (+0x28) is below 2, adding the request first
// (0x08B44C10) when there is no entry.
void func_08B44E64(Runtime &rt, AllegrexContext &ctx) {
    const u32 manager = argument(ctx, 0);
    const u32 id = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    const u32 request = argument(ctx, 3);
    const u32 stack_low = argument(ctx, 6);
    const u32 stack_high = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    if (argument(ctx, 4) != 0x58u) {
        give(ctx, 0x58u);
        return;
    }
    const u32 table = manager + 0x8DCu;
    u32 entry = call(rt, ctx, 0x08B3F098u, {table, id, word(rt, request + 0x40u), word(rt, request + 0x44u)});
    if (entry == 0u) {
        call(rt, ctx, 0x08B44C10u, {manager, id, extra, request, 0x58u, argument(ctx, 5), stack_low, stack_high});
        // a1 is not set here: it is what the call left.
        entry = call(rt, ctx, 0x08B3F098u, {table, argument(ctx, 1), word(rt, request + 0x40u), word(rt, request + 0x44u)});
        if (entry == 0u) return;
    }
    if (word(rt, entry + 0x28u) < 2u) {
        give(ctx, 2u);
        put(rt, entry + 0x28u, 2u);
    } else {
        give(ctx, 0u);
    }
}

// Constructor of the manager: base constructor, vtable 0x08CDA9A0, clears its fields, builds its sub-objects, clears two globals and ends
// in 0x08B3FF98.
void func_08B451A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B08840u, {self});
        put(rt, self, 0x08CDA9A0u);
        put(rt, self + 0xC0u, 0xFFFFFFFFu);
        put8(rt, self + 0xADu, 0u);
        put(rt, self + 0xB0u, 0u);
        put16(rt, self + 0xB4u, 0u);
        for (u32 offset = 0xB6u; offset <= 0xBAu; ++offset) put8(rt, self + offset, 0u);
        put(rt, self + 0xBCu, 0u);
        put(rt, self + 0xC4u, 0u);
        put(rt, self + 0xC8u, 0u);
        call(rt, ctx, 0x08B2C350u, {self + 0xCCu});
        call(rt, ctx, 0x08B28DCCu, {self + 0x12Cu});
        call(rt, ctx, 0x08B3EB80u, {self + 0x154u});
        call(rt, ctx, guest::memset, {self + 0x454u, 0u, 0x200u});
        call(rt, ctx, guest::memset, {self + 0x654u, 0u, 0x200u});
        call(rt, ctx, guest::memset, {self + 0x854u, 0u, 0x80u});
        put(rt, self + 0x8D4u, 0x80u);
        put(rt, self + 0x8D8u, 0u);
        call(rt, ctx, 0x08B3F75Cu, {self + 0x8DCu, self + 0xCCu});
        put(rt, self + 0x910u, 0u);
        put(rt, self + 0x914u, 0u);
        put(rt, self + 0x93Cu, 0xFFFFFFFFu);
        for (u32 offset = 0x918u; offset <= 0x930u; offset += 4u) put(rt, self + offset, 0u);
        put16(rt, self + 0x934u, 0u);
        put8(rt, self + 0x936u, 0u);
        put16(rt, self + 0x938u, 0u);
        put(rt, self + 0x940u, 0u);
        put(rt, self + 0x944u, 0u);
        put(rt, self + 0x988u, 0u);
        put(rt, self + 0x98Cu, 0u);
        give(ctx, 0u);
        call(rt, ctx, 0x08B3FA98u, {self + 0xBB8u});
        put(rt, 0x08D69500u, 0u);
        put(rt, 0x08D694FCu, 0u);
    }
    give(ctx, 0x08D70000u);  // the `lui` of the two globals
    tail_call(ctx, 0x08B3FF98u, {self});
}

// Offers `value` to the eight 0x16-byte entries at +0x489C through 0x08B3F964; 1 as soon as one takes it, else 0.
void func_08B463D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 entry = object + 0x489Cu;
    for (u32 i = 0u; i < 8u; ++i, entry += 0x16u) {
        if (call(rt, ctx, 0x08B3F964u, {entry, value}) != 0u) {
            give(ctx, 1u);
            return;
        }
    }
    give(ctx, 0u);
}

// Returns byte +0x32 of the listed item (+0x30) whose key is a1, or 0; the list is read between virtuals +0x14 and +0x18 (lock, unlock).
void func_08B464E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call_virtual(rt, ctx, self, 0x14u, {self});
    u32 result = 0u;
    for (u32 node = word(rt, self + 0x30u); node != 0u; node = word(rt, node + 8u)) {
        const u32 item = word(rt, node);
        if (key == word(rt, item)) {
            result = u8_at(rt, item + 0x32u);
            break;
        }
    }
    call_virtual(rt, ctx, self, 0x18u, {self});
    give(ctx, result);
}

} // namespace st_08B42850
} // namespace gt::game

GT_DECOMP(0x08B42850u, gt::game::st_08B42850::func_08B42850, gt::ReturnKind::Word);
GT_DECOMP(0x08B42D10u, gt::game::st_08B42850::func_08B42D10, gt::ReturnKind::Word);
GT_DECOMP(0x08B4341Cu, gt::game::st_08B42850::func_08B4341C, gt::ReturnKind::Word);
GT_DECOMP(0x08B43554u, gt::game::st_08B42850::func_08B43554, gt::ReturnKind::Word);
GT_DECOMP(0x08B43A38u, gt::game::st_08B42850::func_08B43A38, gt::ReturnKind::Word);
GT_DECOMP(0x08B44420u, gt::game::st_08B42850::func_08B44420, gt::ReturnKind::Word);
GT_DECOMP(0x08B44C10u, gt::game::st_08B42850::func_08B44C10, gt::ReturnKind::Word);
GT_DECOMP(0x08B44E64u, gt::game::st_08B42850::func_08B44E64, gt::ReturnKind::Word);
GT_DECOMP(0x08B451A0u, gt::game::st_08B42850::func_08B451A0, gt::ReturnKind::Word);
GT_DECOMP(0x08B463D4u, gt::game::st_08B42850::func_08B463D4, gt::ReturnKind::Word);
GT_DECOMP(0x08B464E0u, gt::game::st_08B42850::func_08B464E0, gt::ReturnKind::Word);
