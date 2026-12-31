// Structured rewrites of functions from 08A04354 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A04354 {

using namespace gt::game::structured;

namespace {

// Releases the reference-counted string whose characters start at `data` (header of 0xC bytes before them); the shared empty
// one is left alone and v0 keeps its address.
static void release_string_082(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 empty_string = &g_empty_string_sentinel;
    const u32 header = data - 0xCu;
    give(ctx, empty_string);
    if (header != empty_string) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08A04354
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A04354;

// The script accessor shared by two properties: mode 0 reads the property (through `getter`) into `result`, mode 1 builds a
// value from `value` and stores it (through `setter`). `source` holds the object the property belongs to.
static u32 access_property_082(Game &game, u32 result, u32 source, u32 mode, u32 value, u32 getter, u32 setter) {
    GT_FRAME(0x70u);
    if (mode == 0u) {
        GT_LOCAL(u32, holder, 4u);
        mColorInterpolator_holder_from(game, address_of(holder), source);
        const u32 object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 property = call_address(game, getter, {object, 0u}).v0;
        GT_LOCAL(Object_08BEFE64_1, copy, 0x10u);
        copy_vec4_over_default_2(game, address_of(copy), property);
        const u32 field_10 = word(game, property + 0x10u);
        GT_LOCAL(u32, made, 8u);
        copy.color = field_10;
        make_color_object(game, address_of(made), &copy);
        if (result != address_of(made)) gt_core_holder_reset(game, result, made);
        gt_core_holder_destroy(game, &made);
        return gt_core_holder_destroy(game, &holder);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(float, converted, 0x30u);
    read_color_from_array(game, &converted, value);
    GT_LOCAL(u32, holder, 0u);
    mColorInterpolator_holder_from(game, address_of(holder), source);
    const u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    call_address(game, setter, {object, address_of(converted)});
    return gt_core_holder_destroy(game, &holder);
}

// Script function: blends the colours of arguments[0] and arguments[1] by the weight that arguments[2] gives (virtual +0x54)
// and assigns the new colour to `result`. Needs at least 3 arguments (`count`).
GT_FUNCTION(0x08A04354u, MColorObject_interpolate, Void, (Game &game, u32 result, s32 count, Ptr<Object_08A04354_2> arguments)) {
    GT_FRAME(0x60u);
    if (count < 3) return;
    GT_LOCAL(u32, first_holder, 4u);
    GT_LOCAL(u32, second_holder, 8u);
    mColorObject_holder_from(game, &first_holder, arguments);
    mColorObject_holder_from(game, &second_holder, arguments + 4u);
    const Ptr<Object_08A04354_weight_object> weight_object = arguments->weight_object;
    if (weight_object == 0u) gt_core_null_object_check(game);
    const u32 weight_method = weight_object->method_table->f54;
    low_word_before(game, weight_method);
    const float weight = call_pointer(game, weight_method, {weight_object}).f0;
    const u32 first = first_holder;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 second = second_holder;
    if (second == 0u) gt_core_null_object_check(game);
    const float rest = 1.0f - weight;
    float blended[4];
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 channel = 0x20u + i * 4u;
        blended[i] = psp_mul(weight, float_at(game, first + channel)) + psp_mul(rest, float_at(game, second + channel));
    }
    const u32 colour = frame.at(0x10u);
    for (u32 i = 0u; i < 4u; ++i) put_float(game, colour + i * 4u, blended[i]);
    put(game, frame.at(0x20u), 0xFFFFFFFFu);
    GT_LOCAL(u32, made, 0u);
    mColorObject_new_object_for_2(game, &made, colour);
    if (result != address_of(made)) gt_core_holder_reset(game, result, made);
    gt_core_holder_destroy(game, &made);
    gt_core_holder_destroy(game, &second_holder);
    gt_core_holder_destroy(game, &first_holder);
}

// Script accessor: mode 0 assigns to `result` an integer object with the field +0x30 of the object behind `source`; mode 1
// turns the value that (*value_holder) answers (virtual +0x3C) into an object and copies it to that field's block at +0x20.
GT_FUNCTION(0x08A04704u, mColorObject_color_index, Word, (Game &game, u32 result, u32 source, u32 mode, Ptr<Object_08A04704_3> value_holder)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, holder, 0xCu);
    mColorObject_holder_from(game, &holder, source);
    if (mode == 0u) {
        const Ptr<Object_08A04704_owner> owner = holder;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 number = owner->f30;
        GT_LOCAL(u32, made, 8u);
        adhoc_new_integer_object(game, address_of(made), number);
        if (result != address_of(made)) gt_core_holder_reset(game, result, made);
        gt_core_holder_destroy(game, &made);
    } else if (mode == 1u) {
        const Ptr<Object_08A04704_owner_v2> owner = holder;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 object = value_holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 answer = call_virtual(game, object, 0x3Cu, {object}).v0;
        GT_LOCAL(u32, text, 4u);
        construct_name_from_key(game, &text, answer);
        GT_LOCAL(Object_08A0B050, produced, 0x10u);
        construct_from_key(game, &produced, address_of(text));
        const Ptr<Object_08A04704_target> target = address_of(owner->f20);
        if (target != address_of(produced)) {
            Vector4_assign(game, target, address_of(produced));
            target->f10 = produced.color_index;
        }
        release_string_082(game.rt, game.ctx, text, frame.at(0u));
    }
    return gt_core_holder_destroy(game, &holder);
}

// Script accessor (result, source, mode, value): mode 0 reads through 0x08A04FB4, mode 1 writes through 0x08A05490.
GT_FUNCTION(0x08A05528u, mColorInterpolator_start_value, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value)) {
    return access_property_082(game, result, source, mode, value, 0x08A04FB4u, 0x08A05490u);
}

