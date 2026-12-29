// Functions that share the helpers of this file.
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 start_service(Game &game) {
    if (func_08B321C8(game) == 0u) return 0u;
    func_08B2EEB8(game, &g_08D690FC);
    if (static_cast<s32>(call_address(game, 0x08C7AF50u, {}).v0) < 0) return 0u;
    if (static_cast<s32>(call_address(game, 0x08C7AF48u, {0x8000u, 0x11u}).v0) < 0) return 0u;
    const u32 id = call_address(game, 0x08C7AF38u, {0x08B322C4u, 0u}).v0;
    if (static_cast<s32>(id) < 0) return 0u;
    g_08CE0C88 = id;
    return 1u;
}

} // namespace

GT_FUNCTION(0x08B322CCu, func_08B322CC, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 started = start_service(game);
    return started;
}

} // namespace gt::game
