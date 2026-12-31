// Structured rewrites of functions from 088E1C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088E.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Advances the connection self (a0) with flag (flag_word & 0xFF): its virtual +0x34 marks it (sets +0x530 = 3 when clear)
// and returns 1; else the sink at +0x538 takes the pending object at +0xA8 through its virtual +0x3C and, on success,
// virtual +0x5C gets the data from 0x08B08AC0(pending) with its size from 0x088D4808 and the counters are cleared.
GT_FUNCTION(0x088EB234u, Class_08CC38B8_send_pending_object, Word, (Game &game, Ptr<Object_088EB088> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    if (call_virtual(game, self, 0x34u, {self, flag_word}).v0 != 0u) {
        if (self->f530 == 0u) self->f530 = 3u;
        return 1u;
    }
    const Ptr<Object_08B08450> sink = self->manager;
    if (call_virtual(game, sink, 0x3Cu, {sink, self->pending_object, flag}).v0 == 0u) {
        return 0u;
    }
    const Ptr<Object_08B08450> target = self->manager;
    const Ptr<Object_08B089DC> pending = self->pending_object;
    const Ptr<Object_088EAB7C_vtable> table = target->method_table;
    const u32 send = table->send_pending;
    const u32 data = func_08B08AC0(game, pending);
    const u32 size = func_088D4808(game);
    call_address(game, send, {target, data, size});
    self->f574 = 0u;
    self->poll_count = 0u;
    self->f564 = 0u;
    self->f568 = 0u;
    self->f570 = 0u;
    return 1u;
}

} // namespace gt::game
