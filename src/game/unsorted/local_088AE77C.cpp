// Functions that share the helpers of this file.
#include "gt/functions/088A.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void put_slot(Runtime &rt, const GuestFrame &frame, u32 offset, float value) {
    put_float(rt, frame.at(offset), value);
}

} // namespace

// 0x088AE77C (a0 = object): advances one object's motion state. It builds a rotation basis at sp+0x5C, the
// per-index record's transform at sp+0x30 (0x088AB868), a scaled vector (0x08B4A560), a direction at sp+0x28
// (0x088AD4C4), a second at sp+0x40 (0x088ACA78) and a third at sp+0x38 (0x08B4AD90), combines them
// (0x088AD340), marks and seeds the per-index record at +0x90..+0x98, scales and clamps the accumulator at +0x44,
// builds a matrix at sp+0xD0, applies four rotations to it, multiplies it twice into sp+0xBC and writes the
// resulting axis at +0x40C..+0x414 and +0x418; then, when the pointer at +0x3FC is set, it turns yaw/pitch/roll
// into a matrix at sp+0xBC and writes the position at +0x400..+0x408. f0 returns the square root of 0x08B4A708's
// measurement. The scratch floats live in the frame at the offsets the original uses.
GT_FUNCTION(0x088AE77Cu, func_088AE77C, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x150u);
    const u32 self_3c = self + 0x3Cu;
    func_08B67C24(game, frame.at(0u), frame.at(4u), float_at(game, self + 0x14u));  // a1 = sp+4 (the cosine out), set at 0x088AE784
    const float base_0 = float_at(game, frame.at(0u));
    const float base_1 = float_at(game, frame.at(4u));
    put_slot(game, frame, 0x60u, base_0);
    put_slot(game, frame, 0x64u, -base_0);
    put_slot(game, frame, 0x54u, -base_0);
    put_slot(game, frame, 0x68u, base_1);
    put_slot(game, frame, 0x4Cu, base_1);
    put_slot(game, frame, 0x50u, base_0);
    put_slot(game, frame, 0x58u, base_1);
    put_slot(game, frame, 0x5Cu, base_1);
    func_08B4D0C8(game, frame.at(0x5Cu));
    const u32 index = word(game, self + 0x3E8u);
    const u32 record_40 = self + (index << 5) + (index << 3);  // index * 40
    func_088AB868(game, frame.at(0x30u), frame.at(0x4Cu), record_40 + 0x284u);
    put_slot(game, frame, 0x10u, float_at(game, frame.at(0x30u)));
    put_slot(game, frame, 0x14u, float_at(game, frame.at(0x34u)));
    func_08B4A560(game, frame.at(0x10u), float_at(game, self + 0x48u));
    put_slot(game, frame, 0x18u, float_at(game, self + 0x3Cu));
    put_slot(game, frame, 0x1Cu, float_at(game, self + 0x40u));
    func_08B4AC30(game, frame.at(0x18u), frame.at(0x18u), frame.at(0x10u));
    put_slot(game, frame, 0x28u, float_at(game, frame.at(0x18u)));
    put_slot(game, frame, 0x2Cu, float_at(game, frame.at(0x1Cu)));
    func_088AD4C4(game, self, frame.at(0x20u), frame.at(0x4Cu), frame.at(0x28u));
    func_088ACA78(game, self, frame.at(0x20u), frame.at(0x28u), frame.at(0x40u));
    func_08B4AD90(game, frame.at(0x38u), frame.at(0x5Cu), frame.at(0x20u));
    put_slot(game, frame, 0x24u, float_at(game, frame.at(0x24u)) + float_at(game, frame.at(0x44u)));
    put_slot(game, frame, 0x20u, float_at(game, frame.at(0x20u)) + float_at(game, frame.at(0x40u)));
    func_088AD340(game, self);
    const u32 index_after = word(game, self + 0x3E8u);
    const u32 record_68 = self + (index_after << 6) + (index_after << 2);  // index * 68
    put(game, record_68 + 0x84u, word(game, record_68 + 0x84u) | 1u);
    if (word(game, record_68 + 0x98u) == 0u) {
        put(game, record_68 + 0x98u, word(game, self + 0x3ECu));
        put_float(game, record_68 + 0x90u, float_at(game, self + 0x3E0u));
        put_float(game, record_68 + 0x94u, float_at(game, self + 0x3E4u));
    }
    const float rate = float_at(game, self + 0x42Cu);
    put_slot(game, frame, 0x8u, float_at(game, frame.at(0x20u)));
    put_slot(game, frame, 0xCu, float_at(game, frame.at(0x24u)));
    func_08B4A560(game, frame.at(0x8u), 1.0f / rate);  // asm 0x088AE964: div.s f12, 1.0, f12 (f12 = 1 / rate)
    func_08B4AC0C(game, self_3c, self_3c, frame.at(0x8u));
    const float before = float_at(game, self + 0x44u);
    const float updated = before + hot::psp_mul(float_at(game, frame.at(0x48u)), 1.0f / float_at(game, self + 0x42Cu));
    put_float(game, self + 0x44u, updated);
    if (0.0f <= before) {
        if (updated < 0.0f) put_float(game, self + 0x44u, 0.0f);
    } else if (0.0f < updated) {
        put_float(game, self + 0x44u, 0.0f);
    }
    const float axis_x = float_at(game, record_68 + 0x90u);
    const float axis_z = float_at(game, record_68 + 0x94u);
    put_slot(game, frame, 0x70u, 0.0f);
    put_slot(game, frame, 0x6Cu, -axis_z);
    put_slot(game, frame, 0x74u, -axis_x);
    put_slot(game, frame, 0x78u, 0.0f);
    func_08B4E648(game, frame.at(0xD0u));
    const float angle_1 = func_08956408(game, word(game, self + 0x3FCu), 0.0f);
    func_08B4F3B0(game, frame.at(0xD0u), angle_1);
    const float angle_2 = func_08956338(game, word(game, self + 0x3FCu), 0.0f);
    func_08B4F2E4(game, frame.at(0xD0u), angle_2);
    const float angle_3 = func_089563A0(game, word(game, self + 0x3FCu), 0.0f);
    func_08B4F47C(game, frame.at(0xD0u), -angle_3);
    func_08B4E724(game, frame.at(0xD0u), frame.at(0xD0u));
    put_slot(game, frame, 0x7Cu, float_at(game, frame.at(0xD4u)));
    put_slot(game, frame, 0x80u, float_at(game, frame.at(0xE4u)));
    put_slot(game, frame, 0x84u, float_at(game, frame.at(0xF4u)));
    put_slot(game, frame, 0x88u, float_at(game, frame.at(0x104u)));
    func_08B4A82C(game, frame.at(0xBCu), frame.at(0x6Cu), frame.at(0x7Cu));
    put_slot(game, frame, 0x8Cu, float_at(game, frame.at(0xBCu)));
    put_slot(game, frame, 0x90u, float_at(game, frame.at(0xC0u)));
    put_slot(game, frame, 0x94u, float_at(game, frame.at(0xC4u)));
    func_08B4A82C(game, frame.at(0xBCu), frame.at(0x7Cu), frame.at(0x8Cu));
    // The original keeps self + 0x40C in a register and stores at +0, +4 and +8 of it.
    put_float(game, self + 0x40Cu, float_at(game, frame.at(0xBCu)));
    put_float(game, self + 0x40Cu + 8u, float_at(game, frame.at(0xC4u)));
    put_float(game, self + 0x40Cu + 4u, float_at(game, frame.at(0xC0u)));
    put_slot(game, frame, 0xA4u, float_at(game, frame.at(0xC4u)));
    put_slot(game, frame, 0xA0u, float_at(game, frame.at(0xC0u)));
    put_slot(game, frame, 0x9Cu, float_at(game, frame.at(0xBCu)));
    put_slot(game, frame, 0xA8u, 0.0f);
    const float probe = func_08B4ABCC(game, frame.at(0x20u), frame.at(0x20u));
    put_float(game, self + 0x418u, probe);
    put_slot(game, frame, 0xB0u, float_at(game, self + 0x44u));
    put_slot(game, frame, 0xACu, 0.0f);
    put_slot(game, frame, 0xB4u, 0.0f);
    put_slot(game, frame, 0xB8u, 0.0f);
    const float measured = func_08B4A7EC(game, frame.at(0x9Cu), frame.at(0xACu));
    const float speed = float_at(game, self + 0x44u);
    if (0.0f < speed && measured < 0.0f) put_float(game, self + 0x44u, speed + hot::psp_mul(measured, speed));
    const u32 index_advance = word(game, self + 0x3E8u);
    const u32 record_advance = self + (index_advance << 5) + (index_advance << 3);  // index * 40
    const float advance_base = float_at(game, self + 0x48u);
    const float advance = func_08B4ABEC(game, record_advance + 0x284u, frame.at(0x38u));
    put_float(game, self + 0x48u, advance_base + hot::psp_mul(advance, 1.0f / float_at(game, self + 0x430u)));
    if (word(game, self + 0x3FCu) != 0u) {
        const u32 index_entry = word(game, self + 0x3E8u);
        const u32 record_entry = self + (index_entry << 6) + (index_entry << 2);  // index * 68
        const float entry_0 = float_at(game, record_entry + 0x68u);
        const float entry_1 = float_at(game, record_entry + 0x64u);
        put_slot(game, frame, 0x70u, 0.0f);
        put_slot(game, frame, 0x6Cu, entry_1);
        put_slot(game, frame, 0x74u, -entry_0);
        const float yaw = func_08956200(game, word(game, self + 0x3FCu), 0.0f);
        const float pitch = func_089562D0(game, word(game, self + 0x3FCu), 0.0f);
        const float roll = func_08956268(game, word(game, self + 0x3FCu), 0.0f);
        func_08B4CBDC(game, frame.at(0xBCu), yaw, pitch, -roll);
        func_08B4BAA8(game, frame.at(0xBCu), frame.at(0x6Cu));
        const float x = float_at(game, frame.at(0x6Cu)) + float_at(game, self + 0x1Cu);
        put_float(game, self + 0x400u, x);
        const float y = float_at(game, frame.at(0x70u)) + float_at(game, self + 0x24u);
        const float reach = func_089552E8(game, word(game, self + 0x3FCu));
        // s0 = self + 0x400 in the original; +4 and +8 are stores off it.
        put_float(game, self + 0x400u + 4u, y + hot::psp_mul(reach, float_of(0x3E99999Au)));
        put_float(game, self + 0x400u + 8u, float_at(game, frame.at(0x74u)) - float_at(game, self + 0x20u));
        put8(game, self + 0x43Fu, 1u);
    }
    const float length = func_08B4A708(game, frame.at(0x20u));
    return std::sqrt(length);
}

} // namespace gt::game
