// Structured rewrites of functions from 08AFED50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFED50 {

using namespace gt::game::structured;

namespace {

// The FPU operations with the asm's operand order: with two NaN operands the first one's payload is the result, which a
// plain `a + b` or `a * b` does not promise (the compiler may swap the operands).
static bool nan_result_r10(float a, float b, float &result) {
    if (!std::isnan(a) && !std::isnan(b)) return false;
    result = float_of(bits_of(std::isnan(a) ? a : b) | 0x00400000u);
    return true;
}
static float add_r10(float a, float b) {
    float result;
    return nan_result_r10(a, b, result) ? result : a + b;
}
static float subtract_r10(float a, float b) {
    float result;
    return nan_result_r10(a, b, result) ? result : a - b;
}
static float multiply_r10(float a, float b) {
    float result;
    return nan_result_r10(a, b, result) ? result : psp_mul(a, b);
}
// out = a * b for two quaternions stored x, y, z, w; terms are multiplied and summed in the asm's order.
static void quaternion_product_r10(Runtime &rt, u32 out, u32 a, u32 b) {
    const float ax = float_at(rt, a), ay = float_at(rt, a + 4u), az = float_at(rt, a + 8u), aw = float_at(rt, a + 0xCu);
    const float bx = float_at(rt, b), by = float_at(rt, b + 4u), bz = float_at(rt, b + 8u), bw = float_at(rt, b + 0xCu);
    float x = subtract_r10(multiply_r10(ay, bz), multiply_r10(az, by));
    x = add_r10(add_r10(x, multiply_r10(ax, bw)), multiply_r10(aw, bx));
    float y = subtract_r10(multiply_r10(az, bx), multiply_r10(ax, bz));
    y = add_r10(add_r10(y, multiply_r10(ay, bw)), multiply_r10(aw, by));
    float z = subtract_r10(multiply_r10(ax, by), multiply_r10(ay, bx));
    z = add_r10(add_r10(z, multiply_r10(az, bw)), multiply_r10(aw, bz));
    float w = subtract_r10(multiply_r10(aw, bw), multiply_r10(ax, bx));
    w = subtract_r10(subtract_r10(w, multiply_r10(ay, by)), multiply_r10(az, bz));
    put_float(rt, out + 0xCu, w);
    put_float(rt, out, x);
    put_float(rt, out + 4u, y);
    put_float(rt, out + 8u, z);
}

} // namespace

