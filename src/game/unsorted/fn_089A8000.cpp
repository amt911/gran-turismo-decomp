// Functions from 089A8000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089A8864u, mRootTransition_set_on_page_out_start, Word, (Game &game, u32 owner, Ptr<Object_089A8864_1> object)) {
    const u32 member = owner + 0x28u;
    if (member == object) return member;
    return gt_core_holder_reset(game, member, object->f0);
}

GT_FUNCTION(0x089A8880u, mRootTransition_set_on_page_out_end, Word, (Game &game, u32 owner, Ptr<Object_089A8880_1> object)) {
    const u32 member = owner + 0x2Cu;
    if (member == object) return member;
    return gt_core_holder_reset(game, member, object->f0);
}

GT_FUNCTION(0x089A889Cu, mRootTransition_set_on_page_in_start, Word, (Game &game, u32 owner, Ptr<Object_089A889C_1> object)) {
    const u32 member = owner + 0x30u;
    if (member == object) return member;
    return gt_core_holder_reset(game, member, object->f0);
}

GT_FUNCTION(0x089A88B8u, mRenderContext_the_class, Word, (Game &game)) {
    return g_render_context_class;
}

GT_FUNCTION(0x089A88C4u, mRenderContext_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_render_context_class = result;
    return result;
}

GT_FUNCTION(0x089A88E8u, mRenderContext_forget_class, Word, (Game &game)) {
    g_render_context_class = 0u;
    return ((data_render_context_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089A88F4u, mRenderContext_holder_class, Word, (Game &game)) {
    return mRenderContext_the_class(game);
}

GT_FUNCTION(0x089A88FCu, func_089A88FC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x089A8904u, func_089A8904, Void, (Game &)) {
}

GT_FUNCTION(0x089A8918u, mRenderContext_transition, Void, (Game &)) {
}

GT_FUNCTION(0x089A8970u, func_089A8970, Void, (Game &)) {
}

// func_089A8978(a, b): update_node_tree(b, a).
GT_FUNCTION(0x089A8978u, func_089A8978, Void, (Game &game, Ptr<Object_08809BB0_1> a, Ptr<Object_08808D54> object)) {
    update_node_tree(game, object, a);
}

GT_FUNCTION(0x089A8988u, func_089A8988, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return bits(self->navigation_state.step_scale);
}

GT_FUNCTION(0x089A8990u, func_089A8990, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_089A8990_1> value)) {
    bits(self->navigation_state.step_scale) = value;
}

GT_FUNCTION(0x089A8998u, func_089A8998, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 value)) {
    self->f124 = value;
}

// relink_to_owner(this, owner): resets the link state (+0x118..+0x14C) and re-links this to owner
// (relink_child_to_owner) in stage 2 with the mode func_089A8988 had; owners flagged like relink_child_to_owner wants
// first get a stage-1 pass in mode 0.
GT_FUNCTION(0x089A89A0u, relink_to_owner, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_08808D54> owner)) {
    self->f138 = 1u;
    self->drawn = 0u;
    for (const u32 at : {284u, 316u, 320u, 324u, 332u, 328u}) put(game, self + at, 0u);
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089A8990_1> mode = func_089A8988(game, self);
        if ((owner->state_flags & 0x8000u) != 0u || (owner->layout_flags & 64u) != 0u) {
            (void)func_089A8990(game, self, 0u);
            (void)func_089A8998(game, self, 1u);
            (void)relink_child_to_owner(game, owner, self);
        }
        (void)func_089A8990(game, self, mode);
        func_089A8998(game, self, 2u);
    }
    relink_child_to_owner(game, owner, self);
}

GT_FUNCTION(0x089A8A68u, func_089A8A68, Word, (Game &, Ptr<Object_08809BB0_1> self)) {
    return self + 160u;
}

GT_FUNCTION(0x089A8A70u, func_089A8A70, Void, (Game &)) {
}

// Widens two boxes: the pointers a1 and a2 (each two floats after the 0x089A8A68 answer's +0 / +4 / +8 / +0xC words) take the maximum
// of their low / high parts and then the minimum of the sums, exactly as asm 089A8A78 does.
GT_FUNCTION(0x089A8A78u, clamp_point_to_rect, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<float> low, Ptr<float> high)) {
    GT_FRAME(0x10u);
    const Ptr<Vector4> source = func_089A8A68(game, self);
    const float source0 = source->x;
    if (*low < source0) *low = source0;
    const float source1 = source->y;
    if (*high < source1) *high = source1;
    const float sum_low = source->x + source->z;
    if (sum_low < *low) *low = sum_low;
    const float sum_high = source->y + source->w;
    if (sum_high < *high) *high = sum_high;
}

GT_FUNCTION(0x089A8B18u, func_089A8B18, Void, (Game &)) {
}

GT_FUNCTION(0x089A8BD4u, func_089A8BD4, Word, (Game &, u32 self)) {
    return self + 160u;
}

// clear_state_fields(this): clears the state bytes and words it owns.
GT_FUNCTION(0x089A8C24u, clear_state_fields, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    self->f151 = 0u;
    self->drawn = 0u;
    self->tex_blur_x = 0.0f;
    self->tex_blur_y = 0.0f;
    self->f152 = 0u;
    self->f150 = 0u;
}

GT_FUNCTION(0x089A8C40u, forward_value_to_delegate, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 a1)) {
    const Ptr<Object_089E02C4_2> delegate = self->delegate;
    if (delegate == 0u) return;
    // v0 holds the delegate's vtable at the jump (`lw v0, 0(v1)`): an empty virtual returns it, not self.
    const Ptr<Object_089A8C40_answer> answer = delegate->answer;
    const u32 method = answer->f24;
    call_address(game, method, {delegate, self, a1});
}

// has_current_item(this) -> 1 when the flag byte at +0x60 is set and the index at +0x5C isn't negative.
GT_FUNCTION(0x089A8C70u, has_current_item, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    u32 valid = 1u;
    if (self->navigation_state.f48 == 0u) {
        valid = 0u;
    } else if (static_cast<s32>(bits(self->navigation_state.rest_limit)) < 0) {
        valid = 0u;
    }
    return valid;
}

// func_089A8C94(this) -> &this->items58[this->index5C] (stride 0x10).
GT_FUNCTION(0x089A8C94u, func_089A8C94, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return self->navigation_state.f40 + (bits(self->navigation_state.rest_limit) << 4);
}

GT_FUNCTION(0x089A8CA8u, func_089A8CA8, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CB0u, func_089A8CB0, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CB8u, func_089A8CB8, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CC0u, func_089A8CC0, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CC8u, func_089A8CC8, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CD0u, func_089A8CD0, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CD8u, func_089A8CD8, Void, (Game &)) {
}

// has_flag_and_value(this) -> whether the flag byte at +0x138 and the word at +0x13C are both set.
GT_FUNCTION(0x089A8CE0u, has_flag_and_value, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return (self->f138 != 0u && self->f13C != 0u) ? 1u : 0u;
}

GT_FUNCTION(0x089A8D04u, func_089A8D04, Void, (Game &)) {
}

// forward_car_to_delegate / forward_value_to_delegate(this, arg): the delegate at +0x64 / +0x11C, virtual +0x8 / +0x24.
GT_FUNCTION(0x089A8D0Cu, forward_car_to_delegate, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_08808D54> car)) {
    const Ptr<Object_089A8990_1> delegate = bits(self->navigation_state.step_scale);
    if (delegate == 0u) return;
    // v0 holds the delegate's vtable at the jump (`lw v0, 0(v1)`): an empty virtual returns it, not self.
    const Ptr<Object_089A8D0C_answer> answer = delegate->answer;
    const u32 method = answer->method;
    call_address(game, method, {delegate, self, car});
}

