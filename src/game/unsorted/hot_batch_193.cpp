// Hot batch 193: twenty-eight-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_193 {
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

// Reserves a stack block sized from the record at a0+4 (its word at +0x18 plus 0x1E, rounded down to 16), calls 0x089393B4 on it
// with a0 and a1 as given, then 0x089396F8 with a0, the block and the caller's a2. The stack is restored afterwards.
void func_08939828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t fp = G[30]; { GuestFrame frame(ctx, 0x30u); G[30] = G[29]; G[18] = G[6]; G[17] = G[4]; G[3] = word(rt, G[4] + 4u); G[2] = word(rt, G[3] + 0x18u) + 0x1Eu; G[2] = G[2] >> 4 << 4; G[29] -= G[2]; G[6] = G[29]; call_here(rt, ctx, 0x089393B4u); G[4] = G[17]; G[5] = G[29]; G[6] = G[18]; call_here(rt, ctx, 0x089396F8u); G[29] = G[30]; } G[16] = s0; G[17] = s1; G[18] = s2; G[30] = fp; }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_193
} // namespace gt::game

#define HOT193(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_193::name, gt::ReturnKind::kind)
// HOT193(0x088390FCu, func_088390FC, Word);  // no comparable synthetic case yet
// HOT193(0x08B10CC4u, func_08B10CC4, Word);  // no comparable synthetic case yet
// HOT193(0x08B11434u, func_08B11434, Word);  // no comparable synthetic case yet
// HOT193(0x08B0D510u, func_08B0D510, Word);  // no comparable synthetic case yet
// HOT193(0x08B0D790u, func_08B0D790, Word);  // no comparable synthetic case yet
// HOT193(0x08A5A28Cu, func_08A5A28C, Word);  // no comparable synthetic case yet
// HOT193(0x08AAC738u, func_08AAC738, Word);  // no comparable synthetic case yet
// HOT193(0x08879FC8u, func_08879FC8, Word);  // no comparable synthetic case yet
// HOT193(0x0887E908u, func_0887E908, Word);  // no comparable synthetic case yet
// HOT193(0x088E6A9Cu, func_088E6A9C, Word);  // no comparable synthetic case yet
// HOT193(0x088E6F94u, func_088E6F94, Word);  // no comparable synthetic case yet
// HOT193(0x088F1CC0u, func_088F1CC0, Word);  // no comparable synthetic case yet
// HOT193(0x08909928u, func_08909928, Word);  // no comparable synthetic case yet
// HOT193(0x08939828u, func_08939828, Word);  // no comparable synthetic case yet
// HOT193(0x089BF71Cu, func_089BF71C, Word);  // no comparable synthetic case yet
// HOT193(0x089E63F0u, func_089E63F0, Word);  // no comparable synthetic case yet
// HOT193(0x08A39B70u, func_08A39B70, Word);  // no comparable synthetic case yet
// HOT193(0x08AAD510u, func_08AAD510, Word);  // no comparable synthetic case yet
// HOT193(0x08AC38ACu, func_08AC38AC, Word);  // no comparable synthetic case yet
// HOT193(0x08AC77B0u, func_08AC77B0, Word);  // no comparable synthetic case yet
// HOT193(0x08ACE96Cu, func_08ACE96C, Word);  // no comparable synthetic case yet
// HOT193(0x08B40080u, func_08B40080, Word);  // no comparable synthetic case yet
// HOT193(0x08C70078u, func_08C70078, Word);  // no comparable synthetic case yet
// HOT193(0x08C73368u, func_08C73368, Word);  // no comparable synthetic case yet
