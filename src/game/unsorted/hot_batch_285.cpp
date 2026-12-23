// Hot batch 285: seventy-three-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (renderer defaults, state marks, a three-part number comparison and stream defaults).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_285 {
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

// 0x08B72440 (a0 = A, a1 = B: each points at a record whose word +0 is its kind; a leaf, no calls): returns -1, 0 or 1 comparing the
// two records. A kind below 2 on either side gives 1. Kind 4 against kind 4 gives B's word +4 minus A's; kind 2 against kind 2 gives 0; a
// kind 4 or 2 on one side alone decides by the other side's word +4 being zero. Otherwise words +4 decide when they differ (-1 when A's is
// non-zero, else 1). When they are equal, the signed words +8 decide, then the unsigned words +0x10 and +0x14 (see the branches below).
// v1 is the kind of A, except for the kind-4 pair (B's word +4) and the +4 tie-break (A's word +4).
void func_08B72440(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 a = ctx.gpr[4];
    const u32 b = ctx.gpr[5];
    const u32 one = 1u;
    const u32 minus_one = 0xFFFFFFFFu;
    const auto done = [&](u32 v0, u32 v1) {
        ctx.gpr[2] = v0;
        ctx.gpr[3] = v1;
    };

    const u32 kind_a = word(rt, a);
    if (kind_a < 2u) {
        done(one, kind_a);
        return;
    }
    const u32 kind_b = word(rt, b);
    if (kind_b < 2u) {
        done(one, kind_a);
        return;
    }
    if (kind_a == 4u) {
        if (kind_b == 4u) {
            const u32 b4 = word(rt, b + 0x4u);
            done(b4 - word(rt, a + 0x4u), b4);
            return;
        }
        done(word(rt, a + 0x4u) == 0u ? one : minus_one, kind_a);
        return;
    }
    if (kind_a == 2u) {
        if (kind_b == 2u) {
            done(0u, kind_a);
            return;
        }
        done(word(rt, b + 0x4u) == 0u ? minus_one : one, kind_a);
        return;
    }
    if (kind_b == 4u) {
        done(word(rt, b + 0x4u) == 0u ? minus_one : one, kind_a);
        return;
    }
    if (kind_b == 2u) {
        done(word(rt, a + 0x4u) == 0u ? one : minus_one, kind_a);
        return;
    }

    const u32 a4 = word(rt, a + 0x4u);
    const u32 b4 = word(rt, b + 0x4u);
    if (a4 != b4) {
        done(a4 == 0u ? one : minus_one, a4);
        return;
    }
    const s32 a8 = static_cast<s32>(word(rt, a + 0x8u));
    const s32 b8 = static_cast<s32>(word(rt, b + 0x8u));
    if (b8 < a8) {
        done(a4 != 0u ? minus_one : one, a4);
        return;
    }
    if (a8 < b8) {
        done(a4 == 0u ? minus_one : one, a4);
        return;
    }
    const u32 a14 = word(rt, a + 0x14u);
    const u32 b14 = word(rt, b + 0x14u);
    if (b14 < a14) {
        done(a4 != 0u ? minus_one : one, a4);
        return;
    }
    if (b14 != a14) {
        done(a4 == 0u ? minus_one : one, a4);
        return;
    }
    const u32 a10 = word(rt, a + 0x10u);
    const u32 b10 = word(rt, b + 0x10u);
    if (b10 < a10) {
        done(a4 != 0u ? minus_one : one, a4);
        return;
    }
    if (a10 < b10) {
        done(a4 == 0u ? minus_one : one, a4);
        return;
    }
    done(0u, a4);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_285
} // namespace gt::game

#define HOT285(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_285::name, gt::ReturnKind::kind)
HOT285(0x08B72440u, func_08B72440, Word);
