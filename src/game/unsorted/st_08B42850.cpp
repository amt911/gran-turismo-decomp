// Structured rewrites of functions from 08B42850 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills the next record of a stack builder with `bounds` (+8/+0xC), the object's 64-bit value (virtual +0x8C) and their difference, then applies it
// through 0x08B42618. Arguments: object, a1 and (t2, t3) for the count query, a3 = bounds; t0 must be 0x10.
GT_FUNCTION(0x08B42850u, func_08B42850, Void, (Game &game, u32 object, u32 a1, u32, u32 bounds, u32 a4, u32, u32 a6, u32 a7)) {
    Frame frame(game, 0x550u);
    if (a4 != 0x10u) {
        return;
    }
    const u32 count = func_08B3F098(game, object + 0x8DCu, a1, a6, a7);
    if (count == 0u) return;

    const GuestResult both = call_virtual(game, object, 0x8Cu, {object, 0u});
    const u32 low = both.v0;
    const u32 high = both.v1;
    const u32 builder = frame.at(0u);
    func_08B47AB8(game, builder);
    put(game, frame.at(0x14u), 0x2712u);
    func_08B47AD4(game, builder, 0x20u);
    const u32 record = func_08B47B40(game, builder, 0u);

    put(game, record + 0x8u, 0u);
    put(game, record + 0xCu, 0u);
    put(game, record + 0x10u, 0u);
    put(game, record + 0x14u, 0u);
    put(game, record + 0x18u, 0u);
    put(game, record + 0x1Cu, 0u);
    put(game, record, 0u);
    put(game, record + 0x4u, 0u);
    const u32 start_low = word(game, bounds + 0x8u);
    const u32 start_high = word(game, bounds + 0xCu);
    put(game, record + 0x10u, low);
    put(game, record + 0x14u, high);
    put(game, record + 0x8u, start_low);
    put(game, record + 0xCu, start_high);
    // 64-bit (high:low) - bounds, read again after the stores.
    const u32 base_low = word(game, bounds + 0x8u);
    const u32 base_high = word(game, bounds + 0xCu);
    const u32 difference_low = low - base_low;
    const u32 borrow = low < difference_low ? 1u : 0u;
    const u32 difference_high = high - base_high - borrow;
    put(game, record + 0x18u, difference_low);
    put(game, record + 0x1Cu, difference_high);
    func_08B42618(game, object, count, builder, 1u);
    func_08B47ACC(game);
}

// Sends message 0x4E28 to the object with an 8-byte record: the inverted answer of virtual +0xA0 and the halfword a1.
GT_FUNCTION(0x08B42D10u, func_08B42D10, Void, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0u), 0u);
    put16(game, frame.at(8u), value);
    put(game, frame.at(4u), 0u);
    const u32 answer = call_virtual(game, object, 0xA0u, {object}).v0;
    put8(game, frame.at(0u), answer ^ 1u);
    put(game, frame.at(4u), 0xFFFFFFFFu);
    func_08B42A90(game, object, 0x4E28u, frame.at(0u), 0xCu, 1u, 1u, 0u, 0u);
}

// For a record (a3, size t0 = 0xC): when entry +8 (< 0x20, with +0xA >= 0) is the one the object holds at +0x948 and matches the current
// selection, runs 0x08B40B48 and then 0x08B43370(object, entry, value). a1 and (t2, t3) go to the selection query.
GT_FUNCTION(0x08B4341Cu, func_08B4341C, Void, (Game &game, u32 object, u32 a1, u32, u32 record, u32 a4, u32, u32 a6, u32 a7)) {
    u32 entry = 0u;
    u32 value = 0u;
    {
        Frame frame(game, 0x10u);
        if (a4 != 0xCu) {
            return;
        }
        if (u16_at(game, record + 8u) >= 0x20u) {
            return;
        }
        const s32 requested = s16_at(game, record + 0xAu);
        if (requested < 0) {
            return;
        }
        const u32 selection = func_08B3F098(game, object + 0x8DCu, a1, a6, a7);
        if (selection == 0u) return;
        const u32 index = u16_at(game, record + 8u);
        const u32 selected = u16_at(game, selection);
        const u32 slot = index * 2u + object;
        if (selected != static_cast<u32>(s16_at(game, slot + 0x948u))) return;
        func_08B40B48(game, object, static_cast<u32>(static_cast<s16>(index)), 0u);
        value = static_cast<u32>(s16_at(game, record + 0xAu));
        entry = static_cast<u32>(s16_at(game, record + 8u));
    }
    func_08B43370(game, object, entry, value);
}

