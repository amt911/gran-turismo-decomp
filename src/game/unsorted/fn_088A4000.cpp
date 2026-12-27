// Functions from 088A4000 on, in address order.
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_088A403C(this): CarParameter::deep_copy(this + 0x8), then func_088A3FF0(this) (tail call).
GT_FUNCTION(0x088A403Cu, func_088A403C, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)CarParameter_deep_copy(game, self + 8u, a1);
    }
    func_088A3FF0(game, self);
}

// func_088A41CC(this) -> func_088A5F00(this + 8).
GT_FUNCTION(0x088A41CCu, func_088A41CC, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_088A5F00(game, a0 + 8u, a1);
}

// Stores the value at +0x2FC and passes on the member at +8.
GT_FUNCTION(0x088A41E8u, func_088A41E8, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 0x2FCu, a1);
    const u32 next_a0 = a0 + (0x8u);
    return CarParameter_set_color(game, next_a0, a1);
}

GT_FUNCTION(0x088A41F4u, func_088A41F4, Word, (Game &game, u32 self)) {
    return word(game, self + 764u);
}

GT_FUNCTION(0x088A41FCu, func_088A41FC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_088A3844(game, a0);
}

GT_FUNCTION(0x088A4218u, func_088A4218, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (call_pointer(game, word(game, word(game, self) + 0x64u), {self}).v0 != 0u && u8_at(game, self + 0x2F8u) != 0u)
        result = u8_at(game, word(game, self + 0x1E4u) + 0x43Fu);
    return result;
}

// func_088A4264(this) -> this->+0x1E4 + 0x400 when func_088A4218(this) holds, else 0.
GT_FUNCTION(0x088A4264u, func_088A4264, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return func_088A4218(game, self) != 0u ? word(game, self + 0x1E4u) + 0x400u : 0u;
}

GT_FUNCTION(0x088A429Cu, func_088A429C, Word, (Game &game, u32 self)) {
    return word(game, self + 484u) + static_cast<std::uint32_t>(1036);
}

GT_FUNCTION(0x088A42A8u, func_088A42A8, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 484u) + static_cast<std::uint32_t>(1048));
}

GT_FUNCTION(0x088A42B4u, func_088A42B4, Word, (Game &)) {
    return 0u;
}

// func_088A42BC(this, const float *matrix): copies the matrix (16 floats to +0x278) and its position row to
// +0x2B8; without one, takes the position (+0x2A8.. via func_08956184 / func_08956098 / func_0895601C) and
// direction (func_08956200 / func_089562D0 / func_08956268) of the attached path (+0x18), or resets both
// (identity from func_08B4E648, the virtual +0x30).
GT_FUNCTION(0x088A42BCu, func_088A42BC, Void, (Game &game, u32 self, u32 matrix)) {
    if (matrix != 0u) {
        for (u32 i = 0u; i < 16u; ++i) put(game, self + 632u + i * 4u, word(game, matrix + i * 4u));
        put(game, self + 696u, word(game, matrix + 48u));
        put(game, self + 708u, word(game, matrix + 60u));
        put(game, self + 700u, word(game, matrix + 52u));
        put(game, self + 704u, word(game, matrix + 56u));
        return;
    }
    Frame frame(game, 0x60u);
    if (word(game, self + 24u) == 0u) {
        (void)func_08B4E648(game, frame.at(0u));
        call_pointer(game, word(game, word(game, self) + 48u), {self, frame.at(0u)});
        for (u32 at = 696u; at <= 724u; at += 4u) put(game, self + at, 0u);
        return;
    }
    const auto sample = [&](u32 function) { return call_address(game, function, {word(game, self + 24u)}, {0.0f}).f0; };
    put_float(game, self + 680u, sample(0x08956184u));
    put_float(game, self + 684u, sample(0x08956098u));
    put_float(game, self + 688u, sample(0x0895601Cu));
    const float px = sample(0x08956184u), py = sample(0x08956098u), pz = sample(0x0895601Cu);
    put_float(game, self + 696u, px);
    put_float(game, self + 700u, py);
    put_float(game, self + 708u, 0.0f);
    put_float(game, self + 704u, pz);
    const float dx = sample(0x08956200u), dy = sample(0x089562D0u), dz = sample(0x08956268u);
    put_float(game, self + 712u, dx);
    put_float(game, self + 716u, dy);
    put_float(game, self + 720u, dz);
    put(game, self + 724u, 0u);
}

GT_FUNCTION(0x088A444Cu, func_088A444C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, self + offset, 0u);
    const u32 owner = word(game, a1 + 0x18u);
    if (owner != 0u) func_08955358(game, owner, self);
}

// func_088A4498(this, const float pos[3], const float angles[3]): func_088AA504(+0x20, +0x18), then this's
// virtual +0x30 gets the transform at pos rotated by the three angles (func_08B4F2E4 / func_08B4F3B0 /
// func_08B4F47C), and func_088A3718(this).
GT_FUNCTION(0x088A4498u, func_088A4498, Void, (Game &game, u32 self, u32 pos, u32 angles)) {
    Frame frame(game, 0x50u);
    (void)func_088AA504(game, self + 32u, word(game, self + 24u));
    const u32 matrix = frame.at(0u);
    for (u32 k = 0u; k < 12u; k += 4u) put(game, matrix + 48u + k, word(game, pos + k));
    put_float(game, matrix + 60u, 1.0f);
    for (const u32 at : {0u, 20u, 40u}) put_float(game, matrix + at, 1.0f);
    for (const u32 at : {16u, 32u, 4u, 36u, 8u, 24u, 12u, 28u, 44u}) put(game, matrix + at, 0u);
    (void)func_08B4F2E4(game, matrix, float_at(game, angles));
    (void)func_08B4F3B0(game, matrix, float_at(game, angles + 4u));
    (void)func_08B4F47C(game, matrix, float_at(game, angles + 8u));
    call_pointer(game, word(game, word(game, self) + 48u), {self, matrix});
    func_088A3718(game, self);
}

GT_FUNCTION(0x088A4630u, func_088A4630, Void, (Game &, u32 a0)) {
}

// func_088A4630 with other constants:
GT_FUNCTION(0x088A464Cu, func_088A464C, Float, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0x18u);
    if (answer != 0u) { answer_2 = word(game, answer + 8u);  return float_at(game, answer_2 + 0x6D8u); }
    return 0.0f;
}

GT_FUNCTION(0x088A4668u, func_088A4668, Float, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0x18u);
    if (answer != 0u) { answer_2 = word(game, answer + 8u);  return float_at(game, answer_2 + 0x6DCu); }
    return 0.0f;
}

