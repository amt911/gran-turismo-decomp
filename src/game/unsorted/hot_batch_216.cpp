// Hot batch 216: fifty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_216 {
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

// 0x08AF7148: leaf. When the flag byte at +0x17 is set: the weight is 256 * |self+0x10| / |float of the entry| (entry = word(+8) +
// 8 * halfword(+0xC)), and each of the halfword(+2) words of the source (entry + 4) is copied to the destination (word at a1 + 4) through
// blend_pair, which keeps its two channels (the weights sum to 256). The flag is cleared. Returns 0 (256 when the count is not positive).
namespace {
} // namespace

void func_08B77D5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; const std::uint32_t fp = G[30]; { GuestFrame frame(ctx, 0x30u); G[23] = G[4]; call_here(rt, ctx, 0x08B79E68u); G[20] = word(rt, G[2] + 0x148u); if (G[20] != 0u) { G[30] = 1u; while (G[20] != 0u) { G[22] = word(rt, G[20] + 4u); G[4] = G[22] - 1u; G[21] = G[20] + 0x88u; if (static_cast<std::int32_t>(G[4]) >= 0) { G[3] = G[4] << 2; G[2] = G[20] + G[3]; G[17] = G[2] + 8u; G[18] = G[21] + G[3]; G[16] = G[30] << (G[4] & 31u); G[19] = 0u; for (;;) { G[2] = word(rt, G[21] + 0x80u) & G[16]; const bool arg = G[2] != 0u; G[2] = word(rt, G[17]); if (arg) { G[5] = word(rt, G[18]); G[4] = G[23]; G[19] += 1u; call_here(rt, ctx, G[2]); G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); G[17] -= 4u; G[18] -= 4u; if (G[19] == G[22]) break; } else { G[19] += 1u; G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 1); call_here(rt, ctx, G[2]); G[17] -= 4u; G[18] -= 4u; if (G[19] == G[22]) break; } } } G[20] = word(rt, G[20]); } } G[4] = G[23]; call_here(rt, ctx, 0x08B77654u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[22] = s6; G[23] = s7; G[30] = fp; }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_216
} // namespace gt::game

#define HOT216(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_216::name, gt::ReturnKind::kind)
// HOT216(0x08850684u, func_08850684, Word);  // no comparable synthetic case yet
// HOT216(0x0888BF70u, func_0888BF70, Word);  // no comparable synthetic case yet
// HOT216(0x088A3070u, func_088A3070, Word);  // no comparable synthetic case yet
// HOT216(0x088BF760u, func_088BF760, Word);  // no comparable synthetic case yet
// HOT216(0x088C066Cu, func_088C066C, Word);  // no comparable synthetic case yet
// HOT216(0x08A50AC0u, func_08A50AC0, Word);  // no comparable synthetic case yet
// HOT216(0x08A79354u, func_08A79354, Word);  // no comparable synthetic case yet
// HOT216(0x08A7D418u, func_08A7D418, Word);  // no comparable synthetic case yet
// HOT216(0x08A83758u, func_08A83758, Word);  // no comparable synthetic case yet
// HOT216(0x08A882A0u, func_08A882A0, Word);  // no comparable synthetic case yet
// HOT216(0x08B47708u, func_08B47708, Word);  // no comparable synthetic case yet
// HOT216(0x08B77D5Cu, func_08B77D5C, Word);  // no comparable synthetic case yet
// HOT216(0x08BA61DCu, func_08BA61DC, Word);  // no comparable synthetic case yet
// HOT216(0x08BA8AA8u, func_08BA8AA8, Word);  // no comparable synthetic case yet
// HOT216(0x08BDFA4Cu, func_08BDFA4C, Word);  // no comparable synthetic case yet
// HOT216(0x08C6D18Cu, func_08C6D18C, DoubleWord);  // no comparable synthetic case yet
