// Structured rewrites of functions from 0893B6EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0893B6EC {

using namespace gt::game::structured;

namespace {

// The FPU's add / subtract / divide with the PSP's default NaN for the infinities that meet.
static float psp_add_557(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return float_of(0x7FC00000u);
    return a + b;
}
static float psp_sub_557(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return float_of(0x7FC00000u);
    return a - b;
}
static float psp_div_557(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return float_of(0x7FC00000u);
    return a / b;
}

} // namespace

} // namespace st_0893B6EC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0893B6EC;

// Blends two angles (0x0893C54C of *source and *second) with the weights *weight_a and *weight_b, bringing them within
// pi of each other, and returns 0x0893C54C of the sum.
GT_FUNCTION(0x0893C6A8u, func_0893C6A8, Float, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 weight_a = a0, source = a1, weight_b = a2, second = a3;
    Frame frame(game, 0x30u);
    Saved saved(game.rt, game.ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {52u, 0x20u}});
    float a = func_0893C54C(game, source);
    float b = func_0893C54C(game, second);
    const float diff = a - b;
    if (float_of(0x40490FDBu) <= diff) {
        b = b + float_of(0x40C90FDBu);
    } else if (diff < float_of(0xC0490FDBu)) {
        a = a + float_of(0x40C90FDBu);
    }
    const float sum = a * float_at(game, weight_a) + b * float_at(game, weight_b);
    put_float(game, frame.at(0u), sum);
    return func_0893C54C(game, frame.at(0u));
}

// Resets the record at word(self + 8) + 0x778 when 0x0893ECA4(self) is non-zero, and when it still is and the class byte
// [word(self + 0xC) + 0x282] is 3 fills the global tables once (n = min(halfword +0x170 + 1, 12) entries from +0x17C).
GT_FUNCTION(0x0893EEC4u, func_0893EEC4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (func_0893ECA4(game, self) == 0u) return;
    const u32 record = word(game, self + 8u) + 0x778u;
    put(game, record, 0u);
    put_float(game, record + 4u, 1.0f);
    put8(game, record + 9u, 0u);
    put8(game, record + 8u, 0u);
    if (func_0893ECA4(game, self) == 0u) return;
    constexpr u32 kDone = 0x08CF2AACu;
    if (u8_at(game, kDone) != 0u) {  return; }
    const u32 owner = word(game, self + 0xCu);
    if (u8_at(game, owner + 0x282u) != 3u) {  return; }
    const u32 table = owner + 0x170u;
    s32 count = s16_at(game, table) + 1;
    if (count >= 13) count = 12;
    put16(game, 0x08CDDF3Cu, static_cast<u32>(count));
    put(game, 0x08CF2A7Cu, 0u);
    put(game, 0x08CF2A4Cu, 0u);
    for (s32 i = 0; i < count - 1; ++i) {
        const u32 offset = static_cast<u32>(i) * 4u;
        const float speed = float_at(game, table + 0xCu + offset);
        const float load = float_at(game, table + 0x6Cu + offset) / float_of(0x411CCCCDu);
        float value = psp_mul(speed, float_of(0x42700000u)) / float_of(0x40C90FDBu);
        value = psp_mul(value, load);
        value = value / float_of(0x44330CCDu);
        value = psp_mul(value, float_of(0x3F3C49BAu));
        put_float(game, 0x08CF2A50u + offset, speed);
        put_float(game, 0x08CF2A80u + offset, value);
    }
    put8(game, kDone, 1u);
}

// Runs 0x0894052C, 0x08940328 and 0x08940290 on (a0, a1, a2) / (a0, a1), then tail-calls 0x08940218(a0, a1, 1).
GT_FUNCTION(0x089405ACu, func_089405AC, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 self = a0, second = a1, third = a2;
    {
        Frame frame(game, 0x10u);
        func_0894052C(game, self, second);
        func_08940328(game, self, second, third);
        func_08940290(game, self, second);
    }
    func_08940218(game, self, second, 1u);
}

// Resets the car at self (state = word(self + 8), setup = word(self + 0xC)): clears the flags, runs the start state
// 0x0894106C (mode 2 for modes 0 / 8), the component resets, the boost from setup + 0x1474, then tail-calls 0x08949DC4.
GT_FUNCTION(0x08941510u, func_08941510, Void,
            (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, float f0, float f1, float f2, float f3)) {
    const u32 self = a0, mode = a4;
    const u32 car = word(game, self + 8u), setup = word(game, self + 12u);
    {
        Frame frame(game, 0x10u);
        put8(game, car + 12u, 0u);
        put8(game, car + 0x578u, 0u);
        put8(game, car + 0x69Du, 0u);
        put8(game, car + 0x69Eu, 0u);
        func_0894106C(game, self, a1, a2, a3, mode == 0u || mode == 8u ? 2u : 0u, f0, f1, f2, f3);
        func_08940BF8(game, self);
        func_08940BA8(game, self);
        func_08957B18(game, self);
        func_08949984(game, self, 0u);
        put_float(game, car + 0x5BCu, 0.0f < float_at(game, setup + 0x1470u) ? float_at(game, setup + 0x1474u) : 0.0f);
        put8(game, car + 0x5C0u, 0u);
        put(game, car + 0x5B8u, 0u);
        func_08957148(game, self);
        func_089481B8(game, self);
        func_0895545C(game, self);
        put8(game, car + 13u, 0u);
        put8(game, car + 15u, 0u);
        func_08945654(game, car);
        func_0893EEC4(game, self);
        if (u8_at(game, setup + 82u) == 8u) func_08954AEC(game, self);
        func_0895861C(game, self);
    }
    func_08949DC4(game, self);
}

} // namespace gt::game
