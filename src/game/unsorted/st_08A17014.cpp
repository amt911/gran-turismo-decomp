// Structured rewrites of functions from 08A17014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA9.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A17014 {

using namespace gt::game::structured;

namespace {

// When the cell is given and the test says so for the target, hands a staged copy of the cell to 0x0896A9C4 as its
// output pointer number `channel` (0-3), the other three null.
static void apply_cell_579(Runtime &rt, AllegrexContext &ctx, u32 test, u32 target, u32 cell, u32 channel, u32 staging) {
    if (cell == 0u || call(rt, ctx, test, {target}) == 0u) return;
    put(rt, staging, word(rt, cell));
    u32 values[4] = {0u, 0u, 0u, 0u};
    values[channel] = staging;
    call(rt, ctx, 0x0896A9C4u, {target, values[0], values[1], values[2], values[3]});
}

} // namespace

} // namespace st_08A17014
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A17014;

// Four tests on the object; each that answers non-zero sends the matching float (x, y, width, height) to 0x0896A9C4
// through its own pointer argument.
GT_FUNCTION(0x08A17014u, apply_allowed_bounds, Void, (Game &game, Ptr<Vector4>, Ptr<Object_08808D54> object, float x, float y, float width, float height)) {
    const float new_x = x, new_y = y;
    const float new_width = width, new_height = height;
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_0, 0u);
    if (mWidget_get_pack_allocate_x(game, object) != 0u) {
        local_0 = new_x;
        set_bounds_2(game, object, &local_0, 0u, 0u, 0u);
    }
    if (mWidget_get_pack_allocate_y(game, object) != 0u) {
        local_0 = new_y;
        set_bounds_2(game, object, 0u, &local_0, 0u, 0u);
    }
    if (mWidget_get_pack_allocate_w(game, object) != 0u) {
        local_0 = new_width;
        set_bounds_2(game, object, 0u, 0u, &local_0, 0u);
    }
    if (mWidget_get_pack_allocate_h(game, object) != 0u) {
        local_0 = new_height;
        set_bounds_2(game, object, 0u, 0u, 0u, &local_0);
    }
}

// Under the heap lock, disposes of the request (a1): an idle one with nothing at +0xA8 is handed to the listener's
// virtual +0x1C, otherwise its buffer is freed.
GT_FUNCTION(0x08A17428u, dispose_request, Void, (Game &game, u32, Ptr<Object_08A17428_1> request)) {
    if (request == 0u) return;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, &g_pending_request_mutex);
        const bool busy = request->busy != 0u;
        const u32 buffer = request->fC8;
        if (!busy && request->fA8 == 0u) {
            const u32 listener = g_pending_listener;
            const u32 size = request->fB8;
            call_virtual(game, listener, 0x1Cu, {listener, buffer, size, 1u, listener});
        } else if (buffer != 0u) {
            gt_libc_free(game, buffer);
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_pending_request_mutex);
}

// Constructs the base of the object (a0), then clears its five words at +4..+0x14; returns what the base call returned.
GT_FUNCTION(0x08A17C10u, func_08A17C10, Void, (Game &game, Ptr<Object_08A17C10> object, u32 value)) {
    GT_FRAME(0x10u);
    func_08A17B28(game, pointer_cast<Object_08A17B28>(object), value);
    object->f14 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    object->fC = 0u;
    object->f10 = 0u;
}

// Forwards four pointers to 0x08966B20; the flag behind the holder swaps the second pair with the first.
GT_FUNCTION(0x08A17CD8u, get_padding_oriented, Void, (Game &game, Ptr<Object_08A17CD8> holder, Ptr<Object_08808D54> subject, Ptr<u32> out0, Ptr<u32> out1, Ptr<u32> out2, Ptr<u32> out3)) {
    const Ptr<u32> first = out0;
    const Ptr<u32> second = out1;
    const Ptr<u32> third = out2;
    const Ptr<u32> fourth = out3;
    const u32 swapped = holder->padding->f0;
    if (swapped == 0u) {
        get_padding(game, subject, first, second, third, fourth);
    } else {
        get_padding(game, subject, third, fourth, first, second);
    }
}

// Forwards four pointers to 0x0896A35C; the flag behind the object swaps them in pairs: x with y, width with height.
GT_FUNCTION(0x08A18010u, get_rectangle_maybe_transposed, Void, (Game &game, Ptr<Object_08A18010> object, Ptr<float> target, Ptr<float> x, Ptr<float> y, Ptr<float> width, Ptr<float> height)) {
    const Ptr<float> x_out = x;
    const Ptr<float> y_out = y;
    const Ptr<float> width_out = width;
    const Ptr<float> height_out = height;
    const Ptr<u32> swapped = object->rectangle;
    if (*swapped != 0u) {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(target), y_out, x_out, height_out, width_out);
    } else {
        get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(target), x_out, y_out, width_out, height_out);
    }
}

