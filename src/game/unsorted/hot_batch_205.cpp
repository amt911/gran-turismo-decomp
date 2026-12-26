// Hot batch 205: forty-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_205 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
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

// Clamp helper for 0899D174 / 0899D214: stores `value` at a0's +0x120, clamps it into the range +0x124 .. +0x128 (storing each clamp),
// and when the result is not `base` (the old +0x120) sets 0x60 in the flags at +0x13C. Answers bit 5 of the flags.
u32 store_clamped_field(psprecomp::Runtime &rt, u32 self, float base, float value) {
    put_float(rt, self + 0x120u, value);
    float clamped = value;
    const float lower = float_at(rt, self + 0x124u);
    if (value < lower) {
        clamped = lower;
        put_float(rt, self + 0x120u, lower);
    }
    const float upper = float_at(rt, self + 0x128u);
    if (upper < clamped) {
        clamped = upper;
        put_float(rt, self + 0x120u, upper);
    }
    u32 flags = word(rt, self + 0x13Cu);
    if (!(base == clamped)) {
        flags |= 0x60u;
        put(rt, self + 0x13Cu, flags);
    }
    return (flags >> 5) & 1u;
}
// Sets or clears bit 4 of the flags at a0 + 0x8A (and the bit of a1 in +0x8B that matches it) around 0x08AEB808 / 0x08AEB82C, then
// does the same on the word at +0xC with a1 (nonzero sets the bit, zero clears it).
void func_08ADFCEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5];
    const u32 wanted = flag == 0u ? 0u : 4u;
    const u32 flags = self + 0x8Au;
    GuestFrame frame(ctx, 0x20u);
    const u32 current = sext(load8(flags + 1u), 8) & 4u;
    ctx.gpr[2] = current;
    if (current != wanted) {
        call_here(rt, ctx, 0x08AEB808u);
        store8(self + 0x8Au, load8(self + 0x8Au) | 4u);
        const u32 changed = (load8(flags + 1u) & ~4u) | wanted;
        ctx.gpr[3] = changed;
        store8(flags + 1u, changed);
        call_here(rt, ctx, 0x08AEB82Cu);
    }
    call_here(rt, ctx, 0x08AEB808u);
    const u32 state = word(rt, self + 0xCu);
    const u32 next = flag != 0u ? (state | 4u) : (state & ~4u);
    ctx.gpr[2] = next;
    put(rt, self + 0xCu, next);
    call_here(rt, ctx, 0x08AEB82Cu);
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_205
} // namespace gt::game

#define HOT205(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_205::name, gt::ReturnKind::kind)
// HOT205(0x088288DCu, func_088288DC, Word);  // no comparable synthetic case yet
// HOT205(0x08BFFC10u, func_08BFFC10, Word);  // no comparable synthetic case yet
// HOT205(0x08C0AF24u, func_08C0AF24, Word);  // no comparable synthetic case yet
// HOT205(0x08C0B204u, func_08C0B204, Word);  // no comparable synthetic case yet
// HOT205(0x08C1B07Cu, func_08C1B07C, Word);  // no comparable synthetic case yet
// HOT205(0x0882897Cu, func_0882897C, Word);  // no comparable synthetic case yet
// HOT205(0x08828A1Cu, func_08828A1C, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B8FCu, func_08A8B8FC, Word);  // no comparable synthetic case yet
// HOT205(0x08C0B060u, func_08C0B060, Word);  // no comparable synthetic case yet
// HOT205(0x08A6C528u, func_08A6C528, Word);  // no comparable synthetic case yet
// HOT205(0x08C1984Cu, func_08C1984C, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B99Cu, func_08A8B99C, Word);  // no comparable synthetic case yet
// HOT205(0x0885EA5Cu, func_0885EA5C, Word);  // no comparable synthetic case yet
// HOT205(0x0887A038u, func_0887A038, Word);  // no comparable synthetic case yet
// HOT205(0x08895BFCu, func_08895BFC, Word);  // no comparable synthetic case yet
// HOT205(0x08896B40u, func_08896B40, Word);  // no comparable synthetic case yet
// HOT205(0x088EC09Cu, func_088EC09C, Word);  // no comparable synthetic case yet
// HOT205(0x08928880u, func_08928880, Word);  // no comparable synthetic case yet
// HOT205(0x089ADA98u, func_089ADA98, Word);  // no comparable synthetic case yet
// HOT205(0x08A1D398u, func_08A1D398, Word);  // no comparable synthetic case yet
// HOT205(0x08A32974u, func_08A32974, Word);  // no comparable synthetic case yet
// HOT205(0x08A3AD70u, func_08A3AD70, Word);  // no comparable synthetic case yet
// HOT205(0x08A6A038u, func_08A6A038, Word);  // no comparable synthetic case yet
// HOT205(0x08A72AF4u, func_08A72AF4, Word);  // no comparable synthetic case yet
// HOT205(0x08A838C0u, func_08A838C0, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B678u, func_08A8B678, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B718u, func_08A8B718, Word);  // no comparable synthetic case yet
// HOT205(0x08A8B7B8u, func_08A8B7B8, Word);  // no comparable synthetic case yet
// HOT205(0x08AA9AC8u, func_08AA9AC8, Word);  // no comparable synthetic case yet
// HOT205(0x08AD1F9Cu, func_08AD1F9C, Word);  // no comparable synthetic case yet
HOT205(0x08ADFCECu, func_08ADFCEC, Word);
// HOT205(0x08B05F9Cu, func_08B05F9C, Float);  // a synthetic case mismatched: two NaN inputs, the payload of the add.s depends on the host operand order (FINDINGS, NaN payload)
// HOT205(0x08B47FD8u, func_08B47FD8, Word);  // no comparable synthetic case yet
// HOT205(0x08BDDCC8u, func_08BDDCC8, Word);  // no comparable synthetic case yet
// HOT205(0x08C2E724u, func_08C2E724, Word);  // no comparable synthetic case yet
// HOT205(0x08C5942Cu, func_08C5942C, Word);  // no comparable synthetic case yet
// HOT205(0x08C74D38u, func_08C74D38, Word);  // no comparable synthetic case yet
