// Structured rewrites of functions from 089F1550 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089F1550 {

using namespace gt::game::structured;

namespace {

// Drops one use of the reference-counted string whose characters start at `data` (the shared empty string is left alone).
static void release_string_079(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 kEmptyHeader = &g_empty_string_sentinel;
    const u32 header = data - 0xCu;
    give(ctx, kEmptyHeader);
    if (header == kEmptyHeader) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_089F1550
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089F1550;

// Address `offset` bytes into the 64-byte record of the object's current index: the stored index, or, when the flag at +0x8C
// is set, the one counted back from the result of virtual +0x1C8.
static u32 record_address_079(Game &game, u32 object, u32 offset) {
    GT_FRAME(0x10u);
    u32 index;
    if (u8_at(game, object + 0x8Cu) != 0u) {
        const u32 total = call_virtual(game, object, 0x1C8u, {object}).v0;
        index = total - word(game, object + 0xA4u) - 1u;
    } else {
        index = word(game, object + 0xA4u);
    }
    return word(game, object + 0xA8u) + index * 64u + offset;
}

// Brings the list at owner+0x20 to `count` items (second argument): a longer list loses its tail through 0x08B85798, a
// shorter one gets the missing ones from 0x08B85F30. The scratch value built by 0x08A76AA0 is destroyed afterwards.
GT_FUNCTION(0x089F1550u, resize_holder_list, Void, (Game &game, Ptr<Object_089F1550> owner, u32 count)) {
    const Ptr<Object_089F1550_list> list = address_of(owner->holder_list);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch, 0u);
    Holder_make_empty(game, address_of(scratch));
    const u32 first = owner->holder_list.f0;
    const Ptr<u32> end = list->end;
    const u32 size = static_cast<u32>(signed_of(end - first) >> 2);
    if (count < size) {
        erase_holder_range(game, pointer_cast<Object_089E8408_current>(list), first + count * 4u, end);
    } else {
        fill_insert_holder_copies(game, pointer_cast<Object_089E8408_current>(list), end, count - size, &scratch);
    }
    gt_core_holder_destroy(game, &scratch);
}

// Builds eight position / texture-coordinate pairs from the two coordinate tables (scaled by the floats at size+0x18/+0x1C)
// and passes them to the sink's virtual +0x10C. Model kind 1 has no colours; kind 4 blends its four corner colours.
GT_FUNCTION(0x089F2028u, draw_textured_vertices, Void, (Game &game, Ptr<Object_089E1C90> model, Ptr<Object_08809BB0_1> sink, Ptr<Object_089F2028_2> size, Ptr<float> table_a, Ptr<float> table_b)) {
    constexpr u32 kLabelAddress = &g_quad_texture;
    GT_FRAME(0x160u);
    const u32 blended = frame.at(0u);
    const u32 positions = frame.at(0x10u);
    const u32 coordinates = frame.at(0x50u);
    const u32 colours = frame.at(0x90u);
    for (u32 offset = 0u; offset < 0x80u; offset += 4u) put_float(game, colours + offset, 1.0f);
    const float scale_b = size->scale_b;
    const float scale_a = size->scale_a;

    const auto draw = [&](u32 colour_array) {
        const Ptr<Object_08988F44_answer> vtable = sink->method_table;
        const u32 label = word(game, kLabelAddress);
        const u32 method = vtable->draw_method;
        low_word_before(game, vtable);
        call_address(game, method, {sink, label, 8u, positions, coordinates, colour_array});
    };

    if (func_08A06EC8(game, pointer_cast<Object_08A06EC8>(model)) == 1u) {
        for (u32 i = 0u; i < 8u; ++i) {
            float u_b = table_b[(i & 1u) + 4u];
            float u_a = table_a[(i / 2u) + 4u];
            const float position_b = table_b[i & 1u];
            u_b = scale_b * u_b;
            u_a = scale_a * u_a;
            const float position_a = table_a[i / 2u];
            put_float(game, positions + i * 8u + 4u, position_b);
            put_float(game, positions + i * 8u, position_a);
            put_float(game, coordinates + i * 8u + 4u, u_b);
            put_float(game, coordinates + i * 8u, u_a);
        }
        draw(0u);
        return;
    }
    if (func_08A06EC8(game, pointer_cast<Object_08A06EC8>(model)) != 4u) return;

    const Ptr<float> corner0 = func_08A06E94(game, pointer_cast<Object_08A06E94>(model), 0u);
    const Ptr<float> corner1 = func_08A06E94(game, pointer_cast<Object_08A06E94>(model), 1u);
    const Ptr<float> corner2 = func_08A06E94(game, pointer_cast<Object_08A06E94>(model), 2u);
    const Ptr<float> corner3 = func_08A06E94(game, pointer_cast<Object_08A06E94>(model), 3u);
    for (u32 i = 0u; i < 8u; ++i) {
        const float s = table_a[(i / 2u) + 4u];
        const float t = table_b[(i & 1u) + 4u];
        const float position_b = table_b[i & 1u];
        const float u_a = scale_a * s;
        const float u_b = scale_b * t;
        const float position_a = table_a[i / 2u];
        put_float(game, positions + i * 8u + 4u, position_b);
        const float rest_s = 1.0f - s;
        const float rest_t = 1.0f - t;
        put_float(game, positions + i * 8u, position_a);
        put_float(game, coordinates + i * 8u + 4u, u_b);
        put_float(game, coordinates + i * 8u, u_a);

        float colour[4];
        for (u32 channel = 0u; channel < 4u; ++channel) {
            const float c0 = corner0[channel];
            const float c1 = corner1[channel];
            const float c3 = corner3[channel];
            const float c2 = corner2[channel];
            const float top = rest_s * c0 + s * c1;
            const float bottom = rest_s * c3 + s * c2;
            colour[channel] = top * rest_t + t * bottom;
        }
        for (u32 channel = 0u; channel < 4u; ++channel) put_float(game, blended + channel * 4u, colour[channel]);
        Vector4_assign(game, colours + i * 16u, blended);
    }
    draw(colours);
}

// Initialiser of a screen object: calls its virtual +0x108 with a formatted name, takes a new reference to the handle of
// 0x089DF9E4 into +0x38, and registers its handlers.
GT_FUNCTION(0x089F4360u, mFrameImageFace_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CA8158, frame.at(1u));
    call_address(game, method, {object, text});
    release_string_079(game.rt, game.ctx, word(game, text), frame.at(0u));

