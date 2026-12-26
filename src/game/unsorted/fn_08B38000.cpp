// Functions from 08B38000 on, in address order.
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Index of the first 16-byte element (of the array at a0+0x14, its end at +0x18) whose byte +9 is non-zero, else -1.
// Index of the first 16-byte entry of the array that starts at the word at a0+0x14 (length (word at a0+0x18 - start) >> 4) with a
// zero byte at +9; -1 when there is none. Returns through v0 (v1 is the last loop offset, as the asm leaves it).
GT_FUNCTION(0x08B38074u, func_08B38074, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    const u32 begin = word(game, a0 + 0x14u);
    const u32 end = word(game, a0 + 0x14u + 4u);
    const u32 count = static_cast<u32>(static_cast<s32>((end - begin)) >> 4u);
    u32 index = 0u;
    while (index < count) {
        kept_v1 = u8_at(game, begin + (index << 4) + 9u);
        if (kept_v1 == 0u) {
            return index;
        }
        ++index;
    }
    kept_v1 = index << 4;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B3883Cu, func_08B3883C, Word, (Game &game, u32 initialize, u32 priority)) {
    u32 result = 0u;
    // Static constructor / destructor of the global holder, chosen by the first argument.
    if (initialize == 1) {
        result = 0xFFFFu;
        if (priority == 0xFFFFu) {
            result = 0x08CDA8E8u;
            put(game, 0x08D694D4u, 0x08CDA8E8u);
            put(game, 0x08D694D4u + 0x4, 0);
        }
        return result;
    }
    if (initialize != 0) return 1;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const u32 shared = word(game, 0x08D694D4u + 0x4);
    put(game, 0x08D694D4u, 0x08CDA8F8u);
    if (shared == 0) return 0x08CDA8F8u;
    const u32 references = word(game, shared + 0x4) - 1;
    put(game, shared + 0x4, references);
    if (references != 0) return references;
    const u32 table = word(game, shared);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x4), {shared}).v0;
}

// 0x08B388FC (a0 = a pointer to a string block): steps the end pointer at +8 down over continuation bytes (a negative signed
// byte with its top two bits at 0, i.e. 0x80-0xBF) until it reaches the start at +4 or a non-continuation byte. v0 = that byte
// sign-extended, or the start when the loop ran out.
GT_FUNCTION(0x08B388FCu, func_08B388FC, Void, (Game &game, u32 self)) {
    const u32 limit = word(game, self + 4u);
    for (;;) {
        const u32 current = word(game, self + 8u);
        if (current == limit) {
            break;
        }
        const u32 previous = current - 1u;
        put(game, self + 8u, previous);
        const u32 byte = u8_at(game, previous);
        const u32 sign_extended = static_cast<u32>(static_cast<s32>(static_cast<s8>(byte)));
        if (static_cast<s32>(sign_extended) >= 0 || (byte & 0xC0u) != 0u) break;
    }
}

GT_FUNCTION(0x08B38A14u, func_08B38A14, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        for (;;) {
            const u32 c = func_08B38938(game, self); result = c;
            if (c != 0xCu && c != 0x20u && c != 0xAu && c != 0xDu && c != 9u && c != 0xBu) break;
        }
    }
    return result;
}

// func_08B38C78 with other constants:
GT_FUNCTION(0x08B38C00u, func_08B38C00, Word, (Game &game, u32 self, u32 half, u32 a2, u32 a3)) {
    u32 result = 0u;
    const u32 first = word(game, a2 + 4u);
    const u32 second = word(game, a3 + 4u);
    put(game, self, 0x08CDA928u);
    put16(game, self + 8u, static_cast<u16>(half));
    put(game, self + 4u, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0xCu, 0x08CDA8E8u);
    put(game, self + 0x14u, 0x08CDA8F8u);
    put(game, self + 0x18u, first);
    result = 0x08CDA8E8u;
    if (first != 0u) {
        const u32 count = word(game, first + 4u) + 1u;
        put(game, first + 4u, count);
        result = count;
    }
    put(game, self + 0x1Cu, 0x08CDA8F8u);
    put(game, self + 0x14u, 0x08CDA908u);
    put(game, self + 0x20u, second);
    if (second != 0u) {
        const u32 count = word(game, second + 4u) + 1u;
        put(game, second + 4u, count);
        result = count;
    }
    put(game, self + 0x1Cu, 0x08CDA908u);
    return result;
}

