// Functions that share the helpers of this file.
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// True when the guard byte is still clear and the guard call lets this caller construct the static.
static bool needs_construction(Game &game, u32 guard) {
    return u8_at(game, guard) == 0u && static_cast<u32>(func_08B6441C(game, guard)) != 0u;
}
// Fills a static node (link and table at +4 and +8, zero at +0) and releases its guard.
static void build_static(Game &game, u32 object, u32 vtable, u32 link, u32 guard) {
    put(game, object + 8u, vtable);
    put(game, object + 4u, link);
    put(game, object, 0u);
    func_08B64494(game, guard);
}
// Builds on first use the function-local statics that end at 0x08D772D8 and returns that address.
static u32 init_statics(Game &game) {
    Frame frame(game, 0x20u);
    if (needs_construction(game, 0x08D74F98u)) {
        if (needs_construction(game, 0x08D74FA8u)) {
            if (needs_construction(game, 0x08D74FC8u)) {
                build_static(game, 0x08D7729Cu, 0x08CD7988u, 0x08D772A8u, 0x08D74FC8u);
            }
            put(game, 0x08D772B8u, 0x08D7729Cu);
            func_08B64494(game, 0x08D74FA8u);
        }
        if (needs_construction(game, 0x08D74FA0u)) {
            build_static(game, 0x08D772ACu, 0x08CD7988u, 0x08D772B8u, 0x08D74FA0u);
        }
        put(game, 0x08D772E4u, 0x08D772ACu);
        func_08B64494(game, 0x08D74F98u);
    }
    if (needs_construction(game, 0x08D74F90u)) {
        build_static(game, 0x08D772D8u, 0x08CD7994u, 0x08D772E4u, 0x08D74F90u);
    }
    return 0x08D772D8u;
}

} // namespace

// Builds on first use the function-local statics that end at 0x08D772D8 and returns that address.
GT_FUNCTION(0x08C44B58u, func_08C44B58, Word, (Game &game)) {
    return init_statics(game);
}

// Builds on first use the function-local statics that end at 0x08D772D8 and returns that address.
GT_FUNCTION(0x08C44CD8u, func_08C44CD8, Word, (Game &game)) {
    return init_statics(game);
}

} // namespace gt::game
