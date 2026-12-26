// Functions from 08C78000 on, in address order.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Forwards to the base at this + 0xC (see forward_to_base).
GT_FUNCTION(0x08C78278u, func_08C78278, Word, (Game &game, u32 object)) {
    u32 returned = 0u;
    u32 answer = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 next_a0 = object + 0xCu;
        {
            const u32 result = func_08C78130(game, next_a0);
            answer = result; returned = answer;
        }
        if (answer != 0u) return returned;
    }
    const u32 base = object + word(game, word(game, object) - 0xCu);
    return func_08C54CFC(game, base, word(game, base + 0x14u) | 4u);
}

// 0x08C782C4 (a0 = object): 0x08C78130(a0 + 4); a non-zero answer is the result, otherwise the object's subobject
// (base of *a0 at -0xC) sets bit 2 of its word at +0x14 and goes on in the tail call 0x08C54CFC.
GT_FUNCTION(0x08C782C4u, func_08C782C4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 found = func_08C78130(game, self + 4u);
    if (found != 0u) return found;
    const u32 whole = self + word(game, word(game, self) - 0xCu);
    frame.close();
    return func_08C54CFC(game, whole, word(game, whole + 0x14u) | 4u);
}

// Forwards to the base at this + 0x8 (see forward_to_base).
GT_FUNCTION(0x08C78310u, func_08C78310, Word, (Game &game, u32 object)) {
    u32 returned = 0u;
    u32 answer = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 next_a0 = object + 0x8u;
        {
            const u32 result = func_08C78130(game, next_a0);
            answer = result; returned = answer;
        }
        if (answer != 0u) return returned;
    }
    const u32 base = object + word(game, word(game, object) - 0xCu);
    return func_08C54CFC(game, base, word(game, base + 0x14u) | 4u);
}

GT_FUNCTION(0x08C78574u, func_08C78574, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        {
            const u32 self = a0;
            const u32 flags = a2 | 0x10u;
            const bool opened = func_08C7835C(game, self + 4u, a1, flags) != 0u;
            const u32 vtable = word(game, self);
            const u32 object = self + word(game, vtable - 0xCu);
            frame.close();
            return func_08C54CFC(game, object, opened ? 0u : (word(game, object + 0x14u) | 4u));
        }
    }
}

GT_FUNCTION(0x08C785D8u, func_08C785D8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    {
        Frame frame(game, 0x10u);
        {
            const u32 self = a0;
            const u32 flags = a2 | 0x8u;
            const bool opened = func_08C7835C(game, self + 8u, a1, flags) != 0u;
            const u32 vtable = word(game, self);
            const u32 object = self + word(game, vtable - 0xCu);
            frame.close();
            return func_08C54CFC(game, object, opened ? 0u : (word(game, object + 0x14u) | 4u));
        }
    }
}

// Initialises the object at a0: vtable 0x08CDC298 at +0, a member at +0x24 (0x08B61708), vtable 0x08CDBDF0 at +0x1C
// with a call on it (0x08B5D34C); then tail-calls 0x08B64654 with a0 = the object.
GT_FUNCTION(0x08C7863Cu, func_08C7863C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDC298u);
        {
            func_08C78130(game, self);
        }
        func_08B61708(game, self + 0x24u);
        put(game, self, 0x08CDBDF0u);
        func_08B5D34C(game, self + 0x1Cu);
    }
    func_08B64654(game, self);
}

// 0x08C786B4: destructor-shaped — puts 0x08CDC298 at *a0, runs 0x08C78130(a0), releases a0+0x24, replaces the word with
// 0x08CDBDF0 and tail-calls 0x08B5D34C(a0+0x1C).
GT_FUNCTION(0x08C786B4u, func_08C786B4, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDC298u);
        func_08C78130(game, self);
        func_08B61708(game, self + 0x24u);
        put(game, self, 0x08CDBDF0u);
    }
    func_08B5D34C(game, self + 0x1Cu);
}

// 0x08C78724 (a0 = an object of a virtual base): tail call 0x08C78744(this + *(*(this) - 0xC)).
GT_FUNCTION(0x08C78724u, func_08C78724, Void, (Game &game, u32 self)) {
    const u32 offset = word(game, word(game, self) - 0xCu);
    func_08C78744(game, self + offset);
}