// Sends message 0x4E2A to the object with a record: the inverted answer of virtual +0xA0 and the two halfword ids a1, a2.
GT_FUNCTION(0x08B43554u, func_08B43554, Void, (Game &game, u32 object, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    const u32 answer = call_virtual(game, object, 0xA0u, {object}).v0;
    put8(game, frame.at(0u), answer ^ 1u);
    put16(game, frame.at(8u), first);
    put16(game, frame.at(0xAu), second);
    put(game, frame.at(4u), 0xFFFFFFFFu);
    func_08B42A90(game, object, 0x4E2Au, frame.at(0u), 0xCu, 1u, 1u, 0u, 0u);
}

// Update step of the object: refreshes +0x940 from its +0x8DC block, handles the case with no current selection, and when virtual +0xA4
// and 0x08B40DD8 both answer, continues in 0x08B439A4 (flag +0x936) or in virtual +0x40.
GT_FUNCTION(0x08B43A38u, func_08B43A38, Void, (Game &game, u32 object)) {
    u32 flag = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 block = object + 0x8DCu;
        const u32 current = func_08B3EBF4(game, block);
        const u32 table = word(game, object);
        put(game, object + 0x940u, current);
        bool missing = true;
        if (call_pointer(game, word(game, table + 0xA4u), {object}).v0 != 0u) {
            const u32 source = word(game, object + 0xB0u);
            const GuestResult both = call_virtual(game, source, 0x3Cu, {source});
            const u32 low = both.v0;
            const u32 high = both.v1;
            // a1 is not set here: it is what the virtual left.
            missing = func_08B3F098(game, block, 0u, low, high) == 0u;
        }
        if (missing && u8_at(game, object + 0xB6u) == 0u && s32_at(game, object + 0xC0u) >= 0) {
            func_08B408B0(game, object);
        }
        const u32 step = func_08B40DD8(game, object);
        if (call_virtual(game, object, 0xA4u, {object}).v0 == 0u) return;
        if (step == 0u) return;
        flag = u8_at(game, object + 0x936u);
    }
    if (flag != 0u) {
        func_08B439A4(game, object);
    } else {
        const u32 table = word(game, object);
        call_address(game, word(game, table + 0x40u), {object});
    }
}

// Selects entry a1 (< 0x20) of the object: 0 when it is the current id or already in use, else applies it (virtual +0xA0 true: 0x08B40B48
// and 0x08B43370, answer 1) or reports it through 0x08B429D0.
GT_FUNCTION(0x08B44420u, func_08B44420, Word, (Game &game, u32 object, u32 a1)) {
    const s32 index = static_cast<s16>(a1);
    Frame frame(game, 0x30u);
    const u32 slot = static_cast<u32>(index) * 2u + object + 0x948u;
    if (index >= 0x20) {
        return 0u;
    }
    const u32 table = word(game, object);
    const s32 held = s16_at(game, slot);
    if (static_cast<u32>(held) == call_pointer(game, word(game, table + 0x90u), {object}).v0) {
        return 0u;
    }
    if (call_virtual(game, object, 0xA0u, {object}).v0 != 0u) {
        if (s16_at(game, slot) != 0) {
            return 0u;
        }
        const u32 current = call_virtual(game, object, 0x90u, {object}).v0;
        func_08B40B48(game, object, static_cast<u32>(index), static_cast<u32>(static_cast<s16>(current)));
        func_08B43370(game, object, static_cast<u32>(index), static_cast<u32>(s16_at(game, slot)));
        return 1u;
    }
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0u), 0u);
    put16(game, frame.at(8u), static_cast<u32>(index));
    put(game, frame.at(4u), 0u);
    const u32 current = call_virtual(game, object, 0x90u, {object}).v0;
    put16(game, frame.at(0xAu), current);
    return func_08B429D0(game, object, 9u, frame.at(0u), 0xCu, 1u);
}

