// Functions from 08C54000 on, in address order.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C5400Cu, func_08C5400C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08C77004(game, self);
    put(game, self, 0x08CDAF38u);
    return 0x08CDAF38u;
}

GT_FUNCTION(0x08C5403Cu, func_08C5403C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08C77004(game, self);
    put(game, self, 0x08CDAF38u);
    return 0x08CDAF38u;
}

// Sets the object at a0 to vtable 0x08CDC298, calls 0x08C78130 on it and 0x08B61708 on its +0x24 part, then sets the vtable to
// 0x08CDBDF0 and tail-calls 0x08B5D34C on its +0x1C part.
GT_FUNCTION(0x08C5457Cu, func_08C5457C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDC298u);
        func_08C78130(game, self);
        func_08B61708(game, self + 0x24u);
        put(game, self, 0x08CDBDF0u);
    }
    func_08B5D34C(game, self + 0x1Cu);
}

// Sets the object at a0 to vtable 0x08CDC298, calls 0x08C78130 on it and 0x08B61708 on its +0x24 part, then sets the vtable to
// 0x08CDBDF0 and tail-calls 0x08B5D34C on its +0x1C part (same as func_08C5457C).
GT_FUNCTION(0x08C545ECu, func_08C545EC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CDC298u);
        func_08C78130(game, self);
        func_08B61708(game, self + 0x24u);
        put(game, self, 0x08CDBDF0u);
    }
    func_08B5D34C(game, self + 0x1Cu);
}

// Getter: returns the word at +0x14 of a0.
GT_FUNCTION(0x08C5465Cu, func_08C5465C, Word, (Game &game, u32 self)) {
    return word(game, self + 0x14u);
}

GT_FUNCTION(0x08C54664u, func_08C54664, Word, (Game &game, u32 self)) {
    return word(game, self + 120u);
}

GT_FUNCTION(0x08C5466Cu, func_08C5466C, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

GT_FUNCTION(0x08C54674u, func_08C54674, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB088u);
    func_08B6543C(game, self);
}

GT_FUNCTION(0x08C54684u, func_08C54684, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB088u);
    func_08B6543C(game, self);
}

GT_FUNCTION(0x08C54694u, func_08C54694, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB088u);
    {
        Frame frame(game, 0x10u);
        func_08B6543C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C546C8u, func_08C546C8, Word, (Game &game, u32 self)) {
    return word(game, self + 112u);
}

// Swaps the field at +0x70, returning the old value.
GT_FUNCTION(0x08C546D0u, func_08C546D0, Word, (Game &game, u32 object, u32 value)) {
    const u32 previous = word(game, object + 0x70u);
    put(game, object + 0x70u, value);
    return previous;
}

GT_FUNCTION(0x08C54774u, func_08C54774, Word, (Game &, u32 first)) {
    return first;
}

// func_08C54A7C(this, a1): func_08B658FC(this, a1), func_08C548C4(this, this + 0x6C); bytes this[0x74], this[0x75] = 0, this[0x70] = this[4] = 0;
// this[0x78] = a1; this[5] = the word at 0x08C95F64 (a1 set) or 0x08C95F70 (a1 null). v0 = that word.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null a1 (beqz to the other constant: 0x08C95F70; the delay slot `sw a1, 0x78(this)` runs on both paths).
GT_FUNCTION(0x08C54A7Cu, func_08C54A7C, Word, (Game &game, u32 self, u32 argument)) {
    Frame frame(game, 0x10u);
    (void)func_08B658FC(game, self);
    (void)func_08C548C4(game, self, self + 0x6Cu);
    put8(game, self + 0x74u, 0u);
    put8(game, self + 0x75u, 0u);
    put(game, self + 0x70u, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x78u, argument);
    const u32 value = word(game, argument != 0u ? 0x08C95F64u : 0x08C95F70u);
    put(game, self + 0x14u, value);
    return value;
}