// 0x08C78738: `addiu a0, a0, -8`, then 0x08C78744(a0 - 8) — a second-base adjustment with nothing loaded (the offset
// member at -0xC of the first base is not read here). v0 is not written.
GT_FUNCTION(0x08C78738u, func_08C78738, Void, (Game &game, u32 a0)) {
    func_08C78744(game, a0 - 8u);
}

// 0x08C787F8: the same destructor shape as func_08C786B4, calling the same helpers.
GT_FUNCTION(0x08C787F8u, func_08C787F8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDC298u);
        func_08C78130(game, self);
        func_08B61708(game, self + 0x24u);
        put(game, self, 0x08CDBDF0u);
    }
    func_08B5D34C(game, self + 0x1Cu);
}

GT_FUNCTION(0x08C79184u, func_08C79184, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 value = func_08B61534(game, a0 + 44u);
    return value & 0xFFu;
}

GT_FUNCTION(0x08C791C0u, func_08C791C0, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 value = func_08B61534(game, a0 + 44u);
    return value & 0xFFu;
}

GT_FUNCTION(0x08C791FCu, func_08C791FC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 value = func_08B61534(game, a0 + 40u);
    return value & 0xFFu;
}

GT_FUNCTION(0x08C79238u, func_08C79238, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 value = func_08B61534(game, a0 + 40u);
    return value & 0xFFu;
}

GT_FUNCTION(0x08C79274u, func_08C79274, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 value = func_08B61534(game, a0 + 48u);
    return value & 0xFFu;
}

GT_FUNCTION(0x08C792B0u, func_08C792B0, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 value = func_08B61534(game, a0 + 48u);
    return value & 0xFFu;
}

// --- lookups through a vtable that answer a float ----------------------------------------------------------------
// Own body (not copy_object_vtables): the asm passes the sub-object call a second argument, word(source + 0xC), which the
// shared helper does not pass. Final v1 = self + displacement, a0 = word(source + 8) as the asm leaves them.
GT_FUNCTION(0x08C7978Cu, func_08C7978C, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 primary = word(game, source);
    const u32 source_sub = word(game, source + 0xCu);
    const u32 primary_displacement = word(game, primary - 0xCu);
    put(game, self, primary);
    put(game, self + primary_displacement, source_sub);
    func_08C786B4(game, self + 8u);
    const u32 secondary = word(game, source + 4u);
    const u32 last = word(game, source + 8u);
    const u32 displacement = word(game, secondary - 0xCu);
    put(game, self, secondary);
    put(game, self + 4u, 0u);
    put(game, self + displacement, last);
    return secondary;
}

// 0x08C79814: the same adjustment, tail call 0x08C79828.
GT_FUNCTION(0x08C79814u, func_08C79814, Void, (Game &game, u32 self)) {
    const u32 offset = word(game, word(game, self) - 0xCu);
    func_08C79828(game, self + offset);
}

// 0x08C798E8: the same adjustment, tail call 0x08C798FC.
GT_FUNCTION(0x08C798E8u, func_08C798E8, Void, (Game &game, u32 self)) {
    const u32 offset = word(game, word(game, self) - 0xCu);
    func_08C798FC(game, self + offset);
}

// A derived destructor: vtable stores, a member release at this + 0xAC, then a chain destructor.
GT_FUNCTION(0x08C798FCu, func_08C798FC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDC314u);
    put(game, self + 0xACu, 0x08CDC328u);
    func_08C786B4(game, self + 8u);
    const u32 base = 0x08CDC2F8u;
    const u32 first = word(game, base + 4u);
    const u32 second = word(game, base + 8u);
    const u32 offset = word(game, first - 0xCu);
    put(game, self, first);
    put(game, self + offset, second);
    put(game, self + 4u, 0u);
    put(game, self + 0xACu, 0x08CDB088u);
    func_08B6543C(game, self + 0xACu);
    frame.close();
    func_08B64654(game, self);
}

// 0x08C799C4(self, source): makes self a copy of source: self->+0 = source->+0, and the two member object slots are
// copied at self + word(source->+X - 0xC) (X = 4 and 0); then func_08C771D4(self + 4) and
// func_08C54A7C(self + word(self->+0 - 0xC), self + 4).
GT_FUNCTION(0x08C799C4u, func_08C799C4, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    // The original loads the four fields and both member slot addresses before its first store.
    const u32 first = word(game, source);
    const u32 second = word(game, source + 4u);
    const u32 third = word(game, source + 8u);
    const u32 fourth = word(game, source + 0xCu);
    const u32 second_slot = self + word(game, second - 0xCu);
    const u32 first_slot = self + word(game, first - 0xCu);
    put(game, second_slot, third);
    put(game, self, first);
    put(game, first_slot, fourth);  // the delay slot of the call: stored before the callee runs
    // The first call leaves a0 = self + 4, a1 = source (untouched), a2 = first_slot, a3 = third, t0 = first, t1 = fourth.
    func_08C771D4(game, self + 4u);
    return func_08C54A7C(game, self + word(game, word(game, self) - 0xCu), self + 4u);
}

