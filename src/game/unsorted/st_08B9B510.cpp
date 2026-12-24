// Structured rewrites of functions from 08B9B510 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B9B510 {

using namespace gt::game::structured;

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
void func_08B9B510(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, count);
    give(ctx, count);
    if (count == 0xFFFFFFFFu) tail_call(ctx, 0x08B64654u, {object});
}

// Decrements the count at object+0xC (object is a1) and releases the object via 0x08B64654 when it hits -1.
void func_08B9B56C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 0xCu) - 1u;
    put(rt, object + 0xCu, count);
    give(ctx, count);
    if (count == 0xFFFFFFFFu) tail_call(ctx, 0x08B64654u, {object});
}

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
void func_08B9B624(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, count);
    give(ctx, count);
    if (count == 0xFFFFFFFFu) tail_call(ctx, 0x08B64654u, {object});
}

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
void func_08B9B668(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, count);
    give(ctx, count);
    if (count == 0xFFFFFFFFu) tail_call(ctx, 0x08B64654u, {object});
}

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
void func_08B9B6AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    const u32 count = word(rt, object + 4u) - 1u;
    put(rt, object + 4u, count);
    give(ctx, count);
    if (count == 0xFFFFFFFFu) tail_call(ctx, 0x08B64654u, {object});
}

// Clears the 9-byte slot at self, then calls 0x08B9D7E0(self, base + object[0xC] + index * 0x74, 0); returns self.
void func_08B9D834(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    const u32 index = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 element = base + word(rt, object + 0xCu) + index * 0x74u;
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put8(rt, self + 8u, 0u);
    call(rt, ctx, 0x08B9D7E0u, {self, element, 0u});
    give(ctx, self);
}

// Allocates 0x400 bytes via 0x08B62344, stores vtable 0x08CBFF58, copies 0x3F4 bytes from source+4; returns the object.
void func_08B9EAA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x400u});
    put(rt, object, 0x08CBFF58u);
    u32 from = source + 4u;
    u32 to = object + 4u;
    const u32 end = source + 0x3F4u;
    do {
        const u32 word0 = word(rt, from);
        const u32 word1 = word(rt, from + 4u);
        const u32 word2 = word(rt, from + 8u);
        const u32 word3 = word(rt, from + 0xCu);
        put(rt, to, word0);
        put(rt, to + 4u, word1);
        put(rt, to + 8u, word2);
        put(rt, to + 0xCu, word3);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 tail2 = word(rt, from + 8u);
    const u32 tail0 = word(rt, from);
    const u32 tail1 = word(rt, from + 4u);
    put(rt, to + 8u, tail2);
    put(rt, to, tail0);
    put(rt, to + 4u, tail1);
    give(ctx, object);
}

// Allocates 0x3F0 bytes via 0x08B62344, stores vtable 0x08CC0200, copies 0x3E0 bytes from source+4; returns the object.
void func_08B9EB88(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x3F0u});
    put(rt, object, 0x08CC0200u);
    u32 from = source + 4u;
    u32 to = object + 4u;
    const u32 end = source + 0x3E4u;
    do {
        const u32 word0 = word(rt, from);
        const u32 word1 = word(rt, from + 4u);
        const u32 word2 = word(rt, from + 8u);
        const u32 word3 = word(rt, from + 0xCu);
        put(rt, to, word0);
        put(rt, to + 4u, word1);
        put(rt, to + 8u, word2);
        put(rt, to + 0xCu, word3);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 tail2 = word(rt, from + 8u);
    const u32 tail0 = word(rt, from);
    const u32 tail1 = word(rt, from + 4u);
    put(rt, to + 8u, tail2);
    put(rt, to, tail0);
    put(rt, to + 4u, tail1);
    give(ctx, object);
}

// Allocates 0x78 bytes via 0x08B62344, stores vtable 0x08CC07F8, copies 0x70 bytes from source+4 plus the next word; returns the block.
void func_08B9ECB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x78u});
    put(rt, block, 0x08CC07F8u);
    u32 from = source + 4u;
    u32 to = block + 4u;
    const u32 end = source + 0x74u;
    do {
        const u32 word0 = word(rt, from);
        const u32 word1 = word(rt, from + 4u);
        const u32 word2 = word(rt, from + 8u);
        const u32 word3 = word(rt, from + 0xCu);
        put(rt, to, word0);
        put(rt, to + 4u, word1);
        put(rt, to + 8u, word2);
        put(rt, to + 0xCu, word3);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    put(rt, to, word(rt, from));
    give(ctx, block);
}

// Destroys the object in a1 if non-null: calls 0x08880980(object), then frees it via 0x08B64654.
void func_08BA458C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08880980u, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// Finds node in self's tree: if node == wanted returns vtable[3](self, node, wanted, extra) + extra; else recurses into the children at node+4.
void func_08BA4830(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 node = argument(ctx, 1);
    const u32 wanted = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
    if (node == wanted) {
        const u32 result = call_virtual(rt, ctx, self, 0xCu, {self, node, wanted, extra});
        give(ctx, result + extra);
        return;
    }
    u32 children = word(rt, node + 4u);
    if (children == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 extras = word(rt, node + 8u);
    u32 child = word(rt, children);
    if (child == 0u) {
        give(ctx, 0u);
        return;
    }
    for (;;) {
        const u32 result = call(rt, ctx, 0x08BA4830u, {self, child, wanted, word(rt, extras) + extra});
        if (result != 0u) {
            give(ctx, result);
            return;
        }
        children += 4u;
        extras += 4u;
        child = word(rt, children);
        if (child == 0u) {
            give(ctx, 0u);
            return;
        }
    }
}

// Destroys the object in a1 if non-null: calls 0x08880BAC(object), then frees it via 0x08B64654.
void func_08BA50F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    if (object == 0u) return;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08880BACu, {object});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

} // namespace st_08B9B510
} // namespace gt::game

GT_DECOMP(0x08B9B510u, gt::game::st_08B9B510::func_08B9B510, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B56Cu, gt::game::st_08B9B510::func_08B9B56C, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B624u, gt::game::st_08B9B510::func_08B9B624, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B668u, gt::game::st_08B9B510::func_08B9B668, gt::ReturnKind::Word);
GT_DECOMP(0x08B9B6ACu, gt::game::st_08B9B510::func_08B9B6AC, gt::ReturnKind::Word);
GT_DECOMP(0x08B9D834u, gt::game::st_08B9B510::func_08B9D834, gt::ReturnKind::Word);
GT_DECOMP(0x08B9EAA8u, gt::game::st_08B9B510::func_08B9EAA8, gt::ReturnKind::Word);
GT_DECOMP(0x08B9EB88u, gt::game::st_08B9B510::func_08B9EB88, gt::ReturnKind::Word);
GT_DECOMP(0x08B9ECB4u, gt::game::st_08B9B510::func_08B9ECB4, gt::ReturnKind::Word);
GT_DECOMP(0x08BA458Cu, gt::game::st_08B9B510::func_08BA458C, gt::ReturnKind::Word);
GT_DECOMP(0x08BA4830u, gt::game::st_08B9B510::func_08BA4830, gt::ReturnKind::Word);
GT_DECOMP(0x08BA50F0u, gt::game::st_08B9B510::func_08BA50F0, gt::ReturnKind::Word);