// Returns 1 when the word at +0x14 of a0 is zero, else 0.
GT_FUNCTION(0x08C54BECu, func_08C54BEC, Word, (Game &game, u32 self)) {
    return word(game, self + 0x14u) < 1u ? 1u : 0u;
}

// func_0896615C with other constants:
GT_FUNCTION(0x08C54BF8u, func_08C54BF8, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x14u) & 1u;
}

// func_08AC2230 with other constants:
GT_FUNCTION(0x08C54C04u, func_08C54C04, Word, (Game &game, u32 a0)) {
    return (word(game, a0 + 0x14u) >> 1) & 1u;
}

// True when bit 0 or 2 of the flags at +0x14 is set.
GT_FUNCTION(0x08C54C10u, func_08C54C10, Word, (Game &game, u32 a0)) {
    return (word(game, a0 + 0x14u) & 0x5u) != 0u ? 1u : 0u;
}

// 0x08C54C20 (a0 = the answer, a1 = an object with a child at +0x78, a2 = a value): func_08B5C450(a0, a1 + 0x6C),
// func_08B6594C(sp + 4, a1, a2) with func_08B5D34C(sp + 4), func_08C548C4(a1, a2), and — when the child exists —
// func_08B5C450(sp, child + 0x1C), the child's virtual +8(a1 = a2), func_08B5D1E0(child + 0x1C, a2) and
// func_08B5D34C(sp). v0 = a0.
GT_FUNCTION(0x08C54C20u, func_08C54C20, Word, (Game &game, u32 self, u32 holder, u32 value)) {
    Frame frame(game, 0x30u);
    func_08B5C450(game, self, holder + 0x6Cu);
    func_08B6594C(game, frame.at(4u), holder, value);
    func_08B5D34C(game, frame.at(4u));
    func_08C548C4(game, holder, value);
    const u32 child = word(game, holder + 0x78u);
    if (child != 0u) {
        func_08B5C450(game, frame.at(0u), child + 0x1Cu);
        call_pointer(game, word(game, word(game, child) + 8u), {child, value});
        func_08B5D1E0(game, child + 0x1Cu, value);
        func_08B5D34C(game, frame.at(0u));
    }
    return self;
}

// 0x08C54CFC: stores the bits at +0x14 (with bit 0 set when the word at +0x78 is 0) and throws (0x08B5AA30) when any of them is
// in the mask at +0x10; v0 = that intersection.
GT_FUNCTION(0x08C54CFCu, func_08C54CFC, Word, (Game &game, u32 object, u32 bits)) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    put(game, object + 0x14u, word(game, object + 0x78u) == 0u ? (bits | 1u) : bits);
    kept_v1 = word(game, object + 0x14u);
    answer = word(game, object + 0x10u) & kept_v1; result = answer;
    if (answer != 0u) {
        Frame frame(game, 0x10u);
        return func_08B5AA30(game, 0x08CB57D0u);
    }
    return result;
}

GT_FUNCTION(0x08C54D74u, func_08C54D74, Word, (Game &game, u32 first, u32 second)) {
    (void)first;
    (void)second;
    put(game, first + 0x10u, second);
    return func_08C54CFC(game, first, word(game, first + 0x14u));
}

// The stream state setters (a0 = the object, a1 = the bits): the exception mask is the word at +0x10, the state the word at +0x14.
// 0x08C54D8C ORs the bits into the state and calls 0x08B6250C when any of them is in the mask (v0 = the new state).
GT_FUNCTION(0x08C54D8Cu, func_08C54D8C, Word, (Game &game, u32 object, u32 bits)) {
    u32 kept_v1 = 0u;
    const u32 state = word(game, object + 0x14u) | bits;
    kept_v1 = bits & word(game, object + 0x10u);
    put(game, object + 0x14u, state);
    if (kept_v1 != 0u) {
        Frame frame(game, 0x10u);
        return func_08B6250C(game);
    }
    return state;
}

