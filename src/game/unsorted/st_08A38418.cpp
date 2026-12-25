// Structured rewrites of functions from 08A38418 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A38418 {

using namespace gt::game::structured;

// (object, data, selector): offers the data to 0x08A4EE1C. If taken and flag 0x4000 of +0x58 is set, offers the converted
// character 0x2E three times and returns 1; otherwise keeps the data's 6 bytes at +0x90 and returns 0.
void func_08A4F3CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 data = argument(ctx, 1);
    const u32 selector = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 accepted = call(rt, ctx, 0x08A4EE1Cu, {object, data, selector});
    if (accepted != 0u && (word(rt, object + 0x58u) & 0x4000u) != 0u) {
        const u64 converted = call_wide(rt, ctx, 0x08A4F5C0u, {0x2Eu});
        const u32 characters = static_cast<u32>(converted);
        put16(rt, frame.at(0x14u), static_cast<u32>(converted >> 32));
        const u32 last = u16_at(rt, frame.at(0x14u));
        put(rt, frame.at(0u), characters);
        put(rt, frame.at(0x10u), characters);
        put16(rt, frame.at(0x4u), last);
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector});
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector});
        call(rt, ctx, 0x08A4EE1Cu, {object, frame.at(0u), selector});
        give(ctx, 1u);
        return;
    }
    put(rt, object + 0x90u, unaligned_word(rt, data));
    put16(rt, object + 0x94u, u16_at(rt, data + 4u));
    give(ctx, 0u);
}

} // namespace st_08A38418
} // namespace gt::game

GT_DECOMP(0x08A4F3CCu, gt::game::st_08A38418::func_08A4F3CC, gt::ReturnKind::Word);
