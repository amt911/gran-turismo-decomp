// Structured rewrites of functions from 0893B6EC on, in address order (each was a register-style body before; same address, same behaviour).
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

// Blends two angles (0x0893C54C of *source and *second) with the weights *weight_a and *weight_b, bringing them within
// pi of each other, and returns 0x0893C54C of the sum.
void func_0893C6A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 weight_a = argument(ctx, 0), source = argument(ctx, 1), weight_b = argument(ctx, 2), second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}, {52u, 0x20u}});
    float a = call_float(rt, ctx, 0x0893C54Cu, {source});
    float b = call_float(rt, ctx, 0x0893C54Cu, {second});
    const float diff = a - b;
    if (float_of(0x40490FDBu) <= diff) {
        b = b + float_of(0x40C90FDBu);
    } else if (diff < float_of(0xC0490FDBu)) {
        a = a + float_of(0x40C90FDBu);
    }
    const float sum = a * float_at(rt, weight_a) + b * float_at(rt, weight_b);
    put_float(rt, frame.at(0u), sum);
    give_float(ctx, call_float(rt, ctx, 0x0893C54Cu, {frame.at(0u)}));
}

// Resets the record at word(self + 8) + 0x778 when 0x0893ECA4(self) is non-zero, and when it still is and the class byte
// [word(self + 0xC) + 0x282] is 3 fills the global tables once (n = min(halfword +0x170 + 1, 12) entries from +0x17C).
void func_0893EEC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (call(rt, ctx, 0x0893ECA4u, {self}) == 0u) return;
    const u32 record = word(rt, self + 8u) + 0x778u;
    put(rt, record, 0u);
    put_float(rt, record + 4u, 1.0f);
    put8(rt, record + 9u, 0u);
    put8(rt, record + 8u, 0u);
    if (call(rt, ctx, 0x0893ECA4u, {self}) == 0u) return;
    constexpr u32 kDone = 0x08CF2AACu;
    if (u8_at(rt, kDone) != 0u) { give(ctx, 3u); return; }
    const u32 owner = word(rt, self + 0xCu);
    if (u8_at(rt, owner + 0x282u) != 3u) { give(ctx, 3u); return; }
    const u32 table = owner + 0x170u;
    s32 count = s16_at(rt, table) + 1;
    if (count >= 13) count = 12;
    put16(rt, 0x08CDDF3Cu, static_cast<u32>(count));
    put(rt, 0x08CF2A7Cu, 0u);
    put(rt, 0x08CF2A4Cu, 0u);
    for (s32 i = 0; i < count - 1; ++i) {
        const u32 offset = static_cast<u32>(i) * 4u;
        const float speed = float_at(rt, table + 0xCu + offset);
        const float load = float_at(rt, table + 0x6Cu + offset) / float_of(0x411CCCCDu);
        float value = psp_mul(speed, float_of(0x42700000u)) / float_of(0x40C90FDBu);
        value = psp_mul(value, load);
        value = value / float_of(0x44330CCDu);
        value = psp_mul(value, float_of(0x3F3C49BAu));
        put_float(rt, 0x08CF2A50u + offset, speed);
        put_float(rt, 0x08CF2A80u + offset, value);
    }
    put8(rt, kDone, 1u);
    give(ctx, 1u);
}

// Runs 0x0894052C, 0x08940328 and 0x08940290 on (a0, a1, a2) / (a0, a1), then tail-calls 0x08940218(a0, a1, 1).
void func_089405AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), second = argument(ctx, 1), third = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0894052Cu, {self, second, third});
        call(rt, ctx, 0x08940328u, {self, second, third});
        call(rt, ctx, 0x08940290u, {self, second});
    }
    tail_call(ctx, 0x08940218u, {self, second, 1u});
}

// Resets the car at self (state = word(self + 8), setup = word(self + 0xC)): clears the flags, runs the start state
// 0x0894106C (mode 2 for modes 0 / 8), the component resets, the boost from setup + 0x1474, then tail-calls 0x08949DC4.
void func_08941510(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), mode = argument(ctx, 4);
    const u32 car = word(rt, self + 8u), setup = word(rt, self + 12u);
    {
        GuestFrame frame(ctx, 0x10u);
        put8(rt, car + 12u, 0u);
        put8(rt, car + 0x578u, 0u);
        put8(rt, car + 0x69Du, 0u);
        put8(rt, car + 0x69Eu, 0u);
        call(rt, ctx, 0x0894106Cu, {self, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), mode == 0u || mode == 8u ? 2u : 0u});
        call(rt, ctx, 0x08940BF8u, {self});
        call(rt, ctx, 0x08940BA8u, {self});
        call(rt, ctx, 0x08957B18u, {self});
        call(rt, ctx, 0x08949984u, {self, 0u});
        put_float(rt, car + 0x5BCu, 0.0f < float_at(rt, setup + 0x1470u) ? float_at(rt, setup + 0x1474u) : 0.0f);
        put8(rt, car + 0x5C0u, 0u);
        put(rt, car + 0x5B8u, 0u);
        call(rt, ctx, 0x08957148u, {self});
        call(rt, ctx, 0x089481B8u, {self});
        call(rt, ctx, 0x0895545Cu, {self});
        put8(rt, car + 13u, 0u);
        put8(rt, car + 15u, 0u);
        call(rt, ctx, 0x08945654u, {car});
        call(rt, ctx, 0x0893EEC4u, {self});
        if (u8_at(rt, setup + 82u) == 8u) call(rt, ctx, 0x08954AECu, {self});
        call(rt, ctx, 0x0895861Cu, {self});
    }
    tail_call(ctx, 0x08949DC4u, {self});
}

} // namespace st_0893B6EC
} // namespace gt::game

GT_DECOMP(0x0893C6A8u, gt::game::st_0893B6EC::func_0893C6A8, gt::ReturnKind::Float);
GT_DECOMP(0x0893EEC4u, gt::game::st_0893B6EC::func_0893EEC4, gt::ReturnKind::Word);
GT_DECOMP(0x089405ACu, gt::game::st_0893B6EC::func_089405AC, gt::ReturnKind::Word);
GT_DECOMP(0x08941510u, gt::game::st_0893B6EC::func_08941510, gt::ReturnKind::Void);
