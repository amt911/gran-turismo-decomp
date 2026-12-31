// Functions from 089AC000 on, in address order.
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;

// 0x089AC110: four corner calls into 0x089AC0A0 (f12-f15), the last one a tail call; a0 is the same object throughout.
GT_FUNCTION(0x089AC110u, draw_rect_outline, Word, (Game &game, u32 self, float in12, float in13, float in14, float in15)) {
    GT_FRAME(0x40u);
    const float two = 2.0f, four = 4.0f;
    const float low_x = in12 - two;
    const float low_y = in13 - two;
    const float high_x = in14 + four;
    const float high_y = in15 + four;
    draw_textured_quad(game, self, low_x, low_y, two, high_y);
    draw_textured_quad(game, self, low_x, low_y, high_x, two);
    draw_textured_quad(game, self, low_x, in13 + in15, high_x, two);
    const float right_x = in12 + in14;
    frame.close();
    return draw_textured_quad(game, self, right_x, low_y, two, high_y);
}

// --- 0x089AC2A8 ---
// Draws a quad or a six-vertex fan: the strip kind comes from 089FA8A0(object); with 4 the six points
// (midpoint + the four corners and the closing corner) go through 089A900C / 089A9064 and the virtual at
// slot 0x10C gets a1 = 5, a2 = 6; otherwise the four corners are built, the virtual at 0x108 runs and the
// virtual at 0x10C gets a1 = 4, a2 = 4. Only points normalized by (f12, f13), which must both be > 0.
GT_FUNCTION(0x089AC2A8u, draw_gradient_quad, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Vector4> points, u32 object, u32 arrays, float width, float height)) {
    if (width <= 0.0f) return;
    if (height <= 0.0f) return;
    GT_FRAME(0x140u);
    const s32 kind = static_cast<s32>(func_089FA8A0(game, object));
    if (kind == 4) {
        const u32 a = func_089F9B54(game, object, 0u);
        copy_vec4_over_default_2(game, frame.at(0x60u), a);
        const u32 b = func_089F9B54(game, object, 1u);
        copy_vec4_over_default_2(game, frame.at(0x70u), b);
        const u32 c = func_089F9B54(game, object, 2u);
        copy_vec4_over_default_2(game, frame.at(0x80u), c);
        const u32 d = func_089F9B54(game, object, 3u);
        copy_vec4_over_default_2(game, frame.at(0x90u), d);
        const float x = points->x;
        const float y = points->y;
        const float x2 = points->z;
        const float y2 = points->w;
        const float dx = x2 - x;
        const float dy = y2 - y;
        put_float(game, frame.at(0u), x + dx * 0.5f);
        put_float(game, frame.at(4u), y + dy * 0.5f);
        put_float(game, frame.at(8u), x);
        put_float(game, frame.at(0xCu), y);
        put_float(game, frame.at(0x10u), x2);
        put_float(game, frame.at(0x14u), y);
        put_float(game, frame.at(0x18u), x2);
        put_float(game, frame.at(0x1Cu), y2);
        put_float(game, frame.at(0x20u), x);
        put_float(game, frame.at(0x24u), y2);
        put_float(game, frame.at(0x28u), x);
        put_float(game, frame.at(0x2Cu), y);
        for (u32 i = 0u; i < 6u; ++i) {
            const u32 block = frame.at(0xA0u + 0x10u * i);
            put_float(game, block, 1.0f);
            put_float(game, block + 4u, 1.0f);
            put_float(game, block + 8u, 1.0f);
            put_float(game, block + 0xCu, 1.0f);
        }
        if (arrays != 0u) {
            for (u32 i = 0u; i < 6u; ++i) {
                const float px = float_at(game, frame.at(8u * i));
                const float py = float_at(game, frame.at(8u * i + 4u));
                interpolate_quad_point_2d(game, frame.at(0x30u + 8u * i), arrays, px / width, py / height);
            }
        }
        for (u32 i = 0u; i < 6u; ++i) {
            if (0.0f < dx && 0.0f < dy) {
                const float px = float_at(game, frame.at(8u * i));
                const float py = float_at(game, frame.at(8u * i + 4u));
                interpolate_quad_vector(game, frame.at(0xA0u + 0x10u * i), frame.at(0x60u), (px - x) / dx, (py - y) / dy);
            }
        }
        const Ptr<Object_08988F44_answer> table = self->method_table;
        const u32 slot = table->draw_method;
          // the `lui v0, 0x49` the asm leaves at the call
        call_address(game, slot, {self, 5u, 6u, frame.at(0u), arrays != 0u ? frame.at(0x30u) : 0u, frame.at(0xA0u)});
        return;
    }
    const float x = points->x;
    const float y = points->y;
    const float x2 = points->z;
    const float y2 = points->w;
    put_float(game, frame.at(0x30u), x);
    put_float(game, frame.at(0x34u), y);
    put_float(game, frame.at(0x38u), x2);
    put_float(game, frame.at(0x3Cu), y);
    put_float(game, frame.at(0x40u), x);
    put_float(game, frame.at(0x44u), y2);
    put_float(game, frame.at(0x48u), x2);
    put_float(game, frame.at(0x4Cu), y2);
    if (arrays != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            const float px = float_at(game, frame.at(0x30u + 8u * i));
            const float py = float_at(game, frame.at(0x34u + 8u * i));
            interpolate_quad_point_2d(game, frame.at(8u * i), arrays, px / width, py / height);
        }
    }
    const u32 slot108 = self->method_table->callback;
    const u32 first = func_089F9B54(game, object, 0u);
      // v0 at the jalr is 089F9B54's result, as the asm leaves it
    call_address(game, slot108, {self, first});
    const Ptr<Object_08988F44_answer> table = self->method_table;
    const u32 slot10c = table->draw_method;
    call_address(game, slot10c, {self, 4u, 4u, frame.at(0x30u), arrays != 0u ? frame.at(0u) : 0u, 0u});
}

