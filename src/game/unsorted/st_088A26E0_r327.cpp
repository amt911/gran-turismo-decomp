// Structured rewrites of functions from 088A26E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A26E0_r327 {

using namespace gt::game::structured;

// `holder` (a0) points to the record, `out` (a1) is the destination: writes the byte-swapped word at record+4 to out and
// copies the 0x180-byte block record+0x30+384*(s8)(record+8)+8 to out+4 (word by word when out+4 is 16-byte aligned,
// otherwise in 16-byte runs of unaligned stores). v0 is left as the last loaded source word.
void func_088A748C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 record = word(rt, holder);
    const s32 level = s8_at(rt, record + 8u);
    const u32 block = record + static_cast<u32>(level) * 384u + 0x30u;
    const u32 source = block + 8u;
    const u32 dest = out + 4u;
    put(rt, out, __builtin_bswap32(word(rt, record + 4u)));
    u32 last = 0u;
    if (((source | dest) & 3u) == 0u) {
        for (u32 offset = 0u; offset < 0x180u; offset += 0x10u) {
            last = word(rt, source + offset);
            put(rt, dest + offset, last);
            put(rt, dest + offset + 4u, word(rt, source + offset + 4u));
            put(rt, dest + offset + 8u, word(rt, source + offset + 8u));
            put(rt, dest + offset + 0xCu, word(rt, source + offset + 0xCu));
        }
    } else {
        for (u32 offset = 0u; offset < 0x180u; offset += 0x10u) {
            last = word(rt, source + offset);
            put_unaligned(rt, dest + offset, last);
            put_unaligned(rt, dest + offset + 4u, word(rt, source + offset + 4u));
            put_unaligned(rt, dest + offset + 8u, word(rt, source + offset + 8u));
            put_unaligned(rt, dest + offset + 0xCu, word(rt, source + offset + 0xCu));
        }
    }
    give(ctx, last);
}

} // namespace st_088A26E0_r327
} // namespace gt::game

GT_DECOMP(0x088A748Cu, gt::game::st_088A26E0_r327::func_088A748C, gt::ReturnKind::Word);
