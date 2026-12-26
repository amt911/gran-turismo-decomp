// Structured rewrites of functions from 08B0BB3C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, passed, object): starts a load into object (0x08B0C9AC with a header when self's byte +8 is set, else 0x08B0C99C),
// checks object's word +4; reads two 16-byte headers (0x08B0C650), the first must be 0x33627067 byte-swapped and the second
// holds the size; allocates the record 0x08B2B4D8(0x10, size), fills it with the eight header words, reads the payload into
// record+0x20 and runs 0x08B0B1F8(record); stores it at self+4 and clears self. 1 on success, 0 when object+4 is set or a
// read fails (after 0x08B0C778(object)).
GT_FUNCTION(0x08B0BB3Cu, func_08B0BB3C, Word, (Game &game, u32 self, u32 passed, u32 object)) {
    Frame frame(game, 0x60u);
    if (u8_at(game, self + 8u) != 0u) {
        const u32 length = word(game, self + 0x10u);
        const u32 data = word(game, self + 0xCu);
        put(game, frame.at(0x18u), 1u);
        put(game, frame.at(0x1Cu), data);
        put(game, frame.at(0x20u), length);
        func_08B0C9AC(game, object, passed, frame.at(0x18u));
    } else {
        func_08B0C99C(game, object, passed, 0u, 0u);
    }
    if (word(game, object + 4u) != 0u) {
        return 0u;
    }
    put(game, frame.at(0x10u), frame.at(0x24u));
    put(game, frame.at(0x14u), 0x10u);
    if (signed_of(func_08B0C650(game, object, frame.at(0x10u))) < 0x10 ||
        __builtin_bswap32(word(game, frame.at(0x24u))) != 0x33627067u) {
        func_08B0C778(game, object);
        return 0u;
    }
    put(game, frame.at(8u), frame.at(0x34u));
    put(game, frame.at(0xCu), 0x10u);
    if (signed_of(func_08B0C650(game, object, frame.at(8u))) < 0x10) {
        func_08B0C778(game, object);
        return 0u;
    }
    const u32 record = func_08B2B4D8(game, 0x10u, __builtin_bswap32(word(game, frame.at(0x3Cu))));
    const u32 word0 = word(game, frame.at(0x24u));
    const u32 word1 = word(game, frame.at(0x28u));
    const u32 word2 = word(game, frame.at(0x2Cu));
    const u32 word3 = word(game, frame.at(0x30u));
    const u32 word4 = word(game, frame.at(0x34u));
    const u32 word5 = word(game, frame.at(0x38u));
    const u32 word6 = word(game, frame.at(0x3Cu));
    const u32 word7 = word(game, frame.at(0x40u));
    put(game, record + 4u, word1);
    put(game, record + 8u, word2);
    put(game, record + 0xCu, word3);
    put(game, record + 0x10u, word4);
    put(game, record + 0x14u, word5);
    put(game, record + 0x18u, word6);
    put(game, record + 0x1Cu, word7);
    put(game, record, word0);
    const u32 payload = __builtin_bswap32(word(game, frame.at(0x3Cu))) - 0x20u;
    put(game, frame.at(0u), record + 0x20u);
    put(game, frame.at(4u), payload);
    func_08B0C650(game, object, frame.at(0u));
    func_08B0B1F8(game, record, record);
    put(game, self + 4u, record);
    put(game, self, 0u);
    return 1u;
}

// (self, target): runs 0x08B0CC04(temp), then 0x08B0BB3C(self, target, temp); if that answers non-zero runs
// 0x08B0C778(temp) and answers 1, else 0. 0x08B0C808(temp) closes temp; returns the 0/1 answer.
GT_FUNCTION(0x08B0C174u, func_08B0C174, Void, (Game &game, u32 self, u32 target)) {
    Frame frame(game, 0x130u);
    func_08B0CC04(game, frame.at(0u));
    const u32 found = func_08B0BB3C(game, self, target, frame.at(0u));
    if (found != 0u) {
        func_08B0C778(game, frame.at(0u));
    }
    func_08B0C808(game, frame.at(0u));
}

