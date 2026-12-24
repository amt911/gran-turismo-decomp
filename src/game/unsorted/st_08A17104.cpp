// Structured rewrites of functions from 08A17104 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A17104 {

using namespace gt::game::structured;

// Lays out the rectangle of self from the attributes of obj: six callees fill frame slots (two float pairs, four integers,
// two floats, four flag bytes), ex/ey are computed from the self bounds, x/w and y/h are chosen by the flag bytes, and
// 0x08A17014(self, obj, x, y, w, h) is called with f12..f15; its result is returned.
void func_08A17104(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 obj = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    Saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {31u, 0x38u}});
    call(rt, ctx, 0x0896A35Cu, {obj, frame.at(4u), frame.at(8u), 0u, 0u});
    call(rt, ctx, 0x0896B7ACu, {obj, frame.at(0xCu), frame.at(0x10u)});
    call(rt, ctx, 0x08966B20u, {obj, frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u)});
    const auto integer = [&](u32 offset) { return s32_at(rt, frame.at(offset)); };
    const auto as_float = [](s32 value) { return static_cast<float>(value); };
    const float x0 = float_at(rt, self), x1 = float_at(rt, self + 4u);
    const float y0 = float_at(rt, self + 8u), y1 = float_at(rt, self + 0xCu);
    const float ex = (x1 - x0) - ((as_float(integer(0x14u)) + float_at(rt, frame.at(0xCu))) + as_float(integer(0x18u)));
    const float ey = (y1 - y0) - ((as_float(integer(0x1Cu)) + float_at(rt, frame.at(0x10u))) + as_float(integer(0x20u)));
    call(rt, ctx, 0x08967380u, {obj, frame.at(0x24u), frame.at(0x28u)});
    call(rt, ctx, 0x0896726Cu, {obj, frame.at(0u), frame.at(1u)});
    call(rt, ctx, 0x089672C8u, {obj, frame.at(2u), frame.at(3u)});
    call(rt, ctx, 0x089670A0u, {obj});
    const u32 b0 = u8_at(rt, frame.at(0u)), b1 = u8_at(rt, frame.at(1u));
    const u32 b2 = u8_at(rt, frame.at(2u)), b3 = u8_at(rt, frame.at(3u));
    float x, y, w, h;
    if (b0 != 0u) {
        if (b2 != 0u) {
            const float lo = float_at(rt, self), hi = float_at(rt, self + 4u);
            const s32 total = signed_of(word(rt, frame.at(0x14u)) + word(rt, frame.at(0x18u)));
            w = (hi - lo) - as_float(total);
            x = lo + as_float(integer(0x14u));
            put_float(rt, frame.at(0xCu), w);
            put_float(rt, frame.at(4u), x);
        } else {
            const float step = psp_mul(ex, float_at(rt, frame.at(0x24u)));
            x = (float_at(rt, self) + step) + as_float(integer(0x14u));
            w = float_at(rt, frame.at(0xCu));
            put_float(rt, frame.at(4u), x);
        }
    } else if (0.0f < ex) {
        float position = float_at(rt, frame.at(4u));
        const float floor_x = float_at(rt, self) + as_float(integer(0x14u));
        w = float_at(rt, frame.at(0xCu));
        if (position < floor_x) {
            position = floor_x;
            put_float(rt, frame.at(4u), position);
        } else {
            const float ceiling_x = (float_at(rt, self + 4u) - as_float(integer(0x18u))) - w;
            if (ceiling_x < position) {
                position = ceiling_x;
                put_float(rt, frame.at(4u), position);
            }
        }
        x = position;
    } else {
        x = float_at(rt, self) + as_float(integer(0x14u));
        w = float_at(rt, frame.at(0xCu));
        put_float(rt, frame.at(4u), x);
    }
    if (b1 != 0u) {
        if (b3 != 0u) {
            const float lo = float_at(rt, self + 8u), hi = float_at(rt, self + 0xCu);
            const s32 total = signed_of(word(rt, frame.at(0x1Cu)) + word(rt, frame.at(0x20u)));
            h = (hi - lo) - as_float(total);
            y = lo + as_float(integer(0x1Cu));
            put_float(rt, frame.at(0x10u), h);
            put_float(rt, frame.at(8u), y);
        } else {
            const float step = psp_mul(ey, float_at(rt, frame.at(0x28u)));
            y = (float_at(rt, self + 8u) + step) + as_float(integer(0x1Cu));
            h = float_at(rt, frame.at(0x10u));
            put_float(rt, frame.at(8u), y);
        }
    } else if (0.0f < ey) {
        float position = float_at(rt, frame.at(8u));
        const float floor_y = float_at(rt, self + 8u) + as_float(integer(0x1Cu));
        h = float_at(rt, frame.at(0x10u));
        if (position < floor_y) {
            position = floor_y;
            put_float(rt, frame.at(8u), position);
        } else {
            const float ceiling_y = (float_at(rt, self + 0xCu) - as_float(integer(0x20u))) - h;
            if (ceiling_y < position) {
                position = ceiling_y;
                put_float(rt, frame.at(8u), position);
            }
        }
        y = position;
    } else {
        y = float_at(rt, self + 8u) + as_float(integer(0x1Cu));
        h = float_at(rt, frame.at(0x10u));
        put_float(rt, frame.at(8u), y);
    }
    call(rt, ctx, 0x08A17014u, {self, obj}, {x, y, w, h});
}

