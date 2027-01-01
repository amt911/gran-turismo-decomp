// Structured rewrites of functions from 08B5C7D0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/functions/08B5.hpp"
#include "game_exception.hpp"
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Clears *result and compares `name` with the string at 0x08CB5B14; a difference raises the message at 0x08CB5B1C
// (0x08B5AFDC). That path has no epilogue: it runs on into 0x08B61BC8 with the frame still live.
GT_FUNCTION(0x08B61B90u, func_08B61B90, Word, (Game &game, u32 result, u32 name)) {
    u32 returned = 0u;
    Frame frame(game, 0x10u);
    Saved saved(game, frame, {{31u, 0x0u}});
    put(game, result, 0u);
    if ((returned = gt_libc_strcmp(game, name, table_c_locale_name)) == 0u) return returned;
    leave_through(game, frame, throw_runtime_error_address, 0x08B61BC8u, {text_08CB5B1C});
    return returned;
}

} // namespace gt::game
