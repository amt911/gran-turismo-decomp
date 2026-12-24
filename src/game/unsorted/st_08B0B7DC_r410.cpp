// Structured rewrites of functions from 08B0B7DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0B7DC_r410 {

using namespace gt::game::structured;

namespace {

// Copies the 0x4C-byte record at source (four 0x10-byte blocks plus three words at +0x40) to destination.
static void copy_record_627(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset != 0x40u; offset += 0x10u) {
        for (u32 i = 0u; i < 0x10u; i += 4u) put(rt, destination + offset + i, word(rt, source + offset + i));
    }
    put(rt, destination + 0x40u, word(rt, source + 0x40u));
    put(rt, destination + 0x44u, word(rt, source + 0x44u));
    put(rt, destination + 0x48u, word(rt, source + 0x48u));
}

} // namespace

// (record, a1, a2, a3 = mode byte): calls 0x08B0F840 with a2 as its third argument, a zero 2-word value as the
// fourth, `a3 & 0xFF` as t0 and no ranges.
void func_08B0F8F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 3) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{31u, 0x10u}});
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08B0F840u, {argument(ctx, 0), argument(ctx, 1), frame.at(0u), argument(ctx, 2), mode});
}

} // namespace st_08B0B7DC_r410
} // namespace gt::game

GT_DECOMP(0x08B0F8F0u, gt::game::st_08B0B7DC_r410::func_08B0F8F0, gt::ReturnKind::Word);
