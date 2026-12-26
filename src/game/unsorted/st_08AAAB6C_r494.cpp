// Structured rewrites of functions from 08AAAB6C on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x08AD1040u, func_08AD1040, Void, (Game &game, u32 self)) {
    const u32 first = self + 0x40u;
    const u32 second = self + 0x4Cu;
    const u32 tail = self + 0x58u;
    Frame frame(game, 0x20u);
    const float first_x = float_at(game, first);
    const float first_y = float_at(game, first + 4u);
    const float first_z = float_at(game, first + 8u);
    const float second_x = float_at(game, second);
    const float second_y = float_at(game, second + 4u);
    const float second_z = float_at(game, second + 8u);
    const float sum_z = first_z + second_z;
    const float sum_x = first_x + second_x;
    const float sum_y = first_y + second_y;
    const float tail_x = float_at(game, tail);
    const float tail_y = float_at(game, tail + 4u);
    const float tail_z = float_at(game, tail + 8u);
    put_float(game, frame.at(0u), tail_z);
    func_08B509EC(game, self, first_x, first_y, first_z, sum_x, sum_y, sum_z, tail_x, tail_y);
}

// Scales (f12, f13): x clamped at 0 (an unordered c.lt.s leaves x as it is) times 1 / sqrt(x*x + 4*y*y), times
// self[0x258] * self[0x25C]; returned in f0.
GT_FUNCTION(0x08AD23E4u, func_08AD23E4, Float, (Game &game, u32 self, float x, float y)) {
    const float squared_length = psp_mul(x, x) + psp_mul(psp_mul(y, y), 4.0f);
    const float length = std::sqrt(squared_length);
    float scale = psp_mul(x, 1.0f / length);
    if (scale < 0.0f) scale = 0.0f;
    const float factor = float_at(game, self + 0x258u);
    const float weight = float_at(game, self + 0x25Cu);
    return psp_mul(scale, psp_mul(factor, weight));
}

} // namespace gt::game

