// Structured rewrites of functions from 089C1E34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C1E34 {

using namespace gt::game::structured;

// Destructor: stores the vtable 0x08CCD338, releases the member at this+0x240 through its first virtual unless it is the
// inline object at this+0x4D0, destroys this+0x208, calls 0x08978B04(this), then tail-calls
// 0x08A5BC54(this, 0x4D0, 4).
void func_089C6AB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 inline_member = self + 0x4D0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCD338u);
        const u32 member = self + 0x240u;
        if (member != 0u && member != inline_member) {
            call_virtual(rt, ctx, member, 0u, {member});
        }
        call(rt, ctx, 0x08B22AF0u, {self + 0x208u});
        call(rt, ctx, 0x08978B04u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x4D0u, 4u});
}

} // namespace st_089C1E34
} // namespace gt::game

GT_DECOMP(0x089C6AB4u, gt::game::st_089C1E34::func_089C6AB4, gt::ReturnKind::Word);
