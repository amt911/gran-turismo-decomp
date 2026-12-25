// Structured rewrites of functions from 08B8D96C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B8D96C {

using namespace gt::game::structured;

// Stores in *out (argument 0) what 0x08B8D8B4 builds from at most `count` (argument 3) bytes of the string at `string` (argument 1)
// from `position` (argument 2). A position past the end goes to the out-of-range thrower 0x08B5AEDC.
void func_08B8D96C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 string = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    Saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 data = word(rt, string);
    const u32 length = word(rt, data - 0xCu);
    if (length < position) {
        give(ctx, 0x08C9C3CCu);
        call(rt, ctx, 0x08B5AEDCu, {0x08C9C3CCu});
        // It does not return. The original would go on with whatever registers it left, so no argument is passed.
        put(rt, out, call(rt, ctx, 0x08B8D8B4u));
        return;
    }
    const u32 rest = length - position;
    if (!(count < rest)) count = rest;
    const u32 result = call(rt, ctx, 0x08B8D8B4u, {data + position, data + count + position, frame.at(0u), count});
    put(rt, out, result);
}

} // namespace st_08B8D96C
} // namespace gt::game

GT_DECOMP(0x08B8D96Cu, gt::game::st_08B8D96C::func_08B8D96C, gt::ReturnKind::Word);