// Script accessor (result, source, mode, value): mode 0 reads through 0x08A04FD0, mode 1 writes through 0x08A05640.
GT_FUNCTION(0x08A056D8u, mColorInterpolator_end_value, Word, (Game &game, u32 result, u32 source, u32 mode, u32 value)) {
    return access_property_082(game, result, source, mode, value, 0x08A04FD0u, 0x08A05640u);
}

// Registers a component class on `self`: names it, replaces the weak reference at +0x38 and declares its script members.
GT_FUNCTION(0x08A06244u, mColorInterpolator_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x40u);
    const u32 name = frame.at(4u);
    const u32 set_name = self->method_table->registration_method;
    String_from_text(game, name, text_08CA8EB0, frame.at(1u));
    call_address(game, set_name, {self, name});
    release_string_082(game.rt, game.ctx, word(game, name), frame.at(0u));
    const Ptr<Object_08808D54> parent = mInterpolator_the_class(game);
    if (parent != 0u) gt_core_object_retain_weak(game, parent);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, parent);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A066F0u);
    register_attribute(game, self, text_08CA8E2C, 0x08A05528u, 0x08A05528u);
    u32 result = register_attribute(game, self, text_08CA8E38, 0x08A056D8u, 0x08A056D8u);
    struct Member {
        u32 declare;
        u32 label;
        u32 default_value;
        u32 slot;
    };
    const Member members[] = {{0x08C10D98u, text_08CA8EDC, method_08C8DD94, 0x20u},
                              {0x08C11138u, text_08CA8EEC, method_08C8DD8C, 0x18u},
                              {0x08C10D98u, text_08CA8EFC, method_08C8DD84, 0x10u},
                              {0x08C11138u, text_08CA8F08, method_08C8DD7C, 0x8u}};
    for (const Member &member : members) {
        const u32 second = word(game, member.default_value + 4u);
        const u32 first = word(game, member.default_value);
        const u32 pair = frame.at(member.slot);
        put(game, pair, first);
        put(game, pair + 4u, second);
        low_word_before(game, member.default_value);
        result = call_address(game, member.declare, {self, member.label, pair, first, second}).v0;
    }
    return result;
}

