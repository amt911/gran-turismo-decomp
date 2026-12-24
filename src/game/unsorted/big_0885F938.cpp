// Big function 0x0885F938: structured C written from tools/disasm and repaired against the asm (equiv drafts, 2026-12-16).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0885F938 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x0885F938 (a0 = this, a1 = an index, a2 = two 0x30-byte records, a3 = a value, t0 = a count (a negative one is
// taken as zero), t1 and t2 = two flags kept as bytes): for both records, 0x088D698C(this + 0x5AC) counts something and
// a positive answer gets 0x08897130(record); unless 0x088977D4(record) answers -1, the record's flags are set
// (0x0889715C, 0x088975B4), the entry selected by the byte at this + 0x4120 + index * 0x50 + i + 4 (or the t2 flag for
// -1) is adjusted (0x0885DF24), and 0x088F8A84(this + 0x5B4, index, count) finishes (a tail call).
void func_0885F938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    u32 record = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    const u32 count_input = ctx.gpr[8];
    const u32 first_flag = ctx.gpr[9] & 0xFFu;
    const u32 second_flag = ctx.gpr[10] & 0xFFu;
    const u32 negative = count_input >> 31;           // srl s6, t0, 31
    const u32 count = negative != 0u ? 0u : count_input;  // movn t0, zero, s6
    {
        GuestFrame frame(ctx, 0x40u);
        u32 entry = self + index * 0x50u + 0x4120u;
        for (u32 i = 0u; i != 2u; ++i) {
            const u32 found = call(rt, ctx, 0x088D698Cu, {word(rt, self + 0x5ACu)});
            ctx.gpr[5] = found;
            if (static_cast<s32>(found) > 0) call(rt, ctx, 0x08897130u, {record, found});
            if (call(rt, ctx, 0x088977D4u, {record}) != 0xFFFFFFFFu) {
                call(rt, ctx, 0x0889715Cu, {record, first_flag});
                call(rt, ctx, 0x088975B4u, {record, negative});
                if (call(rt, ctx, 0x088D4D9Cu, {word(rt, self + 0x5ACu) + 4u}) == 1u) {
                    if (index == 2u) call(rt, ctx, 0x088975B4u, {record, 1u});
                }
                const s32 selection = static_cast<std::int8_t>(rt.memory().load8(entry + 4u));
                u32 argument = second_flag;
                if (selection != -1) argument = rt.memory().load8(self + static_cast<u32>(selection) * 0x50u + 0x4138u);
                call(rt, ctx, 0x0885DF24u, {self, index, value, record, i, argument});
            }
            ++entry;
            record += 0x30u;
        }
    }
    tail_call(ctx, 0x088F8A84u, {word(rt, self + 0x5B4u), index, count});
}

} // namespace
} // namespace big_0885F938
} // namespace gt::game
GT_DECOMP(0x0885F938u, gt::game::big_0885F938::func_0885F938, gt::ReturnKind::Word);

