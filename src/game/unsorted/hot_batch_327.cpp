// Hot batch 327: functions no route reaches (arbitrary control flow: several exits, tail calls, loops and FPU arithmetic),
// drafted from `tools.disasm` with a register-level emitter (pipeline/bodyg.py: labels and gotos over the same register-level operations as bodyx), read against the asm and verified
// by synthetic cases.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_327 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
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

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

// The single-precision float of a soft-float value (class, sign, exponent, mantissa with seven guard bits), rounded to nearest even as 0x08B72564 does it: classes 0 and 1 give an infinity
// with the mantissa bits kept (a NaN), 4 an infinity, 2 zero, the rest a number whose exponent below -126 is shifted into a denormal and from 128 up is an infinity.
struct PackedFloat {
    u32 bits;
    u32 mantissa;
};
// 0x088AC8F0 (a0 = the object): the step (+0x18 - +4) times the scale at +0x434 is put through 0x08B4A560 on the vector at +0x2C (copied from +0x3C / +0x40), its two scaled components (+0x44 / +0x48) go to +0x34 / +0x38, the
// vector at +0x1C (copied from +8 / +0xC) is combined by 0x08B4AC0C, the box at +0x4C..+0x58 is the corners (+8 or +0x1C and +0xC or +0x20, widened by +0x3C4, ordered by the signs of +0x2C and +0x30) and
// its extents go to +0x5C / +0x60; 0x088AB798(object, object + 0x18, 0) runs and three flag bytes (+0x439 .. +0x43B) are cleared.
void update_scaled_box(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {52u, 0x20u}});
    const u32 vector_a = self + 0x2Cu;
    const u32 vector_b = self + 0x1Cu;
    float step = float_at(rt, self + 0x18u) - float_at(rt, self + 4u);
    const float scale = float_at(rt, self + 0x434u);
    const float first = float_at(rt, self + 0x3Cu);
    const float second = float_at(rt, self + 0x40u);
    step = psp_mul(step, scale);
    put_float(rt, vector_a, first);
    put_float(rt, vector_a + 4u, second);
    ctx.fpr[12] = step;
    ctx.fpr[20] = step;
    call_set(rt, ctx, 0x08B4A560u, {vector_a});
    const float scaled_y = psp_mul(step, float_at(rt, self + 0x48u));
    const float scaled_x = psp_mul(step, float_at(rt, self + 0x44u));
    ctx.fpr[20] = scaled_y;
    put_float(rt, vector_b, float_at(rt, self + 8u));
    put_float(rt, self + 0x34u, scaled_x);
    put_float(rt, self + 0x38u, scaled_y);
    put_float(rt, vector_b + 4u, float_at(rt, self + 0xCu));
    call_set(rt, ctx, 0x08B4AC0Cu, {vector_b, vector_b, vector_a});
    put_float(rt, self + 0x24u, float_at(rt, self + 0x10u) + float_at(rt, self + 0x34u));
    put_float(rt, self + 0x28u, float_at(rt, self + 0x14u) + float_at(rt, self + 0x38u));
    const float sign_x = float_at(rt, self + 0x2Cu);
    const float low_x = float_at(rt, self + 8u);
    const float high_y = float_at(rt, self + 0xCu);
    const float low_y = float_at(rt, self + 0x20u);
    const float high_x = float_at(rt, self + 0x1Cu);
    const float margin = float_at(rt, self + 0x3C4u);
    float corner_a;
    float corner_b;
    if (sign_x < 0.0f) {
        corner_a = high_x - margin;
        corner_b = low_x + margin;
    } else {
        corner_a = low_x - margin;
        corner_b = high_x + margin;
    }
    float corner_c;
    float corner_d;
    if (float_at(rt, self + 0x30u) < 0.0f) {
        corner_c = high_y + margin;
        corner_d = low_y - margin;
    } else {
        corner_c = low_y + margin;
        corner_d = high_y - margin;
    }
    put_float(rt, self + 0x4Cu, corner_a);
    put_float(rt, self + 0x50u, corner_d);
    put_float(rt, self + 0x54u, corner_b);
    put_float(rt, self + 0x58u, corner_c);
    put_float(rt, self + 0x5Cu, float_at(rt, self + 0x54u) - float_at(rt, self + 0x4Cu));
    put_float(rt, self + 0x60u, float_at(rt, self + 0x58u) - float_at(rt, self + 0x50u));
    ctx.gpr[3] = self + 0x4Cu;
    call_set(rt, ctx, 0x088AB798u, {self, self + 0x18u, 0u});
    rt.memory().store8(self + 0x43Bu, 0u);
    rt.memory().store8(self + 0x439u, 0u);
    rt.memory().store8(self + 0x43Au, 0u);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_088AC8F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { update_scaled_box(rt, ctx); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_327
} // namespace gt::game

#define HOT327(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_327::name, gt::ReturnKind::kind)
// HOT327(0x08872940u, func_08872940, Word);  // no comparable synthetic case yet
HOT327(0x088AC8F0u, func_088AC8F0, Word);
// HOT327(0x089AFC78u, func_089AFC78, Word);  // no comparable synthetic case yet
// HOT327(0x08AAAB6Cu, func_08AAAB6C, Word);  // no comparable synthetic case yet
// HOT327(0x089795ACu, func_089795AC, Word);  // no comparable synthetic case yet
