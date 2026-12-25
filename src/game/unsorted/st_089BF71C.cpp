// Structured rewrites of functions from 089BF71C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089BF71C {

using namespace gt::game::structured;

// Under the mutex at self+0x2B0, calls virtual +0x78 of the object at self+0x264 with the second argument, then unlocks.
void func_089BF71C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 mutex = self + 0x2B0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {mutex});
        const u32 member = word(rt, self + 0x264u);
        if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CA5EA4u});
        call_virtual(rt, ctx, member, 0x78u, {member, value});
    }
    tail_call(ctx, guest::heap_unlock, {mutex});
}

} // namespace st_089BF71C
} // namespace gt::game

GT_DECOMP(0x089BF71Cu, gt::game::st_089BF71C::func_089BF71C, gt::ReturnKind::Word);
