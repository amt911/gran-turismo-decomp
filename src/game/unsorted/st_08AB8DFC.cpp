// Structured rewrites of functions from 08AB8DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB8DFC {

using namespace gt::game::structured;

// Calls 0x08ABA314, then walks the list at 0x08CFFA18 and calls virtual slot +0x14 of each node's object.
void func_08AB9588(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08ABA314u, {});
    give(ctx, 0x08D00000u);
    for (u32 node = word(rt, 0x08CFFA18u); node != 0u; node = word(rt, node + 4u)) {
        const u32 object = word(rt, node);
        call_virtual(rt, ctx, object, 0x14u, {object});
    }
}

} // namespace st_08AB8DFC
} // namespace gt::game

GT_DECOMP(0x08AB9588u, gt::game::st_08AB8DFC::func_08AB9588, gt::ReturnKind::Word);
