// Fuzz-found draft, fixed against the asm and verified by synthetic cases (hand-built object, config/synth_corpus/088AE77C.txt).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088AE77C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original's `jal` sets them (a0-a3, t0-t3 in order);
// v0 / v1 / f0 afterwards are the callee's, as after the call.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// The callee-saved registers a function keeps live, given back when it returns (its epilogue reloads them).
class SavedRegs {
public:
    SavedRegs(AllegrexContext &ctx, std::initializer_list<unsigned> registers) : ctx_(ctx), count_(0) {
        for (const unsigned reg : registers) {
            entry_[count_].reg = reg;
            if (reg < 32u) entry_[count_].value = ctx.gpr[reg];  // (the draft's ?: promoted a gpr to float and rounded s0)
            else entry_[count_].value = std::bit_cast<u32>(ctx.fpr[reg - 32u]);
            ++count_;
        }
    }
    ~SavedRegs() {
        for (unsigned i = count_; i > 0u; --i) {
            if (entry_[i - 1u].reg < 32u) ctx_.gpr[entry_[i - 1u].reg] = entry_[i - 1u].value;
            else ctx_.fpr[entry_[i - 1u].reg - 32u] = std::bit_cast<float>(entry_[i - 1u].value);
        }
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    struct Entry {
        unsigned reg;
        u32 value;  // float registers keep their bits
    };
    AllegrexContext &ctx_;
    Entry entry_[24]{};
    unsigned count_;
};

float bits_float(u32 bits) { return std::bit_cast<float>(bits); }

// A guest call with float arguments ($f12, $f13, ...) and/or a float result; $f0 / v0 afterwards are the
// callee's.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
float slot(Runtime &rt, const GuestFrame &frame, u32 offset) { return float_at(rt, frame.at(offset)); }
void put_slot(Runtime &rt, const GuestFrame &frame, u32 offset, float value) { put_float(rt, frame.at(offset), value); }



// 0x088AE77C (a0 = object): advances one object's motion state. It builds a rotation basis at sp+0x5C, the
// per-index record's transform at sp+0x30 (0x088AB868), a scaled vector (0x08B4A560), a direction at sp+0x28
// (0x088AD4C4), a second at sp+0x40 (0x088ACA78) and a third at sp+0x38 (0x08B4AD90), combines them
// (0x088AD340), marks and seeds the per-index record at +0x90..+0x98, scales and clamps the accumulator at +0x44,
// builds a matrix at sp+0xD0, applies four rotations to it, multiplies it twice into sp+0xBC and writes the
// resulting axis at +0x40C..+0x414 and +0x418; then, when the pointer at +0x3FC is set, it turns yaw/pitch/roll
// into a matrix at sp+0xBC and writes the position at +0x400..+0x408. f0 returns the square root of 0x08B4A708's
// measurement. The scratch floats live in the frame at the offsets the original uses.
void func_088AE77C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x150u);
    SavedRegs saved(ctx, {16u, 17u, 18u, 19u, 20u, 21u, 22u, 23u, 52u, 53u});
    const u32 self = ctx.gpr[4];
    const u32 self_3c = self + 0x3Cu;
    (void)call_float(rt, ctx, 0x08B67C24u, {frame.at(0u), frame.at(4u)}, {float_at(rt, self + 0x14u)});  // a1 = sp+4 (the cosine out), set at 0x088AE784
    const float base_0 = slot(rt, frame, 0u);
    const float base_1 = slot(rt, frame, 4u);
    put_slot(rt, frame, 0x60u, base_0);
    put_slot(rt, frame, 0x64u, -base_0);
    put_slot(rt, frame, 0x54u, -base_0);
    put_slot(rt, frame, 0x68u, base_1);
    put_slot(rt, frame, 0x4Cu, base_1);
    put_slot(rt, frame, 0x50u, base_0);
    put_slot(rt, frame, 0x58u, base_1);
    put_slot(rt, frame, 0x5Cu, base_1);
    (void)call_set(rt, ctx, 0x08B4D0C8u, {frame.at(0x5Cu)});
    const u32 index = word(rt, self + 0x3E8u);
    const u32 record_40 = self + (index << 5) + (index << 3);  // index * 40
    const u32 record_68 = self + (index << 6) + (index << 2);  // index * 68
    (void)call_set(rt, ctx, 0x088AB868u, {frame.at(0x30u), frame.at(0x4Cu), record_40 + 0x284u});
    put_slot(rt, frame, 0x10u, slot(rt, frame, 0x30u));
    put_slot(rt, frame, 0x14u, slot(rt, frame, 0x34u));
    (void)call_float(rt, ctx, 0x08B4A560u, {frame.at(0x10u)}, {float_at(rt, self + 0x48u)});
    put_slot(rt, frame, 0x18u, float_at(rt, self + 0x3Cu));
    put_slot(rt, frame, 0x1Cu, float_at(rt, self + 0x40u));
    (void)call_set(rt, ctx, 0x08B4AC30u, {frame.at(0x18u), frame.at(0x18u), frame.at(0x10u)});
    put_slot(rt, frame, 0x28u, slot(rt, frame, 0x18u));
    put_slot(rt, frame, 0x2Cu, slot(rt, frame, 0x1Cu));
    (void)call_set(rt, ctx, 0x088AD4C4u, {self, frame.at(0x20u), frame.at(0x4Cu), frame.at(0x28u)});
    (void)call_set(rt, ctx, 0x088ACA78u, {self, frame.at(0x20u), frame.at(0x28u), frame.at(0x40u)});
    (void)call_set(rt, ctx, 0x08B4AD90u, {frame.at(0x38u), frame.at(0x5Cu), frame.at(0x20u)});
    put_slot(rt, frame, 0x24u, slot(rt, frame, 0x24u) + slot(rt, frame, 0x44u));
    put_slot(rt, frame, 0x20u, slot(rt, frame, 0x20u) + slot(rt, frame, 0x40u));
    (void)call_set(rt, ctx, 0x088AD340u, {self});
    put(rt, record_68 + 0x84u, word(rt, record_68 + 0x84u) | 1u);
    if (word(rt, record_68 + 0x98u) == 0u) {
        put(rt, record_68 + 0x98u, word(rt, self + 0x3ECu));
        put_float(rt, record_68 + 0x90u, float_at(rt, self + 0x3E0u));
        put_float(rt, record_68 + 0x94u, float_at(rt, self + 0x3E4u));
    }
    const float rate = float_at(rt, self + 0x42Cu);
    put_slot(rt, frame, 0x8u, slot(rt, frame, 0x20u));
    put_slot(rt, frame, 0xCu, slot(rt, frame, 0x24u));
    (void)call_float(rt, ctx, 0x08B4A560u, {frame.at(0x8u)}, {1.0f / rate});  // asm 0x088AE964: div.s f12, 1.0, f12 (f12 = 1 / rate)
    (void)call_set(rt, ctx, 0x08B4AC0Cu, {self_3c, self_3c, frame.at(0x8u)});
    const float before = float_at(rt, self + 0x44u);
    const float updated = before + psp_mul(slot(rt, frame, 0x48u), 1.0f / float_at(rt, self + 0x42Cu));
    put_float(rt, self + 0x44u, updated);
    if (0.0f <= before) {
        if (updated < 0.0f) put_float(rt, self + 0x44u, 0.0f);
    } else if (0.0f < updated) {
        put_float(rt, self + 0x44u, 0.0f);
    }
    const float axis_x = float_at(rt, record_68 + 0x90u);
    const float axis_z = float_at(rt, record_68 + 0x94u);
    put_slot(rt, frame, 0x70u, 0.0f);
    put_slot(rt, frame, 0x6Cu, -axis_z);
    put_slot(rt, frame, 0x74u, -axis_x);
    put_slot(rt, frame, 0x78u, 0.0f);
    (void)call_set(rt, ctx, 0x08B4E648u, {frame.at(0xD0u)});
    const float angle_1 = call_float(rt, ctx, 0x08956408u, {word(rt, self + 0x3FCu)}, {0.0f});
    (void)call_float(rt, ctx, 0x08B4F3B0u, {frame.at(0xD0u)}, {angle_1});
    const float angle_2 = call_float(rt, ctx, 0x08956338u, {word(rt, self + 0x3FCu)}, {0.0f});
    (void)call_float(rt, ctx, 0x08B4F2E4u, {frame.at(0xD0u)}, {angle_2});
    const float angle_3 = call_float(rt, ctx, 0x089563A0u, {word(rt, self + 0x3FCu)}, {0.0f});
    (void)call_float(rt, ctx, 0x08B4F47Cu, {frame.at(0xD0u)}, {-angle_3});
    (void)call_set(rt, ctx, 0x08B4E724u, {frame.at(0xD0u), frame.at(0xD0u)});
    put_slot(rt, frame, 0x7Cu, slot(rt, frame, 0xD4u));
    put_slot(rt, frame, 0x80u, slot(rt, frame, 0xE4u));
    put_slot(rt, frame, 0x84u, slot(rt, frame, 0xF4u));
    put_slot(rt, frame, 0x88u, slot(rt, frame, 0x104u));
    (void)call_set(rt, ctx, 0x08B4A82Cu, {frame.at(0xBCu), frame.at(0x6Cu), frame.at(0x7Cu)});
    put_slot(rt, frame, 0x8Cu, slot(rt, frame, 0xBCu));
    put_slot(rt, frame, 0x90u, slot(rt, frame, 0xC0u));
    put_slot(rt, frame, 0x94u, slot(rt, frame, 0xC4u));
    (void)call_set(rt, ctx, 0x08B4A82Cu, {frame.at(0xBCu), frame.at(0x7Cu), frame.at(0x8Cu)});
    // The original keeps self + 0x40C in a register and stores at +0, +4 and +8 of it.
    put_float(rt, self + 0x40Cu, slot(rt, frame, 0xBCu));
    put_float(rt, self + 0x40Cu + 8u, slot(rt, frame, 0xC4u));
    put_float(rt, self + 0x40Cu + 4u, slot(rt, frame, 0xC0u));
    put_slot(rt, frame, 0xA4u, slot(rt, frame, 0xC4u));
    put_slot(rt, frame, 0xA0u, slot(rt, frame, 0xC0u));
    put_slot(rt, frame, 0x9Cu, slot(rt, frame, 0xBCu));
    put_slot(rt, frame, 0xA8u, 0.0f);
    const float probe = call_float(rt, ctx, 0x08B4ABCCu, {frame.at(0x20u), frame.at(0x20u)});
    put_float(rt, self + 0x418u, probe);
    put_slot(rt, frame, 0xB0u, float_at(rt, self + 0x44u));
    put_slot(rt, frame, 0xACu, 0.0f);
    put_slot(rt, frame, 0xB4u, 0.0f);
    put_slot(rt, frame, 0xB8u, 0.0f);
    const float measured = call_float(rt, ctx, 0x08B4A7ECu, {frame.at(0x9Cu), frame.at(0xACu)});
    const float speed = float_at(rt, self + 0x44u);
    if (0.0f < speed && measured < 0.0f) put_float(rt, self + 0x44u, speed + psp_mul(measured, speed));
    const float advance = call_float(rt, ctx, 0x08B4ABECu, {record_40 + 0x284u, frame.at(0x38u)});
    put_float(rt, self + 0x48u, float_at(rt, self + 0x48u) + psp_mul(advance, 1.0f / float_at(rt, self + 0x430u)));
    if (word(rt, self + 0x3FCu) != 0u) {
        const float entry_0 = float_at(rt, record_68 + 0x68u);
        const float entry_1 = float_at(rt, record_68 + 0x64u);
        put_slot(rt, frame, 0x70u, 0.0f);
        put_slot(rt, frame, 0x6Cu, entry_1);
        put_slot(rt, frame, 0x74u, -entry_0);
        const float yaw = call_float(rt, ctx, 0x08956200u, {word(rt, self + 0x3FCu)}, {0.0f});
        const float pitch = call_float(rt, ctx, 0x089562D0u, {word(rt, self + 0x3FCu)}, {0.0f});
        const float roll = call_float(rt, ctx, 0x08956268u, {word(rt, self + 0x3FCu)}, {0.0f});
        (void)call_float(rt, ctx, 0x08B4CBDCu, {frame.at(0xBCu)}, {yaw, pitch, -roll});
        (void)call_set(rt, ctx, 0x08B4BAA8u, {frame.at(0xBCu), frame.at(0x6Cu)});
        const float x = slot(rt, frame, 0x6Cu) + float_at(rt, self + 0x1Cu);
        put_float(rt, self + 0x400u, x);
        const float y = slot(rt, frame, 0x70u) + float_at(rt, self + 0x24u);
        const float reach = call_float(rt, ctx, 0x089552E8u, {word(rt, self + 0x3FCu)});
        // s0 = self + 0x400 in the original; +4 and +8 are stores off it.
        put_float(rt, self + 0x400u + 4u, y + psp_mul(reach, bits_float(0x3E99999Au)));
        put_float(rt, self + 0x400u + 8u, slot(rt, frame, 0x74u) - float_at(rt, self + 0x20u));
        rt.memory().store8(self + 0x43Fu, 1u);
    }
    const float length = call_float(rt, ctx, 0x08B4A708u, {frame.at(0x20u)});
    ctx.fpr[0] = std::sqrt(length);
}

} // namespace
} // namespace big_088AE77C
} // namespace gt::game

#define BIG16(address, name, kind) GT_DECOMP(address, gt::game::big_088AE77C::name, gt::ReturnKind::kind)
BIG16(0x088AE77Cu, func_088AE77C, Float);
