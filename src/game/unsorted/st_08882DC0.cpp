// Structured rewrites of functions from 08882DC0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08882DC0 {

using namespace gt::game::structured;

// Destructor of the object at self (a0): first calls 0x08882854(word(self+0xC), word(self+8)), then, when the object
// at self+0x10 is set, calls its vtable slot 0 with (object, word(self+0xC)); clears self+0xC and self+0x10 and stores
// the base vtable 0x08CBF428 at self. Leaves v0 = 0x08CBF428.
void func_08882DC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, self + 0xCu);
    const u32 second = word(rt, self + 8u);
    call(rt, ctx, 0x08882854u, {first, second});
    put(rt, self, 0x08CC1460u);
    const u32 object = word(rt, self + 0x10u);
    if (object != 0u) {
        const u32 table = word(rt, object);
        call_pointer(rt, ctx, word(rt, table), {object, word(rt, self + 0xCu)});
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
    }
    put(rt, self, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
}

// Builds a 0x13 record in the frame with a 64-bit tick count (low, high) and the millisecond duration (milliseconds /
// 1000.0f), passes it to 0x088D9C70(self+4, low, high, milliseconds, extra), converts the ticks to seconds through
// 0x08B6EF68 (halving first when 0x08B6EE4C says they are not positive) and posts it to 0x088936A4(word(self+0x18)).
void func_0888B980(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 low = argument(ctx, 1);
    const u32 high = argument(ctx, 2);
    const s32 milliseconds = signed_of(argument(ctx, 3));
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0xB0u);
    const float length = static_cast<float>(milliseconds) / 1000.0f;
    const u32 source = word(rt, self + 4u);
    put(rt, frame.at(0x10u), extra);
    put(rt, frame.at(0xCu), high);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0u), 0x13u);
    put_float(rt, frame.at(0x14u), length);
    const GuestResult count = call_full(rt, ctx, 0x088D9C70u, {source, low, high, static_cast<u32>(milliseconds), extra});
    float ticks;
    if (static_cast<s32>(call(rt, ctx, 0x08B6EE4Cu, {count.v0, count.v1, 0u, 0u})) > 0) {
        ticks = call_float(rt, ctx, 0x08B6EF68u, {count.v0, count.v1});
    } else {
        const u32 half_low = count.v0 >> 1 | count.v1 << 31;
        const u32 half_high = count.v1 >> 1;
        ticks = call_float(rt, ctx, 0x08B6EF68u, {half_low, half_high}) * 2.0f;
    }
    const float seconds = ticks / 1000.0f;
    const u32 sink = word(rt, self + 0x18u);
    put_float(rt, frame.at(0x18u), seconds);
    call(rt, ctx, 0x088936A4u, {sink, frame.at(0u)});
}

