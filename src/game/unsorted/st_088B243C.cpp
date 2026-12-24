// Structured rewrites of functions from 088B243C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088B243C {

using namespace gt::game::structured;

// Marks the object word(a0) when it is not yet marked (byte +0x52D): locks its mutex +0xEC, asks its vtable slot 0x50
// for (object, -1), stores the answer's byte +6 and the object's +0x52D when non-zero; always unlocks the mutex.
void func_088E6B0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, self);
    const s32 marked = s8_at(rt, object + 0x52Du);
    if (marked != 0) {
        give(ctx, static_cast<u32>(marked));
        return;
    }
    call(rt, ctx, 0x08B344E0u, {object + 0xECu});
    const u32 owner = word(rt, self);
    const u32 answer = call_virtual(rt, ctx, owner, 0x50u, {owner, 0xFFFFFFFFu});
    if (answer != 0u) {
        put8(rt, answer + 6u, 1u);
        put8(rt, word(rt, self) + 0x52Du, 1u);
        give(ctx, 1u);
    }
    tail_call(ctx, 0x08B3457Cu, {word(rt, self) + 0xECu});
}

} // namespace st_088B243C
} // namespace gt::game

GT_DECOMP(0x088E6B0Cu, gt::game::st_088B243C::func_088E6B0C, gt::ReturnKind::Word);