// Applies up to four optional float cells (x, y, width, height) to the target, each behind its own test; the flag
// behind the object swaps the cells in pairs.
GT_FUNCTION(0x08A18270u, apply_optional_rect, Void, (Game &game, Ptr<Object_08A17B38> object, u32 target, u32 x_cell, u32 y_cell, u32 width_cell, u32 height_cell)) {
    const u32 x = x_cell;
    const u32 y = y_cell;
    const u32 width = width_cell;
    const u32 height = height_cell;
    GT_FRAME(0x30u);
    const Ptr<Object_08A17D24_answer> answer = object->answer;
    const bool swapped = answer->f0 != 0u;
    apply_cell_579(game.rt, game.ctx, 0x08966FB0u, target, swapped ? y : x, 0u, frame.at(0u));
    apply_cell_579(game.rt, game.ctx, 0x08966FECu, target, swapped ? x : y, 1u, frame.at(0u));
    apply_cell_579(game.rt, game.ctx, 0x08967028u, target, swapped ? height : width, 2u, frame.at(0u));
    apply_cell_579(game.rt, game.ctx, 0x08967064u, target, swapped ? width : height, 3u, frame.at(0u));
}

// 0x08A18270 with four float values instead of cells: they are stored on the stack and passed by address.
GT_FUNCTION(0x08A1845Cu, apply_rect_from_floats, Void, (Game &game, Ptr<Object_08A17B38> object, Ptr<Object_08808D54> target, float x, float y, float width, float height)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    local_0 = x;
    local_4 = y;
    local_8 = width;
    put_float(game, frame.at(0xCu), height);
    apply_optional_rect(game, object, target, address_of(local_0), address_of(local_4), address_of(local_8), frame.at(0xCu));
}

// Joins the string from 0x08A19698(a0), a3 and t0 (a default when null) into the buffer a1 if their lengths sum to
// less than a2. Returns 1 when it did, else 0.
GT_FUNCTION(0x08A19728u, join_path_parts, Word, (Game &game, Ptr<Object_08A19728> source, Ptr<u8> out, u32 limit, u32 middle, u32 suffix)) {
    if (suffix == 0u) suffix = text_08CA9D14;
    GT_FRAME(0x20u);
    const u32 prefix = get_cached_path(game);
    u32 length = gt_libc_strlen(game, prefix);
    length += gt_libc_strlen(game, middle);
    length += gt_libc_strlen(game, suffix);
    if (length >= limit) return 0u;
    *out = 0u;
    append_c_string_at_end(game, out, prefix);
    append_c_string_at_end(game, out, middle);
    append_c_string_at_end(game, out, suffix);
    return 1u;
}

// Constructor of the object (a0): base, vtable 0x08CD0698, two cleared words and the members at +0x68, +0x44 and +0x30.
GT_FUNCTION(0x08A1A8C0u, Class_08CD0698_construct, Word, (Game &game, Ptr<Object_08A1A8C0> object)) {
    {
        GT_FRAME(0x10u);
        Class_08CD6B88_construct_2(game, pointer_cast<Object_08ACFF80>(object));
        object->method_table = methods_08CD0698;
        object->f64 = 0u;
        LightMutex_create(game, address_of(object->mutex));
        object->mutex.channel.waiters = 0u;
        func_08ABFF0C(game, address_of(object->f44), 1u);
    }
    return func_08ABFF0C(game, address_of(object->f30), 1u);
}

// Status of the object (a0) after 0x08ACB4F8: translates the code at +0x24 into a small number, 0xD when unknown.
GT_FUNCTION(0x08A1CB1Cu, get_status_code, Word, (Game &game, Ptr<Object_08A1CB1C> object)) {
    GT_FRAME(0x10u);
    func_08ACB4F8(game, object);
    u32 status;
    switch (object->request.f1C) {
    case 0u: status = 0u; break;
    case 1u: status = 1u; break;
    case 2u: status = 2u; break;
    case 0x80110301u:
    case 0x80110341u:
    case 0x80110381u:
    case 0x801103C1u: status = 3u; break;
    case 0x80110302u:
    case 0x80110342u:
    case 0x80110382u:
    case 0x801103C2u: status = 4u; break;
    case 0x80110383u: status = 5u; break;
    case 0x80110344u:
    case 0x80110384u: status = 6u; break;
    case 0x80110305u:
    case 0x80110345u:
    case 0x80110385u:
    case 0x801103C5u: status = 7u; break;
    case 0x80110306u:
    case 0x80110386u:
    case 0x801103C6u: status = 8u; break;
    case 0x80110307u:
    case 0x80110347u:
    case 0x801103C7u: status = 9u; break;
    case 0x80110308u:
    case 0x80110348u:
    case 0x80110388u:
    case 0x801103C8u: status = 0xAu; break;
    case 0x8011030Bu:
    case 0x8011034Bu:
    case 0x8011038Bu:
    case 0x801103CBu: status = 0xBu; break;
    case 0x80110309u: status = 0xCu; break;
    default: status = 0xDu; break;
    }
    return status;
}

} // namespace gt::game
