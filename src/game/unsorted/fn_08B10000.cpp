// Functions from 08B10000 on, in address order.
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08B100A4: 0x08B10048(a0, a1, out, a2 & 0xFF) with two zeroed words on the stack; v0 is the callee's.
GT_FUNCTION(0x08B100A4u, func_08B100A4, Word, (Game &game, u32 a0, u32 a1, u32 a2_given)) {
    Frame frame(game, 0x20u);
    const u32 out = frame.at(0u);
    const u32 a2 = a2_given & 0xFFu;
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    return func_08B10048(game, a0, a1, out, a2);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08B100D0 (a0 = destination, a1 / a2 handed on, a3 = a byte flag): zero a four-word header at sp, let
// 0x08B0F4E0(sp + 0x10, a1, a2, sp, flag) build a 0x3C-byte object at sp+0x10, and copy it to a0 (the asm copies
// 0x30 bytes four words at a time and then the three words at +0x30 / +0x34 / +0x38 in the order +0x38, +0x00,
// +0x04). v0 = a0. No branches.
GT_FUNCTION(0x08B100D0u, func_08B100D0, Void, (Game &game, u32 destination, u32 a1, u32 a2, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x60u);
    const u32 built = frame.at(0x10u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    func_08B0F4E0(game, built, a1, a2, frame.at(0u), flag);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) {
        put(game, destination + offset, word(game, built + offset));
    }
}

// 0x08B10204(target, attribute, byte): like 0x08B10170 but func_08B100D0 gets (frame + 0x10, attribute,
// &{0, 0}, byte & 0xFF) and copies 0x3C bytes of the record to target; v0 = target.
GT_FUNCTION(0x08B10204u, func_08B10204, Void, (Game &game, u32 target, u32 attribute, u32 a2)) {
    const u32 value = a2 & 0xFFu;
    Frame frame(game, 0x60u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    func_08B100D0(game, frame.at(0x10u), attribute, frame.at(0u), value);
    for (u32 offset = 0u; offset != 0x3Cu; offset += 4u) put(game, target + offset, word(game, frame.at(0x10u + offset)));
}

// Registers the callback 0x08B106F0 and keeps the id.
GT_FUNCTION(0x08B10300u, func_08B10300, Void, (Game &game)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0x0u), 0x08B106F0u);
    put8(game, 0x08D47495u, 1u);
    put(game, frame.at(0x4u), 0u);
    const u32 id = func_08B1B96C(game, frame.at(0x0u), 0u, 0u);
    put(game, 0x08D4749Cu, id);
}

// ---- 0x08B10348 ----
// Release the global pointer at 0x08D4749C (both accesses are `lui $s0, 0x7` relative in the original), clear it, and
// return the word at 0x08D47498.
GT_FUNCTION(0x08B10348u, func_08B10348, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08B1B99C(game, word(game, 0x08D4749Cu));
    put(game, 0x08D4749Cu, 0u);
    return word(game, 0x08D47498u);
}

// func_0895DC6C with other constants:
GT_FUNCTION(0x08B10380u, func_08B10380, DoubleWord, (Game &game)) {
    return pair(u8_at(game, 0x08D47495u), ((0x08D47495u + 0x8000u) & 0xFFFF0000u));
}

GT_FUNCTION(0x08B1038Cu, func_08B1038C, Void, (Game &)) {
}

GT_FUNCTION(0x08B10394u, func_08B10394, Void, (Game &)) {
}

// func_08B10424(): func_08B2E134(func_08B2E314(4, 0)) (tail call).
GT_FUNCTION(0x08B10424u, func_08B10424, Void, (Game &game)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        value = func_08B2E314(game, 4u, 0u);
    }
    func_08B2E134(game, value);
}

// Sets the state at +0xA8 of the second argument to 2.
GT_FUNCTION(0x08B104B0u, func_08B104B0, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0xA8u, 0x2u);
    return 0x2u;
}

GT_FUNCTION(0x08B104BCu, func_08B104BC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B104E0u, func_08B104E0, Word, (Game &)) {
    return 0u;
}

// func_08B1093C with other constants:
GT_FUNCTION(0x08B104E8u, func_08B104E8, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0x4u, 2u);
    return 0u;
}

GT_FUNCTION(0x08B10548u, func_08B10548, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08B10554u, func_08B10554, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08B10560u, func_08B10560, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B10568u, func_08B10568, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B10570u, func_08B10570, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08B10578u, func_08B10578, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x08B10588u, func_08B10588, Void, (Game &)) {
}

GT_FUNCTION(0x08B10590u, func_08B10590, Void, (Game &)) {
}

// Writes 2 at a1+4 and returns -1.
GT_FUNCTION(0x08B10608u, func_08B10608, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0x4u, 2u);
    return 0xFFFFFFFFu;
}

// func_08B10608 with other constants:
GT_FUNCTION(0x08B10618u, func_08B10618, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0x4u, 2u);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08B10628u, func_08B10628, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0x4u, 2u);
    return 0xFFFFFFFFu;
}

// Writes 2 at a1+4 and returns -1 (both words).
GT_FUNCTION(0x08B10638u, func_08B10638, DoubleWord, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0x4u, 2u);
    return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
}

GT_FUNCTION(0x08B1064Cu, func_08B1064C, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0x4u, 2u);
    return 0xFFFFFFFFu;
}

// func_08B1065C(_, x): clears x's +0xC; when bit 0 of +0xB0 of x's +0x8 object and x's byte +0x14 are
// set, x's +0xC = func_08B1753C() and its byte +0x15 = 0.
GT_FUNCTION(0x08B1065Cu, func_08B1065C, Void, (Game &game, u32, u32 x)) {
    const u32 object = word(game, x + 0x8u);
    put(game, x + 0xCu, 0u);
    u32 tested = word(game, object + 0xB0u) & 1u;
    if (tested != 0u) tested = u8_at(game, x + 0x14u);
    if (tested == 0u) {
        return;
    }
    {
        Frame frame(game, 0x10u);
        tested = func_08B1753C(game);
    }
    put(game, x + 0xCu, tested);
    put8(game, x + 0x15u, 0u);
}

// --- the 180-byte group ------------------------------------------------------------------------------------
// 0x08B10754: the weighted mean of a list. func_08B34888(0x08D47468) takes the lock, every node of the list at
// 0x08D47460 weighs 1.0 (added in the virtual call's delay slot, so a node counts before its own call) and adds
// its virtual +0x38 float result to the sum, func_08B34B24(0x08D47468) releases the lock, and $f0 = sum / weight
// — 1.0 when the list was empty (the division sits in a branch-likely delay slot and is skipped then).
GT_FUNCTION(0x08B10754u, func_08B10754, Float, (Game &game)) {
    Frame frame(game, 0x20u);
    func_08B34888(game, 0x08D47468u);
    float weight = 0.0f;
    float sum = 0.0f;
    for (u32 node = word(game, 0x08D47460u); node != 0u; node = word(game, node + 8u)) {
        const u32 object = word(game, node);
        weight = weight + 1.0f;
        const float measured = call_pointer(game, word(game, word(game, object) + 0x38u), {object}).f0;
        sum = sum + measured;
    }
    func_08B34B24(game, 0x08D47468u);
    return weight == 0.0f ? 1.0f : sum / weight;
}

