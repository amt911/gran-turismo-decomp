// Structured rewrites of functions from 08A4D79C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A4.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Lays out the text a1 with the printer a0 (a2 passed on, style_word = style, t0 = measure only) and leaves the block's width at
// +0x34 and height at +0x38. Flag 0x100 of +0x58 selects aligned layout, 0x200 multiple lines.
GT_FUNCTION(0x08A4D79Cu, lay_out_text, Void, (Game &game, Ptr<Object_08A4CDD8> printer, Ptr<u8> text, u32 third, u32 style_word, u32 measure_only_word)) {
    const u32 style = style_word & 0xFFu;
    const u32 measure_only = measure_only_word & 0xFFu;
    GT_FRAME(0x30u);
    const u32 saved_colour = printer->colour;
    printer->max_width = 0.0f;
    printer->f38 = 0.0f;
    if (measure_only == 0u) {
        func_08A4CF6C(game, printer);
        func_08A50AB8(game, printer, printer->colour);
    }
    const u32 flags = printer->flags;
    if ((flags & 0x100u) != 0u) {
        u32 lines = 1u;
        float line_count = 1.0f;
        if ((flags & 0x200u) != 0u) {
            lines = 0u;
            line_count = 0.0f;
            if (text != 0u) {
                lines = 1u;
                u32 cursor = text;
                for (s32 character = s8_at(game, cursor++); character != 0; character = s8_at(game, cursor++)) {
                    if (character == '\n') ++lines;
                }
                line_count = static_cast<float>(signed_of(lines));
            }
        }
        const float spacing = printer->line_height + 14.0f;
        const float size = printer->y_scale;
        const u32 layout = u8_at(game, printer + 0x58u);
        const float baseline = size * 11.5f;
        const float line_height = spacing * size;
        const float height = line_height * line_count;
        printer->f38 = height;
        if ((layout & 0xCu) != 0u) {
            const float room = printer->f54 - printer->view_top;
            const u32 vertical = bit_field(layout, 2u, 2u);
            if (vertical == 1u) {
                printer->y_position = baseline + (room - height) * 0.5f;
            } else if (vertical == 2u) {
                printer->y_position = baseline + (room - height);
            }
        } else {
            printer->y_position = baseline;
        }
        if ((layout & 3u) == 0u) {
            printer->f28 = 0.0f;
            print_text_with_optional_value(game, printer, text, third, style, measure_only);
            bits(printer->max_width) = bits(printer->f28);
        } else if ((flags & 0x200u) != 0u) {
            print_text_lines(game, printer, text, third, lines, style, measure_only, line_height);
        } else {
            print_aligned_line(game, printer, text, third, style, measure_only, line_height);
        }
    } else {
        const float old_y = printer->y_position;
        print_text_with_optional_value(game, printer, text, third, style, measure_only);
        if (0.0f < printer->f28) start_new_line(game, printer);
        const float width = printer->high_y - printer->base_y;
        const float advance = printer->y_position - old_y;
        printer->max_width = width;
        printer->f38 = advance;
    }
    if (measure_only == 0u) {
        end_drawing_level(game, printer);
        printer->colour = saved_colour;
    }
}

} // namespace gt::game