// 0x089ACEE8 (a0 = self, a1 = a reference-counted object): 0x08968C84(a1) gates it. 0x089A8C70(self) picks the
// rectangle source: its two objects come from 0x089A8C94(self) (the +0x34 fields of two entries) or, when
// 0x089A8C70 answered zero, from the +0x00 / +0x04 / +0x08 / +0x0C floats of 0x089A8B38..0x089A8B80(self). The
// overlap rectangle's x / y and right / bottom edges are compared with the two floats 0x089AA95C(self, sp, sp + 4)
// reads from self + 0xE4 / +0xE8; when the point lies inside, the object replaces self + 0x4C after 0x08A5BA08 /
// 0x08A5B930 refcount it (the new one added first; the old one released before self + 0x4C is written). v0 is whatever the last call of the taken
// path left.
GT_FUNCTION(0x089ACEE8u, set_object_if_point_inside, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_089AA95C_1, local_0, 0u);
    GT_LOCAL(Object_089AA95C_2, local_4, 4u);
    if (mWidget_get_can_focus(game, object) == 0u) return;
    float left_edge = 0.0f;
    float top_edge = 0.0f;
    float right_edge = 0.0f;
    float bottom_edge = 0.0f;
    if (has_current_item(game, self) != 0u) {
        const Ptr<Vector4> second = func_089A8C94(game, self);
        const Ptr<Vector4> first = func_089A8B98(game, self);
        const float first_x = first->x;
        const float second_x = second->x;
        const float first_y = first->y;
        const float second_y = second->y;
        float min_x = second_x;
        if (second_x < first_x) min_x = first_x;
        float min_y = second_y;
        if (second_y < first_y) min_y = first_y;
        float max_x = second_x + second->z;
        const float first_right = first_x + first->z;
        if (!(max_x < first_right)) max_x = first_right;
        float max_y = second_y + second->w;
        const float first_bottom = first_y + first->w;
        if (!(max_y < first_bottom)) max_y = first_bottom;
        const float width = max_x - min_x;
        const float height = max_y - min_y;
        if (width <= 0.0f || height <= 0.0f) {
            left_edge = 0.0f;
            top_edge = 0.0f;
            right_edge = 0.0f;
            bottom_edge = 0.0f;
        } else {
            right_edge = min_x + width;
            bottom_edge = min_y + height;
            left_edge = min_x;
            top_edge = min_y;
        }
    } else {
        const float first = func_089A8B38(game, self);
        const float second = func_089A8B50(game, self);
        const float third = func_089A8B68(game, self);
        const float fourth = func_089A8B80(game, self);
        left_edge = first;
        top_edge = second;
        right_edge = left_edge + third;
        bottom_edge = top_edge + fourth;
    }
    get_locked_float_pair(game, self, &local_0, &local_4);
    const float point_x = float_of(local_0.x);
    if (!(left_edge <= point_x)) return;
    if (!(point_x < right_edge)) return;
    const float point_y = float_of(local_4.y);
    if (!(top_edge <= point_y)) return;
    if (!(point_y < bottom_edge)) return;
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const Ptr<Object_08808D54> previous = self->navigation_state.item_count;
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    self->navigation_state.item_count = object;
}

