// Structured rewrites of functions from 08818F28 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B1.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08818F28_r201 {

using namespace gt::game::structured;

namespace {

// `object->vtable[slot / 4](object, second)` that also gives back $a1 as the method leaves it (v0 the method, v1 the table at the call).
static auto method_call_r201(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, u32 second) {
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    give_pair(ctx, method, table);
    return call_full(rt, ctx, method, {object, second});
}

} // namespace

} // namespace st_08818F28_r201
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08818F28_r201;

// Calls virtual slot 2 (+8) of `self`, then tail-calls virtual slot 5 (+0x14) of the same object; v0 is left as the table.
GT_FUNCTION(0x08B10598u, call_slots_8_and_14, Void, (Game &game, Ptr<Object_08B10598> self)) {
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        call_virtual(game, self, 8u, {self});
        const Ptr<Object_08B10598_table> table = self->f0;
        target = table->target_method;
    }
    call_address(game, target, {self});
}

} // namespace gt::game

