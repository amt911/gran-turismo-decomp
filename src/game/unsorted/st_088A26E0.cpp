// Structured rewrites of functions from 088A26E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A26E0 {

using namespace gt::game::structured;

// Initializes the object at a0 for a1 items: vtable 0x08CC27E8, a block holding the count at +0 and a1 0x7C-byte items
// each set up by 0x088A0F44 (stored at +4), a 0x40-byte table from 0x08B62344 filled by 0x088A10B4 (stored at +8), and
// an a1-byte array at +0xC set to 0xFF. v0 ends as the last filled byte plus one.
void func_088A2B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x14u}, {17u, 0x4u}, {16u, 0x0u}});
    put(rt, object, 0x08CC27E8u);
    const u32 block = call(rt, ctx, 0x08B6461Cu, {count * 0x7Cu + 4u});
    put(rt, block, count);
    const u32 items = block + 4u;
    if (count != 0u) {
        for (u32 i = 0u; i != count; ++i) call(rt, ctx, 0x088A0F44u, {items + i * 0x7Cu});
    }
    const u32 table = call(rt, ctx, 0x08B62344u, {0x40u});
    put(rt, object + 4u, items);
    call(rt, ctx, 0x088A10B4u, {table, count, items});
    put(rt, object + 8u, table);
    const u32 bytes = call(rt, ctx, 0x08B6461Cu, {count});
    put(rt, object + 0xCu, bytes);
    if (signed_of(count) > 0) {
        u32 end = bytes;
        for (u32 i = 0u; i != count; ++i) {
            end = word(rt, object + 0xCu) + i;
            put8(rt, end, 0xFFu);
        }
        give(ctx, end);
    }
}

// Same as 0x088A2B1C (with 0x088A0F44, 0x08B62344 and 0x088A10B4): sets up the object's vtable 0x08CC27E8, count*0x7C+4-byte
// item block, table at +8 and 0xFF-filled byte array at +0xC. v0 ends as the last filled byte.
void func_088A2BF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x14u}, {17u, 0x4u}, {16u, 0x0u}});
    put(rt, object, 0x08CC27E8u);
    const u32 block = call(rt, ctx, 0x08B6461Cu, {count * 0x7Cu + 4u});
    put(rt, block, count);
    const u32 items = block + 4u;
    if (count != 0u) {
        for (u32 i = 0u; i != count; ++i) call(rt, ctx, 0x088A0F44u, {items + i * 0x7Cu});
    }
    const u32 table = call(rt, ctx, 0x08B62344u, {0x40u});
    put(rt, object + 4u, items);
    call(rt, ctx, 0x088A10B4u, {table, count, items});
    put(rt, object + 8u, table);
    const u32 bytes = call(rt, ctx, 0x08B6461Cu, {count});
    put(rt, object + 0xCu, bytes);
    if (signed_of(count) > 0) {
        u32 end = bytes;
        for (u32 i = 0u; i != count; ++i) {
            end = word(rt, object + 0xCu) + i;
            put8(rt, end, 0xFFu);
        }
        give(ctx, end);
    }
}

} // namespace st_088A26E0
} // namespace gt::game

GT_DECOMP(0x088A2B1Cu, gt::game::st_088A26E0::func_088A2B1C, gt::ReturnKind::Word);
GT_DECOMP(0x088A2BF8u, gt::game::st_088A26E0::func_088A2BF8, gt::ReturnKind::Word);
