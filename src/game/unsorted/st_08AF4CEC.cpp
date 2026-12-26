// Structured rewrites of functions from 08AF4CEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (phase, priority): answers 0xFFFF, or tail-calls 0x08B28DC4 for phase 0 / 0x08B28DCC for phase 1 with 0x08D470C4 when priority is 0xFFFF.
GT_FUNCTION(0x08AF4F34u, func_08AF4F34, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08B28DCC(game, 0x08D470C4u);
        return 0xFFFFu;
    }
    if (phase == 0u && priority == 0xFFFFu) return func_08B28DC4(game, 0x08D470C4u);
    return 0xFFFFu;
}

// (object, flag): runs the sub-object slots 0x14 (flag byte at +0x426 set, flag zero) or sets up the sub-objects and runs the slots
// 0x18/0x3C and 0x08AF5040 (byte clear, flag non-zero), stores the flag at +0x427 and unlocks the mutex after the frame is closed.
GT_FUNCTION(0x08AF5164u, func_08AF5164, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    {
        Frame frame(game, 0x20u);
        const u32 first_sub = self + 0x1A8u;
        const u32 second_sub = self + 0x27Cu;
        const u32 third_sub = self + 0xD4u;
        if (u8_at(game, self + 0x426u) != 0u) {
            if (flag == 0u) {
                call_virtual(game, first_sub, 0x14u, {first_sub});
                call_virtual(game, second_sub, 0x14u, {second_sub});
            }
        } else if (flag != 0u) {
            func_08AFAD8C(game, first_sub, 0x1E0u, 0x110u, 3u, 0u, 0u);
            func_08AFAD8C(game, second_sub, 0x1E0u, 0x110u, 3u, 0u, 0u);
            call_virtual(game, first_sub, 0x18u, {first_sub});
            call_virtual(game, self, 0x3Cu, {self, 0u, 0u});
            func_08AF5040(game, 0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f, 1.0f, 1.0f);
            call_virtual(game, second_sub, 0x18u, {second_sub});
            call_virtual(game, third_sub, 0x3Cu, {third_sub, 0u, 0u});
            func_08AF5040(game, 0.0f, 0.0f, 480.0f, 272.0f, 0.0f, 0.0f, 1.0f, 1.0f);
        }
        gt_libc_page_heap_heap_lock(game, 0x08D470C4u);
        put8(game, self + 0x427u, flag);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08D470C4u));
}

// (self, key): looks up key (a1) in the table at word(self + 0xA0) with count u16_at(self + 0x9A) through 0x08C3FE50;
// answers the found entry's +4 word, or -1 when the lookup returns null.
GT_FUNCTION(0x08AF5668u, func_08AF5668, Word, (Game &game, u32 self, u32 key, u32, u32 a3)) {
    Frame frame(game, 0x10u);
    const u32 node = func_08C3FE50(game, word(game, self + 0xA0u), u16_at(game, self + 0x9Au), key, a3);
    u32 result = 0xFFFFFFFFu;
    if (node != 0u) result = word(game, node + 4u);
    return result;
}

// (self, arg): creates two resources through 0x08B52814 when self +0x10 / +0x1C are unset and their +0xC / +0x18 are set, stores
// the results; then tail-calls 0x08B537B4 with word(word(self + 0x2C) + 0x30) and leaves word(self + 0x2C) in v0.
GT_FUNCTION(0x08AF89B4u, func_08AF89B4, Void, (Game &game, u32 self, u32 arg)) {
    {
        Frame frame(game, 0x10u);
        if (word(game, self + 0x10u) == 0u) {
            const u32 part = word(game, self + 0xCu);
            if (part != 0u) {
                const u32 count = word(game, self + 8u);
                const u32 flag = u8_at(game, arg + 0x19u);
                const u32 result = func_08B52814(game, 0x8892u, count * flag, part);
                put(game, self + 0x10u, result);
            }
        }
        if (word(game, self + 0x1Cu) == 0u) {
            const u32 part = word(game, self + 0x18u);
            if (part != 0u) {
                const u32 scale = (word(game, self) & 0x40u) != 0u ? 4u : 2u;
                const u32 result = func_08B52814(game, 0x8893u, word(game, self + 0x14u) * scale, part);
                put(game, self + 0x1Cu, result);
            }
        }
        frame.close();
        func_08B537B4(game);
    }
}

// (self, value): calls 0x08C42424(word(self + 0x34), word(self + 0x34) + u16_at(self + 0x12)*8, frame + 0x10) after storing value
// at frame + 0x10.
GT_FUNCTION(0x08AF9DF0u, func_08AF9DF0, DoubleWord, (Game &game, u32 self, u32 value, u32, u32 a3)) {
    Frame frame(game, 0x40u);
    const u32 base = word(game, self + 0x34u);
    put(game, frame.at(0x10u), value);
    return func_08C42424(game, base, base + u16_at(game, self + 0x12u) * 8u, frame.at(0x10u), a3);
}

// (self): calls 0x08AFAC58(self), then tail-calls 0x08B52910(self + 0x2C) after the frame is closed.
GT_FUNCTION(0x08AFACA4u, func_08AFACA4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08AFAC58(game, self);
        const u32 field = self + 0x2Cu;
        frame.close();
        return func_08B52910(game, field);
    }
}

} // namespace gt::game