// Returns a0 unless bit 0 or 2 of the word at +0x14 is set.
GT_FUNCTION(0x08C54DC0u, func_08C54DC0, Word, (Game &game, u32 self)) {
    const u32 busy = word(game, self + 0x14u) & 0x5u;
    return busy != 0u ? 0u : self;
}

// Whether any of bits 0 and 2 of the word at self+0x14 is set.
GT_FUNCTION(0x08C54DD4u, func_08C54DD4, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0x14u) & 0x5u;
    return flags != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C54E74u, func_08C54E74, Word, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 temporary = frame.at(0u);

    if (self == source) {
        return self;
    }

    const u32 inline_records = self + 0x24u;
    const s32 count = static_cast<s32>(word(game, source + 0x64u));
    u32 records = inline_records;
    if (count >= 9) {
        records = static_cast<u32>(func_08B6461C(game, static_cast<u32>(count) << 3));
        for (u32 i = 0u; i != word(game, source + 0x64u); ++i) {
            put(game, records + i * 8u, 0u);
            put(game, records + i * 8u + 4u, 0u);
        }
    }

    const u32 holder = word(game, source + 0x18u);
    if (holder != 0u) func_08B6085C(game, holder + 0xCu, 1u);
    func_08B6534C(game, self, 0u);
    const u32 old_records = word(game, self + 0x68u);
    if (old_records != inline_records) {
        if (old_records != 0u) func_08B61FC0(game, old_records);
        put(game, self + 0x68u, 0u);
    }
    func_08B653DC(game, self);

    const s32 total = static_cast<s32>(word(game, source + 0x64u));
    put(game, self + 0x18u, holder);
    if (total > 0) {
        const u32 from = word(game, source + 0x68u);
        for (s32 i = 0; i != total; ++i) {
            put(game, records + static_cast<u32>(i) * 8u, word(game, from + static_cast<u32>(i) * 8u));
            put(game, records + static_cast<u32>(i) * 8u + 4u, word(game, from + static_cast<u32>(i) * 8u + 4u));
        }
    }
    put(game, self + 0x68u, records);
    put(game, self + 0x64u, static_cast<u32>(total));
    put(game, self + 0xCu, word(game, source + 0xCu));
    put(game, self + 8u, word(game, source + 8u));
    put(game, self + 4u, word(game, source + 4u));
    put(game, self + 0x70u, word(game, source + 0x70u));

    if (u8_at(game, source + 0x75u) == 0u) {
                                               put8(game, source + 0x74u, func_08C5477C(game, source, 0x20u));
                                               put8(game, source + 0x75u, 1u);
                                           }
    if (u8_at(game, self + 0x75u) == 0u) {
                                             put8(game, self + 0x74u, func_08C5477C(game, self, 0x20u));
                                             put8(game, self + 0x75u, 1u);
                                         }
    put8(game, self + 0x74u, u8_at(game, source + 0x74u));

    func_08B5C450(game, temporary, source + 0x6Cu);
    func_08B5D1E0(game, self + 0x6Cu, temporary);
    func_08B5D34C(game, temporary);
    func_08C548C4(game, self, self + 0x6Cu);
    func_08B6534C(game, self, 2u);
    put(game, self + 0x10u, word(game, source + 0x10u));
    func_08C54CFC(game, self, word(game, self + 0x14u));
    return self;
}