// Adds a request (a3, size t0 = 0x58) to the manager: takes a pool record, fills it, drops it when its id is already listed, else sets its
// state (+0x28) from the clock and the listed entry, registers it and notifies the manager.
GT_FUNCTION(0x08B44C10u, func_08B44C10, Void, (Game &game, u32 manager, u32, u32, u32 request, u32 a4)) {
    Frame frame(game, 0x80u);
    if (a4 != 0x58u) {
        return;
    }
    const u32 pool = manager + 0xCCu;
    const u32 record = func_08B2CB18(game, pool, 0x50u, 0x10u);
    if (record != 0u) func_08B3F478(game, record);
    func_08B3E7FC(game, record, request + 8u);
    const u32 id = u16_at(game, record);
    const u32 table = manager + 0x8DCu;
    put(game, record + 0xCu, 0xFFFFFFFFu);
    put(game, record + 0x28u, 0u);
    put(game, record + 0x8u, 0xFFFFFFFFu);
    if (func_08B3EE8C(game, table, id) != 0u) {
        func_08B2CE7C(game, pool, record);
        return;
    }

    bool search = false;
    if (u8_at(game, record + 0x4u) == 0u) {
        const u32 source = word(game, manager + 0xB0u);
        const u32 want_low = word(game, record + 0x38u);
        const u32 source_table = word(game, source);
        const u32 method = word(game, source_table + 0x3Cu);
        const u32 want_high = word(game, record + 0x3Cu);
        const GuestResult both = call_pointer(game, method, {source});
        const u32 now_low = both.v0;
        if (now_low != want_low || both.v1 != want_high) search = word(game, manager + 0x944u) == 0u;
    }
    if (!search) {
        put(game, record + 0x28u, 4u);
    } else {
        const u32 source = word(game, manager + 0xB0u);
        const GuestResult both_2 = call_virtual(game, source, 0x3Cu, {source});
        const u32 low = both_2.v0;
        const u32 high = both_2.v1;
        // a1 is not set here: it is what the virtual left.
        const u32 found = func_08B3F098(game, table, id, low, high);
        bool newer = false;
        if (found != 0u) {
            const u32 found_high = word(game, found + 0x4Cu);
            const u32 record_high = word(game, record + 0x4Cu);
            if (record_high >= found_high) {
                newer = found_high != record_high || word(game, record + 0x48u) >= word(game, found + 0x48u);
            }
        }
        if (!newer) {
            put(game, record + 0x28u, 1u);
        } else {
            // Clears 0x58 bytes and copies the listed entry at +8 of them.
            const u32 copy = frame.at(0x8u);
            func_08B3F478(game, copy);
            gt_libc_memset(game, frame.at(0u), 0u, 0x58u);
            func_08B3E7FC(game, copy, found);
            func_08B40A74(game, manager, u16_at(game, record), 8u, frame.at(0u), 0x58u, 1u);
        }
    }

    const u32 source = word(game, manager + 0xB0u);
    const u32 issued = call_virtual(game, source, 0x84u, {source, 0u, record + 0x12u, 0u}).v0;
    put(game, record + 0x8u, issued);
    func_08B3EE94(game, table, record);
    const u32 clock = word(game, manager + 0xB0u);
    const u32 mark_low = word(game, record + 0x38u);
    const u32 clock_table = word(game, clock);
    const u32 method = word(game, clock_table + 0x3Cu);
    const u32 mark_high = word(game, record + 0x3Cu);
    const GuestResult both_3 = call_pointer(game, method, {clock});
    const u32 now_low = both_3.v0;
    if (now_low == mark_low && both_3.v1 == mark_high) {
        put(game, manager + 0x93Cu, u16_at(game, record));
        put(game, record + 0x8u, 0xFFFFFFFFu);
    }
    const bool flagged = u8_at(game, record + 0x4u) != 0u;
    if (flagged) {
        put8(game, manager + 0xB7u, 1u);
        func_08B42710(game, manager, 1u);
    }
    func_08B402AC(game, manager);
}

