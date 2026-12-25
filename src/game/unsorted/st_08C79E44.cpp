// Structured rewrites of functions from 08C79E44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C79E44 {

using namespace gt::game::structured;

// Sets an object's two table pointers in turn from the pairs at `source` (+0, +0xC, then +4, +8), constructing the member at
// object+4 in between. a0 = object, a1 = the source words.
void func_08C79E44(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);

    const u32 first_table = word(rt, source);
    const u32 first_base = word(rt, source + 0xCu);
    const u32 first_offset = word(rt, first_table - 0xCu);
    put(rt, object, first_table);
    put(rt, object + first_offset, first_base);
    call(rt, ctx, 0x08C786B4u, {object + 4u, first_base});

    const u32 table = word(rt, source + 4u);
    const u32 base = word(rt, source + 8u);
    const u32 offset = word(rt, table - 0xCu);
    put(rt, object, table);
    put(rt, object + offset, base);
    give(ctx, table);
}

// Sets the tables of the object at a0 around the construction of the member at +4, then hands the part at +0xA8 to 0x08B6543C.
void func_08C79ED8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CDC374u);
        put(rt, object + 0xA8u, 0x08CDC388u);
        call(rt, ctx, 0x08C786B4u, {object + 4u});

        const u32 table = word(rt, 0x08CDC35Cu);
        const u32 base = word(rt, 0x08CDC360u);
        const u32 offset = word(rt, table - 0xCu);
        put(rt, object, table);
        put(rt, object + offset, base);
        put(rt, object + 0xA8u, 0x08CDB088u);
        give(ctx, 0x08CDB088u);
    }
    tail_call(ctx, 0x08B6543Cu, {object + 0xA8u});
}

// Fills the object at a0 from the source at a1: its table and the words at source+0x20 / +0x24, the member at +0xC, and then
// 0x08C553B0 with the words from source+4.
void func_08C7A688(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);

    const u32 table = word(rt, source);
    const u32 field_24 = word(rt, source + 0x24u);
    const u32 base = word(rt, source + 0x20u);
    const u32 offset = word(rt, table - 0xCu);
    put(rt, object, table);
    put(rt, object + offset, base);
    put(rt, object + 8u, field_24);
    call(rt, ctx, 0x08C786B4u, {object + 0xCu, base, field_24});
    call(rt, ctx, 0x08C553B0u, {object, source + 4u});
}

// Sets the three tables of the object at a0, constructs the member at +0xC, runs 0x08C553B0 with the words at 0x08CDC424 and
// hands the part at +0xB0 to 0x08B6543C.
void func_08C7A730(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CDC454u);
        put(rt, object + 0xB0u, 0x08CDC47Cu);
        put(rt, object + 8u, 0x08CDC468u);
        call(rt, ctx, 0x08C786B4u, {object + 0xCu});
        call(rt, ctx, 0x08C553B0u, {object, 0x08CDC424u});
        put(rt, object + 0xB0u, 0x08CDB088u);
        give(ctx, 0x08CDB088u);
    }
    tail_call(ctx, 0x08B6543Cu, {object + 0xB0u});
}

} // namespace st_08C79E44
} // namespace gt::game

GT_DECOMP(0x08C79E44u, gt::game::st_08C79E44::func_08C79E44, gt::ReturnKind::Word);
GT_DECOMP(0x08C79ED8u, gt::game::st_08C79E44::func_08C79ED8, gt::ReturnKind::Word);
GT_DECOMP(0x08C7A688u, gt::game::st_08C79E44::func_08C7A688, gt::ReturnKind::Word);
GT_DECOMP(0x08C7A730u, gt::game::st_08C79E44::func_08C7A730, gt::ReturnKind::Word);