// func_088A4684(float out[4], source) -> out: the three floats func_089564D8 / func_089564F0 /
// func_089564E4 give for source's +0x18 object (all 0 without it).
GT_FUNCTION(0x088A4684u, func_088A4684, Word, (Game &game, u32 out, u32 source)) {
    for (u32 i = 0; i < 4u; ++i) put(game, out + 4u * i, 0u);
    if (word(game, source + 0x18u) != 0u) {
        Frame frame(game, 0x10u);
        u32 at = out;
        for (const u32 getter : {0x089564D8u, 0x089564F0u, 0x089564E4u}) {
            const float value = call_address(game, getter, {word(game, source + 0x18u)}).f0;
            put(game, at, std::bit_cast<u32>(value));
            at += 4u;
        }
    }
    return out;
}

GT_FUNCTION(0x088A46F4u, func_088A46F4, Float, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0x18u);
    if (answer != 0u) { answer_2 = word(game, answer + 12u);  return float_at(game, answer_2 + 0x68u); }
    return 0.0f;
}

// func_088A4710(out, car, i) -> out: wheel i's mount (32-byte entries at +0x44 of the car's member
// func_088AA6D8 gives): position and angles negated (angles in degrees to radians), size +0x18, +0x1C; zeros
// with size 50 without it.
GT_FUNCTION(0x088A4710u, func_088A4710, Word, (Game &game, u32 out, u32 car, u32 i)) {
    for (u32 at = 0; at < 24u; at += 4u) put(game, out + at, 0u);
    put(game, out + 24u, std::bit_cast<u32>(50.0f));
    put(game, out + 28u, 0u);
    u32 member;
    {
        Frame frame(game, 0x10u);
        member = func_088AA6D8(game, car + 624u);
    }
    if (member == 0u) return out;
    const u32 entry = word(game, member + 68u) + (i << 5);
    const float radians = std::bit_cast<float>(0x3C8EFA35u);
    put(game, out + 4u, std::bit_cast<u32>(-float_at(game, entry + 4u)));
    put(game, out + 0u, std::bit_cast<u32>(-float_at(game, entry + 0u)));
    put(game, out + 8u, std::bit_cast<u32>(-float_at(game, entry + 8u)));
    const float pitch = hot::psp_mul(-float_at(game, entry + 16u), radians);
    const float roll = hot::psp_mul(-float_at(game, entry + 20u), radians);
    const float yaw = hot::psp_mul(-float_at(game, entry + 12u), radians);
    put(game, out + 12u, std::bit_cast<u32>(yaw));
    put(game, out + 20u, std::bit_cast<u32>(roll));
    put(game, out + 16u, std::bit_cast<u32>(pitch));
    put(game, out + 24u, word(game, entry + 24u));
    put(game, out + 28u, word(game, entry + 28u));
    return out;
}

// func_088A4800(this) -> bit 5 of the halfword func_088AA6D8(this + 0x270) points to, 0 for null.
GT_FUNCTION(0x088A4800u, func_088A4800, Word, (Game &game, u32 self)) {
    u32 entry;
    {
        Frame frame(game, 0x10u);
        entry = func_088AA6D8(game, self + 0x270u);
    }
    return entry != 0u ? (u16_at(game, entry) >> 5) & 1u : 0u;
}

// func_088A4830(this, i) -> whether point i (32 bytes) of the path func_088AA6D8(this + 0x270) gives is
// set (any of its first three floats non-zero); 0 out of range.
GT_FUNCTION(0x088A4830u, func_088A4830, Word, (Game &game, u32 a0, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    Frame frame(game, 0x10u);
    const u32 path = func_088AA6D8(game, a0 + 0x270u);
    u32 result = 0u;
    if (path != 0u && i < static_cast<s32>(word(game, path + 0x40u))) {
        const u32 point = word(game, path + 0x44u) + (static_cast<u32>(i) << 5);
        result = float_at(game, point) == 0.0f && float_at(game, point + 0x4u) == 0.0f && float_at(game, point + 0x8u) == 0.0f ? 0u : 1u;
    }
    return result;
}

// 0x088A4A9C (a0 = object): constructor. Vtable 0x08CC29A8, the sub-objects at +8 / +0x20 / +0x270 built in place, the
// block at +0x318, then 4 x 0x18, 4 x 0x1C and 4 x 0xC element loops (a counter running 3 -> -1, four passes each), the
// 0x08B4E648 temporary on the frame for 0x088A42BC, and an 0x80-byte clear at +0x1E8; v0 is that clear's result.
GT_FUNCTION(0x088A4A9Cu, func_088A4A9C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x50u);
    put(game, self, 0x08CC29A8u);
    put(game, self + 4u, 0u);
    func_088A79AC(game, self + 8u, 0u);
    put(game, self + 0x10u, 0x08CC2AC8u);
    put_float(game, self + 0x14u, 1400.0f);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x20u, 0x08CC2CB8u);
    put(game, self + 0x24u, 0x08CC2DDCu);
    put8(game, self + 0x38u, 1u);
    put(game, self + 0x28u, self);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x3Cu, 0u);
    put_float(game, self + 0x50u, 1.0f);
    put(game, self + 0x54u, 0u);
    put8(game, self + 0x58u, 0u);
    put8(game, self + 0x59u, 0u);
    for (u32 i = 0; i < 4u; ++i) {
        const u32 element = self + 0x5Cu + i * 0x18u;
        put(game, element, 0u);
        put_float(game, element + 4u, 1.0f);
        put(game, element + 8u, 0u);
        put8(game, element + 0xCu, 0u);
    }
    put(game, self + 0xC0u, 0x12345678u);
    for (u32 i = 0; i < 4u; ++i) {
        const u32 element = self + 0xC4u + i * 0x1Cu;
        put(game, element, 0x08CC2DF8u);
        put(game, element + 4u, 0u);
        put(game, element + 8u, 0u);
        put(game, element + 0xCu, 0x08CC2E78u);
        put(game, element + 0x10u, 0u);
        put(game, element + 0x14u, 0u);
        put(game, element + 0x18u, 0u);
    }
    for (u32 i = 0; i < 4u; ++i) {
        const u32 element = self + 0x134u + i * 0xCu;
        put(game, element, 0x08CC2E48u);
        put(game, element + 4u, 0u);
        put(game, element + 8u, 0u);
    }
    put(game, self + 0x1C0u, 0u);
    put(game, self + 0x1C4u, 0u);
    put(game, self + 0x1C8u, 0u);
    put(game, self + 0x1CCu, 0u);
    put8(game, self + 0x1D0u, 0u);
    put(game, self + 0x1D4u, 0u);
    put(game, self + 0x1D8u, 0u);
    put16(game, self + 0x1DCu, 0u);
    put16(game, self + 0x1DEu, 0u);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x44u, 0u);
    put(game, self + 0x48u, 0u);
    put(game, self + 0x4Cu, 0u);
    func_088AA504(game, self + 0x20u, 0u);
    put8(game, self + 0x269u, 1u);
    put(game, self + 0x1E0u, 0u);
    put(game, self + 0x1E4u, 0u);
    put8(game, self + 0x268u, 0u);
    put(game, self + 0x26Cu, 0u);
    func_088AB254(game, self + 0x270u);
    put(game, self + 0x318u, 0x08CC2C30u);
    put8(game, self + 0x2F8u, 1u);
    put(game, self + 0x2FCu, 0u);
    put(game, self + 0x310u, 0u);
    put(game, self + 0x31Cu, 0x08CC2C4Cu);
    put16(game, self + 0x324u, 0xFFFFu);
    put(game, self + 0x320u, 0u);
    put(game, self + 0x328u, 0u);
    put(game, self + 0x334u, 0u);
    put(game, self + 0x330u, 0u);
    put(game, self + 0x32Cu, 0u);
    put(game, self + 0x338u, 0u);
    put(game, self + 0x340u, 0u);
    put(game, self + 0x33Cu, 0u);
    put(game, self + 0x344u, 0xFFFFFFFFu);
    put(game, self + 0x348u, 0u);
    func_08961058(game, self + 0x41Cu, self + 0x34Cu, self + 0x40Cu, 4u);
    func_08B4E648(game, frame.at(0u));
    func_088A42BC(game, self, frame.at(0u));
    put(game, self + 0x2D8u, 0u);
    put(game, self + 0x2DCu, 0u);
    put(game, self + 0x2E0u, 0u);
    put(game, self + 0x2E4u, 0u);
    put(game, self + 0x2E8u, 0u);
    put(game, self + 0x2ECu, 0u);
    put(game, self + 0x2F0u, 0u);
    put(game, self + 0x2F4u, 0u);
    return gt_libc_memset(game, self + 0x1E8u, 0u, 0x80u);
}

