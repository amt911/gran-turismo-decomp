// Structured rewrites of functions from 0893C2C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0893C2C0 {

using namespace gt::game::structured;

// (self): calls 0x08BF0630; if the object's field at +0x14 is zero, tail calls 0x0896BA38(self), otherwise returns the object.
void func_0898AA8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08BF0630u);
        const u32 object = given(ctx);
        const u32 field = word(rt, object + 0x14u);
        if (field != 0u) {
            give(ctx, object);
            return;
        }
    }
    tail_call(ctx, 0x0896BA38u, {self});
}

} // namespace st_0893C2C0
} // namespace gt::game

GT_DECOMP(0x0898AA8Cu, gt::game::st_0893C2C0::func_0898AA8C, gt::ReturnKind::Word);
