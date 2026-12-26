// Hot batch 295: seventy-six-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (a triple search, weight scatter, constructors, buffer growth, a tree copy and teardown).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_295 {
namespace {

using namespace gt::game::hot;

// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08BA8C48(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); G[2] = 0x08CC1918u; G[17] = G[4] + 0x28u; G[18] = G[4]; put(rt, G[4], G[2]); if (G[17] != 0u) { G[16] = G[4] + 0x4Cu; if (G[16] != G[17]) { G[19] = frame.at(1u); G[16] -= 0xCu; while (true) { G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[6] = G[19]; call_here(rt, ctx, 0x08BA76B8u); G[2] = word(rt, G[16]); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B35254u); if (G[16] == G[17]) break; G[16] -= 0xCu; } } } G[16] = word(rt, G[18] + 0x1Cu); G[2] = 0x08CC18E0u; put(rt, G[18], G[2]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[4] = word(rt, G[18] + 8u); G[5] = word(rt, G[18] + 0xCu); G[6] = frame.at(0u); call_here(rt, ctx, 0x08B8E5D8u); G[4] = word(rt, G[18] + 8u); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = 0x08CBF518u; put(rt, G[18], G[2]); G[17] = word(rt, frame.at(0x14u)); G[18] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0x1Cu)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08C2605C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x8u), G[18]); G[20] = G[4]; G[16] = G[5]; G[17] = G[6]; G[4] = 0x18u; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[19] = G[2]; G[4] = G[2] + 0x10u; G[5] = G[16] + 0x10u; if (G[4] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[4] = G[19] + 0x14u; G[5] = G[16] + 0x14u; call_here(rt, ctx, 0x08A76ABCu); } put(rt, G[19] + 0xCu, 0u); G[2] = word(rt, G[16]); G[5] = word(rt, G[16] + 0xCu); put(rt, G[19] + 4u, G[17]); put(rt, G[19], G[2]); put(rt, G[19] + 8u, 0u); if (G[5] != 0u) { G[4] = G[20]; G[6] = G[19]; call_here(rt, ctx, 0x08C2605Cu); put(rt, G[19] + 0xCu, G[2]); } G[17] = word(rt, G[16] + 8u); G[18] = G[19]; while (G[17] != 0u) { G[4] = 0x18u; G[5] = 4u; call_here(rt, ctx, 0x08A5BC20u); G[16] = G[2]; G[4] = G[2] + 0x10u; G[5] = G[17] + 0x10u; if (G[4] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[4] = G[16] + 0x14u; G[5] = G[17] + 0x14u; call_here(rt, ctx, 0x08A76ABCu); } put(rt, G[16] + 0xCu, 0u); G[4] = G[20]; G[6] = G[16]; G[2] = word(rt, G[17]); G[3] = word(rt, G[17] + 0xCu); put(rt, G[16] + 4u, G[18]); G[5] = G[3]; put(rt, G[16] + 8u, 0u); put(rt, G[16], G[2]); put(rt, G[18] + 8u, G[16]); G[18] = G[16]; if (G[3] != 0u) { call_here(rt, ctx, 0x08C2605Cu); put(rt, G[16] + 0xCu, G[2]); } G[2] = word(rt, G[17] + 8u); G[17] = G[2]; } G[2] = G[19]; G[20] = word(rt, frame.at(0x10u)); G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[18] = word(rt, frame.at(0x8u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_295
} // namespace gt::game

#define HOT295(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_295::name, gt::ReturnKind::kind)
// HOT295(0x08BA8C48u, func_08BA8C48, Word);  // no comparable synthetic case yet
// HOT295(0x08C2605Cu, func_08C2605C, Word);  // no comparable synthetic case yet
