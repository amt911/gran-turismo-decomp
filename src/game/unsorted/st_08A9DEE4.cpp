// Structured rewrites of functions from 08A9DEE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A9DEE4 {

using namespace gt::game::structured;

// Destructor of the object in a0: stores its vtable, releases its members and its two counted strings (+0x48, +0x44),
// then finishes with 0x08A5BB5C, whose result is returned.
void func_08A9DEE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CD48C0u);
    give(ctx, 0x08CD48C0u);
    call(rt, ctx, 0x08A9DCB0u, {1u});
    call(rt, ctx, guest::holder_destroy, {self + 0x78u});
    call(rt, ctx, guest::holder_destroy, {self + 0x74u});
    call(rt, ctx, 0x08B28DC4u, {self + 0x4Cu});
    const u32 empty_header = 0x08D74FD0u;
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 text = word(rt, self + 0x48u - i * 4u);
        const u32 header = text - 0xCu;
        if (header == empty_header) continue;
        const s32 uses = signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu}));
        if (uses <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(1u - i)});
    }
    call(rt, ctx, guest::holder_destroy, {self + 0x40u});
    call(rt, ctx, guest::holder_destroy, {self + 0x3Cu});
    call(rt, ctx, guest::holder_destroy, {self + 0x38u});
    call(rt, ctx, guest::holder_destroy, {self + 0x34u});
    call(rt, ctx, 0x08C2F9F0u, {self + 0x2Cu});
    call(rt, ctx, 0x08C2F9A4u, {self + 0x24u});
    call(rt, ctx, 0x08C301B0u, {self + 0xCu, word(rt, self + 0x14u)});
    call(rt, ctx, 0x08A5BB5Cu, {self});
}

} // namespace st_08A9DEE4
} // namespace gt::game

GT_DECOMP(0x08A9DEE4u, gt::game::st_08A9DEE4::func_08A9DEE4, gt::ReturnKind::Word);
