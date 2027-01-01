// Structured rewrites of functions from 0898EDC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0898EDC8 {

using namespace gt::game::structured;

namespace {

// An object taken from a holder: the release build still calls the empty check with the class name when it is null.
static u32 checked_object_061(Runtime &rt, AllegrexContext &ctx, u32 object, u32 class_name) {
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return object;
}

// Drops one use of a string: `data` points at its characters, the header lies 0xC before and the use count 4 before.
static void release_string_061(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;  // the shared empty string
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, flag});
}

// Destroys the words of a vector {begin, end, capacity end} and frees its storage.
static void destroy_word_vector_061(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 flag) {
    call(rt, ctx, 0x08BEEA84u, {word(rt, vector), word(rt, vector + 4u), flag});
    const u32 capacity_end = word(rt, vector + 8u);
    const u32 begin = word(rt, vector);
    const s32 capacity = signed_of(capacity_end - begin) >> 2;
    give(ctx, static_cast<u32>(capacity));
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(capacity) * 4u, 4u});
}

// Copies the constant pair at `table` to the stack and hands it, by address and by value, to 0x08BF0A6C.
static void call_with_constant_pair_061(Runtime &rt, AllegrexContext &ctx, u32 table, u32 copy, u32 object, u32 name) {
    const u32 high = word(rt, table + 4u);
    const u32 low = word(rt, table);
    put(rt, copy, low);
    put(rt, copy + 4u, high);
    give(ctx, table);
    call(rt, ctx, 0x08BF0A6Cu, {object, name, copy, &g_scroll_range_registry_entry, low, high});
}

// sum = from * (1 - t) + to * t for pairs of floats; `left` and `right` are the blocks holding the two scaled pairs.
static void blend_pairs_061(Runtime &rt, AllegrexContext &ctx, u32 from, u32 to, u32 left, u32 right, u32 sum, float t,
                            float inverse) {
    const float from_x = float_at(rt, from), from_y = float_at(rt, from + 4u);
    put_float(rt, left, from_x);
    put_float(rt, left + 4u, from_y);
    call(rt, ctx, 0x08B4A560u, {left}, {inverse});
    const float to_x = float_at(rt, to), to_y = float_at(rt, to + 4u);
    put_float(rt, right, to_x);
    put_float(rt, right + 4u, to_y);
    call(rt, ctx, 0x08B4A560u, {right}, {t});
    const float left_x = float_at(rt, left), left_y = float_at(rt, left + 4u);
    put_float(rt, sum, left_x);
    put_float(rt, sum + 4u, left_y);
    call(rt, ctx, 0x08B4AC0Cu, {sum, sum, right});
}

} // namespace

} // namespace st_0898EDC8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0898EDC8;

// Script attribute "flag / number" of the object found through 0x0898E170: mode (a2) 0 reads it into the holder a0
// (the number at +0x16C when the flag at +0x168 is set, else -1); mode 1 sets it from the holder at a3 (negative clears).
GT_FUNCTION(0x0898EDC8u, mTextBoxFace_align, Word, (Game &game, u32 out, u32 context, u32 mode, Ptr<u32> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, found, 8u);
    if (mode == 0u) {
        mTextBoxFace_holder_from(game, address_of(found), context);
        const Ptr<Object_0898EDC8_record> record = checked_object_061(game.rt, game.ctx, found, text_08CA3CB8);
        const u32 flag = record->f168;
        u32 made;
        if (flag != 0u) {
            const Ptr<Object_0898EDC8_target> target = checked_object_061(game.rt, game.ctx, found, text_08CA3CB8);
            made = frame.at(4u);
            adhoc_new_integer_object(game, made, target->f16C);
        } else {
            made = frame.at(0u);
            adhoc_new_integer_object(game, made, 0xFFFFFFFFu);
        }
        if (out != made) gt_core_holder_reset(game, out, word(game, made));
        gt_core_holder_destroy(game, made);
    } else {
        if (mode != 1u) return 1u;
        mTextBoxFace_holder_from(game, address_of(found), context);
        const u32 object = checked_object_061(game.rt, game.ctx, *source, text_08CA3C7C);
        const s32 number = signed_of(call_virtual(game, object, 0x3Cu, {object}).v0);
        const Ptr<Object_0898EDC8_record_v2> record = checked_object_061(game.rt, game.ctx, found, text_08CA3CB8);
        if (number < 0) {
            record->f168 = 0u;
        } else {
            record->f168 = mode;
            const Ptr<Object_0898EDC8_target_v2> target = checked_object_061(game.rt, game.ctx, found, text_08CA3CB8);
            target->f16C = static_cast<u32>(number);
        }
    }
    return gt_core_holder_destroy(game, &found);
}

