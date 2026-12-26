// Structured rewrites of functions from 08AFEAB8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFEAB8 {

using namespace gt::game::structured;

namespace {

// Quaternion product a * b of two float4 records (x, y, z, w): the vector part is the cross product plus the mixed
// scalar terms, the scalar part w = aw*bw - (ax*bx + ay*by + az*bz). Result goes to out.
static void quat_product_115(Runtime &rt, u32 out, u32 a, u32 b) {
    const float aw = float_at(rt, a);
    const float ax = float_at(rt, a + 4u);
    const float ay = float_at(rt, a + 8u);
    const float az = float_at(rt, a + 0xCu);
    const float bw = float_at(rt, b);
    const float bx = float_at(rt, b + 4u);
    const float by = float_at(rt, b + 8u);
    const float bz = float_at(rt, b + 0xCu);
    const float x = ax * bw + aw * bx + (ay * bz - az * by);
    const float y = ay * bw + aw * by + (az * bx - ax * bz);
    const float z = az * bw + aw * bz + (ax * by - ay * bx);
    const float w = aw * bw - ax * bx - ay * by - az * bz;
    put_float(rt, out, x);
    put_float(rt, out + 4u, y);
    put_float(rt, out + 8u, z);
    put_float(rt, out + 0xCu, w);
}

} // namespace

} // namespace st_08AFEAB8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AFEAB8;

// One update step of the object (a0 = self, a1 = input transform, a2 = state): copies the three floats at
// self->[0xD8]+0x24, runs 0x08BAE278 on them, feeds the pair through 0x08C45F6C and 0x08BAC284 into a 3-word result via
// 0x08BAE2FC, stores it at self+0x20..+0x28, and finishes with 0x08AFEA94(self, a2).
GT_FUNCTION(0x08AFEAB8u, func_08AFEAB8, Void, (Game &game, u32 self, u32 input, u32 state)) {
    Frame frame(game, 0x70u);
    const u32 position = word(game, self + 0xD8u) + 0x24u;
    put(game, frame.at(0x10u), word(game, position));
    put(game, frame.at(0x14u), word(game, position + 4u));
    put(game, frame.at(0x18u), word(game, position + 8u));
    const u64 sampled = func_08BAE278(game, state, frame.at(0x10u));
    const u32 sampled_low = static_cast<u32>(sampled);
    const u32 sampled_high = static_cast<u32>(sampled >> 32);
    put(game, frame.at(0u), sampled_low);
    put(game, frame.at(4u), sampled_high);
    put(game, frame.at(0x40u), sampled_low);
    put(game, frame.at(0x44u), sampled_high);
    const u64 result = func_08C45F6C(game, input, frame.at(0u));
    const u32 result_low = static_cast<u32>(result);
    const u32 result_high = static_cast<u32>(result >> 32);
    put(game, frame.at(8u), result_low);
    put(game, frame.at(0x40u), result_low);
    put(game, frame.at(0x44u), result_high);
    put(game, frame.at(0xCu), result_high);
    const u32 pair_low = word(game, result_high);
    const u32 pair_high = word(game, result_high + 4u);
    func_08BAC284(game, frame.at(0x28u), pair_low, pair_high);
    func_08BAE2FC(game, frame.at(0x1Cu), word(game, frame.at(8u)), frame.at(0x28u));
    const u32 x = word(game, frame.at(0x1Cu));
    const u32 y = word(game, frame.at(0x20u));
    const u32 z = word(game, frame.at(0x24u));
    put(game, self + 0x20u, x);
    put(game, self + 0x24u, y);
    put(game, self + 0x28u, z);
    func_08AFEA94(game, self, state);
}

