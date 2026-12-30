// Functions that share the helpers of this file.
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// True when the guard byte is still clear and the guard call lets this caller construct the static.
static bool needs_construction(Game &game, u32 guard) {
    return u8_at(game, guard) == 0u && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u;
}
// Fills a static node (link and table at +4 and +8, zero at +0) and releases its guard.
static void build_static(Game &game, u32 object, u32 vtable, u32 link, u32 guard) {
    put(game, object + 8u, vtable);
    put(game, object + 4u, link);
    put(game, object, 0u);
    cxa_guard_release(game, guard);
}
// Builds on first use the function-local statics that end at 0x08D772D8 and returns that address.
static u32 init_statics(Game &game) {
    GT_FRAME(0x20u);
    if (needs_construction(game, &g_08D74F98)) {
        if (needs_construction(game, &g_08D74FA8)) {
            if (needs_construction(game, &g_08D74FC8)) {
                build_static(game, &g_08D7729C, data_08CD7988, data_08D772A8, &g_08D74FC8);
            }
            g_08D772B8 = &g_08D7729C;
            cxa_guard_release(game, &g_08D74FA8);
        }
        if (needs_construction(game, &g_08D74FA0)) {
            build_static(game, &g_08D772AC, data_08CD7988, &g_08D772B8, &g_08D74FA0);
        }
        g_08D772E4 = &g_08D772AC;
        cxa_guard_release(game, &g_08D74F98);
    }
    if (needs_construction(game, &g_08D74F90)) {
        build_static(game, &g_08D772D8, data_08CD7994, &g_08D772E4, &g_08D74F90);
    }
    return &g_08D772D8;
}

} // namespace

// Builds on first use the function-local statics that end at 0x08D772D8 and returns that address.
GT_FUNCTION(0x08C44B58u, initialize_function_local_statics, Word, (Game &game)) {
    return init_statics(game);
}

// Builds on first use the function-local statics that end at 0x08D772D8 and returns that address.
GT_FUNCTION(0x08C44CD8u, func_08C44CD8, Word, (Game &game)) {
    return init_statics(game);
}

} // namespace gt::game
