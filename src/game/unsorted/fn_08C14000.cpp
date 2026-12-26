// Functions from 08C14000 on, in address order.
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C1433Cu, func_08C1433C, Word, (Game &game, u32 a0, u32 a1, u32 second, u32)) {
    Frame frame(game, 0x20u);
    const u32 second_hi = word(game, second + 4u);
    const u32 second_lo = word(game, second);
    const u32 static_hi = word(game, 0x08C8DF5Cu + 4u);
    const u32 static_lo = word(game, 0x08C8DF5Cu);
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08C14234(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C14490u, func_08C14490, Void, (Game &game, u32 a0, u32 a1, u32 second, u32)) {
    Frame frame(game, 0x20u);
    const u32 second_hi = word(game, second + 4u);
    const u32 second_lo = word(game, second);
    const u32 static_hi = word(game, 0x08C8DF64u + 4u);
    const u32 static_lo = word(game, 0x08C8DF64u);
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C14388(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C145E4u, func_08C145E4, Void, (Game &game, u32 a0, u32 a1, u32 second, u32)) {
    Frame frame(game, 0x20u);
    const u32 second_hi = word(game, second + 4u);
    const u32 second_lo = word(game, second);
    const u32 static_hi = word(game, 0x08C8DF6Cu + 4u);
    const u32 static_lo = word(game, 0x08C8DF6Cu);
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C144DC(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C14630u, func_08C14630, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C14640u, func_08C14640, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE540u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C1467Cu, func_08C1467C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C1468Cu, func_08C1468C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBE980u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C146C8u, func_08C146C8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C146D8u, func_08C146D8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDC48u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C14714u, func_08C14714, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D77098u));
        put(game, 0x08D77098u, node);
    }
    return word(game, 0x08D77098u);
}

GT_FUNCTION(0x08C14730u, func_08C14730, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08A0D090(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C14754u, func_08C14754, Word, (Game &game, u32 a0)) {
    return func_08A0DD5C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C1475Cu, func_08C1475C, Void, (Game &game, u32 a0)) {
    func_08A0DD78(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C147E4u, func_08C147E4, Word, (Game &game, u32 a0)) {
    return func_08A0E050(game, a0 + 0xFFFFFFC8u);
}

// Low bit of the halfword at a0+0x62.
GT_FUNCTION(0x08C147ECu, func_08C147EC, Word, (Game &game, u32 a0)) {
    const u32 flags = u16_at(game, a0 + 0x62u);
    return flags & 0x1u;
}

// Sets flag bit 16 of the word at +0x60 from a1.
GT_FUNCTION(0x08C147F8u, func_08C147F8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flags = (word(game, self + 0x60u) & ~(1u << 16u)) | ((a1 & 1u) << 16u);
    put(game, self + 0x60u, flags);
    return flags;
}

// Bit field of the word at a0+0x60.
GT_FUNCTION(0x08C1480Cu, func_08C1480C, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0x60u);
    return (flags >> 17u) & 0x1u;
}

// func_08BE8CBC with other constants:
GT_FUNCTION(0x08C14818u, func_08C14818, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flags = (word(game, self + 0x60u) & ~(1u << 17u)) | ((a1 & 1u) << 17u);
    put(game, self + 0x60u, flags);
    return flags;
}

GT_FUNCTION(0x08C1482Cu, func_08C1482C, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D770C0u));
        put(game, 0x08D770C0u, node);
    }
    return word(game, 0x08D770C0u);
}