// func_088A4D18(self): a constructor. self[0] = D_08CC29A8 (0x08CC29A8), self[4] = 0, func_088A79AC(self + 8, 0), self[0x10] = D_08CC2AC8, self[0x14] = 1375.0f (0x44AF0000), self[0x18] = 0, self[0x20] = D_08CC2CB8 and the block at self + 0x20 (b): b[4] = D_08CC2DDC, b[8] = self, b[0x18] = 1, b[0x30] = 1.0f and zeroed fields; four 0x18-byte entries from self + 0x5C ({0, 1.0f, 0, byte 0}),
// b[0xA0] = 0x12345678, four 0x1C-byte entries from b + 0xA4 (D_08CC2DF8 / D_08CC2E78 vtable words and zeros), four 0xC-byte entries from b + 0x114 (D_08CC2E48), the fields 0x1A0-0x1BE of b, func_088AA504(b, 0), self[0x268] / [0x269], func_088AB254(self + 0x270), the block at self + 0x318 (D_08CC2C30, D_08CC2C4C, -1 halfword / words), func_08961058(self + 0x41C, self + 0x34C, self + 0x40C, 4),
// an identity matrix at sp (func_08B4E648(sp)) handed to func_088A42BC(self, sp), the fields 0x2D8-0x2F4 and memset(self + 0x1E8, 0, 0x80). v0 = the memset's answer.
GT_FUNCTION(0x088A4D18u, func_088A4D18, Void, (Game &game, u32 s2)) {
    Frame frame(game, 0x50u);
    put(game, s2, 0x08CC29A8u);
    put(game, s2 + 4u, 0u);  // the delay slot of the jal
    func_088A79AC(game, s2 + 8u, 0u);
    const u32 one = 0x3F800000u;
    put(game, s2 + 0x10u, 0x08CC2AC8u);
    put(game, s2 + 0x20u, 0x08CC2CB8u);
    const u32 a2 = s2 + 0x20u;
    put(game, s2 + 0x14u, 0x44AF0000u);
    put(game, s2 + 0x18u, 0u);
    put(game, a2 + 4u, 0x08CC2DDCu);
    put8(game, a2 + 0x18u, 1u);
    put(game, a2 + 8u, s2);
    put(game, a2 + 0x10u, 0u);
    put(game, a2 + 0x1Cu, 0u);
    put(game, a2 + 0x30u, one);
    put(game, a2 + 0x34u, 0u);
    put8(game, a2 + 0x38u, 0u);
    put8(game, a2 + 0x39u, 0u);
    for (u32 a0 = s2 + 0x5Cu, i = 0u; i != 4u; ++i, a0 += 0x18u) {
        put(game, a0, 0u);
        put(game, a0 + 4u, one);
        put(game, a0 + 8u, 0u);
        put8(game, a0 + 0xCu, 0u);
    }
    put(game, a2 + 0xA0u, 0x12345678u);
    for (u32 a0 = a2 + 0xA4u, i = 0u; i != 4u; ++i, a0 += 0x1Cu) {
        const u32 v0 = a0 + 0xCu;
        put(game, a0, 0x08CC2DF8u);
        put(game, a0 + 4u, 0u);
        put(game, a0 + 8u, 0u);
        put(game, a0 + 0xCu, 0x08CC2E78u);
        put(game, v0 + 0xCu, 0u);
        put(game, v0 + 4u, 0u);
        put(game, v0 + 8u, 0u);
    }
    for (u32 v1 = a2 + 0x114u, i = 0u; i != 4u; ++i, v1 += 0xCu) {
        put(game, v1, 0x08CC2E48u);
        put(game, v1 + 4u, 0u);
        put(game, v1 + 8u, 0u);
    }
    put(game, a2 + 0x1A0u, 0u);
    put(game, a2 + 0x1A4u, 0u);
    put(game, a2 + 0x1A8u, 0u);
    put(game, a2 + 0x1ACu, 0u);
    put8(game, a2 + 0x1B0u, 0u);
    put(game, a2 + 0x1B4u, 0u);
    put(game, a2 + 0x1B8u, 0u);
    put16(game, a2 + 0x1BCu, 0u);
    put16(game, a2 + 0x1BEu, 0u);
    put(game, a2 + 0x20u, 0u);
    put(game, a2 + 0x24u, 0u);
    put(game, a2 + 0x28u, 0u);
    put(game, a2 + 0x2Cu, 0u);  // the delay slot of the jal
    func_088AA504(game, a2, 0u);
    put8(game, s2 + 0x269u, 1u);
    put(game, s2 + 0x1E0u, 0u);
    put(game, s2 + 0x1E4u, 0u);
    put8(game, s2 + 0x268u, 0u);
    put(game, s2 + 0x26Cu, 0u);  // the delay slot of the jal
    func_088AB254(game, s2 + 0x270u);
    put(game, s2 + 0x318u, 0x08CC2C30u);
    const u32 v1 = s2 + 0x318u, t0 = s2 + 0x32Cu, t1 = s2 + 0x338u;
    put8(game, s2 + 0x2F8u, 1u);
    put(game, s2 + 0x2FCu, 0u);
    put(game, s2 + 0x310u, 0u);
    put(game, v1 + 4u, 0x08CC2C4Cu);
    put16(game, v1 + 0xCu, 0xFFFFFFFFu);
    put(game, v1 + 8u, 0u);
    put(game, v1 + 0x10u, 0u);
    put(game, t0 + 8u, 0u);
    put(game, t0 + 4u, 0u);
    put(game, s2 + 0x32Cu, 0u);
    put(game, s2 + 0x338u, 0u);
    put(game, t1 + 8u, 0u);
    put(game, t1 + 4u, 0u);
    put(game, v1 + 0x2Cu, 0xFFFFFFFFu);
    put(game, v1 + 0x30u, 0u);  // the delay slot of the jal
    func_08961058(game, s2 + 0x41Cu, s2 + 0x34Cu, s2 + 0x40Cu, 4u);
    func_08B4E648(game, frame.at(0u));
    func_088A42BC(game, s2, frame.at(0u));
    const u32 v0 = s2 + 0x2D8u, v1b = s2 + 0x2E8u;
    put(game, s2 + 0x2D8u, 0u);
    put(game, v0 + 0xCu, 0u);
    put(game, v0 + 4u, 0u);
    put(game, v0 + 8u, 0u);
    put(game, s2 + 0x2E8u, 0u);
    put(game, v1b + 0xCu, 0u);
    put(game, v1b + 4u, 0u);
    put(game, v1b + 8u, 0u);  // the delay slot of the jal
    gt_libc_memset(game, s2 + 0x1E8u, 0u, 0x80u);
}

