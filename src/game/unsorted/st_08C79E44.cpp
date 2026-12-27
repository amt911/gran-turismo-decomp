// Structured rewrites of functions from 08C79E44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08C5.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets an object's two table pointers in turn from the pairs at `source` (+0, +0xC, then +4, +8), constructing the member at
// object+4 in between. a0 = object, a1 = the source words.
GT_FUNCTION(0x08C79E44u, func_08C79E44, Word, (Game &game, Ptr<Object_08C79E44> object, Ptr<Object_08C79E44_1> source)) {
    Frame frame(game, 0x10u);

    const u32 first_table = source->f0;
    const u32 first_base = source->fC;
    const u32 first_offset = word(game, first_table - 0xCu);
    object->f0 = first_table;
    put(game, object + first_offset, first_base);
    func_08C786B4(game, address_of(object->f4));

    const u32 table = source->f4;
    const u32 base = source->f8;
    const u32 offset = word(game, table - 0xCu);
    object->f0 = table;
    put(game, object + offset, base);
    return table;
}

// Sets the tables of the object at a0 around the construction of the member at +4, then hands the part at +0xA8 to 0x08B6543C.
GT_FUNCTION(0x08C79ED8u, func_08C79ED8, Void, (Game &game, Ptr<Object_08C79A90> object)) {
    {
        Frame frame(game, 0x10u);
        object->f0 = 0x08CDC374u;
        object->fA8.f0 = 0x08CDC388u;
        func_08C786B4(game, address_of(object->f4));

        const u32 table = word(game, 0x08CDC35Cu);
        const u32 base = word(game, 0x08CDC360u);
        const u32 offset = word(game, table - 0xCu);
        object->f0 = table;
        put(game, object + offset, base);
        object->fA8.f0 = 0x08CDB088u;
    }
    func_08B6543C(game, address_of(object->fA8));
}

// Fills the object at a0 from the source at a1: its table and the words at source+0x20 / +0x24, the member at +0xC, and then
// 0x08C553B0 with the words from source+4.
GT_FUNCTION(0x08C7A688u, func_08C7A688, Word, (Game &game, Ptr<Object_08C553B0> object, Ptr<Object_08C7A688_1> source)) {
    Frame frame(game, 0x10u);

    const u32 table = source->f0;
    const u32 field_24 = source->f24;
    const u32 base = source->f20;
    const u32 offset = word(game, table - 0xCu);
    object->f0 = table;
    put(game, object + offset, base);
    object->f8 = field_24;
    func_08C786B4(game, address_of(object->fC));
    return func_08C553B0(game, object, address_of(source->f4));
}

// Sets the three tables of the object at a0, constructs the member at +0xC, runs 0x08C553B0 with the words at 0x08CDC424 and
// hands the part at +0xB0 to 0x08B6543C.
GT_FUNCTION(0x08C7A730u, func_08C7A730, Void, (Game &game, Ptr<Object_08C553B0> object)) {
    {
        Frame frame(game, 0x10u);
        object->f0 = 0x08CDC454u;
        object->fB0.f0 = 0x08CDC47Cu;
        object->f8 = 0x08CDC468u;
        func_08C786B4(game, address_of(object->fC));
        func_08C553B0(game, object, 0x08CDC424u);
        object->fB0.f0 = 0x08CDB088u;
    }
    func_08B6543C(game, object + 0xB0u);
}

} // namespace gt::game