// Validates a replay header (a0 = record, or 0; big-endian words, magic "RPLY"): 1 when its stored values match the
// ones the game computes now, 0 otherwise or for a null record.
void func_0888FC28(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    if (record == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 stored_key = word(rt, record + 0xD8u);
    const u32 value_98 = call(rt, ctx, 0x088D4800u);
    const u32 value_9C = call(rt, ctx, 0x0888F390u);
    const u32 value_A8 = call(rt, ctx, 0x08894020u);
    const u32 value_B8 = call(rt, ctx, 0x088A1978u);
    const u32 value_C0 = call(rt, ctx, 0x088A6C78u);
    const u32 value_C4 = call(rt, ctx, 0x088A1954u);
    const u32 value_E4 = call(rt, ctx, 0x088D06A4u);
    const u32 value_C8 = call(rt, ctx, 0x08898874u, {__builtin_bswap32(stored_key)});
    const u32 value_D0 = call(rt, ctx, 0x088975C8u);
    const u32 value_D4 = call(rt, ctx, 0x08898230u);
    put(rt, frame.at(4u), value_D0);
    put(rt, frame.at(0u), value_D4);
    const auto field = [&](u32 offset) { return __builtin_bswap32(word(rt, record + offset)); };
    u32 valid = 0u;
    if (field(0u) == 0x52504C59u && call(rt, ctx, 0x0888FC14u, {record, 0u}) != 0u &&
        signed_of(call(rt, ctx, 0x088A364Cu, {record, 0u})) >= signed_of(field(0x10u)) &&
        value_98 == field(0x98u) && value_9C == field(0x9Cu) && value_A8 == field(0xA8u) &&
        value_B8 == field(0xB8u) && value_C0 == field(0xC0u) && value_C4 == field(0xC4u)) {
        const u32 optional = field(0xE4u);
        if ((optional == 0u || value_E4 == optional) && value_C8 == field(0xC8u) && value_D0 == field(0xD0u) &&
            value_D4 == field(0xD4u)) {
            valid = 1u;
        }
    }
    give(ctx, valid);
}

// Draws the widget at self+0xB84 (self = a0) with the graphics context (a1): clips to a centred box at the top of the
// viewport, lets the widget draw itself through virtual slot 0, restores the state and draws the box edges.
// Leaves v0 = 0 when the widget is missing.
void func_0889973C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 graphics = argument(ctx, 1);
    if (word(rt, self + 0xB84u) == 0u) {
        give(ctx, 0u);
        return;
    }
    GuestFrame frame(ctx, 0xE0u);
    const u32 viewport = frame.at(0u);
    const u32 saved_matrix = frame.at(0x10u);
    const u32 matrix = frame.at(0x50u);
    const u32 first_state = call(rt, ctx, 0x08AF2924u, {graphics});
    const u32 second_state = call(rt, ctx, 0x08AF2834u, {graphics});
    const u32 third_state = call(rt, ctx, 0x08AF2840u, {graphics});
    put(rt, frame.at(0x90u), third_state);
    call(rt, ctx, 0x08AF284Cu, {graphics, 0u});
    call(rt, ctx, 0x08AF2858u, {graphics, 0u});
    call(rt, ctx, 0x08B56A00u, {1u});
    call(rt, ctx, 0x08B567F4u, {matrix});
    float scale = float_at(rt, matrix) * float_of(0x3FE38E39u);  // 16 / 9
    scale = scale / float_at(rt, matrix + 0x14u);
    const float margin_ratio = float_of(0x3DF5C28Fu);  // 0.12
    scale = scale * float_of(0x3EB33333u);             // 0.35
    call(rt, ctx, 0x08B551D0u, {viewport, viewport + 4u, viewport + 8u, viewport + 0xCu});
    const float full_width = static_cast<float>(s32_at(rt, viewport + 8u));
    const float full_height = static_cast<float>(s32_at(rt, viewport + 0xCu));
    const u32 x = word(rt, viewport), y = word(rt, viewport + 4u);
    const u32 width = x + static_cast<u32>(gt::trunc_word(psp_mul(scale, full_width)));
    u32 left = x + static_cast<u32>(gt::trunc_word(psp_mul(scale * -0.5f + 0.5f, full_width)));
    const u32 height = y + static_cast<u32>(gt::trunc_word(psp_mul(full_height, margin_ratio)));
    const u32 top = y;
    give(ctx, 0u);
    call(rt, ctx, 0x08B58A54u, {left, top, width, height});
    call(rt, ctx, 0x08B58978u, {left, top, width, height});
    u32 bottom = top + height;
    const u32 right = left + width;
    call(rt, ctx, 0x08B562E0u, {}, {psp_mul(margin_ratio / scale, 2.5f), 2.5f, 1.0f});
    call(rt, ctx, 0x08B540E0u, {}, {float_of(0x3DAC0831u)});  // 0.084
    call(rt, ctx, 0x08B56A00u, {0u});
    call(rt, ctx, 0x08B587F8u, {1u});
    call(rt, ctx, 0x08B567F4u, {saved_matrix});
    call(rt, ctx, 0x08B56510u);
    call(rt, ctx, 0x08B562E0u, {}, {1.0f, 1.0f, -1.0f});
    call(rt, ctx, 0x08B566BCu, {saved_matrix});
    call(rt, ctx, 0x08AF2930u, {graphics, 2u});
    call(rt, ctx, 0x08B58218u, {4u});
    const u32 widget = word(rt, self + 0xB84u);
    call_virtual(rt, ctx, widget, 0u, {widget, graphics});
    call(rt, ctx, 0x08B587F8u, {0u});
    call(rt, ctx, 0x08B58874u, {0x70u});
    call(rt, ctx, 0x08B58A74u, {1u});
    call(rt, ctx, 0x08B581BCu, {}, {0.0f});
    call(rt, ctx, 0x08B58218u, {4u});
    call(rt, ctx, 0x08B581BCu, {}, {1.0f});
    call(rt, ctx, 0x08B540E0u, {}, {1.0f});
    call(rt, ctx, 0x08B58A54u,
         {word(rt, viewport), word(rt, viewport + 4u), word(rt, viewport + 8u), word(rt, viewport + 0xCu)});
    call(rt, ctx, 0x08B58978u,
         {word(rt, viewport), word(rt, viewport + 4u), word(rt, viewport + 8u), word(rt, viewport + 0xCu)});
    call(rt, ctx, 0x08AFBF3Cu);
    call(rt, ctx, 0x08B54FB8u, {2u});
    call(rt, ctx, 0x08B5A838u, {}, {0.0f, 0.0f, 0.0f, 1.0f});
    call(rt, ctx, 0x08B5547Cu, {left, bottom, left, top});
    call(rt, ctx, 0x08B5547Cu, {right - 1u, bottom, right - 1u, top});
    bottom -= 1u;
    call(rt, ctx, 0x08B5547Cu, {left, bottom, right, bottom});
    call(rt, ctx, 0x08AF2930u, {graphics, first_state});
    call(rt, ctx, 0x08AF284Cu, {graphics, second_state});
    call(rt, ctx, 0x08AF2858u, {graphics, word(rt, frame.at(0x90u))});
    call(rt, ctx, 0x08AF2864u, {graphics});
}

