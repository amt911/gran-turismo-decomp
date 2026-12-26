// Structured rewrites of functions from 08AD11E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Three-vector geometry helper (a0 = vector, a1 = second vector, a3 = third vector): copies the vector to the frame, normalises
// it through 0x08B4AA68 and 0x08B4A720 (f20 = sqrt of its length), dots it with a1 and a3 (0x08B4A9A0, f21 = the first dot);
// returns (343.3 * f20 - min(343.3 * f20, f21)) / (343.3 * f20 - a3 dot), or 0x7F7FFFFF when that denominator is below zero.
GT_FUNCTION(0x08AD11E4u, func_08AD11E4, Float, (Game &game, u32 vector, u32 second, u32 a2, u32 third)) {
    Frame frame(game, 0x30u);
    const u32 buffer = frame.at(0u);
    put_float(game, buffer + 4u, float_at(game, vector + 4u));
    put_float(game, buffer + 8u, float_at(game, vector + 8u));
    put_float(game, buffer, float_at(game, vector));
    func_08B4AA68(game, buffer, buffer, a2);
    const float length = std::sqrt(func_08B4A720(game, buffer));
    const float dot_second = func_08B4A9A0(game, buffer, second);
    const float dot_third = func_08B4A9A0(game, buffer, third);
    const float reach = psp_mul(length, float_of(0x43ABA666u));
    const float denominator = reach - dot_third;
    float inner = dot_second;
    if (reach < dot_second) inner = reach;
    const float numerator = reach - inner;
    float out = float_of(0x7F7FFFFFu);
    if (0.0f <= denominator) out = numerator / denominator;
    return out;
}

// Initialises the object (a0): resets its members, sets the float defaults and flags, allocates the 0x80 x 0x18 table at +0x29C
// (vtable 0x08D77268, registered once through 0x08B6441C), builds the members at +0x2A4 and +0x40B0 and the float at +0x240.
GT_FUNCTION(0x08AD31E0u, func_08AD31E0, Void, (Game &game, u32 self)) {
    constexpr u32 kTable = 0x08D77268u;
    constexpr u32 kFlag = 0x08D77260u;
    Frame frame(game, 0x20u);
    const u32 member = self + 0x29Cu;
    func_08AD16C0(game, self);
    func_08AD1098(game, self + 0x1D0u);
    put_float(game, self + 0x260u, 50.0f);
    put_float(game, self + 0x268u, 1.0f);
    put_float(game, self + 0x250u, 1.0f);
    put_float(game, self + 0x254u, 1.0f);
    put_float(game, self + 0x258u, 1.0f);
    put_float(game, self + 0x25Cu, 1.0f);
    put_float(game, self + 0x264u, 1.0f);
    put8(game, self + 0x27Au, 1u);
    put(game, self + 0x26Cu, 0u);
    put16(game, self + 0x270u, 0u);
    put16(game, self + 0x272u, 0u);
    put16(game, self + 0x274u, 0u);
    put16(game, self + 0x276u, 0u);
    put8(game, self + 0x278u, 0u);
    put8(game, self + 0x279u, 0u);
    func_08AD0FAC(game, self + 0x27Cu);
    const u32 allocation = static_cast<u32>(func_08B62344(game, 0xA0u));
    func_08AD6AB8(game, allocation, 0x80u, 0x18u);
    put(game, member, allocation);
    if (s8_at(game, kFlag) == 0) {
        if (static_cast<u32>(func_08B6441C(game, kFlag)) != 0u) {
            put(game, kTable, 0x08CD6CF0u);
            func_08B64494(game, kFlag);
        }
    }
    put(game, member + 4u, kTable);
    func_08C3DECC(game, self + 0x2A4u);
    func_08B28DCC(game, self + 0x40B0u);
    put_float(game, self + 0x240u, 1.0f);
}

// Forwards (a0, a1) to 0x08AD3A8C(context, a0, a1, context) with the global context at 0x08D404CC; returns 0 when it is null.
GT_FUNCTION(0x08AD3CB0u, func_08AD3CB0, Word, (Game &game, u32 first, u32 second)) {
    const u32 context = word(game, 0x08D404CCu);
    if (context == 0u) {
        return 0u;
    }
    return func_08AD3A8C(game, context, first, second);
}

// Calls the virtual function at slot 0x64 of the object (a0), then tail-calls the one at slot 0x1C with the same object.
GT_FUNCTION(0x08AD430Cu, func_08AD430C, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        call_virtual(game, object, 0x64u, {object});
    }
    return call_address(game, word(game, word(game, object) + 0x1Cu), {object}).v0;
}

// Calls the virtual function at slot 0x24 of the object (a0), then tail-calls the one at slot 0x6C with the same object.
GT_FUNCTION(0x08AD4388u, func_08AD4388, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        call_virtual(game, object, 0x24u, {object});
    }
    return call_address(game, word(game, word(game, object) + 0x6Cu), {object}).v0;
}

// Builds the table at the object (a0): this[0] = 1.0f, the halfwords +4 = count (a1) and +6 = half (a2), 0x08AD6854(this + 8, 0x38,
// count), clears +0x34..+0x3C; for a count above 0x1FFFFFFF calls 0x08B5A9C8; allocates count * 8 bytes at +0x34 / +0x38 /
// +0x3C, runs 0x08C3E1CC(block, count, frame + 8, frame) and 0x08B2AE10 on the six blocks from +0x40 to +0x90.
GT_FUNCTION(0x08AD6AB8u, func_08AD6AB8, Void, (Game &game, u32 self, u32 count, u32 half)) {
    Frame frame(game, 0x30u);
    put16(game, self + 6u, half);
    put_float(game, self, 1.0f);
    put16(game, self + 4u, count);
    func_08AD6854(game, self + 8u, 0x38u, count);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    if (0x1FFFFFFFu < count) func_08B5A9C8(game);
    const u32 bytes = count * 8u;
    const u32 block = static_cast<u32>(func_08B62344(game, bytes));
    put(game, self + 0x3Cu, block + bytes);
    put(game, self + 0x34u, block);
    put(game, self + 0x38u, block);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(8u), 0u);
    func_08C3E1CC(game, block, count, frame.at(8u));
    const u32 begin = word(game, self + 0x34u);
    put(game, self + 0x38u, bytes + begin);
    func_08B2AE10(game, self + 0x40u, count);
    for (u32 offset = 0x50u; offset <= 0x90u; offset += 0x10u) func_08B2AE10(game, self + offset, count);
}

// Calls 0x08AD7E28(a0, a1, a2, a3 & 0xFF), then tail-calls 0x08AD7EB0 with the same four arguments.
GT_FUNCTION(0x08AD800Cu, func_08AD800C, Void, (Game &game, u32 first, u32 second, u32 third, u32 a3)) {
    {
        Frame frame(game, 0x20u);
        func_08AD7E28(game, first, second, third);
    }
    func_08AD7EB0(game, first, second, third);
}

} // namespace gt::game