// 0x08C553B0 (a0 = a destination block, a1 = a record of six words): the words at +0, +4 and +0xC of the record are
// addresses, and the word at -0xC of each relocates a place inside the block (the compiler's "base of the subobject"):
// the record's +0x14 goes to that place of a1[0], the block's +4 is zeroed and its +8 keeps a1[0xC], the record's
// +0x10 goes at +8 of the place of a1[0xC], a1[4] to the block's +0 and a1[8] to the place of a1[4].
// v0 = the first of those places, v1 = the word from +0x14.
GT_FUNCTION(0x08C553B0u, func_08C553B0, Word, (Game &game, u32 self, u32 record)) {
    const u32 word_00 = word(game, record);
    const u32 word_04 = word(game, record + 4u);
    const u32 word_08 = word(game, record + 8u);
    const u32 word_0C = word(game, record + 0xCu);
    const u32 word_10 = word(game, record + 0x10u);
    const u32 word_14 = word(game, record + 0x14u);
    const u32 place_00 = self + word(game, word_00 - 0xCu);
    const u32 place_04 = self + word(game, word_04 - 0xCu);
    const u32 place_0C = self + word(game, word_0C - 0xCu);
    put(game, place_00, word_14);
    put(game, self + 4u, 0u);
    put(game, self + 8u, word_0C);
    put(game, place_0C + 8u, word_10);
    put(game, self, word_04);
    put(game, place_04, word_08);
    return place_00;
}

GT_FUNCTION(0x08C553FCu, func_08C553FC, Void, (Game &game, u32 a0)) {
    const u32 offset = word(game, word(game, a0) - 0xCu);
    func_08C5541C(game, a0 + offset);
}

GT_FUNCTION(0x08C55410u, func_08C55410, Void, (Game &game, u32 a0)) {
    func_08C5541C(game, a0 + 0xFFFFFFF8u);
}

// 0x08C5541C: links the 0xC-byte record at a0 to the two entries of the table at 0x08CDB0E0 (their pointers are the table's
// words, relative to the entries' own +-0xC), sets the vtable 0x08CDB088 at +0xC, and tail-calls 0x08B6543C(a0+0xC, linked a1, linked a2, a3).
GT_FUNCTION(0x08C5541Cu, func_08C5541C, Void, (Game &game, u32 self)) {
    const u32 table = 0x08CDB0E0u;
    const u32 link_a = word(game, table + 0xCu);
    const u32 link_b = word(game, table + 4u);
    const u32 link_c = word(game, table + 8u);
    const u32 a1 = self + word(game, link_a - 0xCu);
    const u32 a2 = self + word(game, link_b - 0xCu);
    const u32 t0 = word(game, table + 0x10u);
    put(game, self + 8u, link_a);
    put(game, a1 + 8u, t0);
    put(game, self + 4u, 0u);
    put(game, self, link_b);
    put(game, a2, link_c);
    put(game, self + 0xCu, 0x08CDB088u);
    func_08B6543C(game, self + 0xCu);
}

GT_FUNCTION(0x08C55470u, func_08C55470, Void, (Game &game, u32 a0)) {
    const u32 offset = word(game, word(game, a0) - 0xCu);
    func_08C55490(game, a0 + offset);
}

GT_FUNCTION(0x08C55484u, func_08C55484, Void, (Game &game, u32 a0)) {
    func_08C55490(game, a0 + 0xFFFFFFF8u);
}

// Constructor of a class with virtual bases: installs the vtable pointers from the VTT.
GT_FUNCTION(0x08C55504u, func_08C55504, Void, (Game &game, u32 self, u32 vtt)) {
    const u32 table1 = word(game, vtt + 4u);
    const u32 table0 = word(game, vtt);
    const u32 table3 = word(game, vtt + 0xCu);
    const u32 offset1 = word(game, table1 - 0xCu);
    put(game, self + 4u, 0u);
    const u32 base1 = self + offset1;
    const u32 offset3 = word(game, table3 - 0xCu);
    const u32 offset0 = word(game, table0 - 0xCu);
    const u32 table6 = word(game, vtt + 0x18u);
    const u32 table2 = word(game, vtt + 8u);
    const u32 table4 = word(game, vtt + 0x10u);
    const u32 table5 = word(game, vtt + 0x14u);
    const u32 base3 = self + offset3;
    const u32 base0 = self + offset0;
    put(game, base1, table2);
    put(game, base3 + 8u, table4);
    put(game, self, table0);
    put(game, base0, table5);
    put(game, self + 8u, table6);
}

