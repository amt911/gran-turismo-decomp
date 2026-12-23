// Structured rewrites of functions from 088E8A44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E8A44 {

using namespace gt::game::structured;

// Copies the 16-byte block src -> dst, fills dst+0x10..+0x18 from pair and dst+0x1C..+0x2C from ext, clears word
// dst+0x30 and bytes dst+0xFC/+0xFD, sets bit 8 / clears bit 9 of word dst+0x100, and returns that word.
void func_088F7364(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    const u32 ext = argument(ctx, 3);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put_float(rt, dst + offset, float_at(rt, src + offset));
    put_float(rt, dst + 0x1Cu, float_at(rt, ext));
    put_float(rt, dst + 0x20u, float_at(rt, ext + 4u));
    put_float(rt, dst + 0x24u, float_at(rt, ext + 8u));
    put_float(rt, dst + 0x28u, float_at(rt, ext + 0xCu));
    put_float(rt, dst + 0x2Cu, float_at(rt, ext + 0x10u));
    put_float(rt, dst + 0x10u, float_at(rt, pair));
    put_float(rt, dst + 0x14u, float_at(rt, pair + 4u));
    put_float(rt, dst + 0x18u, float_at(rt, pair + 8u));
    put(rt, dst + 0x30u, 0u);
    const u32 flags = (word(rt, dst + 0x100u) | 0x100u) & ~(1u << 9);
    put(rt, dst + 0x100u, flags);
    put8(rt, dst + 0xFCu, 0u);
    put8(rt, dst + 0xFDu, 0u);
    give(ctx, flags);
}

// Tail call to 0x089000C4 with self+0xC, the unchanged a1 and a2 = 0.
void func_0890013C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089000C4u, {argument(ctx, 0) + 0xCu, argument(ctx, 1), 0u});
}

} // namespace st_088E8A44
} // namespace gt::game

GT_DECOMP(0x088F7364u, gt::game::st_088E8A44::func_088F7364, gt::ReturnKind::Word);
GT_DECOMP(0x0890013Cu, gt::game::st_088E8A44::func_0890013C, gt::ReturnKind::Word);
