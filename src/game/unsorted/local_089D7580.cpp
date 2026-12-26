// Functions that share the helpers of this file.
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Builds the value of the text at 0x08C8CFE8 with the word at `holder` and hands it to 0x089D72D0 for `self`.
GT_FUNCTION(0x089D7580u, func_089D7580, Word, (Game &game, u32 self, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    func_08B20920(game, slot, 0x08C8CFE8u);
    const u32 value = func_08B20A54(game, slot, word(game, holder), 0u);
    return func_089D72D0(game, self, value);
}

// Signed quotient [self+0x19C] / [self+0x158], or -1 when the numerator is negative or the divisor is not positive.
GT_FUNCTION(0x089E4EA0u, func_089E4EA0, Word, (Game &game, u32 self)) {
    const s32 numerator = s32_at(game, self + 0x19Cu);
    if (numerator < 0) return 0xFFFFFFFFu;
    const s32 divisor = s32_at(game, self + 0x158u);
    if (divisor <= 0) return 0xFFFFFFFFu;
    return static_cast<u32>(quotient(numerator, divisor));
}

// Signed remainder [self+0x19C] % [self+0x158], or -1 when the numerator is negative or the divisor is not positive.
GT_FUNCTION(0x089E4EC8u, func_089E4EC8, Word, (Game &game, u32 self)) {
    const s32 numerator = s32_at(game, self + 0x19Cu);
    if (numerator < 0) return 0xFFFFFFFFu;
    const s32 divisor = s32_at(game, self + 0x158u);
    if (divisor <= 0) return 0xFFFFFFFFu;
    return static_cast<u32>(remainder(numerator, divisor));
}

// isInstanceOf(object, class): whether the object's class (its virtual at +0x24) is `cls` or derives from it, following the
// chain of parents at +0x38, each with a non-zero +4. Name evidence: it is called before every cast.
GT_FUNCTION(0x08A76F20u, gt_game_isInstanceOf, Word, (Game &game, u32 object, u32 cls)) {
    Frame frame(game, 0x10u);
    const u32 current = call_virtual(game, object, 0x24u, {object}).v0;
    if (current == 0u) return 0u;
    if (current == cls) return 1u;
    for (u32 parent = word(game, current + 0x38u); parent != 0u; parent = word(game, parent + 0x38u)) {
        if (word(game, parent + 0x4u) == 0u) break;
        if (parent == cls) return 1u;
    }
    return 0u;
}

// While the busy flag is set: runs the pump callback and waits.
GT_FUNCTION(0x08B2EFF8u, func_08B2EFF8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    u32 busy = u8_at(game, 0x08D6915Cu);
    if (busy == 0u) return 0u;
    u32 pump = word(game, 0x08CE0C7Cu);
    while (busy != 0u) {
        const GuestResult left = call_pointer(game, pump, {});
        func_08B1C820(game, 0x08D69138u, left.a1, 0xFFFFFFFFu, 0xFFFFFFFFu);
        busy = u8_at(game, 0x08D6915Cu);
        pump = word(game, 0x08CE0C7Cu);
    }
    return pump;
}

// Printf-style report: the first argument is unused, the other seven are the values. Hands their stack copy to 0x08B3DF80,
// then to the hook at 0x08D694F0 (if installed) with the message at 0x08CB563C.
GT_FUNCTION(0x08B3A5E8u, func_08B3A5E8, Void, (Game &game, u32, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth, u32 seventh)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(0x24u), first);
    put(game, frame.at(0x28u), second);
    put(game, frame.at(0x2Cu), third);
    put(game, frame.at(0x30u), fourth);
    put(game, frame.at(0x34u), fifth);
    put(game, frame.at(0x38u), sixth);
    put(game, frame.at(0x3Cu), seventh);
    put(game, frame.at(0x0u), frame.at(0x24u));
    func_08B3DF80(game);
    const u32 hook = word(game, 0x08D694F0u);
    if (hook != 0u) call_pointer(game, hook, {0x08CB563Cu, word(game, frame.at(0x0u)), 0u});
}

// Copies `count` 0x28-byte records from `source` to `dest`, giving each the vtable 0x08CCE6E0. A null dest skips the copy
// while the pointer still advances.
GT_FUNCTION(0x08BE6C50u, func_08BE6C50, Void, (Game &game, u32 dest, u32 count, u32 source)) {
    if (count == 0u) return;
    u32 copied = 0u;
    do {
        copied += 1u;
        if (dest != 0u) {
            const float field_0c = float_at(game, source + 0xCu);
            const float field_10 = float_at(game, source + 0x10u);
            const u32 field_04 = word(game, source + 4u);
            const u32 field_08 = word(game, source + 8u);
            const float field_14 = float_at(game, source + 0x14u);
            const float field_18 = float_at(game, source + 0x18u);
            const float field_1c = float_at(game, source + 0x1Cu);
            put(game, dest + 4u, field_04);
            put(game, dest + 8u, field_08);
            put_float(game, dest + 0xCu, field_0c);
            put_float(game, dest + 0x10u, field_10);
            put_float(game, dest + 0x14u, field_14);
            put_float(game, dest + 0x18u, field_18);
            put_float(game, dest + 0x1Cu, field_1c);
            const float field_20 = float_at(game, source + 0x20u);
            const float field_24 = float_at(game, source + 0x24u);
            put(game, dest, 0x08CCE6E0u);
            put_float(game, dest + 0x20u, field_20);
            put_float(game, dest + 0x24u, field_24);
        }
        dest += 0x28u;
    } while (count != copied);
}

} // namespace gt::game
