// Structured rewrites of functions from 08C333A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Inserts the text holder a3 into the list of the owner a0 as a new 0x18-byte node (sorted by 0x08B36170 when the flag a1 is clear and
// the node a2 is not the list head); returns the new node.
GT_FUNCTION(0x08C333A0u, func_08C333A0, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 owner = a0, flag = a1, node = a2, holder = a3;
    Frame frame(game, 0x30u);
    const u32 link = owner + 4u;
    bool mark = true;
    if (flag == 0u && node != link) {
        const u32 holder_head = word(game, holder);
        const u32 node_head = word(game, node + 0x10u);
        const u32 holder_length = word(game, holder_head - 0xCu);
        const u32 node_length = word(game, node_head - 0xCu);
        const u32 shorter = node_length < holder_length ? node_length : holder_length;
        const u32 compared = gt_libc_memcmp(game, holder_head, node_head, shorter);
        const s32 verdict = signed_of(compared != 0u ? compared : holder_length - node_length);
        if (verdict >= 0) mark = false;
    }
    const u32 made = func_08A5BC20(game, 0x18u, 4u);
    const u32 part = made + 0x10u;
    if (part != 0u) {
        func_08B88F44(game, part, holder);
        put(game, part + 4u, word(game, holder + 4u));
    }
    func_08B5F2B8(game, mark ? 1u : 0u, made, node, link);
    put(game, owner + 0x14u, word(game, owner + 0x14u) + 1u);
    return made;
}

// Destroys each 4-byte holder element in [first, last).
GT_FUNCTION(0x08C351DCu, func_08C351DC, Void, (Game &game, u32 a0, u32 a1, u32)) {
    const u32 first = a0, last = a1;
    Frame frame(game, 0x10u);
    for (u32 element = first; element != last; element += 4u) {
        gt_core_holder_destroy(game, element);
    }
}

// Copies the 0xC-byte records in [source, end) to destination (the word at +0, the string through 0x08AAE214 at +4 and the
// byte at +8); returns the destination after the last record.
GT_FUNCTION(0x08C3564Cu, func_08C3564C, Word, (Game &game, u32 a0, u32 a1, u32 destination)) {
    const u32 source = a0, end = a1;
    Frame frame(game, 0x20u);
    for (u32 from = source; from != end; from += 0xCu, destination += 0xCu) {
        if (destination != 0u) {
            put(game, destination, word(game, from));
            func_08AAE214(game, destination + 4u, from + 4u);
            put8(game, destination + 8u, u8_at(game, from + 8u));
        }
    }
    return destination;
}

} // namespace gt::game