// 0x088A4F94 (a0 = this): a destructor. Vtable words, 0x088A3750(this), the member at +0x318 (0x088A8420, then 0x08BAE078 / 0x08B35254 on
// its handles at +0x338 / +0x33C and 0x08BAC238 / 0x08B35254 on +0x32C / +0x330), the object at +0x274 (virtual slot 0 with the word at +0x270;
// both cleared), the four 0xC-byte sub-objects at +0x134..+0x158 and the four 0x1C-byte ones at +0xC4..+0x118 destroyed in reverse
// (slot 0 of each), 0x088A7548(this + 8). v0 = 0x08CC2AE8 (the final vtable word).
GT_FUNCTION(0x088A4F94u, func_088A4F94, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    put(game, self, 0x08CC29A8u);
    func_088A3750(game, self);
    const u32 member = self + 0x318u;
    put(game, member, 0x08CC2C30u);
    put(game, member + 4u, 0x08CC2C4Cu);
    func_088A8420(game, member);
    func_08BAE078(game, word(game, self + 0x338u), word(game, self + 0x33Cu));
    if (word(game, self + 0x338u) != 0u) gt_libc_free(game, word(game, self + 0x338u));
    func_08BAC238(game, word(game, self + 0x32Cu), word(game, self + 0x330u));
    if (word(game, self + 0x32Cu) != 0u) gt_libc_free(game, word(game, self + 0x32Cu));
    put(game, member + 4u, 0x08CC2A98u);
    put(game, member, 0x08CC2AB0u);
    const u32 owned = word(game, self + 0x274u);
    if (owned != 0u) {
        const u32 target = word(game, word(game, owned));
        call_pointer(game, target, {owned, word(game, self + 0x270u)});
        put(game, self + 0x274u, 0u);
        put(game, self + 0x270u, 0u);
    }
    const u32 base = self + 0x20u;
    put(game, base, 0x08CC2CB8u);
    put(game, base + 4u, 0x08CC2DDCu);
    if (self + 0x134u != 0u && self + 0x134u != self + 0x164u) {
        u32 sub_object = self + 0x164u;
        for (u32 left = 4u; left != 0u; --left) {
            sub_object -= 0xCu;
            call_address(game, word(game, word(game, sub_object)), {sub_object});
        }
    }
    if (base + 0xA4u != 0u && base + 0xA4u != base + 0x114u) {
        u32 sub_object = base + 0x114u;
        for (u32 left = 4u; left != 0u; --left) {
            sub_object -= 0x1Cu;
            call_address(game, word(game, word(game, sub_object)), {sub_object});
        }
    }
    put(game, base, 0x08CBF428u);
    put(game, base + 4u, 0x08CC16A0u);
    put(game, self + 0x10u, 0x08CC2AD8u);
    func_088A7548(game, self + 8u);
    put(game, self, 0x08CC2AE8u);
    return 0x08CC2AE8u;
}

// func_088A53E4(this): destructor — vtable 0x08CC2BD0, the three 384-byte members at +0x38 destroyed
// (func_08932448, last first), then func_08B64654(this).
GT_FUNCTION(0x088A53E4u, func_088A53E4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2BD0u);
    if (self + 56u != 0u) {
        Frame frame(game, 0x10u);
        for (u32 member = self + 1208u; member != self + 56u;) {
            member -= 384u;
            func_08932448(game);
        }
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x088A5740u, func_088A5740, Word, (Game &)) {
    return 432u;
}

GT_FUNCTION(0x088A579Cu, func_088A579C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 target = word(game, self + 0x4C0u);
    if (target != 0u) {
        const u32 element = self + 0x38u + static_cast<u32>(static_cast<s8>(u8_at(game, self + 8u))) * 384u;
        const u64 pair = func_08932558(game, element); // the element's two words
        return func_0892F848(game, target, 0u, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
    }
    return 0u;
}

// A constant: 0x65.
GT_FUNCTION(0x088A57F4u, func_088A57F4, Word, (Game &)) {
    return 0x65u;
}

GT_FUNCTION(0x088A57FCu, func_088A57FC, Word, (Game &game)) {
    return func_088A5740(game);
}

// 0x088A5804 (a0 = object): v0 = the halfword at +0x4BE of the word at +0, bytes swapped.
GT_FUNCTION(0x088A5804u, CarParameter_tuner_id, Word, (Game &game, u32 a0)) {
    return __builtin_bswap16(static_cast<u16>((u16_at(game, word(game, a0) + 0x4BEu))));
}

GT_FUNCTION(0x088A5814u, func_088A5814, Void, (Game &game, u32 first, u32 second)) {
    (void)first;
    (void)second;
    func_088A5660(game, word(game, first), word(game, second));
}

GT_FUNCTION(0x088A5944u, CarParameter_team_id, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return static_cast<u32>(s8_at(game, kept_v1 + 45u));
}

GT_FUNCTION(0x088A5950u, CarParameter_set_team_id, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 45u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x088A5968u, CarParameter_set_race_class_id, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 46u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x088A5984u, func_088A5984, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 1232u);
}