// Advances the object's motion state by `angle` (f12): returns early when the float at self->[0xD8]+0x60 is zero, otherwise
// writes the position to out_position (a2) and a normalised orientation built from four quaternion stages into
// out_quaternion (a1).
void func_08AFED50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out_quaternion = argument(ctx, 1);
    const u32 out_position = argument(ctx, 2);
    const float angle = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x260u);
    const u32 member = word(rt, self + 0xD8u);
    put(rt, frame.at(0x210u), out_quaternion);
    const float probe = float_at(rt, member + 0x60u);
    give(ctx, member);
    give_float(ctx, probe);
    if (probe == 0.0f) return;

    const float half_angle = angle * 0.5f;
    const GuestResult base_result = call_full(rt, ctx, 0x08C45E40u, {self + 0x38u}, {angle});
    const u64 base = static_cast<u64>(base_result.v1) << 32 | base_result.v0;
    put(rt, frame.at(0xD0u), static_cast<u32>(base));
    put(rt, frame.at(0xD4u), static_cast<u32>(base >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(base));
    put(rt, frame.at(0x204u), static_cast<u32>(base >> 32));
    const u64 rel = call_wide(rt, ctx, 0x08C45FCCu, {self + 0x20u, frame.at(0xD0u)});
    const u32 rel_low = static_cast<u32>(rel);
    const u32 rel_high = static_cast<u32>(rel >> 32);
    put(rt, frame.at(0xD8u), rel_low);
    put(rt, frame.at(0xDCu), rel_high);
    put(rt, frame.at(0x200u), rel_low);
    put(rt, frame.at(0x204u), rel_high);
    call(rt, ctx, 0x08C46718u, {frame.at(0x170u), rel_high, word(rt, rel_high + 4u)});
    call(rt, ctx, 0x08BAE2FCu, {out_position, word(rt, frame.at(0xD8u)), frame.at(0x170u)});

    const float dx = float_at(rt, self + 0x50u);
    const float dy = float_at(rt, self + 0x54u);
    const float dz = float_at(rt, self + 0x58u);
    put_float(rt, frame.at(0xE0u), dx);
    put_float(rt, frame.at(0xE4u), dy);
    put_float(rt, frame.at(0xE8u), dz);
    put_float(rt, frame.at(0xECu), 0.0f);
    const u64 rotated = call_wide(rt, ctx, 0x08BAC248u, {frame.at(0xE0u), self});
    put(rt, frame.at(0xC0u), static_cast<u32>(rotated));
    put(rt, frame.at(0xC4u), static_cast<u32>(rotated >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(rotated));
    put(rt, frame.at(0x204u), static_cast<u32>(rotated >> 32));
    const GuestResult first_result = call_full(rt, ctx, 0x08C45FE0u, {frame.at(0xC0u)}, {0.5f});

    const u64 first = static_cast<u64>(first_result.v1) << 32 | first_result.v0;
    put(rt, frame.at(0xC8u), static_cast<u32>(first));
    put(rt, frame.at(0xCCu), static_cast<u32>(first >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(first));
    put(rt, frame.at(0x204u), static_cast<u32>(first >> 32));
    const u32 first_high = static_cast<u32>(first >> 32);
    const u32 first_object = word(rt, first_high);
    const u32 first_data = word(rt, first_high + 4u);
    quaternion_product_r10(rt, frame.at(0x170u), first_object, first_data);
    call(rt, ctx, 0x08C466E0u, {frame.at(0xF0u), frame.at(0xC8u), frame.at(0x170u), first_high});
    const GuestResult scaled1_result = call_full(rt, ctx, 0x08C45EF0u, {frame.at(0xF0u)}, {half_angle});

    const u64 scaled1 = static_cast<u64>(scaled1_result.v1) << 32 | scaled1_result.v0;
    put(rt, frame.at(0xB0u), static_cast<u32>(scaled1));
    put(rt, frame.at(0xB4u), static_cast<u32>(scaled1 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(scaled1));
    put(rt, frame.at(0x204u), static_cast<u32>(scaled1 >> 32));
    const u64 step1 = call_wide(rt, ctx, 0x08C45FF8u, {self, frame.at(0xB0u)});
    put(rt, frame.at(0xB8u), static_cast<u32>(step1));
    put(rt, frame.at(0xBCu), static_cast<u32>(step1 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(step1));
    put(rt, frame.at(0x204u), static_cast<u32>(step1 >> 32));
    const u32 made1 = call(rt, ctx, 0x08C45DD8u, {frame.at(0xB8u)});
    put(rt, frame.at(0xCu), made1);
    call(rt, ctx, 0x08C466E0u, {frame.at(0x160u), word(rt, made1 + 4u), word(rt, word(rt, made1 + 4u) + 4u)});
    call(rt, ctx, 0x08C4669Cu, {frame.at(0x170u), word(rt, made1), frame.at(0x160u)});
    call(rt, ctx, 0x08C4677Cu, {frame.at(0x100u), frame.at(0x170u)});
    call(rt, ctx, 0x08AFE3F8u, {self, frame.at(0x1D0u), frame.at(0x100u)});
    const u64 sum1 = call_wide(rt, ctx, 0x08C45E2Cu, {frame.at(0x1D0u), self + 0x44u});
    put(rt, frame.at(0x200u), static_cast<u32>(sum1));
    put(rt, frame.at(0x204u), static_cast<u32>(sum1 >> 32));
    put(rt, frame.at(0xA8u), static_cast<u32>(sum1));
    put(rt, frame.at(0xACu), static_cast<u32>(sum1 >> 32));
    call(rt, ctx, 0x08C468E4u, {frame.at(0x170u), static_cast<u32>(sum1), static_cast<u32>(sum1 >> 32)});

    put_float(rt, frame.at(0xE0u), float_at(rt, frame.at(0x170u)));
    put_float(rt, frame.at(0xE4u), float_at(rt, frame.at(0x174u)));
    put_float(rt, frame.at(0xE8u), float_at(rt, frame.at(0x178u)));
    const u64 rotated2 = call_wide(rt, ctx, 0x08BAC248u, {frame.at(0xE0u), frame.at(0x100u)});
    put(rt, frame.at(0x98u), static_cast<u32>(rotated2));
    put(rt, frame.at(0x9Cu), static_cast<u32>(rotated2 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(rotated2));
    put(rt, frame.at(0x204u), static_cast<u32>(rotated2 >> 32));
    const GuestResult second_result = call_full(rt, ctx, 0x08C45FE0u, {frame.at(0x98u)}, {0.5f});

    const u64 second = static_cast<u64>(second_result.v1) << 32 | second_result.v0;
    put(rt, frame.at(0xA0u), static_cast<u32>(second));
    put(rt, frame.at(0xA4u), static_cast<u32>(second >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(second));
    put(rt, frame.at(0x204u), static_cast<u32>(second >> 32));
    const u32 second_high = static_cast<u32>(second >> 32);
    quaternion_product_r10(rt, frame.at(0x160u), word(rt, second_high), word(rt, second_high + 4u));
    call(rt, ctx, 0x08C466E0u, {frame.at(0x110u), frame.at(0xA0u), frame.at(0x160u), second_high});
    const GuestResult scaled2_result = call_full(rt, ctx, 0x08C45EF0u, {frame.at(0x110u)}, {half_angle});

    const u64 scaled2 = static_cast<u64>(scaled2_result.v1) << 32 | scaled2_result.v0;
    put(rt, frame.at(0x88u), static_cast<u32>(scaled2));
    put(rt, frame.at(0x8Cu), static_cast<u32>(scaled2 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(scaled2));
    put(rt, frame.at(0x204u), static_cast<u32>(scaled2 >> 32));
    const u64 step2 = call_wide(rt, ctx, 0x08C45FF8u, {self, frame.at(0x88u)});
    put(rt, frame.at(0x90u), static_cast<u32>(step2));
    put(rt, frame.at(0x94u), static_cast<u32>(step2 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(step2));
    put(rt, frame.at(0x204u), static_cast<u32>(step2 >> 32));
    const u32 made2 = call(rt, ctx, 0x08C45DD8u, {frame.at(0x90u)});
    put(rt, frame.at(8u), made2);
    call(rt, ctx, 0x08C466E0u, {frame.at(0x170u), word(rt, made2 + 4u), word(rt, word(rt, made2 + 4u) + 4u)});
    call(rt, ctx, 0x08C4669Cu, {frame.at(0x160u), word(rt, made2), frame.at(0x170u)});
    call(rt, ctx, 0x08C4677Cu, {frame.at(0x120u), frame.at(0x160u)});
    call(rt, ctx, 0x08AFE3F8u, {self, frame.at(0x1D0u), frame.at(0x120u)});
    const u64 sum2 = call_wide(rt, ctx, 0x08C45E2Cu, {frame.at(0x1D0u), self + 0x44u});
    put(rt, frame.at(0x200u), static_cast<u32>(sum2));
    put(rt, frame.at(0x204u), static_cast<u32>(sum2 >> 32));
    put(rt, frame.at(0x80u), static_cast<u32>(sum2));
    put(rt, frame.at(0x84u), static_cast<u32>(sum2 >> 32));
    call(rt, ctx, 0x08C468E4u, {frame.at(0x170u), static_cast<u32>(sum2), static_cast<u32>(sum2 >> 32)});

    put_float(rt, frame.at(0xE0u), float_at(rt, frame.at(0x170u)));
    put_float(rt, frame.at(0xE4u), float_at(rt, frame.at(0x174u)));
    put_float(rt, frame.at(0xE8u), float_at(rt, frame.at(0x178u)));
    const u64 rotated3 = call_wide(rt, ctx, 0x08BAC248u, {frame.at(0xE0u), frame.at(0x120u)});
    put(rt, frame.at(0x70u), static_cast<u32>(rotated3));
    put(rt, frame.at(0x74u), static_cast<u32>(rotated3 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(rotated3));
    put(rt, frame.at(0x204u), static_cast<u32>(rotated3 >> 32));
    const GuestResult third_result = call_full(rt, ctx, 0x08C45FE0u, {frame.at(0x70u)}, {0.5f});

    const u64 third = static_cast<u64>(third_result.v1) << 32 | third_result.v0;
    put(rt, frame.at(0x78u), static_cast<u32>(third));
    put(rt, frame.at(0x7Cu), static_cast<u32>(third >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(third));
    put(rt, frame.at(0x204u), static_cast<u32>(third >> 32));
    const u32 third_high = static_cast<u32>(third >> 32);
    quaternion_product_r10(rt, frame.at(0x170u), word(rt, third_high), word(rt, third_high + 4u));
    call(rt, ctx, 0x08C466E0u, {frame.at(0x130u), frame.at(0x78u), frame.at(0x170u), third_high});
    const GuestResult scaled3_result = call_full(rt, ctx, 0x08C45EF0u, {frame.at(0x130u)}, {angle});

    const u64 scaled3 = static_cast<u64>(scaled3_result.v1) << 32 | scaled3_result.v0;
    put(rt, frame.at(0x60u), static_cast<u32>(scaled3));
    put(rt, frame.at(0x64u), static_cast<u32>(scaled3 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(scaled3));
    put(rt, frame.at(0x204u), static_cast<u32>(scaled3 >> 32));
    const u64 step3 = call_wide(rt, ctx, 0x08C45FF8u, {self, frame.at(0x60u)});
    put(rt, frame.at(0x68u), static_cast<u32>(step3));
    put(rt, frame.at(0x6Cu), static_cast<u32>(step3 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(step3));
    put(rt, frame.at(0x204u), static_cast<u32>(step3 >> 32));
    const u32 made3 = call(rt, ctx, 0x08C45DD8u, {frame.at(0x68u)});
    put(rt, frame.at(4u), made3);
    call(rt, ctx, 0x08C466E0u, {frame.at(0x160u), word(rt, made3 + 4u), word(rt, word(rt, made3 + 4u) + 4u)});
    call(rt, ctx, 0x08C4669Cu, {frame.at(0x170u), word(rt, made3), frame.at(0x160u)});
    call(rt, ctx, 0x08C4677Cu, {frame.at(0x140u), frame.at(0x170u)});
    call(rt, ctx, 0x08AFE3F8u, {self, frame.at(0x1D0u), frame.at(0x140u)});
    const u64 sum3 = call_wide(rt, ctx, 0x08C45E2Cu, {frame.at(0x1D0u), self + 0x44u});
    put(rt, frame.at(0x200u), static_cast<u32>(sum3));
    put(rt, frame.at(0x204u), static_cast<u32>(sum3 >> 32));
    put(rt, frame.at(0x58u), static_cast<u32>(sum3));
    put(rt, frame.at(0x5Cu), static_cast<u32>(sum3 >> 32));
    call(rt, ctx, 0x08C468E4u, {frame.at(0x170u), static_cast<u32>(sum3), static_cast<u32>(sum3 >> 32)});

    put_float(rt, frame.at(0xE0u), float_at(rt, frame.at(0x170u)));
    put_float(rt, frame.at(0xE4u), float_at(rt, frame.at(0x174u)));
    put_float(rt, frame.at(0xE8u), float_at(rt, frame.at(0x178u)));
    const u64 rotated4 = call_wide(rt, ctx, 0x08BAC248u, {frame.at(0xE0u), frame.at(0x140u)});
    put(rt, frame.at(0x48u), static_cast<u32>(rotated4));
    put(rt, frame.at(0x4Cu), static_cast<u32>(rotated4 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(rotated4));
    put(rt, frame.at(0x204u), static_cast<u32>(rotated4 >> 32));
    const GuestResult fourth_result = call_full(rt, ctx, 0x08C45FE0u, {frame.at(0x48u)}, {0.5f});

    const u64 fourth = static_cast<u64>(fourth_result.v1) << 32 | fourth_result.v0;
    put(rt, frame.at(0x50u), static_cast<u32>(fourth));
    put(rt, frame.at(0x54u), static_cast<u32>(fourth >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(fourth));
    put(rt, frame.at(0x204u), static_cast<u32>(fourth >> 32));
    const u32 fourth_high = static_cast<u32>(fourth >> 32);
    quaternion_product_r10(rt, frame.at(0x160u), word(rt, fourth_high), word(rt, fourth_high + 4u));
    call(rt, ctx, 0x08C466E0u, {frame.at(0x150u), frame.at(0x50u), frame.at(0x160u), fourth_high});
    const GuestResult scaled4_result = call_full(rt, ctx, 0x08C45EF0u, {frame.at(0x110u)}, {2.0f});

    const u64 scaled4 = static_cast<u64>(scaled4_result.v1) << 32 | scaled4_result.v0;
    put(rt, frame.at(0x18u), static_cast<u32>(scaled4));
    put(rt, frame.at(0x1Cu), static_cast<u32>(scaled4 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(scaled4));
    put(rt, frame.at(0x204u), static_cast<u32>(scaled4 >> 32));
    const u64 step4 = call_wide(rt, ctx, 0x08C45FF8u, {frame.at(0xF0u), frame.at(0x18u)});
    put(rt, frame.at(0x20u), static_cast<u32>(step4));
    put(rt, frame.at(0x24u), static_cast<u32>(step4 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(step4));
    put(rt, frame.at(0x204u), static_cast<u32>(step4 >> 32));
    const GuestResult scaled5_result = call_full(rt, ctx, 0x08C45EF0u, {frame.at(0x130u)}, {2.0f});

    const u64 scaled5 = static_cast<u64>(scaled5_result.v1) << 32 | scaled5_result.v0;
    put(rt, frame.at(0x10u), static_cast<u32>(scaled5));
    put(rt, frame.at(0x14u), static_cast<u32>(scaled5 >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(scaled5));
    put(rt, frame.at(0x204u), static_cast<u32>(scaled5 >> 32));
    const u64 combined = call_wide(rt, ctx, 0x08C4600Cu, {frame.at(0x20u), frame.at(0x10u)});
    put(rt, frame.at(0x28u), static_cast<u32>(combined));
    put(rt, frame.at(0x2Cu), static_cast<u32>(combined >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(combined));
    put(rt, frame.at(0x204u), static_cast<u32>(combined >> 32));
    const u64 oriented = call_wide(rt, ctx, 0x08C45EDCu, {frame.at(0x28u), frame.at(0x150u)});
    put(rt, frame.at(0x30u), static_cast<u32>(oriented));
    put(rt, frame.at(0x34u), static_cast<u32>(oriented >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(oriented));
    put(rt, frame.at(0x204u), static_cast<u32>(oriented >> 32));
    const GuestResult weighted_result = call_full(rt, ctx, 0x08C45DE0u, {frame.at(0x30u)}, {angle * float_of(0x3E2AAAABu)});

    const u64 weighted = static_cast<u64>(weighted_result.v1) << 32 | weighted_result.v0;
    put(rt, frame.at(0x38u), static_cast<u32>(weighted));
    put(rt, frame.at(0x3Cu), static_cast<u32>(weighted >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(weighted));
    put(rt, frame.at(0x204u), static_cast<u32>(weighted >> 32));
    const u64 normal = call_wide(rt, ctx, 0x08C45EC8u, {self, frame.at(0x38u)});
    put(rt, frame.at(0x40u), static_cast<u32>(normal));
    put(rt, frame.at(0x44u), static_cast<u32>(normal >> 32));
    put(rt, frame.at(0x200u), static_cast<u32>(normal));
    put(rt, frame.at(0x204u), static_cast<u32>(normal >> 32));
    const u32 made = call(rt, ctx, 0x08C45DF8u, {frame.at(0x40u)});
    put(rt, frame.at(0u), made);

    const u32 level1 = word(rt, made + 4u);
    const u32 level2 = word(rt, level1 + 4u);
    const u32 level3 = word(rt, level2);
    const u32 level4 = word(rt, level3);
    call(rt, ctx, 0x08C466E0u, {frame.at(0x1C0u), word(rt, level4 + 4u), word(rt, word(rt, level4 + 4u) + 4u)});
    call(rt, ctx, 0x08C4669Cu, {frame.at(0x1A0u), word(rt, level4), frame.at(0x1C0u)});
    call(rt, ctx, 0x08C466E0u, {frame.at(0x1B0u), word(rt, level3 + 4u), word(rt, word(rt, level3 + 4u) + 4u)});
    call(rt, ctx, 0x08C4669Cu, {frame.at(0x190u), frame.at(0x1A0u), frame.at(0x1B0u)});
    call(rt, ctx, 0x08C4669Cu, {frame.at(0x180u), frame.at(0x190u), word(rt, level2 + 4u)});
    call(rt, ctx, 0x08C466E0u, {frame.at(0x170u), level1, frame.at(0x180u)});
    call(rt, ctx, 0x08C4669Cu, {frame.at(0x160u), word(rt, made), frame.at(0x170u)});
    call(rt, ctx, 0x08C4677Cu, {word(rt, frame.at(0x210u)), frame.at(0x160u)});
}

} // namespace st_08AFED50
} // namespace gt::game

GT_DECOMP(0x08AFED50u, gt::game::st_08AFED50::func_08AFED50, gt::ReturnKind::Word);
