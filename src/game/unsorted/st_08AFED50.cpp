// Structured rewrites of functions from 08AFED50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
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
static void quaternion_product_r10(Game &game, u32 out, u32 a, u32 b) {
    const float ax = float_at(game, a), ay = float_at(game, a + 4u), az = float_at(game, a + 8u), aw = float_at(game, a + 0xCu);
    const float bx = float_at(game, b), by = float_at(game, b + 4u), bz = float_at(game, b + 8u), bw = float_at(game, b + 0xCu);
    float x = subtract_r10(multiply_r10(ay, bz), multiply_r10(az, by));
    x = add_r10(add_r10(x, multiply_r10(ax, bw)), multiply_r10(aw, bx));
    float y = subtract_r10(multiply_r10(az, bx), multiply_r10(ax, bz));
    y = add_r10(add_r10(y, multiply_r10(ay, bw)), multiply_r10(aw, by));
    float z = subtract_r10(multiply_r10(ax, by), multiply_r10(ay, bx));
    z = add_r10(add_r10(z, multiply_r10(az, bw)), multiply_r10(aw, bz));
    float w = subtract_r10(multiply_r10(aw, bw), multiply_r10(ax, bx));
    w = subtract_r10(subtract_r10(w, multiply_r10(ay, by)), multiply_r10(az, bz));
    put_float(game, out + 0xCu, w);
    put_float(game, out, x);
    put_float(game, out + 4u, y);
    put_float(game, out + 8u, z);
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
GT_FUNCTION(0x08AFED50u, integrate_motion_step, Void, (Game &game, Ptr<Object_08AFD67C> self, Ptr<Object_08AFD67C> out_quaternion, Ptr<float> out_position, float angle)) {
    GT_FRAME(0x260u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32[2], local_10, 0x10u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    GT_LOCAL(u32[2], local_20, 0x20u);
    GT_LOCAL(u32[2], local_28, 0x28u);
    GT_LOCAL(u32[2], local_30, 0x30u);
    GT_LOCAL(u32[2], local_38, 0x38u);
    GT_LOCAL(u32[2], local_48, 0x48u);
    GT_LOCAL(u32[2], local_60, 0x60u);
    GT_LOCAL(u32[2], local_68, 0x68u);
    GT_LOCAL(u32[2], local_70, 0x70u);
    GT_LOCAL(u32[2], local_88, 0x88u);
    GT_LOCAL(u32[2], local_90, 0x90u);
    GT_LOCAL(u32[2], local_98, 0x98u);
    GT_LOCAL(u32[2], local_B0, 0xB0u);
    GT_LOCAL(u32[2], local_B8, 0xB8u);
    GT_LOCAL(u32[2], local_C0, 0xC0u);
    GT_LOCAL(u32[4], local_D0, 0xD0u);
    GT_LOCAL(float, local_F0, 0xF0u);
    GT_LOCAL(Vector4, local_100, 0x100u);
    GT_LOCAL(float, local_110, 0x110u);
    GT_LOCAL(Vector4, local_120, 0x120u);
    GT_LOCAL(float, local_130, 0x130u);
    GT_LOCAL(Vector4, local_140, 0x140u);
    GT_LOCAL(float, local_150, 0x150u);
    GT_LOCAL(Vector4, local_160, 0x160u);
    GT_LOCAL(Vector4, local_170, 0x170u);
    GT_LOCAL(float, local_180, 0x180u);
    GT_LOCAL(float, local_190, 0x190u);
    GT_LOCAL(float, local_1A0, 0x1A0u);
    GT_LOCAL(float, local_1B0, 0x1B0u);
    GT_LOCAL(float, local_1C0, 0x1C0u);
    const Ptr<Object_08B00484_1> member = self->pool;
    put(game, frame.at(0x210u), out_quaternion);
    const float probe = member->probe;
    if (probe == 0.0f) return;

    const float half_angle = angle * 0.5f;
    const u64 base_result = func_08C45E40(game, self + 0x38u, angle);
    const u64 base = static_cast<u64>(static_cast<u32>(base_result >> 32)) << 32 | static_cast<u32>(base_result);
    local_D0[0] = static_cast<u32>(base);
    local_D0[1] = static_cast<u32>(base >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(base));
    put(game, frame.at(0x204u), static_cast<u32>(base >> 32));
    const u64 rel = func_08C45FCC(game, address_of(self->position), address_of(local_D0[0]));
    const u32 rel_low = static_cast<u32>(rel);
    const Ptr<Object_08AFED50_rel_high> rel_high = static_cast<u32>(rel >> 32);
    local_D0[2] = rel_low;
    local_D0[3] = rel_high;
    put(game, frame.at(0x200u), rel_low);
    put(game, frame.at(0x204u), rel_high);
    scale_vector3_2(game, &local_170.x, address_of(rel_high->scale), rel_high->vector);
    add_vector3_2(game, out_position, local_D0[2], &local_170.x);

    const float dx = self->delta_x;
    const float dy = self->delta_y;
    const float dz = self->delta_z;
    put_float(game, frame.at(0xE0u), dx);
    put_float(game, frame.at(0xE4u), dy);
    put_float(game, frame.at(0xE8u), dz);
    put_float(game, frame.at(0xECu), 0.0f);
    const u64 rotated = func_08BAC248(game, frame.at(0xE0u), self);
    local_C0[0] = static_cast<u32>(rotated);
    local_C0[1] = static_cast<u32>(rotated >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(rotated));
    put(game, frame.at(0x204u), static_cast<u32>(rotated >> 32));
    const u64 first_result = func_08C45FE0(game, address_of(local_C0[0]), 0.5f);

    const u64 first = static_cast<u64>(static_cast<u32>(first_result >> 32)) << 32 | static_cast<u32>(first_result);
    put(game, frame.at(0xC8u), static_cast<u32>(first));
    put(game, frame.at(0xCCu), static_cast<u32>(first >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(first));
    put(game, frame.at(0x204u), static_cast<u32>(first >> 32));
    const Ptr<Object_08AFED50_first_high> first_high = static_cast<u32>(first >> 32);
    const u32 first_object = first_high->f0;
    const u32 first_data = first_high->f4;
    quaternion_product_r10(game, address_of(local_170), first_object, first_data);
    scale_vector4_2(game, &local_F0, frame.at(0xC8u), &local_170.x);
    const u64 scaled1_result = func_08C45EF0(game, address_of(local_F0), half_angle);

    const u64 scaled1 = static_cast<u64>(static_cast<u32>(scaled1_result >> 32)) << 32 | static_cast<u32>(scaled1_result);
    local_B0[0] = static_cast<u32>(scaled1);
    local_B0[1] = static_cast<u32>(scaled1 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(scaled1));
    put(game, frame.at(0x204u), static_cast<u32>(scaled1 >> 32));
    const u64 step1 = func_08C45FF8(game, self, address_of(local_B0[0]));
    local_B8[0] = static_cast<u32>(step1);
    local_B8[1] = static_cast<u32>(step1 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(step1));
    put(game, frame.at(0x204u), static_cast<u32>(step1 >> 32));
    const Ptr<Object_08AFED50_made1> made1 = func_08C45DD8(game, address_of(local_B8[0]));
    local_C = made1;
    scale_vector4_2(game, &local_160.x, address_of(made1->scale_vector_pair->f0), made1->scale_vector_pair->f4);
    add_vector4_2(game, &local_170.x, made1->vector, &local_160.x);
    normalize_vector4(game, &local_100, &local_170);
    compute_combined_rotation_matrix(game, self, frame.at(0x1D0u), pointer_cast<Object_08AFD67C>(&local_100));
    const u64 sum1 = func_08C45E2C(game, frame.at(0x1D0u), self + 0x44u);
    put(game, frame.at(0x200u), static_cast<u32>(sum1));
    put(game, frame.at(0x204u), static_cast<u32>(sum1 >> 32));
    put(game, frame.at(0xA8u), static_cast<u32>(sum1));
    put(game, frame.at(0xACu), static_cast<u32>(sum1 >> 32));
    transform_vector3(game, pointer_cast<Object_08BAE2B0>(&local_170), static_cast<u32>(sum1), static_cast<u32>(sum1 >> 32));

    put_float(game, frame.at(0xE0u), local_170.x);
    put_float(game, frame.at(0xE4u), local_170.y);
    put_float(game, frame.at(0xE8u), local_170.z);
    const u64 rotated2 = func_08BAC248(game, frame.at(0xE0u), address_of(local_100));
    local_98[0] = static_cast<u32>(rotated2);
    local_98[1] = static_cast<u32>(rotated2 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(rotated2));
    put(game, frame.at(0x204u), static_cast<u32>(rotated2 >> 32));
    const u64 second_result = func_08C45FE0(game, address_of(local_98[0]), 0.5f);

    const u64 second = static_cast<u64>(static_cast<u32>(second_result >> 32)) << 32 | static_cast<u32>(second_result);
    put(game, frame.at(0xA0u), static_cast<u32>(second));
    put(game, frame.at(0xA4u), static_cast<u32>(second >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(second));
    put(game, frame.at(0x204u), static_cast<u32>(second >> 32));
    const Ptr<Object_08AFED50_second_high> second_high = static_cast<u32>(second >> 32);
    quaternion_product_r10(game, address_of(local_160), second_high->first_quaternion, second_high->second_quaternion);
    scale_vector4_2(game, &local_110, frame.at(0xA0u), &local_160.x);
    const u64 scaled2_result = func_08C45EF0(game, address_of(local_110), half_angle);

    const u64 scaled2 = static_cast<u64>(static_cast<u32>(scaled2_result >> 32)) << 32 | static_cast<u32>(scaled2_result);
    local_88[0] = static_cast<u32>(scaled2);
    local_88[1] = static_cast<u32>(scaled2 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(scaled2));
    put(game, frame.at(0x204u), static_cast<u32>(scaled2 >> 32));
    const u64 step2 = func_08C45FF8(game, self, address_of(local_88[0]));
    local_90[0] = static_cast<u32>(step2);
    local_90[1] = static_cast<u32>(step2 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(step2));
    put(game, frame.at(0x204u), static_cast<u32>(step2 >> 32));
    const Ptr<Object_08AFED50_made2> made2 = func_08C45DD8(game, address_of(local_90[0]));
    local_8 = made2;
    scale_vector4_2(game, &local_170.x, address_of(made2->scale_vector_pair->f0), made2->scale_vector_pair->f4);
    add_vector4_2(game, &local_160.x, made2->vector, &local_170.x);
    normalize_vector4(game, &local_120, &local_160);
    compute_combined_rotation_matrix(game, self, frame.at(0x1D0u), pointer_cast<Object_08AFD67C>(&local_120));
    const u64 sum2 = func_08C45E2C(game, frame.at(0x1D0u), self + 0x44u);
    put(game, frame.at(0x200u), static_cast<u32>(sum2));
    put(game, frame.at(0x204u), static_cast<u32>(sum2 >> 32));
    put(game, frame.at(0x80u), static_cast<u32>(sum2));
    put(game, frame.at(0x84u), static_cast<u32>(sum2 >> 32));
    transform_vector3(game, pointer_cast<Object_08BAE2B0>(&local_170), static_cast<u32>(sum2), static_cast<u32>(sum2 >> 32));

    put_float(game, frame.at(0xE0u), local_170.x);
    put_float(game, frame.at(0xE4u), local_170.y);
    put_float(game, frame.at(0xE8u), local_170.z);
    const u64 rotated3 = func_08BAC248(game, frame.at(0xE0u), address_of(local_120));
    local_70[0] = static_cast<u32>(rotated3);
    local_70[1] = static_cast<u32>(rotated3 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(rotated3));
    put(game, frame.at(0x204u), static_cast<u32>(rotated3 >> 32));
    const u64 third_result = func_08C45FE0(game, address_of(local_70[0]), 0.5f);

    const u64 third = static_cast<u64>(static_cast<u32>(third_result >> 32)) << 32 | static_cast<u32>(third_result);
    put(game, frame.at(0x78u), static_cast<u32>(third));
    put(game, frame.at(0x7Cu), static_cast<u32>(third >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(third));
    put(game, frame.at(0x204u), static_cast<u32>(third >> 32));
    const Ptr<Object_08AFED50_third_high> third_high = static_cast<u32>(third >> 32);
    quaternion_product_r10(game, address_of(local_170), third_high->first_quaternion, third_high->second_quaternion);
    scale_vector4_2(game, &local_130, frame.at(0x78u), &local_170.x);
    const u64 scaled3_result = func_08C45EF0(game, address_of(local_130), angle);

    const u64 scaled3 = static_cast<u64>(static_cast<u32>(scaled3_result >> 32)) << 32 | static_cast<u32>(scaled3_result);
    local_60[0] = static_cast<u32>(scaled3);
    local_60[1] = static_cast<u32>(scaled3 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(scaled3));
    put(game, frame.at(0x204u), static_cast<u32>(scaled3 >> 32));
    const u64 step3 = func_08C45FF8(game, self, address_of(local_60[0]));
    local_68[0] = static_cast<u32>(step3);
    local_68[1] = static_cast<u32>(step3 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(step3));
    put(game, frame.at(0x204u), static_cast<u32>(step3 >> 32));
    const Ptr<Object_08AFED50_made3> made3 = func_08C45DD8(game, address_of(local_68[0]));
    local_4 = made3;
    scale_vector4_2(game, &local_160.x, address_of(made3->scale_vector_pair->f0), made3->scale_vector_pair->f4);
    add_vector4_2(game, &local_170.x, made3->vector, &local_160.x);
    normalize_vector4(game, &local_140, &local_170);
    compute_combined_rotation_matrix(game, self, frame.at(0x1D0u), pointer_cast<Object_08AFD67C>(&local_140));
    const u64 sum3 = func_08C45E2C(game, frame.at(0x1D0u), self + 0x44u);
    put(game, frame.at(0x200u), static_cast<u32>(sum3));
    put(game, frame.at(0x204u), static_cast<u32>(sum3 >> 32));
    put(game, frame.at(0x58u), static_cast<u32>(sum3));
    put(game, frame.at(0x5Cu), static_cast<u32>(sum3 >> 32));
    transform_vector3(game, pointer_cast<Object_08BAE2B0>(&local_170), static_cast<u32>(sum3), static_cast<u32>(sum3 >> 32));

    put_float(game, frame.at(0xE0u), local_170.x);
    put_float(game, frame.at(0xE4u), local_170.y);
    put_float(game, frame.at(0xE8u), local_170.z);
    const u64 rotated4 = func_08BAC248(game, frame.at(0xE0u), address_of(local_140));
    local_48[0] = static_cast<u32>(rotated4);
    local_48[1] = static_cast<u32>(rotated4 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(rotated4));
    put(game, frame.at(0x204u), static_cast<u32>(rotated4 >> 32));
    const u64 fourth_result = func_08C45FE0(game, address_of(local_48[0]), 0.5f);

    const u64 fourth = static_cast<u64>(static_cast<u32>(fourth_result >> 32)) << 32 | static_cast<u32>(fourth_result);
    put(game, frame.at(0x50u), static_cast<u32>(fourth));
    put(game, frame.at(0x54u), static_cast<u32>(fourth >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(fourth));
    put(game, frame.at(0x204u), static_cast<u32>(fourth >> 32));
    const Ptr<Object_08AFED50_fourth_high> fourth_high = static_cast<u32>(fourth >> 32);
    quaternion_product_r10(game, address_of(local_160), fourth_high->f0, fourth_high->f4);
    scale_vector4_2(game, &local_150, frame.at(0x50u), &local_160.x);
    const u64 scaled4_result = func_08C45EF0(game, address_of(local_110), 2.0f);

    const u64 scaled4 = static_cast<u64>(static_cast<u32>(scaled4_result >> 32)) << 32 | static_cast<u32>(scaled4_result);
    local_18[0] = static_cast<u32>(scaled4);
    local_18[1] = static_cast<u32>(scaled4 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(scaled4));
    put(game, frame.at(0x204u), static_cast<u32>(scaled4 >> 32));
    const u64 step4 = func_08C45FF8(game, pointer_cast<Object_08AFD67C>(&local_F0), address_of(local_18[0]));
    local_20[0] = static_cast<u32>(step4);
    local_20[1] = static_cast<u32>(step4 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(step4));
    put(game, frame.at(0x204u), static_cast<u32>(step4 >> 32));
    const u64 scaled5_result = func_08C45EF0(game, address_of(local_130), 2.0f);

    const u64 scaled5 = static_cast<u64>(static_cast<u32>(scaled5_result >> 32)) << 32 | static_cast<u32>(scaled5_result);
    local_10[0] = static_cast<u32>(scaled5);
    local_10[1] = static_cast<u32>(scaled5 >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(scaled5));
    put(game, frame.at(0x204u), static_cast<u32>(scaled5 >> 32));
    const u64 combined = func_08C4600C(game, address_of(local_20[0]), address_of(local_10[0]));
    local_28[0] = static_cast<u32>(combined);
    local_28[1] = static_cast<u32>(combined >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(combined));
    put(game, frame.at(0x204u), static_cast<u32>(combined >> 32));
    const u64 oriented = func_08C45EDC(game, address_of(local_28[0]), address_of(local_150));
    local_30[0] = static_cast<u32>(oriented);
    local_30[1] = static_cast<u32>(oriented >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(oriented));
    put(game, frame.at(0x204u), static_cast<u32>(oriented >> 32));
    const u64 weighted_result = func_08C45DE0(game, address_of(local_30[0]), angle * float_of(0x3E2AAAABu));

    const u64 weighted = static_cast<u64>(static_cast<u32>(weighted_result >> 32)) << 32 | static_cast<u32>(weighted_result);
    local_38[0] = static_cast<u32>(weighted);
    local_38[1] = static_cast<u32>(weighted >> 32);
    put(game, frame.at(0x200u), static_cast<u32>(weighted));
    put(game, frame.at(0x204u), static_cast<u32>(weighted >> 32));
    const u64 normal = func_08C45EC8(game, self, address_of(local_38[0]));
    put(game, frame.at(0x40u), static_cast<u32>(normal));
    put(game, frame.at(0x44u), static_cast<u32>(normal >> 32));
    put(game, frame.at(0x200u), static_cast<u32>(normal));
    put(game, frame.at(0x204u), static_cast<u32>(normal >> 32));
    const Ptr<Object_08C45DF8> made = func_08C45DF8(game, frame.at(0x40u));
    local_0 = made;

    const Ptr<Object_08AFED50_level1> level1 = made->level1;
    const Ptr<Object_08AFED50_level2> level2 = level1->next;
    const Ptr<Object_08AFED50_level3> level3 = level2->next;
    const Ptr<Object_08AFED50_level4> level4 = level3->next;
    scale_vector4_2(game, &local_1C0, address_of(level4->scale_vector_pair->f0), level4->scale_vector_pair->f4);
    add_vector4_2(game, &local_1A0, level4->vector, &local_1C0);
    scale_vector4_2(game, &local_1B0, address_of(level3->scale_vector_pair->f0), level3->scale_vector_pair->f4);
    add_vector4_2(game, &local_190, &local_1A0, &local_1B0);
    add_vector4_2(game, &local_180, &local_190, level2->vector);
    scale_vector4_2(game, &local_170.x, address_of(level1->scale), &local_180);
    add_vector4_2(game, &local_160.x, made->vector, &local_170.x);
    normalize_vector4(game, word(game, frame.at(0x210u)), &local_160);
}

} // namespace gt::game
