// Structured rewrites of functions from 08B9B510 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
GT_FUNCTION(0x08B9B510u, func_08B9B510, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 4u) - 1u;
    put(game, object + 4u, count);
    if (count == 0xFFFFFFFFu) func_08B64654(game, object);
}

// Decrements the count at object+0xC (object is a1) and releases the object via 0x08B64654 when it hits -1.
GT_FUNCTION(0x08B9B56Cu, func_08B9B56C, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0xCu) - 1u;
    put(game, object + 0xCu, count);
    if (count == 0xFFFFFFFFu) func_08B64654(game, object);
}

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
GT_FUNCTION(0x08B9B624u, func_08B9B624, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 4u) - 1u;
    put(game, object + 4u, count);
    if (count == 0xFFFFFFFFu) func_08B64654(game, object);
}

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
GT_FUNCTION(0x08B9B668u, func_08B9B668, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 4u) - 1u;
    put(game, object + 4u, count);
    if (count == 0xFFFFFFFFu) func_08B64654(game, object);
}

// Decrements the count at object+4 (object is a1) and releases the object via 0x08B64654 when it hits -1.
GT_FUNCTION(0x08B9B6ACu, func_08B9B6AC, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 4u) - 1u;
    put(game, object + 4u, count);
    if (count == 0xFFFFFFFFu) func_08B64654(game, object);
}

// Clears the 9-byte slot at self, then calls 0x08B9D7E0(self, base + object[0xC] + index * 0x74, 0); returns self.
GT_FUNCTION(0x08B9D834u, func_08B9D834, Word, (Game &game, u32 self, u32 object, u32 base, u32 index, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const u32 element = base + word(game, object + 0xCu) + index * 0x74u;
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    func_08B9D7E0(game, self, element, 0u);
    return self;
}

// Allocates 0x400 bytes via 0x08B62344, stores vtable 0x08CBFF58, copies 0x3F4 bytes from source+4; returns the object.
GT_FUNCTION(0x08B9EAA8u, func_08B9EAA8, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x400u));
    put(game, object, 0x08CBFF58u);
    u32 from = source + 4u;
    u32 to = object + 4u;
    const u32 end = source + 0x3F4u;
    do {
        const u32 word0 = word(game, from);
        const u32 word1 = word(game, from + 4u);
        const u32 word2 = word(game, from + 8u);
        const u32 word3 = word(game, from + 0xCu);
        put(game, to, word0);
        put(game, to + 4u, word1);
        put(game, to + 8u, word2);
        put(game, to + 0xCu, word3);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 tail2 = word(game, from + 8u);
    const u32 tail0 = word(game, from);
    const u32 tail1 = word(game, from + 4u);
    put(game, to + 8u, tail2);
    put(game, to, tail0);
    put(game, to + 4u, tail1);
    return object;
}

// Allocates 0x3F0 bytes via 0x08B62344, stores vtable 0x08CC0200, copies 0x3E0 bytes from source+4; returns the object.
GT_FUNCTION(0x08B9EB88u, func_08B9EB88, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0x3F0u));
    put(game, object, 0x08CC0200u);
    u32 from = source + 4u;
    u32 to = object + 4u;
    const u32 end = source + 0x3E4u;
    do {
        const u32 word0 = word(game, from);
        const u32 word1 = word(game, from + 4u);
        const u32 word2 = word(game, from + 8u);
        const u32 word3 = word(game, from + 0xCu);
        put(game, to, word0);
        put(game, to + 4u, word1);
        put(game, to + 8u, word2);
        put(game, to + 0xCu, word3);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 tail2 = word(game, from + 8u);
    const u32 tail0 = word(game, from);
    const u32 tail1 = word(game, from + 4u);
    put(game, to + 8u, tail2);
    put(game, to, tail0);
    put(game, to + 4u, tail1);
    return object;
}

// Allocates 0x78 bytes via 0x08B62344, stores vtable 0x08CC07F8, copies 0x70 bytes from source+4 plus the next word; returns the block.
GT_FUNCTION(0x08B9ECB4u, func_08B9ECB4, Word, (Game &game, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x78u));
    put(game, block, 0x08CC07F8u);
    u32 from = source + 4u;
    u32 to = block + 4u;
    const u32 end = source + 0x74u;
    do {
        const u32 word0 = word(game, from);
        const u32 word1 = word(game, from + 4u);
        const u32 word2 = word(game, from + 8u);
        const u32 word3 = word(game, from + 0xCu);
        put(game, to, word0);
        put(game, to + 4u, word1);
        put(game, to + 8u, word2);
        put(game, to + 0xCu, word3);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    put(game, to, word(game, from));
    return block;
}

// Destroys the object in a1 if non-null: calls 0x08880980(object), then frees it via 0x08B64654.
GT_FUNCTION(0x08BA458Cu, func_08BA458C, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08880980(game, object);
    }
    func_08B64654(game, object);
}

// Finds node in self's tree: if node == wanted returns vtable[3](self, node, wanted, extra) + extra; else recurses into the children at node+4.
GT_FUNCTION(0x08BA4830u, func_08BA4830, Word, (Game &game, u32 self, u32 node, u32 wanted, u32 extra)) {
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}});
    if (node == wanted) {
        const u32 result = call_virtual(game, self, 0xCu, {self, node, wanted, extra}).v0;
        return result + extra;
    }
    u32 children = word(game, node + 4u);
    if (children == 0u) {
        return 0u;
    }
    u32 extras = word(game, node + 8u);
    u32 child = word(game, children);
    if (child == 0u) {
        return 0u;
    }
    for (;;) {
        const u32 result = func_08BA4830(game, self, child, wanted, word(game, extras) + extra);
        if (result != 0u) {
            return result;
        }
        children += 4u;
        extras += 4u;
        child = word(game, children);
        if (child == 0u) {
            return 0u;
        }
    }
}

// Destroys the object in a1 if non-null: calls 0x08880BAC(object), then frees it via 0x08B64654.
GT_FUNCTION(0x08BA50F0u, func_08BA50F0, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_08880BAC(game, object);
    }
    func_08B64654(game, object);
}

} // namespace gt::game
