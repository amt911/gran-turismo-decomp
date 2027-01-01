// Functions that share the helpers of this file.
#include "gt/types/08AB.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_tail(Game &game, u32 dst, u32 rec) {
    for (u32 k = 0u; k < 0x20u; k += 4u) put(game, dst + 0x80u + k, word(game, rec + 0x80u + k));
    put(game, dst + 0xA0u, word(game, rec + 0xA0u));
}

} // namespace

GT_FUNCTION(0x08AB7988u, merge_entry_table, Void, (Game &game, Ptr<Object_08AB7988> self, Ptr<Object_08AB7988_1> src)) {
    GT_FRAME(0x40u);
    if (static_cast<s32>(src->entry_count) <= 0) return;
    u32 i = 0u;
    do {
        const Ptr<u8> rec = src + i * 0xA4u;
        const u32 n = self->f1480;
        if (static_cast<s32>(n) < 0x20) {
            u32 j = 0u;
            while (static_cast<s32>(j) < static_cast<s32>(n) &&
                   gt_libc_strcmp(game, self + j * 0xA4u, rec) != 0u) {
                ++j;
            }
            if (static_cast<s32>(j) < static_cast<s32>(n)) {
                copy_tail(game, self + j * 0xA4u, rec);
            } else {
                const Ptr<u8> dst = self + n * 0xA4u;
                libc_strncpy(game, dst, rec, 0x80u);
                copy_tail(game, dst, rec);
                self->f1480 = n + 1u;
            }
        }
        ++i;
    } while (static_cast<s32>(i) < static_cast<s32>(src->entry_count));
}

} // namespace gt::game
