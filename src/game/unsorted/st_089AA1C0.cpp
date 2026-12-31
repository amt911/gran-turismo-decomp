// Structured rewrites of functions from 089AA1C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x089AA1C0u, draw_line_strips, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_089A90B4_1> rows, u32 count, u32 value, Ptr<Object_089AA1C0_4> holder, float scale)) {
    GT_FRAME(0x80u);
    const Ptr<Object_089E4BC4> resource = holder->resource;
    put(game, frame.at(0x30u), 0u);  // the block to draw with
    if (resource != 0u) {
        func_089E4BC4(game, resource, frame.at(0x10u), 0u);
        self->drawn = 1u;
        put(game, frame.at(0x30u), frame.at(0x10u));
        self->delegate = pointer_cast<Object_089E02C4_2>(holder->resource);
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
                    multiply_vector2_componentwise(game, frame.at(column * 8u), row + column * 8u, value);
                }
            }
            draw_thick_line(game, self, frame.at(0u), word(game, frame.at(0x30u)), scale);
            ++index;
            row += 8u;
        } while (index != strips);
    }
    call_virtual(game, self, 0x154u, {self});
}

// Grows the rectangle at bounds (a0: x, y, width, height) to contain the box each node of the list at owner (a1) + 0xF4
// reports through 0x0896A35C; returns bounds.
GT_FUNCTION(0x08A00D00u, mComposite_getChildrenRegion, Word, (Game &game, Ptr<Vector4> bounds, Ptr<Object_08808D54> owner)) {
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    bounds->x = 0.0f;
    bounds->y = 0.0f;
    bounds->z = 0.0f;
    bounds->w = 0.0f;
    Ptr<Object_08808D54> node = owner->child_list.fC;
    while (node != 0u) {
        bits(local_0) = 0u;
        bits(local_4) = 0u;
        bits(local_8) = 0u;
        bits(local_C) = 0u;
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(node), &local_0, &local_4, &local_8, &local_C);
        const float box_x = local_0;
        const float box_y = local_4;
        const float box_width = local_8;
        const float box_height = local_C;
        const float x = bounds->x;
        const float left = x < box_x ? x : box_x;
        const float box_right = add_ordered_r490(box_x, box_width);
        const float box_bottom = add_ordered_r490(box_y, box_height);
        const float y = bounds->y;
        const float top = y < box_y ? y : box_y;
        float right = add_ordered_r490(x, bounds->z);
        if (right < box_right) right = box_right;
        float bottom = add_ordered_r490(y, bounds->w);
        if (bottom < box_bottom) bottom = box_bottom;
        bounds->x = left;
        bounds->z = right - left;
        bounds->y = top;
        bounds->w = bottom - top;
        node = func_08968A38(game, node);
    }
    return bounds;
}

