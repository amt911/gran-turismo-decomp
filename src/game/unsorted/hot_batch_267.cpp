// Hot batch 267: fifty-six- to fifty-eight-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (Euler-to-quaternion variants, guarded static construction, a float ratio, heap
// pushes, element copies with and without alignment, list relinks and handle-guarded calls through temporaries).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_267 {
namespace {

using namespace gt::game::hot;

void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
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

// The callee-saved registers (s0-s7, f20-f31) a function keeps values in: the rewrite sets them as the asm does, because the callees of the
// original can read them (FINDINGS, batch 65: 0x0882D838), and puts the caller's values back when it returns.
class SavedRegisters {
public:
    explicit SavedRegisters(psprecomp::AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    float fpr_[12];
};

// 0x08B4CA94 / 0x08B4CD24: the quaternion-like product of the half-angle sines and cosines of three angles (f12, f13, f14, each halved and
// converted by 0x08B498AC into a (sin, cos) pair on the stack), stored at a0 + 4, +0xC, +0 and +8; the two functions differ in which
// of the four sums are differences.
struct HalfAngles {
    float s0, c0, s1, c1, s2, c2;
};

// 0x08A23ABC: for an object with a target handle (+0x58) runs 0x08A23838 / 0x08AC0B5C and, for each of the two entries at +0x10 and +0x34
// whose flag byte (+0xD) is set, creates a handle (0x08ABB550 into +0x5C / +0x60), configures it (0x08ABB61C, 0x08ABB7B8 with 0 and 3)
// and starts it (0x08ABB64C); then tail-jumps to 0x08A238A8 with the object.
void start_handles(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(ctx);
        ctx.gpr[18] = self + 0x34u;
        ctx.gpr[17] = self + 0x10u;
        const u32 target = word(rt, self + 0x58u);
        ctx.gpr[2] = target;
        ctx.gpr[16] = self;
        if (target != 0u) {
            call_set(rt, ctx, 0x08A23838u, {});
            call_set(rt, ctx, 0x08AC0B5Cu, {});
            ctx.gpr[2] = rt.memory().load8(self + 0x10u + 0xDu);
            if (ctx.gpr[2] != 0u) {
                const u32 handle = call_set(rt, ctx, 0x08ABB550u, {word(rt, self + 0x58u)});
                put(rt, self + 0x5Cu, handle);
                call_set(rt, ctx, 0x08ABB61Cu, {handle, word(rt, self + 0x10u + 4u)});
                call_set(rt, ctx, 0x08ABB7B8u, {word(rt, self + 0x5Cu), 0u, 3u});
                call_set(rt, ctx, 0x08ABB64Cu, {word(rt, self + 0x5Cu)});
            }
            ctx.gpr[2] = rt.memory().load8(self + 0x34u + 0xDu);
            if (ctx.gpr[2] != 0u) {
                const u32 handle = call_set(rt, ctx, 0x08ABB550u, {word(rt, self + 0x58u)});
                put(rt, self + 0x60u, handle);
                call_set(rt, ctx, 0x08ABB61Cu, {handle, word(rt, self + 0x34u + 4u)});
                call_set(rt, ctx, 0x08ABB7B8u, {word(rt, self + 0x60u), 0u, 3u});
                call_set(rt, ctx, 0x08ABB64Cu, {word(rt, self + 0x60u)});
            }
            ctx.gpr[4] = self;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08A238A8u);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08A23ABC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { start_handles(rt, ctx); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_267
} // namespace gt::game

#define HOT267(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_267::name, gt::ReturnKind::kind)
HOT267(0x08A23ABCu, func_08A23ABC, Word);
// HOT267(0x08BBF7E8u, func_08BBF7E8, Word);  // no comparable synthetic case yet
// HOT267(0x0885017Cu, func_0885017C, Word);  // no comparable synthetic case yet