    const Ptr<Object_08808D54> handle = mImageFace_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    u32 result = register_method_by_symbol(game, object, &g_method_symbol, 0x089F3C90u);
    static constexpr u32 kHandlers[][2] = {
        {text_08CA81D8, 0x089F2A10u}, {text_08CA81E8, 0x089F2A98u}, {text_08CA81F8, 0x089F2B20u}, {text_08CA8208, 0x089F2BA8u},
        {text_08CA8218, 0x089F2C30u}, {text_08CA8228, 0x089F2CB8u}, {text_08CA8238, 0x089F2D40u}, {text_08CA8248, 0x089F2558u},
    };
    for (const auto &handler : kHandlers) result = register_native_method(game, object, handler[0], handler[1]);
    return result;
}

// When the mode (third argument) is 2: builds a target and two values from `source` (fourth argument), stores the first
// value at target+0x1C and a new reference to the second at target+0x20.
GT_FUNCTION(0x089F5660u, set_event_context_and_widget, Word, (Game &game, u32, u32 second, u32 mode, Ptr<Object_089F5660_3> source)) {
    GT_FRAME(0x30u);
    if (mode != 2u) return 2u;
    GT_LOCAL(u32, target_holder, 0u);
    GT_LOCAL(u32, value_holder, 4u);
    GT_LOCAL(u32, handle_holder, 8u);
    mFocusLeaveEvent_holder_from(game, address_of(target_holder), second);
    mRenderContext_holder_from(game, &value_holder, pointer_cast<Object_089AB2C4_1>(source));
    mWidget_holder_from(game, address_of(handle_holder), address_of(source->widget_holder));

    u32 target = target_holder;
    u32 value = value_holder;
    if (target == 0u) {
        gt_core_null_object_check(game);
        value = value_holder;
    }
    Ptr<Object_089F5660_target>(target)->f1C = value;

    target = target_holder;
    u32 handle = handle_holder;
    if (target == 0u) {
        gt_core_null_object_check(game);
        handle = handle_holder;
    }
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = Ptr<Object_089F5660_target_v2>(target)->f20;
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    Ptr<Object_089F5660_target_v2>(target)->f20 = handle;

    gt_core_holder_destroy(game, &handle_holder);
    gt_core_holder_destroy(game, &value_holder);
    return gt_core_holder_destroy(game, &target_holder);
}

// Stores the item at self+0x78 and, when it is an instance of the class 0x08A06E14 names for self, also at self+0x9C.
GT_FUNCTION(0x089F6218u, set_item, Void, (Game &game, Ptr<mFadeActor> self, Ptr<Object_08808D54> item)) {
    GT_FRAME(0x10u);
    self->widget = item;
    const u32 type = mColorFace_the_class(game);
    if (gt_game_isInstanceOf(game, item, type) != 0u) {
        const Ptr<Object_08808D54> stored = self->widget;
        self->stored_item = stored;
    }
}

