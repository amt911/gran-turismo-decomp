// Structured rewrites of functions from 08BE94E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE94E4 {

using namespace gt::game::structured;

// Fills the word at sp+4 through 0x08B88F44 and 0x08AA2D50, then, unless the object read back is 0x08D74FD0 + 0xC, calls
// 0x08B60804 with (object - 4, -1) and, when its result is <= 0, 0x08B8542C with (object - 0xC, sp). Returns the entry a0.
void func_08BE9EEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 local = frame.at(4u);
    call(rt, ctx, 0x08B88F44u, {local});
    call(rt, ctx, 0x08AA2D50u, {entry, local});
    const u32 object = word(rt, local);
    const u32 node = object - 0xCu;
    if (node != 0x08D74FD0u) {
        const u32 result = call(rt, ctx, 0x08B60804u, {object - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(result) <= 0) call(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
    }
    give(ctx, entry);
}

} // namespace st_08BE94E4
} // namespace gt::game

GT_DECOMP(0x08BE9EECu, gt::game::st_08BE94E4::func_08BE9EEC, gt::ReturnKind::Word);
