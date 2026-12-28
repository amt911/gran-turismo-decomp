// Structured rewrites of functions from 08AFED50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_08AFED50
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AFED50;

// Advances the object's motion state by `angle` (f12): returns early when the float at self->[0xD8]+0x60 is zero, otherwise
// writes the position to out_position (a2) and a normalised orientation built from four quaternion stages into
// out_quaternion (a1).
GT_FUNCTION(0x08AFED50u, func_08AFED50, Void, (Game &game, Ptr<Object_08AFD67C> self, Ptr<Object_08AFD67C> out_quaternion, Ptr<float> out_position, float angle)) {
    Frame frame(game, 0x260u);
    const Ptr<Object_08B00484_1> member = self->fD8;
    put(game, frame.at(0x210u), out_quaternion);
    const float probe = member->f60;
    if (probe == 0.0f) return;

    const float half_angle = angle * 0.5f;
    const u64 base_result = func_08C45E40(game, self + 0x38u, angle);
    const u64 base = static_cast<u64>(static_cast<u32>(base_result >> 32)) << 32 | static_cast<u32>(base_result);
    put(game, frame.at(0xD0u), static_cast<u32>(base));
    put(game, frame.at(0xD4u), static_cast<u32>(base >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(base));
    put(game, frame.at(0x204u), static_cast<u32>(base >> 32));
    const u64 rel = func_08C45FCC(game, address_of(self->f20), frame.at(0xD0u));
    const u32 rel_low = static_cast<u32>(rel);
    const Ptr<Object_08AFED50_rel_high> rel_high = static_cast<u32>(rel >> 32);
    put(game, frame.at(0xD8u), rel_low);
    put(game, frame.at(0xDCu), rel_high);
    put(game, frame.at(0x200u), rel_low);
    put(game, frame.at(0x204u), rel_high);
    func_08C46718(game, frame.at(0x170u), address_of(rel_high->f0), rel_high->f4);
    func_08BAE2FC(game, out_position, word(game, frame.at(0xD8u)), frame.at(0x170u));

    const float dx = self->f50;
    const float dy = self->f54;
    const float dz = self->f58;
    put_float(game, frame.at(0xE0u), dx);
    put_float(game, frame.at(0xE4u), dy);
    put_float(game, frame.at(0xE8u), dz);
    put_float(game, frame.at(0xECu), 0.0f);
    const u64 rotated = func_08BAC248(game, frame.at(0xE0u), self);
    put(game, frame.at(0xC0u), static_cast<u32>(rotated));
    put(game, frame.at(0xC4u), static_cast<u32>(rotated >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(rotated));
    put(game, frame.at(0x204u), static_cast<u32>(rotated >> 32));
    const u64 first_result = func_08C45FE0(game, frame.at(0xC0u), 0.5f);

    const u64 first = static_cast<u64>(static_cast<u32>(first_result >> 32)) << 32 | static_cast<u32>(first_result);
    put(game, frame.at(0xC8u), static_cast<u32>(first));
    put(game, frame.at(0xCCu), static_cast<u32>(first >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(first));
    put(game, frame.at(0x204u), static_cast<u32>(first >> 32));
    const Ptr<Object_08AFED50_first_high> first_high = static_cast<u32>(first >> 32);
    const u32 first_object = first_high->f0;
    const u32 first_data = first_high->f4;
    quaternion_product_r10(game, frame.at(0x170u), first_object, first_data);
    func_08C466E0(game, frame.at(0xF0u), frame.at(0xC8u), frame.at(0x170u));
    const u64 scaled1_result = func_08C45EF0(game, frame.at(0xF0u), half_angle);

    const u64 scaled1 = static_cast<u64>(static_cast<u32>(scaled1_result >> 32)) << 32 | static_cast<u32>(scaled1_result);
    put(game, frame.at(0xB0u), static_cast<u32>(scaled1));
    put(game, frame.at(0xB4u), static_cast<u32>(scaled1 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(scaled1));
    put(game, frame.at(0x204u), static_cast<u32>(scaled1 >> 32));
    const u64 step1 = func_08C45FF8(game, self, frame.at(0xB0u));
    put(game, frame.at(0xB8u), static_cast<u32>(step1));
    put(game, frame.at(0xBCu), static_cast<u32>(step1 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(step1));
    put(game, frame.at(0x204u), static_cast<u32>(step1 >> 32));
    const Ptr<Object_08AFED50_made1> made1 = func_08C45DD8(game, frame.at(0xB8u));
    put(game, frame.at(0xCu), made1);
    func_08C466E0(game, frame.at(0x160u), address_of(made1->f4->f0), made1->f4->f4);
    func_08C4669C(game, frame.at(0x170u), made1->f0, frame.at(0x160u));
    func_08C4677C(game, frame.at(0x100u), frame.at(0x170u));
    func_08AFE3F8(game, self, frame.at(0x1D0u), frame.at(0x100u));
    const u64 sum1 = func_08C45E2C(game, frame.at(0x1D0u), self + 0x44u);
    put(game, frame.at(0x200u), static_cast<u32>(sum1));
    put(game, frame.at(0x204u), static_cast<u32>(sum1 >> 32));
    put(game, frame.at(0xA8u), static_cast<u32>(sum1));
    put(game, frame.at(0xACu), static_cast<u32>(sum1 >> 32));
    func_08C468E4(game, frame.at(0x170u), static_cast<u32>(sum1), static_cast<u32>(sum1 >> 32));

    put_float(game, frame.at(0xE0u), float_at(game, frame.at(0x170u)));
    put_float(game, frame.at(0xE4u), float_at(game, frame.at(0x174u)));
    put_float(game, frame.at(0xE8u), float_at(game, frame.at(0x178u)));
    const u64 rotated2 = func_08BAC248(game, frame.at(0xE0u), frame.at(0x100u));
    put(game, frame.at(0x98u), static_cast<u32>(rotated2));
    put(game, frame.at(0x9Cu), static_cast<u32>(rotated2 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(rotated2));
    put(game, frame.at(0x204u), static_cast<u32>(rotated2 >> 32));
    const u64 second_result = func_08C45FE0(game, frame.at(0x98u), 0.5f);

    const u64 second = static_cast<u64>(static_cast<u32>(second_result >> 32)) << 32 | static_cast<u32>(second_result);
    put(game, frame.at(0xA0u), static_cast<u32>(second));
    put(game, frame.at(0xA4u), static_cast<u32>(second >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(second));
    put(game, frame.at(0x204u), static_cast<u32>(second >> 32));
    const Ptr<Object_08AFED50_second_high> second_high = static_cast<u32>(second >> 32);
    quaternion_product_r10(game, frame.at(0x160u), second_high->f0, second_high->f4);
    func_08C466E0(game, frame.at(0x110u), frame.at(0xA0u), frame.at(0x160u));
    const u64 scaled2_result = func_08C45EF0(game, frame.at(0x110u), half_angle);

    const u64 scaled2 = static_cast<u64>(static_cast<u32>(scaled2_result >> 32)) << 32 | static_cast<u32>(scaled2_result);
    put(game, frame.at(0x88u), static_cast<u32>(scaled2));
    put(game, frame.at(0x8Cu), static_cast<u32>(scaled2 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(scaled2));
    put(game, frame.at(0x204u), static_cast<u32>(scaled2 >> 32));
    const u64 step2 = func_08C45FF8(game, self, frame.at(0x88u));
    put(game, frame.at(0x90u), static_cast<u32>(step2));
    put(game, frame.at(0x94u), static_cast<u32>(step2 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(step2));
    put(game, frame.at(0x204u), static_cast<u32>(step2 >> 32));
    const Ptr<Object_08AFED50_made2> made2 = func_08C45DD8(game, frame.at(0x90u));
    put(game, frame.at(8u), made2);
    func_08C466E0(game, frame.at(0x170u), address_of(made2->f4->f0), made2->f4->f4);
    func_08C4669C(game, frame.at(0x160u), made2->f0, frame.at(0x170u));
    func_08C4677C(game, frame.at(0x120u), frame.at(0x160u));
    func_08AFE3F8(game, self, frame.at(0x1D0u), frame.at(0x120u));
    const u64 sum2 = func_08C45E2C(game, frame.at(0x1D0u), self + 0x44u);
    put(game, frame.at(0x200u), static_cast<u32>(sum2));
    put(game, frame.at(0x204u), static_cast<u32>(sum2 >> 32));
    put(game, frame.at(0x80u), static_cast<u32>(sum2));
    put(game, frame.at(0x84u), static_cast<u32>(sum2 >> 32));
    func_08C468E4(game, frame.at(0x170u), static_cast<u32>(sum2), static_cast<u32>(sum2 >> 32));

    put_float(game, frame.at(0xE0u), float_at(game, frame.at(0x170u)));
    put_float(game, frame.at(0xE4u), float_at(game, frame.at(0x174u)));
    put_float(game, frame.at(0xE8u), float_at(game, frame.at(0x178u)));
    const u64 rotated3 = func_08BAC248(game, frame.at(0xE0u), frame.at(0x120u));
    put(game, frame.at(0x70u), static_cast<u32>(rotated3));
    put(game, frame.at(0x74u), static_cast<u32>(rotated3 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(rotated3));
    put(game, frame.at(0x204u), static_cast<u32>(rotated3 >> 32));
    const u64 third_result = func_08C45FE0(game, frame.at(0x70u), 0.5f);

    const u64 third = static_cast<u64>(static_cast<u32>(third_result >> 32)) << 32 | static_cast<u32>(third_result);
    put(game, frame.at(0x78u), static_cast<u32>(third));
    put(game, frame.at(0x7Cu), static_cast<u32>(third >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(third));
    put(game, frame.at(0x204u), static_cast<u32>(third >> 32));
    const Ptr<Object_08AFED50_third_high> third_high = static_cast<u32>(third >> 32);
    quaternion_product_r10(game, frame.at(0x170u), third_high->f0, third_high->f4);
    func_08C466E0(game, frame.at(0x130u), frame.at(0x78u), frame.at(0x170u));
    const u64 scaled3_result = func_08C45EF0(game, frame.at(0x130u), angle);

    const u64 scaled3 = static_cast<u64>(static_cast<u32>(scaled3_result >> 32)) << 32 | static_cast<u32>(scaled3_result);
    put(game, frame.at(0x60u), static_cast<u32>(scaled3));
    put(game, frame.at(0x64u), static_cast<u32>(scaled3 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(scaled3));
    put(game, frame.at(0x204u), static_cast<u32>(scaled3 >> 32));
    const u64 step3 = func_08C45FF8(game, self, frame.at(0x60u));
    put(game, frame.at(0x68u), static_cast<u32>(step3));
    put(game, frame.at(0x6Cu), static_cast<u32>(step3 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(step3));
    put(game, frame.at(0x204u), static_cast<u32>(step3 >> 32));
    const Ptr<Object_08AFED50_made3> made3 = func_08C45DD8(game, frame.at(0x68u));
    put(game, frame.at(4u), made3);
    func_08C466E0(game, frame.at(0x160u), address_of(made3->f4->f0), made3->f4->f4);
    func_08C4669C(game, frame.at(0x170u), made3->f0, frame.at(0x160u));
    func_08C4677C(game, frame.at(0x140u), frame.at(0x170u));
    func_08AFE3F8(game, self, frame.at(0x1D0u), frame.at(0x140u));
    const u64 sum3 = func_08C45E2C(game, frame.at(0x1D0u), self + 0x44u);
    put(game, frame.at(0x200u), static_cast<u32>(sum3));
    put(game, frame.at(0x204u), static_cast<u32>(sum3 >> 32));
    put(game, frame.at(0x58u), static_cast<u32>(sum3));
    put(game, frame.at(0x5Cu), static_cast<u32>(sum3 >> 32));
    func_08C468E4(game, frame.at(0x170u), static_cast<u32>(sum3), static_cast<u32>(sum3 >> 32));

    put_float(game, frame.at(0xE0u), float_at(game, frame.at(0x170u)));
    put_float(game, frame.at(0xE4u), float_at(game, frame.at(0x174u)));
    put_float(game, frame.at(0xE8u), float_at(game, frame.at(0x178u)));
    const u64 rotated4 = func_08BAC248(game, frame.at(0xE0u), frame.at(0x140u));
    put(game, frame.at(0x48u), static_cast<u32>(rotated4));
    put(game, frame.at(0x4Cu), static_cast<u32>(rotated4 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(rotated4));
    put(game, frame.at(0x204u), static_cast<u32>(rotated4 >> 32));
    const u64 fourth_result = func_08C45FE0(game, frame.at(0x48u), 0.5f);

    const u64 fourth = static_cast<u64>(static_cast<u32>(fourth_result >> 32)) << 32 | static_cast<u32>(fourth_result);
    put(game, frame.at(0x50u), static_cast<u32>(fourth));
    put(game, frame.at(0x54u), static_cast<u32>(fourth >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(fourth));
    put(game, frame.at(0x204u), static_cast<u32>(fourth >> 32));
    const Ptr<Object_08AFED50_fourth_high> fourth_high = static_cast<u32>(fourth >> 32);
    quaternion_product_r10(game, frame.at(0x160u), fourth_high->f0, fourth_high->f4);
    func_08C466E0(game, frame.at(0x150u), frame.at(0x50u), frame.at(0x160u));
    const u64 scaled4_result = func_08C45EF0(game, frame.at(0x110u), 2.0f);

    const u64 scaled4 = static_cast<u64>(static_cast<u32>(scaled4_result >> 32)) << 32 | static_cast<u32>(scaled4_result);
    put(game, frame.at(0x18u), static_cast<u32>(scaled4));
    put(game, frame.at(0x1Cu), static_cast<u32>(scaled4 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(scaled4));
    put(game, frame.at(0x204u), static_cast<u32>(scaled4 >> 32));
    const u64 step4 = func_08C45FF8(game, frame.at(0xF0u), frame.at(0x18u));
    put(game, frame.at(0x20u), static_cast<u32>(step4));
    put(game, frame.at(0x24u), static_cast<u32>(step4 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(step4));
    put(game, frame.at(0x204u), static_cast<u32>(step4 >> 32));
    const u64 scaled5_result = func_08C45EF0(game, frame.at(0x130u), 2.0f);

    const u64 scaled5 = static_cast<u64>(static_cast<u32>(scaled5_result >> 32)) << 32 | static_cast<u32>(scaled5_result);
    put(game, frame.at(0x10u), static_cast<u32>(scaled5));
    put(game, frame.at(0x14u), static_cast<u32>(scaled5 >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(scaled5));
    put(game, frame.at(0x204u), static_cast<u32>(scaled5 >> 32));
    const u64 combined = func_08C4600C(game, frame.at(0x20u), frame.at(0x10u));
    put(game, frame.at(0x28u), static_cast<u32>(combined));
    put(game, frame.at(0x2Cu), static_cast<u32>(combined >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(combined));
    put(game, frame.at(0x204u), static_cast<u32>(combined >> 32));
    const u64 oriented = func_08C45EDC(game, frame.at(0x28u), frame.at(0x150u));
    put(game, frame.at(0x30u), static_cast<u32>(oriented));
    put(game, frame.at(0x34u), static_cast<u32>(oriented >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(oriented));
    put(game, frame.at(0x204u), static_cast<u32>(oriented >> 32));
    const u64 weighted_result = func_08C45DE0(game, frame.at(0x30u), angle * float_of(0x3E2AAAABu));

    const u64 weighted = static_cast<u64>(static_cast<u32>(weighted_result >> 32)) << 32 | static_cast<u32>(weighted_result);
    put(game, frame.at(0x38u), static_cast<u32>(weighted));
    put(game, frame.at(0x3Cu), static_cast<u32>(weighted >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(weighted));
    put(game, frame.at(0x204u), static_cast<u32>(weighted >> 32));
    const u64 normal = func_08C45EC8(game, self, frame.at(0x38u));
    put(game, frame.at(0x40u), static_cast<u32>(normal));
    put(game, frame.at(0x44u), static_cast<u32>(normal >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(normal));
    put(game, frame.at(0x204u), static_cast<u32>(normal >> 32));
    const Ptr<Object_08C45DF8> made = func_08C45DF8(game, frame.at(0x40u));
    put(game, frame.at(0u), made);

    const Ptr<Object_08AFED50_level1> level1 = made->f4;
    const Ptr<Object_08AFED50_level2> level2 = level1->f4;
    const Ptr<Object_08AFED50_level3> level3 = level2->f0;
    const Ptr<Object_08AFED50_level4> level4 = level3->f0;
    func_08C466E0(game, frame.at(0x1C0u), address_of(level4->f4->f0), level4->f4->f4);
    func_08C4669C(game, frame.at(0x1A0u), level4->f0, frame.at(0x1C0u));
    func_08C466E0(game, frame.at(0x1B0u), address_of(level3->f4->f0), level3->f4->f4);
    func_08C4669C(game, frame.at(0x190u), frame.at(0x1A0u), frame.at(0x1B0u));
    func_08C4669C(game, frame.at(0x180u), frame.at(0x190u), level2->f4);
    func_08C466E0(game, frame.at(0x170u), address_of(level1->f0), frame.at(0x180u));
    func_08C4669C(game, frame.at(0x160u), made->f0, frame.at(0x170u));
    func_08C4677C(game, word(game, frame.at(0x210u)), frame.at(0x160u));
}

} // namespace gt::game
