// Hot batch 330: functions no route reaches (arbitrary control flow: several exits, tail calls, loops and FPU arithmetic),
// drafted from `tools.disasm` with a register-level emitter (pipeline/bodyg.py: labels and gotos over the same register-level operations as bodyx), read against the asm and verified
// by synthetic cases.
// No names: none has evidence.
// One of them (0x08C28918) is rewritten as structured C from the disassembly (structured rewrites, batch 89), compared by the synthetic gate.
// Sixteen of them (0x08B797F0, 0x08806FA0, 0x0883F73C, 0x088E4C28, 0x089B5E70, 0x08A15BA8, 0x08AEBB0C, 0x08B9CC90, 0x08C779C8, 0x0882E624, 0x08866DF8,
// 0x08921AF0, 0x089BD694, 0x089DDCC4, 0x089DDEA4, 0x08A9A448) are rewritten as structured C from the disassembly (structured rewrites, batch 79); the others keep their emitter bodies.
// 0x08B81B70 was also rewritten but no run (route or synthetic) ever compared it, so it keeps its emitter body.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_330 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
// `trunc.w.s` as the recompiled baseline does it: NaN and +inf give 0x7FFFFFFF, -inf 0x80000000, finite values
// truncate toward zero and clamp to the int32 range.
std::uint32_t trunc_to_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFFu;
    const double t = std::trunc(static_cast<double>(value));
    if (t >= 2147483647.0) return 0x7FFFFFFFu;
    if (t <= -2147483648.0) return 0x80000000u;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(t));
}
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

