// Four functions that do not go on: the original stops or hangs there, on purpose or by a mistake that nobody met.
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

namespace gt::game {

using namespace structured;

namespace {

// `break 0`: the console stops, or its debugger takes over.
[[noreturn]] void stop_here(Game &game, const char *where) {
    game.rt.stop(where);
    throw GuestStopped{};
}

} // namespace

GT_FUNCTION(0x08B35530u, break_to_debugger, Void, (Game &game)) { stop_here(game, "the game stopped itself (break at 08B35530)"); }
GT_FUNCTION(0x08B35EC4u, break_to_debugger_2, Void, (Game &game)) { stop_here(game, "the game stopped itself (break at 08B35EC4)"); }

// A jump to itself. Its callers clear a list that has to be empty by then. The other threads go on, as on the console.
GT_FUNCTION(0x08BB1534u, hang, Void, (Game &game)) {
    for (;;) {
        if (game.rt.stopped()) throw GuestStopped{};
        after_direct_call(game);
    }
}

// The default value of a vector with a word behind it: the original copies it from an object at address 0. For the vector that is asked for (0: its default);
// for the word it is a mistake, and reading there ends the game. It is a method in one table (0x08CCE248), and no route calls it.
GT_FUNCTION(0x08BEFE30u, construct_from_no_object, Void, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    copy_vec4_over_default_2(game, self, 0u);
    put(game, self + 0x10u, word(game, 0x10u));
}

} // namespace gt::game