// func_088A5990(this, v): the object's (+0x0) +0x4D0 = v.
GT_FUNCTION(0x088A5990u, func_088A5990, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, word(game, a0) + 1232u, a1);
}

// 0x088A5A90 (a0 = object): v0 = the signed halfword at +0x1A70 of the word at +0x4C8 of the word at +0.
GT_FUNCTION(0x088A5A90u, CarParameter_weight, Word, (Game &game, u32 a0)) {
    const u32 inner = word(game, word(game, a0) + 0x4C8u);
    return static_cast<u32>(s16_at(game, inner + 0x1A70u));
}

// ---- 0x088A5AA0: the float at the frame (filled by 0x088A5A48(this, &frame, &frame + 4)) divides
// (float)(int)0x088A5A90(this); v0 keeps that int, f0 the quotient. ----
GT_FUNCTION(0x088A5AA0u, CarParameter_pwr, Float, (Game &game, u32 self)) {
    float divisor;
    s32 value;
    {
        Frame frame(game, 0x20u);
        CarParameter_power(game, self, frame.at(0u), frame.at(4u));
        value = static_cast<s32>(CarParameter_weight(game, self));
        divisor = float_at(game, frame.at(0u));
    }
    const float converted = static_cast<float>(value);
    return converted / divisor;
}

GT_FUNCTION(0x088A5AF4u, func_088A5AF4, Void, (Game &game, u32 a0, u32 destination)) {
    const u32 base = word(game, word(game, a0) + 0x4C8u);
    u32 first = 0u;
    for (u32 source = base + 0x1B30u; source != base + 0x1C30u; source += 0x10u, destination += 0x10u) {
        first = word(game, source);
        const u32 second = word(game, source + 4u);
        const u32 third = word(game, source + 8u);
        const u32 fourth = word(game, source + 0xCu);
        put(game, destination, first);
        put(game, destination + 4u, second);
        put(game, destination + 8u, third);
        put(game, destination + 0xCu, fourth);
    }
}

// 0x088A5CC0 (a0 = a holder): v0 = *a0; a0 = *(v0 + 0x4C8) + 0x690; tail call 0x08944AAC(a0).
GT_FUNCTION(0x088A5CC0u, func_088A5CC0, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5)) {
    const u32 holder = word(game, a0);
    func_08944AAC(game, word(game, holder + 0x4C8u) + 0x690u, a1, a2, a3, a4, a5);
}

// func_088A5CD8 / CarParameter::end_info(this): func_08B64654 releases the object +0x4C4 / +0x4C8 of the object +0x0 (the second only
// when the byte +0x4CC is 0), and the member is cleared.
GT_FUNCTION(0x088A5CD8u, func_088A5CD8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)func_08B64654(game, word(game, word(game, self) + 1220u));
    put(game, word(game, self) + 1220u, 0u);
}

GT_FUNCTION(0x088A5D0Cu, func_088A5D0C, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 1220u);
}

GT_FUNCTION(0x088A5D18u, func_088A5D18, Word, (Game &game, u32 self)) {
    return word(game, word(game, self) + 1220u);
}

GT_FUNCTION(0x088A5D24u, func_088A5D24, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return static_cast<u32>(s8_at(game, kept_v1 + 8u));
}

GT_FUNCTION(0x088A5D30u, func_088A5D30, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 8u, static_cast<u8>(a1));
    return result;
}

// 0x088A5D3C (a0 = object, a1 = a halfword): v0 = word(a0); stores a1 (low 16 bits, bytes swapped) at its +0x4B8.
GT_FUNCTION(0x088A5D3Cu, CarParameter_set_obtain_id, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 holder = word(game, a0);
    put16(game, holder + 0x4B8u, static_cast<u16>(__builtin_bswap16(static_cast<u16>((a1 & 0xFFFFu)))));
    return holder;
}

// 0x088A5DB8(holder, argument): when func_088A579C(word(holder)) answers 0 the object is created (flag kept) and
// func_088A5D50 runs; then func_0892F95C(word(holder)->+0x4C0, 0x1A, argument) runs, the creation path releases with
// func_088A5748, and v0 is 1 unless both answer words are -1 (v1 stays -1, as the listing leaves it).
GT_FUNCTION(0x088A5DB8u, CarParameter_has_tire_category, Word, (Game &game, u32 holder, u32 argument_value)) {
    Frame frame(game, 0x20u);
    bool created = false;
    u32 object;
    if (func_088A579C(game, word(game, holder)) == 0u) {
        created = true;
        func_088A5D50(game, word(game, holder));
        object = word(game, holder);
    } else {
        object = word(game, holder);
    }
    const u64 answer = func_0892F95C(game, word(game, object + 0x4C0u), 0x1Au, argument_value);
    if (created) func_088A5748(game, word(game, holder));
    high_word_before(game, 0xFFFFFFFFu);
    return static_cast<u32>(answer) != 0xFFFFFFFFu || static_cast<u32>(answer >> 32) != 0xFFFFFFFFu ? 1u : 0u;
}

GT_FUNCTION(0x088A5E54u, CarParameter_begin_parts_change, Void, (Game &game, u32 self)) {
    func_088A5D50(game, word(game, self + 0x00000000u));
}

// 0x088A5F60: calls 0x088A5F00 on a0 and a1. When it returns non-zero, copies the object *a1 into the object *a0 (the eight words at
// +0x28..+0x24, the bytes at +0x2C..+0x2E and the word at +0x30) and returns 1; otherwise returns 0.
GT_FUNCTION(0x088A5F60u, func_088A5F60, Word, (Game &game, u32 destination, u32 source)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 result = func_088A5F00(game, destination, source);
        answer = result;
    }
    u32 copied = 0u;
    if (answer != 0u) {
        const u32 from = word(game, source);
        const u32 to = word(game, destination);
        copied = 1u;
        constexpr u32 offsets[8] = {0x28u, 0xCu, 0x10u, 0x14u, 0x18u, 0x1Cu, 0x20u, 0x24u};
        u32 values[8];
        for (int i = 0; i < 8; ++i) values[i] = word(game, from + offsets[i]);
        for (int i = 0; i < 8; ++i) put(game, to + offsets[i], values[i]);
        put8(game, to + 0x2Cu, u8_at(game, from + 0x2Cu));
        put8(game, to + 0x2Du, u8_at(game, from + 0x2Du));
        put8(game, to + 0x2Eu, u8_at(game, from + 0x2Eu));
        put(game, to + 0x30u, word(game, from + 0x30u));
    }
    return copied;
}

