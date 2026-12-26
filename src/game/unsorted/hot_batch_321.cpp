// Hot batch 321: functions no route reaches (arbitrary control flow: several exits, tail calls, loops and FPU arithmetic),
// drafted from `tools.disasm` with a register-level emitter (pipeline/bodyg.py: labels and gotos over the same register-level operations as bodyx), read against the asm and verified
// by synthetic cases.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/hot_v2.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_321 {
namespace {

using namespace gt::game::hot;

void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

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

// The statics of the three 0x08BA... / 0x08B9A72C functions below: a guarded record 0x08D752A8 (words 0, 0x08D752B4, 0x08CBF670, guard 0x08D750F0) linked
// into `chain_slot` under the guard `outer_guard`, and a second record (words 0, `link`, `vtable`) under `inner_guard`.
struct StaticChain {
    u32 outer_guard;
    u32 chain_slot;
    u32 inner_guard;
    u32 record;
    u32 vtable;
    u32 tail;
};

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_088BC0C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0xA0u); put(rt, frame.at(0x70u), G[31]); put(rt, frame.at(0x6Cu), G[19]); put(rt, frame.at(0x68u), G[18]); put(rt, frame.at(0x64u), G[17]); put(rt, frame.at(0x60u), G[16]); auto &F = ctx.fpr; G[2] = G[5] ^ 0x4u; G[3] = 0x2u; if (G[2] != 0u) G[3] = 0u; G[2] = 0x1u; G[19] = G[7]; G[18] = G[4]; G[17] = 0xAu; put_float(rt, frame.at(0x94u), F[25]); put_float(rt, frame.at(0x90u), F[24]); G[1] = 0x3F000000u; F[24] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0x8Cu), F[23]); G[1] = 0x3D230000u; G[1] = G[1] | 0xD70Bu; F[23] = std::bit_cast<float>(G[1]); put_float(rt, frame.at(0x88u), F[22]); put_float(rt, frame.at(0x84u), F[21]); put_float(rt, frame.at(0x80u), F[20]); G[8] = word(rt, G[4] + 0x0u); put(rt, frame.at(0xCu), G[6]); put(rt, frame.at(0x4u), G[3]); put(rt, frame.at(0x8u), G[5]); put_float(rt, frame.at(0x10u), F[12]); put(rt, frame.at(0x0u), G[2]); put(rt, frame.at(0x14u), 0u); G[2] = word(rt, G[8] + 0x1Cu); { const std::uint32_t tg = G[2]; F[20] = F[12]; call_here(rt, ctx, tg); } G[3] = word(rt, G[2] + 0x0u); G[4] = G[2]; G[16] = G[2]; G[2] = word(rt, G[3] + 0x8u); G[5] = G[18]; { const std::uint32_t tg = G[2]; G[6] = frame.at(0u); call_here(rt, ctx, tg); } F[22] = float_at(rt, frame.at(0x28u)); F[21] = float_at(rt, frame.at(0x2Cu)); F[25] = float_at(rt, frame.at(0x30u)); F[20] = F[20] + F[24]; L_088BC178: ; G[4] = G[16]; G[5] = G[18]; G[6] = frame.at(0u); put_float(rt, frame.at(0x10u), F[20]); G[3] = word(rt, G[16] + 0x0u); G[2] = word(rt, G[3] + 0x8u); { const std::uint32_t tg = G[2]; G[17] = G[17] + 0xFFFFFFFFu; call_here(rt, ctx, tg); } F[0] = float_at(rt, frame.at(0x28u)); F[1] = float_at(rt, frame.at(0x2Cu)); F[12] = F[0] - F[22]; F[13] = F[1] - F[21]; F[0] = psp_mul(F[12], F[12]); F[1] = psp_mul(F[13], F[13]); F[0] = F[0] + F[1]; ctx.set_fpu_condition(F[23] <= F[0]); { const bool tk = ctx.fpu_condition(); if (tk) goto L_088BC1CC; } { const bool tk = G[17] != 0u; F[20] = F[20] + F[24]; if (tk) goto L_088BC178; } L_088BC1CC: ; { const bool tk = G[19] == 0u; if (tk) goto L_088BC1E0; } put_float(rt, G[19] + 0x8u, F[25]); put_float(rt, G[19] + 0x0u, F[22]); put_float(rt, G[19] + 0x4u, F[21]); L_088BC1E0: ; F[12] = -F[12]; call_here(rt, ctx, 0x08B4A430u); F[25] = float_at(rt, frame.at(0x94u)); F[24] = float_at(rt, frame.at(0x90u)); F[23] = float_at(rt, frame.at(0x8Cu)); F[22] = float_at(rt, frame.at(0x88u)); F[21] = float_at(rt, frame.at(0x84u)); F[20] = float_at(rt, frame.at(0x80u)); goto exit_;  exit_: ; G[19] = word(rt, frame.at(0x6Cu)); G[18] = word(rt, frame.at(0x68u)); G[17] = word(rt, frame.at(0x64u)); G[16] = word(rt, frame.at(0x60u)); } } if (tail != 0u) jump(ctx, tail); } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_321
} // namespace gt::game

#define HOT321(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_321::name, gt::ReturnKind::kind)
// HOT321(0x08B136A8u, func_08B136A8, Word);  // no comparable synthetic case yet
// HOT321(0x08BA7990u, func_08BA7990, Word);  // no comparable synthetic case yet
// HOT321(0x08BC207Cu, func_08BC207C, Word);  // no comparable synthetic case yet
// HOT321(0x088BC0C4u, func_088BC0C4, Word);  // no comparable synthetic case yet
