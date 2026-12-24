// Structured rewrites of functions from 08A71844 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A71844_r295 {

using namespace gt::game::structured;

// (self, arg): when the object at self + 8 exists, tail-calls its virtual +0x108(owner, arg, strlen(arg)).
// Without one it returns with the registers unchanged.
void func_08A7677C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 owner = word(rt, self + 8u);
    if (owner == 0u) return;
    const u32 table = word(rt, owner);
    const u32 length = call(rt, ctx, guest::strlen, {arg});
    const u32 target = word(rt, table + 0x108u);
    tail_call(ctx, target, {owner, arg, length});
}

// Sets the vtable at self+0 to 0x08CBEA58, calls virtual slot +4 of the object at self+0x14 when it is set, then tail-calls
// 0x08A780B0(self) after closing its frame.
void func_08A85278(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0x14u);
    put(rt, self, 0x08CBEA58u);
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u) call_virtual(rt, ctx, object, 4u, {object});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

} // namespace st_08A71844_r295
} // namespace gt::game

GT_DECOMP(0x08A7677Cu, gt::game::st_08A71844_r295::func_08A7677C, gt::ReturnKind::Word);
GT_DECOMP(0x08A85278u, gt::game::st_08A71844_r295::func_08A85278, gt::ReturnKind::Word);