// 0x088A6028 (a0 = a pointer to a holder): 1 when the current record (index * 384, as 0x088A6364 reads it) holds two -1
// words at +8 and +0xC, else 0.
GT_FUNCTION(0x088A6028u, CarParameter_is_vacant, Word, (Game &game, u32 a0)) {
    const u32 holder = word(game, a0);
    const u32 record = holder + (static_cast<u32>(s8_at(game, holder + 8u)) * 384u) + 0x30u;
    u32 vacant = 0u;
    if (word(game, record + 8u) == 0xFFFFFFFFu && word(game, record + 0xCu) == 0xFFFFFFFFu) vacant = 1u;
    return vacant;
}

// func_088A6068(this) -> func_0892E51C(entry i (384 bytes) at +0x38 of *this), i the signed byte at +0x8.
GT_FUNCTION(0x088A6068u, func_088A6068, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    const u32 i = static_cast<u32>(s8_at(game, object + 0x8u));
    func_0892E51C(game, object + i * 384u + 0x38u, a1);
}

// 0x088A627C (a0 = object): when the byte at +0x4CC of the object word(a0) is set, clears it and calls 0x088A5A0C; then
// 0x088A61A4(object) and the byte is set again on the object word(a0) reads afterwards. v0 = 1.
GT_FUNCTION(0x088A627Cu, CarParameter_permanently_begin_info, Void, (Game &game, u32 self)) {
    const u32 object = word(game, self);
    Frame frame(game, 0x10u);
    if (u8_at(game, object + 0x4CCu) != 0u) {
        put8(game, object + 0x4CCu, 0u);
        CarParameter_end_info(game, self);
    }
    CarParameter_begin_info(game, self);
    put8(game, word(game, self) + 0x4CCu, 1u);
}

// 0x088A6364 (a0 = a pointer to a holder, a1 = a byte): records the byte in the holder's current record (holder->8 signed
// byte index * 384) at +0x15A, then 0x0892ED70(record + 0x38) finishes. v0 = the index << 7 the original leaves.
GT_FUNCTION(0x088A6364u, CarParameter_set_quicktune_maxspeed, Void, (Game &game, u32 self, u32 a1)) {
    const u32 holder = word(game, self);
    put8(game, holder + (static_cast<u32>(s8_at(game, holder + 8u)) * 384u) + 0x15Au, a1);
    const u32 next = word(game, self);
    const s32 next_index = s8_at(game, next + 8u);
    func_0892ED70(game, next + static_cast<u32>(next_index * 384) + 0x38u);
}

GT_FUNCTION(0x088A6AB4u, func_088A6AB4, Word, (Game &game, u32 self, u32 a1)) {
    return func_088A693C(game, word(game, self), a1);
}

GT_FUNCTION(0x088A6C54u, func_088A6C54, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return (__builtin_bswap32(word(game, kept_v1 + 0x30u)) >> 1) & 1u;
}

GT_FUNCTION(0x088A6C68u, func_088A6C68, Word, (Game &)) {
    return 388u;
}

GT_FUNCTION(0x088A6C70u, func_088A6C70, Word, (Game &)) {
    return 1216u;
}

GT_FUNCTION(0x088A6C78u, func_088A6C78, Word, (Game &game)) {
    return func_088A6C70(game);
}

// func_088A6DE4(holder) -> a tail jump to func_088A6C80(holder->+0).
GT_FUNCTION(0x088A6DE4u, func_088A6DE4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_088A6C80(game, word(game, a0), a1);
}

// Clears a buffer and copies a record of 0x30 + 0x480 + 8 bytes into it; returns the end of the buffer.
GT_FUNCTION(0x088A6DECu, func_088A6DEC, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 size = func_088A6C70(game);
    gt_libc_memset(game, out, 0u, size);
    const auto store = [&](u32 address, u32 value, bool aligned) {
        if (aligned) {
            put(game, address, value);
        } else {
            for (u32 i = 0u; i < 4u; ++i) put8(game, address + i, static_cast<u8>(value >> (8u * i)));
        }
    };
    const auto copy = [&](u32 to, u32 from, u32 end) {
        const bool aligned = ((from | to) & 3u) == 0u;
        do {
            const u32 w0 = word(game, from);
            const u32 w1 = word(game, from + 4u);
            const u32 w2 = word(game, from + 8u);
            const u32 w3 = word(game, from + 0xCu);
            store(to, w0, aligned);
            store(to + 4u, w1, aligned);
            store(to + 8u, w2, aligned);
            store(to + 0xCu, w3, aligned);
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
    };
    copy(out, self + 4u, self + 0x34u);
    copy(out + 0x30u, self + 0x38u, self + 0x4B8u);
    const auto load = [&](u32 address) {
        u32 value = 0u;
        for (u32 i = 0u; i < 4u; ++i) value |= u32(u8_at(game, address + i)) << (8u * i);
        return value;
    };
    const u32 tail0 = load(self + 0x4B8u);
    const u32 tail1 = load(self + 0x4B8u + 4u);
    store(out + 0x30u + 0x480u, tail0, false);
    store(out + 0x30u + 0x480u + 4u, tail1, false);
    return out + size;
}

// func_088A6F74(holder) -> a tail jump to func_088A6DEC(holder->+0).
GT_FUNCTION(0x088A6F74u, func_088A6F74, Word, (Game &game, u32 a0, u32 a1)) {
    return func_088A6DEC(game, word(game, a0), a1);
}

GT_FUNCTION(0x088A719Cu, CarParameter_clear, Word, (Game &game, u32 self)) {
    return func_088A70CC(game, word(game, self));
}

// func_088A7308(handle) -> func_088A71A4 of the handle's object (+0x0).
GT_FUNCTION(0x088A7308u, func_088A7308, Word, (Game &game, u32 a0, u32 a1)) {
    return func_088A71A4(game, word(game, a0), a1);
}

GT_FUNCTION(0x088A7398u, func_088A7398, Word, (Game &game, u32 argument_value)) {
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x4D8u));
    func_088A7310(game, block);
    func_088A5450(game, block, argument_value);
    return block;
}

