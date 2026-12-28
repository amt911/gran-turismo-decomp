// Structured rewrites of functions from 0893B6EC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x0893C6A8u, func_0893C6A8, Float, (Game &game, Ptr<float> a0, Ptr<float> a1, Ptr<float> a2, Ptr<float> a3)) {
    const Ptr<float> weight_a = a0;
    const Ptr<float> source = a1;
    const Ptr<float> weight_b = a2;
    const Ptr<float> second = a3;
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    Saved saved(game.rt, game.ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {52u, 0x20u}});
    float a = func_0893C54C(game, source);
    float b = func_0893C54C(game, second);
    const float diff = a - b;
    if (float_of(0x40490FDBu) <= diff) {
        b = b + float_of(0x40C90FDBu);
    } else if (diff < float_of(0xC0490FDBu)) {
        a = a + float_of(0x40C90FDBu);
    }
    const float sum = a * *weight_a + b * *weight_b;
    local_0 = sum;
    return func_0893C54C(game, &local_0);
}

// Resets the record at word(self + 8) + 0x778 when 0x0893ECA4(self) is non-zero, and when it still is and the class byte
// [word(self + 0xC) + 0x282] is 3 fills the global tables once (n = min(halfword +0x170 + 1, 12) entries from +0x17C).
GT_FUNCTION(0x0893EEC4u, func_0893EEC4, Void, (Game &game, Ptr<Car> self)) {
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (func_0893ECA4(game, self) == 0u) return;
    const Ptr<Object_0893EEC4_record> record = self->state + 0x778u;
    record->f0 = 0u;
    record->f4 = 1.0f;
    record->f9 = 0u;
    record->f8 = 0u;
    if (func_0893ECA4(game, self) == 0u) return;
    constexpr u32 kDone = &g_08CF2AAC;
    if (u8_at(game, kDone) != 0u) {  return; }
    const Ptr<CarRecord> owner = self->record;
    if (owner->f270.f12 != 3u) {  return; }
    const Ptr<Object_0894BFA0> table = address_of(owner->f170);
    s32 count = table->f0.f0 + 1;
    if (count >= 13) count = 12;
    g_08CDDF3C = static_cast<u32>(count);
    g_08CF2A7C = 0u;
    g_08CF2A4C = 0u;
    for (s32 i = 0; i < count - 1; ++i) {
        const u32 offset = static_cast<u32>(i) * 4u;
        const float speed = float_at(game, table + 0xCu + offset);
        const float load = float_at(game, table + 0x6Cu + offset) / float_of(0x411CCCCDu);
        float value = psp_mul(speed, float_of(0x42700000u)) / float_of(0x40C90FDBu);
        value = psp_mul(value, load);
        value = value / float_of(0x44330CCDu);
        value = psp_mul(value, float_of(0x3F3C49BAu));
        put_float(game, data_08CF2A50 + offset, speed);
        put_float(game, data_08CF2A80 + offset, value);
    }
    put8(game, kDone, 1u);
}

// Runs 0x0894052C, 0x08940328 and 0x08940290 on (a0, a1, a2) / (a0, a1), then tail-calls 0x08940218(a0, a1, 1).
GT_FUNCTION(0x089405ACu, func_089405AC, Void, (Game &game, Ptr<Car> a0, Ptr<Object_08940218_1> a1, Ptr<Object_088A6068_1> a2)) {
    const Ptr<Car> self = a0;
    const Ptr<Object_08940218_1> second = a1;
    const Ptr<Object_088A6068_1> third = a2;
    {
        GT_FRAME(0x10u);
        func_0894052C(game, self, second);
        func_08940328(game, self, second, third);
        func_08940290(game, self, second);
    }
    func_08940218(game, self, second, 1u);
}

// Resets the car at self (state = word(self + 8), setup = word(self + 0xC)): clears the flags, runs the start state
// 0x0894106C (mode 2 for modes 0 / 8), the component resets, the boost from setup + 0x1474, then tail-calls 0x08949DC4.
GT_FUNCTION(0x08941510u, func_08941510, Void,
            (Game &game, Ptr<Car> a0, u32 a1, u32 a2, u32 a3, u32 a4, float f0, float f1, float f2, float f3)) {
    const Ptr<Car> self = a0;
    const u32 mode = a4;
    const Ptr<CarState> car = self->state;
    const Ptr<CarRecord> setup = self->record;
    {
        GT_FRAME(0x10u);
        car->fC = 0u;
        car->f578 = 0u;
        car->f69D = 0u;
        car->f69E = 0u;
        func_0894106C(game, self, a1, a2, a3, mode == 0u || mode == 8u ? 2u : 0u, f0, f1, f2, f3);
        func_08940BF8(game, self);
        func_08940BA8(game, self);
        func_08957B18(game, self);
        func_08949984(game, self, 0u);
        car->f5BC = 0.0f < setup->f1470 ? float(setup->f1474) : 0.0f;
        car->f5C0 = 0u;
        car->f5B8 = 0u;
        func_08957148(game, self);
        func_089481B8(game, self);
        func_0895545C(game, self);
        car->fD = 0u;
        car->fF = 0u;
        func_08945654(game, car);
        func_0893EEC4(game, self);
        if (setup->f52 == 8u) func_08954AEC(game, self);
        func_0895861C(game, self);
    }
    func_08949DC4(game, self);
}

} // namespace gt::game