// mRenderContext_getCurrentTime(this) -> the unsigned 64-bit count at +0x108 converted to float (compare_signed_int64 /
// convert_int64_to_float), divided by 60.
GT_FUNCTION(0x089A8DFCu, mRenderContext_getCurrentTime, Float, (Game &game, Ptr<Object_08809BB0_1> self)) {
    const u32 low = self->time_low;
    const u32 high = self->time_high;
    GT_FRAME(0x10u);
    float value;
    if (static_cast<s32>(compare_signed_int64(game, low, high, 0u, 0u)) > 0) {
        value = convert_int64_to_float(game, low, high);
    } else {
        const u32 half_low = (low & 1u) | (high << 31) | (low >> 1);
        value = convert_int64_to_float(game, half_low, high >> 1);
        value = value + value;
    }
    return value / 60.0f;
}

GT_FUNCTION(0x089A8E8Cu, func_089A8E8C, Float, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return self->delta_time;
}

GT_FUNCTION(0x089A8E94u, func_089A8E94, Float, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return hot::psp_mul(self->delta_time, 60.0f);
}

GT_FUNCTION(0x089A8EA8u, func_089A8EA8, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return self->navigation_state.f48;
}

// pop_stacked_item(this): when func_089A8EA8(this) allows it, pops the stack of 16-byte items
// (+0x58 items, +0x5C count): calls the virtual at +0x144 with the new top item, or the one at
// +0x140 when the stack became empty.
GT_FUNCTION(0x089A8EB0u, pop_stacked_item, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        if ((result = func_089A8EA8(game, self)) == 0u) return result;
    }
    const u32 count = bits(self->navigation_state.rest_limit) - 1u;
    bits(self->navigation_state.rest_limit) = count;
    const Ptr<Object_08988F44_answer> vtable = self->method_table;
    if (static_cast<s32>(count) >= 0) {
        return call_table(game, vtable, 0x144u, {self, self->navigation_state.f40 + (count << 4)}).v0;
    } else {
        return call_table(game, vtable, 0x140u, {self}).v0;
    }
}

GT_FUNCTION(0x089A8F2Cu, func_089A8F2C, Void, (Game &game, Ptr<Object_089A8F2C> self, u32 value)) {
    self->f60 = value;
}

GT_FUNCTION(0x089A8FF4u, func_089A8FF4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x089A8FFCu, func_089A8FFC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x089A9004u, func_089A9004, Void, (Game &)) {
}

GT_FUNCTION(0x089A91BCu, func_089A91BC, Void, (Game &)) {
}

GT_FUNCTION(0x089A91C4u, func_089A91C4, Void, (Game &)) {
}

GT_FUNCTION(0x089A91CCu, func_089A91CC, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    return self->f124;
}

GT_FUNCTION(0x089A930Cu, func_089A930C, Word, (Game &game, Ptr<Object_089A930C> self, u32 key)) {
    return destroy_nodes_of_class_locked(game, self->nodes, key);
}

GT_FUNCTION(0x089A9314u, func_089A9314, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 key)) {
    remove_matching_events(game, self->event_listener, key);
}

GT_FUNCTION(0x089A931Cu, func_089A931C, Void, (Game &game, Ptr<Object_08809BB0_1> self, u32 key)) {
    dispatch_matching_events(game, self->event_listener, key);
}

GT_FUNCTION(0x089A9324u, func_089A9324, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<u32> holder)) {
    push_event(game, self->event_listener, holder);
}

// Cuts two rectangles (left x, y at 4, right x at 8, y at 0xC) into the same number of columns, one more than the whole 64s in the first one's width, and
// hands two arrays of 2-float points on the stack to the method at 0x10C of `self`: for each column edge, the edge with each of the two y of its rectangle.
// When that whole count is not 1 to 7, the method gets the two rectangles themselves instead.
GT_FUNCTION(0x089A932Cu, draw_rectangles_in_columns, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Vector4> first_rect, Ptr<Vector4> second_rect)) {
    GT_FRAME(0x130u);
    float first_x = first_rect->x;
    const float width = first_rect->z - first_x;
    const u32 whole_64s = truncated_word(hot::psp_mul(width, std::bit_cast<float>(0x3C800000u)));
    const u32 columns = whole_64s + 1u;
    if (!((whole_64s - 1u) < 7u)) {
        call_slot(game, self, 0x10Cu, {self, g_08C8CC00, 2u, first_rect, second_rect, 0u});
        return;
    }
    const float divisor = static_cast<float>(signed_of(columns));
    float second_x = second_rect->x;
    const float second_width = second_rect->z - second_x;
    const float first_y = first_rect->y;
    const float first_end_y = first_rect->w;
    const float first_step = width / divisor;
    const float second_step = second_width / divisor;
    const float second_end_y = second_rect->w;
    const float second_y = second_rect->y;
    u32 points = 0u;
    u32 odd_offset = 8u;
    u32 edges = 0u;
    const u32 second_points = frame.at(0x90u);
    for (;;) {
        const u32 even_offset = points << 3;
        ++edges;
        put_float(game, frame.at(even_offset), first_x);
        points += 2u;
        put_float(game, frame.at(even_offset + 4u), first_end_y);
        put_float(game, second_points + even_offset, second_x);
        put_float(game, second_points + even_offset + 4u, second_end_y);
        put_float(game, frame.at(odd_offset), first_x);
        first_x = first_x + first_step;
        put_float(game, frame.at(odd_offset + 4u), first_y);
        put_float(game, second_points + odd_offset, second_x);
        second_x = second_x + second_step;
        odd_offset += 0x10u;
        put_float(game, second_points + odd_offset - 0x10u + 4u, second_y);
        if (signed_of(columns) < signed_of(edges)) break;
    }
    call_slot(game, self, 0x10Cu, {self, g_quad_texture, points, frame.at(0u), second_points, 0u});
}

// lay_out_text_with_entry_value(this, holder *h): lay_out_text_with_value(the global renderer, *h, &current entry + 0x10).
GT_FUNCTION(0x089A9478u, lay_out_text_with_entry_value, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<u32> holder)) {
    constexpr u32 kRenderer = &g_game_global;
    const Ptr<Object_08A4CDD8> renderer = word(game, kRenderer);
    const Ptr<Object_0880D054_2> held = *holder;
    u32 extra;
    {
        GT_FRAME(0x10u);
        extra = func_089A8B20(game, self);
    }
    lay_out_text_with_value(game, renderer, held, extra);
}

// copy_four_words_to_self_block(this, v): the 4 words +0xA0.. copied from v unless v is that very block.
GT_FUNCTION(0x089A94B8u, copy_four_words_to_self_block, Void, (Game &game, Ptr<Object_089A94B8> self, Ptr<Object_089A94B8_1> source)) {
    const Ptr<Object_089A94B8_block> block = address_of(self->block);
    if (block == source) return;
    const u32 w3 = source->fC;
    const u32 w0 = source->f0;
    const u32 w1 = source->f4;
    const u32 w2 = source->f8;
    block->f0 = w0;
    block->fC = w3;
    block->f4 = w1;
    block->f8 = w2;
}