// Script attribute, a float at +0x1EC of the object found through 0x0898E170: mode (a2) 0 reads it into the holder a0,
// mode 1 sets it from the object in the holder at a3.
GT_FUNCTION(0x0898F26Cu, mTextBoxFace_current_scale_x, Word, (Game &game, u32 out, u32 context, u32 mode, Ptr<u32> source)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, found, 4u);
        mTextBoxFace_holder_from(game, address_of(found), context);
        const Ptr<Object_0898F26C_record> record = checked_object_061(game.rt, game.ctx, found, text_08CA3CB8);
        const float value = record->f1EC;
        GT_LOCAL(u32, made, 8u);
        adhoc_new_float_object(game, address_of(made), value);
        if (out != address_of(made)) gt_core_holder_reset(game, out, made);
        gt_core_holder_destroy(game, &made);
        return gt_core_holder_destroy(game, &found);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, found, 0u);
    mTextBoxFace_holder_from(game, address_of(found), context);
    const Ptr<Object_0898F26C_record_v2> record = checked_object_061(game.rt, game.ctx, found, text_08CA3CB8);
    const Ptr<Object_0898F26C_object> object = checked_object_061(game.rt, game.ctx, *source, text_08CA3C7C);
    const u32 method = object->method_table->f54;
    low_word_before(game, method);
    const float value = call_pointer(game, method, {object}).f0;
    record->f1EC = value;
    return gt_core_holder_destroy(game, &found);
}

// Script attribute of the object found through 0x0898E170: mode (a2) 0 returns in the holder a0 the float that
// 0x089833AC gives for its member at +0x130; mode 1 only calls slot +0x54 of the object in the holder at a3.
GT_FUNCTION(0x0898FC74u, mTextBoxFace_line_height, Word, (Game &game, u32 out, u32 context, u32 mode, Ptr<u32> source)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, found, 4u);
        mTextBoxFace_holder_from(game, address_of(found), context);
        const Ptr<Object_0898FC74_record> record = checked_object_061(game.rt, game.ctx, found, text_08CA3CB8);
        const float value = get_line_height(game, address_of(record->line_height));
        GT_LOCAL(u32, made, 8u);
        adhoc_new_float_object(game, address_of(made), value);
        if (out != address_of(made)) gt_core_holder_reset(game, out, made);
        gt_core_holder_destroy(game, &made);
        return gt_core_holder_destroy(game, &found);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, found, 0u);
    mTextBoxFace_holder_from(game, address_of(found), context);
    checked_object_061(game.rt, game.ctx, found, text_08CA3CB8);
    const u32 object = checked_object_061(game.rt, game.ctx, *source, text_08CA3C7C);
    call_virtual(game, object, 0x54u, {object});
    return gt_core_holder_destroy(game, &found);
}