// Virtual call (slot +0x44) with the word the pointer at +0x50 refers to.
GT_FUNCTION(0x08B10808u, func_08B10808, Word, (Game &game, u32 self)) {
    const u32 holder = word(game, self + 0x50u);
    const u32 table = word(game, self);
    const u32 method = word(game, table + 0x44u);
    return call_address(game, method, {self, word(game, holder), table}).v0;
}

GT_FUNCTION(0x08B1081Cu, func_08B1081C, Void, (Game &game, u32 self)) {
    // Pumps the two queues at +0x4C and +0x58 until the stop flag at +0x9C is set.
    Frame frame(game, 0x10u);
    const u32 second = self + 0x58u;
    const u32 first = self + 0x4Cu;
    u32 stop = 0u;
    for (;;) {
        stop = u8_at(game, self + 0x9Cu);
        if (stop != 0u) break;
        func_08B28C44(game, self + 0x64u);
        while (word(game, first + 4u) != 0u) {
            stop = u8_at(game, self + 0x9Cu);
            if (stop != 0u) break;
            call_pointer(game, word(game, word(game, self) + 0x40u), {self});
        }
        if (stop != 0u) break;
        while (word(game, second + 4u) != 0u) {
            stop = u8_at(game, self + 0x9Cu);
            if (stop != 0u) break;
            call_pointer(game, word(game, word(game, self) + 0x68u), {self});
        }
        if (stop != 0u) break;
    }
}

// func_08B104B0 with other constants:
GT_FUNCTION(0x08B108E8u, func_08B108E8, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0xA8u, 0x2u);
    return 0x2u;
}

GT_FUNCTION(0x08B108F4u, func_08B108F4, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0xA8u, 0x2u);
    return 0x2u;
}

GT_FUNCTION(0x08B10900u, func_08B10900, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0xA8u, 0x2u);
    return 0x2u;
}

GT_FUNCTION(0x08B1090Cu, func_08B1090C, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0xA8u, 0x2u);
    return 0x2u;
}

GT_FUNCTION(0x08B10918u, func_08B10918, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0xA8u, 0x2u);
    return 0x2u;
}

GT_FUNCTION(0x08B10924u, func_08B10924, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0xA8u, 0x2u);
    return 0x2u;
}

GT_FUNCTION(0x08B10930u, func_08B10930, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0xA8u, 0x2u);
    return 0x2u;
}

GT_FUNCTION(0x08B1093Cu, func_08B1093C, Word, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0xA8u, 2u);
    return 0u;
}

// Virtual dispatch: to the object at a1+0xC when the flag is set and it exists, else to a0.
GT_FUNCTION(0x08B109F0u, func_08B109F0, Word, (Game &game, u32 self, u32 other, u32 extra, u32 a3)) {
    const u32 flag = a3 & 0xFFu;
    const u32 child = flag != 0u ? word(game, other + 0xCu) : 0u;
    if (child != 0u) {
        const u32 table = word(game, child);
        const u32 target = word(game, table + 0x10u);
        low_word_before(game, target);
        return call_pointer(game, target, {child, other, extra, flag}).v0;
    }
    const u32 table = word(game, self);
    const u32 target = word(game, table + 0x80u);
    low_word_before(game, target);
    return call_pointer(game, target, {self, other, extra, flag}).v0;
}

// 0x08B10A40: when self->[0xA8] is set, 0x08B106AC(self) runs first; then self's vtable slot at +0x20 is tail-called with a0 = self.
GT_FUNCTION(0x08B10A40u, func_08B10A40, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        if (word(game, self + 0xA8u) != 0u) func_08B106AC(game, self);
    }
    const u32 object = word(game, self);
    call_address(game, word(game, object + 0x20u), {self});
}

// func_08B10BB4(this, request *r): under this's lock (+0x14) and r's (+0x4), r's state +0xA4 is cleared and
// func_08B1FBEC(+0x40, r + 0x3C).
GT_FUNCTION(0x08B10BB4u, func_08B10BB4, Void, (Game &game, u32 self, u32 request)) {
    {
        Frame frame(game, 0x20u);
        (void)func_08B34888(game, self + 20u);
        (void)func_08B34888(game, request + 4u);
        put(game, request + 164u, 0u);
        (void)func_08B1FBEC(game, self + 64u, request + 60u);
        (void)func_08B34B24(game, request + 4u);
    }
    func_08B34B24(game, self + 20u);
}

// 0x08B10C24 (a0 = object, a1): 0x08B34888(object + 0x14); 0x08B10A7C(object, a1); tail call 0x08B34B24(object + 0x14).
GT_FUNCTION(0x08B10C24u, func_08B10C24, Word, (Game &game, u32 self, u32 value)) {
    const u32 member = self + 0x14u;
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, member);
        func_08B10A7C(game, self, value);
    }
    return static_cast<u32>(func_08B34B24(game, member));
}

// 0x08B10C74 (a0 = object, a1 = another object): under 0x08B34888 / 0x08B34B24 on the lock at +0x14, the words at
// +0x40 of a0 and +0x3C of a1 go through 0x08B1FCD4.
GT_FUNCTION(0x08B10C74u, func_08B10C74, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x10u);
    func_08B34888(game, self + 0x14u);
    func_08B1FCD4(game, self + 0x40u, other + 0x3Cu);
    frame.close();
    func_08B34B24(game, self + 0x14u);
}

// 0x08B10DC4(self, other): runs the lock at self + 0x14, refills the two lists at self + 0x40 and self + 0x4C from
// other's list at +0x3C, flags other->+0xA4 = 1, unlocks other + 4, releases self + 0x64, then a tail jump to the
// unlock of self + 0x14.
GT_FUNCTION(0x08B10DC4u, func_08B10DC4, Void, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x20u);
        const u32 list = other + 0x3Cu;
        func_08B34888(game, self + 0x14u);
        func_08B1FCD4(game, self + 0x40u, list);
        func_08B34888(game, other + 4u);
        put(game, other + 0xA4u, 1u);
        func_08B1FBEC(game, self + 0x4Cu, list);
        func_08B34B24(game, other + 4u);
        func_08B28C74(game, self + 0x64u);
    }
    func_08B34B24(game, self + 0x14u);
}

GT_FUNCTION(0x08B10EF0u, func_08B10EF0, Void, (Game &game)) {
    constexpr u32 kOneShotFlag = 0x08D47494u;
    constexpr u32 kFirstList = 0x08D77350u;
    constexpr u32 kSecondList = 0x08D47460u;
    const u32 flag = u8_at(game, kOneShotFlag);
    if (flag != 0u) {
        func_08B2E064(game);
        return;
    }
    Frame frame(game, 0x10u);
    put8(game, kOneShotFlag, 1u);
    func_08B17924(game);
    for (u32 node = word(game, kFirstList); node != 0u; node = word(game, node)) {
        func_08B10E58(game, word(game, node + 4u));
    }
    for (u32 node = word(game, kSecondList); node != 0u;) {
        func_08B10598(game, word(game, node));
        const u32 next = word(game, node + 8u);
        node = next;
    }
}