// Initialises the vehicle state (self = a0): stores the quad (a3) at self+0..0xC, pair (a2) at self+0x20, triple (t0) or
// zeros at self+0x38, zeroes +0x80..+0x94, fills flags and counters (+0xE2, +0xE0, +0xD0..+0xEC) from record (a1) and the
// flags (t2, t3) and caller stack bytes, then runs the setup calls and ends with 0x08AFFCF4(self).
GT_FUNCTION(0x08B0029Cu, func_08B0029C, Void,
            (Game &game, u32 self, u32 record, u32 pair, u32 quad, u32 triple, u32 triple_b, u32 a6, u32 a7)) {
    const u32 flag_a = a6 & 0xFFu;
    const u32 flag_b = a7 & 0xFFu;
    Frame frame(game, 0x60u);
    put_float(game, self, float_at(game, quad));
    put_float(game, self + 4u, float_at(game, quad + 4u));
    const float quad_z = float_at(game, quad + 8u);
    const u32 stack_first = u8_at(game, frame.at(0x60u));
    put_float(game, self + 8u, quad_z);
    const float quad_w = float_at(game, quad + 0xCu);
    const u32 stack_third = u8_at(game, frame.at(0x68u));
    put_float(game, self + 0xCu, quad_w);
    put_float(game, self + 0x20u, float_at(game, pair));
    put_float(game, self + 0x24u, float_at(game, pair + 4u));
    put_float(game, self + 0x28u, float_at(game, pair + 8u));
    if (triple != 0u) {
        put_float(game, self + 0x38u, float_at(game, triple));
        put_float(game, self + 0x3Cu, float_at(game, triple + 4u));
        put_float(game, self + 0x40u, float_at(game, triple + 8u));
    } else {
        put(game, self + 0x38u, 0u);
        put(game, self + 0x40u, 0u);
        put(game, self + 0x3Cu, 0u);
    }
    put(game, self + 0x80u, 0u);
    put(game, self + 0x88u, 0u);
    put(game, self + 0x84u, 0u);
    put(game, self + 0x8Cu, 0u);
    put(game, self + 0x94u, 0u);
    put(game, self + 0x90u, 0u);
    const u32 flags = flag_a | (flag_b != 0u ? 0x10u : 0u) | (stack_first != 0u ? 0x20u : 0u) |
                      (stack_third != 0u ? 0u : 0x80u);
    const u32 stack_second = word(game, frame.at(0x64u));
    put(game, self + 0xD8u, record);
    put16(game, self + 0xE2u, flags);
    put16(game, self + 0xECu, 0xFFFFu);
    put(game, self + 0xD0u, 0xFFFFFFFFu);
    put16(game, self + 0xEAu, 0xFFFFu);
    put16(game, self + 0xE0u, stack_second & 0xFFFFu);
    put(game, self + 0xD4u, 0u);
    put(game, self + 0xDCu, 0u);
    const u32 member = record + 0x24u;
    put_float(game, frame.at(0x14u), float_at(game, member));
    put_float(game, frame.at(0x18u), float_at(game, member + 4u));
    put_float(game, frame.at(0x1Cu), float_at(game, member + 8u));
    const u64 forwarded = func_08BAE278(game, self, frame.at(0x14u));
    put(game, frame.at(0u), static_cast<u32>(forwarded));
    put(game, frame.at(4u), static_cast<u32>(forwarded >> 32));
    put(game, frame.at(0x30u), static_cast<u32>(forwarded));
    put(game, frame.at(0x34u), static_cast<u32>(forwarded >> 32));
    func_08BAC284(game, frame.at(0x20u), static_cast<u32>(forwarded), static_cast<u32>(forwarded >> 32));
    func_08C46508(game, self + 0x20u, frame.at(0x20u));
    put16(game, self + 0xE6u, 0x7FFFu);
    func_08AFEA88(game, self);
    if (triple_b != 0u) {
        const float third_z = float_at(game, triple_b + 8u);
        const float third_x = float_at(game, triple_b);
        const float third_y = float_at(game, triple_b + 4u);
        put_float(game, frame.at(0x10u), third_z);
        put_float(game, frame.at(8u), third_x);
        put_float(game, frame.at(0xCu), third_y);
    } else {
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), 0u);
        put(game, frame.at(0x10u), 0u);
    }
    func_08AFEB98(game, self, frame.at(8u));
    func_08B055EC(game, self + 0xB0u);
    func_08AFFCF4(game, self);
}

} // namespace gt::game
