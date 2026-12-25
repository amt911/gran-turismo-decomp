// Structured rewrites of functions from 08B904D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B904D8_r548 {

using namespace gt::game::structured;

namespace {

// A move of `bytes` bytes: a single byte inline, else through 0x08B79A88.
static void move_bytes_r548(Runtime &rt, AllegrexContext &ctx, u32 to, u32 from, u32 bytes) {
    if (bytes == 1u) put8(rt, to, u8_at(rt, from));
    else call(rt, ctx, 0x08B79A88u, {to, from, bytes});
}

} // namespace

// Clones the 0x20-byte object at `source` into a new block from 0x08B62344(0x20) with vtable 0x08CC0308; fields +4..+0x1C
// are copied and the new block is returned in v0.
void func_08B9ED9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 copy = call(rt, ctx, 0x08B62344u, {0x20u});
    put(rt, copy, 0x08CC0308u);
    // All fields are read before the first is written: the two objects may overlap.
    const u32 field_1C = word(rt, source + 0x1Cu);
    const u32 field_4 = word(rt, source + 4u);
    const u32 field_8 = word(rt, source + 8u);
    const u32 field_C = word(rt, source + 0xCu);
    const u32 field_10 = word(rt, source + 0x10u);
    const u32 field_14 = word(rt, source + 0x14u);
    const u32 field_18 = word(rt, source + 0x18u);
    put(rt, copy + 0x1Cu, field_1C);
    put(rt, copy + 4u, field_4);
    put(rt, copy + 8u, field_8);
    put(rt, copy + 0xCu, field_C);
    put(rt, copy + 0x10u, field_10);
    put(rt, copy + 0x14u, field_14);
    put(rt, copy + 0x18u, field_18);
}

// Allocates a 0x14-byte holder (0x08B62344) with vtable 0x08CC3D88 and the four words of source, swaps it into *slot and
// destroys the old holder through its virtual at +4 (tail call). Returns the new holder when the old one was null.
void func_08BB9B04(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    u32 old;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
        put(rt, object, 0x08CC3D88u);
        // All words are read before the first is written: the two may overlap.
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        const u32 fourth = word(rt, source + 0xCu);
        const u32 third = word(rt, source + 8u);
        put(rt, object + 8u, second);
        put(rt, object + 4u, first);
        put(rt, object + 0xCu, third);
        put(rt, object + 0x10u, fourth);
        old = word(rt, slot);
        put(rt, slot, object);
        if (old == 0u) return;
    }
    const u32 table = word(rt, old);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 4u), {old});
}

} // namespace st_08B904D8_r548
} // namespace gt::game

GT_DECOMP(0x08B9ED9Cu, gt::game::st_08B904D8_r548::func_08B9ED9C, gt::ReturnKind::Word);
GT_DECOMP(0x08BB9B04u, gt::game::st_08B904D8_r548::func_08BB9B04, gt::ReturnKind::Word);