// 0x08B10FE8: when the flag at 0x08D47494 is clear, a tail jump to func_08B2E064 answers. Otherwise it walks the list at
// 0x08D47460 (next at +8, word at +0) running func_08B105D0, then the list at 0x08D77350 (next at +0, word at +4)
// running func_08B10F7C, then func_08B174D4, and clears the flag.
GT_FUNCTION(0x08B10FE8u, func_08B10FE8, Void, (Game &game)) {
    if (u8_at(game, 0x08D47494u) == 0u) {
        func_08B2E064(game);
        return;
    }
    Frame frame(game, 0x10u);
    for (u32 node = word(game, 0x08D47460u); node != 0u; node = word(game, node + 8u)) func_08B105D0(game, word(game, node));
    for (u32 node = word(game, 0x08D77350u); node != 0u; node = word(game, node)) func_08B10F7C(game, word(game, node + 4u));
    func_08B174D4(game);
    put8(game, 0x08D47494u, 0u);
}

// Walks the list at 0x08D47460 under the lock 0x08D47468 (0x08B34888 takes it, 0x08B34B24 releases it). Each entry's
// object gets its vtable slot 0x1C called with (obj, self); the first one that returns non-zero also has its slot 0x2C
// called with (obj, self, a1), and that result is returned. Returns 0 when no entry takes the call.
GT_FUNCTION(0x08B112FCu, func_08B112FC, Word, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x20u);
    func_08B34888(game, 0x08D47468u);
    u32 result = 0u;
    u32 entry = word(game, 0x08D47460u);
    while (entry != 0u) {
        const u32 obj = word(game, entry);
        if (call_pointer(game, word(game, word(game, obj) + 0x1Cu), {obj, self}).v0 != 0u) {
            result = call_pointer(game, word(game, word(game, obj) + 0x2Cu), {obj, self, arg}).v0;
            break;
        }
        entry = word(game, entry + 8u);
    }
    func_08B34B24(game, 0x08D47468u);
    return result;
}

// 0x08B114A4: func_08B11434(a0) runs with s0 = a1, then func_08B10A40(a1) takes over.
GT_FUNCTION(0x08B114A4u, func_08B114A4, Void, (Game &game, u32 self, u32 second)) {
    {
        Frame frame(game, 0x10u);
        func_08B11434(game, self, second);
    }
    func_08B10A40(game, second);
}

// Dispatches a request: once claimed, queues it or handles it by its type (+0x7C), runs the follow-up under the request's lock
// (+4) and, when the request is completed, ends in its method +0x24. Returns v0 of the last call made.
GT_FUNCTION(0x08B114CCu, func_08B114CC, Word, (Game &game, u32 dispatcher, u32 request)) {
    Frame frame(game, 0x20u);
    const u32 claimed = func_08B0DD88(game, request);
    if (claimed == 0u) return claimed;

    const u32 type = word(game, request + 0x7Cu);
    bool queued = false;
    bool completed = true;
    if (type == 0u || type == 1u) {
        if (call_virtual(game, dispatcher, 0x48u, {dispatcher, request}).v0 != 0u) {
            func_08B10B38(game, dispatcher, request);
            call_virtual(game, request, 0x1Cu, {request});
            queued = true;
            completed = false;
        } else {
            func_08B114A4(game, dispatcher, request);
        }
    } else {
        u32 slot = 0u;
        switch (type) {
        case 2u:
        case 3u: slot = 0x4Cu; break;
        case 4u: slot = 0x50u; break;
        case 5u: slot = 0x64u; break;
        case 6u: slot = 0x54u; break;
        case 7u: slot = 0x58u; break;
        case 8u:
        case 9u: slot = 0x5Cu; break;
        case 10u:
        case 11u: slot = 0x60u; break;
        case 13u: slot = 0x70u; break;
        default: break;
        }
        if (slot == 0u) {
            put(game, request + 0xA8u, 2u);
        } else {
            // Here v0 holds the table and v1 the method, the other way round from call_virtual.
            const u32 table = word(game, dispatcher);
            const u32 method = word(game, table + slot);
            low_word_before(game, table);
            high_word_before(game, method);
            call_address(game, method, {dispatcher, request});
        }
        func_08B114A4(game, dispatcher, request);
    }

    func_08B0E31C(game, request);
    const u32 mutex = request + 4u;
    func_08B34888(game, mutex);
    const bool cancelled = u8_at(game, request + 0xE9u) != 0u;
    const bool follow_up = cancelled || word(game, request + 0xA8u) != 0u;
    if (follow_up && word(game, request + 0xA4u) != 3u) {
        if (queued) {
            func_08B10CC4(game, dispatcher, request);
        } else {
            func_08B11434(game, dispatcher, request);
        }
        if (word(game, request + 0xA8u) == 0u) put(game, request + 0xA8u, 1u);
        if (!completed) func_08B10A40(game, request);
        completed = true;
    }
    const u64 unlocked = func_08B34B24(game, mutex);
    if (!completed) return static_cast<u32>(unlocked);

    frame.close();
    const u32 table = word(game, request);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x24u), {request}).v0;
}

// Hands a request over under both locks.
GT_FUNCTION(0x08B117B4u, func_08B117B4, Void, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x20u);
        func_08B34888(game, self + 0x14u);
        func_08B34888(game, other + 0x4u);
        put(game, other + 0xA4u, 1u);
        func_08B1FBEC(game, self + 0x4Cu, other + 0x3Cu);
        func_08B34B24(game, other + 0x4u);
        func_08B28C74(game, self + 0x64u);
    }
    func_08B34B24(game, self + 0x14u);
}

// func_08B11830(this): constructor — vtable 0x08CD7CA8, the list +0x4 (func_08C4C88C with this), the locks
// +0x14 / +0x64 (func_08B28D34), three lists +0x40 / +0x4C / +0x58 (func_08C4C82C), the rest cleared.
GT_FUNCTION(0x08B11830u, func_08B11830, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD7CA8u);
    Frame frame(game, 0x10u);
    (void)func_08C4C88C(game, self + 4u, self);
    put(game, self + 16u, 0u);
    (void)func_08B28D34(game, self + 20u);
    for (const u32 at : {64u, 76u, 88u}) (void)func_08C4C82C(game, self + at);
    func_08B28D34(game, self + 100u);
    put8(game, self + 156u, 0u);
    for (const u32 at : {144u, 148u, 152u}) put(game, self + at, 0u);
}

GT_FUNCTION(0x08B11A70u, func_08B11A70, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = func_08B0CE24(game, self);
    put(game, self + 0x3Cu, 0u);
    return result;
}