// 0x08C79EC4: the same adjustment, tail call 0x08C79ED8.
GT_FUNCTION(0x08C79EC4u, func_08C79EC4, Void, (Game &game, u32 self)) {
    const u32 offset = word(game, word(game, self) - 0xCu);
    func_08C79ED8(game, self + offset);
}

// 0x08C79F90: the same adjustment, tail call 0x08C79FA4.
GT_FUNCTION(0x08C79F90u, func_08C79F90, Void, (Game &game, u32 self)) {
    const u32 offset = word(game, word(game, self) - 0xCu);
    func_08C79FA4(game, self + offset);
}

// A derived constructor: two vtable stores, a base constructor at this + 4, an RTTI/offset word fix-up, then a base
// constructor at this + 0xA8 and a chain constructor.
GT_FUNCTION(0x08C79FA4u, func_08C79FA4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDC374u);
    put(game, self + 0xA8u, 0x08CDC388u);
    func_08C786B4(game, self + 4u);
    const u32 base = 0x08CDC358u;
    const u32 first = word(game, base + 4u);
    const u32 second = word(game, base + 8u);
    const u32 offset = word(game, first - 0xCu);
    put(game, self, first);
    put(game, self + offset, second);
    put(game, self + 0xA8u, 0x08CDB088u);
    func_08B6543C(game, self + 0xA8u);
    frame.close();
    func_08B64654(game, self);
}

// 0x08C7A064 (a0 = the destination, a1 = the source record): copy-constructor with vtable-relative field offsets - the four
// words the source's +0, +4, +8 and +0x10 objects hold at -0xC are the destinations' offsets, +4 is zeroed, then the words at
// source +0xC, +0x14, +0x18, +0x20 and +0x24 and the source's own first word are stored through those offsets;
// 0x08C771D4(&this[0xC]) and 0x08C54A7C(this + offset, &this[0xC]).
GT_FUNCTION(0x08C7A064u, func_08C7A064, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    // The asm reads the pointer words and offset_eighth before it zeroes self + 4, and the other three offsets after it.
    const u32 offset_eighth = word(game, word(game, source + 8u) - 0xCu);
    const u32 first_word = word(game, source);
    const u32 fourth_pointer = word(game, source + 4u);
    const u32 tenth_pointer = word(game, source + 0x10u);
    put(game, self + 4u, 0u);
    const u32 offset_tenth = word(game, tenth_pointer - 0xCu);
    const u32 offset_fourth = word(game, fourth_pointer - 0xCu);
    const u32 offset_first = word(game, first_word - 0xCu);
    const u32 value_24 = word(game, source + 0x24u);
    const u32 value_c = word(game, source + 0xCu);
    const u32 value_14 = word(game, source + 0x14u);
    const u32 value_18 = word(game, source + 0x18u);
    const u32 value_20 = word(game, source + 0x20u);
    put(game, self + offset_eighth, value_c);
    put(game, self + offset_tenth + 8u, value_14);
    put(game, self + offset_fourth, value_18);
    put(game, self, first_word);
    put(game, self + offset_first, value_20);
    put(game, self + 8u, value_24);
    func_08C771D4(game, self + 0xCu);
    return func_08C54A7C(game, self + word(game, word(game, self) - 0xCu), self + 0xCu);
}

