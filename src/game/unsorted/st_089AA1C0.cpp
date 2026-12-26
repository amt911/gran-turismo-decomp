// Structured rewrites of functions from 089AA1C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089AA1C0 {

using namespace gt::game::structured;

namespace {

// add.s / mul.s with the first operand's NaN winning (quieted), as the original: the host compiler may swap the operands of + and *.
static float add_ordered_r490(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : a + b; }
static float mul_ordered_r490(float a, float b) { return std::isnan(a) ? float_of(bits_of(a) | 0x00400000u) : psp_mul(a, b); }

} // namespace

} // namespace st_089AA1C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089AA1C0;

// Object (argument 0), rows of 8-byte entries (1), row count (2), a value for 0x08B4AC54 (3), a holder (4), a scale (float 0): draws the
// count - 1 strips between adjacent rows with 0x089A9E58, between virtual +0x150 and virtual +0x154.
GT_FUNCTION(0x089AA1C0u, func_089AA1C0, Void, (Game &game, u32 self, u32 rows, u32 count, u32 value, u32 holder, float scale)) {
    Frame frame(game, 0x80u);
    const u32 resource = word(game, holder);
    put(game, frame.at(0x30u), 0u);  // the block to draw with
    if (resource != 0u) {
        func_089E4BC4(game, resource, frame.at(0x10u), 0u);
        put8(game, self + 0x118u, 1u);
        put(game, frame.at(0x30u), frame.at(0x10u));
        put(game, self + 0x11Cu, word(game, holder));
    }
    const s32 strips = signed_of(count - 1u);
    call_virtual(game, self, 0x150u, {self});
    if (strips > 0) {
        u32 row = rows;
        s32 index = 0;
        do {
            for (u32 column = 0u; column != 2u; ++column) {
                if (index != 0 && column == 0u) {
                    // The first edge of this strip is the second edge of the previous one.
                    const float x = float_at(game, frame.at(8u));
                    const float y = float_at(game, frame.at(0xCu));
                    put_float(game, frame.at(0u), x);
                    put_float(game, frame.at(4u), y);
                } else {
                    func_08B4AC54(game, frame.at(column * 8u), row + column * 8u, value);
                }
            }
            func_089A9E58(game, self, frame.at(0u), word(game, frame.at(0x30u)), scale);
            ++index;
            row += 8u;
        } while (index != strips);
    }
    call_virtual(game, self, 0x154u, {self});
}

// Grows the rectangle at bounds (a0: x, y, width, height) to contain the box each node of the list at owner (a1) + 0xF4
// reports through 0x0896A35C; returns bounds.
GT_FUNCTION(0x08A00D00u, func_08A00D00, Word, (Game &game, u32 bounds, u32 owner)) {
    Frame frame(game, 0x30u);
    put(game, bounds, 0u);
    put(game, bounds + 4u, 0u);
    put(game, bounds + 8u, 0u);
    put(game, bounds + 0xCu, 0u);
    u32 node = word(game, owner + 0xF4u);
    while (node != 0u) {
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        put(game, frame.at(8u), 0u);
        put(game, frame.at(0xCu), 0u);
        func_0896A35C(game, node, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu));
        const float box_x = float_at(game, frame.at(0u));
        const float box_y = float_at(game, frame.at(4u));
        const float box_width = float_at(game, frame.at(8u));
        const float box_height = float_at(game, frame.at(0xCu));
        const float x = float_at(game, bounds);
        const float left = x < box_x ? x : box_x;
        const float box_right = add_ordered_r490(box_x, box_width);
        const float box_bottom = add_ordered_r490(box_y, box_height);
        const float y = float_at(game, bounds + 4u);
        const float top = y < box_y ? y : box_y;
        float right = add_ordered_r490(x, float_at(game, bounds + 8u));
        if (right < box_right) right = box_right;
        float bottom = add_ordered_r490(y, float_at(game, bounds + 0xCu));
        if (bottom < box_bottom) bottom = box_bottom;
        put_float(game, bounds, left);
        put_float(game, bounds + 8u, right - left);
        put_float(game, bounds + 4u, top);
        put_float(game, bounds + 0xCu, bottom - top);
        node = func_08968A38(game, node);
    }
    return bounds;
}