GT_FUNCTION(0x088A746Cu, CarParameter_quality_flag, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0);
    return __builtin_bswap32(word(game, kept_v1 + 48u));
}

// When the byte at +0x4CC of the object is set, it is cleared and func_088A5A0C runs on this. Then the child at +4 (if
// any) is released through its vtable slot 0 with the word at +0 as argument, and both words are cleared.
GT_FUNCTION(0x088A75A0u, func_088A75A0, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 obj = word(game, self);
    const u32 flag = u8_at(game, obj + 0x4CCu);
    result = flag;
    if (flag != 0u) {
        put8(game, obj + 0x4CCu, 0u);
        result = CarParameter_end_info(game, self);
    }
    const u32 child = word(game, self + 4u);
    if (child != 0u) {
        const u32 arg = word(game, self);
        const u32 fn = word(game, word(game, child));
        result = call_pointer(game, fn, {child, arg}).v0;
        put(game, self, 0u);
        put(game, self + 4u, 0u);
    }
    return result;
}

// 0x088A75F8 (a0 = object): v0 = the halfword at +0x4B8 of the word at +0, bytes swapped.
GT_FUNCTION(0x088A75F8u, CarParameter_obtain_id, Word, (Game &game, u32 a0)) {
    return __builtin_bswap16(static_cast<u16>((u16_at(game, word(game, a0) + 0x4B8u))));
}

// 0x088A7618 (a0 = object): v0 = the halfword at +0x4BC of the word at +0, bytes swapped.
GT_FUNCTION(0x088A7618u, CarParameter_pp_scratch, Word, (Game &game, u32 a0)) {
    return __builtin_bswap16(static_cast<u16>((u16_at(game, word(game, a0) + 0x4BCu))));
}

// 0x088A7A74 (a0 = out pair, a1 = byte): builds the object with 0x08B2B3EC(0x4D8)+0x088A73E4 (vtable 0x08CC2BE8) or
// 0x08B62344(0x4D8)+0x088A7310, stores it at *out and the 0x08D75F28 one-time table (0x08D75F30, 0x08CC2C00) at out+4,
// then tail calls 0x088A719C(out).
GT_FUNCTION(0x088A7A74u, func_088A7A74, Word, (Game &game, u32 out, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x10u);
    u32 object;
    if (flag != 0u) {
        const u32 allocated = func_08B2B3EC(game, 0x4D8u);
        func_088A73E4(game, allocated);
        put(game, allocated, 0x08CC2BE8u);
        object = allocated;
    } else {
        const u32 allocated = static_cast<u32>(func_08B62344(game, 0x4D8u));
        func_088A7310(game, allocated);
        object = allocated;
    }
    put(game, out, object);
    if (u8_at(game, 0x08D75F28u) == 0u) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D75F28u)) != 0u) {
            put(game, 0x08D75F30u, 0x08CC2C00u);
            func_08B64494(game, 0x08D75F28u);
        }
    }
    put(game, out + 4u, 0x08D75F30u);
    frame.close();
    return CarParameter_clear(game, out);
}

// func_088A7B3C(holder *out, const handle *source, bool pooled): out = a new 1240-byte race object (pooled:
// func_08B2B3EC, func_088A73E4, vtable 0x08CC2BE8; else func_08B62344 / func_088A7310) with the shared
// static 0x08D75F30 (vtable 0x08CC2C00), then func_088A5450(it, the source's object).
GT_FUNCTION(0x088A7B3Cu, func_088A7B3C, Void, (Game &game, u32 out, u32 source, u32 a2)) {
    constexpr u32 kGuard = 0x08D75F28u, kStatic = 0x08D75F30u;
    {
        Frame frame(game, 0x20u);
        u32 object;
        if ((a2 & 0xFFu) != 0u) {
            object = func_08B2B3EC(game, 1240u);
            (void)func_088A73E4(game, object);
            put(game, object, 0x08CC2BE8u);
        } else {
            object = static_cast<u32>(func_08B62344(game, 1240u));
            (void)func_088A7310(game, object);
        }
        put(game, out, object);
        if (u8_at(game, kGuard) == 0u && static_cast<u32>(func_08B6441C(game, kGuard)) != 0u) {
            put(game, kStatic, 0x08CC2C00u);
            (void)func_08B64494(game, kGuard);
        }
    }
    const u32 object = word(game, out);
    const u32 shared = word(game, source);  // both read before out[4] is written
    put(game, out + 4u, kStatic);
    func_088A5450(game, object, shared);
}

GT_FUNCTION(0x088A7C14u, func_088A7C14, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    put(game, a0 + 0x10u, a2);
    put(game, a0 + 0x8u, a1);
}

GT_FUNCTION(0x088A7C5Cu, func_088A7C5C, Void, (Game &)) {
}

GT_FUNCTION(0x088A7C64u, func_088A7C64, Void, (Game &)) {
}

// Pair setters: func_088A7C6C (+0x2C, +0x30), func_088A7C14 (+0x8, +0x10), func_088E7E94 (+0x24, +0x28).
GT_FUNCTION(0x088A7C6Cu, func_088A7C6C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    put(game, a0 + 0x30u, a2);
    put(game, a0 + 0x2Cu, a1);
}

