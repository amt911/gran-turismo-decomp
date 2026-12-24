// Structured rewrites of functions from 08941784 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08941784_r523 {

using namespace gt::game::structured;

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
    if (a == 0.0f) {
        put_float(rt, out0, 0.0f);
        return;
    }
    put_float(rt, out0, 0.0f);
    if (b == 0.0f || c == 0.0f || d == 0.0f) return;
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

// Weighted sum of squares over `count` (byte at a0 + 0x149D) floats: sum of weight[i] * (x[i]^2 + y[i]^2), x = a1, y = a2,
// weight = a3. Returns (f13 - sum) * f12 + sum.
void func_089424EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 count = u8_at(rt, argument(ctx, 0) + 0x149Du);
    const u32 xs = argument(ctx, 1), ys = argument(ctx, 2), weights = argument(ctx, 3);
    const float scale = float_argument(ctx, 0), target = float_argument(ctx, 1);
    float sum = 0.0f;
    for (u32 index = 0u; index < count; ++index) {
        const float x = float_at(rt, xs + index * 4u);
        const float y = float_at(rt, ys + index * 4u);
        const float weight = float_at(rt, weights + index * 4u);
        sum = sum + weight * (x * x + y * y);
    }
    give_float(ctx, (target - sum) * scale + sum);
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

// min(1, throttle(+0x534) / (s / (c + (s + c)))) of the car's constants block (argument 0 is the car), where
// s = (+0x57C + +0x580) * (s16 at +0x58E) * 0x38DBC304 and c is the float at 0x08CF2EA4.
void func_08947AD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 constants = word(rt, argument(ctx, 0) + 8u);
    const float revs = static_cast<float>(s16_at(rt, constants + 0x58Eu));
    const float sum = float_at(rt, constants + 0x57Cu) + float_at(rt, constants + 0x580u);
    const float c = float_at(rt, 0x08CF2EA4u);
    const float scaled = psp_mul(psp_mul(sum, revs), float_of(0x38DBC304u));
    const float denominator = c + (scaled + c);
    float ratio = float_at(rt, constants + 0x534u) / (scaled / denominator);
    if (1.0f < ratio) ratio = 1.0f;
    give_float(ctx, ratio);
    give(ctx, 0x08CF0000u);  // the high half left by `lui $v0, 0x1` (relocated 0x08CF0000)
}

// A ratio in [0, 1] for the record at object+8, from its loads (+0x57C, +0x580, +0x6AC), its signed value at +0x6C4, the table
// entry of object+0xC picked by the flag byte +0x5F8, and the float argument. 1.0 when the loads do not add up to more than zero.
void func_0894F514(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = word(rt, object + 8u);
    const u32 table = word(rt, object + 0xCu);
    const u32 side = u8_at(rt, record + 0x5F8u);
    const float threshold = float_argument(ctx, 0) + float_of(0x3E0E38E4u);
    const u32 entry_address = side * 4u + table;  // the addu in the bnez delay slot leaves v0 as this
    float signed_value = float_at(rt, record + 0x6C4u);
    if (side == 0u) signed_value = -signed_value;
    const float rear = float_at(rt, record + 0x580u);
    const float front = float_at(rt, record + 0x57Cu);
    const float total = front + rear;
    const float excess = signed_value - threshold;
    if (total <= 0.0f) {
        give_float(ctx, 1.0f);
        give(ctx, entry_address);
        return;
    }
    const float entry = float_at(rt, entry_address + 0x2F0u);
    const float base = float_at(rt, record + 0x6ACu);
    float ratio = (base + rear * entry) / (total * entry) + excess / float_of(0xBFB1C71Du);
    if (1.0f < ratio) {
        ratio = 1.0f;
    } else if (ratio < 0.0f) {
        ratio = 0.0f;
    }
    give_float(ctx, ratio);
    give(ctx, entry_address);
}

// Maps an extent through the config gain curve: table 0x08CF2F54, the offset of the low knot, the offset of the high knot.
static float gain_curve_r523(Runtime &rt, float extent, u32 low_offset, u32 high_offset) {
    constexpr u32 table = 0x08CF2F54u;
    const float low = float_at(rt, table + low_offset);
    if (!(low < extent)) return 0.0f;
    const float high = float_at(rt, table + high_offset);
    if (high < extent) return 1.0f;
    const float t = (extent - low) / (high - low);
    if (word(rt, table + 0xCu) == 0u) {
        const float linear = t + 1.0f;
        return 2.0f < linear ? 2.0f : linear;  // NaN keeps the sum
    }
    const float curved = 1.0f - t;
    return curved < 0.0f ? 0.0f : curved;  // NaN keeps the 1 - t
}

} // namespace st_08941784_r523
} // namespace gt::game

GT_DECOMP(0x08941784u, gt::game::st_08941784_r523::func_08941784, gt::ReturnKind::Word);
GT_DECOMP(0x089424ECu, gt::game::st_08941784_r523::func_089424EC, gt::ReturnKind::Float);
GT_DECOMP(0x08944304u, gt::game::st_08941784_r523::func_08944304, gt::ReturnKind::Word);
GT_DECOMP(0x08947AD8u, gt::game::st_08941784_r523::func_08947AD8, gt::ReturnKind::Float);
GT_DECOMP(0x0894F514u, gt::game::st_08941784_r523::func_0894F514, gt::ReturnKind::Float);
