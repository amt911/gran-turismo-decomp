// Functions from 089E0000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// mImageFace_set_tex_func_name(this, p): bit 9 of +0x1B0 = get_value_or_default(&key, *p, 0) for key = set_entries_and_count_2(&key,
// the name at 0x08C8D41C).
GT_FUNCTION(0x089E008Cu, mImageFace_set_tex_func_name, Void, (Game &game, Ptr<mImageFace> self, Ptr<Object_089E008C_1> p)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, local_0, 0u);
    (void)set_entries_and_count_2(game, &local_0, data_tex_func_names);
    const u32 found = get_value_or_default(game, pointer_cast<Object_08B209C4>(&local_0), p->name, 0u);
    const u32 value = (self->flags & ~0x200u) | ((found & 1u) << 9);
    self->flags = value;
}

// update_boxes_match_flag(this) -> the flags +0x1B0 with bit 6 set when the two boxes agree (each pair within
// 2^-23: +0x1E8/+0x200, +0x1EC/+0x1F4, +0x1F0/+0x1F8, +0x1FC/+0x204).
GT_FUNCTION(0x089E00E4u, update_boxes_match_flag, Word, (Game &game, Ptr<mImageFace> self)) {
    const float epsilon = std::bit_cast<float>(0x34000000u);
    const auto apart = [&](u32 a, u32 b) {
        const float d = std::bit_cast<float>(std::bit_cast<u32>(float_at(game, self + a) - float_at(game, self + b)) & 0x7FFFFFFFu);
        return epsilon <= d;
    };
    const bool agree = !apart(488u, 512u) && !apart(492u, 500u) && !apart(496u, 504u) && !apart(508u, 516u);
    const u32 flags = (self->flags & ~0x40u) | (agree ? 0x40u : 0u);
    self->flags = flags;
    return flags;
}

GT_FUNCTION(0x089E0270u, func_089E0270, Word, (Game &game, Ptr<Object_08808D54> first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    first->f20B = third;
    first->f20A = second;
    return update_cell_texture_coords(game, pointer_cast<mImageFace>(first));
}

GT_FUNCTION(0x089E027Cu, func_089E027C, Word, (Game &game, Ptr<mImageFace> first, u32 second, u32 third)) {
    (void)first;
    (void)second;
    (void)third;
    first->row_count = third;
    first->column_count = second;
    return update_cell_texture_coords(game, first);
}

// mImageFace_set_owner_value_and_mark_dirty(this): mWidget_set_owner_value_and_mark_dirty(this), the virtual +0x230 (this, 1), then update_boxes_match_flag(this).
GT_FUNCTION(0x089E0288u, mImageFace_set_owner_value_and_mark_dirty, Word, (Game &game, Ptr<mImageFace> self, u32 a1)) {
    {
        GT_FRAME(0x10u);
        (void)mWidget_set_owner_value_and_mark_dirty(game, pointer_cast<Object_08808D54>(self), a1);
        call_pointer(game, self->method_table->f230, {self, 1u});
    }
    return update_boxes_match_flag(game, self);
}

// Base step, then forwards the three option bits of +0x1B0 when the name at +0x1A4 is not empty.
GT_FUNCTION(0x089E0478u, mImageFace_cache_named_image, Word, (Game &game, Ptr<mImageFace> self)) {
    const Ptr<u32> name = address_of(self->image_path);
    u32 handle;
    u32 options;
    {
        GT_FRAME(0x10u);
        mNode_set_low_flags_to_one(game, pointer_cast<mNode>(self));
        const u32 length = word(game, self->image_path - 0xCu);
        if (length == 0u) return length;
        handle = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
        options = word(game, self + 0x1B0u);
    }
    return load_and_cache_by_key(game, handle, name, (options >> 3) & 1u, (options >> 2) & 1u, (options >> 1) & 1u);
}

GT_FUNCTION(0x089E04ECu, mImageFace_adjustSize, Word, (Game &game, Ptr<Object_089E04EC> self)) {
    self->f228 = 1u;
    return 1u;
}

// Stores the two floats of `pair` into the 8-byte record at 0x1E0 + index * 8 of `self`, then calls update_boxes_match_flag on `self`.
GT_FUNCTION(0x089E0550u, set_corner_coords, Void, (Game &game, Ptr<mImageFace> self, u32 index, Ptr<Object_089E0550_2> pair)) {
    const float first = pair->first_coordinate;
    const u32 offset = (index << 3) + 0x1E0u;
    const Ptr<Object_089E0550_record> record = self + offset;
    record->first_coord = bits_of(first);
    const float second = pair->second_coordinate;
    record->second_coord = bits_of(second);
    update_boxes_match_flag(game, self);
}

// copy_member_under_lock_2(out, source) -> out, after func_089E4C24(out, &source->member20C) under a lock.
GT_FUNCTION(0x089E0570u, copy_member_under_lock_2, Void, (Game &game, u32 out, Ptr<Object_089E0570_1> source)) {
    constexpr u32 kCopyLock = &g_m_image_face_texture_mutex;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kCopyLock);
    (void)func_089E4C24(game, out, source + 0x20Cu);
    (void)gt_libc_page_heap_heap_unlock(game, kCopyLock);
}

