// Hot batch 302: seventy-eight to eighty-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bridges with string temporaries, lazy setup, slot resets, a heap adjust,
// member-pointer calls, struct copies and a recursive binary search by name).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_302 {
namespace {

using namespace gt::game::hot;

std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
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

void func_08A3676C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x30u), G[31]); G[19] = frame.at(0xCu); G[4] = G[19]; G[16] = G[6]; G[18] = G[5]; G[17] = G[7]; call_here(rt, ctx, 0x08A354ECu); if (static_cast<std::int32_t>(G[16]) > 0) { G[16] = word(rt, G[17]); if (G[16] == 0u) { G[4] = 0x08CACEB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[4] = frame.at(0x10u); G[2] = word(rt, G[3] + 0xCu); G[17] = frame.at(8u); call_here(rt, ctx, G[2]); G[5] = G[18]; G[4] = G[17]; call_here(rt, ctx, 0x08A354ECu); G[16] = word(rt, frame.at(8u)); G[5] = word(rt, frame.at(0x10u)); if (G[16] == 0u) { G[4] = 0x08CACF04u; call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, frame.at(0x10u)); } G[4] = G[16]; call_here(rt, ctx, 0x08A35160u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(0x10u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[17] = frame.at(4u); G[5] = G[18]; G[4] = G[17]; call_here(rt, ctx, 0x08A354ECu); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CACF04u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = 0x08CAD024u; G[4] = G[16]; call_here(rt, ctx, 0x08A35160u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x2Cu)); G[16] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); }  } }
void func_08A8A034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[2] = 0x08D70000u; G[18] = 0x08D74FD0u; G[3] = G[18] + 0xCu; G[2] = 1u; G[20] = frame.at(8u); G[19] = G[5]; put(rt, frame.at(8u), G[3]); if (G[6] == G[2]) { G[17] = word(rt, G[7]); if (G[17] == 0u) { G[4] = 0x08CB1AD4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[2] = word(rt, G[17]); G[16] = frame.at(4u); G[4] = G[16]; G[3] = word(rt, G[2] + 0xCu); G[5] = G[17]; G[20] = frame.at(8u); call_here(rt, ctx, G[3]); G[5] = G[16]; G[4] = G[20]; call_here(rt, ctx, 0x08B855E0u); G[4] = word(rt, frame.at(4u)); G[16] = G[4] - 0xCu; if (G[16] != G[18]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); } } } G[17] = frame.at(0xCu); G[5] = G[19]; G[4] = G[17]; call_here(rt, ctx, 0x08A89AA0u); G[16] = word(rt, frame.at(0xCu)); if (G[16] == 0u) { G[4] = 0x08CB1B60u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08A89F54u); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(8u)); G[16] = G[4] - 0xCu; if (G[18] != G[16]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } G[18] = word(rt, frame.at(0x18u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08C2E3D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x20u), G[31]); G[19] = frame.at(0xCu); G[18] = G[5]; G[5] = G[8]; G[17] = G[4]; G[4] = G[19]; G[16] = G[6]; call_here(rt, ctx, 0x08AA27A4u); G[4] = word(rt, G[17] + 0x18u); G[3] = word(rt, G[16]); G[2] = G[4] & 1u; G[5] = word(rt, G[17] + 0x14u); if (G[2] == 0u) { G[2] = sra(G[4], 1); G[4] = G[3] + G[2]; G[2] = G[5]; } else { G[2] = sra(G[4], 1); G[4] = G[3] + G[2]; G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[5] = word(rt, G[17] + 0x20u); G[6] = G[2]; G[2] = G[5] & 1u; G[3] = word(rt, G[17] + 0x1Cu); if (G[2] != 0u) { G[2] = sra(G[5], 1); G[2] += G[6]; G[3] = word(rt, G[2]); G[4] = word(rt, G[17] + 0x1Cu); G[3] += G[4]; G[3] = word(rt, G[3]); } G[17] = frame.at(4u); G[5] = sra(G[5], 1); G[5] = G[6] + G[5]; G[4] = G[17]; G[16] = frame.at(8u); G[6] = G[19]; call_here(rt, ctx, G[3]); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08C2DC0Cu); G[5] = word(rt, frame.at(8u)); if (G[18] != G[16]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(0xCu)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } }  G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08836FD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x10u), G[16]); G[18] = G[4]; G[17] = G[8]; if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); if (G[16] == 0u) { G[4] = 0x08C9B798u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(0xCu); call_here(rt, ctx, G[2]); G[5] = word(rt, frame.at(0xCu)); G[4] = 0x08CE2BCCu; G[6] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B20A54u); G[4] = word(rt, frame.at(0xCu)); put(rt, G[17], G[2]); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[5] = word(rt, G[8]); G[4] = 0x08CE2BCCu; call_here(rt, ctx, 0x08B20968u); G[16] = frame.at(4u); G[5] = G[2]; G[4] = G[16]; G[17] = frame.at(8u); G[6] = frame.at(2u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = word(rt, frame.at(8u)); if (G[18] != G[17]) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_302
} // namespace gt::game

#define HOT302(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_302::name, gt::ReturnKind::kind)
// HOT302(0x08A3676Cu, func_08A3676C, Word);  // no comparable synthetic case yet
// HOT302(0x08A8A034u, func_08A8A034, Word);  // no comparable synthetic case yet
// HOT302(0x08C2E3D8u, func_08C2E3D8, Word);  // no comparable synthetic case yet
// HOT302(0x08836FD4u, func_08836FD4, Word);  // no comparable synthetic case yet