// (phase, priority): answers 0xFFFF; for phase 1 (or 0) with priority 0xFFFF tail-calls 0x08B34DA8 (or 0x08B34DA0)
// with 0x08D47454.
GT_FUNCTION(0x08B0C380u, func_08B0C380, Void, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) func_08B34DA8(game, 0x08D47454u);
        return;
    }
    if (phase == 0u && priority == 0xFFFFu) func_08B34DA0(game);
}

// (self, source): copies the three words of source (when non-null) to self+0x80..0x88 and points self+0x8C at them, else
// clears self+0x8C.
GT_FUNCTION(0x08B0DE84u, func_08B0DE84, Void, (Game &game, u32 self, u32 source)) {
    u32 pointer = 0u;
    if (source != 0u) {
        const u32 third = word(game, source + 8u);
        const u32 first = word(game, source);
        const u32 second = word(game, source + 4u);
        put(game, self + 0x88u, third);
        put(game, self + 0x80u, first);
        put(game, self + 0x84u, second);
        pointer = self + 0x80u;
    }
    put(game, self + 0x8Cu, pointer);
}

// (self): when the delegate at self+0x74 (function at +0x74, object at +0x78) is set, tail-calls it with the object and
// self as a1.
GT_FUNCTION(0x08B0DF18u, func_08B0DF18, Void, (Game &game, u32 self)) {
    const u32 callback = word(game, self + 0x74u);
    if (callback != 0u) call_address(game, callback, {word(game, self + 0x78u), self});
}

// (self): constructor of the 0xF4-byte object: vtable 0x08CD7C38 at +0, base initialiser 0x08B28D34 on +4, two
// 0x08C4C7E0 sub-objects at +0x3C and +0x5C (each given self as a1), the field defaults, 0x08B0CE58 on +0xA8, more
// defaults up to +0xF4.
GT_FUNCTION(0x08B0E0CCu, func_08B0E0CC, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, self, 0x08CD7C38u);
    func_08B28D34(game, self + 4u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    func_08C4C7E0(game, self + 0x3Cu, self);
    put(game, self + 0x48u, 0u);
    put(game, self + 0x4Cu, 0u);
    put(game, self + 0x50u, 0u);
    put(game, self + 0x54u, 0u);
    put(game, self + 0x58u, 0u);
    func_08C4C7E0(game, self + 0x5Cu, self);
    put(game, self + 0x7Cu, 4u);
    put(game, self + 0x94u, 5u);
    put8(game, self + 0x68u, 0u);
    put(game, self + 0x6Cu, 0u);
    put(game, self + 0x70u, 0u);
    put(game, self + 0x74u, 0u);
    put(game, self + 0x78u, 0u);
    put(game, self + 0x8Cu, 0u);
    put(game, self + 0x90u, 0u);
    put(game, self + 0x98u, 0u);
    put(game, self + 0x9Cu, 0u);
    put(game, self + 0xA0u, 0u);
    put(game, self + 0xA4u, 0u);
    result = func_08B0CE58(game, self + 0xA8u);
    put(game, self + 0xF4u, 0u);
    put8(game, self + 0xE8u, 0u);
    put8(game, self + 0xE9u, 0u);
    put(game, self + 0xECu, 0u);
    put(game, self + 0xF0u, 0u);
    return result;
}

// (self): like 08B0DF18 for the delegate at self+0x6C (function at +0x6C, object at +0x70).
GT_FUNCTION(0x08B0E498u, func_08B0E498, Void, (Game &game, u32 self)) {
    const u32 callback = word(game, self + 0x6Cu);
    if (callback != 0u) call_address(game, callback, {word(game, self + 0x70u), self});
}