// 0x089E0B3C (a0 = an object, a1 = a value object, a2 = a mode): with a zero mode nothing happens. The object's state
// (func_08A06EC8) picks the shape. State 1: the value's slot 0x108 is called with func_08A06E94(a0, 0)'s answer, then
// with flag 0x20 set, flag 0x40 clear, or |a0->+0x11C| at least 1.1920929e-07 the detail call draw_textured_quad_2 runs with
// no matrix (a3 = 0) and mode = (a0->+0x1A0 >> 6) & 3; otherwise func_089A8B20(a1, a1) gives a vector whose |+4| and
// |+0xC| are compared the same way, the last case being draw_image(a0, a1, a2, mode). State 4: a frame 4x4 identity
// (Vector4_assign from func_08A06E94(a0, 0..3)) is passed to draw_textured_quad_2 as a3, with mode as t0.
GT_FUNCTION(0x089E0B3Cu, draw_image_by_state, Void, (Game &game, Ptr<Object_089BE884> self, Ptr<Object_08809BB0_1> value, Ptr<Object_089E02C4_2> mode)) {
    GT_FRAME(0x70u);
    if (mode == 0u) return;
    constexpr float kEpsilon = std::bit_cast<float>(0x34000000u);
    const auto detail = [&](u32 matrix, Ptr<Object_089BE884> first) {
        draw_textured_quad_2(game, first, value, mode, matrix, (self->f1A0 >> 6) & 3u, 0.0f, 0.0f);
    };
    if (func_08A06EC8(game, pointer_cast<Object_08A06EC8>(self)) != 1u) {
        if (func_08A06EC8(game, pointer_cast<Object_08A06EC8>(self)) != 4u) return;
        for (u32 at = frame.at(0u); at != frame.at(0x40u); at += 0x10u) {
            put_float(game, at, 1.0f);
            put_float(game, at + 4u, 1.0f);
            put_float(game, at + 8u, 1.0f);
            put_float(game, at + 0xCu, 1.0f);
        }
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 answer = func_08A06E94(game, pointer_cast<Object_08A06E94>(self), index);
            Vector4_assign(game, frame.at(index * 0x10u), answer);
        }
        detail(frame.at(0u), self);
        return;
    }
    const u32 entry = value->method_table->callback;
    const u32 argument_value = func_08A06E94(game, pointer_cast<Object_08A06E94>(self), 0u);
    call_pointer(game, entry, {value, argument_value});
    const u32 flags = self->f1A0;
    if ((flags & 0x20u) != 0u) {
        detail(0u, self);
        return;
    }
    if ((self->flags & 0x40u) == 0u) {
        detail(0u, self);
        return;
    }
    if (kEpsilon <= std::fabs(float_at(game, self + 0x11Cu))) {
        detail(0u, self);
        return;
    }
    const Ptr<Object_089E0B3C_result> result = func_089A8B20(game, value);
    if (kEpsilon <= std::fabs(float(result->f4))) {
        detail(0u, self);
        return;
    }
    if (kEpsilon <= std::fabs(float(result->fC))) {
        detail(0u, self);
        return;
    }
    draw_image(game, self, value, mode, (self->f1A0 >> 6) & 3u);
}