// clear_list_locked(this): empties the list at +0x178 (clear_circular_holder_list) under kLock49DC.
GT_FUNCTION(0x089A9570u, clear_list_locked, Void, (Game &game, Ptr<Object_08809BB0_1> owner)) {
    constexpr u32 kLock49DC = data_holder_list_lock;
    const Ptr<Object_08BF8B64> head = owner + 0x178u;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kLock49DC);
        const Ptr<Object_08BF8B64> answer = head->next;
        if (answer != head) {
            clear_circular_holder_list(game, head);
            head->next = head;
            head->prev = head;
        }
    }
    gt_libc_page_heap_heap_unlock(game, kLock49DC);
}

// find_flagged_descendant(node) -> the first node at or under node (children +0xF4, next func_08968A38, only while
// virtual +0x19C allows) with bit 24 of +0xE0 set, else 0.
GT_FUNCTION(0x089A95D0u, find_flagged_descendant, Word, (Game &game, Ptr<Object_08808D54> node)) {
    if ((node->state_flags & 0x1000000u) != 0u) {
        return node;
    }
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (call_pointer(game, node->method_table->f19C, {node}).v0 != 0u) {
        for (Ptr<Object_08808D54> child = node->child_list.fC; child != 0u; child = func_08968A38(game, child)) {
            if (const u32 found = find_flagged_descendant(game, child); found != 0u) {
                result = found;
                break;
            }
        }
    }
    return result;
}

// draw_rounded_rectangle(drawer, uv_source, colour_source, f12 = width, f13 = height, f14 = radius): draws a rectangle, rounded
// when radius > 0, through the drawer's slot 0x10C(drawer, mode, count, points, uvs or 0, colours or 0). The corner
// table (0x08CF4B08 -> 0x08CF4B0C: (0, 0), then compute_cosine_2 / compute_sine_2 of 0 .. 7 pi/16, then (0, 1)) is built
// once under the guard 0x08CF4AF8 (and a second, empty guard 0x08CF4B00). A rounded rectangle is four 10-point fans
// (corner centres inset by the radius, clamped to half the smaller side) plus the 14- or 6-point fill of the middle,
// each point's uv / colour sampled by interpolate_quad_point_2d / interpolate_quad_vector at its position over the size (mode word
// 0x08C8CC10). A square one is a 6-point fan with the source's four uvs / colours (Vector4_assign) around a sampled centre,
// or a 4-point strip (mode 0x08C8CC14) without colours.
GT_FUNCTION(0x089A9654u, draw_rounded_rectangle, Void, (Game &game, Ptr<Object_08809BB0_1> drawer, Ptr<Object_089A9654_1> uv_source, u32 colour_source, float width, float height, float radius)) {
    if (width <= 0.0f || height <= 0.0f) return;
    GT_FRAME(0x260u);
    const auto sp = [&](std::uint32_t offset) { return frame.at(offset); };
    put(game, sp(0x1F4u), drawer);
    const auto draw = [&](std::uint32_t object, std::uint32_t mode, std::uint32_t count, std::uint32_t points,
                          std::uint32_t uvs, std::uint32_t colours) {
        call_virtual(game, object, 0x10Cu, {object, mode, count, points, uvs, colours});
    };
    const auto sample_uv = [&](std::uint32_t out, float x, float y) {
        interpolate_quad_point_2d(game, out, uv_source, x / width, y / height);
    };
    const auto sample_colour = [&](std::uint32_t out, float x, float y) {
        interpolate_quad_vector(game, out, colour_source, x / width, y / height);
    };
    const float half_width = psp_mul(width, 0.5f);
    const float half_height = psp_mul(height, 0.5f);
    if (!(0.0f < radius)) {
        if (colour_source != 0u) {
            const float fan[12] = {half_width, half_height, 0.0f, 0.0f, width, 0.0f, width, height, 0.0f, height, 0.0f, 0.0f};
            for (std::uint32_t k = 0u; k < 12u; ++k) put_float(game, sp(0xA0u + k * 4u), fan[k]);
            for (std::uint32_t k = 0u; k < 0x60u; k += 4u) put_float(game, sp(0x30u + k), 1.0f);
            if (uv_source != 0u) {
                sample_uv(sp(0u), float_at(game, sp(0xA0u)), float_at(game, sp(0xA4u)));
                for (std::uint32_t k = 0u; k < 0x20u; k += 4u) put_float(game, sp(8u + k), float_at(game, uv_source + k));
                put_float(game, sp(0x28u), uv_source->u);
                put_float(game, sp(0x2Cu), uv_source->v);
            }
            sample_colour(sp(0x30u), float_at(game, sp(0xA0u)), float_at(game, sp(0xA4u)));
            for (std::uint32_t k = 0u; k < 4u; ++k) Vector4_assign(game, sp(0x40u + k * 0x10u), colour_source + k * 0x10u);
            Vector4_assign(game, sp(0x80u), colour_source);
            draw(word(game, sp(0x1F4u)), g_rounded_rect_texture, 6u, sp(0xA0u), uv_source != 0u ? sp(0u) : 0u, sp(0x30u));
            return;
        }
        const float strip[8] = {0.0f, 0.0f, width, 0.0f, 0.0f, height, width, height};
        for (std::uint32_t k = 0u; k < 8u; ++k) put_float(game, sp(k * 4u), strip[k]);
        if (uv_source != 0u) {
            constexpr std::uint32_t kOrder[8] = {0u, 4u, 8u, 0xCu, 0x18u, 0x1Cu, 0x10u, 0x14u};
            for (std::uint32_t k = 0u; k < 8u; ++k) put_float(game, sp(0xA0u + k * 4u), float_at(game, uv_source + kOrder[k]));
            draw(word(game, sp(0x1F4u)), g_quad_texture, 4u, sp(0u), sp(0xA0u), 0u);
        } else {
            draw(word(game, sp(0x1F4u)), g_quad_texture, 4u, sp(0u), 0u, 0u);
        }
        return;
    }
    const float limit = half_width < half_height ? half_width : half_height;
    if (!(radius < limit)) radius = limit;
    const float inner_width = width - radius;
    const float inner_height = height - radius;
    if (static_cast<std::int8_t>(g_rounded_rect2_is_ready->is_initialized) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_rounded_rect2_is_ready))) != 0u) {
        cxa_guard_release(game, &g_rounded_rect2_is_ready);
    }
    if (static_cast<std::int8_t>(g_rounded_rect_is_ready->is_initialized) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_rounded_rect_is_ready))) != 0u) {
        constexpr std::uint32_t kTable = &g_rounded_rectangle_table_data;
        put_float(game, kTable + 4u, 0.0f);
        put_float(game, kTable, 0.0f);
        float angle = 0.0f;
        for (std::uint32_t entry = kTable + 8u; entry != kTable + 0x48u; entry += 8u) {
            const float second = compute_sine_2(game, angle);
            const float first = compute_cosine_2(game, angle);
            angle = angle + std::bit_cast<float>(0x3E490FD8u);
            put_float(game, entry, first);
            put_float(game, entry + 4u, second);
        }
        put_float(game, kTable + 0x4Cu, 1.0f);
        put(game, kTable + 0x48u, 0u);
        g_rounded_rectangle_table_ptr = kTable;
        cxa_guard_release(game, &g_rounded_rect_is_ready);
    }
    put(game, sp(0x1F8u), sp(0x110u));
    put(game, sp(0x1FCu), g_rounded_rect_texture);
    const std::uint32_t colours = sp(0x110u);
    for (std::uint32_t k = 0u; k < 0xE0u; k += 4u) put_float(game, colours + k, 1.0f);
    const float centres[8] = {radius, radius, inner_width, radius, inner_width, inner_height, radius, inner_height};
    for (std::uint32_t k = 0u; k < 8u; ++k) put_float(game, sp(k * 4u), centres[k]);
    const std::uint32_t points = sp(0x30u);
    const std::uint32_t uvs = sp(0xA0u);
    for (std::uint32_t corner = 0u; corner < 4u; ++corner) {
        const float cx = float_at(game, sp(corner * 8u));
        const float cy = float_at(game, sp(corner * 8u + 4u));
        const std::uint32_t colour_out = word(game, sp(0x1F8u));
        const std::uint32_t sign = data_corner_signs + corner * 8u;
        for (std::uint32_t i = 0u; i < 10u; ++i) {
            const std::uint32_t entry = g_rounded_rectangle_table_ptr + i * 8u;
            const float x = psp_mul(psp_mul(radius, float_at(game, entry)), float_at(game, sign)) + cx;
            const float y = psp_mul(psp_mul(float_at(game, entry + 4u), radius), float_at(game, sign + 4u)) + cy;
            put_float(game, points + i * 8u, x);
            put_float(game, points + i * 8u + 4u, y);
            if (uv_source != 0u) sample_uv(uvs + i * 8u, x, y);
            if (colour_source != 0u) sample_colour(colour_out + i * 0x10u, float_at(game, points + i * 8u), float_at(game, points + i * 8u + 4u));
        }
        draw(word(game, sp(0x1F4u)), word(game, sp(0x1FCu)), 10u, points, uv_source != 0u ? uvs : 0u, colour_source != 0u ? word(game, sp(0x1F8u)) : 0u);
    }
    std::uint32_t count = 0u;
    std::vector<std::pair<std::uint32_t, float>> fill;
    if (radius < half_width) {
        if (radius < half_height) {
            count = 14u;
            fill = {{0x30, half_width}, {0x34, half_height}, {0x78, inner_width}, {0x94, inner_height}, {0x9C, radius},
                    {0x38, 0.0f}, {0x3C, radius}, {0x40, radius}, {0x44, radius}, {0x48, radius}, {0x4C, 0.0f},
                    {0x50, inner_width}, {0x54, 0.0f}, {0x58, inner_width}, {0x5C, radius}, {0x60, width}, {0x64, radius},
                    {0x68, width}, {0x6C, inner_height}, {0x70, inner_width}, {0x74, inner_height}, {0x7C, height},
                    {0x80, radius}, {0x84, height}, {0x88, radius}, {0x8C, inner_height}, {0x90, 0.0f}, {0x98, 0.0f}};
        } else {
            count = 6u;
            fill = {{0x30, half_width}, {0x34, half_height}, {0x48, inner_width}, {0x58, radius}, {0x38, radius},
                    {0x3C, 0.0f}, {0x40, inner_width}, {0x44, 0.0f}, {0x4C, height}, {0x50, radius}, {0x54, height},
                    {0x5C, 0.0f}};
        }
    } else if (radius < half_height) {
        count = 6u;
        fill = {{0x30, half_width}, {0x34, half_height}, {0x54, inner_height}, {0x5C, radius}, {0x38, 0.0f},
                {0x3C, radius}, {0x40, width}, {0x44, radius}, {0x48, width}, {0x4C, inner_height}, {0x50, 0.0f},
                {0x58, 0.0f}};
    }
    put(game, sp(0x1F0u), count);
    for (const auto &[offset, value] : fill) put_float(game, sp(offset), value);
    if ((uv_source != 0u || colour_source != 0u) && word(game, sp(0x1F0u)) > 0u) {
        std::uint32_t colour_out = word(game, sp(0x1F8u));
        std::uint32_t iteration = 0u;
        do {
            const std::uint32_t point_offset = points + iteration * 8u;
            if (uv_source != 0u) sample_uv(uvs + iteration * 8u, float_at(game, point_offset), float_at(game, point_offset + 4u));
            if (colour_source != 0u) sample_colour(colour_out, float_at(game, point_offset), float_at(game, point_offset + 4u));
            ++iteration;
            colour_out += 0x10u;
        } while (word(game, sp(0x1F0u)) != iteration);
    }
    const std::uint32_t fill_colours = colour_source != 0u ? word(game, sp(0x1F8u)) : 0u;
    put(game, sp(0x1F8u), fill_colours);
    draw(word(game, sp(0x1F4u)), g_rounded_rect_texture, word(game, sp(0x1F0u)), points, uv_source != 0u ? uvs : 0u, fill_colours);
}

