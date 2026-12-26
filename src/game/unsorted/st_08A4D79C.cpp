// Structured rewrites of functions from 08A4D79C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Lays out the text a1 with the printer a0 (a2 passed on, a3 = style, t0 = measure only) and leaves the block's width at
// +0x34 and height at +0x38. Flag 0x100 of +0x58 selects aligned layout, 0x200 multiple lines.
GT_FUNCTION(0x08A4D79Cu, func_08A4D79C, Void, (Game &game, u32 printer, u32 text, u32 third, u32 a3, u32 a4)) {
    const u32 style = a3 & 0xFFu;
    const u32 measure_only = a4 & 0xFFu;
    Frame frame(game, 0x30u);
    const u32 saved_colour = word(game, printer + 0x3Cu);
    put(game, printer + 0x34u, 0u);
    put(game, printer + 0x38u, 0u);
    if (measure_only == 0u) {
        func_08A4CF6C(game, printer);
        func_08A50AB8(game, printer, word(game, printer + 0x3Cu));
    }
    const u32 flags = word(game, printer + 0x58u);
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
        const float spacing = float_at(game, printer + 0x68u) + 14.0f;
        const float size = float_at(game, printer + 0x24u);
        const u32 layout = u8_at(game, printer + 0x58u);
        const float baseline = size * 11.5f;
        const float line_height = spacing * size;
        const float height = line_height * line_count;
        put_float(game, printer + 0x38u, height);
        if ((layout & 0xCu) != 0u) {
            const float room = float_at(game, printer + 0x54u) - float_at(game, printer + 0x4Cu);
            const u32 vertical = bit_field(layout, 2u, 2u);
            if (vertical == 1u) {
                put_float(game, printer + 0x2Cu, baseline + (room - height) * 0.5f);
            } else if (vertical == 2u) {
                put_float(game, printer + 0x2Cu, baseline + (room - height));
            }
        } else {
            put_float(game, printer + 0x2Cu, baseline);
        }
        if ((layout & 3u) == 0u) {
            put(game, printer + 0x28u, 0u);
            func_08A4CFCC(game, printer, text, third, style, measure_only);
            put(game, printer + 0x34u, word(game, printer + 0x28u));
        } else if ((flags & 0x200u) != 0u) {
            func_08A4D0E8(game, printer, text, third, lines, style, measure_only, line_height);
        } else {
            func_08A4CFEC(game, printer, text, third, style, measure_only, line_height);
        }
    } else {
        const float old_y = float_at(game, printer + 0x2Cu);
        func_08A4CFCC(game, printer, text, third, style, measure_only);
        if (0.0f < float_at(game, printer + 0x28u)) func_08A4D764(game, printer);
        const float width = float_at(game, printer + 0x50u) - float_at(game, printer + 0x48u);
        const float advance = float_at(game, printer + 0x2Cu) - old_y;
        put_float(game, printer + 0x34u, width);
        put_float(game, printer + 0x38u, advance);
    }
    if (measure_only == 0u) {
        func_08A4CF7C(game, printer);
        put(game, printer + 0x3Cu, saved_colour);
    }
}

} // namespace gt::game