GT_FUNCTION(0x08C55560u, func_08C55560, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        const u32 table = word(game, self);
        low_word_before(game, table); call_address(game, a1, {self + word(game, table - 0xCu)});
    }
    return self;
}

GT_FUNCTION(0x08C55594u, func_08C55594, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        const u32 table = word(game, self);
        low_word_before(game, table); call_address(game, a1, {self + word(game, table - 0xCu)});
    }
    return self;
}

GT_FUNCTION(0x08C555C8u, func_08C555C8, Word, (Game &game, u32 self)) {
    return u8_at(game, self);
}

GT_FUNCTION(0x08C555D0u, func_08C555D0, Word, (Game &game, u32 self)) {
    return word(game, self + 4u);
}

GT_FUNCTION(0x08C555D8u, func_08C555D8, Word, (Game &game, u32 self, u32 second, u32 third)) {
    u32 adjusted;
    {
        Frame frame(game, 0x10u);
        adjusted = func_08C5477C(game, self + word(game, word(game, self) - 0xCu), 0x0000000Au);
    }
    return func_08B5FB4C(game, self, second, third, adjusted);
}

// Sets a field of the virtual base; returns this.
GT_FUNCTION(0x08C55634u, func_08C55634, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, self);
    const u32 offset = word(game, table - 0xCu);
    put(game, self + offset + 0x4u, a1);
    return self;
}

// Stores a1 at +8 of the base at a0 plus the vtable offset -0xC; returns a0.
GT_FUNCTION(0x08C5564Cu, func_08C5564C, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, self);
    const u32 base = self + word(game, table + 0xFFFFFFF4u);
    put(game, base + 0x8u, a1);
    return self;
}

// Sets the basefield bits of the stream's flags from a numeric base (8, 10, 16; anything else clears them).
GT_FUNCTION(0x08C5573Cu, func_08C5573C, Word, (Game &game, u32 stream, u32 base)) {
    const u32 ios = stream + word(game, word(game, stream) - 0xCu);
    u32 bits = 0x40u;
    if (base != 8u) {
        if (base == 0xAu) bits = 2u;
        else bits = base == 0x10u ? 8u : 0u;
    }
    put(game, ios + 0xCu, (word(game, ios + 0xCu) & 0xFFFFFFB5u) | bits);
    return stream;
}

// Sets the bits a1 in the state of the virtual base.
GT_FUNCTION(0x08C55788u, func_08C55788, Word, (Game &game, u32 self, u32 a1)) {
    const u32 base = self + word(game, word(game, self) - 0xCu);
    const u32 state = word(game, base + 0xCu) | a1;
    put(game, base + 0xCu, state);
    return self;
}

// Clears the bits a1 in the state of the virtual base.
GT_FUNCTION(0x08C557A8u, func_08C557A8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 mask = ~a1;
    const u32 base = self + word(game, word(game, self) - 0xCu);
    const u32 state = word(game, base + 0xCu) & mask;
    put(game, base + 0xCu, state);
    return self;
}

// 0x08C55C24 (a0 = object, a1 = a source object, a2 = an argument): stores the source's vtable word at *this and its
// +4 word at this + vtable[-0xC], clears +4, then calls 0x08C54A7C(this + vtable[-0xC], a2, vtable).
GT_FUNCTION(0x08C55C24u, func_08C55C24, Word, (Game &game, u32 self, u32 source, u32 argument_value)) {
    Frame frame(game, 0x10u);
    const u32 vtable = word(game, source);
    const u32 second = word(game, source + 4u);
    const u32 offset = word(game, vtable - 0xCu);
    put(game, self, vtable);
    put(game, self + offset, second);
    const u32 stored = word(game, self);
    put(game, self + 4u, 0u);
    const u32 inner = word(game, stored - 0xCu);
    return func_08C54A7C(game, self + inner, argument_value);
}