GT_FUNCTION(0x08C14848u, func_08C14848, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08A0F080(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08C14850u, func_08C14850, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08C1482C(game, self);
}

GT_FUNCTION(0x08C1486Cu, func_08C1486C, Word, (Game &)) {
    return 0x08C8E084u;
}

GT_FUNCTION(0x08C14878u, func_08C14878, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C14880u, func_08C14880, Word, (Game &)) {
    return 0x08C8E084u;
}

GT_FUNCTION(0x08C1488Cu, func_08C1488C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C14894u, func_08C14894, Word, (Game &)) {
    return 0x08C8E084u;
}

GT_FUNCTION(0x08C148A0u, func_08C148A0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C148A8u, func_08C148A8, Word, (Game &)) {
    return 0x08C8E084u;
}

GT_FUNCTION(0x08C148B4u, func_08C148B4, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C148BCu, func_08C148BC, Word, (Game &)) {
    return 0x08C8E084u;
}

GT_FUNCTION(0x08C148C8u, func_08C148C8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C14964u, func_08C14964, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C149ACu, func_08C149AC, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D770B8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D770B8u)) != 0u) {
            put(game, 0x08D770C4u + 16u, 0x08D770C4u + 4u);
            put(game, 0x08D770C4u + 20u, 0u);
            put(game, 0x08D770C4u + 4u, 0u);
            put(game, 0x08D770C4u + 8u, 0u);
            put(game, 0x08D770C4u + 12u, 0x08D770C4u + 4u);
            (void)func_08B64494(game, 0x08D770B8u);
            (void)func_08B77B1C(game, 0x08A10144u);
        }
    }
    return 0x08D770C4u;
}

GT_FUNCTION(0x08C14A2Cu, func_08C14A2C, Word, (Game &game, u32 a0)) {
    return func_08A10154(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C14A34u, func_08C14A34, Word, (Game &game, u32 a0)) {
    return func_08A10268(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C14A3Cu, func_08C14A3C, Void, (Game &game, u32 a0)) {
    func_08A102D8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C14A44u, func_08C14A44, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C14A54u, func_08C14A54, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C14A90u, func_08C14A90, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE9A0u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C14AA0u, func_08C14AA0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE9A0u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C14ADCu, func_08C14ADC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C14AECu, func_08C14AEC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C150A4u, func_08C150A4, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8E170u + 4u), static_lo = word(game, 0x08C8E170u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C14F9C(game, a0, a1, frame.at(0u), frame.at(8u));
}

// Calls a member-function pointer to get an object, then a second one on it with the byte.
GT_FUNCTION(0x08C151A8u, func_08C151A8, Word, (Game &game, u32 self, u32 object, u32 a2)) {
    const u32 byte = a2 & 0xFFu;
    u32 method = 0u;
    u32 receiver = 0u;
    u32 value = 0u;
    u32 slot = 0u;  // left in v0 at the second call: the table entry of a virtual method, else 0
    {
        const Frame frame(game, 0x10u);
        const u32 flags = word(game, self + 0x18u);
        const u32 adjusted = object + static_cast<u32>(static_cast<s32>(flags) >> 1);
        const u32 pointer = word(game, self + 0x14u);
        u32 getter = pointer;
        if ((flags & 1u) != 0u) getter = word(game, word(game, adjusted) + pointer);
        value = call_pointer(game, getter, {adjusted, object, pointer}).v0;
        const u32 second_flags = word(game, self + 0x20u);
        receiver = value + static_cast<u32>(static_cast<s32>(second_flags) >> 1);
        if ((second_flags & 1u) != 0u) {
            const u32 offset = word(game, self + 0x1Cu);
            slot = word(game, receiver) + offset;
            method = word(game, slot);
        } else {
            method = word(game, self + 0x1Cu);
        }
    }
    low_word_before(game, slot);
    return call_address(game, method, {receiver, byte}).v0;
}

GT_FUNCTION(0x08C15B1Cu, func_08C15B1C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C15B2Cu, func_08C15B2C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C15C70u, func_08C15C70, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    const u32 t2 = word(game, a3 + 4u);
    const u32 t1 = word(game, a3);
    const u32 t3 = word(game, 0x08C8E178u + 4u);
    const u32 v0 = word(game, 0x08C8E178u);
    put(game, frame.at(0xCu), t2);
    put(game, frame.at(8u), t1);
    put(game, frame.at(0u), v0);
    put(game, frame.at(4u), t3);
    return func_08C15B68(game, a0, a1, frame.at(0u), a2, frame.at(8u));
}

GT_FUNCTION(0x08C15CBCu, func_08C15CBC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C15CCCu, func_08C15CCC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C15D08u, func_08C15D08, Word, (Game &)) {
    return 0x08C8E284u;
}

GT_FUNCTION(0x08C15D14u, func_08C15D14, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C15D1Cu, func_08C15D1C, Word, (Game &)) {
    return 0x08C8E288u;
}

GT_FUNCTION(0x08C15D28u, func_08C15D28, Word, (Game &)) {
    return 1984u;
}

GT_FUNCTION(0x08C15D30u, func_08C15D30, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD04A0u);
    return func_08B24A0C(game, self);
}

GT_FUNCTION(0x08C15D40u, func_08C15D40, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08B248FC(game, self);
    put(game, self, 0x08CD04A0u);
}

GT_FUNCTION(0x08C15D70u, func_08C15D70, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD04A0u);
    {
        Frame frame(game, 0x10u);
        func_08B24A0C(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C15DA4u, func_08C15DA4, Word, (Game &)) {
    return 0x08C8E28Cu;
}

GT_FUNCTION(0x08C15DB0u, func_08C15DB0, Word, (Game &)) {
    return 432u;
}

GT_FUNCTION(0x08C15E14u, func_08C15E14, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08A141AC(game);
    return value;
}

// 0x08C15E30 (a0 = an object): writes the vtable 0x08CD04B0, clears +0x14, builds the members at +0xD8 and +0xAC
// (0x08B28BE0) and +0x18 (0x08A1A9A0), then tail-calls 0x08A2A4B0(object).
GT_FUNCTION(0x08C15E30u, func_08C15E30, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD04B0u);
        put(game, self + 0x14u, 0u);
        func_08B28BE0(game);
        func_08B28BE0(game);
        func_08A1A9A0(game, self + 0x18u);
    }
    return func_08A2A4B0(game, self);
}