// Runs 0x08B65660 on the block at +0xB0 of the object, then writes the table at 0x08CDC420's entries into the object and
// the block (vtable words, and the sub-record words at the offsets the table gives), clears the block's +0x70..+0x84 fields,
// runs 0x08C771D4 on the +0xC record and answers 0x08C54A7C on the block with the record.
GT_FUNCTION(0x08C7A14Cu, func_08C7A14C, Word, (Game &game, u32 object)) {
    const u32 block = object + 0xB0u;
    const u32 record = object + 0xCu;
    Frame frame(game, 0x20u);
    func_08B65660(game, block);
    const u32 table = 0x08CDC420u;
    const u32 entry_a = word(game, table + 8u);
    const u32 entry_b = word(game, table + 0x10u);
    const u32 entry_c = word(game, table + 4u);
    put8(game, block + 0x74u, 0u);
    const u32 slot_a = object + word(game, entry_a - 0xCu);
    put(game, object + 4u, 0u);
    const u32 slot_b = object + word(game, entry_b - 0xCu);
    const u32 slot_c = object + word(game, entry_c - 0xCu);
    const u32 w18 = word(game, table + 0x18u);
    const u32 w0c = word(game, table + 0xCu);
    const u32 w14 = word(game, table + 0x14u);
    put(game, slot_a, w0c);
    put(game, slot_b + 8u, w14);
    put(game, slot_c, w18);
    put(game, object, 0x08CDC454u);
    put(game, block, 0x08CDC47Cu);
    put(game, object + 8u, 0x08CDC468u);
    put(game, block + 0x70u, 0u);
    put8(game, block + 0x75u, 0u);
    put(game, block + 0x78u, 0u);
    put(game, block + 0x7Cu, 0u);
    put(game, block + 0x80u, 0u);
    put(game, block + 0x84u, 0u);
    func_08C771D4(game, record);
    return func_08C54A7C(game, block, record);
}

// Copies a record of pointers into another with its base-class offsets (the vtable word at each -0xC), then calls the three
// member functions in the asm order; the last call's result is returned.
GT_FUNCTION(0x08C7A274u, func_08C7A274, Word, (Game &game, u32 self, u32 x, u32 s7, u32 fp)) {
    Frame frame(game, 0x40u);

    const u32 p8 = word(game, x + 0x8u);
    const u32 p4 = word(game, x + 0x4u);
    const u32 p10 = word(game, x + 0x10u);
    const u32 off_a = word(game, p8 - 0xCu);
    put(game, self + 0x4u, 0u);
    const u32 dst_a = self + off_a;
    const u32 off_b = word(game, p10 - 0xCu);
    const u32 dst_b = (self + 0x8u) + off_b;
    const u32 off_c = word(game, p4 - 0xCu);
    const u32 dst_c = self + off_c;
    const u32 a1_value = word(game, x + 0xCu);
    const u32 t0_value = word(game, x + 0x14u);
    const u32 t1_value = word(game, x + 0x18u);
    put(game, dst_a, a1_value);
    put(game, dst_b, t0_value);
    put(game, self, p4);
    put(game, dst_c, t1_value);
    put(game, frame.at(0x0u), x + 0x4u);

    const u32 v0 = word(game, self);
    const u32 v1_value = word(game, x + 0x1Cu);
    const u32 a0_value = word(game, v0 - 0xCu);
    put(game, self + 0x8u, v1_value);
    func_08C54A7C(game, self + a0_value, 0u);

    const u32 xv = word(game, x);
    const u32 a0_x20 = word(game, x + 0x20u);
    const u32 a1_x24 = word(game, x + 0x24u);
    const u32 vb = word(game, xv - 0xCu);
    put(game, self, xv);
    const u32 dst_e = self + vb;
    put(game, dst_e, a0_x20);
    put(game, self + 0x8u, a1_x24);
    func_08C771D4(game, self + 0xCu);

    const u32 v0_again = word(game, self);
    const u32 a0_again = word(game, v0_again - 0xCu);
    func_08C54A7C(game, self + a0_again, self + 0xCu);

    const u32 r = func_08C7835C(game, self + 0xCu, s7, fp);
    const u32 v0_base = word(game, self);
    const u32 base = self + word(game, v0_base - 0xCu);
    if (r == 0u) {
        const u32 flags = word(game, base + 0x14u) | 4u;
        return func_08C54CFC(game, base, flags);
    } else {
        return func_08C54CFC(game, base, 0u);
    }
}

// 0x08C7A710 (a0 = object): v0 = the word at -0xC of the object's vtable; a0 += v0; tail call 0x08C7A730.
GT_FUNCTION(0x08C7A710u, func_08C7A710, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    const u32 vtable = word(game, a0);
    answer = word(game, vtable - 0xCu);
    const u32 next_a0 = a0 + (answer);
    func_08C7A730(game, next_a0);
}

// 0x08C7A724: tail call 0x08C7A730(a0 - 8).
GT_FUNCTION(0x08C7A724u, func_08C7A724, Void, (Game &game, u32 a0)) {
    func_08C7A730(game, a0 - 8u);
}

} // namespace gt::game