// remove_from_slot_vector(this, x): clears every slot equal to x in the vector at +0x12C; when it held something and
// is now all empty, erase_slot_vector_word_range(vector, begin, end) empties it.
GT_FUNCTION(0x089A9DDCu, remove_from_slot_vector, Void, (Game &game, Ptr<Object_08809C08_1> self, Ptr<mRenderControl> x)) {
    const Ptr<Object_08BF9054> vec = address_of(self->slot_vector);
    Ptr<Object_089A9DDC_begin> begin = vec->begin;
    Ptr<u8> end = vec->end;
    bool all_empty = begin != end;
    u32 i = 0;
    for (; i < static_cast<u32>(static_cast<s32>(end - begin) >> 2); ++i) {
        if (begin->slots[i] == x) {
            begin->slots[i] = 0u;
            end = vec->end;
            begin = vec->begin;
        }
        if (begin->slots[i] != 0u) all_empty = false;
    }
    // erase_slot_vector_word_range is erase(vector, first, last): the original leaves begin / end in a1 / a2.
    if (all_empty) erase_slot_vector_word_range(game, vec, pointer_cast<u8>(begin), end);
}

// --- 0x089A9E58 ---------------------------------------------------------------------------------------------------
// (self = a0, pairs = a1, extra = a2, f12 = a scale): builds two point pairs and hands them to the virtual at vtable
// +0x10C of self. With a positive scale: the direction from pairs[0]/pairs[1] to pairs[2]/pairs[3] times the scale
// halved and divided by its length gives (step_x, step_y), and two steps along pairs (8 bytes each, two points per
// step: (x + step_y, y - step_x) then (x - step_y, y + step_x)) fill frame +0..+0x1F while extra's 16-byte records
// fill frame +0x20..+0x3F; the call gets (self, word 0x08C8CC14, 4, frame, extra ? frame + 0x20 : 0). Otherwise the
// frame gets extra's first and second records around pairs' two points and the call gets (self, word 0x08C8CC24, 2,
// frame + 0x20, extra ? frame : 0). v0 = that answer. The register spins before each block only spend time.
GT_FUNCTION(0x089A9E58u, draw_thick_line, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<float> pairs, Ptr<Object_089A9E58_2> extra, float scale)) {
    GT_FRAME(0x50u);
    if (0.0f < scale) {
        const float first_x = *pairs;
        const float first_y = pairs[1u];
        const float delta_x = pairs[2u] - first_x;
        const float delta_y = pairs[3u] - first_y;
        const float factor = (scale * 0.5f) / std::sqrt(hot::psp_mul(delta_x, delta_x) + hot::psp_mul(delta_y, delta_y));
        const float step_x = hot::psp_mul(delta_x, factor);
        const float step_y = hot::psp_mul(delta_y, factor);
        for (u32 i = 0u; i != 4u; i += 2u) {
            const u32 slot = i << 3;
            const u32 next = (i + 1u) << 3;  // extra + 0, then extra + 0x10
            if (extra != 0u) {
                put_float(game, frame.at(0x20u) + slot, extra->f0[i].f0);
                put_float(game, frame.at(0x24u) + slot, extra->f0[i].f4);
            }
            const float x = pairs[i];
            const float y = pairs[i + 1u];
            put_float(game, frame.at(0u) + slot, step_y + x);
            put_float(game, frame.at(4u) + slot, y - step_x);
            if (extra != 0u) {
                put_float(game, frame.at(0x20u) + next, extra->f0[i + 1u].f0);
                put_float(game, frame.at(0x24u) + next, extra->f0[i + 1u].f4);
            }
            put_float(game, frame.at(0u) + next, x - step_y);
            put_float(game, frame.at(4u) + next, step_x + y);
        }
        const u32 target = self->method_table->draw_method;
          // v0 holds the `lui` half when the `jalr` runs
        call_address(game, target, {self, g_quad_texture, 4u, frame.at(0u), extra == 0u ? 0u : frame.at(0x20u), 0u});
    } else {
        if (extra != 0u) {
            put_float(game, frame.at(0u), extra->f0[0u].f0);
            put_float(game, frame.at(4u), extra->f0[0u].f4);
        }
        put_float(game, frame.at(0x20u), *pairs);
        put_float(game, frame.at(0x24u), pairs[1u]);
        if (extra != 0u) {
            put_float(game, frame.at(8u), extra->f0[2u].f0);
            put_float(game, frame.at(0xCu), extra->f0[2u].f4);
        }
        put_float(game, frame.at(0x2Cu), pairs[3u]);
        put_float(game, frame.at(0x28u), pairs[2u]);
        const u32 target = self->method_table->draw_method;
          // v0 holds the `lui` half when the `jalr` runs
        call_address(game, target, {self, g_08C8CC24, 2u, frame.at(0x20u), extra == 0u ? 0u : frame.at(0u), 0u});
    }
}