// Fills the request inside the object (a0, at +8) from a kind (a1), a record of names and values (a2), eight settings
// (a3) and a word (t0), starts it and waits. Returns its status, or for kind 8 the count it stores at +0x608.
GT_FUNCTION(0x08A1D07Cu, run_request_and_wait, Word, (Game &game, Ptr<Object_08A1CB1C> object, u32 kind, Ptr<Object_08A1D07C_2> record, Ptr<Object_08A1D07C_3> settings, Ptr<Object_08A1CECC_3> field_60)) {
    const Ptr<Object_08A1CDBC> request = address_of(object->request);
    Frame frame(game, 0xE0u);
    Saved(game.rt, game.ctx, frame, {{16u, 0xB0u}, {17u, 0xB4u}, {18u, 0xB8u}, {19u, 0xBCu}, {20u, 0xC0u}, {21u, 0xC4u}, {22u, 0xC8u},
                           {23u, 0xCCu}, {30u, 0xD0u}, {31u, 0xD4u}});

    const u32 first_name = record->first_name;
    const u32 second_name = record->second_name;
    put(game, frame.at(0x90u), first_name);
    put(game, frame.at(0x94u), second_name);
    put(game, frame.at(0xA0u), kind);
    const Ptr<u8> third_name = record->f8;
    for (u32 offset = 0u; offset <= 0x10u; offset += 4u) put(game, frame.at(offset), 0u);
    const u32 byte_value = record->f18;
    const u32 extra = record->extra;
    const u32 long_text = record->long_text;
    put(game, frame.at(0x9Cu), byte_value);
    put(game, frame.at(0x98u), long_text);
    const Ptr<u8> path = record->path;
    const Ptr<u8> title = record->fC;
    const u32 count = record->f1C;
    fill_info_block(game, request);

    request->f30 = word(game, frame.at(0xA0u));
    request->f38 = 0u;
    libc_strncpy(game, address_of(object->request.f3C), word(game, frame.at(0x90u)), 0xDu);
    libc_strncpy(game, address_of(object->request.f4C), word(game, frame.at(0x94u)), 0x14u);
    request->f60 = field_60;
    libc_strncpy(game, address_of(object->request.third_name), third_name, 0xDu);
    request->f74 = count;
    request->answer = extra;
    request->f78 = extra;
    libc_strncpy(game, address_of(object->request.title), title, 0x80u);
    libc_strncpy(game, address_of(object->request.path), path, 0x80u);
    libc_strncpy(game, address_of(object->request.f180), word(game, frame.at(0x98u)), 0x400u);

    request->f580 = word(game, frame.at(0x9Cu));
    request->f581 = 6u;
    u32 defaults[4];
    for (u32 i = 0u; i < 4u; ++i) defaults[i] = table_request_defaults[i];
    request->f584 = settings->f0;
    request->f588 = settings->f4;
    request->f58C = settings->f4;
    request->f594 = settings->f10;
    request->f598 = settings->f14;
    request->f59C = settings->f14;
    request->f5A4 = settings->f8;
    request->f5A8 = settings->fC;
    request->f5AC = settings->fC;
    request->f5B4 = settings->f18;
    request->f5B8 = settings->f1C;
    const u32 last_setting = settings->f1C;
    request->f5C4 = frame.at(0u);
    request->f5BC = last_setting;
    const u32 start = settings->f0;
    const u32 size = settings->f4;
    request->f5EC = 0u;
    put(game, frame.at(0u), start);
    put(game, frame.at(8u), size);
    put(game, frame.at(4u), size);
    for (u32 i = 0u; i < 4u; ++i) put_unaligned(game, object + 0x5E4u + i * 4u, defaults[i]);

    if (word(game, frame.at(0xA0u)) != 8u) {
        func_08ACB5B4(game, object, request);
        while (func_08ACB1BC(game, object) != 0u) {
        }
        return get_status_code(game, object);
    }
    for (u32 offset = 0x14u; offset <= 0x24u; offset += 4u) put(game, frame.at(offset), 0u);
    gt_libc_memset(game, frame.at(0x44u), 0u, 0x40u);
    request->f30 = word(game, frame.at(0xA0u));
    request->f5D0 = frame.at(0x14u);
    request->f5D4 = frame.at(0x44u);
    for (u32 offset = 0x28u; offset <= 0x40u; offset += 4u) put(game, frame.at(offset), 0u);
    libc_strncpy(game, frame.at(0x44u), word(game, frame.at(0x90u)), 0xDu);
    libc_strncpy(game, frame.at(0x54u), word(game, frame.at(0x94u)), 0x14u);
    request->f5D8 = frame.at(0x28u);
    func_08ACB5B4(game, object, request);
    while (func_08ACB1BC(game, object) != 0u) {
    }
    if (get_status_code(game, object) == 3u) {
        object->f608 = word(game, frame.at(0x38u));
    } else {
        const u32 total = word(game, frame.at(0x2Cu));
        object->f608 = total - word(game, frame.at(0x6Cu)) - word(game, frame.at(0x1Cu));
    }
    return object->f608;
}

} // namespace gt::game
