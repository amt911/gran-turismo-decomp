// Structured rewrites of functions from 088A2BF8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A2BF8 {

using namespace gt::game::structured;

// Builds the object (vtable 0x08CC27E8) for `count` items: counted 0x7C-byte items at +4, a table from 0x08B62344 filled by
// 0x088A10B4 at +8 and a `count`-byte array set to 0xFF at +0xC. Arguments: object, count.
void func_088A2BF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x14u}, {17u, 0x4u}, {16u, 0x0u}});
    put(rt, object, 0x08CC27E8u);
    const u32 block = call(rt, ctx, 0x08B6461Cu, {count * 0x7Cu + 4u, count});
    put(rt, block, count);
    const u32 items = block + 4u;
    for (u32 i = 0u; i != count; ++i) call(rt, ctx, 0x088A0F44u, {items + i * 0x7Cu});
    put(rt, object + 4u, items);
    const u32 table = call(rt, ctx, 0x08B62344u, {0x40u});
    call(rt, ctx, 0x088A10B4u, {table, count, word(rt, object + 4u)});
    put(rt, object + 8u, table);
    const u32 bytes = call(rt, ctx, 0x08B6461Cu, {count});
    put(rt, object + 0xCu, bytes);
    if (signed_of(count) <= 0) return;
    u32 last = 0u;
    for (u32 i = 0u; i != count; ++i) {
        last = word(rt, object + 0xCu) + i;
        put8(rt, last, 0xFFu);
    }
    give(ctx, last);
}

} // namespace st_088A2BF8
} // namespace gt::game

GT_DECOMP(0x088A2BF8u, gt::game::st_088A2BF8::func_088A2BF8, gt::ReturnKind::Word);