// mImageFace_draw_image_and_borders(this, a1): three optional children at this[0x210], this[0x220] and this[0x218]: the first one must answer its virtual slot 0x28 (else the function ends with
// v0 = 0); then draw_textured_or_back_border(this, a1, second) when the second exists and answers slot 0x28; draw_image_by_state(this, a1, first) always; and the tail call
// draw_border_or_textured_quad(this, a1, third) when the third exists and answers slot 0x28.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a missing first child (v0 untouched, v1 = 0), a first child answering 0 on slot 0x28 (v0 = 0), and the second and third children (the `beqz` lands on the next step / the epilogue; draw_textured_or_back_border after the second's slot-0x28 check, the tail call draw_border_or_textured_quad after the third's). Every compared case has only the first child.
GT_FUNCTION(0x089E0E68u, mImageFace_draw_image_and_borders, Void, (Game &game, Ptr<Object_089BE884> self, Ptr<Object_08809BB0_1> other)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089E02C4_2> first = self->f210;
        if (first == 0u) return;
        if (call_pointer(game, first->answer->f28, {first}).v0 == 0u) return;
        const Ptr<Object_089E02C4_2> second = self->f220;
        if (second != 0u) {
            if (call_pointer(game, second->answer->f28, {second}).v0 != 0u)
                draw_textured_or_back_border(game, self, other, self->f220);
        }
        draw_image_by_state(game, self, other, self->f210);
        const Ptr<Object_089E02C4_2> third = self->f218;
        if (third == 0u) return;
        if (call_pointer(game, third->answer->f28, {third}).v0 == 0u) return;
    }
    draw_border_or_textured_quad(game, self, other, self->f218);
}

