// Structured rewrites of functions from 08A174CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A174CC {

using namespace gt::game::structured;

namespace {

// The callee-saved registers $s0-$s2 as the original holds them across its calls (callees spill them); restored on exit.
struct KeptRegisters_r19 {
    AllegrexContext &ctx;
    const u32 before[3];
    explicit KeptRegisters_r19(AllegrexContext &context) : ctx(context), before{context.gpr[16], context.gpr[17], context.gpr[18]} {}
    ~KeptRegisters_r19() {
        for (unsigned i = 0u; i < 3u; ++i) ctx.gpr[16u + i] = before[i];
    }
    KeptRegisters_r19(const KeptRegisters_r19 &) = delete;
    KeptRegisters_r19 &operator=(const KeptRegisters_r19 &) = delete;
    void hold(unsigned n, u32 value) { ctx.gpr[16u + n] = value; }  // $s0 + n
    u32 link() const { return ctx.gpr[31]; }
};

} // namespace

// (self, a1, six words a2..t3): unless bit 0x200 of self->flags (+0x58) is set, clears +0x28, calls 0x08A4D79C on a stacked
// copy of the six words and restores +0x3C; f0 is then self +0x28. v0 is the flag bit when skipped, else the call's result.
void func_08A4DAA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 block = frame.at(0x28u);
    for (u32 i = 0u; i < 6u; ++i) put(rt, block + i * 4u, argument(ctx, 2u + i));
    const u32 skip = word(rt, self + 0x58u) & 0x200u;
    give(ctx, skip);
    if (skip != 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    KeptRegisters_r19 kept(ctx);
    const u32 saved = word(rt, self + 0x3Cu);
    kept.hold(0u, saved);
    kept.hold(1u, self);
    put_float(rt, self + 0x28u, 0.0f);
    put(rt, frame.at(0u), block);
    call(rt, ctx, 0x08A4D79Cu, {self, first, block, 0u, 1u, argument(ctx, 5), argument(ctx, 6), argument(ctx, 7)});
    give_float(ctx, float_at(rt, self + 0x28u));
    put(rt, self + 0x3Cu, saved);
}

} // namespace st_08A174CC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A174CC;

// (command, value): on 1 with 0xFFFF resets the global slot 0x08CF6244 to the empty body 0x08D74FD0 + 0xC and registers
// 0x08CF6250 through 0x08B28DCC; on 0 with 0xFFFF unregisters 0x08CF6250, releases the slot and its body; returns 0xFFFF
// for any other argument, else what the last step leaves in v0.
GT_FUNCTION(0x08A174CCu, func_08A174CC, Void, (Game &game, u32 command, u32 value)) {
    constexpr u32 kSlot = 0x08CF6244u;
    constexpr u32 kTable = 0x08D74FD0u;
    Frame frame(game, 0x20u);
    if (command == 1u) {
        if (value != 0xFFFFu) {
            return;
        }
        put(game, kSlot + 4u, 0u);
        put(game, kSlot, kTable + 0xCu);
        func_08B28DCC(game, 0x08CF6250u);
        return;
    }
    if (command != 0u || value != 0xFFFFu) {
        return;
    }
    func_08B28DC4(game, 0x08CF6250u);
    const u32 pending = word(game, kSlot + 4u);
    if (pending != 0u) {
        gt_core_object_release_weak(game, pending);
    }
    const u32 inner = word(game, kSlot);
    const u32 owner = inner - 0xCu;
    if (owner != kTable) {
        const s32 uses_left = signed_of(func_08B60804(game, inner - 4u, 0xFFFFFFFFu));
        if (uses_left <= 0) func_08B8542C(game, owner);
    }
}

// (object, a1, a2, a3): tail-calls 0x0896A35C with a1, 0, 0 and then a2, a3, a3 when the flag behind the object's word is
// clear, else a3, a2, a3; t2 also carries a1. v0 holds a2 on the way in.
GT_FUNCTION(0x08A18088u, func_08A18088, Void, (Game &game, u32 object, u32 first, u32 second, u32 third)) {
    const u32 flag = word(game, word(game, object));
    if (flag == 0u) {
        func_0896A35C(game, first, 0u, 0u, second, third);
    } else {
        func_0896A35C(game, first, 0u, 0u, third, second);
    }
}

// Walks the 6-byte records at 0x08CDF574 (count at 0x08CDF56C): stores the running sum at each record's +0 and adds
// (halfword at +2 - halfword at +0) to it.
GT_FUNCTION(0x08A4F4D8u, func_08A4F4D8, Void, (Game &game)) {
    const u32 count = word(game, 0x08CDF56Cu);
    if (signed_of(count) <= 0) {
          // the upper half of the table's address, loaded in the branch's delay slot
        return;
    }
    u32 entry = 0x08CDF574u;
    u32 sum = 0u;
    for (u32 done = 0u; done != count; ++done) {
        const u32 next = u16_at(game, entry - 2u);
        const u32 previous = u16_at(game, entry - 4u);
        put16(game, entry, sum);
        sum += next - previous;
        entry += 6u;
    }
}

} // namespace gt::game

GT_DECOMP(0x08A4DAA0u, gt::game::st_08A174CC::func_08A4DAA0, gt::ReturnKind::Word);
