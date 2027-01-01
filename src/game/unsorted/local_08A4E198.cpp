// Functions that share the helpers of this file.
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Saves a glyph pair (word and halfword) in the frame at 0x30 and copies it into the record that is emitted.
void spill_glyph(Game &game, u32 scratch, u64 glyph, u32 record, bool aligned) {
    const u32 low = static_cast<u32>(glyph);
    const u32 high = static_cast<u32>(glyph >> 32);
    put(game, scratch, low);
    put16(game, scratch + 4u, high);
    if (aligned) put(game, record, low); else put_unaligned(game, record, low);
    put16(game, record + 4u, high);
}

} // namespace

// Lays out the text at `text` with the markup of '%' and '#' (B, C, [C...], [, doubled marker), emitting each glyph into the
// layout of `self` (+0x20). Returns the number of bytes consumed, or -1 when a glyph cannot be emitted.
GT_FUNCTION(0x08A4E198u, layout_marked_up_text, Word, (Game &game, Ptr<Object_08A4DFB4> self, u32 text)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08A4DF6C_1, local_0, 0u);
    GT_LOCAL(Object_08A4EE1C_1, local_8, 8u);
    GT_LOCAL(Object_08A4EE1C_1, local_E, 0xEu);
    GT_LOCAL(Object_08A4EE1C_1, local_14, 0x14u);
    GT_LOCAL(Object_08A4EE1C_1, local_1A, 0x1Au);
    const u32 cursor = frame.at(0x20u);
    GT_LOCAL(Object_08A4DF6C_1, length, 4u);
    const u32 scratch = frame.at(0x30u);
    put(game, cursor, text);

    u32 current = read_code_point_with_length(game, cursor, &local_0);
    u32 position = local_0.position;
    const auto layout = [&] { return u32(self->layout); };
    const auto flag = [&] { return u32(self->f24); };
    const auto read_code = [&] { return read_code_point_with_length(game, cursor, &length); };
    const auto set_colour = [&] {
        update_and_draw_sprites(game, layout(), 0u, flag());
        const u32 value = parse_hex_word(game, self, cursor);
        if (flag() != 0u) put(game, layout() + 0x3Cu, value);
    };

    while (current != 0u) {
        u32 next = read_code();
        position += length.position;
        put(game, layout() + 0x70u, next);

        if (current != 0x25u && current != 0x23u) {
            // An ordinary character.
            const Ptr<Object_08A4F3CC> owner = layout();
            const u64 glyph = convert_character_code(game, current);
            spill_glyph(game, scratch, glyph, address_of(local_14), true);
            if (layout_character_or_ellipsis(game, owner, &local_14, flag()) != 0u) return 0xFFFFFFFFu;
        } else if (next == 0x42u) {  // 'B'
            const u64 glyph = parse_three_digits(game, self, cursor);
            spill_glyph(game, scratch, glyph, address_of(local_1A), false);
            next = read_code();
            put(game, layout() + 0x70u, next);
            position += length.position;
            if (layout_character_or_ellipsis(game, layout(), &local_1A, flag()) != 0u) return 0xFFFFFFFFu;
        } else if (next == 0x43u) {  // 'C'
            set_colour();
            next = read_code();
            position += length.position;
            put(game, layout() + 0x70u, next);
        } else if (next == 0x5Bu) {  // '['
            const Ptr<u8> bracket = word(game, cursor);
            if (*bracket == 0x43u) {
                put(game, cursor, bracket + 1u);
                set_colour();
                put(game, cursor, word(game, cursor) + 1u);
                next = read_code();
                position += 2u + length.position;
                put(game, layout() + 0x70u, next);
            } else {
                const u64 glyph = parse_three_digits(game, self, cursor);
                spill_glyph(game, scratch, glyph, address_of(local_1A), false);
                const u32 plus_one = position + 1u;
                put(game, cursor, word(game, cursor) + 1u);
                next = read_code();
                put(game, layout() + 0x70u, next);
                position = plus_one + length.position;
                if (layout_character_or_ellipsis(game, layout(), &local_1A, flag()) != 0u) return 0xFFFFFFFFu;
            }
        } else if (next == 0x25u) {  // "%%" / "#%"
            next = read_code();
            put(game, layout() + 0x70u, next);
            position += length.position;
            const Ptr<Object_08A4F3CC> owner = layout();
            const u64 glyph = convert_character_code(game, current);
            spill_glyph(game, scratch, glyph, address_of(local_E), false);
            if (layout_character_or_ellipsis(game, owner, &local_E, flag()) != 0u) return 0xFFFFFFFFu;
        } else {
            // The marker is an ordinary character; the next one is handled by the loop.
            const Ptr<Object_08A4F3CC> owner = layout();
            const u64 glyph = convert_character_code(game, current);
            spill_glyph(game, scratch, glyph, address_of(local_8), true);
            if (layout_character_or_ellipsis(game, owner, &local_8, flag()) != 0u) return 0xFFFFFFFFu;
        }

        local_0.position = length.position;
        current = next;
    }
    put(game, layout() + 0x70u, 0u);
    return position;
}

} // namespace gt::game
