// Structured rewrites of functions from 08B86674 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B86674 {

using namespace gt::game::structured;

// basic_string::resize(self, size, fill): appends size - length copies of fill, or cuts the tail down to size;
// a size above 0x3FFFFFFC is the length error (0x08B5ADDC does not return).
void func_08B86674(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 size = argument(ctx, 1);
    const u32 fill = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    u32 length;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{31u, 0x0u}});
        length = word(rt, word(rt, self) - 0xCu);
        if (size > 0x3FFFFFFCu) {
            give(ctx, 1u);
            const GuestResult result = call_full(rt, ctx, 0x08B5ADDCu,
                                                 {0x08C97C18u, size, length, argument(ctx, 3), fill});
            size = result.a1;  // should the error return, the original goes on with a1 as the callee left it
        }
    }
    if (length < size) {
        give(ctx, 1u);
        tail_call(ctx, 0x08B86598u, {self, size - length, fill});
        return;
    }
    give(ctx, 0u);
    if (size < length) tail_call(ctx, 0x08B8634Cu, {self, size, length - size, 0u});
}

} // namespace st_08B86674
} // namespace gt::game

GT_DECOMP(0x08B86674u, gt::game::st_08B86674::func_08B86674, gt::ReturnKind::Word);