// Fills the request inside the object (a0, at +8) from a kind (a1), a record of names and values (a2), eight settings
// (a3) and a word (t0), starts it and waits. Returns its status, or for kind 8 the count it stores at +0x608.
GT_FUNCTION(0x08A1D07Cu, func_08A1D07C, Word, (Game &game, u32 object, u32 kind, u32 record, u32 settings, u32 field_60)) {
    const u32 request = object + 8u;
    Frame frame(game, 0xE0u);
    Saved(game.rt, game.ctx, frame, {{16u, 0xB0u}, {17u, 0xB4u}, {18u, 0xB8u}, {19u, 0xBCu}, {20u, 0xC0u}, {21u, 0xC4u}, {22u, 0xC8u},
                           {23u, 0xCCu}, {30u, 0xD0u}, {31u, 0xD4u}});

    const u32 first_name = word(game, record);
    const u32 second_name = word(game, record + 4u);
    put(game, frame.at(0x90u), first_name);
    put(game, frame.at(0x94u), second_name);
    put(game, frame.at(0xA0u), kind);
    const u32 third_name = word(game, record + 8u);
    for (u32 offset = 0u; offset <= 0x10u; offset += 4u) put(game, frame.at(offset), 0u);
    const u32 byte_value = word(game, record + 0x18u);
    const u32 extra = word(game, record + 0x20u);
    const u32 long_text = word(game, record + 0x14u);
    put(game, frame.at(0x9Cu), byte_value);
    put(game, frame.at(0x98u), long_text);
    const u32 path = word(game, record + 0x10u);
    const u32 title = word(game, record + 0xCu);
    const u32 count = word(game, record + 0x1Cu);
    func_08A1CDBC(game, request);

    put(game, request + 0x30u, word(game, frame.at(0xA0u)));
    put(game, request + 0x38u, 0u);
    func_08B7C830(game, object + 0x44u, word(game, frame.at(0x90u)), 0xDu);
    func_08B7C830(game, object + 0x54u, word(game, frame.at(0x94u)), 0x14u);
    put(game, request + 0x60u, field_60);
    func_08B7C830(game, object + 0x6Cu, third_name, 0xDu);
    put(game, request + 0x74u, count);
    put(game, request + 0x7Cu, extra);
    put(game, request + 0x78u, extra);
    func_08B7C830(game, object + 0x88u, title, 0x80u);
    func_08B7C830(game, object + 0x108u, path, 0x80u);
    func_08B7C830(game, object + 0x188u, word(game, frame.at(0x98u)), 0x400u);

    put8(game, request + 0x580u, word(game, frame.at(0x9Cu)));
    put8(game, request + 0x581u, 6u);
    u32 defaults[4];
    for (u32 i = 0u; i < 4u; ++i) defaults[i] = word(game, 0x08C8E450u + i * 4u);
    put(game, request + 0x584u, word(game, settings));
    put(game, request + 0x588u, word(game, settings + 4u));
    put(game, request + 0x58Cu, word(game, settings + 4u));
    put(game, request + 0x594u, word(game, settings + 0x10u));
    put(game, request + 0x598u, word(game, settings + 0x14u));
    put(game, request + 0x59Cu, word(game, settings + 0x14u));
    put(game, request + 0x5A4u, word(game, settings + 8u));
    put(game, request + 0x5A8u, word(game, settings + 0xCu));
    put(game, request + 0x5ACu, word(game, settings + 0xCu));
    put(game, request + 0x5B4u, word(game, settings + 0x18u));
    put(game, request + 0x5B8u, word(game, settings + 0x1Cu));
    const u32 last_setting = word(game, settings + 0x1Cu);
    put(game, request + 0x5C4u, frame.at(0u));
    put(game, request + 0x5BCu, last_setting);
    const u32 start = word(game, settings);
    const u32 size = word(game, settings + 4u);
    put(game, request + 0x5ECu, 0u);
    put(game, frame.at(0u), start);
    put(game, frame.at(8u), size);
    put(game, frame.at(4u), size);
    for (u32 i = 0u; i < 4u; ++i) put_unaligned(game, object + 0x5E4u + i * 4u, defaults[i]);

    if (word(game, frame.at(0xA0u)) != 8u) {
        func_08ACB5B4(game, object, request);
        while (func_08ACB1BC(game, object) != 0u) {
        }
        return func_08A1CB1C(game, object);
    }
    for (u32 offset = 0x14u; offset <= 0x24u; offset += 4u) put(game, frame.at(offset), 0u);
    gt_libc_memset(game, frame.at(0x44u), 0u, 0x40u);
    put(game, request + 0x30u, word(game, frame.at(0xA0u)));
    put(game, request + 0x5D0u, frame.at(0x14u));
    put(game, request + 0x5D4u, frame.at(0x44u));
    for (u32 offset = 0x28u; offset <= 0x40u; offset += 4u) put(game, frame.at(offset), 0u);
    func_08B7C830(game, frame.at(0x44u), word(game, frame.at(0x90u)), 0xDu);
    func_08B7C830(game, frame.at(0x54u), word(game, frame.at(0x94u)), 0x14u);
    put(game, request + 0x5D8u, frame.at(0x28u));
    func_08ACB5B4(game, object, request);
    while (func_08ACB1BC(game, object) != 0u) {
    }
    if (func_08A1CB1C(game, object) == 3u) {
        put(game, object + 0x608u, word(game, frame.at(0x38u)));
    } else {
        const u32 total = word(game, frame.at(0x2Cu));
        put(game, object + 0x608u, total - word(game, frame.at(0x6Cu)) - word(game, frame.at(0x1Cu)));
    }
    return word(game, object + 0x608u);
}

} // namespace gt::game
