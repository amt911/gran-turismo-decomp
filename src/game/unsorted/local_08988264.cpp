// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release(Game &game, u32 chars, u32 allocator_slot) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyStringRep) return;
    if (static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, rep);
}

} // namespace

GT_FUNCTION(0x08988264u, parse_halfword_if_named, Void, (Game &game, Ptr<Object_08988264> self, Ptr<Object_08970758_1> lookup)) {
    constexpr u32 kText = text_08CA3960;
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    GT_FRAME(0x40u);
    String_copy(game, frame.at(0x8u), address_of(self->f4));
    String_from_text(game, frame.at(0x4u), kText, frame.at(0x3u));

    const Ptr<Object_08838DA8_1> key = word(game, frame.at(0x8u));
    const Ptr<Object_08838DA8_1> text = word(game, frame.at(0x4u));
    const u32 key_length = word(game, key - 0xCu);
    const u32 text_length = word(game, text - 0xCu);
    put(game, frame.at(0xCu), key_length);
    put(game, frame.at(0x10u), text_length);
    const Ptr<Object_08988264_shorter> shorter = text_length < key_length ? frame.at(0x10u) : frame.at(0xCu);
    u32 difference = key_length - text_length;
    const u32 compared = gt_libc_memcmp(game, key, text, shorter->length);
    if (compared != 0u) difference = compared;
    release(game, text, frame.at(0x2u));
    release(game, word(game, frame.at(0x8u)), frame.at(0x1u));
    if (difference != 0u) return;

    put(game, frame.at(0x14u), kEmptyStringRep + 0xCu);
    read_and_store_token(game, lookup, frame.at(0x14u));
    const u32 found = read_and_store_token(game, lookup, frame.at(0x14u));
    if (found == 0x101u) {
        const Ptr<s8> entry = word(game, frame.at(0x14u));
        const Ptr<u16> dst = self->destination;
        const u32 value = parse_unsigned_halfword(game, entry);
        *dst = value;
    }
    skip_brace_block(game, lookup, 1u);
    release(game, word(game, frame.at(0x14u)), frame.at(0x0u));
}

} // namespace gt::game