GT_FUNCTION(0x089E0FECu, mImageFace_take_if_class, Word, (Game &game, u32 self, Ptr<Object_089E0FEC_1> slot)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    const u32 obj = slot->f0;
    if (obj != 0u) {
        const u32 r = mImageFace_holder_class(game);
        if ((result = gt_game_isInstanceOf(game, obj, r)) != 0u) {
            gt_core_holder_reset(game, self, slot->f0);
            return 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x089E1058u, mImageFace_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_089E1058_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mImageFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x089E1104u, mImageFace_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A0815C(game, out, &g_empty_holder);  // a holder that holds nothing
    mImageFace_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089E1144u, mImageFace_holder_from_2, Word, (Game &game, u32 self, u32 name)) {
    {
        GT_FRAME(0x10u);
        func_08A0815C(game, self, &g_empty_holder);
    }
    return mImageFace_take_or_empty(game, self, name);
}

GT_FUNCTION(0x089E1184u, func_089E1184, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0816C(game, target, source);
}

GT_FUNCTION(0x089E118Cu, func_089E118C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0816C(game, target, source);
}

GT_FUNCTION(0x089E1194u, func_089E1194, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0815C(game, target, source);
}

GT_FUNCTION(0x089E119Cu, func_089E119C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0815C(game, target, source);
}

// Calls a float getter of the script object and sets two values (1.0 and the result) on the target.
GT_FUNCTION(0x089E11A4u, set_first_corner_pair_coords, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_089E11A4_3> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_089E0550_2, local_4, 4u);
    GT_LOCAL(Object_089E0550_2, local_C, 0xCu);
    if (static_cast<s32>(count) <= 0) return;
    mImageFace_holder_from(game, address_of(local_0), source);
    const Ptr<Object_089E11A4_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089E11A4_table> table = object->f0;
    const float value = call_pointer(game, table->coord_method, {object}).f0;
    const Ptr<mImageFace> target = local_0;
    local_C.first_coordinate = 1.0f;
    local_C.second_coordinate = value;
    bits(local_4.first_coordinate) = 0u;
    local_4.second_coordinate = value;
    if (target == 0u) gt_core_null_object_check(game);
    set_corner_coords(game, target, 0u, &local_4);
    const Ptr<mImageFace> again = local_0;
    if (again == 0u) gt_core_null_object_check(game);
    set_corner_coords(game, again, 1u, &local_C);
    gt_core_holder_destroy(game, &local_0);
}

// mImageFace_cache(out, _, mode, holder): bit 1 of +0x1B0 of the object mImageFace_holder_from gives — read as a bool value
// (mode 0) or set from the held object's virtual +0x30 (mode 1).
GT_FUNCTION(0x089E17B8u, mImageFace_cache, Void, (Game &game, u32 out, u32 a1, u32 mode, Ptr<Object_089E17B8_3> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (mode == 0u) {
        (void)mImageFace_holder_from(game, address_of(local_4), a1);
        const Ptr<Object_089E17B8_object> object = local_4;
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)adhoc_new_bool_object(game, address_of(local_8), (object->f1B0 >> 1) & 1u);
        if (out != address_of(local_8)) (void)gt_core_holder_reset(game, out, local_8);
        (void)gt_core_holder_destroy(game, &local_8);
        gt_core_holder_destroy(game, &local_4);
    } else if (mode == 1u) {
        (void)mImageFace_holder_from(game, address_of(local_0), a1);
        const Ptr<Object_089E17B8_object_v2> object = local_0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_089E17B8_source> source = holder->source;
        if (source == 0u) (void)gt_core_null_object_check(game);
        const u32 value = call_pointer(game, source->method_table->f30, {source}).v0;
        object->f1B0 = (object->f1B0 & ~2u) | ((value & 1u) << 1);
        gt_core_holder_destroy(game, &local_0);
    }
}

// mImageFace_reset_value_and_destroy_tree(this): after mWidget_reset_value_and_destroy_tree, clears +0x224 / +0x228 and resets the six textures
// +0x20C..+0x220 to null values (func_089E4C14).
GT_FUNCTION(0x089E1ABCu, mImageFace_reset_value_and_destroy_tree, Void, (Game &game, Ptr<mImageFace> self, u32 a1)) {
    constexpr u32 kNullValue = &g_empty_holder;
    GT_FRAME(0x40u);
    (void)mWidget_reset_value_and_destroy_tree(game, pointer_cast<Object_08969B48>(self), a1);
    self->f224 = 0u;
    self->f228 = 0u;
    for (const auto [member, slot] : {std::pair{528u, 20u}, std::pair{524u, 16u}, std::pair{536u, 12u}, std::pair{532u, 8u},
                                      std::pair{544u, 4u}, std::pair{540u, 0u}}) {
        (void)func_089E4C14(game, frame.at(slot), kNullValue);
        if (self + member != frame.at(slot)) (void)gt_core_holder_reset(game, self + member, word(game, frame.at(slot)));
        gt_core_holder_destroy(game, frame.at(slot));
    }
}

// mImageFace_reload_images(self, flag): three value objects are copied from self + 0x20C / +0x214 / +0x21C into frame +0x18 / +0x1C /
// +0x20 (func_089E4C24). For each of the three strings at self + 0x1A4 / +0x1A8 / +0x1AC, when `flag` is set or the copied
// object's first word is zero: an empty string gives a fresh value (func_089E4C14(temp, 0x08CF6ED8)), a non-empty one
// get_or_create_value_object(temp, resolve_cached_live_target(self), &string, bit 3, bit 2, bit 1 of self->+0x1B0); the result is assigned to the
// copy. Then under the lock 0x08CF55FC the three copies are assigned back (skipped when they are the same objects),
// self->+0x224 = 1, and the copies are destroyed.
GT_FUNCTION(0x089E1C90u, mImageFace_reload_images, Word, (Game &game, Ptr<Object_089E1C90> self, u32 force)) {
    const u32 flag = force & 0xFFu;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, first, 0x18u);
    GT_LOCAL(u32, second, 0x1Cu);
    GT_LOCAL(u32, third, 0x20u);
    const u32 lock = &g_m_image_face_texture_mutex;
    func_089E4C24(game, address_of(first), self + 0x20Cu);
    func_089E4C24(game, address_of(second), self + 0x214u);
    func_089E4C24(game, address_of(third), self + 0x21Cu);
    const auto rebuild = [&](Ptr<u32> copy, Ptr<u32> string_slot, Ptr<u32> full_temporary, Ptr<u32> empty_temporary) {
        if (flag == 0u && *copy != 0u) return;
        if (word(game, *string_slot - 0xCu) == 0u) {
            func_089E4C14(game, empty_temporary, &g_empty_holder);
            gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(copy), *empty_temporary);
            gt_core_holder_destroy(game, empty_temporary);
            return;
        }
        const Ptr<Object_089A41A8> owner = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
        const u32 bits = self->f1B0;
        get_or_create_value_object(game, full_temporary, owner, pointer_cast<u32>(string_slot), (bits >> 3) & 1u, (bits >> 2) & 1u, (bits >> 1) & 1u);
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(copy), *full_temporary);
        gt_core_holder_destroy(game, full_temporary);
    };
    rebuild(&first, address_of(self->f1A4), &local_14, &local_10);
    rebuild(&second, address_of(self->f1A8), &local_C, &local_8);
    rebuild(&third, address_of(self->f1AC), &local_4, &local_0);
    gt_libc_page_heap_heap_lock(game, lock);
    if (self + 0x20Cu != address_of(first)) gt_core_holder_reset(game, self + 0x20Cu, first);
    if (self + 0x214u != address_of(second)) gt_core_holder_reset(game, self + 0x214u, second);
    if (self + 0x21Cu != address_of(third)) gt_core_holder_reset(game, self + 0x21Cu, third);
    self->f224 = 1u;
    gt_libc_page_heap_heap_unlock(game, lock);
    gt_core_holder_destroy(game, &third);
    gt_core_holder_destroy(game, &second);
    return gt_core_holder_destroy(game, &first);
}