// 0x08B11AC0 (self = a0, name = a1, arg2 = a2, arg3 = a3): 0x08B11830(self, name, arg2, arg3), then 0x08B0D800(self +
// 0xA0) and the two vtables 0x08CD7D60 / 0x08CD7E40; arg2 goes to +0x1AC, arg3 to +0x10, -1 to +0x1B4 / +0x238 / +0x25C /
// +0x260, the 0x1B0..0x27C block is cleared with 0x08B28DCC / 0x08B2BD24 on self+0x1B8, +0x1E0, +0x280, +0x2D0 and +0x4D4
// are cleared, 0x08B2EDD4(self+0x4D8, 0x08CB4B44), name is copied to +0xAC (0x80 bytes) by 0x08B7C830, +0x12C is zeroed
// (0x80 bytes) and the tail zeroes +0x2D4 (0x200 bytes).
GT_FUNCTION(0x08B11AC0u, func_08B11AC0, Word, (Game &game, u32 self, u32 name, u32 arg2, u32 arg3)) {
    Frame frame(game, 0x20u);
    func_08B11830(game, self);
    func_08B0D800(game, self + 0xA0u);
    put(game, self, 0x08CD7D60u);
    put(game, self + 0xA0u, 0x08CD7E40u);
    put(game, self + 0x1ACu, arg2);
    put(game, self + 0x1B4u, 0xFFFFFFFFu);
    put(game, self + 0x1B0u, 0u);
    func_08B28DCC(game, self + 0x1B8u);
    func_08B28DCC(game, self + 0x1E0u);
    put(game, self + 0x260u, 0xFFFFFFFFu);
    put(game, self + 0x238u, 0xFFFFFFFFu);
    put(game, self + 0x25Cu, 0xFFFFFFFFu);
    put(game, self + 0x230u, 0u);
    put(game, self + 0x234u, 0u);
    put(game, self + 0x23Cu, 0u);
    put(game, self + 0x240u, 0u);
    put(game, self + 0x244u, 0u);
    put(game, self + 0x248u, 0u);
    put(game, self + 0x24Cu, 0u);
    put(game, self + 0x250u, 0u);
    put(game, self + 0x254u, 0u);
    put8(game, self + 0x258u, 0u);
    put(game, self + 0x264u, 0u);
    put(game, self + 0x268u, 0u);
    put(game, self + 0x26Cu, 0u);
    put(game, self + 0x270u, 0u);
    put(game, self + 0x274u, 0u);
    put(game, self + 0x278u, 0u);
    put8(game, self + 0x27Cu, 0u);  // the delay slot of the jal
    func_08B2BD24(game, self + 0x280u);
    put(game, self + 0x2D0u, 0u);
    put(game, self + 0x4D4u, 0u);  // the delay slot of the jal
    func_08B2EDD4(game, self + 0x4D8u, 0x08CB4B44u);
    put(game, self + 0x10u, arg3);
    func_08B7C830(game, self + 0xACu, name, 0x80u);
    gt_libc_memset(game, self + 0x12Cu, 0u, 0x80u);
    frame.close();
    return gt_libc_memset(game, self + 0x2D4u, 0u, 0x200u);
}

// func_08B11BF0 (a0 = self, a1, a2, a3 passed on): initialises the object at self. It runs func_08B11830 with the arguments as they came in and
// then func_08B0D800(self + 0xA0), sets the two vtable words, the fields at 0x1AC, 0x1B0, 0x1B4, 0x230-0x27C, 0x2D0, 0x4D4, 0x10, then calls
// func_08B28DCC for +0x1B8 and +0x1E0, func_08B2BD24 for +0x280, func_08B2EDD4 for +0x4D8, func_08B7C830 for +0xAC (a2 = 0x80), func_08B36018
// for +0x12C (a2 = 0x80) and tail-calls func_08B36018(self + 0x2D4, 0, 0x200).
GT_FUNCTION(0x08B11BF0u, func_08B11BF0, Void, (Game &game, u32 self, u32 arg1, u32 arg2, u32 arg3)) {
    Frame frame(game, 0x20u);
    const u32 minus_one = 0xFFFFFFFFu;
    {
        func_08B11830(game, self);
    }
    func_08B0D800(game, self + 0xA0u);
    put(game, self, 0x08CD7D60u);
    put(game, self + 0xA0u, 0x08CD7E40u);
    put(game, self + 0x1ACu, arg2);
    put(game, self + 0x1B4u, minus_one);
    put(game, self + 0x1B0u, 0u);
    func_08B28DCC(game, self + 0x1B8u);
    func_08B28DCC(game, self + 0x1E0u);
    put(game, self + 0x260u, minus_one);
    put(game, self + 0x238u, minus_one);
    put(game, self + 0x25Cu, minus_one);
    for (const u32 offset : {0x230u, 0x234u, 0x23Cu, 0x240u, 0x244u, 0x248u, 0x24Cu, 0x250u, 0x254u}) put(game, self + offset, 0u);
    put8(game, self + 0x258u, 0u);
    for (const u32 offset : {0x264u, 0x268u, 0x26Cu, 0x270u, 0x274u, 0x278u}) put(game, self + offset, 0u);
    put8(game, self + 0x27Cu, 0u);
    func_08B2BD24(game, self + 0x280u);
    put(game, self + 0x2D0u, 0u);
    put(game, self + 0x4D4u, 0u);
    func_08B2EDD4(game, self + 0x4D8u, 0x08CB4B44u);
    put(game, self + 0x10u, arg3);
    func_08B7C830(game, self + 0xACu, arg1, 0x80u);
    gt_libc_memset(game, self + 0x12Cu, 0u, 0x80u);
    frame.close();
    gt_libc_memset(game, self + 0x2D4u, 0u, 0x200u);
}

// 0x08B11E3C: fills the block at self->[0x268] with zeros (size self->[0x264]), then tail-calls the same fill for self->[0x26C].
GT_FUNCTION(0x08B11E3Cu, func_08B11E3C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        gt_libc_memset(game, word(game, self + 0x268u), 0u, word(game, self + 0x264u));
    }
    return gt_libc_memset(game, word(game, self + 0x26Cu), 0u, word(game, self + 0x264u));
}

GT_FUNCTION(0x08B11E78u, func_08B11E78, DoubleWord, (Game &game, u32 a0)) {
    return pair(word(game, a0 + 0x210u), word(game, a0 + 0x214u));
}

GT_FUNCTION(0x08B11E84u, func_08B11E84, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x1ACu);
    Frame frame(game, 0x10u);
    return func_08B23FA0(game, object, a1);
}

// func_08B11F8C(_, a, b) -> the handle func_08B33C0C(a, 1, 0) when func_08B33B30(it, ., b, 0, 0) says its second word isn't negative (else -1 after
// func_08B33A24(it)); -1 for a negative handle.
GT_FUNCTION(0x08B11F8Cu, func_08B11F8C, Word, (Game &game, u32, u32 a, u32 b)) {
    Frame frame(game, 0x10u);
    const u32 handle = func_08B33C0C(game, a, 1u, 0u);
    if (static_cast<s32>(handle) < 0) return 0xFFFFFFFFu;
    const u64 result = func_08B33B30(game, handle, 1u, b, 0u, 0u);
    if (static_cast<s32>(static_cast<u32>(result >> 32)) >= 0) {
        return handle;
    }
    (void)func_08B33A24(game, handle);
    return 0xFFFFFFFFu;
}

// The pair (id, state) of a request: (-1, -1) when it has data (marked state 2), else (its owner's id, 0).
GT_FUNCTION(0x08B11FF8u, func_08B11FF8, DoubleWord, (Game &game, u32, u32 request)) {
    u32 id = 0xFFFFFFFFu;
    u32 state = 0xFFFFFFFFu;
    if (word(game, request + 0xCu) != 0u) {
        put(game, request + 0x4u, 2u);
    } else {
        state = 0u;
        id = word(game, word(game, request + 0x10u) + 0x8u);
    }
    return pair(id, state);
}

