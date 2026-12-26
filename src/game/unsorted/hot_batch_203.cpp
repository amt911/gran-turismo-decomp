// Hot batch 203: thirty-eight-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_203 {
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

// Shared body of 0x08C5DCF8 and 0x08C5DDD8: a0 is an object whose flag (a3 != 0) is stored at +4, its vtable is 0x08CDB7F0 and +8 is
// cleared; then 0x08B35F60(a2) gives n, 0x08B6461C(n + 1) gives the slot, 0x08B79A88(slot, a2, n + 1) and the slot at +0x10, and
// 0x08B610C0(object, a1) finishes it.
void build_chain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 first_arg = ctx.gpr[5];
    const u32 second_arg = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] != 0u ? 1u : 0u;
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
    ctx.gpr[7] = flag;
    put(rt, object + 4u, flag);
    put(rt, object, 0x08CDB7F0u);
    put(rt, object + 8u, 0u);
    ctx.gpr[4] = second_arg;
    call_here(rt, ctx, 0x08B35F60u);
    const u32 count = ctx.gpr[2] + 1u;
    ctx.gpr[4] = count;
    call_here(rt, ctx, 0x08B6461Cu);
    const u32 slot = ctx.gpr[2];
    ctx.gpr[4] = slot;
    ctx.gpr[5] = second_arg;
    ctx.gpr[6] = count;
    call_here(rt, ctx, 0x08B79A88u);
    put(rt, object + 0x10u, slot);
    ctx.gpr[5] = first_arg;
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08B610C0u);
}
// Shared body of 0x08BDDAD8 and 0x08BDDBA0 (the callee differs): copies the source a2 into the destination a1 two bytes at a time, as
// many pairs as (word(a0+4) - a2) / 2 (signed), then `callee(word(a0+4), frame)` runs, and word(a0+4) drops by (a2 - a1) rounded down
// to even; a1 is returned.
void copy_pairs_and_trim(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 callee) {
    const u32 object = ctx.gpr[4];
    const u32 destination = ctx.gpr[5];
    const u32 source_start = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}});
    const s32 pairs = static_cast<s32>(word(rt, object + 4u) - source_start) >> 1;
    ctx.gpr[8] = static_cast<u32>(pairs);
    u32 source = source_start;
    u32 out = destination;
    if (pairs > 0) {
        for (s32 i = 0; i < pairs; ++i) {
            store8(out, load8(source));
            store8(out + 1u, load8(source + 1u));
            source += 2u;
            out += 2u;
        }
        ctx.gpr[7] = static_cast<u32>(pairs);
    }
    ctx.gpr[5] = word(rt, object + 4u);
    ctx.gpr[6] = frame.at(0u);
    ctx.gpr[4] = out;
    call_here(rt, ctx, callee);
    const u32 remaining = word(rt, object + 4u) - ((source_start - destination) & ~1u);
    put(rt, object + 4u, remaining);
    ctx.gpr[3] = remaining;
    ctx.gpr[2] = destination;
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_203
} // namespace gt::game

#define HOT203(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_203::name, gt::ReturnKind::kind)
// HOT203(0x08841D04u, func_08841D04, Word);  // no comparable synthetic case yet
// HOT203(0x089C7090u, func_089C7090, Word);  // no comparable synthetic case yet
// HOT203(0x08841D9Cu, func_08841D9C, Word);  // no comparable synthetic case yet
// HOT203(0x08841E34u, func_08841E34, Word);  // no comparable synthetic case yet
// HOT203(0x08841F80u, func_08841F80, Word);  // no comparable synthetic case yet
// HOT203(0x088420B0u, func_088420B0, Word);  // no comparable synthetic case yet
// HOT203(0x08842908u, func_08842908, Word);  // no comparable synthetic case yet
// HOT203(0x08A025F4u, func_08A025F4, Word);  // no comparable synthetic case yet
// HOT203(0x0882F708u, func_0882F708, Word);  // no comparable synthetic case yet
// HOT203(0x0880D148u, func_0880D148, Word);  // no comparable synthetic case yet
// HOT203(0x0883916Cu, func_0883916C, Word);  // no comparable synthetic case yet
// HOT203(0x0880D1E0u, func_0880D1E0, Word);  // no comparable synthetic case yet
// HOT203(0x0880B938u, func_0880B938, Word);  // no comparable synthetic case yet
// HOT203(0x08833CACu, func_08833CAC, Word);  // no comparable synthetic case yet
// HOT203(0x08877CCCu, func_08877CCC, Word);  // no comparable synthetic case yet
// HOT203(0x088E6548u, func_088E6548, Word);  // no comparable synthetic case yet
// HOT203(0x089C83A4u, func_089C83A4, Word);  // no comparable synthetic case yet
// HOT203(0x089FD040u, func_089FD040, Word);  // no comparable synthetic case yet
// HOT203(0x089FD794u, func_089FD794, Word);  // no comparable synthetic case yet
// HOT203(0x08A028F4u, func_08A028F4, Word);  // no comparable synthetic case yet
// HOT203(0x08A4064Cu, func_08A4064C, Word);  // no comparable synthetic case yet
// HOT203(0x08A5767Cu, func_08A5767C, Word);  // no comparable synthetic case yet
// HOT203(0x08A5E164u, func_08A5E164, Word);  // no comparable synthetic case yet
// HOT203(0x08A5E1FCu, func_08A5E1FC, Word);  // no comparable synthetic case yet
// HOT203(0x08A86078u, func_08A86078, Word);  // no comparable synthetic case yet
// HOT203(0x08A8DAB4u, func_08A8DAB4, Word);  // no comparable synthetic case yet
// HOT203(0x08A927B8u, func_08A927B8, Word);  // no comparable synthetic case yet
// HOT203(0x08A92850u, func_08A92850, Word);  // no comparable synthetic case yet
// HOT203(0x08AA6908u, func_08AA6908, Word);  // no comparable synthetic case yet
// HOT203(0x08ABBE60u, func_08ABBE60, Word);  // no comparable synthetic case yet
// HOT203(0x08B10FE8u, func_08B10FE8, Word);  // no comparable synthetic case yet
// HOT203(0x08B2D584u, func_08B2D584, Word);  // no comparable synthetic case yet
// HOT203(0x08B61484u, func_08B61484, Word);  // no comparable synthetic case yet
// HOT203(0x08C792ECu, func_08C792EC, Word);  // no comparable synthetic case yet
