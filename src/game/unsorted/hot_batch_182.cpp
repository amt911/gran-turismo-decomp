// Hot batch 182: seventeen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_182 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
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

void release_owner(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 owner = word(rt, self + 4u);
    if (owner == 0u) return;
    call_indirect(rt, ctx, word(rt, word(rt, owner)), {owner, word(rt, self)});
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_182
} // namespace gt::game

#define HOT182(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_182::name, gt::ReturnKind::kind)
// HOT182(0x08938940u, func_08938940, Word);  // no comparable synthetic case yet
// HOT182(0x089B4D94u, func_089B4D94, Word);  // no comparable synthetic case yet
// HOT182(0x08A19020u, func_08A19020, Word);  // no comparable synthetic case yet
// HOT182(0x08A215F0u, func_08A215F0, Word);  // no comparable synthetic case yet
// HOT182(0x08AB3E04u, func_08AB3E04, Word);  // no comparable synthetic case yet
// HOT182(0x08B32350u, func_08B32350, Word);  // no comparable synthetic case yet
// HOT182(0x08B32994u, func_08B32994, Word);  // no comparable synthetic case yet
// HOT182(0x08BBC0A0u, func_08BBC0A0, Word);  // no comparable synthetic case yet
// HOT182(0x08C21258u, func_08C21258, Word);  // no comparable synthetic case yet
// HOT182(0x08C723C8u, func_08C723C8, Word);  // no comparable synthetic case yet