// Script attribute, a string at +0x160 of the object found through 0x0898E170: mode (a2) 0 returns it in the holder a0,
// mode 1 sets it from the object in the holder at a3 and marks +0x1F4.
GT_FUNCTION(0x089905CCu, mTextBoxFace_font, Word, (Game &game, u32 out, u32 context, u32 mode, Ptr<u32> source)) {
    GT_FRAME(0x40u);
    if (mode == 0u) {
        GT_LOCAL(u32, found, 0xCu);
        mTextBoxFace_holder_from(game, address_of(found), context);
        const Ptr<Object_089905CC_record> record = checked_object_061(game.rt, game.ctx, found, text_08CA3CB8);
        GT_LOCAL(u32, made, 0x10u);
        StringObject_make(game, &made, address_of(record->f160));
        if (out != address_of(made)) gt_core_holder_reset(game, out, made);
        gt_core_holder_destroy(game, &made);
        return gt_core_holder_destroy(game, &found);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, found, 8u);
    mTextBoxFace_holder_from(game, address_of(found), context);
    const Ptr<Object_089905CC_record_v2> record = checked_object_061(game.rt, game.ctx, found, text_08CA3CB8);
    const Ptr<Object_089905CC_object> object = checked_object_061(game.rt, game.ctx, *source, text_08CA3C7C);
    const Ptr<Object_089905CC_table> table = object->f0;
    GT_LOCAL(u32, text, 4u);
    const u32 method = table->method;
    low_word_before(game, table);
    call_address(game, method, {address_of(text), object});
    String_assign(game, address_of(record->f160), &text);
    record->f1F4 = mode;
    release_string_061(game.rt, game.ctx, text, frame.at(0u));
    return gt_core_holder_destroy(game, &found);
}

// Destructor of the object a0: releases its 128 strings at +0x228..+0x424, its two word vectors (+0x214, +0x1FC), the
// string at +0x160, its members and bases, then frees its 0x4D0 bytes.
GT_FUNCTION(0x08990720u, mTextBoxFace_destroy_and_free, Void, (Game &game, Ptr<mTextBoxFace> self)) {
    GT_FRAME(0x30u);
    self->method_table = methods_of_mTextBoxFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCCA9C);
    const Ptr<u32> holder = address_of(self->stream_holder);
    GT_LOCAL(u32, empty, 4u);
    func_08A399C0(game, &empty, &g_empty_holder);
    if (holder != address_of(empty)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(holder), empty);
    gt_core_holder_destroy(game, &empty);
    const Ptr<u32> strings = self + 0x228u;
    if (strings != 0u) {
        for (u32 slot = self + 0x428u; slot != strings;) {
            slot -= 4u;
            release_string_061(game.rt, game.ctx, *Ptr<u32>{slot}, frame.at(3u));
        }
    }
    self->f130 = methods_08CCE158;
    destroy_word_vector_061(game.rt, game.ctx, self + 0x214u, frame.at(2u));
    destroy_word_vector_061(game.rt, game.ctx, self + 0x1FCu, frame.at(1u));
    release_string_061(game.rt, game.ctx, word(game, self + 0x160u), frame.at(0u));
    func_0897D548(game, address_of(self->f130));
    gt_core_holder_destroy(game, holder);
    mScrollRange_destroy_2(game, pointer_cast<mScrollRange>(self));
    free_memory(game, self);
}

// Script attribute of the object found through 0x08994954: mode (a2) 0 returns the value of 0x089948A8 in the holder a0,
// mode 1 makes a value from a3 (0x08A0EBB4) and stores it with 0x08994574.
GT_FUNCTION(0x08994994u, mScrollable_v_adjustment, Word, (Game &game, u32 out, u32 context, u32 mode, u32 source)) {
    GT_FRAME(0x30u);
    if (mode == 0u) {
        GT_LOCAL(u32, found, 8u);
        mScrollable_holder_from_2(game, address_of(found), context);
        const Ptr<Object_089699D8> record = checked_object_061(game.rt, game.ctx, found, text_08CA41DC);
        const u32 value = get_vertical_scrollbar(game, record);
        GT_LOCAL(u32, made, 0x10u);
        GT_LOCAL(u32, number, 0xCu);
        number = value;
        Holder_copy_2(game, address_of(made), address_of(number));
        if (out != address_of(made)) gt_core_holder_reset(game, out, made);
        gt_core_holder_destroy(game, &made);
        return gt_core_holder_destroy(game, &found);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, found, 4u);
    mScrollable_holder_from_2(game, address_of(found), context);
    const Ptr<Object_08808D54> record = checked_object_061(game.rt, game.ctx, found, text_08CA41DC);
    GT_LOCAL(u32, made, 0u);
    mAdjustment_holder_from_2(game, &made, source);
    set_v_adjustment(game, record, made);
    gt_core_holder_destroy(game, &made);
    return gt_core_holder_destroy(game, &found);
}

