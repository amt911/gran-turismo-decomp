// Structured rewrites of functions from 08B6D6B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6D6B4_r306 {

using namespace gt::game::structured;

// Copies each non-null, different field of the holder's block table into the scene's (306 entries, sizes in the byte table
// 0x08D72BB4). a0 = scene, a1 = holder. Returns 0 if the scene's +0x74 is set, else **holder+0x74 - scene+0x4CC + holder+0x4E4.
void func_08B73D9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 scene = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 sizes = 0x08D72BB4u;
    const u32 sizes_end = 0x08D72CE6u;
    if (word(rt, holder + 0x74u) == 0u) {
        const u32 kind = u8_at(rt, sizes + 0x1Du);
        const u32 value = word(rt, holder + 0x4CCu);
        if (kind != 4u) {
            give(ctx, 4u);
            call(rt, ctx, 0x08B77B04u, {value});
            return;
        }
        put(rt, frame.at(0u), value);
        put(rt, holder + 0x74u, frame.at(0u));
    }
    u32 target = scene;
    u32 source = holder;
    for (u32 size = sizes; size != sizes_end; ++size) {
        const u32 from = word(rt, source);
        const u32 to = word(rt, target);
        if (from != 0u && to != 0u && to != from) call(rt, ctx, guest::memcpy, {to, from, u8_at(rt, size)});
        target += 4u;
        source += 4u;
    }
    if (word(rt, scene + 0x74u) != 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 kind = u8_at(rt, sizes + 0x1Du);
    const u32 field = word(rt, holder + 0x74u);
    if (kind != 4u) {
        give(ctx, 4u);
        call(rt, ctx, 0x08B77B04u, {field});
        return;
    }
    const u32 offset = word(rt, field) - word(rt, scene + 0x4CCu);
    give(ctx, offset + word(rt, holder + 0x4E4u));
}

} // namespace st_08B6D6B4_r306
} // namespace gt::game

GT_DECOMP(0x08B73D9Cu, gt::game::st_08B6D6B4_r306::func_08B73D9C, gt::ReturnKind::Word);