// mImageFace_copy_from(this, const panel *source): copy — base mColorFace_copy_from, the three strings +0x1A4..+0x1AC,
// flag bits 1-5 and 7-9 of +0x1B0, the block +0x1C0 (Vector4_assign, +0x1D0), ten words +0x1E0.. and four
// bytes +0x208...
GT_FUNCTION(0x089E1F4Cu, mImageFace_copy_from, Void, (Game &game, Ptr<Object_089E1F4C> self, Ptr<Object_0896E9F4_1> source)) {
    GT_FRAME(0x20u);
    (void)mColorFace_copy_from(game, self, source);
    if (source == 0u) return;
    for (const u32 at : {420u, 424u, 428u}) (void)String_assign(game, self + at, source + at);
    u32 flags = self->image_flags;
    for (const unsigned bit : {1u, 2u, 3u, 4u, 5u, 7u, 8u, 9u}) {
        flags = (flags & ~(1u << bit)) | (((source->style.fC0 >> bit) & 1u) << bit);
        self->image_flags = flags;
    }
    if (self + 448u != source + 448u) {
        (void)Vector4_assign(game, self + 448u, source + 448u);
        self->f1D0 = source->style.fE0;
    }
    for (u32 at = 480u; at <= 516u; at += 4u) put(game, self + at, word(game, source + at));
    for (u32 at = 520u; at <= 523u; ++at) put8(game, self + at, u8_at(game, source + at));
}

// mImageFace_construct_2(this): constructor — base mColorFace_construct_2, vtables 0x08CBC4E0 / 0x08CBC71C, flags +0x1B0
// (bits 3-5 and 7-9 cleared, 0x46 set), three empty strings, the null values +0x20C..+0x220 (func_089E4C14),
// scales 1 and the rest cleared.
GT_FUNCTION(0x089E20D0u, mImageFace_construct_2, Void, (Game &game, Ptr<mImageFace> self)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    constexpr u32 kNullValue = &g_empty_holder;
    GT_FRAME(0x10u);
    (void)mColorFace_construct_2(game, pointer_cast<Object_089E1F4C>(self));
    const u32 flags = self->flags;
    self->method_table = pointer_cast<Object_08966878_0>(methods_of_mImageFace);
    self->secondary_method_table = methods_08CBC71C;
    self->shadow_path = kEmptyString;
    self->flags = ((flags & ~0x38u) | 70u) & ~0x380u;
    self->image_path = kEmptyString;
    self->emission_path = kEmptyString;
    self->tex_env_color = 0u;
    self->f1D0 = 0xFFFFFFFFu;
    self->f1CC = 1.0f;
    for (const u32 at : {452u, 456u, 480u, 484u}) put(game, self + at, 0u);
    self->row_count = 1u;
    self->column_count = 1u;
    self->current_column = 0u;
    self->current_row = 0u;
    for (u32 at = 524u; at <= 544u; at += 4u) (void)func_089E4C14(game, self + at, kNullValue);
    self->texture_bottom_2 = 1.0f;
    self->f224 = 1u;
    for (const u32 at : {552u, 488u, 492u}) put(game, self + at, 0u);
    self->texture_right_1 = 1.0f;
    self->texture_top_1 = 0.0f;
    self->f1F8 = 1.0f;
    self->texture_bottom_1 = 1.0f;
    self->texture_left_2 = 0.0f;
}

