// Hot batch 196: thirty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_196 {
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08927A0C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08927120u); G[3] = word(rt, G[2]); G[4] = G[2]; G[2] = word(rt, G[3] + 0x24u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x08B4E734u); G[2] = load8(G[17] + 0x2107u); G[1] = 0x3FC90FDBu; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[4] = G[16]; tail = G[2] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B4F47Cu); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_196
} // namespace gt::game

#define HOT196(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_196::name, gt::ReturnKind::kind)
// HOT196(0x08A70A48u, func_08A70A48, Word);  // no comparable synthetic case yet
// HOT196(0x08AB4724u, func_08AB4724, Word);  // no comparable synthetic case yet
// HOT196(0x08B85948u, func_08B85948, Word);  // no comparable synthetic case yet
// HOT196(0x08B89BB0u, func_08B89BB0, Word);  // no comparable synthetic case yet
// HOT196(0x088056F8u, func_088056F8, Word);  // no comparable synthetic case yet
// HOT196(0x0880AF30u, func_0880AF30, Word);  // no comparable synthetic case yet
// HOT196(0x08860500u, func_08860500, Word);  // no comparable synthetic case yet
// HOT196(0x0887B060u, func_0887B060, Word);  // no comparable synthetic case yet
// HOT196(0x088A117Cu, func_088A117C, Word);  // no comparable synthetic case yet
// HOT196(0x088D2C8Cu, func_088D2C8C, Word);  // no comparable synthetic case yet
// HOT196(0x088E43D0u, func_088E43D0, Word);  // no comparable synthetic case yet
// HOT196(0x088FE99Cu, func_088FE99C, Word);  // no comparable synthetic case yet
// HOT196(0x08927A0Cu, func_08927A0C, Word);  // compared equal, but the synthetic sabotage went undetected: not verified
// HOT196(0x08986058u, func_08986058, Word);  // no comparable synthetic case yet
// HOT196(0x08A4D308u, func_08A4D308, Word);  // no comparable synthetic case yet
// HOT196(0x08ACC070u, func_08ACC070, Word);  // no comparable synthetic case yet
// HOT196(0x08AF1124u, func_08AF1124, Word);  // no comparable synthetic case yet
// HOT196(0x08B0A13Cu, func_08B0A13C, Word);  // no comparable synthetic case yet
// HOT196(0x08B10B38u, func_08B10B38, Word);  // no comparable synthetic case yet
// HOT196(0x08B1728Cu, func_08B1728C, Word);  // no comparable synthetic case yet
// HOT196(0x08B2DFB4u, func_08B2DFB4, Word);  // no comparable synthetic case yet
// HOT196(0x08B323E4u, func_08B323E4, Word);  // no comparable synthetic case yet
// HOT196(0x08BE4008u, func_08BE4008, Word);  // no comparable synthetic case yet
// HOT196(0x08C20AD0u, func_08C20AD0, Word);  // no comparable synthetic case yet
// HOT196(0x08C24A70u, func_08C24A70, Word);  // no comparable synthetic case yet
// HOT196(0x08C79828u, func_08C79828, Word);  // no comparable synthetic case yet
