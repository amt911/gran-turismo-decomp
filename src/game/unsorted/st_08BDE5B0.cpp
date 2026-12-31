// Structured rewrites of functions from 08BDE5B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCF.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies `count` (a1) records of 0x40 bytes from the source (a2) to the destination (a0), one per step: the words at +4 and +8,
// five floats at +0xC..+0x1C and the vtable 0x08CCFC90 at +0, then 0x089FA280 on the halves at +0x20 and +0x30. A null destination
// skips its copy and still advances by 0x40. Returns the v0 of the last call (0x08CD0000 when no copy was made).
GT_FUNCTION(0x08BE84CCu, fill_construct_records_3, Void, (Game &game, u32 dest, u32 count, Ptr<Object_08BE84CC_2> source)) {
    const u32 vtable = methods_08CCFC90;
    GT_FRAME(0x20u);
    if (count == 0u) return;
    u32 index = 0u;
    do {
        ++index;
        if (dest != 0u) {
            const u32 field_04 = source->f4;
            const u32 field_08 = source->f8;
            const float field_0c = source->fC;
            const float field_10 = source->f10;
            const float field_14 = source->f14;
            const float field_18 = source->f18;
            const float field_1c = source->f1C;
            put(game, dest + 4u, field_04);
            put(game, dest + 8u, field_08);
            put_float(game, dest + 0xCu, field_0c);
            put_float(game, dest + 0x10u, field_10);
            put_float(game, dest + 0x14u, field_14);
            put_float(game, dest + 0x18u, field_18);
            put_float(game, dest + 0x1Cu, field_1c);
            put(game, dest, vtable);
            copy_color_array_storage(game, dest + 0x20u, address_of(source->color_array));
            copy_color_array_storage(game, dest + 0x30u, source + 0x30u);
        }
        dest += 0x40u;
    } while (count != index);
}

} // namespace gt::game