// 0x08B1202C (a0, a1): func_08B26B74(&buffer[0x1840], a0, a1, 0) fills the buffer, which func_08B24DB4(&buffer) then releases.
GT_FUNCTION(0x08B1202Cu, func_08B1202C, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x1840u);
    func_08B26B74(game, frame.at(0u), a0, a1, 0u);
    func_08B24DB4(game, frame.at(0u));
}

GT_FUNCTION(0x08B1205Cu, func_08B1205C, Word, (Game &, s32 n)) {
    u32 result = 0x1000u;
    if (n < 0x20) result = 0x20u;
    else if (n < 0x40) result = 0x40u;
    else if (n < 0x80) result = 0x80u;
    else if (n < 0x100) result = 0x100u;
    else if (n < 0x200) result = 0x200u;
    else if (n < 0x400) result = 0x400u;
    else if (n < 0x800) result = 0x800u;
    return result;
}

// func_088C7834 with other constants:
GT_FUNCTION(0x08B12108u, func_08B12108, Void, (Game &game, u32 self)) {
    put8(game, self + 636u, 0u);
    put(game, self + 628u, 0u);
    put(game, self + 632u, 0u);
}

GT_FUNCTION(0x08B12118u, func_08B12118, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 0x27Cu, static_cast<u8>(1u));
    return 1u;
}

GT_FUNCTION(0x08B12124u, func_08B12124, Word, (Game &game, u32 self)) {
    return word(game, self + 632u);
}

GT_FUNCTION(0x08B1212Cu, func_08B1212C, DoubleWord, (Game &game, u32 a0)) {
    return pair(word(game, a0 + 0x228u) << 16, 0u);
}

// 0x08B1213C: 0x08B343D0() answers a 64-bit value; a negative high word is replaced by the pair (0, 0).
GT_FUNCTION(0x08B1213Cu, func_08B1213C, DoubleWord, (Game &game)) {
    Frame frame(game, 0x10u);
    const u64 result = func_08B343D0(game);
    if (static_cast<s32>(static_cast<u32>(result >> 32)) < 0) {
        return pair(0u, 0u);
    }
    return result;
}

GT_FUNCTION(0x08B12174u, func_08B12174, DoubleWord, (Game &game, u32 a0)) {
    return pair(word(game, a0 + 0x274u), 0x0u);
}

// func_08B121BC(out, object, source) -> out: func_08B11A98(out, object, source), kind 9, then object's
// virtual +0xA4 (object, out, func_08B17A98(source's +0x50)) inside func_08B17AA8.
GT_FUNCTION(0x08B121BCu, func_08B121BC, Word, (Game &game, u32 out, u32 object, u32 a2)) {
    const u32 inner = word(game, a2 + 0x50u);
    Frame frame(game, 0x10u);
    (void)func_08B11A98(game, out);
    put(game, out, 9u);
    const u32 value = func_08B17A98(game, inner);
    call_pointer(game, word(game, word(game, object) + 0xA4u), {object, out, value});
    (void)func_08B17AA8(game, inner);
    return out;
}

GT_FUNCTION(0x08B122C4u, func_08B122C4, DoubleWord, (Game &game, u32 path)) {
    constexpr u32 kModeMask = 0xF000u;
    constexpr u32 kModeDirectory = 0x1000u;
    constexpr u32 kDot = 0x08CB4B58u;
    constexpr u32 kDotDot = 0x08CB4B5Cu;
    constexpr u32 kModeFile = 0x2000u;
    Frame frame(game, 0x1B0u);
    const u32 sp = frame.at(0u);
    const u32 text = sp;              // {buffer, capacity, length}
    const u32 entry = sp + 0x10u;     // SceIoDirent
    const u32 name = sp + 0x68u;      // entry.d_name
    put(game, sp + 0x170u, path);
    const s32 fd = static_cast<s32>(call_address(game, 0x08C7A850u, {path}).v0);
    if (fd < 0) {
        return pair(static_cast<u32>(fd), static_cast<u32>(fd >> 31));
    }
    u32 total_low = 0u;
    u32 total_high = 0u;
    s32 status = 0;
    while (true) {
        status = static_cast<s32>(call_address(game, 0x08C7A858u, {static_cast<u32>(fd), entry}).v0);
        if (status <= 0) break;
        const u32 mode = word(game, entry) & kModeMask;
        if (mode == kModeDirectory) {
            if (gt_libc_strcmp(game, name, kDot) == 0u) continue;
            if (gt_libc_strcmp(game, name, kDotDot) == 0u) continue;
            const u32 path_length = gt_libc_strlen(game, word(game, sp + 0x170u));
            const u32 name_length = gt_libc_strlen(game, name);
            const u32 capacity = path_length + name_length + 4u;
            const u32 buffer = func_08B2B5E0(game, capacity);
            const u32 parent = word(game, sp + 0x170u);
            put(game, text + 4u, capacity);
            put(game, text, buffer);
            put(game, text + 8u, 0u);
            put8(game, buffer, 0u);
            func_08B23928(game, text, parent);
            func_08B23A70(game, text, name);
            const u64 child = func_08B122C4(game, word(game, text));
            gt_libc_free(game, buffer);
            if (static_cast<s32>(static_cast<u32>(child >> 32)) < 0) {
                status = static_cast<s32>(static_cast<u32>(child));
                break;
            }
            const u32 low = total_low + static_cast<u32>(child);
            total_high += static_cast<u32>(child >> 32) + (low < total_low ? 1u : 0u);
            total_low = low;
        } else if (mode == kModeFile) {
            const u32 rounded = (word(game, entry + 8u) + 0x1FFu) & ~0x1FFu;
            const u32 low = total_low + rounded;
            total_high += low < total_low ? 1u : 0u;
            total_low = low;
        }
    }
    call_address(game, 0x08C7A860u, {static_cast<u32>(fd)});
    if (status < 0) {
        total_low = static_cast<u32>(status);
        total_high = static_cast<u32>(status >> 31);
    }
    return pair(total_low, total_high);
}

// Locks the member at +0x1E0 (0x08B344E0), sets +0x25C to -1, unlocks it (0x08B3457C) and returns 1.
GT_FUNCTION(0x08B125A8u, func_08B125A8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 member = self + 0x1E0u;
    gt_libc_page_heap_heap_lock(game, member);
    put(game, self + 0x25Cu, 0xFFFFFFFFu);
    gt_libc_page_heap_heap_unlock(game, member);
    return 1u;
}

GT_FUNCTION(0x08B125F0u, func_08B125F0, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08B11BF0(game, self, a1, a2, a3);
     // lui $a0, 0xA leaves the high half in a0
    const u32 head = word(game, 0x08D77350u);
    const u32 node = self + 0x4F0u;
    put(game, node + 4u, self);
    put(game, node, head);
    put(game, 0x08D77350u, node);
    return node;
}