// push_car_history_entry(self, car): advances the history ring self+0xB0 (64-byte entries, count self+0xB4) by one entry whose
// +0x34 is the previous one's scaled by mWidget_get_opacity(car); a non-positive result ends there. By func_08965BD4(car):
// kind 1 offsets the car's position (+0x70) by the previous entry's position scaled lane-wise ((x, y) x (z, w) + (x, y)),
// kind 2 adds the previous (x, y) to the car's position, kind 3 takes the position as is and an identity orientation;
// kinds 1 and 2 keep the previous orientation. The two position lanes go to translate_matrix(entry+0x10, ...). Then
// func_08B4EBE0(entry+0x10, get_value_after_matrix_rebuild(car)+0x14) when that is set, set_object_if_point_inside(self, car) when +0xFC is set and
// +0xF8 / +0xF9 are not, the counter self+0x13C (self->slot 0x124 first when it is 0) when the car's flags +0xE0 bit 13
// or +0xE4 bit 7 are set, and forward_car_to_delegate(self, car). The vector work is VFPU code, one operation a line.
GT_FUNCTION(0x089AD0E0u, push_car_history_entry, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_08808D54> car)) {
    using B = vfpu::Binary;
    GT_FRAME(0x40u);
    const u32 count = self->history_count + 1u;
    const Ptr<Object_089AD0E0_entry> entry = self->history_entries + (count << 6);
    self->history_count = count;
    const Ptr<Object_089AD0E0_previous> previous = entry - 0x40u;
    const float base = previous->f34;
    low_word_before(game, count << 6);  // mWidget_get_opacity returns in f0 only: v0 keeps this offset when the weight ends the frame
    const float weight = base * mWidget_get_opacity(game, car);
    entry->weight = weight;
    if (!(0.0f < weight)) return;
    const u32 kind = func_08965BD4(game, car);
    const u32 lanes = frame.at(0u);
    const auto keep_orientation = [&] {
        vfpu::load_quad(game.rt, game.ctx, 0x00u, previous + 0x10u);   // lv.q C000
        vfpu::load_quad(game.rt, game.ctx, 0x01u, previous + 0x20u);   // lv.q C010
        vfpu::load_scalar(game.rt, game.ctx, 0x02u, previous + 0x30u); // lv.s S020
        vfpu::store_quad(game.rt, game.ctx, 0x00u, entry + 0x10u);     // sv.q C000
        vfpu::store_quad(game.rt, game.ctx, 0x01u, entry + 0x20u);     // sv.q C010
        vfpu::store_scalar(game.rt, game.ctx, 0x02u, entry + 0x30u);   // sv.s S020
    };
    if (kind == 2u || kind == 3u || kind == 1u) {
        float first = 0.0f;
        float second = 0.0f;
        if (kind == 1u) {
            vfpu::load_quad(game.rt, game.ctx, 0x01u, car + 0x70u);    // lv.q C010
            vfpu::load_quad(game.rt, game.ctx, 0x02u, previous);       // lv.q C020
            vfpu::prefix(game.ctx, 1u, 0xEEu);                         // vpfxt Z, W, Z, W
            vfpu::binary(game.ctx, B::Mul, 0x01u, 0x01u, 0x02u, 4u);   // vmul.q C010, C010, C020
            vfpu::prefix(game.ctx, 1u, 0xC004u);                       // vpfxt X, Y, 0, 0
            vfpu::binary(game.ctx, B::Add, 0x00u, 0x01u, 0x02u, 4u);   // vadd.q C000, C010, C020
            vfpu::store_quad(game.rt, game.ctx, 0x00u, entry);         // sv.q C000
            vfpu::store_scalar(game.rt, game.ctx, 0x01u, lanes);       // sv.s S010
            vfpu::store_scalar(game.rt, game.ctx, 0x21u, lanes + 4u);  // sv.s S011
            keep_orientation();
            first = float_at(game, lanes);
            second = float_at(game, lanes + 4u);
        } else if (kind == 2u) {
            vfpu::load_quad(game.rt, game.ctx, 0x01u, car + 0x70u);    // lv.q C010
            vfpu::load_quad(game.rt, game.ctx, 0x02u, previous);       // lv.q C020
            vfpu::prefix(game.ctx, 1u, 0xC004u);                       // vpfxt X, Y, 0, 0
            vfpu::binary(game.ctx, B::Add, 0x00u, 0x01u, 0x02u, 4u);   // vadd.q C000, C010, C020
            vfpu::store_quad(game.rt, game.ctx, 0x00u, entry);         // sv.q C000
            vfpu::store_scalar(game.rt, game.ctx, 0x01u, lanes + 4u);  // sv.s S010
            vfpu::store_scalar(game.rt, game.ctx, 0x21u, lanes);       // sv.s S011
            keep_orientation();
            first = float_at(game, lanes + 4u);
            second = float_at(game, lanes);
        } else {
            vfpu::load_quad(game.rt, game.ctx, 0x00u, car + 0x70u);    // lv.q C000
            vfpu::store_quad(game.rt, game.ctx, 0x00u, entry);         // sv.q C000
            vfpu::store_scalar(game.rt, game.ctx, 0x00u, lanes);       // sv.s S000
            vfpu::store_scalar(game.rt, game.ctx, 0x20u, lanes + 4u);  // sv.s S001
            vfpu::unit(game.ctx, 0x00u, 4u);                           // vidt.q C000
            vfpu::store_quad(game.rt, game.ctx, 0x00u, entry + 0x10u); // sv.q C000
            vfpu::store_quad(game.rt, game.ctx, 0x00u, entry + 0x20u); // sv.q C000
            vfpu::store_scalar(game.rt, game.ctx, 0x00u, entry + 0x30u);  // sv.s S000
            first = float_at(game, lanes);
            second = float_at(game, lanes + 4u);
        }
        translate_matrix(game, entry + 0x10u, first, second);
    }
    const Ptr<Object_0896B0A8_result> shape = get_value_after_matrix_rebuild(game, car);
    if (shape != 0u) func_08B4EBE0(game, address_of(entry->transform), address_of(shape->f14));
    if (self->cursor_visible != 0u && self->first_locked == 0u && self->second_locked == 0u)
        set_object_if_point_inside(game, self, car);
    if ((car->state_flags & 0x2000u) != 0u || (car->layout_flags & 0x80u) != 0u) {
        if (self->f13C == 0u) call_virtual(game, self, 0x124u, {self});
        self->f13C += 1u;
    }
    forward_car_to_delegate(game, self, car);
}

