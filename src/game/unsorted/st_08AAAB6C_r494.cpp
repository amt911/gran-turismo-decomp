// Structured rewrites of functions from 08AAAB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AAAB6C_r494 {

using namespace gt::game::structured;

namespace {

// Restores the callee-saved float register f20 (which 08AD56AC saves in its frame and uses for the scale).
struct SavedFloat_r494 {
    SavedFloat_r494(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) : ctx_(ctx), saved_(ctx.fpr[20]) {
        put_float(rt, frame.at(0x10u), saved_);
    }
    ~SavedFloat_r494() { ctx_.fpr[20] = saved_; }
    SavedFloat_r494(const SavedFloat_r494 &) = delete;
    SavedFloat_r494 &operator=(const SavedFloat_r494 &) = delete;

private:
    AllegrexContext &ctx_;
    float saved_;
};

} // namespace

} // namespace st_08AAAB6C_r494
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AAAB6C_r494;

// Passes the float triple at self+0x40 (f12-f14), its sum with the one at self+0x4C (f15-f17) and the triple at
// self+0x58 (f18, f19, the last one on the stack; also its address in a1) and calls 0x08B509EC (look-at matrix into self+0x40).
GT_FUNCTION(0x08AD1040u, update_look_at_matrix, Void, (Game &game, Ptr<Object_08AD1040> self)) {
    const Ptr<Vector3> first = address_of(self->f40);
    const Ptr<Vector3> second = address_of(self->f4C.vector);
    const Ptr<Vector3> tail = address_of(self->f58.vector);
    Frame frame(game, 0x20u);
    const float first_x = first->x;
    const float first_y = first->y;
    const float first_z = first->z;
    const float second_x = second->x;
    const float second_y = second->y;
    const float second_z = second->z;
    const float sum_z = first_z + second_z;
    const float sum_x = first_x + second_x;
    const float sum_y = first_y + second_y;
    const float tail_x = tail->x;
    const float tail_y = tail->y;
    const float tail_z = tail->z;
    put_float(game, frame.at(0u), tail_z);
    build_look_at_matrix(game, pointer_cast<Object_0886CBE8_1>(self), first_x, first_y, first_z, sum_x, sum_y, sum_z, tail_x, tail_y);
}

// Scales (f12, f13): x clamped at 0 (an unordered c.lt.s leaves x as it is) times 1 / sqrt(x*x + 4*y*y), times
// self[0x258] * self[0x25C]; returned in f0.
GT_FUNCTION(0x08AD23E4u, compute_scaled_x_ratio, Float, (Game &game, Ptr<Object_08AD1518> self, float x, float y)) {
    const float squared_length = psp_mul(x, x) + psp_mul(psp_mul(y, y), 4.0f);
    const float length = std::sqrt(squared_length);
    float scale = psp_mul(x, 1.0f / length);
    if (scale < 0.0f) scale = 0.0f;
    const float factor = self->factor;
    const float weight = self->weight;
    return psp_mul(scale, psp_mul(factor, weight));
}

} // namespace gt::game

