// Structured rewrites of functions from 088E1C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E1C04_r2099 {

using namespace gt::game::structured;

// Advances the connection self (a0) with flag (a1 & 0xFF): its virtual +0x34 marks it (sets +0x530 = 3 when clear)
// and returns 1; else the sink at +0x538 takes the pending object at +0xA8 through its virtual +0x3C and, on success,
// virtual +0x5C gets the data from 0x08B08AC0(pending) with its size from 0x088D4808 and the counters are cleared.
void func_088EB234(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    if (call_virtual(rt, ctx, self, 0x34u, {self, argument(ctx, 1)}) != 0u) {
        if (word(rt, self + 0x530u) == 0u) put(rt, self + 0x530u, 3u);
        give(ctx, 1u);
        return;
    }
    const u32 sink = word(rt, self + 0x538u);
    if (call_virtual(rt, ctx, sink, 0x3Cu, {sink, word(rt, self + 0xA8u), flag}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 target = word(rt, self + 0x538u);
    const u32 pending = word(rt, self + 0xA8u);
    const u32 table = word(rt, target);
    const u32 send = word(rt, table + 0x5Cu);
    const u32 data = call(rt, ctx, 0x08B08AC0u, {pending});
    const u32 size = call(rt, ctx, 0x088D4808u);
    (void)call(rt, ctx, send, {target, data, size});
    put(rt, self + 0x574u, 0u);
    put(rt, self + 0x560u, 0u);
    put(rt, self + 0x564u, 0u);
    put(rt, self + 0x568u, 0u);
    put(rt, self + 0x570u, 0u);
    give(ctx, 1u);
}

} // namespace st_088E1C04_r2099
} // namespace gt::game

GT_DECOMP(0x088EB234u, gt::game::st_088E1C04_r2099::func_088EB234, gt::ReturnKind::Word);