// push_screen_bounds_clip(this): the screen bounds of this's rect (0, 0, width func_089A8B68, height func_089A8B80)
// under its matrix (func_089A8B20, corners by transform_point2_copy) handed to push_clip_box as x, y, w, h.
GT_FUNCTION(0x089AD4B8u, push_screen_bounds_clip, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    GT_FRAME(0x60u);
    const float width = func_089A8B68(game, self);
    const float height = func_089A8B80(game, self);
    const u32 corners = frame.at(16u);
    put_float(game, frame.at(44u), height);
    put_float(game, frame.at(32u), width);
    put_float(game, frame.at(24u), width);
    put_float(game, frame.at(36u), height);
    for (const u32 at : {16u, 20u, 28u, 40u}) put(game, frame.at(at), 0u);
    const u32 matrix = func_089A8B20(game, self);
    (void)transform_point2_copy(game, corners, matrix, corners);
    float max_x = float_at(game, corners), max_y = float_at(game, corners + 4u);
    float min_x = max_x, min_y = max_y;
    for (u32 k = 1u; k < 4u; ++k) {
        const Ptr<Object_08B4AD10> corner = corners + k * 8u;
        (void)transform_point2_copy(game, corner, matrix, pointer_cast<Object_089C5148_3>(corner));
        const float x = corner->x;
        if (x < min_x) min_x = x;
        if (max_x < x) max_x = x;
        const float y = corner->y;
        if (y < min_y) min_y = y;
        if (max_y < y) max_y = y;
    }
    put_float(game, frame.at(0u), min_x);
    put_float(game, frame.at(4u), min_y);
    put_float(game, frame.at(8u), max_x - min_x);
    put_float(game, frame.at(12u), max_y - min_y);
    push_clip_box(game, self, frame.at(0u));
}

