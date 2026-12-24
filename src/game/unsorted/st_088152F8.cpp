// Structured rewrites of functions from 088152F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088152F8 {

using namespace gt::game::structured;

// Builds a holder on the stack from argument 1 (0x0880F0C0), hands arguments 2 and 3 to the object's member at +0xE8
// (0x08813284), then destroys the holder. A null object only runs the class-name check. Argument 0 is unused.
void func_088152F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {31u, 0x1Cu}});
    call(rt, ctx, 0x0880F0C0u, {frame.at(0u), source});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C986F4u});
    call(rt, ctx, 0x08813284u, {word(rt, object + 0xE8u), first, second});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_088152F8
} // namespace gt::game

GT_DECOMP(0x088152F8u, gt::game::st_088152F8::func_088152F8, gt::ReturnKind::Word);