// 0x089AA038: intersect two rectangles (the second one from 0x089A8B98), write the result through a1 and answer
// whether it has an area.
GT_FUNCTION(0x089AA038u, get_clipped_rect, Word, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Vector4> out)) {
    GT_FRAME(0x20u);
    u32 result = 0u;
    if (has_current_item(game, self) != 0u) {
        const Ptr<Vector4> first = func_089A8C94(game, self);
        const Ptr<Vector4> second = func_089A8B98(game, self);
        const float other_x0 = second->x;
        const float own_x0 = first->x;
        const float left = (own_x0 < other_x0) ? other_x0 : own_x0;
        const float other_y0 = second->y;
        const float own_y0 = first->y;
        const float top = (own_y0 < other_y0) ? other_y0 : own_y0;
        float width = own_x0 + first->z;
        const float other_width = other_x0 + second->z;
        width = (width < other_width) ? width : other_width;
        float height = own_y0 + first->w;
        const float other_height = other_y0 + second->w;
        const float bottom = (height < other_height) ? height : other_height;
        // The width is shortened by `left` on both branches of the asm; only `bottom` is picked.
        width = width - left;
        height = bottom - top;
        if (width <= 0.0f || height <= 0.0f) {
            width = 0.0f;
            height = 0.0f;
        }
        put_float(game, frame.at(0), left);
        put_float(game, frame.at(4), top);
        put_float(game, frame.at(8), width);
        put_float(game, frame.at(0xCu), height);
        if (out != frame.at(0)) {
            out->x = left;
            out->y = top;
            out->z = width;
            out->w = height;
        }
        // `c.le.s` of the asm is false for a NaN, which therefore counts as an area.
        if (!(out->z <= 0.0f)) result = !(out->w <= 0.0f) ? 1u : 0u;
    } else {
        const Ptr<Vector4> source = func_089A8B98(game, self);
        result = 1u;
        if (source != out) {
            const float at_c = source->w;
            const float at_0 = source->x;
            const float at_4 = source->y;
            const float at_8 = source->z;
            out->w = at_c;
            out->x = at_0;
            out->y = at_4;
            out->z = at_8;
        }
    }
    return result;
}

// Draws a sequence of point pairs on an object, using an optional handle record, value, and scale.
GT_FUNCTION(0x089AA334u, draw_line_segments, Void, (Game &game, Ptr<Object_08809BB0_1> object, Ptr<Object_089A90B4_1> points, u32 count, u32 value, Ptr<Object_089AA334_4> handle_address, float scale)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    local_34 = value;
    const Ptr<Object_089E4BC4> handle = handle_address->handle;
    local_30 = 0u;
    if (handle != 0u) {
        const u32 record = frame.at(0x10u);
        func_089E4BC4(game, handle, record, 0u);
        object->drawn = 1u;
        put(game, frame.at(0x30u), record);
        object->delegate = pointer_cast<Object_089E02C4_2>(handle_address->handle);
    }
    call_virtual(game, object, 0x150u, {object});
    const s32 last = static_cast<s32>(count) - 1;
    if (last > 0) {
        s32 done = 0;
        do {
            u32 source = points;
            u32 target = frame.at(0u);
            for (u32 pair = 0u; pair != 2u; ++pair) {
                multiply_vector2_componentwise(game, target, source, local_34);
                target += 8u;
                source += 8u;
            }
            done += 2;
            draw_thick_line(game, object, frame.at(0u), local_30, scale);
            ++points;
        } while (done < last);
    }
    call_virtual(game, object, 0x154u, {object});
}

// get_first_live_link(this) -> this->ptr40 when it and its +4 word are set, else NULL; under the lock at 0x08CF4ACC.
GT_FUNCTION(0x089AA48Cu, get_first_live_link, Word, (Game &game, Ptr<Object_089AA48C> self)) {
    constexpr u32 kStateLock = data_state_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    const Ptr<Object_089AA48C_result> link = self->first_link;
    const Ptr<Object_089AA48C_result> result = (link != 0u && link->f4 != 0u) ? link : nullptr;
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
    return result;
}

GT_FUNCTION(0x089AA4E8u, get_locked_weak_reference, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    constexpr u32 kStateLock = data_state_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    const Ptr<Object_08808D54> link = self->navigation_state.row_count;
    const Ptr<Object_08808D54> result = (link != 0u && link->f4 != 0u) ? link : nullptr;
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
    return result;
}

GT_FUNCTION(0x089AA544u, get_grabbed_widget_locked, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    constexpr u32 kLock4ACC = data_state_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLock4ACC);
    Ptr<Object_089AA544_result> object = self->navigation_state.constraint_count;
    if (object != 0u && object->f4 == 0u) object = 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kLock4ACC);
    return object;
}

GT_FUNCTION(0x089AA5A0u, get_prelight_widget_locked, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    constexpr u32 kStateLock = data_state_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    const Ptr<Object_089AA5A0_result> link = self->navigation_state.f2C;
    const Ptr<Object_089AA5A0_result> result = (link != 0u && link->f4 != 0u) ? link : nullptr;
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
    return result;
}

// Live objects read under a mutex: get_locked_live_object (+0x48, kLock4ACC), get_live_attached_object_2 (+0x1C, kLockF450).
GT_FUNCTION(0x089AA5FCu, get_locked_live_object, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    constexpr u32 kLock4ACC = data_state_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLock4ACC);
    Ptr<Object_089AA5FC_result> object = self->navigation_state.max_count;
    if (object != 0u && object->f4 == 0u) object = 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kLock4ACC);
    return object;
}

// get_root_transition(out, source) -> out, after func_089A6A68(out, &source->member68) under the lock at 0x08CF4ACC.
GT_FUNCTION(0x089AA658u, get_root_transition, Void, (Game &game, u32 out, Ptr<Object_08809BB0_1> source)) {
    constexpr u32 kStateLock = data_state_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    (void)func_089A6A68(game, out, source + 0x68u);
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
}