// Fills the request inside the object (a0, at +8) from a kind (a1), a record of names and values (a2), eight settings
// (a3) and a word (t0), starts it and waits. Returns its status, or for kind 8 the count it stores at +0x608.
void func_08A1D07C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 record = argument(ctx, 2);
    const u32 settings = argument(ctx, 3);
    const u32 field_60 = argument(ctx, 4);
    const u32 request = object + 8u;
    GuestFrame frame(ctx, 0xE0u);
    Saved(rt, ctx, frame, {{16u, 0xB0u}, {17u, 0xB4u}, {18u, 0xB8u}, {19u, 0xBCu}, {20u, 0xC0u}, {21u, 0xC4u}, {22u, 0xC8u},
                           {23u, 0xCCu}, {30u, 0xD0u}, {31u, 0xD4u}});

    const u32 first_name = word(rt, record);
    const u32 second_name = word(rt, record + 4u);
    put(rt, frame.at(0x90u), first_name);
    put(rt, frame.at(0x94u), second_name);
    put(rt, frame.at(0xA0u), kind);
    const u32 third_name = word(rt, record + 8u);
    for (u32 offset = 0u; offset <= 0x10u; offset += 4u) put(rt, frame.at(offset), 0u);
    const u32 byte_value = word(rt, record + 0x18u);
    const u32 extra = word(rt, record + 0x20u);
    const u32 long_text = word(rt, record + 0x14u);
    put(rt, frame.at(0x9Cu), byte_value);
    put(rt, frame.at(0x98u), long_text);
    const u32 path = word(rt, record + 0x10u);
    const u32 title = word(rt, record + 0xCu);
    const u32 count = word(rt, record + 0x1Cu);
    call(rt, ctx, 0x08A1CDBCu, {request});

    put(rt, request + 0x30u, kind);
    put(rt, request + 0x38u, 0u);
    call(rt, ctx, 0x08B7C830u, {object + 0x44u, first_name, 0xDu});
    call(rt, ctx, 0x08B7C830u, {object + 0x54u, second_name, 0x14u});
    put(rt, request + 0x60u, field_60);
    call(rt, ctx, 0x08B7C830u, {object + 0x6Cu, third_name, 0xDu});
    put(rt, request + 0x74u, count);
    put(rt, request + 0x7Cu, extra);
    put(rt, request + 0x78u, extra);
    call(rt, ctx, 0x08B7C830u, {object + 0x88u, title, 0x80u});
    call(rt, ctx, 0x08B7C830u, {object + 0x108u, path, 0x80u});
    call(rt, ctx, 0x08B7C830u, {object + 0x188u, long_text, 0x400u});

    put8(rt, request + 0x580u, byte_value);
    put8(rt, request + 0x581u, 6u);
    u32 defaults[4];
    for (u32 i = 0u; i < 4u; ++i) defaults[i] = word(rt, 0x08C8E450u + i * 4u);
    put(rt, request + 0x584u, word(rt, settings));
    put(rt, request + 0x588u, word(rt, settings + 4u));
    put(rt, request + 0x58Cu, word(rt, settings + 4u));
    put(rt, request + 0x594u, word(rt, settings + 0x10u));
    put(rt, request + 0x598u, word(rt, settings + 0x14u));
    put(rt, request + 0x59Cu, word(rt, settings + 0x14u));
    put(rt, request + 0x5A4u, word(rt, settings + 8u));
    put(rt, request + 0x5A8u, word(rt, settings + 0xCu));
    put(rt, request + 0x5ACu, word(rt, settings + 0xCu));
    put(rt, request + 0x5B4u, word(rt, settings + 0x18u));
    put(rt, request + 0x5B8u, word(rt, settings + 0x1Cu));
    const u32 last_setting = word(rt, settings + 0x1Cu);
    put(rt, request + 0x5C4u, frame.at(0u));
    put(rt, request + 0x5BCu, last_setting);
    const u32 start = word(rt, settings);
    const u32 size = word(rt, settings + 4u);
    put(rt, request + 0x5ECu, 0u);
    put(rt, frame.at(0u), start);
    put(rt, frame.at(8u), size);
    put(rt, frame.at(4u), size);
    for (u32 i = 0u; i < 4u; ++i) put_unaligned(rt, object + 0x5E4u + i * 4u, defaults[i]);

    if (kind != 8u) {
        call(rt, ctx, 0x08ACB5B4u, {object, request});
        while (call(rt, ctx, 0x08ACB1BCu, {object}) != 0u) {
        }
        call(rt, ctx, 0x08A1CB1Cu, {object});
        return;
    }
    for (u32 offset = 0x14u; offset <= 0x24u; offset += 4u) put(rt, frame.at(offset), 0u);
    call(rt, ctx, 0x08B36018u, {frame.at(0x44u), 0u, 0x40u});
    put(rt, request + 0x30u, kind);
    put(rt, request + 0x5D0u, frame.at(0x14u));
    put(rt, request + 0x5D4u, frame.at(0x44u));
    for (u32 offset = 0x28u; offset <= 0x40u; offset += 4u) put(rt, frame.at(offset), 0u);
    give(ctx, frame.at(0x14u));
    call(rt, ctx, 0x08B7C830u, {frame.at(0x44u), first_name, 0xDu});
    call(rt, ctx, 0x08B7C830u, {frame.at(0x54u), second_name, 0x14u});
    put(rt, request + 0x5D8u, frame.at(0x28u));
    call(rt, ctx, 0x08ACB5B4u, {object, request});
    while (call(rt, ctx, 0x08ACB1BCu, {object}) != 0u) {
    }
    if (call(rt, ctx, 0x08A1CB1Cu, {object}) == 3u) {
        put(rt, object + 0x608u, word(rt, frame.at(0x38u)));
    } else {
        const u32 total = word(rt, frame.at(0x2Cu));
        put(rt, object + 0x608u, total - word(rt, frame.at(0x6Cu)) - word(rt, frame.at(0x1Cu)));
    }
    give(ctx, word(rt, object + 0x608u));
}

} // namespace st_08A17104
} // namespace gt::game

GT_DECOMP(0x08A17104u, gt::game::st_08A17104::func_08A17104, gt::ReturnKind::Word);
GT_DECOMP(0x08A1D07Cu, gt::game::st_08A17104::func_08A1D07C, gt::ReturnKind::Word);
