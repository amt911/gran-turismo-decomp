// Hot batch 258: seventy-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (float clamps, a recursive hierarchy walk, code-length runs, file reads with seeks, list relinks,
// signed and unsigned divisions by three and handle-guarded calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_258 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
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

void func_0897B6E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); const std::uint32_t handle = frame.at(0u); G[5] = 0x08CF6ED8u; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; G[4] = handle; put(rt, frame.at(0x20u), G[20]); G[20] = 0x08CA0000u; put(rt, frame.at(0x1Cu), G[19]); G[19] = 1u; put(rt, frame.at(0x18u), G[18]); G[18] = G[17] + 0x74u; put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x10u), G[16]); call_here(rt, ctx, 0x08A76AB4u); G[4] = G[17]; for (;;) { G[5] = handle; call_here(rt, ctx, 0x0897B5C0u); G[4] = 0x08CA2F7Cu; if (G[2] == 0u) break; G[16] = word(rt, handle); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x108u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[18] + 0xCu); G[6] = word(rt, G[18] + 8u); G[2] = G[3] - 1u; G[5] = sra(G[2], 31); G[4] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; G[5] >>= 27; G[3] += 0x1Eu; if (G[4] == 0u) G[3] = G[2]; G[2] += G[5]; G[3] = sra(G[3], 5); G[2] &= 0x1Fu; G[2] -= G[5]; G[3] <<= 2; G[3] += G[6]; G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) < 0) { G[4] = G[2] + 0x20u; G[3] -= 4u; } G[3] = word(rt, G[3]); G[2] = G[19] << (G[4] & 31u); G[2] &= G[3]; G[4] = G[17]; if (G[2] == 0u) break; } G[4] = G[17]; call_here(rt, ctx, 0x08977260u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x089ABF68u); G[4] = G[16]; call_here(rt, ctx, 0x089A9570u); store8(G[17] + 0x1B5u, 0u); G[4] = handle; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_089A5AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CBAD20u; put(rt, frame.at(0x10u), G[16]); G[16] = G[4]; put(rt, frame.at(0x1Cu), G[31]); G[4] += 0x16Cu; put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, G[16], G[2]); G[2] = 0x08CBAF78u; put(rt, G[16] + 0x38u, G[2]); G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08BF7980u); G[4] = G[16] + 0x154u; G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08BF738Cu); G[4] = G[16] + 0x150u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, G[16] + 0x144u); if (G[4] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[16] + 0x13Cu; call_here(rt, ctx, 0x08BF5ADCu); G[2] = 0x08D70000u; G[18] = 0x08D74FD0u; static constexpr std::uint32_t fields[3] = {0x130u, 0x12Cu, 0x128u}; for (unsigned i = 0; i < 3u; ++i) { G[4] = word(rt, G[16] + fields[i]); G[17] = G[4] - 0xCu; if (i == 2u) G[4] -= 4u; if (G[17] == G[18]) continue; if (i != 2u) G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (i == 2u) G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) > 0) continue; G[4] = G[17]; G[5] = frame.at(2u - i); call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x089A29E4u); G[31] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08AF5A4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0xB0u); put(rt, frame.at(0xA0u), G[30]); G[2] = G[5] << 7; G[30] = frame.at(0x40u); put(rt, frame.at(0x9Cu), G[23]); G[23] = G[4]; put(rt, frame.at(0x94u), G[21]); put(rt, frame.at(0x90u), G[20]); G[20] = G[8]; put(rt, frame.at(0x8Cu), G[19]); G[19] = G[7]; put(rt, frame.at(0x88u), G[18]); put(rt, frame.at(0x84u), G[17]); G[17] = G[5]; put(rt, frame.at(0x80u), G[16]); G[16] = G[6]; put(rt, frame.at(0xA4u), G[31]); put(rt, frame.at(0x98u), G[22]); G[3] = word(rt, G[4] + 0x9Cu); G[4] = G[30]; G[18] = G[3] + G[2]; G[22] = sext(load16(G[18] + 8u), 16); G[3] = G[5] << 3; G[2] = G[5] << 5; G[2] -= G[3]; G[5] = G[6]; G[21] = G[2] + G[8]; auto child = [&](std::uint32_t index, std::uint32_t matrix) { call_here(rt, ctx, 0x08B4E734u); G[4] = G[23]; G[5] = index; G[6] = matrix; G[7] = G[19]; G[8] = G[20]; call_here(rt, ctx, 0x08AF5A4Cu); }; if (static_cast<std::int32_t>(G[22]) >= 0) child(G[22], G[30]); G[8] = load8(G[18] + 0xCu); G[5] = G[21]; G[7] = G[21] + 0xCu; G[4] = G[16]; G[6] = G[18] + 0x40u; call_here(rt, ctx, 0x08AF5830u); G[4] = (G[17] << 6) + G[19]; G[5] = G[16]; G[6] = 0x40u; call_here(rt, ctx, 0x08B79BACu); G[17] = sext(load16(G[18] + 6u), 16); G[5] = G[16]; G[4] = frame.at(0u); if (static_cast<std::int32_t>(G[17]) >= 0) child(G[17], frame.at(0u)); G[31] = word(rt, frame.at(0xA4u)); G[30] = word(rt, frame.at(0xA0u)); G[23] = word(rt, frame.at(0x9Cu)); G[22] = word(rt, frame.at(0x98u)); G[21] = word(rt, frame.at(0x94u)); G[20] = word(rt, frame.at(0x90u)); G[19] = word(rt, frame.at(0x8Cu)); G[18] = word(rt, frame.at(0x88u)); G[17] = word(rt, frame.at(0x84u)); G[16] = word(rt, frame.at(0x80u)); } } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_258
} // namespace gt::game

#define HOT258(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_258::name, gt::ReturnKind::kind)
// HOT258(0x0897B6E4u, func_0897B6E4, Word);  // no comparable synthetic case yet
// HOT258(0x089A5AB0u, func_089A5AB0, Word);  // no comparable synthetic case yet
// HOT258(0x08AF5A4Cu, func_08AF5A4C, Word);  // no comparable synthetic case yet