// mRenderContext_getCurrentPage(this) -> the first element of the list +0x30..+0x34 (0 when empty), under kLock4AA4.
GT_FUNCTION(0x089AA6B0u, mRenderContext_getCurrentPage, Word, (Game &game, Ptr<Object_089AA6B0> self)) {
    constexpr u32 kLock4AA4 = data_page_list_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLock4AA4);
    const Ptr<Object_089AA6B0_first> first = self->f30;
    const u32 result = first != self->end ? u32(first->page) : 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kLock4AA4);
    return result;
}

GT_FUNCTION(0x089AA910u, mRenderContext_get_cursor_visible, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    constexpr u32 kStateLock = data_state_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    const u32 value = self->cursor_visible;
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
    return value;
}

// get_locked_float_pair(this, float *a, float *b): *a, *b = the floats at +0xE4, +0xE8, under a lock.
GT_FUNCTION(0x089AA95Cu, get_locked_float_pair, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_089AA95C_1> a, Ptr<Object_089AA95C_2> b)) {
    constexpr u32 kPairLock = data_position_pair_lock;
    {
        GT_FRAME(0x20u);
        (void)gt_libc_page_heap_heap_lock(game, kPairLock);
    }
    a->x = self->locked_first;
    b->y = self->locked_second;
    gt_libc_page_heap_heap_unlock(game, kPairLock);
}

// mRenderContext_getRootWindow(this) -> the topmost element of the stack (+0x24 bottom, +0x28 top) whose flags at
// +0x138 have 0x100 set, or NULL; under a lock.
GT_FUNCTION(0x089AAC8Cu, mRenderContext_getRootWindow, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    constexpr u32 kStackLock = data_stack_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStackLock);
    const Ptr<u32> bottom = pointer_cast<u32>(self->navigation_state.records);
    Ptr<Object_08968668> found = 0u;
    for (u32 top = self->navigation_state.f10; top != bottom; top -= 4u) {
        const Ptr<Object_08968668> element = word(game, top - 4u);
        if ((word(game, element + 0x138u) & 0x100u) != 0u) {
            found = element;
            break;
        }
    }
    (void)gt_libc_page_heap_heap_unlock(game, kStackLock);
    return found;
}

// follow_focused_element_box(self, obj): nothing happens when obj is null or resolve_cached_live_target(obj) differs from mRenderContext_getRootWindow(self). changed = false; when the bit 0x1000000 of obj[0xE0] is set and func_08965CE0(obj) answers non-zero: the six words sp[8..0x18) are zeroed, get_screen_box(obj, sp + 8, sp + 0xC, sp + 0x10, sp + 0x14) fills the floats, sp[0x10] += sp[8], sp[0x14] += sp[0xC], the lock D_08CF4ACC (0x08CF4ACC) is taken (gt_libc_page_heap_heap_lock)
// and the four floats self[0xC8..0xD4] take sp[8], sp[0xC], sp[0x10], sp[0x14] when any of them differs from its old value by more than 0.1f (changed = true); self[0xD8], self[0xDC], self[0xE0] take obj[0xD4], obj[0xD8], obj[0xDC] when different (changed = true); the lock is released (gt_libc_page_heap_heap_unlock). Then, when the bytes self[0xF8] and self[0xF9] are both zero or changed is false nothing more happens.
// Otherwise the other lock (0x08CF4A2C) is taken, p = (self[0xC8] + 1.0f, self[0xCC] + 1.0f) + ((self[0xD0] - 1.0f) - that, (self[0xD4] - 1.0f) - that) * (self[0xD8], self[0xDC]) goes to clamp_point_to_rect(self, sp, sp + 4); self[0xE4] = sp[0] when self[0xF8] is set, self[0xE8] = sp[4] when self[0xF9] is set, self[0xEC] = self[0xE0], self[0xFA] = 1 and the lock is released.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (obj == 0u) return;`; `if (first != call_set(rt, ctx, 0x089AAC8Cu, {self})) return;`; `if ((word(rt, obj + 0xE0u) & 0x01000000u) != 0u && call_set(rt, ctx, 0x08965CE0u, {obj}) != 0u) {`; `const bool differs = tolerance < std::fabs(float_at(rt, box) - x) || tolerance < std::fabs(float_at(rt...`; `tolerance < std::fabs(float_at(rt, box + 8u) - float_at(rt, frame.at(0x10u))) || tolerance < std::fabs...`; `if (!(float_at(rt, self + 0xD8u) == float_at(rt, obj + 0xD4u))) {`; `if (!(float_at(rt, self + 0xDCu) == float_at(rt, obj + 0xD8u))) {`; `if (!(float_at(rt, self + 0xE0u) == float_at(rt, obj + 0xDCu))) {`; `if (byte_u(rt, self + 0xF8u) == 0u && byte_u(rt, self + 0xF9u) == 0u) return;`; `if (byte_u(rt, self + 0xF8u) != 0u) put(rt, self + 0xE4u, word(rt, frame.at(0u)));`; `if (byte_u(rt, self + 0xF9u) != 0u) put(rt, self + 0xE8u, word(rt, frame.at(4u)));`
GT_FUNCTION(0x089AAD34u, follow_focused_element_box, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_08808D54> obj)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    if (obj == 0u) return;
    const u32 first = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(obj));
    if (first != mRenderContext_getRootWindow(game, self)) return;
    bool changed = false;
    if ((obj->state_flags & 0x01000000u) != 0u && func_08965CE0(game, obj) != 0u) {
        for (u32 offset = 8u; offset <= 0x14u; offset += 4u) put(game, frame.at(offset), 0u);
        get_screen_box(game, pointer_cast<Object_08965BE0>(obj), &local_8, &local_C, &local_10, &local_14);
        const float right = local_10 + local_8;
        const float bottom = local_14 + local_C;
        local_10 = right;
        local_14 = bottom;
        gt_libc_page_heap_heap_lock(game, data_state_lock);
        const float tolerance = std::bit_cast<float>(0x3DCCCCCDu);
        const float x = local_8;
        const Ptr<Vector4> box = address_of(self->focused_box);
        const bool differs = tolerance < std::fabs(box->x - x) || tolerance < std::fabs(box->y - local_C) ||
                             tolerance < std::fabs(box->z - local_10) || tolerance < std::fabs(box->w - local_14);
        if (differs) {
            changed = true;
            box->x = x;
            bits(box->w) = bits(local_14);
            bits(box->y) = bits(local_C);
            bits(box->z) = bits(local_10);
        }
        if (!(self->focus_x == obj->fD4)) {
            self->focus_x = obj->fD4;
            changed = true;
        }
        if (!(self->focus_y == float_at(game, obj + 0xD8u))) {
            bits(self->focus_y) = word(game, obj + 0xD8u);
            changed = true;
        }
        if (!(self->focus_z == obj->fDC)) {
            bits(self->focus_z) = bits(obj->fDC);
            changed = true;
        }
        gt_libc_page_heap_heap_unlock(game, data_state_lock);
    }
    if (self->first_locked == 0u && self->second_locked == 0u) return;
    if (!changed) return;
    const u32 lock = data_position_pair_lock;
    gt_libc_page_heap_heap_lock(game, lock);
    const float x0 = self->focused_box.x + 1.0f, y0 = self->focused_box.y + 1.0f;
    const float x1 = self->focused_box.z - 1.0f, y1 = self->focused_box.w - 1.0f;
    const float wx = self->focus_x, wy = self->focus_y;
    put_float(game, frame.at(0u), x0 + hot::psp_mul(x1 - x0, wx));
    local_4 = y0 + hot::psp_mul(y1 - y0, wy);  // the delay slot of the jal
    clamp_point_to_rect(game, self, frame.at(0u), &local_4);
    if (self->first_locked != 0u) self->locked_first = word(game, frame.at(0u));
    if (self->second_locked != 0u) self->locked_second = bits(local_4);
    const u32 kept = bits(self->focus_z);
    self->fFA = 1u;
    self->locked_third = kept;  // the delay slot of the jal
    gt_libc_page_heap_heap_unlock(game, lock);
}