// Marks the entry of id a1 for the request a3 (size t0 = 0x58) as state 2 if its state (+0x28) is below 2, adding the request first
// (0x08B44C10) when there is no entry.
GT_FUNCTION(0x08B44E64u, func_08B44E64, Void,
            (Game &game, u32 manager, u32 id, u32 extra, u32 request, u32 a4, u32, u32 stack_low, u32 stack_high)) {
    Frame frame(game, 0x20u);
    if (a4 != 0x58u) {
        return;
    }
    const u32 table = manager + 0x8DCu;
    u32 entry = func_08B3F098(game, table, id, word(game, request + 0x40u), word(game, request + 0x44u));
    if (entry == 0u) {
        func_08B44C10(game, manager, id, extra, request, 0x58u);
        // a1 is not set here: it is what the call left.
        entry = func_08B3F098(game, table, id, word(game, request + 0x40u), word(game, request + 0x44u));
        if (entry == 0u) return;
    }
    if (word(game, entry + 0x28u) < 2u) {
        put(game, entry + 0x28u, 2u);
    }
}

// Constructor of the manager: base constructor, vtable 0x08CDA9A0, clears its fields, builds its sub-objects, clears two globals and ends
// in 0x08B3FF98.
GT_FUNCTION(0x08B451A0u, func_08B451A0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        func_08B08840(game, self);
        put(game, self, 0x08CDA9A0u);
        put(game, self + 0xC0u, 0xFFFFFFFFu);
        put8(game, self + 0xADu, 0u);
        put(game, self + 0xB0u, 0u);
        put16(game, self + 0xB4u, 0u);
        for (u32 offset = 0xB6u; offset <= 0xBAu; ++offset) put8(game, self + offset, 0u);
        put(game, self + 0xBCu, 0u);
        put(game, self + 0xC4u, 0u);
        put(game, self + 0xC8u, 0u);
        func_08B2C350(game, self + 0xCCu);
        func_08B28DCC(game, self + 0x12Cu);
        func_08B3EB80(game, self + 0x154u);
        gt_libc_memset(game, self + 0x454u, 0u, 0x200u);
        gt_libc_memset(game, self + 0x654u, 0u, 0x200u);
        gt_libc_memset(game, self + 0x854u, 0u, 0x80u);
        put(game, self + 0x8D4u, 0x80u);
        put(game, self + 0x8D8u, 0u);
        func_08B3F75C(game, self + 0x8DCu, self + 0xCCu);
        put(game, self + 0x910u, 0u);
        put(game, self + 0x914u, 0u);
        put(game, self + 0x93Cu, 0xFFFFFFFFu);
        for (u32 offset = 0x918u; offset <= 0x930u; offset += 4u) put(game, self + offset, 0u);
        put16(game, self + 0x934u, 0u);
        put8(game, self + 0x936u, 0u);
        put16(game, self + 0x938u, 0u);
        put(game, self + 0x940u, 0u);
        put(game, self + 0x944u, 0u);
        put(game, self + 0x988u, 0u);
        put(game, self + 0x98Cu, 0u);
        func_08B3FA98(game, self + 0xBB8u);
        put(game, 0x08D69500u, 0u);
        put(game, 0x08D694FCu, 0u);
    }
      // the `lui` of the two globals
    func_08B3FF98(game, self);
}

// Offers `value` to the eight 0x16-byte entries at +0x489C through 0x08B3F964; 1 as soon as one takes it, else 0.
GT_FUNCTION(0x08B463D4u, func_08B463D4, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x20u);
    u32 entry = object + 0x489Cu;
    for (u32 i = 0u; i < 8u; ++i, entry += 0x16u) {
        if (func_08B3F964(game, entry, value) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

// Returns byte +0x32 of the listed item (+0x30) whose key is a1, or 0; the list is read between virtuals +0x14 and +0x18 (lock, unlock).
GT_FUNCTION(0x08B464E0u, func_08B464E0, Word, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x10u);
    call_virtual(game, self, 0x14u, {self});
    u32 result = 0u;
    for (u32 node = word(game, self + 0x30u); node != 0u; node = word(game, node + 8u)) {
        const u32 item = word(game, node);
        if (key == word(game, item)) {
            result = u8_at(game, item + 0x32u);
            break;
        }
    }
    call_virtual(game, self, 0x18u, {self});
    return result;
}

} // namespace gt::game
