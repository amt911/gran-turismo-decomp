// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference to the string whose characters are at `data`; the shared empty string is left alone.
void release_text(Game &game, u32 data) {
    const u32 header = data - 12u;
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
}
// If the name of the property object (self + 4) is the keyword at 0x08CA3960, reads from the parser and, for a number (257),
// hands the target (word at self + 12) and the token's text to `apply`.
template <class Apply>
void keyword_property(Game &game, u32 self, u32 parser, Apply apply) {
    GT_FRAME(0x40u);
    String_copy(game, frame.at(8u), self + 4u);
    String_from_text(game, frame.at(4u), text_08CA3960, frame.at(3u));
    u32 mine = word(game, frame.at(8u));
    const u32 theirs = word(game, frame.at(4u));
    const u32 mine_length = word(game, mine - 12u);
    put(game, frame.at(12u), mine_length);
    const u32 their_length = word(game, theirs - 12u);
    put(game, frame.at(16u), their_length);
    const u32 shorter = word(game, their_length < mine_length ? frame.at(16u) : frame.at(12u));
    u32 order = mine_length - their_length;
    const u32 compared = gt_libc_memcmp(game, mine, theirs, shorter);
    if (compared != 0u) order = compared;
    if (theirs - 12u != &g_empty_string_sentinel) {
        release_text(game, theirs);
        mine = word(game, frame.at(8u));
    }
    release_text(game, mine);
    if (order != 0u) return;
    const u32 text = frame.at(20u);
    put(game, text, &g_empty_string_table);
    read_and_store_token(game, parser, text);
    if (read_and_store_token(game, parser, text) == 257u) apply(word(game, self + 12u), text);
    skip_brace_block(game, parser, 1);
    release_text(game, word(game, text));
}

} // namespace

// Property setter (self, parser): for the keyword, a number becomes the target's word through func_08985DA4.
GT_FUNCTION(0x089883F0u, Class_08CCD978_set_keyword_word_property, Void, (Game &game, Ptr<Object_089883F0> self, Ptr<Object_08970758_1> parser)) {
    keyword_property(game, self, parser, [&](u32 target, u32 text) { put(game, target, func_08985DA4(game, word(game, text))); });
}

// Property setter (self, parser): for the keyword, a number becomes the target's word through func_08985DB0.
GT_FUNCTION(0x0898857Cu, Class_08CCFDC0_parse_word_property, Void, (Game &game, u32 self, Ptr<Object_08970758_1> parser)) {
    keyword_property(game, self, parser, [&](u32 target, u32 text) { put(game, target, func_08985DB0(game, word(game, text))); });
}

// Property setter (self, parser): for the keyword, a number sets the target's flag byte (func_08B77BFC != 0).
GT_FUNCTION(0x08988A28u, Class_08CCD9C0_parse_flag_property, Void, (Game &game, Ptr<Object_08988A28> self, Ptr<Object_08970758_1> parser)) {
    keyword_property(game, self, parser, [&](u32 target, u32 text) {
        put8(game, target, func_08B77BFC(game, word(game, text)) != 0u ? 1u : 0u);
    });
}

} // namespace gt::game
