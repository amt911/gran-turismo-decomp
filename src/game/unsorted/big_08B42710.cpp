// 0x08B42710 (a0 = this, a1 = a mode byte): a 64-bit stamp throttle, written from tools.disasm. The object at
// word(this + 0xB0) answers a 64-bit stamp (v0, v1) through its vtable slot +0x1C; the distance to the stamp kept at
// +0x918 / +0x91C becomes a magnitude (sign applied to both halves, then a two's-complement negation with a borrow).
// A nonzero mode, a magnitude whose high word is positive, or a low word from 0x4E21 on runs the work at once. A
// smaller one asks the object at word(this + 0x930): when its word +0x644 is 0x64 the function ends with v0 = that
// object; otherwise the work runs only when the low word reaches 0xBB9 (and the high word is zero), else v0 is the
// `sltiu` answer (1) left by the delay slot. The work builds a record in the 0x550-byte frame through 0x08B47AB8 /
// 0x08B47AD4 / 0x08B47B40, fills its words +8 / +0xC with the stamp, stores the stamp at +0x918 / +0x91C and calls
// 0x08B426A8(this, this's virtual +0x94, record, 1) before 0x08B47ACC(record) ends it (v0 is that call's).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B42710 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// s0-s3 hold what the original keeps in them: the callees save them on the guest stack, and 0x08B3EE18's search of a
// garbage list can walk that far and find `this` there.
struct KeptRegisters {
    explicit KeptRegisters(AllegrexContext &context) : ctx(context) {
        for (unsigned i = 0u; i < 4u; ++i) value[i] = ctx.gpr[16u + i];
    }
    ~KeptRegisters() {
        for (unsigned i = 0u; i < 4u; ++i) ctx.gpr[16u + i] = value[i];
    }
    AllegrexContext &ctx;
    u32 value[4];
};

void func_08B42710(Runtime &rt, AllegrexContext &ctx) {
    const KeptRegisters kept(ctx);
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5] & 0xFFu;
    GuestFrame frame(ctx, 0x550u);
    const u32 source = word(rt, self + 0xB0u);
    const u32 source_vtable = word(rt, source);
    ctx.gpr[16] = mode;
    ctx.gpr[17] = self;
    ctx.gpr[3] = source_vtable;  // `lw $v1, 0($a0)` before the jalr: a slot that leaves $v1 returns it
    const GuestResult stamp = call_guest(rt, ctx, word(rt, source_vtable + 0x1Cu), {source}, {});
    const u32 stamp_low = stamp.v0;
    const u32 stamp_high = stamp.v1;
    ctx.gpr[2] = stamp.v0;
    ctx.gpr[3] = stamp.v1;
    ctx.gpr[18] = stamp_low;
    ctx.gpr[19] = stamp_high;
    // The distance to the previous stamp, as a magnitude (low_m, high_m).
    u32 low = stamp_low - word(rt, self + 0x918u);
    const u32 borrow = stamp_low < low ? 1u : 0u;
    u32 high = stamp_high - word(rt, self + 0x91Cu) - borrow;
    const u32 sign = static_cast<u32>(static_cast<s32>(high) >> 31);
    low ^= sign;
    high ^= sign;
    const u32 low_magnitude = low - sign;
    const u32 high_magnitude = high - sign - (low < low_magnitude ? 1u : 0u);

    bool work = mode != 0u || static_cast<s32>(high_magnitude) > 0;
    if (!work && high_magnitude == 0u && low_magnitude >= 0x4E21u) work = true;
    if (!work) {
        const u32 previous = word(rt, self + 0x930u);
        if (word(rt, previous + 0x644u) == 0x64u) {
            ctx.gpr[2] = previous;
            return;
        }
        // From here the high word is zero or negative (a negative one is "not small" for the original).
        ctx.gpr[2] = low_magnitude < 0xBB9u ? 1u : 0u;
        if (high_magnitude != 0u || low_magnitude < 0xBB9u) return;
    }
    (void)call(rt, ctx, 0x08B47AB8u, {frame.at(0u)});
    put(rt, frame.at(0x14u), 2u);
    (void)call(rt, ctx, 0x08B47AD4u, {frame.at(0u), 0x10u});
    const u32 record = call(rt, ctx, 0x08B47B40u, {frame.at(0u), 0u});
    put(rt, record + 8u, stamp_low);
    put(rt, record + 0xCu, stamp_high);
    put(rt, record, 0u);
    put(rt, record + 4u, 0u);
    const u32 vtable = word(rt, self);
    ctx.gpr[3] = vtable;  // `lw $v1, 0($s1)` before the second jalr
    put(rt, self + 0x918u, stamp_low);
    put(rt, self + 0x91Cu, stamp_high);
    const u32 handler = call_indirect(rt, ctx, word(rt, vtable + 0x94u), {self});
    (void)call(rt, ctx, 0x08B426A8u, {self, handler, frame.at(0u), 1u});
    (void)call(rt, ctx, 0x08B47ACCu, {frame.at(0u)});
}

} // namespace
} // namespace big_08B42710
} // namespace gt::game

GT_DECOMP(0x08B42710u, gt::game::big_08B42710::func_08B42710, gt::ReturnKind::Word);
