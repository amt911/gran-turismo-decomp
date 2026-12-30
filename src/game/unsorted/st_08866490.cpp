// Structured rewrites of functions from 08866490 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/types/0887.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// When index (a1) is non-negative and below 64, stores -1 at self + index * 4 + 4; v0 = index * 4.
GT_FUNCTION(0x08866490u, clear_slot, Void, (Game &game, u32 self, u32 index)) {
    if (signed_of(index) < 0) return;
    const u32 offset = index * 4u;
    if (index >= 0x40u) {
        return;
    }
    put(game, self + offset + 4u, 0xFFFFFFFFu);
}

// Initialises the object at a0: sets its vtable to 0x08CBFE58, clears +0x14 and fills the four floats at +4 with 1.0; v0 = a0 + 0x10.
GT_FUNCTION(0x0887BE64u, Class_08CBFE58_construct, Void, (Game &game, Ptr<Object_0887BE64> self)) {
    self->method_table = methods_08CBFE58;
    self->f14 = 0u;
    u32 cursor = self;
    for (u32 i = 0u; i != 4u; ++i) {
        put_float(game, cursor + 4u, 1.0f);
        cursor += 4u;
    }
}

} // namespace gt::game