// is_visible_in_clip(this) -> whether the two rects func_089A8C94 / func_089A8B98 give overlap (1 when there is
// nothing to clip against, has_current_item).
GT_FUNCTION(0x089AD60Cu, is_visible_in_clip, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    GT_FRAME(0x10u);
    if (has_current_item(game, self) == 0u) {
        return 1u;
    }
    const Ptr<Vector4> a = func_089A8C94(game, self);
    const Ptr<Vector4> b = func_089A8B98(game, self);
    const float ax = a->x, bx = b->x;
    const float left = ax < bx ? bx : ax;
    const float by = b->y, ay = a->y;
    const float top = ay < by ? by : ay;
    const float a_right = ax + a->z, b_right = bx + b->z;
    const float right = a_right < b_right ? a_right : b_right;
    const float a_bottom = ay + a->w, b_bottom = by + b->w;
    const float bottom = a_bottom < b_bottom ? a_bottom : b_bottom;
    return (right - left <= 0.0f || bottom - top <= 0.0f) ? 0u : 1u;
}

// 0x089AD750 (a0 = an object with a three-word range at +0x12C; nothing): takes the words at +0x12C, +0x130 and +0x134
// out of the object (zeroing them), spills them to the frame (+8, +0xC, +0x10) and passes them to 0x08BF919C (first,
// middle, the frame area), deletes the range the frame holds afterwards (0x08A5BC54(begin, ((end - begin) >> 2) << 2, 4)),
// formats a temp at frame+4 with 0x089B395C(tag 0x08CF6ED8) and assigns it to the string at +0xB8 (0x08A5BAD8) unless
// they are the same object, then releases the temp.
GT_FUNCTION(0x089AD750u, mRenderContext_flush_pending_list, Word, (Game &game, Ptr<mRenderContext> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[4], local_4, 4u);
    const u32 first = self->f12C;
    const u32 middle = self->middle;
    const u32 last = self->last;
    self->f12C = 0u;
    self->middle = 0u;
    self->last = 0u;
    local_4[1] = first;
    local_4[2] = middle;
    local_4[3] = last;
    func_08BF919C(game, first, middle);
    const u32 begin = local_4[1];
    if (begin != 0u) free_memory(game, begin);
    func_089B395C(game, address_of(local_4[0]), &g_empty_holder);
    if (self + 0xB8u != address_of(local_4[0])) gt_core_holder_reset(game, self + 0xB8u, local_4[0]);
    return gt_core_holder_destroy(game, &local_4[0]);
}

// When kind is 4, converts `source`, reads a float from each of four handles and stores an integer object built from them in
// `destination`. Any other kind does nothing and gives 4.
GT_FUNCTION(0x089AD88Cu, MRenderContext_openOSKeyboard, Word, (Game &game, u32 destination, u32 source, u32 kind, Ptr<u32> handles)) {
    if (kind != 4u) return 4u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, text_holder, 0u);
    GT_LOCAL(u32, object_slot, 4u);
    mRenderContext_holder_from(game, &object_slot, source);
    const u32 object = object_slot;
    if (object == 0u) gt_core_null_object_check(game);
    float values[4];
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 handle = handles[index];
        if (handle == 0u) gt_core_null_object_check(game);
        values[index] = call_virtual(game, handle, 0x54u, {handle}).f0;
    }
    const u32 text = func_089A88FC(game);
    adhoc_new_integer_object(game, address_of(text_holder), text);
    if (destination != address_of(text_holder)) gt_core_holder_reset(game, destination, text_holder);
    gt_core_holder_destroy(game, &text_holder);
    return gt_core_holder_destroy(game, &object_slot);
}