// 0x08B126BC (a0 = an object): a 64-bit saturating difference: (object's slot 0xD0 answer + 0x100000) minus the answer of
// 0x08B122C4 on a frame buffer (0 when that answer is negative), 0 when it would be negative. v0 / v1 = low / high.
GT_FUNCTION(0x08B126BCu, func_08B126BC, DoubleWord, (Game &game, u32 self)) {
    Frame frame(game, 0xA0u);
    const GuestResult now = call_virtual(game, self, 0xD0u, {self});
    const u32 low = now.v0 + 0x100000u;
    const u32 carry = low < now.v0 ? 1u : 0u;
    const u32 high = carry + now.v1;
    put(game, frame.at(0), frame.at(0xC));
    put(game, frame.at(4), 0x80u);
    put(game, frame.at(8), 0u);
    put8(game, frame.at(0xC), 0u);
    const u32 buffer = func_08B1262C(game, frame.at(0));
    func_08B23A70(game, buffer, 0x08CB4BD4u);
    const u64 other = func_08B122C4(game, word(game, frame.at(0)));
    u32 other_low = 0u;
    u32 other_high = 0u;
    if (static_cast<s32>(static_cast<u32>(other >> 32)) >= 0) {
        other_low = static_cast<u32>(other);
        other_high = static_cast<u32>(other >> 32);
    }
    const u32 difference_low = low - other_low;
    const u32 difference_high = high - other_high - (low < difference_low ? 1u : 0u);
    u32 result_low = 0u;
    u32 result_high = 0u;
    if (other_high < high || (other_high == high && other_low < low)) {
        result_low = difference_low;
        result_high = difference_high;
    }
    return pair(result_low, result_high);
}

// The word at +0x50 of the second argument.
GT_FUNCTION(0x08B1284Cu, func_08B1284C, Word, (Game &game, u32, u32 a1)) {
    return word(game, a1 + 0x50u);
}

// func_08B12854(this, request *r) -> whether r got a result: func_08B1093C when r is pending (+0x7C);
// else the 64-byte status this's virtual +0xA0 returns — an error goes to +0xA8 (10 for an unexpected
// kind), kinds 1 and 2 copy 60 bytes to +0xA8 and the last word to +0xF4.
GT_FUNCTION(0x08B12854u, func_08B12854, Word, (Game &game, u32 self, u32 request)) {
    Frame frame(game, 0x90u);
    if (word(game, request + 124u) != 0u) {
        return func_08B1093C(game, self, request);
    }
    const u32 returned = frame.at(64u), status = frame.at(0u);
    (void)call_address(game, word(game, word(game, self) + 160u), {returned, self, request});
    for (u32 i = 0u; i < 64u; i += 4u) put(game, status + i, word(game, returned + i));
    if (const u32 error = word(game, status); error != 0u) {
        put(game, request + 168u, error);
        return 0u;
    }
    if (const u32 kind = word(game, status + 4u); kind != 1u && kind != 2u) {
        put(game, request + 168u, 10u);
        return 0u;
    }
    for (u32 i = 0u; i < 60u; i += 4u) put(game, request + 168u + i, word(game, status + i));
    put(game, request + 244u, word(game, status + 60u));
    return 1u;
}

// Resets the object at a0: releases the sub-objects at +0x1B4 (08B33A24), +0x23C, +0x248, +0x24C, +0x270 (08B154C0),
// +0x268, +0x26C (08B35254) and 08B3377C, then clears the state fields (-1 or 0). v0 ends as -1.
GT_FUNCTION(0x08B12C14u, func_08B12C14, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B33A24(game, word(game, self + 0x1B4u));
    func_08B154C0(game, word(game, self + 0x23Cu));
    func_08B154C0(game, word(game, self + 0x248u));
    func_08B154C0(game, word(game, self + 0x24Cu));
    gt_libc_free(game, word(game, self + 0x268u));
    gt_libc_free(game, word(game, self + 0x26Cu));
    func_08B154C0(game, word(game, self + 0x270u));
    func_08B3377C(game);
    put(game, self + 0x260u, 0xFFFFFFFFu);
    put(game, self + 0x4D4u, 0u);
    put(game, self + 0x1B4u, 0xFFFFFFFFu);
    put(game, self + 0x238u, 0xFFFFFFFFu);
    put(game, self + 0x248u, 0u);
    put(game, self + 0x24Cu, 0u);
    put8(game, self + 0x258u, 0u);
    put(game, self + 0x25Cu, 0xFFFFFFFFu);
    put(game, self + 0x264u, 0u);
    put(game, self + 0x268u, 0u);
    put(game, self + 0x26Cu, 0u);
    put(game, self + 0x2D0u, 0u);
    return 0xFFFFFFFFu;
}

// Two-byte lookups through the table at 0x08C92BC0. With a1 == 0 it reads the bytes at a0 and answers a0 plus a 12-bit-stride
// offset from the 11-bit field of the pair (a0 + ((12 * x) + 7) / 8). Otherwise it reads the pair at a0 + (12 * a1) / 8 and
// answers a0 plus its 12-bit field, shifted by 4 when a1 is odd. v1 is the value the asm leaves there on each path.
GT_FUNCTION(0x08B13038u, func_08B13038, Word, (Game &game, u32 base, u32 a1)) {
    const u32 table = 0x08C92BC0u;
    const auto byte_at = [&game](u32 address) -> u32 { return static_cast<u32>(u8_at(game, address)); };
    if (a1 == 0u) {
        const u32 high = byte_at(table + byte_at(base + 1u)) << 8;
        const u32 low = byte_at(table + byte_at(base));
        const u32 value = low | high;
        const u32 x = (value >> 1) & 0x7FFu;
        return base + (((x << 4) - (x << 2) + 7u) >> 3);
    }
    const u32 shift = (a1 & 1u) << 2;
    const u32 pointer = base + ((((a1 << 4) - (a1 << 2)) >> 3));
    const u32 high = byte_at(table + byte_at(pointer + 1u)) << 8;
    const u32 low = byte_at(table + byte_at(pointer));
    return base + (((low | high) >> shift) & 0xFFFu);
}

// 0x08B13358 (a0 = this): 0x08B2EEB8(this + 0x4D8), 0x08B1D7F0(0x08CB4B88, 0) and 0x08C7B220(its result) finishes.
GT_FUNCTION(0x08B13358u, func_08B13358, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 selected;
    {
        func_08B2EEB8(game, a0 + 0x4D8u);
        selected = func_08B1D7F0(game, 0x08CB4B88u, 0u);
    }
    frame.close();
    return call_address(game, 0x08C7B220u, {selected}).v0;
}

