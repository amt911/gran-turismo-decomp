// Structured rewrites of functions from 088A25A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Writes to out (argument 3) a capped, speed-scaled 3D direction from the second point to the first point scaled by the
// projection ratio; the third component is the negated float at object+0x44. Arguments: object, first, second, out.
GT_FUNCTION(0x088ACA78u, func_088ACA78, Void, (Game &game, Ptr<Object_088AB42C> object, Ptr<Object_088AB868_2> first, Ptr<Object_088ACA78_2> second, Ptr<Vector3> out)) {
    Frame frame(game, 0x30u);
    const float length_squared = func_08B4A708(game, first);
    float ratio = 0.0f;
    if (length_squared != 0.0f) ratio = func_08B4ABCC(game, pointer_cast<Object_08B4ABCC>(second), pointer_cast<Object_08B4ABCC_1>(first)) / length_squared;
    const float scaled_y = ratio * first->f4;
    const float scaled_x = ratio * first->f0;
    const float dy = scaled_y - second->f4;
    const float dx = scaled_x - second->f0;
    const float dz = -object->f3C.f8;
    const float speed_root = std::sqrt(length_squared);
    const float squared = dx * dx + dy * dy + dz * dz;
    if (squared == 0.0f) {
        out->z = 0.0f;
        out->x = 0.0f;
        out->y = 0.0f;
        return;
    }
    const float inverse = 1.0f / std::sqrt(squared);
    const float gain = speed_root * float_at(game, 0x08CDD100u);
    const float cap = object->f42C;
    float scale = inverse * gain;
    if (cap < scale) scale = cap;
    out->z = scale * dz;
    out->x = scale * dx;
    out->y = scale * dy;
}

// a0 = self, a1 = an argument of 0x08B4AD90, a2/a3 = two vectors. Builds the vectors at self + 8 and at a3 + 8 from
// the record at +0x3D0 of self (0x08B4AD90, 0x08B4AC30, 0x08B4AC0C), measures the record at +0x3CC of self with
// 0x08B4ABCC and adds its +0x29C; when that total is above zero, runs 0x08B4A560 on the -0.5 scaled total and
// applies it to both vectors.
GT_FUNCTION(0x088ACBA0u, func_088ACBA0, Void, (Game &game, Ptr<Object_088AB42C> self, Ptr<Vector4> first_argument, Ptr<Vector4> vector_a, Ptr<Object_088AB42C> vector_b)) {
    Frame frame(game, 0x50u);
    const u32 index = self->f3D0;
    func_08B4AD90(game, frame.at(0x20u), vector_a, vector_b + index * 0x28u + 0x284u);
    put_float(game, frame.at(0u), vector_b->f4.f4);
    put_float(game, frame.at(4u), vector_b->f4.f8);
    func_08B4AC30(game, frame.at(0u), frame.at(0u), address_of(self->f4.f4));
    put_float(game, frame.at(8u), float_at(game, frame.at(0u)));
    put_float(game, frame.at(0xCu), float_at(game, frame.at(4u)));
    func_08B4AC0C(game, frame.at(8u), frame.at(8u), frame.at(0x20u));
    const u32 other = self->f3CC;
    put_float(game, frame.at(0x14u), float_at(game, frame.at(0xCu)));
    put_float(game, frame.at(0x10u), float_at(game, frame.at(8u)));
    func_08B4AD90(game, frame.at(0x18u), first_argument, self + other * 0x28u + 0x294u);
    const float measured = func_08B4ABCC(game, frame.at(0x18u), frame.at(0x10u));
    const u32 other_index = self->f3CC;
    const float total = measured + float_at(game, self + other_index * 0x28u + 0x29Cu);
    const float scale = -total * 0.5f;
    if (total <= 0.0f) return;  // NaN goes on
    put_float(game, frame.at(0x28u), float_at(game, frame.at(0x18u)));
    put_float(game, frame.at(0x2Cu), float_at(game, frame.at(0x1Cu)));
    func_08B4A560(game, frame.at(0x28u), scale);
    func_08B4AC0C(game, address_of(vector_b->f4.f4), address_of(vector_b->f4.f4), frame.at(0x28u));
    func_08B4AC30(game, address_of(self->f4.f4), address_of(self->f4.f4), frame.at(0x28u));
}

} // namespace gt::game
