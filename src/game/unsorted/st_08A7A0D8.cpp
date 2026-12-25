// Structured rewrites of functions from 08A7A0D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7A0D8 {

using namespace gt::game::structured;

// When `mode` (a2) is 1, builds the object in a stack slot (filled by 0x08A810F4 with the address in a0) and passes it with
// `second` (a3) to 0x08A81F80, then destroys it. v0 is left as the last call returns it (1 when mode != 1).
void func_08A82014(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 1u);
    if (mode == 1u) {
        call(rt, ctx, 0x08A810F4u, {frame.at(0u)});
        const u32 value = word(rt, frame.at(0u));
        if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CB15FCu});
        call(rt, ctx, 0x08A81F80u, {value, second});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
    }
}

} // namespace st_08A7A0D8
} // namespace gt::game

GT_DECOMP(0x08A82014u, gt::game::st_08A7A0D8::func_08A82014, gt::ReturnKind::Word);