GT_FUNCTION(0x08B13388u, func_08B13388, Word, (Game &game, u32 self)) {
    constexpr u32 kMagicOld = 0x71D319F3u;
    constexpr u32 kMagicNew = 0x515111D3u;
    Frame frame(game, 0xF0u);
    const u32 handle = self + 0xACu;
    const u32 request = frame.at(8u);
    func_08B33790(game, handle);
    put8(game, self + 0x12Cu, 0u);
    put(game, request, self + 0x12Cu);
    put(game, request + 4u, 0x80u);
    put(game, request + 8u, 0u);
    const u32 path = func_08B1262C(game, request);
    func_08B23A70(game, path, 0x08CB4BD4u);
    for (;;) {
        if (call_address(game, 0x08C7A848u, {handle, request}).v0 == 0u) {
            put(game, self + 0x1B0u, word(game, frame.at(0x48u)));
            const u32 fd = func_08B33C0C(game, handle, 1u, 0u);
            put(game, self + 0x1B4u, fd);
            if (static_cast<s32>(fd) >= 0) break;
        }
        func_08B2E064(game);
    }

    const u32 header = frame.at(0x9Fu) & ~63u;
    func_08B11F30(game, self, 0u, header, 0x40u);
    const u32 file_magic = word(game, header);
    if (file_magic != kMagicOld && file_magic != kMagicNew) {
        return kMagicNew;
    }
    constexpr u32 kFields[7][2] = {{0x04u, 4u}, {0x08u, 8u}, {0x10u, 4u}, {0x14u, 4u},
                                   {0x18u, 4u}, {0x1Cu, 4u}, {0x20u, 4u}};
    for (const auto &field : kFields) {
        func_08B1222C(game, header + field[0], header + field[0], field[1]);
    }
    for (u32 offset = 0u; offset < 0x20u + 8u; offset += 4u) put(game, self + 0x208u + offset, word(game, header + offset));

    put(game, self + 0x230u, 1u);
    put(game, self + 0x234u, 0x800u);
    put(game, self + 0x238u, 0xFFFFFFFFu);
    const u32 magic = word(game, self + 0x208u);
    const u32 sector = func_08B15490(game, 0x800u, 1u);
    const u32 base = word(game, self + 0x230u) + word(game, self + 0x218u);
    put(game, self + 0x23Cu, sector);
    put(game, self + 0x244u, base << 11);
    put(game, self + 0x240u, base);

    if (magic != kMagicNew) {
        const u32 bytes = (word(game, self + 0x220u) << 1) + 2u;
        const u32 table = func_08B15490(game, bytes, 1u);
        const u32 offset = word(game, self + 0x244u);
        put(game, self + 0x248u, table);
        func_08B11F30(game, self, offset, table, bytes);
        const u32 loaded = word(game, self + 0x248u);
        func_08B1222C(game, loaded, loaded, bytes);
    } else {
        const u32 bytes = word(game, self + 0x224u);
        const u32 table = func_08B15490(game, bytes, 1u);
        const u32 offset = word(game, self + 0x244u);
        put(game, self + 0x248u, table);
        func_08B11F30(game, self, offset, table, bytes);
        const u32 count = word(game, self + 0x220u);
        put(game, self + 0x98u, 0x2800u);
        const u32 swap_bytes = (count << 2) + 4u;
        const u32 loaded = word(game, self + 0x248u);
        func_08B1222C(game, loaded, loaded, swap_bytes);
    }

    const u32 work = func_08B15490(game, 0xC000u, 1u);
    put(game, self + 0x24Cu, work);
    put(game, frame.at(0u), work);
    put(game, frame.at(4u), 0xC000u);
    func_08B2B918(game, self + 0x280u, frame.at(0u));

    const u32 bits = word(game, self + 0x228u);
    const u32 end = word(game, self + 0x240u) + word(game, self + 0x21Cu);
    const u32 flag_bytes = (bits + 7u) >> 3;
    put(game, self + 0x260u, 0xFFFFFFFFu);
    put(game, self + 0x250u, end);
    put(game, self + 0x25Cu, 0xFFFFFFFFu);
    put(game, self + 0x264u, flag_bytes);
    put(game, self + 0x254u, end << 11);
    put(game, self + 0x2D0u, 0u);
    put(game, self + 0x4D4u, 0u);
    put8(game, self + 0x258u, 0u);
    const u32 first_map = func_08B2B5E0(game, flag_bytes);
    put(game, self + 0x268u, first_map);
    const u32 second_map = func_08B2B5E0(game, word(game, self + 0x264u));
    put(game, self + 0x26Cu, second_map);
    put(game, self + 0x270u, func_08B15490(game, 0x800u, 1u));
    return func_08B11E3C(game, self);
}

GT_FUNCTION(0x08B137E0u, func_08B137E0, Word, (Game &game, u32 self, u32 key, u32 a2)) {
    constexpr u32 kCount = 0x4D4u;
    constexpr u32 kEntries = 0x2D4u;
    const u32 priority = a2 & 0xFFu;
    Frame frame(game, 0x60u);
    const u32 heap = self + 0x280u;
    const u32 locked = word(game, self + 0x2D0u);
    if (locked != 0u) (void)func_08B2C248(game, heap, locked);

    const s32 count = static_cast<s32>(word(game, self + kCount));
    bool hit = count < 0;
    u32 found = 0u;
    if (count > 0) {
        for (u32 i = 0u; i != static_cast<u32>(count); ++i) {
            if (u16_at(game, self + kEntries + 4u + 8u * i) == key) {
                hit = true;
                found = i;
                break;
            }
        }
    }

    if (hit) {
        // Move the entry towards the front while the one before it does not rank above it.
        u32 index = found;
        for (u32 steps = 1u; index > 0u; ++steps) {
            const u32 previous = self + kEntries + 8u * (index - 1u);
            const u32 current = self + kEntries + 8u * index;
            const s32 before = static_cast<s32>(func_08B1205C(game, u8_at(game, previous + 6u)));
            put(game, frame.at(0x10u), steps);
            const s32 after = static_cast<s32>(func_08B1205C(game, u8_at(game, current + 6u)));
            const bool stays = before == after ? u8_at(game, previous + 7u) < u8_at(game, current + 7u) : before < after;
            if (stays) break;
            const u32 current0 = word(game, current);
            const u32 current1 = word(game, current + 4u);
            put(game, frame.at(0u), current0);
            put(game, frame.at(4u), current1);
            const u32 previous0 = word(game, previous);
            const u32 previous1 = word(game, previous + 4u);
            put(game, current, previous0);
            put(game, current + 4u, previous1);
            put(game, previous + 4u, current1);
            put(game, previous, current0);
            --index;
        }
        const u32 buffer = word(game, self + kEntries + 8u * index);
        const u32 result = func_08B2C1C0(game, heap, buffer);
        put(game, self + 0x2D0u, buffer);
        return result;
    }

    const u32 range = word(game, self + 0x248u) + (key << 1);
    const u32 last = u16_at(game, range + 2u);
    const u32 first = u16_at(game, range);
    const u32 blocks = last - first;
    put(game, frame.at(0x24u), first);
    put(game, frame.at(0x20u), word(game, self + 0x244u) + (first << 6));
    const u32 bytes = blocks << 6;
    u32 buffer = 0u;
    for (;;) {
        buffer = func_08B2BFDC(game, heap, bytes);
        if (buffer != 0u) break;
        const u32 evicted = word(game, self + kCount) - 1u;
        put(game, self + kCount, evicted);
        func_08B2C124(game, heap, word(game, self + kEntries + (evicted << 3)));
    }
    s32 held = static_cast<s32>(word(game, self + kCount));
    key &= 0xFFFFu;
    put(game, frame.at(0x14u), key);
    put(game, frame.at(0x18u), blocks & 0xFFu);
    put(game, frame.at(0x1Cu), priority);
    if (held == 0x40) {
        const u32 oldest = word(game, self + 0x4CCu);
        put(game, self + kCount, 0x3Fu);
        func_08B2C124(game, heap, oldest);
        held = static_cast<s32>(word(game, self + kCount));
    }
    s32 position = 0;
    if (held > 0) {
        const s32 wanted = static_cast<s32>(func_08B1205C(game, word(game, frame.at(0x18u))));
        u32 entry = self + kEntries;
        do {
            const s32 other = static_cast<s32>(func_08B1205C(game, u8_at(game, entry + 6u)));
            const bool before = wanted == other ? word(game, frame.at(0x1Cu)) < u8_at(game, entry + 7u) : wanted < other;
            if (before) break;
            entry += 8u;
            ++position;
        } while (position != held);
    }
    if (position < held) {
        s32 i = held;
        do {
            const u32 from = self + kEntries + 8u * static_cast<u32>(i - 1);
            const u32 low = word(game, from);
            const u32 high = word(game, from + 4u);
            --i;
            put(game, from + 8u, low);
            put(game, from + 12u, high);
        } while (position < i);
    }
    const u32 entry = self + kEntries + (static_cast<u32>(position) << 3);
    put8(game, entry + 7u, word(game, frame.at(0x1Cu)));
    put8(game, entry + 6u, word(game, frame.at(0x18u)));
    const u32 stored_key = word(game, frame.at(0x14u));
    put(game, entry, buffer);
    put16(game, entry + 4u, stored_key);
    put(game, self + kCount, word(game, self + kCount) + 1u);
    const u32 data = func_08B2C1C0(game, heap, buffer);
    const u32 kind = word(game, self + 0x208u);
    if (kind == 0x71D319F3u) {
        func_08B11F30(game, self, word(game, frame.at(0x20u)), data, bytes);
    } else if (kind == 0x515111D3u) {
        const u32 source = word(game, self + 0x248u) + word(game, frame.at(0x24u));
        func_08B1202C(game, data, source);
    } else {
        gt_libc_memset(game, data, 0u, bytes);
    }
    put(game, self + 0x2D0u, buffer);
    return data;
}