// Constructor of `self`: sets its vtables, allocates the block at +0xA8 (begin, end, capacity) and initialises its 4 bytes
// with 0x08BE78E8 from a temporary of -1 and 1.0 parameters.
GT_FUNCTION(0x08A065A0u, mColorInterpolator_construct, Void, (Game &game, Ptr<mColorInterpolator> self)) {
    const Ptr<Object_08BE6244> block = address_of(self->elements);
    GT_FRAME(0x90u);
    GT_LOCAL(Object_089D76A8, temporary, 0x10u);
    constexpr u32 temporary_table = methods_08CCFF88;
    mInterpolator_construct_2(game, pointer_cast<mInterpolator>(self));
    self->method_table = pointer_cast<Object_08A04C14_0>(methods_of_mColorInterpolator);
    self->second_method_table = methods_08CC738C;
    block->begin = 0u;
    block->end = 0u;
    block->capacity = 0u;
    const Ptr<Object_08C10EE8_2> buffer = allocate_memory(game, 0u, 4u);
    block->begin = pointer_cast<Object_08BE7730>(buffer);
    block->end = pointer_cast<Object_08BE7730_1>(buffer);
    block->capacity = buffer;
    Class_08CCF440_construct_2(game, &temporary);
    temporary.element[0].f50 = 0xFFFFFFFFu;
    temporary.element[0].f30 = 0xFFFFFFFFu;
    temporary.element[0].f40 = 1.0f;
    temporary.element[0].f0 = temporary_table;
    for (const u32 offset : {0x3Cu, 0x38u, 0x34u, 0x30u, 0x5Cu, 0x58u, 0x54u}) put_float(game, frame.at(offset), 1.0f);
    construct_element_copies_3(game, pointer_cast<Object_08BE78E8>(buffer), 0u, pointer_cast<Object_08BE78E8_2>(&temporary));
    temporary.element[0].f0 = temporary_table;
    func_089D6684(game, &temporary.element[0].f0);
    const Ptr<Object_08C10EE8_2> begin = pointer_cast<Object_08C10EE8_2>(block->begin);
    block->end = pointer_cast<Object_08BE7730_1>(begin);
    self->fB4 = 0u;
}

// Sets flag 4 of self +0x1A0, and clears it again if any entry of the list at +0x10C has a level (+0xC) below 1.
GT_FUNCTION(0x08A06ED8u, update_all_levels_full_flag, Word, (Game &game, Ptr<mColorFace> self)) {
    Ptr<Object_08A06ED8_result> result = 0u;
    const Ptr<Object_089F9B34> list = address_of(self->face_color);
    GT_FRAME(0x30u);
    const Ptr<Object_08A06ED8_result> flags = self->level_flags | 4u;
    self->level_flags = flags;
    const s32 count = signed_of((result = func_089FA8A0(game, pointer_cast<Object_089FA8A0>(list))));
    if (count <= 0) return result;
    for (s32 index = 0; index != count; ++index) {
        const Ptr<Object_08A06ED8_result> entry = func_089F9B34(game, list, static_cast<u32>(index)); result = entry;
        if (entry->level < 1.0f) {
            const Ptr<Object_08A06ED8_result> cleared = self->level_flags & ~4u;
            self->level_flags = cleared;
            result = cleared;
            break;
        }
    }
    return result;
}

// Sets the level f12 (+0xC, with -1 at +0x10) of entry `index` (clamped to the last) of the list at self +0x10C, or of every
// entry when `index` is negative; then updates the flag (0x08A06ED8).
GT_FUNCTION(0x08A074C0u, mColorFace_set_entry_level, Word, (Game &game, Ptr<mColorFace> self, s32 index, float level)) {
    {
        const Ptr<Object_089F9B34> list = address_of(self->face_color);
        GT_FRAME(0x30u);
        const s32 count = signed_of(func_089FA8A0(game, pointer_cast<Object_089FA8A0>(list)));
        if (index >= 0) {
            if (index >= count) index = count - 1;
            const Ptr<Object_08A074C0_entry> entry = func_089F9B34(game, list, static_cast<u32>(index));
            entry->f10 = 0xFFFFFFFFu;
            entry->fC = level;
        } else if (count > 0) {
            for (s32 i = 0; i != count; ++i) {
                const Ptr<Object_08A074C0_entry_v2> entry = func_089F9B34(game, list, static_cast<u32>(i));
                entry->f10 = 0xFFFFFFFFu;
                entry->fC = level;
            }
        }
    }
    return update_all_levels_full_flag(game, self);
}

