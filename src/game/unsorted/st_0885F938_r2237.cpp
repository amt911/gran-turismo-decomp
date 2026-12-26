// Structured rewrites of functions from 0885F938 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885F938_r2237 {

using namespace gt::game::structured;

namespace {

// The epilogue's reload: the saved registers come back from their frame slots, which a callee may have rewritten.
static void restore_saved_r2237(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame,
                                std::initializer_list<std::pair<unsigned, u32>> slots) {
    for (const auto &[reg, offset] : slots) ctx.gpr[reg] = word(rt, frame.at(offset));
}

// ra as the last `jal` of a function leaves it, when the epilogue loaded ra before that call.
static void leave_return_address_r2237(AllegrexContext &ctx, u32 address) { ctx.gpr[31] = address; }

} // namespace

// Processes two 0x30-byte records starting at a2 for the object self (a0) and index (a1): applies the count from
// 0x088D698C and, for each accepted record (0x088977D4 != -1), marks it (0x0889715C / 0x088975B4) and hands it to
// 0x0885DF24 with the flag chosen by the signed byte at record +4 of the entry table. Tail-calls 0x088F8A84.
void func_0885F938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 record = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    const s32 count_input = signed_of(argument(ctx, 4));
    const u32 first_flag = argument(ctx, 5) & 0xFFu;
    const u32 second_flag = argument(ctx, 6) & 0xFFu;
    const u32 negative = count_input < 0 ? 1u : 0u;
    const u32 count = negative != 0u ? 0u : static_cast<u32>(count_input);
    u32 final_count = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        const Saved saved(rt, ctx, frame,
                          {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                           {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
        put(rt, frame.at(4u), value);
        put(rt, frame.at(0u), count);
        u32 entry = self + index * 0x50u + 0x4120u;
        for (u32 i = 0u; i != 2u; ++i) {
            const u32 found = call(rt, ctx, 0x088D698Cu, {word(rt, self + 0x5ACu)});
            const bool positive = signed_of(found) > 0;
            if (positive) call(rt, ctx, 0x08897130u, {record, found});
            // a1 is still `found` (0x088977D4 ignores it) and a0 becomes `record` again
            const u32 state = call(rt, ctx, 0x088977D4u, {record, found});
            if (state != 0xFFFFFFFFu) {
                // a0 is reloaded with `record` in the delay slot; a1 takes first_flag
                call(rt, ctx, 0x0889715Cu, {record, first_flag});
                call(rt, ctx, 0x088975B4u, {record, negative});
                if (call(rt, ctx, 0x088D4D9Cu, {word(rt, self + 0x5ACu) + 4u}) == 1u) {
                    if (index == 2u) call(rt, ctx, 0x088975B4u, {record, 1u});
                }
                const s32 selection = s8_at(rt, entry + 4u);
                u32 flag = second_flag;
                if (selection != -1) flag = u8_at(rt, self + static_cast<u32>(selection) * 0x50u + 0x4138u);
                call(rt, ctx, 0x0885DF24u, {self, index, word(rt, frame.at(4u)), record, i, flag});
            }
            ++entry;
            record += 0x30u;
        }
        final_count = word(rt, frame.at(0u));
        target = word(rt, self + 0x5B4u);
        restore_saved_r2237(rt, ctx, frame,
                            {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                             {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    }
    tail_call(ctx, 0x088F8A84u, {target, index, final_count});
}

} // namespace st_0885F938_r2237
} // namespace gt::game

GT_DECOMP(0x0885F938u, gt::game::st_0885F938_r2237::func_0885F938, gt::ReturnKind::Word);