// 0x089AD9FC (a0 = an object, a2 = a flag): when the flag is 0, 0x089AB370 fills the frame's +8 record, the word at the
// object's +0xB8 (asserted non-null) is staged at the frame's +0 and assigned through 0x08A76AAC(frame + 4, frame), and the
// replaced holder and both temporaries are released; v0 keeps the caller's value when the flag is set.
GT_FUNCTION(0x089AD9FCu, MRenderContext_getCursorProject, Void, (Game &game, u32 self, u32 source, u32 flag)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (flag != 0u) return;
    GT_LOCAL(u32, record, 8u);
    GT_LOCAL(u32, staged, 4u);
    mRenderContext_holder_from(game, &record, source);
    const Ptr<Object_089AD9FC_object> object = record;
    if (object == 0u) gt_core_null_object_check(game);
    local_0 = object->fB8;
    Holder_copy_2(game, address_of(staged), address_of(local_0));
    if (self != address_of(staged)) gt_core_holder_reset(game, self, staged);
    gt_core_holder_destroy(game, &staged);
    gt_core_holder_destroy(game, &record);
}

// 0x089ADA98: build a handle at sp+8, unwrap it through 0x089AA5A0, release it, and when non-null build the result at
// sp+4 through 0x08969188 and store it.
GT_FUNCTION(0x089ADA98u, MRenderContext_getPrelightWidget, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, handle_slot, 8u);
    GT_LOCAL(u32, result_slot, 4u);
    mRenderContext_holder_from(game, &handle_slot, source);
    const Ptr<Object_08809BB0_1> handle = handle_slot;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 inner = get_prelight_widget_locked(game, handle);
    const u32 result = gt_core_holder_destroy(game, &handle_slot);
    if (inner == 0u) return result;
    local_0 = inner;
    func_08969188(game, &result_slot, address_of(local_0));
    if (destination != address_of(result_slot)) gt_core_holder_reset(game, destination, result_slot);
    return gt_core_holder_destroy(game, &result_slot);
}

// mRenderContext_root_transition(holder *out, _, n, holder): n == 0 reads the setting (get_root_transition) of the context
// mRenderContext_holder_from gives into out; n > 0 stores the held value into it (set_transition_held_object), or resets it
// (clear_idle_transition_object) when nothing is held.
GT_FUNCTION(0x089ADC30u, mRenderContext_root_transition, Void, (Game &game, u32 out, u32 source, u32 n, Ptr<u32> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_089ABDCC_1, local_8, 8u);
    GT_LOCAL(u32, context, 4u);
    if (n == 0u) {
        (void)mRenderContext_holder_from(game, &context, source);
        const Ptr<Object_08809BB0_1> settings = context;
        if (settings == 0u) (void)gt_core_null_object_check(game);
        (void)get_root_transition(game, address_of(local_0), settings);
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        (void)gt_core_holder_destroy(game, &local_0);
        gt_core_holder_destroy(game, &context);
        return;
    }
    if (static_cast<s32>(n) <= 0) return;
    (void)mRenderContext_holder_from(game, &context, source);
    if (*holder == 0u) {
        const Ptr<Object_08809BB0_1> settings = context;
        if (settings == 0u) (void)gt_core_null_object_check(game);
        (void)clear_idle_transition_object(game, settings);
    } else {
        (void)mRootTransition_holder_from(game, &local_8.held_object, holder);
        const Ptr<Object_08809BB0_1> settings = context;
        if (settings == 0u) (void)gt_core_null_object_check(game);
        (void)set_transition_held_object(game, settings, &local_8);
        (void)gt_core_holder_destroy(game, &local_8.held_object);
    }
    gt_core_holder_destroy(game, &context);
}