// Script call (-, source, count, arguments): calls virtual +0x1B8 of the object behind `source` with the integer of
// arguments[1] (-1 if count < 2) and the float of arguments[0].
GT_FUNCTION(0x08A082A8u, MColorFace_setAlpha, Void, (Game &game, u32, u32 source, s32 count, Ptr<Object_08A082A8_3> arguments)) {
    GT_FRAME(0x30u);
    if (count <= 0) return;
    GT_LOCAL(u32, holder, 0u);
    mColorFace_holder_from(game, address_of(holder), source);
    u32 number = 0xFFFFFFFFu;
    if (count >= 2) {
        const u32 second = arguments->f4;
        if (second == 0u) gt_core_null_object_check(game);
        number = call_virtual(game, second, 0x3Cu, {second}).v0;
    }
    const Ptr<Object_08A082A8_target> target = holder;
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A082A8_first> first = arguments->f0;
    const u32 method = target->method_table->f1B8;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 float_method = first->method_table->f54;
    low_word_before(game, float_method);
    const float amount = call_pointer(game, float_method, {first}).f0;
    call_address(game, method, {target, number}, {amount});
    gt_core_holder_destroy(game, &holder);
}

// Script accessor (result, source, mode, value) of the 2-bit field at bits 6-7 of +0x1A0: mode 0 reads it as an integer
// object, mode 1 writes it from (*value).
GT_FUNCTION(0x08A085B0u, mColorFace_blend_func, Word, (Game &game, u32 result, u32 source, u32 mode, Ptr<Object_08A085B0_3> value)) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, holder, 4u);
        mColorFace_holder_from(game, address_of(holder), source);
        const Ptr<Object_08A085B0_object> object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 flags = object->f1A0;
        GT_LOCAL(u32, made, 8u);
        adhoc_new_integer_object(game, address_of(made), bit_field(flags, 6u, 2u));
        if (result != address_of(made)) gt_core_holder_reset(game, result, made);
        gt_core_holder_destroy(game, &made);
        return gt_core_holder_destroy(game, &holder);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, holder, 0u);
    mColorFace_holder_from(game, address_of(holder), source);
    const Ptr<Object_08A085B0_object_v2> object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 number_object = value->f0;
    if (number_object == 0u) gt_core_null_object_check(game);
    const u32 number = call_virtual(game, number_object, 0x3Cu, {number_object}).v0;
    object->f1A0 = with_bit_field(object->f1A0, number, 6u, 2u);
    return gt_core_holder_destroy(game, &holder);
}

// Copies the 0x14-byte value at `value` into entry `index` (clamped to the last) of the list at self +0x10C, or into every
// entry when `index` is negative; then updates the flag (0x08A06ED8).
GT_FUNCTION(0x08A086B0u, set_color_3, Word, (Game &game, Ptr<mColorFace> self, Ptr<Object_08A086B0_1> value, s32 index)) {
    {
        const Ptr<Object_089F9B34> list = address_of(self->face_color);
        GT_FRAME(0x20u);
        const s32 count = signed_of(func_089FA8A0(game, pointer_cast<Object_089FA8A0>(list)));
        if (index >= 0) {
            if (index >= count) index = count - 1;
            const Ptr<Object_08A086B0_entry> entry = func_089F9B34(game, list, static_cast<u32>(index));
            if (entry != value) {
                Vector4_assign(game, entry, value);
                entry->f10 = value->f10;
            }
        } else if (count > 0) {
            for (s32 i = 0; i != count; ++i) {
                const Ptr<Object_08A086B0_entry_v2> entry = func_089F9B34(game, list, static_cast<u32>(i));
                if (entry != value) {
                    Vector4_assign(game, entry, value);
                    entry->f10 = value->f10;
                }
            }
        }
    }
    return update_all_levels_full_flag(game, self);
}

} // namespace gt::game
