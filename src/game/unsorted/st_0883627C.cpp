// Structured rewrites of functions from 0883627C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9B.hpp"
#include "gt/globals/08CF1.hpp"
#include "gt/functions/0883.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883627C {

using namespace gt::game::structured;

// Calls virtual +0x54 of the child at `offset` of the array held by `holder`; its float result stays in f0.
static void call_child_float_507(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 offset) {
    const u32 child = word(rt, word(rt, word(rt, holder) + 0x14u) + offset);
    if (child == 0u) call(rt, ctx, guest::null_object_check, {text_08C9B798});
    call_virtual(rt, ctx, child, 0x54u, {child});
}

} // namespace st_0883627C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0883627C;

// Tail call to 0x08836124 with t0 = 0x08CF1B30 (other arguments pass through).
GT_FUNCTION(0x0883627Cu, func_0883627C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_08836124(game, a0, a1, a2, a3, pointer_cast<Object_08836124_4>(&g_08CF1B30));
}

// Tail call to 0x08836124 with t0 = 0x08CF1B4C.
GT_FUNCTION(0x08836288u, func_08836288, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_08836124(game, a0, a1, a2, a3, pointer_cast<Object_08836124_4>(&g_08CF1B4C));
}

// Tail call to 0x08836124 with t0 = 0x08CF1B68.
GT_FUNCTION(0x08836294u, func_08836294, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_08836124(game, a0, a1, a2, a3, pointer_cast<Object_08836124_4>(&g_08CF1B68));
}

// Tail call to 0x08836124 with t0 = 0x08CF1B84.
GT_FUNCTION(0x088362A0u, func_088362A0, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_08836124(game, a0, a1, a2, a3, pointer_cast<Object_08836124_4>(&g_08CF1B84));
}

// Tail call to 0x088362AC with t0 = 0x08CF1B30.
GT_FUNCTION(0x08836514u, func_08836514, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_088362AC(game, a0, a1, a2, a3, &g_08CF1B30);
}

// Tail call to 0x088362AC with t0 = 0x08CF1B4C.
GT_FUNCTION(0x08836520u, func_08836520, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_088362AC(game, a0, a1, a2, a3, &g_08CF1B4C);
}

// Tail call to 0x088362AC with t0 = 0x08CF1B68.
GT_FUNCTION(0x0883652Cu, func_0883652C, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_088362AC(game, a0, a1, a2, a3, &g_08CF1B68);
}

// Tail call to 0x088362AC with t0 = 0x08CF1B84.
GT_FUNCTION(0x08836538u, func_08836538, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    return func_088362AC(game, a0, a1, a2, a3, &g_08CF1B84);
}

// Tail call to 0x08836FD4 with t0 = 0x08CF1B30.
GT_FUNCTION(0x08837114u, func_08837114, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08836FD4(game, a0, a1, a2, a3, pointer_cast<Object_08836FD4_4>(&g_08CF1B30));
}

// Tail call to 0x08836FD4 with t0 = 0x08CF1B68.
GT_FUNCTION(0x08837120u, func_08837120, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08836FD4(game, a0, a1, a2, a3, pointer_cast<Object_08836FD4_4>(&g_08CF1B68));
}

} // namespace gt::game
