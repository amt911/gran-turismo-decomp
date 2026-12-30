// MSystemBGM: the scripts' interface to the background music system.
#include "gt/functions/08A2.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/natives.hpp"


namespace gt::game {

using namespace structured;

// MSystemBGM.getContextSize() -> integer. `out` is the holder that receives the result.
GT_FUNCTION(0x08A20514u, MSystemBGM_getContextSize, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 size = func_08AC329C(game);
    gt::game::natives::return_integer(game, out, frame.at(0u), size);
}

// MSystemBGM.stop(...): the play/stop body (result, argc, argv, play) with play = 0; it does not read argc and argv.
GT_FUNCTION(0x08A20414u, MSystemBGM_stop, Void, (Game &game, u32 out)) {
    get_flag_as_bool_object(game, out, 0u, 0u, 0u);
}

} // namespace gt::game