GT_FUNCTION(0x089E2350u, mImageFace_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mImageFace> object = allocate_memory(game, 0x230u, 0x4u);
    mImageFace_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A0815C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089E23A0u, mImageFace_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mImageFace_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// 0x089E23E0 (size 0x230): mImageFace_construct, then func_08A0815C(this, &block).
GT_FUNCTION(0x089E23E0u, mImageFace_new_object_2, Word, (Game &game, u32 container)) {
    GT_FRAME(0x20u);
    const Ptr<mImageFace> object = allocate_memory(game, 0x230u, 4u);
    mImageFace_construct(game, object);
    put(game, frame.at(0u), object);
    return func_08A0815C(game, container, frame.at(0u));
}

// Script-binding setup of the class object `self`: lets its virtual +0x108 use the class name, takes the shared object of
// 0x08A06E14 into self+0x38 and registers the methods and properties (name, handlers).
GT_FUNCTION(0x089E2860u, mImageFace_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(Object_08C08714_2, local_A8, 0xA8u);

    const Ptr<Object_0880FA20_table> table = self->method_table;
    const u32 method = table->registration_method;
    String_from_text(game, frame.at(4u), text_08CA77A4, frame.at(1u));
    call_pointer(game, method, {self, frame.at(4u)});

    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, header);

    const Ptr<Object_08808D54> shared = mColorFace_the_class(game);
    if (shared != 0u) gt_core_object_retain_weak(game, shared);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, shared);

    const auto bind_function = [&](u32 name, u32 handler) { register_native_method(game, self, name, handler); };
    const auto bind_property = [&](u32 name, u32 handler) { register_attribute(game, self, name, handler, handler); };
    const auto bind_setter = [&](u32 name, u32 handler) { register_fixed_function_member(game, self, name, 0u, handler); };
    // Two constant word pairs are copied to the stack and passed by address.
    const auto copy_pairs = [&](u32 slot_a, Ptr<Object_089E2860_source_a_copy_pairs> source_a, u32 slot_b, Ptr<Object_089E2860_source_b_copy_pairs> source_b) {
        const u32 high_a = source_a->f4;
        const u32 high_b = source_b->f4;
        const u32 low_a = source_a->f0;
        const u32 low_b = source_b->f0;
        put(game, frame.at(slot_a), low_a);
        put(game, frame.at(slot_a + 4u), high_a);
        put(game, frame.at(slot_b), low_b);
        put(game, frame.at(slot_b + 4u), high_b);
    };

    register_method_by_symbol(game, self, &g_method_symbol, 0x089E23A0u);
    bind_function(text_08CA7838, 0x089E3334u);
    bind_function(text_08CA7848, 0x089E3334u);
    const u32 high = g_08C8D604;
    const u32 low = method_08C8D600[0u];
    local_A8.high = high;
    local_A8.low = low;
    func_08C08714(game, self, text_08CA7858, &local_A8);
    bind_property(text_08CA761C, 0x089E3334u);
    bind_property(text_08CA7864, 0x089E30BCu);
    bind_property(text_08CA7874, 0x089E35ACu);
    bind_setter(text_08CA7880, 0x089E2788u);
    bind_property(text_08CA765C, 0x089E17B8u);
    bind_property(text_08CA766C, 0x089E18BCu);
    bind_property(text_08CA7664, 0x089E19BCu);
    bind_setter(text_08CA788C, 0x089E11A4u);
    bind_setter(text_08CA789C, 0x089E126Cu);
    bind_setter(text_08CA78AC, 0x089E1334u);
    bind_setter(text_08CA78BC, 0x089E13FCu);
    copy_pairs(0xA0u, pointer_cast<Object_089E2860_source_a_copy_pairs>(method_08C8D5F8), 0x98u, pointer_cast<Object_089E2860_source_b_copy_pairs>(method_08C8D5F0));
    func_08C08434(game, self, text_08CA76BC, frame.at(0xA0u), frame.at(0x98u));
    copy_pairs(0x90u, pointer_cast<Object_089E2860_source_a_copy_pairs>(method_08C8D5E8), 0x88u, pointer_cast<Object_089E2860_source_b_copy_pairs>(method_08C8D5E0));
    func_08C08434(game, self, text_08CA76CC, frame.at(0x90u), frame.at(0x88u));
    copy_pairs(0x80u, pointer_cast<Object_089E2860_source_a_copy_pairs>(method_08C8D5D8), 0x78u, pointer_cast<Object_089E2860_source_b_copy_pairs>(method_08C8D5D0));
    func_08C08434(game, self, text_08CA76DC, frame.at(0x80u), frame.at(0x78u));
    copy_pairs(0x70u, pointer_cast<Object_089E2860_source_a_copy_pairs>(method_08C8D5C8), 0x68u, pointer_cast<Object_089E2860_source_b_copy_pairs>(method_08C8D5C0));
    func_08C085B0(game, self, text_08CA76EC, frame.at(0x70u), frame.at(0x68u));
    copy_pairs(0x60u, pointer_cast<Object_089E2860_source_a_copy_pairs>(method_08C8D5B8), 0x58u, pointer_cast<Object_089E2860_source_b_copy_pairs>(method_08C8D5B0));
    func_08C082B8(game, self, text_08CA76FC, frame.at(0x60u), frame.at(0x58u));
    copy_pairs(0x50u, pointer_cast<Object_089E2860_source_a_copy_pairs>(method_08C8D5A8), 0x48u, pointer_cast<Object_089E2860_source_b_copy_pairs>(method_08C8D5A0));
    func_08C082B8(game, self, text_08CA7708, frame.at(0x50u), frame.at(0x48u));
    bind_function(text_08CA78CC, 0x089E14C4u);
    copy_pairs(0x40u, pointer_cast<Object_089E2860_source_a_copy_pairs>(method_08C8D598), 0x38u, pointer_cast<Object_089E2860_source_b_copy_pairs>(method_08C8D590));
    func_08C08434(game, self, text_08CA7694, frame.at(0x40u), frame.at(0x38u));
    copy_pairs(0x30u, pointer_cast<Object_089E2860_source_a_copy_pairs>(method_08C8D588), 0x28u, pointer_cast<Object_089E2860_source_b_copy_pairs>(method_08C8D580));
    func_08C08434(game, self, text_08CA76A8, frame.at(0x30u), frame.at(0x28u));
    copy_pairs(0x20u, pointer_cast<Object_089E2860_source_a_copy_pairs>(method_08C8D578), 0x18u, pointer_cast<Object_089E2860_source_b_copy_pairs>(method_08C8D570));
    func_08C082B8(game, self, text_08CA7714, frame.at(0x20u), frame.at(0x18u));
    copy_pairs(0x10u, pointer_cast<Object_089E2860_source_a_copy_pairs>(method_08C8D568), 0x08u, pointer_cast<Object_089E2860_source_b_copy_pairs>(method_08C8D560));
    return func_08C082B8(game, self, text_08CA771C, frame.at(0x10u), frame.at(0x08u));
}

GT_FUNCTION(0x089E2ED4u, func_089E2ED4, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76E84;
    StringTree_erase_subtree(game, &g_08D76E7C, argument_value);
}

GT_FUNCTION(0x089E2F24u, clear_static_names_tree, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = func_08C0919C(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089E2F68u, register_global_list_static_names, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08C0919C(game);
    }
    register_global_list_node_names(game, object);
}

} // namespace gt::game
