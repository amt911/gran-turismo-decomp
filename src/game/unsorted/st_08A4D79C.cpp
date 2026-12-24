// Structured rewrites of functions from 08A4D79C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A4D79C {

using namespace gt::game::structured;

// Lays out the text a1 with the printer a0 (a2 passed on, a3 = style, t0 = measure only) and leaves the block's width at
// +0x34 and height at +0x38. Flag 0x100 of +0x58 selects aligned layout, 0x200 multiple lines.
void func_08A4D79C(Runtime &rt, AllegrexContext &ctx) {
    const u32 printer = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 style = argument(ctx, 3) & 0xFFu;
    const u32 measure_only = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const u32 saved_colour = word(rt, printer + 0x3Cu);
    put(rt, printer + 0x34u, 0u);
    put(rt, printer + 0x38u, 0u);
    if (measure_only == 0u) {
        call(rt, ctx, 0x08A4CF6Cu, {printer});
        call(rt, ctx, 0x08A50AB8u, {printer, word(rt, printer + 0x3Cu)});
    }
    const u32 flags = word(rt, printer + 0x58u);
    if ((flags & 0x100u) != 0u) {
        u32 lines = 1u;
        float line_count = 1.0f;
        if ((flags & 0x200u) != 0u) {
            lines = 0u;
            line_count = 0.0f;
            if (text != 0u) {
                lines = 1u;
                u32 cursor = text;
                for (s32 character = s8_at(rt, cursor++); character != 0; character = s8_at(rt, cursor++)) {
                    if (character == '\n') ++lines;
                }
                line_count = static_cast<float>(signed_of(lines));
            }
        }
        const float spacing = float_at(rt, printer + 0x68u) + 14.0f;
        const float size = float_at(rt, printer + 0x24u);
        const u32 layout = u8_at(rt, printer + 0x58u);
        const float baseline = size * 11.5f;
        const float line_height = spacing * size;
        const float height = line_height * line_count;
        put_float(rt, printer + 0x38u, height);
        if ((layout & 0xCu) != 0u) {
            const float room = float_at(rt, printer + 0x54u) - float_at(rt, printer + 0x4Cu);
            const u32 vertical = bit_field(layout, 2u, 2u);
            if (vertical == 1u) {
                put_float(rt, printer + 0x2Cu, baseline + (room - height) * 0.5f);
            } else if (vertical == 2u) {
                put_float(rt, printer + 0x2Cu, baseline + (room - height));
            }
        } else {
            put_float(rt, printer + 0x2Cu, baseline);
        }
        if ((layout & 3u) == 0u) {
            put(rt, printer + 0x28u, 0u);
            call(rt, ctx, 0x08A4CFCCu, {printer, text, third, style, measure_only}, {line_height});
            put(rt, printer + 0x34u, word(rt, printer + 0x28u));
        } else if ((flags & 0x200u) != 0u) {
            call(rt, ctx, 0x08A4D0E8u, {printer, text, third, lines, style, measure_only}, {line_height});
        } else {
            call(rt, ctx, 0x08A4CFECu, {printer, text, third, style, measure_only}, {line_height});
        }
    } else {
        const float old_y = float_at(rt, printer + 0x2Cu);
        call(rt, ctx, 0x08A4CFCCu, {printer, text, third, style, measure_only});
        if (0.0f < float_at(rt, printer + 0x28u)) call(rt, ctx, 0x08A4D764u, {printer});
        const float width = float_at(rt, printer + 0x50u) - float_at(rt, printer + 0x48u);
        const float advance = float_at(rt, printer + 0x2Cu) - old_y;
        put_float(rt, printer + 0x34u, width);
        put_float(rt, printer + 0x38u, advance);
    }
    if (measure_only == 0u) {
        call(rt, ctx, 0x08A4CF7Cu, {printer});
        put(rt, printer + 0x3Cu, saved_colour);
    }
}

} // namespace st_08A4D79C
} // namespace gt::game

GT_DECOMP(0x08A4D79Cu, gt::game::st_08A4D79C::func_08A4D79C, gt::ReturnKind::Void);
