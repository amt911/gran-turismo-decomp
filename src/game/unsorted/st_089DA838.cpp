// Structured rewrites of functions from 089DA838 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089DA838 {

using namespace gt::game::structured;

// Sum of the three floats at +0xC of the item self->vtable[0x1D0](self, index); with the byte at self+0x8C set the index
// counts from the end (count is vtable[0x1C8](self)).
void func_089DA838(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = word(rt, self);
    const u32 reversed = u8_at(rt, self + 0x8Cu);
    const u32 item_at = word(rt, table + 0x1D0u);
    if (reversed != 0u) {
        const u32 count = call(rt, ctx, word(rt, table + 0x1C8u), {self});
        index = count - index - 1u;
    }
    const u32 item = call(rt, ctx, item_at, {self, index});
    const float x = float_at(rt, item + 0xCu);
    const float y = float_at(rt, item + 0x10u);
    const float z = float_at(rt, item + 0x14u);
    give_float(ctx, (x + y) + z);
}

// (size): resizes the vector of 12-byte elements of 0x089F9BFC to `size`, destroys the temporary the resize filled and
// empties the registry's tree. Returns the tree's header node.
void func_089FB3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 container = call(rt, ctx, 0x089F9BFCu);
    const u32 filler = frame.at(4u);
    put(rt, filler + 4u, 0u);
    put(rt, filler + 8u, 0u);
    put(rt, filler, 0u);
    const u32 end = word(rt, container + 4u), begin = word(rt, container);
    const u32 current = static_cast<u32>(signed_of(end - begin) / 12);
    if (size < current) {
        call(rt, ctx, 0x08C0EBC0u, {container, begin + size * 12u, end, filler});
    } else {
        call(rt, ctx, 0x08C0E874u, {container, end, size - current, filler});
    }
    call(rt, ctx, 0x08BE5888u, {word(rt, filler), word(rt, filler + 4u), frame.at(0u)});
    const u32 block = word(rt, filler);
    if (block != 0u) call(rt, ctx, guest::free, {block});
    const u32 tree = call(rt, ctx, 0x089F9E54u);
    call(rt, ctx, 0x08C0DD50u, {tree, word(rt, tree + 8u)});
    put(rt, tree + 0x10u, tree + 4u);
    put(rt, tree + 0x14u, 0u);
    put(rt, tree + 0xCu, tree + 4u);
    put(rt, tree + 8u, 0u);
    give(ctx, tree + 4u);
}

} // namespace st_089DA838
} // namespace gt::game

GT_DECOMP(0x089DA838u, gt::game::st_089DA838::func_089DA838, gt::ReturnKind::Float);
GT_DECOMP(0x089FB3A4u, gt::game::st_089DA838::func_089FB3A4, gt::ReturnKind::Word);
