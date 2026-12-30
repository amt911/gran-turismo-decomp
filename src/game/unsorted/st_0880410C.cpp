// Structured rewrites of functions from 0880410C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C87.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/functions/0880.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/modules.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Creates and starts a thread: sizes the module's memory, builds the thread (entry 0x08804220, name 0x08C87C78,
// stack size/priority/attributes from 0x08CDC59C/0x08CDC598/0x08CDC594) and starts it with the two arguments a0, a1.
GT_FUNCTION(0x0880410Cu, create_and_start_thread, Word, (Game &game, u32 first, u32 second)) {
    GT_FRAME(0x20u);
    platform::set_compiled_sdk_version(game, 0x05050010);
    platform::set_compiler_version(game, 0x00030306);
    const u32 stack_size = g_thread_stack_size;
    const u32 priority = g_thread_priority << 10;
    const u32 attributes = g_thread_attributes | 0x80000000u;
    const u32 thread = platform::create_thread(game, text_08C87C78, 0x08804220u, stack_size, priority, attributes, 0u);
    platform::start_thread(game, thread, first, second);
    return 0u;
}

} // namespace gt::game