// 0x088A7CE8 (a0 = object, a1 = entity, a2 = id, a3 = another id, f12/f13/f14 = three floats): pushes a 3-row transform built from the
// entity onto the stack at object+0x104, unless that stack is empty and its first entry's float at +0xC is not below f12.
GT_FUNCTION(0x088A7CE8u, func_088A7CE8, Word,
            (Game &game, u32 object, u32 entity, u32 id, u32 other, float value_a, float value_b, float value_c)) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    Frame frame(game, 0xF0u);
    const u32 stack = object + 0x104u;
    if (word(game, stack + 8u) == word(game, stack + 4u)) {
        answer = word(game, object + 0x104u); result = answer;
        kept_v1 = word(game, answer);
        if (!(float_at(game, kept_v1 + 0xCu) < value_a)) return result;
    }
    GuestResult r = call_address(game, 0x08BAE264u, {entity + 0x50u, id});
    put(game, frame.at(0x20u), r.v0);
    put(game, frame.at(0x24u), r.v1);
    r = call_address(game, 0x08BAE250u, {entity + 0x38u, frame.at(0x20u)});
    put(game, frame.at(0x28u), r.v0);
    put(game, frame.at(0x2Cu), r.v1);
    const u32 pair_value = r.v1;
    const u32 pair_low = word(game, pair_value);
    const u32 pair_high = word(game, pair_value + 4u);
    func_08BAE2B0(game, frame.at(0x54u), pair_low, pair_high);
    func_08BAE2FC(game, frame.at(0x30u), word(game, frame.at(0x28u)), frame.at(0x54u));
    const u32 matrix = func_08BAC230(game, entity);
    put(game, frame.at(4u), matrix);
    put(game, frame.at(0x60u), word(game, matrix) ^ (1u << 31));
    put(game, frame.at(0x64u), word(game, matrix + 4u) ^ (1u << 31));
    put(game, frame.at(0x68u), word(game, matrix + 8u) ^ (1u << 31));
    put(game, frame.at(0x6Cu), word(game, matrix + 0xCu));
    r = call_address(game, 0x08BAE278u, {frame.at(0x60u), id});
    put(game, frame.at(0x18u), r.v0);
    put(game, frame.at(0x1Cu), r.v1);
    func_08BAC284(game, frame.at(0x3Cu), r.v0, r.v1);
    r = call_address(game, 0x08BAE278u, {frame.at(0x60u), other});
    put(game, frame.at(0x10u), r.v0);
    put(game, frame.at(0x14u), r.v1);
    func_08BAC284(game, frame.at(0x48u), r.v0, r.v1);
    r = call_address(game, 0x08BAE278u, {frame.at(0x60u), frame.at(0x30u)});
    put(game, frame.at(8u), r.v0);
    put(game, frame.at(0xCu), r.v1);
    r = call_address(game, 0x08BAE28Cu, {frame.at(8u)});
    put(game, frame.at(0u), r.v0);
    func_08BAC284(game, frame.at(0x54u), word(game, r.v0), word(game, r.v0 + 4u));
    func_08BAE364(game, frame.at(0x30u), frame.at(0x54u));
    func_08BAE294(game, frame.at(0x70u), frame.at(0x3Cu));
    func_08BAE294(game, frame.at(0x80u), frame.at(0x30u));
    func_08BAE294(game, frame.at(0x90u), frame.at(0x48u));
    put_float(game, frame.at(0x7Cu), value_a);
    put_float(game, frame.at(0x8Cu), value_b);
    put_float(game, frame.at(0x9Cu), value_c);
    return func_0896108C(game, stack, frame.at(0x70u));
}

// When the matrix at self+0x104 is empty and its holder's vtable float +0xC is not below `near_limit`, returns the holder. Else
// combines the transforms of `second` and `first`, rotates third / fourth / position by the inverse quaternion of `first` and
// passes three 4-vectors (their w from the floats) to func_0896108C(self+0x104, records), returning its result.
GT_FUNCTION(0x088A7F1Cu, func_088A7F1C, Word, (Game &game, u32 self, u32 first, u32 second, u32 third, u32 extra, u32 fourth,
                                                  float near_limit, float second_w, float third_w)) {
    Frame frame(game, 0x110u);
    const u32 matrix = self + 0x104u;
    if (word(game, matrix + 8u) == word(game, matrix + 4u)) {
        const u32 holder = word(game, matrix);
        const u32 table = word(game, holder);
        if (!(float_at(game, table + 0xCu) < near_limit)) return holder;
    }
    // Stores a returned pair in two frame slots.
    const auto spill = [&](u64 result, u32 low_slot, u32 high_slot) {
        put(game, frame.at(low_slot), static_cast<u32>(result));
        put(game, frame.at(high_slot), static_cast<u32>(result >> 32));
    };

    const u64 second_offset = func_08BAE264(game, second + 0x50u, extra);
    spill(second_offset, 0x2Cu, 0x30u);
    spill(second_offset, 0xC0u, 0xC4u);
    const u64 second_transform = func_08BAE250(game, second + 0x38u, frame.at(0x2Cu));
    spill(second_transform, 0x34u, 0x38u);
    spill(second_transform, 0xC0u, 0xC4u);
    const u32 second_record = word(game, frame.at(0x38u));
    func_08BAE2B0(game, frame.at(0x6Cu), word(game, second_record), word(game, second_record + 4u));
    func_08BAE2FC(game, frame.at(0x3Cu), word(game, frame.at(0x34u)), frame.at(0x6Cu));

    const u64 first_offset = func_08BAE264(game, first + 0x50u, third);
    spill(first_offset, 0x1Cu, 0x20u);
    spill(first_offset, 0xC0u, 0xC4u);
    const u64 first_transform = func_08BAE250(game, first + 0x38u, frame.at(0x1Cu));
    spill(first_transform, 0x24u, 0x28u);
    spill(first_transform, 0xC0u, 0xC4u);
    const u32 first_record = word(game, frame.at(0x28u));
    func_08BAE2B0(game, frame.at(0x6Cu), word(game, first_record), word(game, first_record + 4u));
    func_08BAE2FC(game, frame.at(0x48u), word(game, frame.at(0x24u)), frame.at(0x6Cu));
    func_08BAE330(game, frame.at(0x3Cu), frame.at(0x48u));

    const u32 quaternion = func_08BAC230(game, first);
    put(game, frame.at(0u), quaternion);
    put_float(game, frame.at(0x78u), -float_at(game, quaternion));
    put_float(game, frame.at(0x7Cu), -float_at(game, quaternion + 4u));
    put_float(game, frame.at(0x80u), -float_at(game, quaternion + 8u));
    put_float(game, frame.at(0x84u), float_at(game, quaternion + 0xCu));

    // Rotates `vector` by the inverse quaternion into `out`, keeping the returned pair in the frame.
    const auto rotate = [&](u32 vector, u32 out, u32 low_slot, u32 high_slot) {
        const u64 result = func_08BAE278(game, frame.at(0x78u), vector);
        spill(result, 0xC0u, 0xC4u);
        spill(result, low_slot, high_slot);
        func_08BAC284(game, out, static_cast<u32>(result), static_cast<u32>(result >> 32));
    };
    rotate(third, frame.at(0x54u), 0x14u, 0x18u);
    rotate(fourth, frame.at(0x60u), 0xCu, 0x10u);
    rotate(frame.at(0x3Cu), frame.at(0x3Cu), 0x4u, 0x8u);

    func_08BAE294(game, frame.at(0x88u), frame.at(0x54u));
    func_08BAE294(game, frame.at(0x98u), frame.at(0x3Cu));
    func_08BAE294(game, frame.at(0xA8u), frame.at(0x60u));
    put_float(game, frame.at(0x94u), near_limit);
    put_float(game, frame.at(0xA4u), second_w);
    put_float(game, frame.at(0xB4u), third_w);
    return func_0896108C(game, matrix, frame.at(0x88u));
}

} // namespace gt::game
