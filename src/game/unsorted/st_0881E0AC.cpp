// Structured rewrites of functions from 0881E0AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881E0AC {

using namespace gt::game::structured;

// Registers five natives of a script class: 0x08B86FB0(this[0], name, function) for each of the five name/function pairs,
// re-reading this[0] each time and running the null check 0x08A5BB7C on it; the fifth registration is the tail call.
void func_088213BC(Runtime &rt, AllegrexContext &ctx) {
    static constexpr u32 kName[5] = {0x08C995FCu, 0x08C9960Cu, 0x08C99620u, 0x08C99638u, 0x08C99650u};
    static constexpr u32 kFunction[5] = {0x088214CCu, 0x08821514u, 0x088216C0u, 0x08821C4Cu, 0x0882160Cu};
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        for (unsigned i = 0u; i < 5u; ++i) {
            const u32 object = word(rt, self);
            if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C995F4u});
            if (i == 4u) break;
            call(rt, ctx, 0x08B86FB0u, {object, kName[i], kFunction[i]});
        }
    }
    tail_call(ctx, 0x08B86FB0u, {word(rt, self), kName[4], kFunction[4]});
}

} // namespace st_0881E0AC
} // namespace gt::game

GT_DECOMP(0x088213BCu, gt::game::st_0881E0AC::func_088213BC, gt::ReturnKind::Word);