// func_08B13B84(self, out, cursor): under the lock at self + 0x1B8 a table-driven scan (class bytes at 0x08C92BC0 indexed
// by the byte a node points to). node = func_08B137E0(self, 0, 0); then repeatedly the next piece after `cursor`
// (func_08B237A0, func_08B23778) is matched with func_08B130D4(self, node, cursor, length); a null node fails (0). A class
// with bit 0 set in the old node chains through func_08B1257C and func_08B137E0 with a running index; otherwise the
// matched node's class bits decide: with a non-zero byte at the piece end, bit 0 clear fails, else the scan continues
// on the next piece; with a zero byte the result record `out` is filled (out+0 = 0, kind in +4, +8, +0x10, +0x14,
// +0x18, +0x1C, +0x3C, from func_08B12268 on a frame word) and 1 is returned. The result is the unlock's caller value.
GT_FUNCTION(0x08B13B84u, func_08B13B84, Word, (Game &game, u32 self, u32 out, u32 cursor)) {
    Frame frame(game, 0x50u);
    const u32 lock = self + 0x1B8u;
    constexpr u32 kClass = 0x08C92BC0u;
    const auto class_of = [&](u32 node) { return u8_at(game, kClass + u8_at(game, node)); };
    const auto done = [&](u32 value) {
        gt_libc_page_heap_heap_unlock(game, word(game, frame.at(0x10u)));
        return value;
    };
    put(game, frame.at(0x10u), lock);
    put(game, frame.at(0x14u), out);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 node = func_08B137E0(game, self, 0u, 0u);
    u32 step = 0u;
    for (;;) {
        const u32 piece = func_08B237A0(game, cursor);
        const u32 end = func_08B23778(game, piece);
        const u32 length = piece - cursor;
        u32 chain = step;
        bool next_piece = false;
        while (!next_piece) {
            const u32 old_class = class_of(node);
            node = func_08B130D4(game, self, node, cursor, length);
            if (node == 0u) return done(0u);
            if ((old_class & 1u) != 0u) {
                const u32 node_class = class_of(node);
                const u32 chained = func_08B1257C(game, node);
                node = func_08B137E0(game, self, class_of(chained) | (node_class << 8), chain);
                ++chain;
                continue;
            }
            const u32 chained = func_08B1257C(game, node);
            put(game, frame.at(0u), chained);
            const u32 bits = class_of(node);
            if (s8_at(game, end) != 0) {
                if ((bits & 1u) == 0u) return done(0u);
                node = func_08B137E0(game, self, class_of(chained) | ((bits >> 2) << 8), step);
                step += 4u;
                cursor = end;
                next_piece = true;
                continue;
            }
            put(game, word(game, frame.at(0x14u)), 0u);
            if ((bits & 1u) != 0u) {
                put(game, word(game, frame.at(0x14u)) + 4u, 3u);
                return done(1u);
            }
            const u32 first = func_08B12268(game, frame.at(0u));
            const u32 second = func_08B12268(game, frame.at(0u));
            if (((bits >> 1) & 1u) != 0u) {
                put(game, word(game, frame.at(0x14u)) + 4u, 2u);
                put(game, word(game, frame.at(0x14u)) + 8u, 1u);
                const u32 third = func_08B12268(game, frame.at(0u));
                put(game, word(game, frame.at(0x14u)) + 0x10u, third);
                put(game, word(game, frame.at(0x14u)) + 0x14u, 0u);
            } else {
                put(game, word(game, frame.at(0x14u)) + 4u, 1u);
                put(game, word(game, frame.at(0x14u)) + 0x10u, second);
                put(game, word(game, frame.at(0x14u)) + 0x14u, 0u);
            }
            put(game, word(game, frame.at(0x14u)) + 0x3Cu, first);
            put(game, word(game, frame.at(0x14u)) + 0x18u, second);
            put(game, word(game, frame.at(0x14u)) + 0x1Cu, 0u);
            return done(1u);
        }
    }
}

// func_08B13DC8(position = a0, buffer = a1, length = a2): XORs `length` bytes of the buffer with the 256-byte keystream table at 0x08C92BC0, starting at table index position & 0xFF and wrapping at 256. The original works in three stages (a head up to the next 64-byte table boundary, whole 64-byte blocks as word or lwr/lwl xors, a byte tail) and issues `cache 0x1E` hints (a no-op in the host); the effect on memory is the same as the byte loop below.
// A zero length is not handled by the original (its do-while loops run on), so it is not reproduced. No callee-saved register or return value is set (v0 / v1 are whatever the last stage leaves).
GT_FUNCTION(0x08B13DC8u, func_08B13DC8, Void, (Game &game, u32 position, u32 buffer, u32 length)) {
    constexpr u32 kTable = 0x08C92BC0u;
    for (u32 i = 0u; i != length; ++i) {
        put8(game, buffer + i, u8_at(game, buffer + i) ^ u8_at(game, kTable + ((position + i) & 0xFFu)));
    }
}

} // namespace gt::game
