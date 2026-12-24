// Structured rewrites of functions from 089396F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089396F8 {

using namespace gt::game::structured;

// Writes the setup record's derived values: *flag = word 0x08D6950C; *a = 50 or (flag clear) 80 times a level 2..4 from
// the +0xC record's float +0x1360; *b = 100 * byte +0x140C; *c = 1000 * byte +0x140D; returns *c.
void func_0893C320(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = word(rt, argument(ctx, 0) + 0xCu);
    const u32 flag = word(rt, 0x08D6950Cu);
    put(rt, argument(ctx, 1), flag);
    const float scaled = psp_mul(float_at(rt, record + 4960u), float_of(0x3F8CCCCDu)) / float_of(0x41B1C71Du);
    s32 level = trunc_word(scaled) + 1;
    if (level >= 4) level = 4;
    if (level < 2) level = 2;
    put(rt, argument(ctx, 2), flag != 0u ? static_cast<u32>(level) * 50u : static_cast<u32>(level) * 80u);
    put(rt, argument(ctx, 3), u8_at(rt, record + 5132u) * 100u);
    const u32 value = u8_at(rt, record + 5133u) * 1000u;
    put(rt, argument(ctx, 4), value);
    give(ctx, value);
}

// Fills a 12-byte transform from 0x0893C780(self, 0): the record's +0x10, +0x18 + 0.5 and -(+0x14) (record = word(self + 8)).
void func_0893E0A4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}});
    const u32 record = word(rt, argument(ctx, 0) + 8u);
    const u32 buffer = call(rt, ctx, 0x0893C780u, {argument(ctx, 0), 0u});
    put_float(rt, buffer, float_at(rt, record + 0x10u));
    put_float(rt, buffer + 8u, -float_at(rt, record + 0x14u));
    put_float(rt, buffer + 4u, float_at(rt, record + 0x18u) + float_of(0x3F000000u));
}

// a0, a1, a2 are three float outputs; f12 = c, f13 = a, f14 = d, f15 = b. Zeroes the outputs, then when a, b, c, d are non-zero,
// d > c, b > a, A = a*d - b*c > 0 and N = d*a*a - c*b*b <= 0 writes a2 = H(q), a0 = -(p*p)/q and a1 = -H(q)*H(p*p/q)
// with p = N/(2A), q = a*b*(b-a)/A and H = 0x08B49D7C (f12 in, f0 out).
void func_08941784(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 out0 = argument(ctx, 0);
    const u32 out1 = argument(ctx, 1);
    const u32 out2 = argument(ctx, 2);
    const float c = float_argument(ctx, 0);
    const float a = float_argument(ctx, 1);
    const float d = float_argument(ctx, 2);
    const float b = float_argument(ctx, 3);
    put_float(rt, out2, 0.0f);
    put_float(rt, out1, 0.0f);
    put_float(rt, out0, 0.0f);
    if (a == 0.0f || b == 0.0f || c == 0.0f || d == 0.0f) return;
    if (d <= c) return;
    const float determinant = a * d - b * c;
    if (b <= a) return;
    if (determinant <= 0.0f) return;
    const float numerator = d * (a * a) - c * (b * b);
    if (0.0f < numerator) return;
    const float twice = determinant + determinant;
    const float p = numerator / twice;
    const float q = (a * b) * (b - a) / determinant;
    const float p2 = p * p;
    const float h_q = call_float(rt, ctx, 0x08B49D7Cu, {}, {q});
    put_float(rt, out2, h_q);
    const float first_out = (-p2) / q;
    put_float(rt, out0, first_out);
    const float second = call_float(rt, ctx, 0x08B49D7Cu, {}, {-first_out});
    put_float(rt, out1, (-h_q) * second);
}

// Fills ten floats at 0x08CF2AB0 with i * 0.01f for i = 5, 10, ..., 45 and 1.0f for 50.
void func_08944304(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 table = 0x08CF2AB0u;
    u32 i = 5u;
    do {
        const float as_float = static_cast<float>(static_cast<s32>(i));
        const bool below = static_cast<s32>(i) < 50;
        const float value = below ? as_float * float_of(0x3C23D70Au) : 1.0f;
        put_float(rt, table + (i - 5u) / 5u * 4u, value);
        i += 5u;
    } while (i != 0x37u);
    give(ctx, static_cast<u32>(s32_at(rt, table + 0x28u)));
    give_float(ctx, float_at(rt, table + 0x28u));
}

} // namespace st_089396F8
} // namespace gt::game

GT_DECOMP(0x0893C320u, gt::game::st_089396F8::func_0893C320, gt::ReturnKind::Word);
GT_DECOMP(0x0893E0A4u, gt::game::st_089396F8::func_0893E0A4, gt::ReturnKind::Word);
GT_DECOMP(0x08941784u, gt::game::st_089396F8::func_08941784, gt::ReturnKind::Word);
GT_DECOMP(0x08944304u, gt::game::st_089396F8::func_08944304, gt::ReturnKind::Word);
