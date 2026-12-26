// Functions that share the helpers of this file.
#include "gt/functions/0890.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// func_0890F878(this): the record takes its start values (flags, 1.0 floats, 0xDEADBEEF at +0x80 / +0x84, the rest cleared).
GT_FUNCTION(0x0890F878u, func_0890F878, Word, (Game &game, u32 self)) {
    put8(game, self + 2u, 1u);
    put8(game, self + 41u, 0xFFu);
    put8(game, self + 1u, 1u);
    put8(game, self + 40u, 0xFFu);
    put8(game, self + 42u, 0u);
    put(game, self + 44u, 0u);
    put(game, self + 12u, 0u);
    put_float(game, self + 36u, 1.0f);
    put(game, self + 8u, 0u);
    put(game, self + 24u, 0u);
    put(game, self + 28u, 0u);
    put_float(game, self + 32u, 1.0f);
    put(game, self + 128u, 0xDEADBEEFu);
    put(game, self + 132u, 0xDEADBEEFu);
    put(game, self + 136u, 0u);
    put(game, self + 164u, 0u);
    put(game, self + 140u, 0u);
    put(game, self + 144u, 0u);
    put(game, self + 148u, 0u);
    put(game, self + 152u, 0u);
    put(game, self + 156u, 0u);
    put(game, self + 160u, 0u);
    return self + 0x88u;
}

// func_089214F0(this, a, b, flag): base func_08925FE4(this, a), vtable 0x08CC6000, +0x8 = b, the members +0xC..+0x27
// and +0x1C..+0x2B cleared, byte +0x35 = flag, +0x2C = 5.0, +0x30 = 50.0, byte +0x34 = 0.
GT_FUNCTION(0x089214F0u, func_089214F0, Word, (Game &game, u32 self, u32 baseArg, u32 b, u32 flag)) {
    Frame frame(game, 0x10u);
    func_08925FE4(game, self, baseArg);
    put(game, self, 0x08CC6000u);
    put(game, self + 8u, b);
    for (const u32 offset : {12u, 24u, 16u, 20u, 28u, 40u, 32u, 36u}) put(game, self + offset, 0u);
    put8(game, self + 53u, flag);
    put_float(game, self + 44u, 5.0f);
    put_float(game, self + 48u, 50.0f);
    put8(game, self + 52u, 0u);
    return 0x08CC6000u;
}

// Initializes the object's 26 sub-records, links its list head at +0x6C..+0x80, builds +0x84 and sets mode 1 via 08AACE40.
GT_FUNCTION(0x08AAD678u, func_08AAD678, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    for (u32 i = 0u; i < 26u; ++i) func_08A696E4(game, self + 4u * i);
    put(game, self + 0x78u, self + 0x6Cu);
    put(game, self + 0x7Cu, 0u);
    put(game, self + 0x6Cu, 0u);
    put(game, self + 0x70u, 0u);
    put(game, self + 0x74u, self + 0x6Cu);
    put(game, self + 0x80u, 0u);
    func_08B28DCC(game, self + 0x84u);
    frame.close();
    func_08AACE40(game, self, 1u);
}

// 0x08B1B074: when the two fields at +0x28/+0x2C are both zero the function returns v0 unchanged; else it subtracts the
// callee's result from the length and tail-calls 0x08B2E2B8 when the remainder is positive (or zero with length left).
GT_FUNCTION(0x08B1B074u, func_08B1B074, Void, (Game &game, u32 self, u32, u32 lowLength, u32 highLength)) {
    Frame frame(game, 0x10u);
    const u32 field2C = word(game, self + 0x2Cu);
    if ((word(game, self + 0x28u) | field2C) == 0u) return;
    const u64 result = func_08B1B000(game, self);
    const u32 low = static_cast<u32>(result);
    const u32 high = static_cast<u32>(result >> 32);
    const u32 remainLow = lowLength - low;
    const u32 borrow = (lowLength < remainLow) ? 1u : 0u;
    const u32 remainHigh = highLength - high - borrow;
    if (static_cast<s32>(remainHigh) > 0 || (remainHigh == 0u && remainLow != 0u)) {
        frame.close();
        func_08B2E2B8(game, remainLow);
        return;
    }
}

// Same record copy as 08BE65E0 (vtable 0x08CCDE00, +0..+0x2C); copies 0x30-byte records from [source, end) into destination.
GT_FUNCTION(0x08BECEACu, func_08BECEAC, Void, (Game &game, u32 source, u32 end, u32 destination)) {
    if (source == end) return;
    u32 dst = destination;
    do {
        if (dst != 0u) {
            const float value0c = float_at(game, source + 0xCu);
            const float value10 = float_at(game, source + 0x10u);
            const u32 value04 = word(game, source + 4u);
            const u32 value08 = word(game, source + 8u);
            const float value14 = float_at(game, source + 0x14u);
            const float value18 = float_at(game, source + 0x18u);
            const float value1c = float_at(game, source + 0x1Cu);
            put(game, dst + 4u, value04);
            put(game, dst + 8u, value08);
            put_float(game, dst + 0xCu, value0c);
            put_float(game, dst + 0x10u, value10);
            put_float(game, dst + 0x14u, value14);
            put_float(game, dst + 0x18u, value18);
            put_float(game, dst + 0x1Cu, value1c);
            put(game, dst, 0x08CCDE00u);
            put_float(game, dst + 0x20u, float_at(game, source + 0x20u));
            put_float(game, dst + 0x24u, float_at(game, source + 0x24u));
            put_float(game, dst + 0x28u, float_at(game, source + 0x28u));
            put_float(game, dst + 0x2Cu, float_at(game, source + 0x2Cu));
        }
        source += 0x30u;
        dst += 0x30u;
    } while (source != end);
}

} // namespace gt::game
