// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one use of a string (`text` points to its characters, the header is 0xC bytes before them) and frees it at the
// last one; the shared empty string is left alone.
void release_text(Game &game, u32 text) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
}

// Visits a table of two records: each gives a string through slot 0xC of its table, `middle` combines the two into a third,
// and the value made from that one is stored in the holder `object`.
void pair_visit(Game &game, u32 object, u32 table, void (*middle)(Game &, u32, u32, u32)) {
    GT_FRAME(0x40u);
    const u32 first = word(game, table);
    if (first == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, first_text, 0xCu);
    call_virtual(game, first, 0xCu, {address_of(first_text), first});

    const u32 second = word(game, table + 4u);
    if (second == 0u) gt_core_null_object_check(game);
    const u32 second_table = word(game, second);
    const u32 second_text = frame.at(0x10u);
    const u32 target = word(game, second_table + 0xCu);
    low_word_before(game, second_table);
    high_word_before(game, target);
    call_address(game, target, {second_text, second});

    GT_LOCAL(u32, combined, 4u);
    middle(game, address_of(combined), address_of(first_text), second_text);

    GT_LOCAL(u32, value, 8u);
    StringObject_make(game, &value, &combined);

    if (object != address_of(value)) gt_core_holder_reset(game, object, value);
    gt_core_holder_destroy(game, &value);
    release_text(game, combined);
    release_text(game, word(game, second_text));
    release_text(game, first_text);
}

} // namespace

// For mode 2 only: visits the two records of `table` with 0x08AA51E0 as the middle call and stores the result in `object`.
GT_FUNCTION(0x08AA53C4u, adhoc_init_2A0468_GetAbsolute, Void, (Game &game, u32 object, u32 mode, u32 table)) {
    if (mode != 2u) return;
    pair_visit(game, object, table, with_words<resolve_relative_path>);
}

// For mode 2 only: as 0x08AA53C4, with 0x08AA553C as the middle call.
GT_FUNCTION(0x08AA575Cu, adhoc_init_2A0468_GetRelative, Void, (Game &game, u32 object, u32 mode, u32 table)) {
    if (mode != 2u) return;
    pair_visit(game, object, table, with_words<make_relative_path>);
}

} // namespace gt::game
