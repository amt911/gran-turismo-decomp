// Structured rewrites of functions from 08BA3EEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA3EEC_zr467 {

using namespace gt::game::structured;

// Allocates 0x1C bytes (0x08AF1060); on success fills them with vtable 0x08CC1710, the pointer at *owner (a0) at
// +4/+8/+0xC, its words +0x40/+0x44 at +0x10/+0x14 and the count 1 at +0x18. Returns the block (or 0).
void func_08BA6614(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08AF1060u, {0x1Cu});
    if (block != 0u) {
        const u32 source = word(rt, owner);
        put(rt, block, 0x08CC1710u);
        put(rt, block + 4u, source);
        put(rt, block + 8u, source);
        put(rt, block + 0xCu, source);
        put(rt, block + 0x10u, word(rt, source + 0x40u));
        const u32 field_44 = word(rt, source + 0x44u);
        put(rt, block + 0x18u, 1u);
        put(rt, block + 0x14u, field_44);
    }
}

} // namespace st_08BA3EEC_zr467
} // namespace gt::game

GT_DECOMP(0x08BA6614u, gt::game::st_08BA3EEC_zr467::func_08BA6614, gt::ReturnKind::Word);