// Calls 0x088FACE8 on the object at self+0x1C with the rectangle at self+0 and the pair at self+0x10 / 0x14; when
// that second word is negative, 0x088FAB84 first computes the pair from the centre of the rectangle.
void func_088AB5D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), first = argument(ctx, 1), second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x70u);
    u32 flags = word(rt, self + 0x10u);
    u32 count = word(rt, self + 0x14u);
    const u32 object = word(rt, self + 0x1Cu);
    if (signed_of(count) < 0) {
        const float sum_x = float_at(rt, self) + float_at(rt, self + 8u);
        const float sum_y = float_at(rt, self + 4u) + float_at(rt, self + 0xCu);
        const float raised = float_at(rt, self + 0x18u) + 1.0f;
        put(rt, frame.at(0x48u), 0xFFFFFFFFu);
        put_float(rt, frame.at(8u), sum_x * 0.5f);
        put_float(rt, frame.at(0xCu), raised);
        put_float(rt, frame.at(0x10u), sum_y * 0.5f);
        put(rt, frame.at(0x44u), 0u);
        const u32 found = call(rt, ctx, 0x088FAB84u,
                               {object, frame.at(0x14u), frame.at(8u), argument(ctx, 3), flags, count});
        if (found == 0u) return;
        count = word(rt, frame.at(0x48u));
        flags = word(rt, frame.at(0x44u));
        give(ctx, 0u);
    }
    const float height = float_at(rt, self + 0xCu);
    const float x = float_at(rt, self);
    const float y = float_at(rt, self + 4u);
    const float width = float_at(rt, self + 8u);
    put(rt, frame.at(4u), count);
    put(rt, frame.at(0u), flags);
    call(rt, ctx, 0x088FACE8u, {object, frame.at(0u), first, second, flags, count}, {x, y, width, height});
}

// Advances the object's position (+4) to `value` (f12): the velocity at +0x34, scaled by the fraction of the way from
// the old position to the end at +0x18, is added to the point at +0x10. Ends in 0x088AB798(self, self+4, 1).
void func_088AC5AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 member = self + 0x2Cu;
        const float start = float_at(rt, self + 4u);
        const float span = float_at(rt, self + 0x18u) - start;
        float fraction = 0.0f;
        if (span != 0.0f) fraction = (value - start) / span;
        put_float(rt, self + 4u, value);
        call(rt, ctx, 0x08B4A560u, {member}, {fraction});
        const float x = psp_mul(fraction, float_at(rt, self + 0x34u));
        const float y = psp_mul(fraction, float_at(rt, self + 0x38u));
        put_float(rt, self + 0x34u, x);
        put_float(rt, self + 0x38u, y);
        call(rt, ctx, 0x08B4AC0Cu, {self + 8u, self + 8u, member});
        const float moved_x = float_at(rt, self + 0x10u) + float_at(rt, self + 0x34u);
        const float moved_y = float_at(rt, self + 0x14u) + float_at(rt, self + 0x38u);
        put_float(rt, self + 0x10u, moved_x);
        put_float(rt, self + 0x14u, moved_y);
    }
    tail_call(ctx, 0x088AB798u, {self, self + 4u, 1u});
}

} // namespace st_08882DC0
} // namespace gt::game

GT_DECOMP(0x08882DC0u, gt::game::st_08882DC0::func_08882DC0, gt::ReturnKind::Word);
GT_DECOMP(0x0888B980u, gt::game::st_08882DC0::func_0888B980, gt::ReturnKind::Word);
GT_DECOMP(0x0888FC28u, gt::game::st_08882DC0::func_0888FC28, gt::ReturnKind::Word);
GT_DECOMP(0x0889973Cu, gt::game::st_08882DC0::func_0889973C, gt::ReturnKind::Word);
GT_DECOMP(0x088AB5D0u, gt::game::st_08882DC0::func_088AB5D0, gt::ReturnKind::Word);
GT_DECOMP(0x088AC5ACu, gt::game::st_08882DC0::func_088AC5AC, gt::ReturnKind::Word);
