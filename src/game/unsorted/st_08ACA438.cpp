// Structured rewrites of functions from 08ACA438 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ACA438 {

using namespace gt::game::structured;

// Loops on the record at self(a0) + 0x164: locks it (0x08B344E0), reads flags +0x305 (enabled), +0x306 (stop), +0x304
// (zero flag), probes 0x08C7ADA8(self + 0x1C0) while enabled and not stopping, unlocks (0x08B3457C). When stop is set,
// tail-calls 0x08ACE768(self) after closing the frame; else 0x08ACE7A8(self) if probe >= 1 and zero flag clear, or 0x08B2E2B8(0x1388).
void func_08ACE898(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = self + 0x164u;
    {
        GuestFrame frame(ctx, 0x20u);
        for (;;) {
            call(rt, ctx, 0x08B344E0u, {record});
            const u32 enabled = u8_at(rt, self + 0x305u);
            u32 stop = u8_at(rt, self + 0x306u) & 0xFFu;
            const u32 zero_flag = u8_at(rt, self + 0x304u) & 0xFFu;
            u32 idle = 1u;
            if (enabled == 0u) {
                stop = 1u;
            } else if (stop == 0u) {
                call(rt, ctx, 0x08C7ADA8u, {self + 0x1C0u});
                idle = given(ctx) < 1u ? 1u : 0u;
            }
            call(rt, ctx, 0x08B3457Cu, {record});
            if (stop != 0u) break;
            if (idle == 0u && zero_flag == 0u) {
                call(rt, ctx, 0x08ACE7A8u, {self});
            } else {
                call(rt, ctx, 0x08B2E2B8u, {0x1388u});
            }
        }
    }
    tail_call(ctx, 0x08ACE768u, {self});
}

} // namespace st_08ACA438
} // namespace gt::game

GT_DECOMP(0x08ACE898u, gt::game::st_08ACA438::func_08ACE898, gt::ReturnKind::Word);