// set_topmost_focused_widget(this, x): under the lock 0x08CF4ACC, the entry mRenderContext_getRootWindow gives (if any) takes x
// (set_focused_widget).
GT_FUNCTION(0x089AB008u, set_topmost_focused_widget, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_08808D54> x)) {
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, data_state_lock);
        const Ptr<Object_08968668> entry = mRenderContext_getRootWindow(game, self);
        if (entry != 0u) (void)set_focused_widget(game, entry, x);
    }
    gt_libc_page_heap_heap_unlock(game, data_state_lock);
}

// get_focused_widget_locked(this) -> get_focused_widget(mRenderContext_getRootWindow(this)) (0 without one), under kLock4ACC.
GT_FUNCTION(0x089AB068u, get_focused_widget_locked, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    constexpr u32 kLock4ACC = data_state_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLock4ACC);
    const Ptr<Object_08968668> found = mRenderContext_getRootWindow(game, self);
    const u32 result = found != 0u ? get_focused_widget(game, found) : 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kLock4ACC);
    return result;
}

// get_selected_object(this) -> the word at +0xC4; mRenderContext_get_cursor_visible(this) -> the byte at +0xFC; both read
// under the lock at 0x08CF4ACC (taken and released around the read).
GT_FUNCTION(0x089AB0C8u, get_selected_object, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    constexpr u32 kStateLock = data_state_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    const Ptr<Object_089AB114_1> value = self->selected_object;
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
    return value;
}

// set_selected_object(this, object): under kStateLock, the selected object (+0xC4) moves to object — the old one
// loses bit 19 of +0xE0, the new one loses bit 14 and gains bit 19.
GT_FUNCTION(0x089AB114u, set_selected_object, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<Object_089AB114_1> object)) {
    constexpr u32 kStateLock = data_state_lock;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    }
    if (const Ptr<Object_089AB114_1> old = self->selected_object; old != 0u) old->flags &= ~0x80000u;
    self->selected_object = object;
    if (object != 0u) {
        object->flags &= ~0x4000u;
        const Ptr<Object_089AB114_1> now = self->selected_object;
        now->flags |= 0x80000u;
    }
    gt_libc_page_heap_heap_unlock(game, kStateLock);
}

// replace_holder_deferring_release(this, holder *pending, const holder *next): under the lock at 0x08CF49DC, a pending
// object is queued on +0x178 (a 12-byte node, func_089FE2F0 / ListNode_hook); then pending = next.
GT_FUNCTION(0x089AB194u, replace_holder_deferring_release, Void, (Game &game, Ptr<Object_08809BB0_1> self, Ptr<u32> pending, Ptr<u32> next)) {
    {
        GT_FRAME(0x20u);
        (void)gt_libc_page_heap_heap_lock(game, data_holder_list_lock);
        if (*pending != 0u) {
            const u32 node = allocate_memory(game, 12u, 4u);
            if (node + 8u != 0u) (void)func_089FE2F0(game, node + 8u, pending);
            (void)ListNode_hook(game, pointer_cast<Object_089613A8>(Ptr<Object_089AB194_node>(node)), address_of(self->colour_state));
        }
        if (pending != next) (void)gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(pending), *next);
    }
    gt_libc_page_heap_heap_unlock(game, data_holder_list_lock);
}

GT_FUNCTION(0x089AB23Cu, func_089AB23C, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x089AB244u, func_089AB244, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x089AB24Cu, func_089AB24C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x089AB254u, func_089AB254, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x089AB25Cu, func_089AB25C, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x089AB268u, func_089AB268, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

// advance_transition_locked(this): advance_transition_state(this->ptr68, this) if set, under the lock at 0x08CF4ACC.
GT_FUNCTION(0x089AB274u, advance_transition_locked, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    constexpr u32 kStateLock = data_state_lock;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kStateLock);
        const Ptr<mRootTransition> target = bits(self->navigation_state.f50);
        if (target != 0u) (void)advance_transition_state(game, target, self);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kStateLock));
}