// Initialiser of a screen object: calls its virtual +0x108 with a formatted name, takes a new reference to the handle of
// 0x08A0F03C into +0x38, and registers its handlers and its named properties (their 8-byte delegates come from static data).
GT_FUNCTION(0x089F7298u, mFadeActor_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x70u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CA83EC, frame.at(1u));
    call_address(game, method, {object, text});
    release_string_079(game.rt, game.ctx, word(game, text), frame.at(0u));

    const Ptr<Object_08808D54> handle = mActor_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    register_method_by_symbol(game, object, &g_method_symbol, 0x089F6EA0u);
    u32 result = register_value_member_with_pair(game, object, table_member_registrations, 0x089F6C34u);

    struct Accessors {
        u32 getter;
        u32 setter;
        u32 getter_slot;
        u32 setter_slot;
        u32 name;
        u32 add;
    };
    static constexpr Accessors kAccessors[] = {
        {method_08C8DA54, method_08C8DA4C, 0x58u, 0x50u, text_08CA8398, 0x08C0B958u},
        {method_08C8DA44, method_08C8DA3C, 0x48u, 0x40u, text_08CA8480, 0x08C0B958u},
        {method_08C8DA34, method_08C8DA2C, 0x38u, 0x30u, text_08CA848C, 0x08C0B958u},
        {method_08C8DA24, method_08C8DA1C, 0x28u, 0x20u, text_08CA83B8, 0x08C0B7DCu},
    };
    for (const Accessors &entry : kAccessors) {
        const u32 getter_high = word(game, entry.getter + 4u);
        const u32 setter_high = word(game, entry.setter + 4u);
        const u32 getter_low = word(game, entry.getter);
        const u32 setter_low = word(game, entry.setter);
        const u32 getter = frame.at(entry.getter_slot);
        const u32 setter = frame.at(entry.setter_slot);
        put(game, getter, getter_low);
        put(game, getter + 4u, getter_high);
        put(game, setter, setter_low);
        put(game, setter + 4u, setter_high);
        low_word_before(game, getter_low);
        result = call_address(game, entry.add, {object, entry.name, getter, setter, getter_high, setter_high}).v0;
    }

    struct Single {
        u32 source;
        u32 slot;
        u32 name;
    };
    static constexpr Single kSingles[] = {
        {method_08C8DA14, 0x18u, text_08CA838C},
        {method_08C8DA0C, 0x10u, text_08CA8498},
        {method_08C8DA04, 0x8u, text_08CA84A0},
    };
    for (const Single &entry : kSingles) {
        const u32 high = word(game, entry.source + 4u);
        const u32 low = word(game, entry.source);
        const u32 delegate = frame.at(entry.slot);
        put(game, delegate, low);
        put(game, delegate + 4u, high);
        result = register_fade_actor_property(game, object, entry.name, 0u, delegate);
    }
    return result;
}

// Address of byte 0x30 of the object's current 64-byte record.
GT_FUNCTION(0x089F7CB4u, get_record_fourth_quarter, Word, (Game &game, Ptr<mFaceColorInterpolator> object)) {
    return record_address_079(game, object, 0x30u);
}

// Address of byte 0x20 of the object's current 64-byte record.
GT_FUNCTION(0x089F7EFCu, get_record_third_quarter, Word, (Game &game, Ptr<mFaceColorInterpolator> object)) {
    return record_address_079(game, object, 0x20u);
}

// Applies `object` to the list by mode (third argument): 0 takes a value from it and stores it in the list holder, 1 hands it
// the value made from `point` (fourth argument). Other modes do nothing and return 1.
GT_FUNCTION(0x089F83A8u, mFaceColorInterpolator_start_value, Void, (Game &game, u32 list, u32 object, u32 mode, u32 point)) {
    GT_FRAME(0x50u);
    if (mode == 0u) {
        GT_LOCAL(Object_089F7E5C, owner_holder, 4u);
        mFaceColorInterpolator_holder_from(game, &owner_holder, object);
        const Ptr<Object_089F7D1C> owner = owner_holder.f0;
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089F9B34> item = mFaceColorInterpolator_getStartValue(game, owner, 0u);
        const u32 item_holder = frame.at(0xCu);
        copy_color_array_storage(game, item_holder, item);
        GT_LOCAL(u32, value_holder, 8u);
        build_color_array_from_copy(game, address_of(value_holder), item_holder);
        const u32 value = value_holder;
        if (list != address_of(value_holder)) gt_core_holder_reset(game, list, value);
        gt_core_holder_destroy(game, &value_holder);
        destroy_range_and_free(game, item_holder);
        gt_core_holder_destroy(game, &owner_holder.f0);
        return;
    }
    if (mode != 1u) return;
    GT_LOCAL(Object_089F7BD4_1, point_holder, 0x1Cu);
    construct_from_color(game, pointer_cast<Object_089F9D80>(&point_holder), point);
    GT_LOCAL(Object_089F7E5C, owner_holder, 0u);
    mFaceColorInterpolator_holder_from(game, &owner_holder, object);
    const Ptr<Object_089F7BD4> owner = owner_holder.f0;
    if (owner == 0u) gt_core_null_object_check(game);
    set_all_start_values_2(game, owner, &point_holder);
    gt_core_holder_destroy(game, &owner_holder.f0);
    destroy_range_and_free(game, pointer_cast<Object_089F9B34>(&point_holder));
}

} // namespace gt::game
