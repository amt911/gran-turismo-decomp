// Main-session draft batch 2448: functions whose earlier drafts mismatched in the gate, rewritten from tools.disasm.
// Unverified: the differential gate and the boot check are Claude's pass, not this file's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2448 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers the original sets before the jal (a0-a3, t0-t3 in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same with float argument registers (f12-f15) and the callee's v0 / v1 / f0 kept.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                     std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float value : floats) {
        if (freg <= 15u) ctx.fpr[freg++] = value;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The callee-saved registers these bodies use (s0-s7, fp and f20).
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 gpr[9];
    float fpr[1];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) gpr[i] = c.gpr[16u + i];
        gpr[8] = c.gpr[30];
        fpr[0] = c.fpr[20];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = gpr[i];
        ctx.gpr[30] = gpr[8];
        ctx.fpr[20] = fpr[0];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;
};

// 0x08AFDA58 (a0, a1, a2, a3, t0 = the entry list, t1 = the entry count, t2, t3 = two objects, and four stack arguments):
// builds t1 16-byte entries at t0 from the tables at a0+0xD8 / t3+0xD8; returns the stack word the builder leaves at
// the caller's +0x08. The stack block at sp+0x00..0x0C is the builder's outgoing argument area.

} // namespace
} // namespace new_batch_main_2448
} // namespace gt::game

#define NEW2448(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2448::name, gt::ReturnKind::kind)