// Like func_08C70988: copies the pair from a1, zeroes +4 of a0 and stores the second word at a0 + offset.
GT_FUNCTION(0x08C55D18u, func_08C55D18, Void, (Game &game, u32 self, u32 src)) {
    const u32 first = word(game, src + 0x0u);
    const u32 second = word(game, src + 0x4u);
    const u32 offset = word(game, first - 0xCu);
    put(game, self + 0x0u, first);
    put(game, self + 0x4u, 0u);
    put(game, self + offset, second);
}

GT_FUNCTION(0x08C55D38u, func_08C55D38, Void, (Game &game, u32 a0)) {
    const u32 offset = word(game, word(game, a0) - 0xCu);
    func_08C55D4C(game, a0 + offset);
}

// 0x08C55D4C: vtable words at +0 and +8, a zero at +4, a tail call on this + 8 (v0 = this, v1 = the second vtable).
GT_FUNCTION(0x08C55D4Cu, func_08C55D4C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CDB174u);
    put(game, self + 8u, 0x08CDB088u);
    put(game, self + 4u, 0u);
    func_08B6543C(game, self + 8u);
}

GT_FUNCTION(0x08C55D74u, func_08C55D74, Void, (Game &game, u32 a0)) {
    const u32 offset = word(game, word(game, a0) - 0xCu);
    func_08C55D88(game, a0 + offset);
}

// Installs the vtables of a stream and its virtual base from the VTT.
GT_FUNCTION(0x08C55DD0u, func_08C55DD0, Word, (Game &game, u32 self, u32 table)) {
    const u32 vtable = word(game, table);
    const u32 base_vtable = word(game, table + 4u);
    const u32 offset = word(game, vtable - 0xCu);
    put(game, self, vtable);
    const u32 base = self + offset;
    put(game, self + 4u, 0u);
    put(game, base, base_vtable);
    return base;
}

// istream >> char*: reads one word into `out`, honouring the stream's width, and sets eof/fail bits.
GT_FUNCTION(0x08C561C8u, func_08C561C8, Word, (Game &game, u32 stream, u32 out)) {
    const Frame frame(game, 0x30u);
    const auto ios = [&]() { return stream + word(game, word(game, stream) - 0xCu); };
    func_08C55FDC(game, frame.at(0u), stream, 0u);
    u32 state = 0u;
    s32 count = 0;
    if (u8_at(game, frame.at(0u)) == 0u) {
        state = 4u;
    } else {
        const u32 base = ios();
        s32 width = static_cast<s32>(word(game, base + 8u));
        if (width <= 0) width = 0x7FFFFFFF;
        const u32 locale = frame.at(4u);
        func_08B5C450(game, locale, base + 0x6Cu);
        const u32 ctype = func_08B64C80(game, locale);
        func_08B5D34C(game, locale);
        const u32 buffer = word(game, ios() + 0x78u);
        const auto peek = [&]() -> u32 {
            const u32 next = word(game, buffer + 8u);
            if (next < word(game, buffer + 0xCu)) return u8_at(game, next);
            return call_pointer(game, word(game, word(game, buffer) + 0x24u), {buffer}).v0;
        };
        const auto is_space = [&](u32 character) {
            const u32 table = word(game, ctype + 0x18u);
            return (u8_at(game, table + (character & 0xFFu)) & 0x8u) != 0u;
        };
        u32 character = peek();
        const s32 limit = width - 1;
        if (limit <= 0) {
            state = character == 0xFFFFFFFFu ? 2u : 0u;
        } else if (character == 0xFFFFFFFFu) {
            state = 2u;
        } else if (!is_space(character)) {
            s32 stored = 1;
            for (;;) {
                put8(game, out, static_cast<u8>(character));
                count = stored;
                const u32 next = word(game, buffer + 8u);
                const bool buffered = next < word(game, buffer + 0xCu);
                ++out;
                u32 taken = 0u;
                if (buffered) {
                    taken = u8_at(game, next);
                    put(game, buffer + 8u, next + 1u);
                } else {
                    taken = call_pointer(game, word(game, word(game, buffer) + 0x28u), {buffer}).v0;
                }
                character = taken == 0xFFFFFFFFu ? 0xFFFFFFFFu : peek();
                if (!(stored < limit)) {
                    state = character == 0xFFFFFFFFu ? 2u : 0u;
                    break;
                }
                if (character == 0xFFFFFFFFu) {
                    state = 2u;
                    break;
                }
                ++stored;
                if (is_space(character)) break;
            }
        }
        put8(game, out, 0u);
        put(game, ios() + 8u, 0u);
        if (count == 0) state |= 4u;
    }
    if (state != 0u) {
        const u32 target = ios();
        func_08C54CFC(game, target, word(game, target + 0x14u) | state);
    }
    return stream;
}

