// Structured rewrites of functions from 08B08B60 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B08B60 {

using namespace gt::game::structured;

// (record, callback): with a callback, calls it with each byte-swapped word at the start of the 0x10-byte entries from
// record+0x24; the count is the byte-swapped word at record+0xC. v0 is the raw count word unless a callback changes it.
void func_08B0B7DC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = argument(ctx, 0);
    const u32 callback = argument(ctx, 1);
    if (callback == 0u) return;
    const u32 raw = word(rt, self + 0xCu);
    const s32 count = signed_of(__builtin_bswap32(raw));
    give(ctx, raw);
    if (count <= 0) return;
    u32 entry = self + 0x24u;
    s32 index = 0;
    do {
        const u32 value = __builtin_bswap32(word(rt, entry));
        ++index;
        entry += 0x10u;
        call(rt, ctx, callback, {value});
    } while (index != count);
}

static void copy_record_627_r2090(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        for (u32 part = 0u; part < 4u; ++part)
            put(rt, destination + offset + part * 4u, word(rt, source + offset + part * 4u));
    }
    put(rt, destination + 0x30u, word(rt, source + 0x30u));
    put(rt, destination + 0x34u, word(rt, source + 0x34u));
    put(rt, destination + 0x38u, word(rt, source + 0x38u));
}

} // namespace st_08B08B60
} // namespace gt::game

GT_DECOMP(0x08B0B7DCu, gt::game::st_08B08B60::func_08B0B7DC, gt::ReturnKind::Word);