// (self, other): 0x08B34888(self+4); when other's +0x58 is self, bumps self+0x108, runs 0x08B1FBAC on the list at
// self+0xF8 with other+0x5C, copies other's +0xEC into self when non-zero, runs 0x08B1FC48, and if the list is empty
// calls self's virtual +0x24 with the byte at +0x68 (cleared first, kept in a register). Then 0x08B34B24(self+4); when
// the byte was set tail-calls 0x08B0DEB0(self).
GT_FUNCTION(0x08B0E5B8u, func_08B0E5B8, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x20u);
    const u32 sub = self + 4u;
    const u32 list = self + 0xF8u;
    const u32 flag_address = other + 0x5Cu;
    func_08B34888(game, sub);
    u32 value = 0u;
    if (self == word(game, other + 0x58u)) {
        put(game, self + 0x108u, word(game, self + 0x108u) + 1u);
        if (func_08B1FBAC(game, list, flag_address) != 0u) {
            const u32 extra = word(game, other + 0xECu);
            if (extra != 0u) put(game, self + 0xECu, extra);
            func_08B1FC48(game, list, flag_address);
            if (word(game, list + 4u) == 0u) {
                value = u8_at(game, self + 0x68u);
                put8(game, self + 0x68u, 0u);
                call_virtual(game, self, 0x24u, {self});
            }
        }
    }
    func_08B34B24(game, sub);
    if (value != 0u) { frame.close(); func_08B0DEB0(game, self); }
}

// (self): sets self's vtable to 0x08CD7C68 and self+0xF8's to 0x08CD7C98, runs 0x08B1FD74(self+0xF8) and
// 0x08B0DDDC(self), then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08B0E964u, func_08B0E964, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD7C68u);
        put(game, self + 0xF8u, 0x08CD7C98u);
        func_08B1FD74(game, self + 0xF8u);
        func_08B0DDDC(game, self);
    }
    func_08B64654(game, self);
}

// (x, y, z): builds a 0x100-byte scratch object at the frame with 0x08B0E0CC, resolves an object with 0x08B0EA48(scratch, x);
// when non-null, 0x08B0DD50(object, y, z) gives the result, then its virtual +0xC(object, 1), virtual +0x10(object) and
// 0x08B0EA58(object) run. 0x08B0DDF0(scratch) closes the scratch; returns the result (0 when object is null).
GT_FUNCTION(0x08B0EB48u, func_08B0EB48, Word, (Game &game, u32 x, u32 y, u32 z)) {
    Frame frame(game, 0x110u);
    func_08B0E0CC(game, frame.at(0u));
    const u32 object = func_08B0EA48(game, frame.at(0u), x);
    u32 result = 0u;
    if (object != 0u) {
        result = func_08B0DD50(game, object, y, z);
        call_virtual(game, object, 0xCu, {object, 1u});
        call_virtual(game, object, 0x10u, {object});
        func_08B0EA58(game, object);
    }
    func_08B0DDF0(game, frame.at(0u));
    return result;
}

// (x, flag): builds a 0x100-byte scratch object at the frame with 0x08B0E0CC, resolves an object with 0x08B0EA48(scratch, x);
// when non-null, stores 8 (flag low byte 0) or 9 at object+0x7C, runs 0x08B0DE3C(object), then reads object+0xA8 as the
// result around 0x08B0EA58(object). 0x08B0DDF0(scratch) closes the scratch; returns the result (0x15 when no object).
GT_FUNCTION(0x08B0F06Cu, func_08B0F06C, Word, (Game &game, u32 x, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x110u);
    func_08B0E0CC(game, frame.at(0u));
    const u32 object = func_08B0EA48(game, frame.at(0u), x);
    const u32 kind = flag == 0u ? 8u : 9u;
    u32 result = 0x15u;
    if (object != 0u) {
        put(game, object + 0x7Cu, kind);
        func_08B0DE3C(game, object);
        result = word(game, object + 0xA8u);
        func_08B0EA58(game, object);
    }
    func_08B0DDF0(game, frame.at(0u));
    return result;
}

} // namespace gt::game
