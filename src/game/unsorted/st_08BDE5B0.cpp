// Structured rewrites of functions from 08BDE5B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDE5B0 {

using namespace gt::game::structured;

// Copies `count` (a1) records of 0x40 bytes from the source (a2) to the destination (a0), one per step: the words at +4 and +8,
// five floats at +0xC..+0x1C and the vtable 0x08CCFC90 at +0, then 0x089FA280 on the halves at +0x20 and +0x30. A null destination
// skips its copy and still advances by 0x40. Returns the v0 of the last call (0x08CD0000 when no copy was made).
void func_08BE84CC(Runtime &rt, AllegrexContext &ctx) {
    u32 dest = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 vtable = 0x08CCFC90u;
    GuestFrame frame(ctx, 0x20u);
    if (count == 0u) return;
    give(ctx, 0x08CD0000u);
    u32 index = 0u;
    do {
        ++index;
        if (dest != 0u) {
            const u32 field_04 = word(rt, source + 4u);
            const u32 field_08 = word(rt, source + 8u);
            const float field_0c = float_at(rt, source + 0xCu);
            const float field_10 = float_at(rt, source + 0x10u);
            const float field_14 = float_at(rt, source + 0x14u);
            const float field_18 = float_at(rt, source + 0x18u);
            const float field_1c = float_at(rt, source + 0x1Cu);
            put(rt, dest + 4u, field_04);
            put(rt, dest + 8u, field_08);
            put_float(rt, dest + 0xCu, field_0c);
            put_float(rt, dest + 0x10u, field_10);
            put_float(rt, dest + 0x14u, field_14);
            put_float(rt, dest + 0x18u, field_18);
            put_float(rt, dest + 0x1Cu, field_1c);
            give(ctx, field_04);
            put(rt, dest, vtable);
            call(rt, ctx, 0x089FA280u, {dest + 0x20u, source + 0x20u});
            call(rt, ctx, 0x089FA280u, {dest + 0x30u, source + 0x30u});
        }
        dest += 0x40u;
    } while (count != index);
}

} // namespace st_08BDE5B0
} // namespace gt::game

GT_DECOMP(0x08BE84CCu, gt::game::st_08BDE5B0::func_08BE84CC, gt::ReturnKind::Word);
