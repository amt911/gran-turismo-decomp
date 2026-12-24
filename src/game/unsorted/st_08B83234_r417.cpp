// Structured rewrites of functions from 08B83234 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B83234_r417 {

using namespace gt::game::structured;

// Releases the object at holder+0x14 (checking it is there with 0x08A5BB7C(0x08C97B80)) by tail-calling its vtable +0x18.
void func_08B853DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0) + 0x14u);
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C97B80u});
        target = word(rt, word(rt, object) + 0x18u);
    }
    give(ctx, target);
    tail_call(ctx, target, {object});
}

} // namespace st_08B83234_r417
} // namespace gt::game

GT_DECOMP(0x08B853DCu, gt::game::st_08B83234_r417::func_08B853DC, gt::ReturnKind::Word);
