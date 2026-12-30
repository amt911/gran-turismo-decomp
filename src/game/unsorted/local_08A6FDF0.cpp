// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct EscapeStrings {
    u32 quote;           // the quote written before and after (and passed to the scan call)
    u32 escapes[7];      // in jump-table order for the characters 7, 8, 9, 10, 11, 12, 13
    u32 hex_format;      // format for any other character
};

u32 escape_string(Game &game, u32 out, u32 object, const EscapeStrings &strings) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u8, local_8, 8u);
    call_virtual(game, object, 0xCu, {address_of(local_4), object});
    u32 text = local_4;
    String_from_text(game, out, strings.quote, frame.at(1));
    u32 c = u8_at(game, text);
    while (c != 0u) {
        const s32 ch = static_cast<s32>(static_cast<u32>(static_cast<s8>(c)));
        const u32 control = static_cast<u32>(ch) - 7u;
        if (control < 7u) {
            String_append_text(game, out, strings.escapes[control], 2u);
        } else if (static_cast<u32>(ch) - 0x20u < 0x5Fu) {
            const u32 data = word(game, out);
            const u32 grown = word(game, data - 0xCu) + 1u;
            if (word(game, data - 8u) < grown || static_cast<s32>(word(game, data - 4u)) > 0) reserve_byte_string_capacity(game, out, grown);
            const u32 current = word(game, out);
            put8(game, current + word(game, current - 0xCu), static_cast<u32>(ch));
            const u32 base = word(game, out);
            put(game, base - 4u, 0u);
            put(game, base - 0xCu, grown);
            put8(game, base + grown, 0u);
        } else {
            gt_libc_snprintf(game, address_of(local_8), 10u, strings.hex_format, static_cast<u32>(ch));
            const u32 length = gt_libc_strlen(game, address_of(local_8));
            String_append_text(game, out, &local_8, length);
        }
        ++text;
        c = u8_at(game, text);
    }
    String_append_text(game, out, strings.quote, 1u);
    const u32 data = local_4;
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 refs = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (!(static_cast<s32>(refs) > 0)) String_free_block(game, header);
        return out;
    }
    return out;
}

} // namespace

GT_FUNCTION(0x08A6FDF0u, hString_escape_string, Word, (Game &game, Ptr<hString> out, u32 object)) {
    return escape_string(game, out, object, {data_string_escape_table, {text_08CB08C0, text_08CB08C4, text_08CB08D4, text_08CB08CC, text_08CB08D8, text_08CB08C8, text_08CB08D0}, text_08CB08DC});
}

} // namespace gt::game
