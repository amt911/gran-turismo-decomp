// Structured rewrites of functions from 0880410C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0880410C {

using namespace gt::game::structured;

// Creates and starts a thread: sizes the module's memory, builds the thread (entry 0x08804220, name 0x08C87C78,
// stack size/priority/attributes from 0x08CDC59C/0x08CDC598/0x08CDC594) and starts it with the two arguments a0, a1.
void func_0880410C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08C7A940u, {0x05050010u});
    call(rt, ctx, 0x08C7A958u, {0x00030306u});
    const u32 stack_size = word(rt, 0x08CDC59Cu);
    const u32 priority = word(rt, 0x08CDC598u) << 10;
    const u32 attributes = word(rt, 0x08CDC594u) | 0x80000000u;
    const u32 thread = call(rt, ctx, 0x08C7AA18u, {0x08C87C78u, 0x08804220u, stack_size, priority, attributes, 0u});
    call(rt, ctx, 0x08C7A9D0u, {thread, first, second});
    give(ctx, 0u);
}

} // namespace st_0880410C
} // namespace gt::game

GT_DECOMP(0x0880410Cu, gt::game::st_0880410C::func_0880410C, gt::ReturnKind::Word);
