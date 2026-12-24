// Structured rewrites of functions from 08BDDCC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDDCC8 {

using namespace gt::game::structured;

// Stores vtable 0x08CC68C0 into the object, calls the method at the table entry indexed by flags>>1 (direct at +0xC when
// flags bit 0 is clear, else the entry's pointer offset by +0xC), then stores vtable 0x08CC52E0; leaves 0x08CC52E0 in v0.
void func_08BE06B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 flags = word(rt, self + 0x10u);
    put(rt, self, 0x08CC68C0u);
    const u32 index = static_cast<u32>(signed_of(flags) >> 1);
    const u32 base = word(rt, self + 8u);
    const u32 entry = base + index;
    if ((flags & 1u) == 0u) {
        give_pair(ctx, word(rt, self + 0xCu), 0u);
        call_pointer(rt, ctx, word(rt, self + 0xCu), {entry});
    } else {
        const u32 record = word(rt, entry);
        const u32 offset = word(rt, self + 0xCu);
        const u32 target = word(rt, record + offset);
        give(ctx, target);
        call_pointer(rt, ctx, target, {entry});
    }
    give(ctx, 0x08CC52E0u);
    put(rt, self, 0x08CC52E0u);
}

} // namespace st_08BDDCC8
} // namespace gt::game

GT_DECOMP(0x08BE06B0u, gt::game::st_08BDDCC8::func_08BE06B0, gt::ReturnKind::Word);
