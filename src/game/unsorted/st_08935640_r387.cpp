// Structured rewrites of functions from 08935640 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08935640_r387 {

using namespace gt::game::structured;

namespace {

// One FPU instruction each, kept out of line so the operand order and the sign of a NaN stay as the original's.
[[gnu::noinline]] static float mul_r387(float fs, float ft) { return psp_mul(fs, ft); }
[[gnu::noinline]] static float add_r387(float fs, float ft) { return fs + ft; }
[[gnu::noinline]] static float sub_r387(float fs, float ft) { return fs - ft; }
[[gnu::noinline]] static float div_r387(float fs, float ft) { return fs / ft; }
[[gnu::noinline]] static float neg_r387(float fs) { return -fs; }

} // namespace

} // namespace st_08935640_r387
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08935640_r387;

// The three axes (x, y, z, three floats each) of the rotation by the angles *angle_a, *angle_b, *angle_c (sin / cos from 0x08B498AC).
GT_FUNCTION(0x0893C3E4u, compute_rotation_axes, Void, (Game &game, Ptr<Vector3> x_axis, Ptr<Vector3> y_axis, Ptr<Object_0893C3E4_2> z_axis, Ptr<float> angle_a, Ptr<float> angle_b, Ptr<float> angle_c)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    compute_sine_cosine(game, address_of(local_0), &local_4, *angle_a);
    compute_sine_cosine(game, address_of(local_8), &local_C, *angle_b);
    compute_sine_cosine(game, address_of(local_10), &local_14, *angle_c);
    const float sin_a = local_0, cos_a = local_4;
    const float sin_b = local_8, cos_b = local_C;
    const float sin_c = local_10, cos_c = local_14;
    const float sin_a_cos_b = mul_r387(sin_a, cos_b), sin_a_sin_b = mul_r387(sin_a, sin_b);
    const float y_axis_x = sub_r387(mul_r387(cos_c, cos_b), mul_r387(sin_a_sin_b, sin_c));
    const float y_axis_y = add_r387(mul_r387(sin_c, cos_b), mul_r387(sin_a_sin_b, cos_c));
    const float z_axis_y = sub_r387(mul_r387(sin_c, sin_b), mul_r387(sin_a_cos_b, cos_c));
    const float z_axis_x = add_r387(mul_r387(cos_c, sin_b), mul_r387(sin_a_cos_b, sin_c));
    y_axis->x = y_axis_x;
    y_axis->z = mul_r387(neg_r387(cos_a), sin_b);
    y_axis->y = y_axis_y;
    x_axis->x = mul_r387(neg_r387(sin_c), cos_a);
    x_axis->y = mul_r387(cos_c, cos_a);
    x_axis->z = sin_a;
    z_axis->f0[2u] = mul_r387(cos_a, cos_b);
    z_axis->f0[0u] = z_axis_x;
    z_axis->f0[1u] = z_axis_y;
}

// The slot's +0x10, plus the float at `slot_index` of the table that 0x08955300 gives, plus the slot's +0x34 times `scale`.
GT_FUNCTION(0x0893C80Cu, get_combined_slot_value, Float, (Game &game, Ptr<Car> car, u32 table_key, u32 slot_index, float scale)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}, {53u, 0x14u}});
    const u32 slot_offset = slot_index * 4u;
    const Ptr<Object_0893C80C_slot> slot = car->state + slot_offset;
    const float base = slot->base_value;
    const u32 table = get_indexed_state_member(game, car, table_key);
    const float sum = add_r387(base, float_at(game, slot_offset + table));
    return add_r387(sum, mul_r387(slot->scaled_value, scale));
}

// Runs the record pipeline on the owner (argument 0) with the record (argument 1), the block bytes (arguments 2-5), the
// reset kind (argument 6) and a flag byte (argument 7). Returns the answer of 0x089426C4.
GT_FUNCTION(0x089408D0u, build_car_physics, Void,
            (Game &game, Ptr<Car> owner, Ptr<Object_0893C2C0> record, u32 arg2, u32 arg3, u32 arg4, Ptr<Object_08940218_1> arg5, Ptr<u32> arg6, u32 colour_index)) {
    u32 answer_2 = 0u;
    const u32 flag = colour_index & 0xFFu;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    const Ptr<u8> owner_c = pointer_cast<u8>(owner->record);
    const Ptr<CarState> block = owner->state;
    const Ptr<World> object = owner->world;
    local_10 = flag;
    local_C = owner_c;
    if (arg6 != 0u) {
        copy_eight_words_and_reset(game, owner, arg6);
        answer_2 = 0x7Fu;
    } else {
        const u32 answer = func_08945ECC(game, owner);
        reset_block(game, answer);
        answer_2 = 0x7Fu;
    }
    block->slot_state[1u] = answer_2;
    apply_mode_from_record(game, owner, arg5);
    block->slot_state[0u] = arg4;
    block->f2 = arg3;
    block->balance_mode = arg2;
    block->override_flag = 0u;
    reset_balance_to_default(game, owner);
    configure_balance_values(game, owner, arg5, pointer_cast<Object_088A6068_1>(record));
    const u32 index = record->f1F0[15u];
    const u32 saved_byte = record->f1F0[5u];
    const u32 saved_b = record->front_tyre_parameters.f64[index * 192u + 5u];
    const u32 saved_c = record->front_tyre_parameters.f64[(index + 3u) * 192u + 5u];
    local_8 = saved_byte;
    local_0 = saved_b;
    local_4 = saved_c;
    if (get_mode_code(game, object) == 2u) {
        record->f1F0[5u] = index;
        record->front_tyre_parameters.f64[index * 192u + 5u] = record->front_tyre_parameters.f64[index * 192u + 15u];
        record->front_tyre_parameters.f64[(index + 3u) * 192u + 5u] = record->front_tyre_parameters.f64[(index + 3u) * 192u + 15u];
    }
    // The owner's word and the flag byte are read back from the frame, as are the three saved bytes below.
    build_physics_from_record(game, local_C, record, static_cast<u32>(block->balance_mode), 0u, local_10, address_of(object->parameters_and_tables), arg6);
    apply_request_modes(game, owner, arg5);
    if (get_mode_code(game, object) == 2u) {
        record->f1F0[5u] = local_8;
        record->front_tyre_parameters.f64[index * 192u + 5u] = local_0;
        record->front_tyre_parameters.f64[(index + 3u) * 192u + 5u] = local_4;
    }
    apply_feedback_request(game, owner, arg5, 1u);
}

} // namespace gt::game
