// Structured rewrites of functions from 08AD3D7C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AD3D7C {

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
    const u32 count = word(rt, object + 0x10u);
    if (count != 0u) {
        for (u32 index = 0u; index < count; ++index) {
            call(rt, ctx, 0x08AD3CFCu, {word(rt, object + 0x14u) + index * 0x30u, delta});
        }
    }
    const u32 table = word(rt, object + 0x1Cu);
    if (table != 0u) put(rt, object + 0x1Cu, table + delta);
    const u32 entries = word(rt, object + 0x18u);
    if (entries == 0u) {
        give(ctx, entries);
        return;
    }
    for (u32 index = 0u; index < entries; ++index) {
        const u32 slot = word(rt, object + 0x1Cu) + index * 4u;
        const u32 pointer = word(rt, slot);
        if (pointer != 0u) put(rt, slot, pointer + delta);
        const u32 relocated = word(rt, object + 0x1Cu) + index * 4u;
        call(rt, ctx, 0x08AD3CDCu, {word(rt, relocated), delta});
    }
    give(ctx, 0u);
}

// Gets an object from 0x08B0A5F0(self, mode ^ 2) and returns its virtual +0xF0(object, mode == 2 ? a2 : -1, a3),
// or 0 when there is no object; the result is also left in v1.
void func_08B0A6E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1) ^ 2u;
    const u32 middle = mode == 0u ? argument(ctx, 2) : 0xFFFFFFFFu;
    const u32 third = argument(ctx, 3);
    put(rt, frame.at(0x0u), 0xFFFFFFFFu);
    put(rt, frame.at(0x4u), third);
    const u32 object = call(rt, ctx, 0x08B0A5F0u, {self, mode});
    u32 answer = 0u;
    if (object != 0u) answer = call_virtual(rt, ctx, object, 0xF0u, {object, middle, third});
    give_pair(ctx, answer, answer);
}

} // namespace st_08AD3D7C
} // namespace gt::game

GT_DECOMP(0x08AD3D7Cu, gt::game::st_08AD3D7C::func_08AD3D7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0A6E0u, gt::game::st_08AD3D7C::func_08B0A6E0, gt::ReturnKind::Word);
