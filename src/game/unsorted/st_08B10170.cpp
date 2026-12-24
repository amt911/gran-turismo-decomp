// Structured rewrites of functions from 08B10170 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B10170 {

using namespace gt::game::structured;

namespace {

// The successor of `code` when it counts from its top bit downwards, `bit` being that top bit.
static u32 next_reversed_r356(u32 code, s32 bit) {
    while ((code & static_cast<u32>(bit)) != 0u) {
        code ^= static_cast<u32>(bit);
        bit >>= 1;
    }
    return code ^ static_cast<u32>(bit);
}

} // namespace

// Builds a record at frame+0x10 with 0x08B100D0(record, attribute, &{first, second}, mode & 0xFF), copies its 0x3C
// bytes to target and returns target.
void func_08B10170(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 attribute = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 mode = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), second);
    call(rt, ctx, 0x08B100D0u, {frame.at(0x10u), attribute, frame.at(0u), mode});
    u32 from = frame.at(0x10u);
    u32 to = target;
    for (; from != frame.at(0x40u); from += 0x10u, to += 0x10u) {
        const u32 word_0 = word(rt, from), word_1 = word(rt, from + 4u);
        const u32 word_2 = word(rt, from + 8u), word_3 = word(rt, from + 0xCu);
        put(rt, to, word_0);
        put(rt, to + 4u, word_1);
        put(rt, to + 8u, word_2);
        put(rt, to + 0xCu, word_3);
    }
    const u32 last_2 = word(rt, from + 8u);
    const u32 last_0 = word(rt, from);
    const u32 last_1 = word(rt, from + 4u);
    put(rt, to + 8u, last_2);
    put(rt, to, last_0);
    put(rt, to + 4u, last_1);
    give(ctx, target);
}

// One-shot state machine on the word at 0x08D69168: state 1 runs 0x08B32350, state 2 runs 0x08B32460, and the
// word is cleared to 0 in every case. A non-zero state leaves 2 in v0 unless the callee changes it.
void func_08B324CC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 state = word(rt, 0x08D69168u);
    if (state != 0u) {
        give(ctx, 2u);
        if (state == 1u) {
            call(rt, ctx, 0x08B32350u);
        } else if (state == 2u) {
            call(rt, ctx, 0x08B32460u);
        }
    }
    put(rt, 0x08D69168u, 0u);
}

} // namespace st_08B10170
} // namespace gt::game

GT_DECOMP(0x08B10170u, gt::game::st_08B10170::func_08B10170, gt::ReturnKind::Word);
GT_DECOMP(0x08B324CCu, gt::game::st_08B10170::func_08B324CC, gt::ReturnKind::Word);