u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}
} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08A38540(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x20u), G[16]); auto &F = ctx.fpr; G[6] = static_cast<std::int32_t>(G[6]) < 2 ? 1u : 0u; G[20] = G[5]; G[19] = G[4]; G[17] = G[7]; put_float(rt, frame.at(0x44u), F[21]); { const bool tk = G[6] != 0u; put_float(rt, frame.at(0x40u), F[20]); if (tk) goto L_08A38664; } G[18] = frame.at(0x14u); G[4] = G[18]; G[5] = G[7]; call_here(rt, ctx, 0x08A85940u); G[16] = word(rt, frame.at(0x14u)); { const bool tk = G[16] != 0u; if (tk) goto L_08A385A0; } G[4] = 0x08CB0000u; G[4] = 0x08CAD294u; call_here(rt, ctx, 0x08A5BB7Cu); L_08A385A0: ; G[4] = G[16]; call_here(rt, ctx, 0x08A855E8u); G[4] = G[18]; G[18] = frame.at(0x10u); F[21] = std::bit_cast<float>(G[2]); call_here(rt, ctx, 0x08A5B9ECu); G[5] = G[17] + 0x4u; G[4] = G[18]; call_here(rt, ctx, 0x08A85940u); G[16] = word(rt, frame.at(0x10u)); { const bool tk = G[16] != 0u; if (tk) goto L_08A385DC; } G[4] = 0x08CB0000u; G[4] = 0x08CAD294u; call_here(rt, ctx, 0x08A5BB7Cu); L_08A385DC: ; G[4] = G[16]; call_here(rt, ctx, 0x08A855E8u); G[17] = frame.at(0x8u); G[4] = G[18]; F[20] = std::bit_cast<float>(G[2]); call_here(rt, ctx, 0x08A5B9ECu); G[5] = G[20]; G[4] = G[17]; call_here(rt, ctx, 0x08A38038u); G[16] = word(rt, frame.at(0x8u)); { const bool tk = G[16] != 0u; F[12] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[21]))); if (tk) goto L_08A3861C; } G[4] = 0x08CB0000u; G[4] = 0x08CAD29Cu; call_here(rt, ctx, 0x08A5BB7Cu); F[12] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[21]))); L_08A3861C: ; F[13] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[20]))); G[4] = G[16] + 0x14u; G[16] = frame.at(0xCu); call_here(rt, ctx, 0x08B1EFBCu); F[0] = std::bit_cast<float>(trunc_to_word(F[0])); G[4] = G[16]; G[5] = bits_of(F[0]); call_here(rt, ctx, 0x08A85B1Cu); { const bool tk = G[19] == G[16]; G[5] = word(rt, frame.at(0xCu)); if (tk) goto L_08A3864C; } G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); L_08A3864C: ; G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); goto L_08A386C4; L_08A38664: ; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A38038u); G[16] = word(rt, frame.at(0x0u)); { const bool tk = G[16] != 0u; G[4] = 0x08CB0000u; if (tk) goto L_08A38680; } G[4] = 0x08CAD29Cu; call_here(rt, ctx, 0x08A5BB7Cu); L_08A38680: ; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08B1EEF0u); G[16] = frame.at(0x4u); G[3] = 0u; G[6] = G[2]; G[7] = G[3]; G[4] = G[16]; call_here(rt, ctx, 0x08A83160u); { const bool tk = G[19] == G[16]; G[5] = word(rt, frame.at(0x4u)); if (tk) goto L_08A386B0; } G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); L_08A386B0: ; G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); L_08A386C4: ; F[21] = float_at(rt, frame.at(0x44u)); F[20] = float_at(rt, frame.at(0x40u)); goto exit_;  exit_: ; G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[17] = word(rt, frame.at(0x24u)); G[18] = word(rt, frame.at(0x28u)); G[16] = word(rt, frame.at(0x20u)); } } if (tail != 0u) jump(ctx, tail); } }
void func_08A61018(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x10u), G[16]); G[17] = G[5]; G[21] = 0x08CB0000u; G[20] = G[17] + 0x18u; G[19] = G[4]; G[18] = G[17] + 0x14u; call_here(rt, ctx, 0x08A76AA0u); G[16] = word(rt, G[17] + 0x18u); goto L_08A61190; L_08A61058: ; { const bool tk = G[18] == G[2]; if (tk) goto L_08A61070; } G[5] = word(rt, G[16] + 0x8u); G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); G[16] = word(rt, G[17] + 0x18u); L_08A61070: ; G[4] = G[16]; call_here(rt, ctx, 0x08B5C094u); G[4] = G[16] + 0x8u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; G[5] = 0xCu; G[6] = 0x4u; call_here(rt, ctx, 0x08A5BC54u); G[16] = word(rt, G[17] + 0x14u); { const bool tk = G[16] != 0u; G[4] = G[16]; if (tk) goto L_08A610A8; } G[4] = 0x08CB01E8u; call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; L_08A610A8: ; G[5] = 0u; call_here(rt, ctx, 0x08A63F1Cu); G[3] = G[2]; G[2] = 0x1u; if (G[3] == G[2]) { G[16] = word(rt, G[17] + 0x14u); goto L_08A61138; } if (G[3] == 0u) { G[16] = word(rt, G[17] + 0x14u); goto L_08A61160; } G[2] = 0x2u; if (G[3] != G[2]) { G[16] = word(rt, G[17] + 0x18u); goto L_08A61190; } G[4] = 0xCu; G[5] = 0x4u; call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2] + 0x8u; { const bool tk = G[4] == 0u; G[16] = G[2]; if (tk) goto L_08A610F4; } G[5] = G[18]; call_here(rt, ctx, 0x08A61BD0u); L_08A610F4: ; G[4] = G[16]; G[5] = G[20]; call_here(rt, ctx, 0x08B5C078u); G[16] = word(rt, G[17] + 0x14u); { const bool tk = G[16] != 0u; if (tk) goto L_08A61114; } G[4] = 0x08CB01E8u; call_here(rt, ctx, 0x08A5BB7Cu); L_08A61114: ; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A76AA0u); G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A61E3Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[17] + 0x18u); goto L_08A61190; L_08A61138: ; { const bool tk = G[16] != 0u; if (tk) goto L_08A61148; } G[4] = 0x08CB01E8u; call_here(rt, ctx, 0x08A5BB7Cu); L_08A61148: ; G[4] = G[16]; call_here(rt, ctx, 0x08A6158Cu); if (G[19] != G[2]) { G[5] = word(rt, G[2] + 0x0u); goto L_08A61184; } G[16] = word(rt, G[17] + 0x18u); goto L_08A61190; L_08A61160: ; { const bool tk = G[16] != 0u; if (tk) goto L_08A61170; } G[4] = 0x08CB01E8u; call_here(rt, ctx, 0x08A5BB7Cu); L_08A61170: ; G[4] = G[16]; call_here(rt, ctx, 0x08A615C4u); if (G[19] == G[2]) { G[16] = word(rt, G[17] + 0x18u); goto L_08A61190; } G[5] = word(rt, G[2] + 0x0u); L_08A61184: ; G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); G[16] = word(rt, G[17] + 0x18u); L_08A61190: ; { const bool tk = G[16] != G[20]; G[2] = G[16] + 0x8u; if (tk) goto L_08A61058; } G[2] = G[19]; goto exit_;  exit_: ; G[17] = word(rt, frame.at(0x14u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); } } if (tail != 0u) jump(ctx, tail); } }
void func_08A6EB58(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[17] = word(rt, G[5] + 0x0u); { const bool tk = G[17] != 0u; G[18] = G[4]; if (tk) goto L_08A6EB84; } G[4] = 0x08CB0000u; G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); L_08A6EB84: ; G[2] = word(rt, G[17] + 0x0u); G[16] = frame.at(0x8u); G[5] = G[17]; G[3] = word(rt, G[2] + 0xCu); G[4] = G[16]; { const std::uint32_t tg = G[3]; G[17] = frame.at(0xCu); call_here(rt, ctx, tg); } G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08B88F44u); G[5] = 0x08CB0000u; G[5] = 0x08CB07C4u; G[4] = G[17]; G[6] = 0xFFFFFFFFu; G[7] = 0x1u; call_here(rt, ctx, 0x08C008DCu); G[5] = G[2]; G[2] = 0xFFFFFFFFu; { const bool tk = G[5] == G[2]; G[2] = word(rt, frame.at(0xCu)); if (tk) goto L_08A6EBFC; } G[2] = word(rt, G[2] + 0xFFFFFFF4u); G[3] = G[2] < G[5] ? 1u : 0u; { const bool tk = G[3] != 0u; G[2] = G[2] - G[5]; if (tk) goto L_08A6EC34; } G[3] = G[2] < 0x2u ? 1u : 0u; G[6] = 0x1u; if (G[3] != 0u) G[6] = G[2]; G[4] = G[17]; G[7] = 0u; call_here(rt, ctx, 0x08B8634Cu); L_08A6EBFC: ; G[5] = 0x08CB0000u; G[5] = 0x08CB07C8u; G[4] = G[17]; G[6] = 0xFFFFFFFFu; G[7] = 0x1u; call_here(rt, ctx, 0x08C008DCu); G[5] = G[2]; G[2] = 0xFFFFFFFFu; { const bool tk = G[5] == G[2]; G[2] = word(rt, frame.at(0xCu)); if (tk) goto L_08A6EC58; } G[2] = word(rt, G[2] + 0xFFFFFFF4u); G[3] = G[2] < G[5] ? 1u : 0u; { const bool tk = G[3] == 0u; G[2] = G[2] - G[5]; if (tk) goto L_08A6EC40; } L_08A6EC34: ; G[4] = 0x08CB0000u; G[4] = 0x08CB0740u; call_here(rt, ctx, 0x08B5AEDCu); L_08A6EC40: ; G[3] = G[2] < 0x2u ? 1u : 0u; G[6] = 0x1u; if (G[3] != 0u) G[6] = G[2]; G[4] = G[17]; G[7] = 0u; call_here(rt, ctx, 0x08B8634Cu); L_08A6EC58: ; G[16] = frame.at(0x4u); G[5] = G[17]; G[4] = G[16]; call_here(rt, ctx, 0x08A6D2D4u); { const bool tk = G[18] == G[16]; G[5] = word(rt, frame.at(0x4u)); if (tk) goto L_08A6EC78; } G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); L_08A6EC78: ; G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(0xCu)); G[2] = 0x08D70000u; G[17] = 0x08D74FD0u; G[16] = G[4] + 0xFFFFFFF4u; if (G[16] == G[17]) { G[4] = word(rt, frame.at(0x8u)); goto L_08A6ECBC; } G[4] = G[4] + 0xFFFFFFFCu; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); { const bool tk = static_cast<std::int32_t>(G[2]) > 0; G[4] = word(rt, frame.at(0x8u)); if (tk) goto L_08A6ECBC; } G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); G[4] = word(rt, frame.at(0x8u)); L_08A6ECBC: ; G[16] = G[4] + 0xFFFFFFF4u; { const bool tk = G[17] == G[16]; if (tk) goto L_08A6ECEC; } G[4] = G[4] + 0xFFFFFFFCu; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); { const bool tk = static_cast<std::int32_t>(G[2]) > 0; if (tk) goto L_08A6ECEC; } G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); L_08A6ECEC: ; goto exit_;  exit_: ; G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } if (tail != 0u) jump(ctx, tail); } }
void func_08AC4CB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x18u), G[18]); G[21] = G[4]; G[20] = G[5]; G[19] = G[7]; G[17] = G[8]; G[16] = G[6]; { const bool tk = G[8] == 0u; if (tk) goto L_08AC4CF4; } store8(G[8] + 0x0u, 0u); L_08AC4CF4: ; G[5] = frame.at(0u); G[6] = frame.at(0x4u); G[7] = frame.at(0x8u); put(rt, frame.at(0x0u), 0u); G[18] = 0xFFFFFFFFu; put(rt, frame.at(0x4u), 0u); put(rt, frame.at(0x8u), 0u); call_here(rt, ctx, 0x08C7AD00u); { const bool tk = static_cast<std::int32_t>(G[2]) < 0; G[3] = word(rt, frame.at(0x0u)); if (tk) goto L_08AC4E38; } { const bool tk = G[3] == 0u; G[4] = word(rt, frame.at(0x4u)); if (tk) goto L_08AC4E2C; } if (G[4] == 0u) { G[18] = 0u; goto L_08AC4E38; } G[2] = G[3] < G[16] ? 1u : 0u; G[7] = G[19] + G[16]; { const bool tk = G[2] != 0u; G[4] = G[4] + G[3]; if (tk) goto L_08AC4E34; } G[2] = G[3] < G[7] ? 1u : 0u; if (G[2] == 0u) { G[18] = 0xFFFFFFFFu; goto L_08AC4E38; } G[2] = G[4] < G[16] ? 1u : 0u; if (G[2] != 0u) { G[18] = 0xFFFFFFFFu; goto L_08AC4E38; } G[2] = G[7] < G[4] ? 1u : 0u; if (G[2] != 0u) { G[18] = 0xFFFFFFFFu; goto L_08AC4E38; } G[3] = word(rt, G[20] + 0x0u); G[2] = word(rt, G[3] + 0x1Cu); { const std::uint32_t tg = G[2]; G[4] = G[20]; call_here(rt, ctx, tg); } G[8] = word(rt, frame.at(0x8u)); G[6] = word(rt, G[2] + 0xB8u); { const bool tk = static_cast<std::int32_t>(G[8]) < 0; G[7] = word(rt, G[2] + 0xBCu); if (tk) goto L_08AC4E34; } G[9] = sra(G[8], 31); G[2] = G[9] < G[7] ? 1u : 0u; { const bool tk = G[2] != 0u; G[2] = word(rt, frame.at(0x4u)); if (tk) goto L_08AC4DA8; } if (G[9] != G[7]) { G[18] = 0xFFFFFFFFu; goto L_08AC4E38; } G[2] = G[8] < G[6] ? 1u : 0u; if (G[2] == 0u) { G[18] = 0xFFFFFFFFu; goto L_08AC4E38; } G[2] = word(rt, frame.at(0x4u)); L_08AC4DA8: ; if (static_cast<std::int32_t>(G[2]) <= 0) { G[18] = 0u; goto L_08AC4E38; } G[3] = word(rt, G[20] + 0x0u); G[6] = G[8]; G[7] = G[9]; G[2] = word(rt, G[3] + 0x14u); G[4] = G[20]; { const std::uint32_t tg = G[2]; G[5] = 0u; call_here(rt, ctx, tg); } { const bool tk = static_cast<std::int32_t>(G[3]) < 0; G[18] = 0xFFFFFFFFu; if (tk) goto L_08AC4E38; } G[3] = word(rt, G[20] + 0x0u); G[5] = word(rt, frame.at(0x0u)); G[6] = word(rt, frame.at(0x4u)); G[2] = word(rt, G[3] + 0x10u); { const std::uint32_t tg = G[2]; G[4] = G[20]; call_here(rt, ctx, tg); } { const bool tk = static_cast<std::int32_t>(G[2]) < 0; G[18] = G[2]; if (tk) goto L_08AC4E34; } { const bool tk = G[17] == 0u; G[2] = word(rt, frame.at(0x4u)); if (tk) goto L_08AC4E0C; } G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; { const bool tk = G[2] == 0u; G[2] = 0x1u; if (tk) goto L_08AC4E0C; } store8(G[17] + 0x0u, G[2]); L_08AC4E0C: ; { const bool tk = static_cast<std::int32_t>(G[18]) <= 0; G[4] = G[21]; if (tk) goto L_08AC4E38; } G[5] = G[18]; call_here(rt, ctx, 0x08C7ACC8u); { const bool tk = static_cast<std::int32_t>(G[2]) >= 0; G[2] = G[18]; if (tk) goto L_08AC4E3C; } G[18] = 0xFFFFFFFFu; goto L_08AC4E38; L_08AC4E2C: ; G[18] = 0u; goto L_08AC4E38; L_08AC4E34: ; G[18] = 0xFFFFFFFFu; L_08AC4E38: ; G[2] = G[18]; L_08AC4E3C: ; goto exit_;  exit_: ; G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } } if (tail != 0u) jump(ctx, tail); } }
void func_08B6065C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x0u), G[16]); G[18] = G[5]; G[3] = word(rt, G[4] + 0x8u); G[2] = word(rt, G[4] + 0xCu); G[2] = G[3] < G[2] ? 1u : 0u; { const bool tk = G[2] == 0u; G[17] = G[4]; if (tk) goto L_08B607EC; } G[4] = load8(G[3] + 0x0u); G[19] = 0u; L_08B60698: ; G[20] = 0xFFFFFFFFu; L_08B6069C: ; { const bool tk = G[4] == G[20]; G[2] = G[19]; if (tk) goto L_08B60708; } G[3] = word(rt, G[17] + 0xCu); L_08B606A8: ; G[5] = word(rt, G[17] + 0x8u); G[16] = G[3] - G[5]; G[2] = G[16] < 0x2u ? 1u : 0u; if (G[2] != 0u) { G[3] = word(rt, G[18] + 0x14u); goto L_08B60728; } G[3] = word(rt, G[18] + 0x0u); G[4] = G[18]; G[2] = word(rt, G[3] + 0x30u); { const std::uint32_t tg = G[2]; G[6] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[17] + 0x8u); G[4] = G[2] < G[16] ? 1u : 0u; G[19] = G[19] + G[2]; G[3] = G[3] + G[2]; { const bool tk = G[4] != 0u; put(rt, G[17] + 0x8u, G[3]); if (tk) goto L_08B60704; } G[3] = word(rt, G[17] + 0x0u); G[2] = word(rt, G[3] + 0x24u); { const std::uint32_t tg = G[2]; G[4] = G[17]; call_here(rt, ctx, tg); } G[4] = G[2]; if (G[4] != G[20]) { G[3] = word(rt, G[17] + 0xCu); goto L_08B606A8; } L_08B60704: ; G[2] = G[19]; L_08B60708: ; goto exit_; L_08B60728: ; G[2] = word(rt, G[18] + 0x18u); G[2] = G[3] < G[2] ? 1u : 0u; { const bool tk = G[2] == 0u; G[5] = sext(G[4] & 0xFFu, 8); if (tk) goto L_08B607A0; } store8(G[3] + 0x0u, G[5]); G[5] = G[5] & 0xFFu; G[2] = word(rt, G[18] + 0x14u); G[2] = G[2] + 0x1u; put(rt, G[18] + 0x14u, G[2]); L_08B6074C: ; { const bool tk = G[5] == G[20]; G[2] = G[19]; if (tk) goto L_08B60708; } G[3] = word(rt, G[17] + 0x8u); G[2] = word(rt, G[17] + 0xCu); G[2] = G[3] < G[2] ? 1u : 0u; { const bool tk = G[2] == 0u; G[19] = G[19] + 0x1u; if (tk) goto L_08B607D4; } G[2] = G[3] + 0x1u; G[4] = load8(G[3] + 0x0u); put(rt, G[17] + 0x8u, G[2]); L_08B60774: ; G[2] = G[4] + 0x1u; { const bool tk = G[2] == 0u; G[5] = 0xFFFFFFFFu; if (tk) goto L_08B60798; } G[3] = word(rt, G[17] + 0x8u); G[2] = word(rt, G[17] + 0xCu); G[2] = G[3] < G[2] ? 1u : 0u; if (G[2] == 0u) { G[3] = word(rt, G[17] + 0x0u); goto L_08B607BC; } G[5] = load8(G[3] + 0x0u); L_08B60798: ; G[4] = G[5]; goto L_08B6069C; L_08B607A0: ; G[3] = word(rt, G[18] + 0x0u); G[5] = G[5] & 0xFFu; G[2] = word(rt, G[3] + 0x34u); { const std::uint32_t tg = G[2]; G[4] = G[18]; call_here(rt, ctx, tg); } G[5] = G[2]; goto L_08B6074C; L_08B607BC: ; G[2] = word(rt, G[3] + 0x24u); { const std::uint32_t tg = G[2]; G[4] = G[17]; call_here(rt, ctx, tg); } G[5] = G[2]; G[4] = G[5]; goto L_08B6069C; L_08B607D4: ; G[3] = word(rt, G[17] + 0x0u); G[2] = word(rt, G[3] + 0x28u); { const std::uint32_t tg = G[2]; G[4] = G[17]; call_here(rt, ctx, tg); } G[4] = G[2]; goto L_08B60774; L_08B607EC: ; G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x24u); { const std::uint32_t tg = G[2]; G[19] = 0u; call_here(rt, ctx, tg); } G[4] = G[2]; goto L_08B60698;  exit_: ; G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[16] = word(rt, frame.at(0x0u)); } } if (tail != 0u) jump(ctx, tail); } }
// 0x08B797F0 (a0 = the stream object; v0 = the flags it leaves or 0x400 / 0 / the flags | 1): flags are the halfword at +0xC (2 = the buffer is the object's own
// 0x43-byte area: fields +0x14 = 1, +0x10 and +0 = object + 0x43, v0 = 1). Otherwise the descriptor at +0xE (negative = none) is statted through 0x08B78EC8(owner,
// descriptor, frame) with owner from 0x08B796C4 (0x800 is set in the flags; a regular file (mode 0x8000) with the default write hook 0x08B7B804 at +0x28 sets +0x4C = 0x400
// and 0x400 in the flags instead; a character device (0x2000) is "interactive"). A 0x400-byte buffer comes from 0x08B35DAC(owner, 0x400): none = the small area (flags | 2,
// v0 = those flags); one = installed at +0x10 / +0 with size 0x400 at +0x14, flag 0x80, the owner's word +0x3C = 0x08B785A4, and for an interactive device
// 0x08B779E8(descriptor) decides flag 1; v0 = 0x400, 0 or the flags | 1.
void func_08B797F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 stream = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x40u}, {31u, 0x4Cu}, {18u, 0x48u}, {17u, 0x44u}});
    const auto flags = [&]() -> u32 { return load16(stream + 0xCu); };
    const auto set_flags = [&](u32 value) { store16(stream + 0xCu, static_cast<std::uint16_t>(value)); };
    const auto small_area = [&](u32 value) {
        put(rt, stream + 0x14u, 1u);
        put(rt, stream + 0x10u, stream + 0x43u);
        put(rt, stream, stream + 0x43u);
        ctx.gpr[2] = value;
    };
    if ((flags() & 2u) != 0u) {
        small_area(1u);
        return;
    }
    const u32 descriptor = signed_half(rt, stream + 0xEu);
    u32 interactive = 0u;
    bool regular_file = false;
    if (static_cast<s32>(descriptor) >= 0) {
        const u32 owner = call_set(rt, ctx, 0x08B796C4u, {});
        const u32 status = call_set(rt, ctx, 0x08B78EC8u, {owner, signed_half(rt, stream + 0xEu), frame.at(0u)});
        if (static_cast<s32>(status) >= 0) {
            const u32 mode = word(rt, frame.at(4u)) & 0xF000u;
            interactive = mode == 0x2000u ? 1u : 0u;
            regular_file = mode == 0x8000u;
        }
    }
    if (regular_file && word(rt, stream + 0x28u) == 0x08B7B804u) {
        put(rt, stream + 0x4Cu, 0x400u);
        set_flags(flags() | 0x400u);
    } else {
        set_flags(flags() | 0x800u);
    }
    const u32 owner = call_set(rt, ctx, 0x08B796C4u, {});
    const u32 buffer = call_set(rt, ctx, 0x08B35DACu, {owner, 0x400u});
    if (buffer == 0u) {
        const u32 value = flags() | 2u;
        set_flags(value);
        small_area(value);
        return;
    }
    const u32 owner_again = call_set(rt, ctx, 0x08B796C4u, {});
    const u32 value = flags() | 0x80u;
    put(rt, owner_again + 0x3Cu, 0x08B785A4u);
    ctx.gpr[2] = 0x400u;
    set_flags(value);
    put(rt, stream + 0x10u, buffer);
    put(rt, stream + 0x14u, 0x400u);
    put(rt, stream, buffer);
    if (interactive == 0u) return;
    if (call_set(rt, ctx, 0x08B779E8u, {signed_half(rt, stream + 0xEu)}) == 0u) return;
    set_flags(flags() | 1u);
    ctx.gpr[2] = flags();
}
void func_08C252FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = G[5]; G[19] = G[4]; { const bool tk = G[5] == G[4]; if (tk) goto L_08C2547C; } G[2] = word(rt, G[4] + 0x8u); G[18] = word(rt, G[5] + 0x4u); G[16] = word(rt, G[5] + 0x0u); G[4] = word(rt, G[4] + 0x0u); G[3] = G[18] - G[16]; G[2] = G[2] - G[4]; G[20] = sra(G[3], 2); G[2] = sra(G[2], 2); G[2] = G[2] < G[20] ? 1u : 0u; if (G[2] == 0u) { G[6] = word(rt, G[19] + 0x4u); goto L_08C253C4; } G[20] = G[20] << 2; G[4] = G[20]; G[5] = 0x4u; call_here(rt, ctx, 0x08A5BC20u); G[6] = G[2]; G[4] = G[16]; G[5] = G[18]; G[7] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08C250A0u); G[4] = word(rt, G[19] + 0x0u); G[5] = word(rt, G[19] + 0x4u); G[6] = frame.at(0x3u); call_here(rt, ctx, 0x08C24F04u); G[4] = word(rt, G[19] + 0x0u); G[2] = word(rt, G[19] + 0x8u); G[2] = G[2] - G[4]; { const bool tk = G[4] == 0u; G[2] = sra(G[2], 2); if (tk) goto L_08C253B0; } G[5] = G[2] << 2; G[6] = 0x4u; call_here(rt, ctx, 0x08A5BC54u); L_08C253B0: ; G[2] = G[17] + G[20]; G[3] = G[20]; put(rt, G[19] + 0x8u, G[2]); put(rt, G[19] + 0x0u, G[17]); goto L_08C25470; L_08C253C4: ; G[2] = G[6] - G[4]; G[2] = sra(G[2], 2); G[3] = G[2] < G[20] ? 1u : 0u; { const bool tk = G[3] != 0u; G[22] = G[2]; if (tk) goto L_08C2541C; } { const bool tk = static_cast<std::int32_t>(G[20]) <= 0; G[17] = G[4]; if (tk) goto L_08C25404; } G[18] = 0u; L_08C253E4: ; G[4] = G[17]; G[5] = G[16]; G[18] = G[18] + 0x1u; call_here(rt, ctx, 0x08A6A23Cu); G[16] = G[16] + 0x4u; { const bool tk = G[20] != G[18]; G[17] = G[17] + 0x4u; if (tk) goto L_08C253E4; } G[6] = word(rt, G[19] + 0x4u); L_08C25404: ; G[5] = G[6]; G[4] = G[17]; G[6] = frame.at(0x2u); call_here(rt, ctx, 0x08C24F98u); G[3] = G[20] << 2; goto L_08C25470; L_08C2541C: ; { const bool tk = static_cast<std::int32_t>(G[2]) <= 0; G[17] = G[4]; if (tk) goto L_08C25454; } G[18] = 0u; L_08C25428: ; G[4] = G[17]; G[5] = G[16]; G[18] = G[18] + 0x1u; call_here(rt, ctx, 0x08A6A23Cu); G[16] = G[16] + 0x4u; { const bool tk = G[22] != G[18]; G[17] = G[17] + 0x4u; if (tk) goto L_08C25428; } G[16] = word(rt, G[21] + 0x0u); G[18] = word(rt, G[21] + 0x4u); G[4] = word(rt, G[19] + 0x0u); G[6] = word(rt, G[19] + 0x4u); L_08C25454: ; G[4] = G[6] - G[4]; G[4] = (G[4] & ~0x3u) | ((0u << 0) & 0x3u); G[4] = G[16] + G[4]; G[5] = G[18]; G[7] = frame.at(0x1u); call_here(rt, ctx, 0x08C250A0u); G[3] = G[20] << 2; L_08C25470: ; G[2] = word(rt, G[19] + 0x0u); G[2] = G[2] + G[3]; put(rt, G[19] + 0x4u, G[2]); L_08C2547C: ; G[2] = G[19]; goto exit_;  exit_: ; G[21] = word(rt, frame.at(0x24u)); G[19] = word(rt, frame.at(0x1Cu)); G[22] = word(rt, frame.at(0x28u)); G[20] = word(rt, frame.at(0x20u)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } if (tail != 0u) jump(ctx, tail); } }
// 0x08C779C8 (a0 = the output buffer object, a1 = the character, -1 = only flush; v0 = -1 on failure, else 0 for -1 and the character otherwise): the mode word +0x2C needs bit 0x10 and
// the failure byte +0x81 must be clear. The put area is +0x10 (next) .. +0x14 (end of the written part): with room (next < end) the character is stored at the end, which
// grows by one, and the written part [next, end) is handed to the sink 0x08C773A4(object, next, length); a flush request hands it over unchanged. With no room the buffer is
// the area of +0x78 / +0x7C (size < 2: the character alone goes to the sink through the frame, byte +0x82 = 1; otherwise the area is installed at +4 / +8 / +0xC / +0x10 / +0x14 with
// +0x18 = last byte, +0x82 = 1 and the character is stored first). After a successful flush the area is reset to +0x78 (or to nothing when the mode lost 0x10 or the size is below 2).
void func_08C779C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 character = ctx.gpr[5];
    const bool flush_only = character + 1u == 0u;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {31u, 0x18u}});
    const auto result = [&]() { ctx.gpr[2] = flush_only ? 0u : character; };
    const auto failure = [&]() { ctx.gpr[2] = 0xFFFFFFFFu; };
    if ((word(rt, object + 0x2Cu) & 0x10u) == 0u) { failure(); return; }
    if (load8(object + 0x81u) != 0u) { failure(); return; }
    const u32 next = word(rt, object + 0x10u);
    u32 end = word(rt, object + 0x14u);
    if (next < end) {
        if (!flush_only) {
            store8(end, static_cast<std::uint8_t>(character));
            end = word(rt, object + 0x14u) + 1u;
            put(rt, object + 0x14u, end);
            const u32 start = word(rt, object + 0x10u);
            if (call_set(rt, ctx, 0x08C773A4u, {object, start, end - start}) == 0u) { failure(); return; }
        } else if (call_set(rt, ctx, 0x08C773A4u, {object, next, end - next}) == 0u) {
            failure();
            return;
        }
        const u32 area = word(rt, object + 0x78u);
        const u32 has_mode = word(rt, object + 0x2Cu) & 0x10u;
        put(rt, object + 4u, area);
        put(rt, object + 8u, area);
        put(rt, object + 0xCu, area);
        const u32 size = word(rt, object + 0x7Cu);
        if (has_mode != 0u && size >= 2u) {
            put(rt, object + 0x18u, area + size - 1u);
            put(rt, object + 0x14u, area);
            put(rt, object + 0x10u, area);
        } else {
            put(rt, object + 0x18u, 0u);
            put(rt, object + 0x14u, 0u);
            put(rt, object + 0x10u, 0u);
        }
        result();
        return;
    }
    const u32 size = word(rt, object + 0x7Cu);
    if (size < 2u) {
        store8(frame.at(0u), static_cast<std::uint8_t>(character));
        if (!flush_only && call_set(rt, ctx, 0x08C773A4u, {object, frame.at(0u), 1u}) == 0u) { failure(); return; }
        result();
        store8(object + 0x82u, 1u);
        return;
    }
    const u32 area = word(rt, object + 0x78u);
    store8(object + 0x82u, 1u);
    put(rt, object + 0x18u, area + size - 1u);
    put(rt, object + 4u, area);
    put(rt, object + 8u, area);
    put(rt, object + 0xCu, area);
    put(rt, object + 0x14u, area);
    put(rt, object + 0x10u, area);
    if (!flush_only) {
        store8(area, static_cast<std::uint8_t>(character));
        put(rt, object + 0x14u, word(rt, object + 0x14u) + 1u);
    }
    result();
}
void func_08A6D698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = G[5]; G[20] = G[4]; G[19] = G[7]; G[16] = word(rt, G[7] + 0x0u); { const bool tk = G[16] != 0u; G[18] = G[4] + 0x14u; if (tk) goto L_08A6D6E0; } G[4] = 0x08CB0000u; G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); L_08A6D6E0: ; G[2] = word(rt, G[16] + 0x0u); G[5] = G[16]; G[3] = word(rt, G[2] + 0xCu); { const std::uint32_t tg = G[3]; G[4] = frame.at(0xCu); call_here(rt, ctx, tg); } G[5] = word(rt, frame.at(0xCu)); G[4] = G[18]; G[6] = 0u; G[7] = word(rt, G[5] + 0xFFFFFFF4u); call_here(rt, ctx, 0x08B8D750u); G[4] = word(rt, frame.at(0xCu)); G[17] = G[2]; G[2] = 0x08D70000u; G[22] = 0x08D74FD0u; G[16] = G[4] + 0xFFFFFFF4u; { const bool tk = G[16] == G[22]; G[2] = 0xFFFFFFFFu; if (tk) goto L_08A6D748; } G[4] = G[4] + 0xFFFFFFFCu; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); { const bool tk = static_cast<std::int32_t>(G[2]) > 0; G[2] = 0xFFFFFFFFu; if (tk) goto L_08A6D748; } G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); G[2] = 0xFFFFFFFFu; L_08A6D748: ; if (G[17] == G[2]) { G[17] = 0u; goto L_08A6D7C0; } G[16] = word(rt, G[19] + 0x0u); if (G[16] != 0u) { G[3] = word(rt, G[16] + 0x0u); goto L_08A6D76C; } G[4] = 0x08CB0000u; G[4] = 0x08CB06B8u; call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16] + 0x0u); L_08A6D76C: ; G[4] = frame.at(0x4u); G[2] = word(rt, G[3] + 0xCu); { const std::uint32_t tg = G[2]; G[5] = G[16]; call_here(rt, ctx, tg); } G[3] = word(rt, G[20] + 0x14u); G[2] = word(rt, frame.at(0x4u)); G[4] = word(rt, G[3] + 0xFFFFFFF4u); G[3] = G[4] < G[17] ? 1u : 0u; { const bool tk = G[3] == 0u; G[6] = word(rt, G[2] + 0xFFFFFFF4u); if (tk) goto L_08A6D7A0; } G[4] = 0x08CB0000u; G[4] = 0x08CB0740u; call_here(rt, ctx, 0x08B5AEDCu); L_08A6D7A0: ; G[3] = G[4] - G[17]; G[2] = G[6] < G[3] ? 1u : 0u; G[5] = G[17]; if (G[2] == 0u) G[6] = G[3]; G[4] = G[18]; G[7] = 0u; call_here(rt, ctx, 0x08B8634Cu); G[17] = 0x1u; L_08A6D7C0: ; G[16] = frame.at(0x8u); G[5] = G[18]; G[4] = G[16]; call_here(rt, ctx, 0x08A6D2D4u); { const bool tk = G[21] == G[16]; G[5] = word(rt, frame.at(0x8u)); if (tk) goto L_08A6D7E0; } G[4] = G[21]; call_here(rt, ctx, 0x08A5BAD8u); L_08A6D7E0: ; G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); { const bool tk = G[17] == 0u; if (tk) goto L_08A6D824; } G[4] = word(rt, frame.at(0x4u)); G[16] = G[4] + 0xFFFFFFF4u; { const bool tk = G[22] == G[16]; if (tk) goto L_08A6D828; } G[4] = G[4] + 0xFFFFFFFCu; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); { const bool tk = static_cast<std::int32_t>(G[2]) > 0; if (tk) goto L_08A6D824; } G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); L_08A6D824: ; L_08A6D828: ; goto exit_;  exit_: ; G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[22] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } if (tail != 0u) jump(ctx, tail); } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_330
} // namespace gt::game

#define HOT330(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_330::name, gt::ReturnKind::kind)
// HOT330(0x08A38540u, func_08A38540, Word);  // no comparable synthetic case yet
// HOT330(0x08A61018u, func_08A61018, Word);  // no comparable synthetic case yet
// HOT330(0x08A6EB58u, func_08A6EB58, Word);  // no comparable synthetic case yet
// HOT330(0x08AC4CB8u, func_08AC4CB8, Word);  // no comparable synthetic case yet
// HOT330(0x08B6065Cu, func_08B6065C, Word);  // no comparable synthetic case yet
HOT330(0x08B797F0u, func_08B797F0, Word);
// HOT330(0x08C252FCu, func_08C252FC, Word);  // no comparable synthetic case yet
HOT330(0x08C779C8u, func_08C779C8, Word);
// HOT330(0x08A6D698u, func_08A6D698, Word);  // no comparable synthetic case yet
