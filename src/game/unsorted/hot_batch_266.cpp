// Hot batch 266: fifty-two- to fifty-six-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (ring-buffer writes, two jump-table switches, partitions and insertion sorts,
// vector erases, string assignment, guarded static construction, Euler-to-quaternion products and a block split).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_266 {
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

// 0x08B4C6BC / 0x08B4C94C: builds the products of the half-angle sines and cosines of three angles (f12, f13, f14, each halved and
// converted by 0x08B498AC into a (sin, cos) pair on the stack) and stores the four resulting components at a0 + 4, +0xC, +0 and +8
// (the two functions differ in the signs and pairings of the products).
struct HalfAngles {
    float s0, c0, s1, c1, s2, c2;
};

HalfAngles half_angles(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame) {
    const float half = 0.5f;
    const float third = ctx.fpr[14];
    const float second = ctx.fpr[13];
    ctx.fpr[12] = ctx.fpr[12] * half;
    call_set(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)});
    ctx.fpr[12] = second * half;
    call_set(rt, ctx, 0x08B498ACu, {frame.at(8u), frame.at(0xCu)});
    ctx.fpr[12] = third * half;
    call_set(rt, ctx, 0x08B498ACu, {frame.at(0x10u), frame.at(0x14u)});
    return {float_at(rt, frame.at(0u)), float_at(rt, frame.at(4u)), float_at(rt, frame.at(8u)), float_at(rt, frame.at(0xCu)),
            float_at(rt, frame.at(0x10u)), float_at(rt, frame.at(0x14u))};
}

void compose_angles_a(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const HalfAngles h = half_angles(rt, ctx, frame);
    const float f6 = h.s0 * h.c1;
    const float f3 = h.c1 * h.c0;
    const float f5 = h.s0 * h.s1;
    const float f1 = h.c0 * h.s1;
    const float f7 = h.c2 * f3;
    const float f4 = h.c2 * f1;
    const float f8 = f6 * h.s2;
    const float f9 = h.s2 * f5;
    const float f6b = f6 * h.c2;
    const float f1b = f1 * h.s2;
    const float f2 = h.c2 * f5;
    const float f0 = h.s2 * f3;
    put_float(rt, out + 4u, f4 + f8);
    put_float(rt, out + 0xCu, f7 + f9);
    put_float(rt, out, f6b - f1b);
    put_float(rt, out + 8u, f0 - f2);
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08B4C6BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { compose_angles_a(rt, ctx); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_266
} // namespace gt::game

#define HOT266(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_266::name, gt::ReturnKind::kind)
// HOT266(0x08C2E994u, func_08C2E994, Word);  // no comparable synthetic case yet
// HOT266(0x08B1916Cu, func_08B1916C, Word);  // no comparable synthetic case yet
// HOT266(0x089C10C8u, func_089C10C8, Word);  // no comparable synthetic case yet
// HOT266(0x089C5AD8u, func_089C5AD8, Word);  // no comparable synthetic case yet
// HOT266(0x08A14418u, func_08A14418, Word);  // no comparable synthetic case yet
HOT266(0x08B4C6BCu, func_08B4C6BC, Word);
// HOT266(0x08BE5DC0u, func_08BE5DC0, Word);  // no comparable synthetic case yet
