// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Row update, by mode. 0: looks up the row of `key` and gives `holder` a new holder built from the row's member at `offset`.
// 1: copies the text held by `source` (at +0x20, with the word at +0x10 of it) into that member. Other modes do nothing and return 1.
template <typename Lookup>
u32 row_update(Game &game, Lookup lookup, u32 offset, u32 holder, u32 key, u32 mode, u32 source) {
    Frame frame(game, 0x30u);
    if (mode == 0u) {
        const u32 found = frame.at(4u);
        lookup(game, found, key);
        const u32 row = word(game, found);
        if (row == 0u) gt_core_null_object_check(game);
        const u32 made = frame.at(8u);
        func_08A042F4(game, made, row + offset);
        if (holder != made) gt_core_holder_reset(game, holder, word(game, made));
        gt_core_holder_destroy(game, made);
        return gt_core_holder_destroy(game, found);
    }
    if (mode != 1u) return 1u;
    const u32 given_text = frame.at(0xCu);
    func_08A03E58(game, given_text, source);
    const u32 found = frame.at(0u);
    lookup(game, found, key);
    const u32 row = word(game, found);
    u32 text = word(game, given_text);
    if (row == 0u) {
        gt_core_null_object_check(game);
        text = word(game, given_text);
    }
    if (text == 0u) gt_core_null_object_check(game);
    const u32 from = text + 0x20u;
    const u32 to = row + offset;
    if (from != to) {
        func_089641C4(game, to, from);
        put(game, to + 0x10u, word(game, from + 0x10u));
    }
    gt_core_holder_destroy(game, found);
    return gt_core_holder_destroy(game, given_text);
}

} // namespace

// Row update of the member at +0x140 of the rows that func_0897E844 looks up (see row_update).
GT_FUNCTION(0x08981904u, func_08981904, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, func_0897E844, 0x140u, holder, key, mode, source);
}

// Row update of the member at +0x170 of the rows that func_0897E844 looks up (see row_update).
GT_FUNCTION(0x08981C1Cu, func_08981C1C, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, func_0897E844, 0x170u, holder, key, mode, source);
}

// Row update of the member at +0x140 of the rows that func_089896CC looks up (see row_update).
GT_FUNCTION(0x0898C724u, func_0898C724, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, func_089896CC, 0x140u, holder, key, mode, source);
}

// Row update of the member at +0x170 of the rows that func_089896CC looks up (see row_update).
GT_FUNCTION(0x0898CA3Cu, func_0898CA3C, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, func_089896CC, 0x170u, holder, key, mode, source);
}

// Row update of the member at +0x180 of the rows that func_0898E170 looks up (see row_update).
GT_FUNCTION(0x0898F738u, func_0898F738, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, func_0898E170, 0x180u, holder, key, mode, source);
}

// Row update of the member at +0x1B0 of the rows that func_0898E170 looks up (see row_update).
GT_FUNCTION(0x0898FA50u, func_0898FA50, Word, (Game &game, u32 holder, u32 key, u32 mode, u32 source)) {
    return row_update(game, func_0898E170, 0x1B0u, holder, key, mode, source);
}

} // namespace gt::game