// Lays out the widget a0: if it has a child (+0x130), gives it a rectangle inside the parent's size (margins from the
// child when 0x08A008BC is positive) and keeps the margins (+0x134, +0x138) and the size less the far ones (+0x144, +0x148).
GT_FUNCTION(0x089965F0u, mScrollClip_updateGeometry, Void, (Game &game, Ptr<Object_089965F0> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, width, 0u);
    GT_LOCAL(float, height, 4u);
    GT_LOCAL(Vector4, margins, 0x10u);
    GT_LOCAL(float, left, 0x20u);
    GT_LOCAL(float, top, 0x24u);
    GT_LOCAL(float, right, 0x28u);
    GT_LOCAL(float, bottom, 0x2Cu);
    const Ptr<Object_08808D54> child = self->f130;
    if (child == 0u) return;
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(self), 0u, 0u, &width, &height);
    const Ptr<Object_08808D54> measured = self->f130;
    bits(left) = 0u;
    bits(top) = 0u;
    bits(right) = 0u;
    bits(bottom) = 0u;
    if (signed_of(count_unflagged_children(game, measured)) > 0) {
        mComposite_getChildrenRegion(game, &margins, self->f130);
        const u32 first = bits(margins.x);
        const u32 second = bits(margins.y);
        bits(left) = first;
        bits(top) = second;
        const u32 third = bits(margins.z);
        const u32 fourth = bits(margins.w);
        bits(right) = third;
        bits(bottom) = fourth;
    } else {
        const u32 full_width = bits(width);
        const u32 full_height = bits(height);
        bits(left) = 0u;
        bits(right) = full_width;
        bits(bottom) = full_height;
        bits(top) = 0u;
    }
    set_bounds_2(game, self->f130, &left, &top, &right, &bottom);
    const float inner_width = width - right;
    const float inner_height = height - bottom;
    const float origin_y = top;
    const float origin_x = left;
    self->f138 = origin_y;
    self->f134 = origin_x;
    self->f148 = inner_height;
    self->inner_width = inner_width;
}

// Point of a cubic Bezier curve (de Casteljau): a0 = out pair, a1 = the four control points, f12 = t. Returns a0.
GT_FUNCTION(0x08996A18u, evaluate_cubic_bezier, Void, (Game &game, u32 out, Ptr<Object_08995CB0> points, float t)) {
    const float inverse = 1.0f - t;
    GT_FRAME(0xC0u);
    const u32 ab = frame.at(0x60u);
    const u32 bc = frame.at(0x68u);
    const u32 cd = frame.at(0x70u);
    const u32 abc = frame.at(0x78u);
    const u32 bcd = frame.at(0x80u);
    blend_pairs_061(game.rt, game.ctx, points, points + 8u, frame.at(0x58u), frame.at(0x50u), ab, t, inverse);
    blend_pairs_061(game.rt, game.ctx, points + 8u, points + 0x10u, frame.at(0x48u), frame.at(0x40u), bc, t, inverse);
    blend_pairs_061(game.rt, game.ctx, points + 0x10u, points + 0x18u, frame.at(0x38u), frame.at(0x30u), cd, t, inverse);
    blend_pairs_061(game.rt, game.ctx, ab, bc, frame.at(0x28u), frame.at(0x20u), abc, t, inverse);
    blend_pairs_061(game.rt, game.ctx, bc, cd, frame.at(0x18u), frame.at(0x10u), bcd, t, inverse);
    blend_pairs_061(game.rt, game.ctx, abc, bcd, frame.at(8u), frame.at(0u), out, t, inverse);
}

} // namespace gt::game

