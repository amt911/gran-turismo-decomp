// Functions that share the helpers of this file.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Drops one reference of the string whose characters start at `text`; the shared empty string is left alone.
// False when it was that empty string.
bool release_characters(Game &game, u32 text) {
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    const u32 rep = text - 0xCu;
    if (rep == kEmpty) return false;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, rep);
    return true;
}

// True when the string built from `source` equals the literal; both temporaries (at `copy` and `text`) are released.
bool attribute_is(Game &game, u32 source, u32 literal, u32 copy, u32 text, u32 scratch,
                  u32 length_a_slot, u32 length_b_slot) {
    String_copy(game, copy, source);
    String_from_text(game, text, literal, scratch);
    const u32 a = word(game, copy);
    const u32 b = word(game, text);
    const u32 length_a = word(game, a - 0xCu);
    const u32 length_b = word(game, b - 0xCu);
    put(game, length_a_slot, length_a);
    put(game, length_b_slot, length_b);
    u32 difference = length_a - length_b;
    const u32 compared = gt_libc_memcmp(game, a, b, length_b < length_a ? length_b : length_a);
    if (compared != 0u) difference = compared;
    // The characters read before the comparison are the ones released; `copy` is read again only after a release call.
    const bool called = release_characters(game, b);
    release_characters(game, called ? word(game, copy) : a);
    return difference == 0u;
}

// Reads up to four values into `values`, preset from `defaults`. The first token is dropped; -1 or the fourth value closes
// the lexer, token 0x7D stops and leaves it open.
template <typename Read>
void read_values(Game &game, u32 lexer, u32 token, u32 values, u32 defaults, const Read &read) {
    read_and_store_token(game, lexer, token);
    for (u32 offset = 0u; offset < 16u; offset += 4u) put(game, values + offset, word(game, defaults + offset));
    for (u32 offset = 0u; offset != 16u; offset += 4u) {
        const u32 kind = read_and_store_token(game, lexer, token);
        if (kind == 0xFFFFFFFFu) break;
        if (kind == 0x7Du) return;
        read(values + offset);
    }
    skip_brace_block(game, lexer, 1);
}

// Sets the mode of a colour to -1 and then its four channels.
void set_colour(Game &game, u32 colour, const float (&channel)[4]) {
    put(game, colour + 0x10u, 0xFFFFFFFFu);
    for (u32 index = 0u; index < 4u; ++index) put_float(game, colour + index * 4u, channel[index]);
}

// Copies a parsed colour (channels and mode) into `colour`.
void copy_colour(Game &game, u32 colour, u32 parsed) {
    if (colour == parsed) return;
    Vector4_assign(game, colour, parsed);
    put(game, colour + 0x10u, word(game, parsed + 0x10u));
}

} // namespace

// Reads one colour attribute of a style (self+4 its name, self+0xC the colour {r, g, b, a, mode +0x10}) from `lexer`:
// four integers (0..255, scaled by 1/255), four floats, a named colour (token 0x102) or a palette index (token 0x101),
// chosen by the name. The lexer is closed afterwards, except when token 0x7D ended a list of values.
GT_FUNCTION(0x08A0B264u, Class_08CCE190_read_colour_attribute, Void, (Game &game, Ptr<Object_08A0B264> self, Ptr<Object_08970758_1> lexer)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(u32, local_38, 0x38u);
    GT_LOCAL(u32, local_3C, 0x3Cu);
    constexpr u32 kEmptyText = &g_empty_string_table;
    GT_LOCAL(u32, token, 0x40u);
    const u32 values = frame.at(0x44u);
    if (attribute_is(game, self + 4u, text_08CA924C, frame.at(0x34u), frame.at(0x20u), frame.at(0x10u), address_of(local_3C), address_of(local_38))) {
        token = kEmptyText;
        read_values(game, lexer, address_of(token), values, data_08C8DF1C, [&](u32 slot) {
            put(game, slot, func_08B77BFC(game, token));
        });
        float channel[4];
        for (u32 index = 0u; index < 4u; ++index) {
            const s32 value = s32_at(game, values + index * 4u);
            const float level = value < 0 ? 0.0f : (value < 0x100 ? static_cast<float>(value) : 255.0f);
            channel[index] = level / 255.0f;
        }
        set_colour(game, self->colour, channel);
        release_characters(game, token);
        return;
    }
    if (attribute_is(game, self + 4u, text_08CA9254, frame.at(0x30u), frame.at(0x1Cu), frame.at(0xCu), address_of(local_38), address_of(local_3C))) {
        token = kEmptyText;
        read_values(game, lexer, address_of(token), values, data_08C8DF0C, [&](u32 slot) {
            const u64 parsed = func_08B77BF4(game, token);
            put_float(game, slot, double_to_float(game, static_cast<u32>(parsed), static_cast<u32>(parsed >> 32)));
        });
        float channel[4];
        for (u32 index = 0u; index < 4u; ++index) channel[index] = float_at(game, values + index * 4u);
        set_colour(game, self->colour, channel);
        release_characters(game, token);
        return;
    }
    if (attribute_is(game, self + 4u, text_08CA925C, frame.at(0x2Cu), frame.at(0x18u), frame.at(8u), address_of(local_3C), address_of(local_38))) {
        token = kEmptyText;
        read_and_store_token(game, lexer, pointer_cast<Object_089868A8_1>(&token));
        if (read_and_store_token(game, lexer, pointer_cast<Object_089868A8_1>(&token)) == 0x102u) {
            const Ptr<Object_08A0B264_colour> colour = self->colour;
            GT_LOCAL(Object_08A0B050, parsed, 0x80u);
            construct_from_key(game, &parsed, address_of(token));
            copy_colour(game, colour, address_of(parsed));
        }
        skip_brace_block(game, lexer, 1);
        release_characters(game, token);
        return;
    }
    if (attribute_is(game, self + 4u, text_08CA9268, frame.at(0x28u), frame.at(0x14u), frame.at(4u), address_of(local_38), address_of(local_3C))) {
        token = kEmptyText;
        read_and_store_token(game, lexer, pointer_cast<Object_089868A8_1>(&token));
        if (read_and_store_token(game, lexer, pointer_cast<Object_089868A8_1>(&token)) == 0x101u) {
            const Ptr<Object_08A0B264_colour> colour = self->colour;
            const u32 index = func_08B77BFC(game, token);
            GT_LOCAL(u32, name, 0x24u);
            construct_name_from_key(game, &name, index);
            GT_LOCAL(Object_08A0B050, parsed, 0x60u);
            construct_from_key(game, &parsed, address_of(name));
            copy_colour(game, colour, address_of(parsed));
            release_characters(game, name);
        }
        skip_brace_block(game, lexer, 1);
        release_characters(game, token);
    }
}

} // namespace gt::game
