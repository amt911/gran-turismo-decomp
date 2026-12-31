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

// Drops one reference to a string whose text starts at `text` (header 0xC bytes before); the shared empty string is left alone.
void release_text(Game &game, u32 text) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);
}

// When the name at self+4 equals the one at 0x08CA3960, reads a tagged value from `source`; if the tag is 0x101,
// `parse` converts the text and stores it where self+0xC points.
template <typename Parse>
void parse_member(Game &game, u32 self, u32 source, Parse parse) {
    GT_FRAME(0x40u);
    String_copy(game, frame.at(8u), self + 4u);
    String_from_text(game, frame.at(4u), text_08CA3960, frame.at(3u));
    u32 name = word(game, frame.at(8u));
    const u32 wanted = word(game, frame.at(4u));
    const u32 name_length = word(game, name - 0xCu);
    put(game, frame.at(0xCu), name_length);
    const u32 wanted_length = word(game, wanted - 0xCu);
    put(game, frame.at(0x10u), wanted_length);
    const u32 shortest = word(game, frame.at(wanted_length < name_length ? 0x10u : 0xCu));
    const u32 order = gt_libc_memcmp(game, name, wanted, shortest);
    const u32 difference = order != 0u ? order : name_length - wanted_length;
    if (wanted - 0xCu != &g_empty_string_sentinel) {
        release_text(game, wanted);
        name = word(game, frame.at(8u));
    }
    release_text(game, name);
    if (difference != 0u) return;
    put(game, frame.at(0x14u), &g_empty_string_table);
    read_and_store_token(game, source, frame.at(0x14u));
    if (read_and_store_token(game, source, frame.at(0x14u)) == 0x101u) {
        const u32 target = word(game, self + 0xCu);
        parse(target, word(game, frame.at(0x14u)));
    }
    skip_brace_block(game, source, 1);
    release_text(game, word(game, frame.at(0x14u)));
}

} // namespace

// Parses a byte member: `self` describes the member (name at +4, destination pointer at +0xC), `source` is the input.
GT_FUNCTION(0x08987DC0u, parse_byte_member, Void, (Game &game, u32 self, Ptr<Object_08970758_1> source)) {
    parse_member(game, self, source, [&game](u32 target, u32 text) { put8(game, target, parse_signed_byte(game, text)); });
}

// Parses a 64-bit member (converter 08985DBC); `self` and `source` as for the byte member.
GT_FUNCTION(0x08988708u, parse_int64_member, Void, (Game &game, u32 self, Ptr<Object_08970758_1> source)) {
    parse_member(game, self, source, [&game](u32 target, u32 text) {
        const u64 value = func_08985DBC(game, text);
        put(game, target, static_cast<u32>(value));
        put(game, target + 4u, static_cast<u32>(value >> 32));
    });
}

// Parses a 64-bit member (converter 08985DC8); `self` and `source` as for the byte member.
GT_FUNCTION(0x08988898u, parse_64bit_member, Void, (Game &game, u32 self, Ptr<Object_08970758_1> source)) {
    parse_member(game, self, source, [&game](u32 target, u32 text) {
        const u64 value = func_08985DC8(game, text);
        put(game, target, static_cast<u32>(value));
        put(game, target + 4u, static_cast<u32>(value >> 32));
    });
}

} // namespace gt::game
