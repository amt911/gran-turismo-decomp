// Structured rewrites of functions from 088E1C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Advances the connection self (a0) with flag (a1 & 0xFF): its virtual +0x34 marks it (sets +0x530 = 3 when clear)
// and returns 1; else the sink at +0x538 takes the pending object at +0xA8 through its virtual +0x3C and, on success,
// virtual +0x5C gets the data from 0x08B08AC0(pending) with its size from 0x088D4808 and the counters are cleared.
GT_FUNCTION(0x088EB234u, func_088EB234, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    if (call_virtual(game, self, 0x34u, {self, a1}).v0 != 0u) {
        if (word(game, self + 0x530u) == 0u) put(game, self + 0x530u, 3u);
        return 1u;
    }
    const u32 sink = word(game, self + 0x538u);
    if (call_virtual(game, sink, 0x3Cu, {sink, word(game, self + 0xA8u), flag}).v0 == 0u) {
        return 0u;
    }
    const u32 target = word(game, self + 0x538u);
    const u32 pending = word(game, self + 0xA8u);
    const u32 table = word(game, target);
    const u32 send = word(game, table + 0x5Cu);
    const u32 data = func_08B08AC0(game, pending);
    const u32 size = func_088D4808(game);
    call_address(game, send, {target, data, size});
    put(game, self + 0x574u, 0u);
    put(game, self + 0x560u, 0u);
    put(game, self + 0x564u, 0u);
    put(game, self + 0x568u, 0u);
    put(game, self + 0x570u, 0u);
    return 1u;
}

} // namespace gt::game