GT_FUNCTION(0x089AB2C4u, mRenderContext_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_089AB2C4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mRenderContext_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x089AB370u, mRenderContext_holder_from, Void, (Game &game, Ptr<u32> out, Ptr<Object_089AB2C4_1> source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mRenderContext_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089AB3B0u, MRenderContext_closeOSKeyboard, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    {
        u32 slot = frame.at(0x0u);
        mRenderContext_holder_from(game, slot, source);
        if (word(game, slot) == 0u) gt_core_null_object_check(game);
        return gt_core_holder_destroy(game, slot);
    }
}

// 0x089AB444: 0x089AB370(scope), member at +0x14, 0x089D5B30(message) as the value, 0x08978D3C(member, value).
GT_FUNCTION(0x089AB444u, MRenderContext_flushKeyEvent, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mRenderContext_holder_from(game, &local_0, source);
    const Ptr<Object_089AB444_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08978D3C> member = object->f14;
    const u32 value = mKeyEvent_the_class(game);
    dispatch_to_class_instances(game, member, value);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x089AB49C: the same with 0x08965418 as the getter and 0x0897BB18 as the action.
GT_FUNCTION(0x089AB49Cu, MRenderContext_filterWidgetEvent, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mRenderContext_holder_from(game, &local_0, source);
    const Ptr<Object_089AB49C_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089771F4> member = object->f14;
    const u32 value = mWidgetEvent_the_class(game);
    destroy_nodes_of_class_locked(game, member, value);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x089AB4F4: the same with 0x08965418 as the getter and 0x08978D3C as the action.
GT_FUNCTION(0x089AB4F4u, MRenderContext_flushWidgetEvent, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mRenderContext_holder_from(game, &local_0, source);
    const Ptr<Object_089AB4F4_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08978D3C> member = object->f14;
    const u32 value = mWidgetEvent_the_class(game);
    dispatch_to_class_instances(game, member, value);
    return gt_core_holder_destroy(game, &local_0);
}

// Walks the object at self through get_root_transition / mRootTransition_root_window / is_active and finishes with func_089A6A7C or
// func_089A6A68, then gt_core_holder_destroy on the stack buffer; answers self.
GT_FUNCTION(0x089AB6D8u, get_active_root_transition, Word, (Game &game, Ptr<u32> self, Ptr<Object_08809BB0_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, sp, 0u);
    get_root_transition(game, address_of(sp), source);
    u32 object = sp;
    if (object == 0u) {
        gt_core_null_object_check(game);
    }
    const u32 first = mRootTransition_root_window(game, object);
    object = sp;
    bool second_ok = false;
    if (first != 0u) {
        if (object == 0u) {
            gt_core_null_object_check(game);
        }
        const u32 second = is_active(game, object);
        second_ok = (second != 0u);
    }
    if (second_ok) {
        func_089A6A68(game, self, address_of(sp));
    } else {
        func_089A6A7C(game, self);
    }
    gt_core_holder_destroy(game, &sp);
    return self;
}

// 0x089ABA7C (a1 = the key, a2 = the count, a3 = the source): with a positive count 0x089A354C(sp + 4, source, count)
// makes a value and its word is read in the destroy call's delay slot; 0x089AB370(sp, key) then makes the record at
// sp (asserted at 0x08CA50C4) and 0x089AAB80(record, value) gets it, then sp is destroyed.
GT_FUNCTION(0x089ABA7Cu, MRenderContext_setMousePositionOnFocus, Word, (Game &game, u32, u32 key, s32 count, Ptr<Object_0880B184_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    Ptr<Object_08968668> value = 0u;
    if (count > 0) {
        mRootWindow_holder_from(game, address_of(temporary), source);
        value = temporary;
        gt_core_holder_destroy(game, &temporary);
    }
    mRenderContext_holder_from(game, &local_0, key);
    const Ptr<Object_089AA48C> record = local_0;
    if (record == 0u) gt_core_null_object_check(game);
    set_position_to_widget_center(game, record, value);
    return gt_core_holder_destroy(game, &local_0);
}

// find_style_by_name(this, const char *name) -> the style this's sheet (+0xB8) has for name (Symbol_from_text /
// lookup_named_value_by_key into the context mRootWindow_new_object gives), 0 without a sheet.
GT_FUNCTION(0x089ABB0Cu, find_style_by_name, Word, (Game &game, Ptr<Object_089ABB0C> self, u32 name)) {
    if (self->fB8 == 0u) return 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)mRootWindow_new_object(game, address_of(local_4));
    const u32 sheet = self->fB8;
    if (sheet == 0u) (void)gt_core_null_object_check(game);
    (void)Symbol_from_text(game, &local_0, name);
    (void)lookup_named_value_by_key(game, sheet, address_of(local_4), address_of(local_0));
    (void)Symbol_release(game, &local_0.symbol);
    const u32 style = local_4;
    (void)gt_core_holder_destroy(game, &local_4);
    return style;
}

// mRenderContext_draw_visible_children(self): marks the children of the list self[0x12C .. 0x130) that lie inside self's rectangle: left = func_089A8B38(self), top =
// func_089A8B50(self), width = func_089A8B68(self), height = func_089A8B80(self), stored in the frame as (left, top, width, height). Each child
// (when not null) gives its own box through get_screen_box; it is outside when it ends before the left or top edge or starts past the right or
// bottom one (bit 8 of child[0xE4] cleared) and inside otherwise (bit 8 set, remembered). When one child was inside: the virtual slot 0x118 of
// self (self, rectangle, 0); then every child whose bit 8 is set has its box read again and slot 0x118 (self, box, 1) runs.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an
// independent read-only review, branch targets and delay slots included): the two empty-list returns, a child that is not null, a box that is
// outside, both loop back edges, the return when nothing was inside and the second walk. The return value of the four early exits (list empty,
// range empty, nothing inside, a child that is null or has bit 8 clear in the second walk) was fixed after an independent review (it is the
// value the asm leaves, not the last callee's).
GT_FUNCTION(0x089ABBB0u, mRenderContext_draw_visible_children, Word, (Game &game, Ptr<Object_089A8CA8> self)) {
    GT_FRAME(0x60u);
    GT_LOCAL(float, local_10, 0x10u);
    GT_LOCAL(float, local_14, 0x14u);
    GT_LOCAL(float, local_18, 0x18u);
    GT_LOCAL(float, local_1C, 0x1Cu);
    const Ptr<Object_089ABBB0_list> list = address_of(self->visible_children);
    u32 cursor = list->begin;
    if (cursor == list->end) {
        return cursor;  // the list end, which equals the begin here
    }
    const float top = func_089A8B50(game, pointer_cast<Object_08809BB0_1>(self));
    const float width = func_089A8B68(game, pointer_cast<Object_08809BB0_1>(self));
    const float height = func_089A8B80(game, pointer_cast<Object_08809BB0_1>(self));
    const float left = func_089A8B38(game, pointer_cast<Object_08809BB0_1>(self));
    const u32 end = self->visible_children.end;
    const float right = left + width;
    const float bottom = height + top;
    put_float(game, frame.at(0u), left);
    put_float(game, frame.at(4u), top);
    put_float(game, frame.at(8u), width);
    put_float(game, frame.at(0xCu), height);
    bits(local_10) = 0u;
    bits(local_14) = 0u;
    bits(local_18) = 0u;
    bits(local_1C) = 0u;
    if (cursor == end) {
        return cursor;
    }
    bool any_inside = false;
    do {
        const u32 child = word(game, cursor);
        if (child != 0u) {
            get_screen_box(game, child, &local_10, &local_14, &local_18, &local_1C);
            const float child_x = local_10;
            const float child_y = local_14;
            const bool outside = (child_x + local_18 < left) || (right < child_x) ||
                                 (child_y + local_1C < top) || (bottom < child_y);
            const Ptr<Object_089ABBB0_again> current = word(game, cursor);  // the element is read again after the call
            const u32 flags = current->flags;
            if (outside) {
                current->flags = flags & ~0x100u;
            } else {
                any_inside = true;
                current->flags = flags | 0x100u;
            }
        }
        cursor += 4u;
    } while (cursor != end);
    if (!any_inside) {
        return cursor;  // the end of the walked range
    }
    Ptr<Object_089ABBB0_result> result = call_pointer(game, self->method_table->f118, {self, frame.at(0u), 0u}).v0;
    cursor = list->begin;
    const u32 last = self->visible_children.end;
    if (cursor == last) return result;
    do {
        const Ptr<Object_089ABBB0_result> child = word(game, cursor);
        cursor += 4u;
        result = child;
        if (child != 0u) {
            const Ptr<Object_089ABBB0_result> marked = child->flags & 0x100u;
            result = marked;
            if (marked != 0u) {
                get_screen_box(game, pointer_cast<Object_08965BE0>(child), &local_10, &local_14, &local_18, &local_1C);
                result = call_pointer(game, self->method_table->f118, {self, address_of(local_10), 1u}).v0;
            }
        }
    } while (cursor != last);
    return result;
}

// clear_idle_transition_object(this): a local holder h is filled by get_root_transition(&h, this); its object o = h[0] (null: the assert gt_core_null_object_check(0x08CA50AC), the code goes on with the null object) must answer
// mRootTransition_root_window(o) non-zero, and then is_active(o) zero: only then a second holder g (frame[0]) is filled by func_089A6A58(&g, 0x08CF6ED8), handed to set_transition_held_object(this, &g) and released.
// h is released last. v0 = that release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): null objects (the `bnez` skips the assert gt_core_null_object_check(0x08CA50AC); the code goes on with the null object) and is_active answering 0 (the second holder: func_089A6A58, set_transition_held_object and its release). The compared cases take is_active non-zero.
GT_FUNCTION(0x089ABF68u, clear_idle_transition_object, Void, (Game &game, Ptr<Object_08809BB0_1> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_089ABDCC_1, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    get_root_transition(game, address_of(local_4), self);
    Ptr<mRootTransition> object = local_4;
    if (object == 0u) (void)gt_core_null_object_check(game);
    if (mRootTransition_root_window(game, object) != 0u) {
        object = local_4;
        if (object == 0u) (void)gt_core_null_object_check(game);
        if (is_active(game, object) == 0u) {
            func_089A6A58(game, &local_0.held_object, &g_empty_holder);
            set_transition_held_object(game, self, &local_0);
            gt_core_holder_destroy(game, &local_0.held_object);
        }
    }
    gt_core_holder_destroy(game, &local_4);
}

} // namespace gt::game
