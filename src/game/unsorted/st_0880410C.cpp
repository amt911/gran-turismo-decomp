// Structured rewrites of functions from 0880410C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0880.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Creates and starts a thread: sizes the module's memory, builds the thread (entry 0x08804220, name 0x08C87C78,
// stack size/priority/attributes from 0x08CDC59C/0x08CDC598/0x08CDC594) and starts it with the two arguments a0, a1.
GT_FUNCTION(0x0880410Cu, func_0880410C, Word, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    call_address(game, 0x08C7A940u, {0x05050010u});
    call_address(game, 0x08C7A958u, {0x00030306u});
    const u32 stack_size = word(game, 0x08CDC59Cu);
    const u32 priority = word(game, 0x08CDC598u) << 10;
    const u32 attributes = word(game, 0x08CDC594u) | 0x80000000u;
    const u32 thread = call_address(game, 0x08C7AA18u, {0x08C87C78u, 0x08804220u, stack_size, priority, attributes, 0u}).v0;
    call_address(game, 0x08C7A9D0u, {thread, first, second});
    return 0u;
}

} // namespace gt::game