// 0x08B38C78 (a0 = the record, a1 = a halfword, a2 / a3 = two shared records): vtables 0x08CDA928, 0x08CDA8E8 and
// 0x08CDA8F8, the halfword at +8, zeros at +4 and +0x10, the shared records at +0x18 / +0x20 with one more reference
// on each (their word +4) and the vtable 0x08CDA908 at +0x14 / +0x1C.
GT_FUNCTION(0x08B38C78u, func_08B38C78, Void, (Game &game, u32 self, u32 half, u32 a2, u32 a3)) {
    const u32 first = word(game, a2 + 4u);
    const u32 second = word(game, a3 + 4u);
    put(game, self, 0x08CDA928u);
    put16(game, self + 8u, static_cast<u16>(half));
    put(game, self + 4u, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0xCu, 0x08CDA8E8u);
    put(game, self + 0x14u, 0x08CDA8F8u);
    put(game, self + 0x18u, first);
    if (first != 0u) {
        const u32 count = word(game, first + 4u) + 1u;
        put(game, first + 4u, count);
    }
    put(game, self + 0x1Cu, 0x08CDA8F8u);
    put(game, self + 0x14u, 0x08CDA908u);
    put(game, self + 0x20u, second);
    if (second != 0u) {
        const u32 count = word(game, second + 4u) + 1u;
        put(game, second + 4u, count);
    }
    put(game, self + 0x1Cu, 0x08CDA908u);
}

// 0x08B38CF0 (a0 = this): destructor. The two members at +0x1C and +0x14 go through 0x08C50CCC; the shared object at +0x10 loses
// a reference (word +4) and, at zero, its virtual at +4 of the vtable runs with it. v0 = 0x08CD9428 (the vtable left in this).
GT_FUNCTION(0x08B38CF0u, func_08B38CF0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CDA928u);
    func_08C50CCC(game, self + 0x1Cu);
    func_08C50CCC(game, self + 0x14u);
    const u32 shared = word(game, self + 0x10u);
    put(game, self + 0xCu, 0x08CDA8F8u);
    if (shared != 0u) {
        const u32 references = word(game, shared + 4u) - 1u;
        put(game, shared + 4u, references);
        if (references == 0u) {
            const u32 vtable = word(game, shared);
            call_pointer(game, word(game, vtable + 4u), {shared});
        }
    }
    put(game, self, 0x08CD9428u);
    return 0x08CD9428u;
}

// func_08B39548 with other constants:
GT_FUNCTION(0x08B394E4u, func_08B394E4, Word, (Game &game, u32 record, u32 a1, u32 a2, u32 a3)) {
    const u32 vtable_a = 0x08CDA928u;
    const u32 vtable_b = 0x08CDA8F8u;
    const u32 vtable_c = 0x08CDA8E8u;
    const u32 vtable_d = 0x08CDA908u;
    put(game, record, vtable_a);
    put16(game, record + 8u, a1);
    put16(game, record + 0xAu, a2);
    put(game, record + 4u, 0u);
    put(game, record + 0x10u, 0u);
    const u32 node = word(game, a3 + 4u);
    put(game, record + 0x14u, vtable_b);
    put(game, record + 0xCu, vtable_c);
    put(game, record + 0x18u, node);
    u32 v0 = vtable_b;
    if (node != 0u) {
        v0 = word(game, node + 4u) + 1u;
        put(game, node + 4u, v0);
    }
    put(game, record + 0x1Cu, vtable_d);
    put(game, record + 0x14u, vtable_d);
    put(game, record + 0x20u, 0u);
    return v0;
}

// Initialises the record at a0: a1 and a2 as 16-bit fields at +8 and +0xA, the three vtable pointers, zeroed links, and the
// node a3 (its count at +4 goes up by one when it is set). Leaves v0 = the node's new count (or the vtable it was on) and
// v1 = 0x08CDA8E8.
GT_FUNCTION(0x08B39548u, func_08B39548, Void, (Game &game, u32 record, u32 a1, u32 a2, u32 a3)) {
    const u32 vtable_a = 0x08CDA928u;
    const u32 vtable_b = 0x08CDA8F8u;
    const u32 vtable_c = 0x08CDA8E8u;
    const u32 vtable_d = 0x08CDA908u;
    put(game, record, vtable_a);
    put16(game, record + 8u, a1);
    put16(game, record + 0xAu, a2);
    put(game, record + 4u, 0u);
    put(game, record + 0x10u, 0u);
    const u32 node = word(game, a3 + 4u);
    put(game, record + 0x14u, vtable_b);
    put(game, record + 0xCu, vtable_c);
    put(game, record + 0x18u, node);
    u32 v0 = vtable_b;
    if (node != 0u) {
        v0 = word(game, node + 4u) + 1u;
        put(game, node + 4u, v0);
    }
    put(game, record + 0x1Cu, vtable_d);
    put(game, record + 0x14u, vtable_d);
    put(game, record + 0x20u, 0u);
}

