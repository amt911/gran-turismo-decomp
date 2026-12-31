// Structured rewrites of functions from 08ABE3A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Relocates the embedded tables of `object` (a0) by delta = object - old word at +4: +0x14 entries (count +0x10,
// 0x30 bytes each) through 0x08AD3CFC, +0x1C pointers (count +0x18) through 0x08AD3CDC. Stores object at +4 first.
GT_FUNCTION(0x08AD3D7Cu, relocate_table_pointers_2, Void, (Game &game, Ptr<Object_08AD3D7C> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08AD3D7C> old = object->old_table;
    const u32 delta = object - old;
    object->old_table = object;
    if (delta == 0u) {
        return;
    }
    const u32 list = object->f14;
    if (list != 0u) object->f14 = list + delta;
    if (object->f10 != 0u) {
        u32 index = 0u;
        do {
            relocate_pointer_fields(game, object->f14 + index * 0x30u, delta);
            ++index;
        } while (index < object->f10);  // the count is read again after each call
    }
    const Ptr<Object_08AD3D7C_relocated> table = object->table;
    if (table != 0u) object->table = table + delta;
    if (object->f18 == 0u) {
        return;
    }
    u32 index = 0u;
    do {
        const Ptr<Object_08AD3D7C_relocated> slot = object->table + index * 4u;
        const Ptr<Object_08AD3CDC> pointer = slot->f0;
        if (pointer != 0u) slot->f0 = pointer + delta;
        const Ptr<Object_08AD3D7C_relocated> relocated = object->table + index * 4u;
        relocate_first_pointer(game, relocated->f0, delta);
        ++index;
    } while (index < object->f18);
}

} // namespace gt::game
