// Structured rewrites of functions from 0885C164 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0885.hpp"
#include "gt/types/0889.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0889.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885C164 {

using namespace gt::game::structured;

} // namespace st_0885C164
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0885C164;

// Tail call to 0x0885D52C with record `index` (a1, 0x188 bytes each) of the array at **a0; also passes index * 8 and *a0.
GT_FUNCTION(0x0885C164u, restore_car_parameter, Void, (Game &game, Ptr<Object_0885C164> object, u32 index)) {
    const Ptr<Object_0885C164_owner> owner = object->owner;
    const Ptr<Object_0885D52C> record = owner->records + index * 0x188u;
    copy_parameter_if_present(game, record);
}

// Tail call to 0x0885D9E4 with record `index` (a1, 0x188 bytes each) of the array at **a0; also passes index * 8 and *a0.
GT_FUNCTION(0x0885C290u, count_slot_used_spare_entries, Word, (Game &game, Ptr<Object_0885C290> object, u32 index)) {
    const Ptr<Object_0885C290_owner> owner = object->owner;
    const Ptr<Object_0885D9E4> record = owner->records + index * 0x188u;
    return count_used_spare_entries(game, record);
}

// When the virtual 0x20 of self (a0) returns nonzero, ends in 0x0889AB24(self + 0x28, a2, byte a1[0x25]) with f12 = float a1[0x1C].
GT_FUNCTION(0x0889DB3Cu, Class_08CC2420_advance_clock_if_ready, Void, (Game &game, Ptr<Object_0889DB2C> self, Ptr<Object_0889DB3C_1> source, Ptr<Object_08899D84> value)) {
    u32 answer = 0u;
    {
        GT_FRAME(0x10u);
        answer = call_virtual(game, self, 0x20u, {self}).v0;
    }
    if (answer == 0u) return;
    // A call, not tail_call: the float argument has to be set too.
    advance_clock_if_allowed(game, address_of(self->f28), value, source->f1C);
}

} // namespace gt::game

