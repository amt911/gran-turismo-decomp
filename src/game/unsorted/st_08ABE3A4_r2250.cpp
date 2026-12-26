// Structured rewrites of functions from 08ABE3A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Relocates the embedded tables of `object` (a0) by delta = object - old word at +4: +0x14 entries (count +0x10,
// 0x30 bytes each) through 0x08AD3CFC, +0x1C pointers (count +0x18) through 0x08AD3CDC. Stores object at +4 first.
GT_FUNCTION(0x08AD3D7Cu, func_08AD3D7C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const u32 old = word(game, object + 0x4u);
    const u32 delta = object - old;
    put(game, object + 0x4u, object);
    if (delta == 0u) {
        return;
    }
    const u32 list = word(game, object + 0x14u);
    if (list != 0u) put(game, object + 0x14u, list + delta);
    if (word(game, object + 0x10u) != 0u) {
        u32 index = 0u;
        do {
            func_08AD3CFC(game, word(game, object + 0x14u) + index * 0x30u, delta);
            ++index;
        } while (index < word(game, object + 0x10u));  // the count is read again after each call
    }
    const u32 table = word(game, object + 0x1Cu);
    if (table != 0u) put(game, object + 0x1Cu, table + delta);
    if (word(game, object + 0x18u) == 0u) {
        return;
    }
    u32 index = 0u;
    do {
        const u32 slot = word(game, object + 0x1Cu) + index * 4u;
        const u32 pointer = word(game, slot);
        if (pointer != 0u) put(game, slot, pointer + delta);
        const u32 relocated = word(game, object + 0x1Cu) + index * 4u;
        func_08AD3CDC(game, word(game, relocated), delta);
        ++index;
    } while (index < word(game, object + 0x18u));
}

} // namespace gt::game
