// Structured rewrites of functions from 08A71844 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, arg): when the object at self + 8 exists, tail-calls its virtual +0x108(owner, arg, strlen(arg)).
// Without one it returns with the registers unchanged.
GT_FUNCTION(0x08A7677Cu, func_08A7677C, Void, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, self + 8u);
    if (owner == 0u) return;
    const u32 table = word(game, owner);
    const u32 length = gt_libc_strlen(game, arg);
    const u32 target = word(game, table + 0x108u);
    frame.close();
    call_address(game, target, {owner, arg, length});
}

// Sets the vtable at self+0 to 0x08CBEA58, calls virtual slot +4 of the object at self+0x14 when it is set, then tail-calls
// 0x08A780B0(self) after closing its frame.
GT_FUNCTION(0x08A85278u, func_08A85278, Word, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x14u);
    put(game, self, 0x08CBEA58u);
    {
        Frame frame(game, 0x10u);
        if (object != 0u) call_virtual(game, object, 4u, {object});
    }
    return func_08A780B0(game, self);
}

} // namespace gt::game