GT_FUNCTION(0x08C15E7Cu, func_08C15E7C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x2Cu;
}

// 0x08C15E8C (a0 = this, a1 = a copy destination, a2 = a pointer into the vector): the 0x2C-byte records between a2 and
// word(this + 4) are copied to a1 (words at +0 and +4, eight floats at +8..+0x24, the word at +0x28), then
// 0x08C15E7C(the advanced copy pointer, word(this + 4), sp) runs and the vector's end word +4 drops by a2 - a1 with its
// low 2 bits cleared. v0 = a1.
GT_FUNCTION(0x08C15E8Cu, func_08C15E8C, Void, (Game &game, u32 self, u32 destination, u32 third)) {
    Frame frame(game, 0x20u);
    const s32 words = static_cast<s32>(word(game, self + 4u) - third) >> 2;
    const s32 count = static_cast<s32>(static_cast<u32>(words) * 0xBA2E8BA3u);  // mult / mflo, not a plain divide
    u32 call_argument = destination;  // a0 is set to s0 in the delay slot of the blez
    if (count > 0) {
        u32 target = destination;
        u32 origin = third;
        for (s32 index = 0; index < count; ++index) {
            const u32 first = word(game, origin);
            const u32 second = word(game, origin + 4u);
            put(game, target, first);
            put(game, target + 4u, second);
            if (target != origin) {
                // The first float block: four loads, then the stores in the original's order (0x14 first).
                const u32 at14 = word(game, origin + 0x14u);
                const u32 at8 = word(game, origin + 8u);
                const u32 atC = word(game, origin + 0xCu);
                const u32 at10 = word(game, origin + 0x10u);
                put(game, target + 0x14u, at14);
                put(game, target + 8u, at8);
                put(game, target + 0xCu, atC);
                put(game, target + 0x10u, at10);
                // The second one, at +0x18..+0x24.
                const u32 at24 = word(game, origin + 0x24u);
                const u32 at18 = word(game, origin + 0x18u);
                const u32 at1C = word(game, origin + 0x1Cu);
                const u32 at20 = word(game, origin + 0x20u);
                put(game, target + 0x24u, at24);
                put(game, target + 0x18u, at18);
                put(game, target + 0x1Cu, at1C);
                put(game, target + 0x20u, at20);
            }
            put(game, target + 0x28u, word(game, origin + 0x28u));
            target += 0x2Cu;
            origin += 0x2Cu;
        }
        call_argument = target;  // a0 advanced by one record per iteration
    }
    func_08C15E7C(game, call_argument, word(game, self + 4u));
    const u32 distance = (third - destination) & ~3u;  // ins v0, zero, 0, 2
    put(game, self + 4u, word(game, self + 4u) - distance);
}

GT_FUNCTION(0x08C16074u, func_08C16074, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x10u;
}

} // namespace gt::game
