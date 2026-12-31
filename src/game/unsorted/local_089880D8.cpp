// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

constexpr u32 kEmptyString = &g_empty_string_table;
constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;

void release_string(Game &game, u32 data) {
    const u32 rep = data - 12u;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, rep);
}

template <typename Apply>
void keyword_property(Game &game, Frame &frame, u32 self, u32 parser, u32 keyword, u32 token, Apply apply) {
    (void)String_copy(game, frame.at(8u), self + 4u);
    (void)String_from_text(game, frame.at(4u), keyword, frame.at(3u));
    const u32 mine = word(game, frame.at(8u));
    const u32 theirs = word(game, frame.at(4u));
    const u32 mine_length = word(game, mine - 12u);
    const u32 their_length = word(game, theirs - 12u);
    put(game, frame.at(12u), mine_length);
    put(game, frame.at(16u), their_length);
    const u32 shorter = their_length < mine_length ? their_length : mine_length;
    u32 order = mine_length - their_length;
    if (const u32 compared = gt_libc_memcmp(game, mine, theirs, shorter); compared != 0u) order = compared;
    release_string(game, theirs);
    release_string(game, word(game, frame.at(8u)));
    if (order != 0u) return;
    const u32 text = frame.at(20u);
    put(game, text, kEmptyString);
    (void)read_and_store_token(game, parser, text);
    if (read_and_store_token(game, parser, text) == token) apply(word(game, self + 12u), text);
    skip_brace_block(game, parser, 1u);
    release_string(game, word(game, text));
}

} // namespace

// Class_08CCE498_parse_halfword_property(this, parser): keyword_property for 0x08CA3960: a number (257) becomes the target's half
// (parse_signed_halfword).
GT_FUNCTION(0x089880D8u, Class_08CCE498_parse_halfword_property, Void, (Game &game, Ptr<Object_089880D8> self, Ptr<Object_08970758_1> parser)) {
    Frame frame(game, 0x40u);
    keyword_property(game, frame, self, parser, text_08CA3960, 257u, [&](u32 target, u32 text) {
        put16(game, target, parse_signed_halfword(game, word(game, text)));
    });
}

} // namespace gt::game
