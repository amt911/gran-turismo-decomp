// Structured rewrites of functions from 088DD870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DD870 {

using namespace gt::game::structured;

// Counts the records (0x2F8 bytes each, from word(self + 0xC0)) among the 0x088D9F80(self) entries whose word at +4 is 1
// and whose signed word at +0x1FC is at least -1; returns that count.
void func_088DD870(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
    u32 matched = 0u;
    for (s32 index = 0; index < count; ++index) {
        const u32 entry = word(rt, self + 0xC0u) + static_cast<u32>(index) * 0x2F8u;
        if (word(rt, entry + 4u) == 1u && s32_at(rt, entry + 0x1FCu) >= -1) ++matched;
    }
    give(ctx, matched);
}

// Tallies the records (0x2F8 bytes each, from word(block + 0xC0)) among the 0x088D9F80(block) entries by kind (+4) and
// zero flag (+0x1C): kind 1 adds to +0x5A4 and, with flag 0, to +0x5AC; every kind but 3 adds to +0x5A0 and, with flag 0,
// to +0x5A8. v0 is 0.
void func_088DD8E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {block}));
    u32 kind_one = 0u, kind_one_zero = 0u, not_three = 0u, not_three_zero = 0u;
    for (s32 index = 0; index < count; ++index) {
        const u32 entry = word(rt, block + 0xC0u) + static_cast<u32>(index) * 0x2F8u;
        const u32 kind = word(rt, entry + 4u);
        if (kind == 1u) {
            kind_one += 1u;
            if (word(rt, entry + 0x1Cu) == 0u) kind_one_zero += 1u;
        }
        if (kind != 3u) {
            not_three += 1u;
            if (word(rt, entry + 0x1Cu) == 0u) not_three_zero += 1u;
        }
    }
    put(rt, block + 0x5ACu, kind_one_zero);
    put(rt, block + 0x5A0u, not_three);
    put(rt, block + 0x5A4u, kind_one);
    put(rt, block + 0x5A8u, not_three_zero);
    give(ctx, 0u);
}

} // namespace st_088DD870
} // namespace gt::game

GT_DECOMP(0x088DD870u, gt::game::st_088DD870::func_088DD870, gt::ReturnKind::Word);
GT_DECOMP(0x088DD8E0u, gt::game::st_088DD870::func_088DD8E0, gt::ReturnKind::Word);
