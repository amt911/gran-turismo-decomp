// Structured rewrites of functions from 088829A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088829A0 {

using namespace gt::game::structured;

// For each index below the big-endian count at table+0xE8 (table = 0x0888F548(self)), copies three big-endian fields of the
// record 0x08890C5C(self, index) into the entry 0x08890AC0(self, index) at +4, +0xC and +0x10.
void func_08890CC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 table = call(rt, ctx, 0x0888F548u, {self});
    for (u32 index = 0u;; ++index) {
        const u32 count = __builtin_bswap32(word(rt, table + 0xE8u));
        if (!(signed_of(index) < signed_of(count))) break;
        const u32 record = call(rt, ctx, 0x08890C5Cu, {self, index});
        const u32 entry = call(rt, ctx, 0x08890AC0u, {self, index});
        put(rt, entry + 4u, __builtin_bswap32(call(rt, ctx, 0x08895098u, {record})));
        put(rt, entry + 0xCu, __builtin_bswap32(call(rt, ctx, 0x088950BCu, {record})));
        put(rt, entry + 0x10u, __builtin_bswap32(call(rt, ctx, 0x08895074u, {record})));
    }
    give(ctx, 0u);
}

// Returns 2 when the byte at a0+0x6A is 0, otherwise -1.
void func_08891488(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    give(ctx, (u8_at(rt, self + 0x6Au) ^ 1u) != 0u ? 0xFFFFFFFFu : 2u);
}

} // namespace st_088829A0
} // namespace gt::game

GT_DECOMP(0x08890CC8u, gt::game::st_088829A0::func_08890CC8, gt::ReturnKind::Word);
GT_DECOMP(0x08891488u, gt::game::st_088829A0::func_08891488, gt::ReturnKind::Word);