// Reference-counted pointer assignment: out (G4) becomes a new object (vtable 0x08CDA8F8 / 0x08CDA908 in its first word,
// its count at +4 incremented). The previous referent, if any, is released (count at +4 decremented; at zero its vtable
// slot +4 runs). Returns out.
GT_FUNCTION(0x08B395ACu, func_08B395AC, Void, (Game &game, u32 out, u32, u32 holder, u32 source)) {
    Frame frame(game, 0x30u);

    const auto add_ref = [&game](u32 obj) { put(game, obj + 4u, word(game, obj + 4u) + 1u); };

    constexpr u32 first_vtable = 0x08CDA8F8u;
    constexpr u32 second_vtable = 0x08CDA908u;
    const u32 held = word(game, holder + 4u);
    put(game, out, first_vtable);
    put(game, out + 4u, held);
    if (held != 0u) add_ref(held);

    const u32 other = word(game, source + 4u);
    put(game, out, second_vtable);
    if (other != 0u) {
        const u32 kind = u16_at(game, other + 8u);
        if (kind != 5u) {
            const u32 fresh = static_cast<u32>(func_08B62344(game, 0x24u));
            func_08B38C78(game, fresh, 1u, holder, source);
            put(game, frame.at(0u), first_vtable);
            put(game, frame.at(4u), fresh);
            if (fresh != 0u) add_ref(fresh);
            put(game, frame.at(0u), second_vtable);

            if (out != frame.at(0u)) {
                const u32 old = word(game, out + 4u);
                u32 replacement = word(game, frame.at(4u));
                if (old != 0u) {
                    const u32 references = word(game, old + 4u) - 1u;
                    put(game, old + 4u, references);
                    if (references == 0u) {
                        const u32 vtable = word(game, old);
                        call_pointer(game, word(game, vtable + 4u), {old});
                    }
                    replacement = word(game, frame.at(4u));
                }
                put(game, out + 4u, replacement);
                if (replacement != 0u) add_ref(replacement);
            }
            func_08C50CCC(game, frame.at(0u));
        }
    }
}

// 0x08B39804: sets the object at a1 to hold a2 (its words +4 and +8) and calls 0x08B39148 on it; the result goes to a slot in the frame,
// which 0x08B396D4 then fills. When that result is 0xD the object at self takes vtable 0x08CDA8F8 and the owner in the frame (+8),
// its count is bumped and the vtable is 0x08CDA908; otherwise 0x08B388D4 reports the text 0x08CB55DC, and self gets vtable
// 0x08CDA908 with a null owner. Both end by releasing the frame's object through 0x08C50CCC. Returns self.
GT_FUNCTION(0x08B39804u, func_08B39804, Void, (Game &game, u32 self, u32 object, u32 value)) {
    Frame frame(game, 0x20u);
    put(game, object + 4u, value);
    put(game, object + 8u, value);
    const u32 status = func_08B39148(game, object);
    put(game, frame.at(0u), status);
    func_08B396D4(game, frame.at(4u), object, frame.at(0u));
    const u32 kind = word(game, frame.at(0u));
    if (kind == 0xDu) {
        const u32 owner = word(game, frame.at(8u));
        put(game, self, 0x08CDA8F8u);
        put(game, self + 4u, owner);
        if (owner != 0u) put(game, owner + 4u, word(game, owner + 4u) + 1u);
        put(game, self, 0x08CDA908u);
    } else {
        func_08B388D4(game, 0x08CB55DCu);
        put(game, self, 0x08CDA908u);
        put(game, self + 4u, 0u);
    }
    func_08C50CCC(game, frame.at(4u));
}

// 0x08B3A65C: helper(0x08CB5640, a0, a1, a3), then the tail call gets (a2, a3).
GT_FUNCTION(0x08B3A65Cu, func_08B3A65C, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x10u);
    func_08B3A5E8(game, 0x08CB5640u, first, second, fourth, a4, a5, a6, a7);
    frame.close();
    return func_08B3A584(game, third, fourth);
}

// 0x08B3A710 (a0 = an object, a1 = a word): builds a 0x80-byte block, asking 0x08B3DFD0 for 1 entry of 0x40 bytes at sp + 0x30 into it, adds
// the object and a1 through 0x08B36358, releases the block with 0x08B3E06C and 0x08B3E028, and returns 0x08B36358's answer.
GT_FUNCTION(0x08B3A710u, func_08B3A710, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x80u);
    const u32 block = frame.at(0u);
    func_08B3DFD0(game, block, 1u, frame.at(0x30u), 0x40u);
    const u32 answer = func_08B36358(game, block, object, value);
    func_08B3E06C(game, block);
    func_08B3E028(game, block);
    return answer;
}

} // namespace gt::game
