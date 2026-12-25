// Structured rewrites of functions from 08ABE3A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ABE3A4_r2250 {

using namespace gt::game::structured;

// Relocates the embedded tables of `object` (a0) by delta = object - old word at +4: +0x14 entries (count +0x10,
// 0x30 bytes each) through 0x08AD3CFC, +0x1C pointers (count +0x18) through 0x08AD3CDC. Stores object at +4 first.
void func_08AD3D7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 old = word(rt, object + 0x4u);
    const u32 delta = object - old;
    put(rt, object + 0x4u, object);
    if (delta == 0u) {
        give(ctx, old);
        return;
    }
    const u32 list = word(rt, object + 0x14u);
    if (list != 0u) put(rt, object + 0x14u, list + delta);
    if (word(rt, object + 0x10u) != 0u) {
        u32 index = 0u;
        do {
            call(rt, ctx, 0x08AD3CFCu, {word(rt, object + 0x14u) + index * 0x30u, delta});
            ++index;
        } while (index < word(rt, object + 0x10u));  // the count is read again after each call
    }
    const u32 table = word(rt, object + 0x1Cu);
    if (table != 0u) put(rt, object + 0x1Cu, table + delta);
    if (word(rt, object + 0x18u) == 0u) {
        give(ctx, 0u);
        return;
    }
    u32 index = 0u;
    do {
        const u32 slot = word(rt, object + 0x1Cu) + index * 4u;
        const u32 pointer = word(rt, slot);
        if (pointer != 0u) put(rt, slot, pointer + delta);
        const u32 relocated = word(rt, object + 0x1Cu) + index * 4u;
        call(rt, ctx, 0x08AD3CDCu, {word(rt, relocated), delta});
        ++index;
    } while (index < word(rt, object + 0x18u));
    give(ctx, 0u);
}

} // namespace st_08ABE3A4_r2250
} // namespace gt::game

GT_DECOMP(0x08AD3D7Cu, gt::game::st_08ABE3A4_r2250::func_08AD3D7C, gt::ReturnKind::Word);
