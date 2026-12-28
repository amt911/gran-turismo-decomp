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

// The three axes (x, y, z, three floats each) of the rotation by the angles *a, *b, *c (sin / cos from 0x08B498AC).
GT_FUNCTION(0x0893C3E4u, func_0893C3E4, Void, (Game &game, Ptr<Vector3> a0, Ptr<Vector3> a1, Ptr<Object_0893C3E4_2> a2, Ptr<float> a3, Ptr<float> a4, Ptr<float> a5)) {
    const Ptr<Vector3> x_axis = a0;
    const Ptr<Vector3> y_axis = a1;
    const Ptr<Object_0893C3E4_2> z_axis = a2;
    const Ptr<float> angle_a = a3;
    const Ptr<float> angle_b = a4;
    const Ptr<float> angle_c = a5;
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    func_08B498AC(game, address_of(local_0), &local_4, *angle_a);
    func_08B498AC(game, address_of(local_8), &local_C, *angle_b);
    func_08B498AC(game, address_of(local_10), &local_14, *angle_c);
    const float sin_a = local_0, cos_a = local_4;
    const float sin_b = local_8, cos_b = local_C;
    const float sin_c = local_10, cos_c = local_14;
    const float sin_a_cos_b = mul_r387(sin_a, cos_b), sin_a_sin_b = mul_r387(sin_a, sin_b);
    const float y0 = sub_r387(mul_r387(cos_c, cos_b), mul_r387(sin_a_sin_b, sin_c));
    const float y1 = add_r387(mul_r387(sin_c, cos_b), mul_r387(sin_a_sin_b, cos_c));
    const float z1 = sub_r387(mul_r387(sin_c, sin_b), mul_r387(sin_a_cos_b, cos_c));
    const float z0 = add_r387(mul_r387(cos_c, sin_b), mul_r387(sin_a_cos_b, sin_c));
    y_axis->x = y0;
    y_axis->z = mul_r387(neg_r387(cos_a), sin_b);
    y_axis->y = y1;
    x_axis->x = mul_r387(neg_r387(sin_c), cos_a);
    x_axis->y = mul_r387(cos_c, cos_a);
    x_axis->z = sin_a;
    z_axis->f0[2u] = mul_r387(cos_a, cos_b);
    z_axis->f0[0u] = z0;
    z_axis->f0[1u] = z1;
}

// Blend over the slot at (word(self + 8) + index * 4): 0x08955300(self, index, f12) gives an offset whose float is added
// to the slot's +0x10; the result adds the slot's +0x34 times f12.
GT_FUNCTION(0x0893C80Cu, func_0893C80C, Float, (Game &game, Ptr<Car> a0, u32 a1, u32 a2, float scale)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}, {52u, 0x10u}, {53u, 0x14u}});
    const Ptr<Car> self = a0;
    const u32 index = a2;
    const u32 scaled_index = index * 4u;
    const Ptr<Object_0893C80C_slot> slot = self->state + scaled_index;
    const float base = slot->f10;
    const u32 offset = func_08955300(game, self, a1);
    const float sum = add_r387(base, float_at(game, scaled_index + offset));
    return add_r387(sum, mul_r387(slot->f34, scale));
}

// Runs the record pipeline on the owner (argument 0) with the record (argument 1), the block bytes (arguments 2-5), the
// reset kind (argument 6) and a flag byte (argument 7). Returns the answer of 0x089426C4.
GT_FUNCTION(0x089408D0u, func_089408D0, Void,
            (Game &game, Ptr<Car> owner, Ptr<Object_0893C2C0> record, u32 arg2, u32 arg3, u32 arg4, Ptr<Object_08940218_1> arg5, Ptr<u32> arg6, u32 a7)) {
    u32 answer_2 = 0u;
    const u32 flag = a7 & 0xFFu;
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
        func_08945E80(game, owner, arg6);
        answer_2 = 0x7Fu;
    } else {
        const u32 answer = func_08945ECC(game, owner);
        func_089582F8(game, answer);
        answer_2 = 0x7Fu;
    }
    block->f0[1u] = answer_2;
    func_0894052C(game, owner, arg5);
    block->f0[0u] = arg4;
    block->f2 = arg3;
    block->f3 = arg2;
    block->fE = 0u;
    func_08944484(game, owner);
    func_08940328(game, owner, arg5, pointer_cast<Object_088A6068_1>(record));
    const u32 index = record->f1F0[15u];
    const u32 saved_byte = record->f1F0[5u];
    const u32 saved_b = record->f210.f64[index * 192u + 5u];
    const u32 saved_c = record->f210.f64[(index + 3u) * 192u + 5u];
    local_8 = saved_byte;
    local_0 = saved_b;
    local_4 = saved_c;
    if (func_0894D050(game, object) == 2u) {
        record->f1F0[5u] = index;
        record->f210.f64[index * 192u + 5u] = record->f210.f64[index * 192u + 15u];
        record->f210.f64[(index + 3u) * 192u + 5u] = record->f210.f64[(index + 3u) * 192u + 15u];
    }
    // The owner's word and the flag byte are read back from the frame, as are the three saved bytes below.
    func_089426C4(game, local_C, record, static_cast<u32>(block->f3), 0u, local_10, address_of(object->fE0), arg6);
    func_08940290(game, owner, arg5);
    if (func_0894D050(game, object) == 2u) {
        record->f1F0[5u] = local_8;
        record->f210.f64[index * 192u + 5u] = local_0;
        record->f210.f64[(index + 3u) * 192u + 5u] = local_4;
    }
    func_08940218(game, owner, arg5, 1u);
}

} // namespace gt::game