// Tail call to 0x08C561C8 with the same arguments.
GT_FUNCTION(0x08C564A0u, func_08C564A0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08C561C8(game, a0, a1);
}

GT_FUNCTION(0x08C564A8u, func_08C564A8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C561C8(game, a0, a1);
}

// Reads one character from the stream's buffer; a -1 end marker sets the stream's state bits 1|2 and returns the
// stream, otherwise returns the character in *a1 (a1 = a0 when that path is taken).
GT_FUNCTION(0x08C564B0u, func_08C564B0, Word, (Game &game, u32 self, u32 out)) {
    const Frame frame(game, 0x20u);
    func_08C55FDC(game, frame.at(0u), self, 0u);
    if (u8_at(game, frame.at(0u)) == 0u) {
        low_word_before(game, self); return self;
    }
    const u32 vtable = word(game, self);
    const u32 base = self + word(game, vtable - 0xCu);
    const u32 buffer = word(game, base + 0x78u);
    const u32 position = word(game, buffer + 0x8u);
    const u32 limit = word(game, buffer + 0xCu);
    u32 ch;
    if (position < limit) {
        ch = u8_at(game, position);
        put(game, buffer + 0x8u, position + 1u);
    } else {
        const u32 fn = word(game, word(game, buffer) + 0x28u);
        ch = call_pointer(game, fn, {buffer}).v0;
    }
    if (ch != 0xFFFFFFFFu) {
        put8(game, out + 0x0u, ch);
        return self;
    }
    const u32 vtable2 = word(game, self);
    const u32 base2 = self + word(game, vtable2 - 0xCu);
    func_08C54CFC(game, base2, word(game, base2 + 0x14u) | 0x6u);
    return self;
}

// Tail call to 0x08C564B0 with the same arguments.
GT_FUNCTION(0x08C565E4u, func_08C565E4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08C564B0(game, a0, a1);
}

GT_FUNCTION(0x08C565ECu, func_08C565EC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08C564B0(game, a0, a1);
}

// -------------------------------------------------------------------------------------------------------------------------
// 0x08C56A90 (a0 = object, a1 = a key, a2 = the value): clears the word at +4, then 0x08C55FDC(&byte, object, 1)
// decides. When the byte is set, the object at [object + vtable[-0xC] + 0x78] has its virtual +0x20 called with
// (it, key, value) and the answer stored at +4; when the answer is not the value, the same adjusted object's +0x14
// word (with bit 1 and bit 2 set) goes to 0x08C54CFC. v0 = the object on every path.
GT_FUNCTION(0x08C56A90u, func_08C56A90, Word, (Game &game, u32 self, u32 key, u32 value)) {
    Frame frame(game, 0x20u);
    put(game, self + 4u, 0u);
    func_08C55FDC(game, frame.at(0u), self, 1u);
    if (u8_at(game, frame.at(0u)) != 0u) {
        const u32 adjusted = self + word(game, word(game, self) - 0xCu);
        const u32 object = word(game, adjusted + 0x78u);
        const u32 answer = call_pointer(game, word(game, word(game, object) + 0x20u), {object, key, value}).v0;
        put(game, self + 4u, answer);  // stored in the `beq` delay slot, so on both paths below
        if (value != answer) {
            const u32 again = self + word(game, word(game, self) - 0xCu);
            func_08C54CFC(game, again, word(game, again + 0x14u) | 6u);
        }
    }
    return self;
}

