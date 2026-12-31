// Functions that share the helpers of this file.
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 start_service(Game &game) {
    if (init_network_once(game) == 0u) return 0u;
    step_module_load(game, &g_network_module_entry_102);
    if (platform::net_inet_init(game) < 0) return 0u;
    if (platform::net_apctl_init(game, 0x8000, 0x11) < 0) return 0u;
    const s32 id = platform::net_apctl_add_handler(game, 0x08B322C4u, 0u);
    if (id < 0) return 0u;
    g_08CE0C88 = id;
    return 1u;
}

} // namespace

GT_FUNCTION(0x08B322CCu, start_service_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 started = start_service(game);
    return started;
}

} // namespace gt::game
