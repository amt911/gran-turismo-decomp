// Functions that share the helpers of this file.
#include "gt/globals/08CE0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Runs end_program_after on the global at 0x08CE0E54; it does not return.
GT_FUNCTION(0x08B6459Cu, func_08B6459C, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    const GuestResult result = call_address(game, 0x08B64564u, {methods_08CE0E54[0u]});
    return pair(result.v0, result.v1);
}

// Calls 0x08B35530, then 0x08B77654(1), which does not return.
GT_FUNCTION(0x08B77B04u, func_08B77B04, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    break_to_debugger(game);
    const GuestResult result = call_address(game, 0x08B77654u, {1u});
    return pair(result.v0, result.v1);
}

} // namespace gt::game