// Reads from the reader at self until the delimiter byte, the reader's -1 or a failed push into the sink, counting the
// characters pushed and setting the sub-object flags when nothing was read or a push failed. self is the reader host,
// sink the byte sink and delimiter the delimiter byte; returns self.
GT_FUNCTION(0x08C56DDCu, func_08C56DDC, Word, (Game &game, u32 self, u32 sink, u32 delimiter)) {
    Frame frame(game, 0x30u);
    const u32 delimiter_byte = delimiter & 0xFFu;
    u32 flags = 0u;

    put(game, self + 4u, 0u);
    func_08C55FDC(game, frame.at(0x00u), self, 1u);
    if (u8_at(game, frame.at(0x00u)) == 0u) {
        if (word(game, self + 4u) == 0u) {
            const u32 sub = self + word(game, word(game, self) - 0xCu);
            func_08C54CFC(game, sub, word(game, sub + 0x14u) | 4u);
        }
        return self;
    }

    const u32 reader = word(game, self + word(game, word(game, self) - 0xCu) + 0x78u);
    u32 character;
    if (word(game, reader + 8u) < word(game, reader + 0xCu)) {
        character = u8_at(game, word(game, reader + 8u));
    } else {
        character = call_virtual(game, reader, 0x24u, {reader}).v0;
    }
    for (;;) {
        if (character == 0xFFFFFFFFu) {
            flags = 2u;
            break;
        }
        if (delimiter_byte == character) {
            flags = 0u;
            break;
        }
        const u32 byte = character & 0xFFu;
        const u32 current = word(game, sink + 0x14u);
        u32 pushed;
        if (current < word(game, sink + 0x18u)) {
            put8(game, current, byte);
            put(game, sink + 0x14u, word(game, sink + 0x14u) + 1u);
            pushed = byte;
        } else {
            pushed = call_virtual(game, sink, 0x34u, {sink, byte}).v0;
        }
        if (pushed == 0xFFFFFFFFu) {
            flags = character == pushed ? 2u : 0u;
            break;
        }
        put(game, self + 4u, word(game, self + 4u) + 1u);
        const u32 at = word(game, reader + 8u);
        if (at < word(game, reader + 0xCu)) {
            character = u8_at(game, at);
            put(game, reader + 8u, at + 1u);
        } else {
            character = call_virtual(game, reader, 0x28u, {reader}).v0;
        }
        if (character != 0xFFFFFFFFu) {
            const u32 next = word(game, reader + 8u);
            if (next < word(game, reader + 0xCu)) {
                character = u8_at(game, next);
            } else {
                character = call_virtual(game, reader, 0x24u, {reader}).v0;
            }
        }
        if (character == 0xFFFFFFFFu) {
            flags = 2u;
            break;
        }
    }

    if (word(game, self + 4u) == 0u) {
        const u32 sub = self + word(game, word(game, self) - 0xCu);
        func_08C54CFC(game, sub, word(game, sub + 0x14u) | flags | 4u);
    } else if (flags != 0u) {
        const u32 sub = self + word(game, word(game, self) - 0xCu);
        func_08C54CFC(game, sub, word(game, sub + 0x14u) | flags);
    }
    return self;
}

GT_FUNCTION(0x08C572C8u, func_08C572C8, Word, (Game &game, u32 self, u32 second, u32 third)) {
    u32 adjusted;
    {
        Frame frame(game, 0x10u);
        adjusted = func_08C5477C(game, self + word(game, word(game, self) - 0xCu), 0x0000000Au);
    }
    return func_08C57080(game, self, second, third, adjusted);
}

} // namespace gt::game
