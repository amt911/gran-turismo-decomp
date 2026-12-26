// Functions that share the helpers of this file.
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_tail(Runtime &rt, u32 dst, u32 rec) {
    for (u32 k = 0u; k < 0x20u; k += 4u) put(rt, dst + 0x80u + k, word(rt, rec + 0x80u + k));
    put(rt, dst + 0xA0u, word(rt, rec + 0xA0u));
}

} // namespace

GT_FUNCTION(0x08AB7988u, func_08AB7988, Void, (Game &game, u32 self, u32 src)) {
    Frame frame(game, 0x40u);
    if (static_cast<s32>(word(game, src + 0x1480u)) <= 0) return;
    u32 i = 0u;
    do {
        const u32 rec = src + i * 0xA4u;
        const u32 n = word(game, self + 0x1480u);
        if (static_cast<s32>(n) < 0x20) {
            u32 j = 0u;
            while (static_cast<s32>(j) < static_cast<s32>(n) &&
                   gt_libc_strcmp(game, self + j * 0xA4u, rec) != 0u) {
                ++j;
            }
            if (static_cast<s32>(j) < static_cast<s32>(n)) {
                copy_tail(game, self + j * 0xA4u, rec);
            } else {
                const u32 dst = self + n * 0xA4u;
                func_08B7C830(game, dst, rec, 0x80u);
                copy_tail(game, dst, rec);
                put(game, self + 0x1480u, n + 1u);
            }
        }
        ++i;
    } while (static_cast<s32>(i) < static_cast<s32>(word(game, src + 0x1480u)));
}

} // namespace gt::game