GT_FUNCTION(0x089AE3C4u, mRenderContext_destroy_and_free, Void, (Game &game, Ptr<Object_089A8CA8> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_089A8CA8_0>(methods_of_mRenderContext);
    gt_libc_free(game, self->fB0);
    gt_libc_free(game, self->buffer);
    clear_circular_holder_list(game, address_of(self->f178));
    const Ptr<Object_089ABBB0_list> vector = address_of(self->visible_children);  // s0
    func_08BF919C(game, vector->begin, vector->end);
    const Ptr<Object_089ABBB0_result> begin = vector->begin;
    const s32 count = static_cast<s32>(vector->f8 - begin) >> 2;
    if (begin != 0u) free_memory(game, begin);
    gt_core_holder_destroy(game, address_of(self->project));
    gt_core_holder_destroy(game, address_of(self->root_transition));
    for (u32 offset = 0x54u; offset >= 0x40u; offset -= 4u) {
        Ptr<Object_089AE3C4_slot> slot = self + offset;
        const u32 held = slot->f0;
        if (held != 0u) gt_core_object_release_weak(game, held);
    }
    {
        Ptr<Object_089AE3C4_vector> vector = address_of(self->f30);
        u32 scratch = frame.at(2u);
        func_08BF8B48(game, vector->f0, vector->f4);
        const u32 begin = vector->f0;
        const s32 count = static_cast<s32>(vector->f8 - begin) >> 2;
        if (begin != 0u) free_memory(game, begin);
    }
    {
        Ptr<Object_089AE3C4_vector_v2> vector = address_of(self->f24);
        u32 scratch = frame.at(1u);
        func_08BF8B48(game, vector->f0, vector->f4);
        const u32 begin = vector->f0;
        const s32 count = static_cast<s32>(vector->f8 - begin) >> 2;
        if (begin != 0u) free_memory(game, begin);
    }
    {
        Ptr<Object_089AE3C4_vector_v3> vector = address_of(self->f18);
        u32 scratch = frame.at(0u);
        func_08BF8B48(game, vector->f0, vector->f4);
        const u32 begin = vector->f0;
        const s32 count = static_cast<s32>(vector->f8 - begin) >> 2;
        if (begin != 0u) free_memory(game, begin);
    }
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

// mRenderContext_reset_render_state(this): +0x70 = 5, +0x108 = 0, +0x10C = 0, byte +0x120 = 1, reserve_pointer_vector(+0x18 / +0x24 / +0x30,
// 10), then the virtual +0x160 of the object at +0xBC (this) when there is one (tail call).
GT_FUNCTION(0x089AF890u, mRenderContext_reset_render_state, Void, (Game &game, Ptr<mRenderContext> self)) {
    self->event_mask = 5u;
    self->f108 = 0u;
    self->f10C = 0u;
    self->f120 = 1u;
    {
        GT_FRAME(0x10u);
        for (const u32 offset : {24u, 36u, 48u}) (void)reserve_pointer_vector(game, self + offset, 10u);
    }
    const u32 object = self->fBC;
    if (object == 0u) return;
    call_slot(game, object, 352u, {object, self});
}

GT_FUNCTION(0x089AF91Cu, mRenderContext_getPageCount, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    constexpr u32 kLock = data_page_list_lock;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, kLock);
    const u32 count = static_cast<u32>(static_cast<s32>(self->navigation_state.f1C - self->navigation_state.rows) >> 2);
    gt_libc_page_heap_heap_unlock(game, kLock);
    return count;
}

// 0x089AF974 (a0 = an object): 0x089AA658(frame, a0) fills the frame, 0x089AF91C(a0) answers a count, and one more is added
// when the object at the frame's +0 (asserted non-null) answers true through both 0x089A717C and 0x089A7120; v0 is that sum.
GT_FUNCTION(0x089AF974u, mRenderContext_getLayerCount, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    get_root_transition(game, address_of(local_0), self);
    const u32 counted = mRenderContext_getPageCount(game, self);
    Ptr<mRootTransition> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    u32 extra = 0u;
    if (mRootTransition_root_window(game, object) != 0u) {
        object = local_0;
        if (object == 0u) gt_core_null_object_check(game);
        extra = is_active(game, object) != 0u ? 1u : 0u;
    }
    gt_core_holder_destroy(game, &local_0);
    return extra + counted;
}

GT_FUNCTION(0x089AFA10u, process_crossing_events, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_088219F8> list, Ptr<Object_089AFA10_2> out)) {
    constexpr u32 kFunctorVtable = methods_08CCFD88;
    constexpr u32 kEntryVtable = methods_08CCEAC8;
    constexpr u32 kEntryHandler = 0x08BF8A30u;
    constexpr u32 kEmptyFunctorVtable = methods_08CCEAB8;
    constexpr u32 kListLock = data_page_list_lock;
    constexpr u32 kFlagLock = data_flag_lock;
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32[2], local_8, 8u);
    const u32 functor = frame.at(0x1Cu);
    const u32 map = frame.at(0x20u);
    const u32 header = frame.at(0x24u);
    put(game, functor, kFunctorVtable);
    put(game, frame.at(0x34u), 0u);
    put(game, header, 0u);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), header);
    put(game, frame.at(0x30u), header);
    const u32 key = mCrossingEvent_the_class(game);
    local_4 = key;
    const Ptr<Object_08B5F174> found = find_event_tree_lower_bound(game, map, address_of(local_4));
    Ptr<Object_08B5F174> node = found;
    if (found == header || local_4 < found->entry.f0) {
        local_8[0] = local_4;
        local_8[1] = 0u;
        node = hint_insert_first_tree_family(game, map, found, address_of(local_8[0]));
    }
    const Ptr<Object_08A5D460> entry = static_cast<u32>(operator_new(game, 0xCu));
    entry->method_table = kEntryVtable;
    entry->function = kEntryHandler;
    entry->adjustment = 0u;
    node->entry.key = entry;
    const Ptr<Object_089771F4> visitor = self->event_listener;
    put(game, functor, kEmptyFunctorVtable);
    dispatch_matching_events(game, visitor, functor);

    const u32 copy = frame.at(0x10u);
    put(game, copy, 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    gt_libc_page_heap_heap_lock(game, kListLock);
    if (copy != list) (void)assign_word_vector(game, copy, pointer_cast<Object_089AFA10_2>(list));
    gt_libc_page_heap_heap_unlock(game, kListLock);

    erase_render_page_word_range(game, pointer_cast<Object_08BF9B6C>(out), pointer_cast<u8>(out->begin), pointer_cast<u8>(out->end));
    const u32 stop = word(game, frame.at(0x14u));
    for (Ptr<Object_08BFB9D8_2> item = word(game, copy); item != stop; ++item) {
        const Ptr<Object_08B01680_1> value = pointer_cast<Object_08B01680_1>(item->element);
        if ((value->flags & 0x200u) != 0u) continue;
        Ptr<Object_08C46F94_1> last = out->end;
        if (last != out->capacity) {
            if (last != 0u) {
                last->f0 = value;
                last = out->end;
            }
            out->end = last + 4u;
        } else {
            insert_word_into_pointer_vector(game, out, out->end, item);
        }
    }
    gt_libc_page_heap_heap_lock(game, kListLock);
    if (list != out) (void)assign_word_vector(game, list, out);
    gt_libc_page_heap_heap_unlock(game, kListLock);
    gt_libc_page_heap_heap_lock(game, kFlagLock);
    self->navigation_state.f24 = 1u;
    gt_libc_page_heap_heap_unlock(game, kFlagLock);
    func_08B1C47C(game);
    func_08BF8B48(game, word(game, copy), word(game, frame.at(0x14u)));
    const u32 data = word(game, copy);
    if (data != 0u) (void)free_memory(game, data);
    put(game, functor, kEmptyFunctorVtable);
    destroy_tree_object_registry(game, functor);
}

// set_widget_focus_locked(first, second): repoint_weak_reference_from_source(first, second) under the lock at 0x08CF4ACC.
GT_FUNCTION(0x089AFF3Cu, set_widget_focus_locked, Void, (Game &game, Ptr<Object_08809BB0_1> first, Ptr<Object_08808D54> second)) {
    constexpr u32 lock = data_state_lock;
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, lock);
    repoint_weak_reference_from_source(game, first, second);
    frame.close();
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
