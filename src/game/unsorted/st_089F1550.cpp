// Structured rewrites of functions from 089F1550 on, in address order (each was a register-style body before; same address, same behaviour).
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
    constexpr u32 kEmptyHeader = 0x08D74FD0u;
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
    Frame frame(game, 0x10u);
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
GT_FUNCTION(0x089F1550u, func_089F1550, Void, (Game &game, Ptr<Object_089F1550> owner, u32 count)) {
    const Ptr<Object_089F1550_list> list = address_of(owner->f20);
    Frame frame(game, 0x20u);
    const u32 scratch = frame.at(0u);
    func_08A76AA0(game, scratch);
    const u32 first = owner->f20.f0;
    const Ptr<u32> end = list->f4;
    const u32 size = static_cast<u32>(signed_of(end - first) >> 2);
    if (count < size) {
        func_08B85798(game, pointer_cast<Object_089E8408_current>(list), first + count * 4u, end);
    } else {
        func_08B85F30(game, pointer_cast<Object_089E8408_current>(list), end, count - size, scratch);
    }
    gt_core_holder_destroy(game, scratch);
}

// Builds eight position / texture-coordinate pairs from the two coordinate tables (scaled by the floats at size+0x18/+0x1C)
// and passes them to the sink's virtual +0x10C. Model kind 1 has no colours; kind 4 blends its four corner colours.
GT_FUNCTION(0x089F2028u, func_089F2028, Void, (Game &game, Ptr<Object_089E1C90> model, Ptr<Object_08809BB0_1> sink, Ptr<Object_089F2028_2> size, Ptr<float> table_a, Ptr<float> table_b)) {
    constexpr u32 kLabelAddress = 0x08C8CC14u;
    Frame frame(game, 0x160u);
    const u32 blended = frame.at(0u);
    const u32 positions = frame.at(0x10u);
    const u32 coordinates = frame.at(0x50u);
    const u32 colours = frame.at(0x90u);
    for (u32 offset = 0u; offset < 0x80u; offset += 4u) put_float(game, colours + offset, 1.0f);
    const float scale_b = size->f1C;
    const float scale_a = size->f18;

    const auto draw = [&](u32 colour_array) {
        const Ptr<Object_08988F44_answer> vtable = sink->f0;
        const u32 label = word(game, kLabelAddress);
        const u32 method = vtable->f10C;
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
        func_089641C4(game, colours + i * 16u, blended);
    }
    draw(colours);
}

// Initialiser of a screen object: calls its virtual +0x108 with a formatted name, takes a new reference to the handle of
// 0x089DF9E4 into +0x38, and registers its handlers.
GT_FUNCTION(0x089F4360u, func_089F4360, Word, (Game &game, Ptr<Object_08808D54> object)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, text, 0x08CA8158u, frame.at(1u));
    call_address(game, method, {object, text});
    release_string_079(game.rt, game.ctx, word(game, text), frame.at(0u));

    const Ptr<Object_08808D54> handle = func_089DF9E4(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    result = func_08B8850C(game, object, 0x08CF6F14u, 0x089F3C90u);
    static constexpr u32 kHandlers[][2] = {
        {0x08CA81D8u, 0x089F2A10u}, {0x08CA81E8u, 0x089F2A98u}, {0x08CA81F8u, 0x089F2B20u}, {0x08CA8208u, 0x089F2BA8u},
        {0x08CA8218u, 0x089F2C30u}, {0x08CA8228u, 0x089F2CB8u}, {0x08CA8238u, 0x089F2D40u}, {0x08CA8248u, 0x089F2558u},
    };
    for (const auto &handler : kHandlers) result = func_08B87108(game, object, handler[0], handler[1]);
    return result;
}

// When the mode (third argument) is 2: builds a target and two values from `source` (fourth argument), stores the first
// value at target+0x1C and a new reference to the second at target+0x20.
GT_FUNCTION(0x089F5660u, func_089F5660, Word, (Game &game, u32, u32 second, u32 mode, Ptr<Object_089F5660_3> source)) {
    Frame frame(game, 0x30u);
    if (mode != 2u) return 2u;
    const u32 target_holder = frame.at(0u);
    const u32 value_holder = frame.at(4u);
    const u32 handle_holder = frame.at(8u);
    func_089F5620(game, target_holder, second);
    func_089AB370(game, value_holder, pointer_cast<Object_089AB2C4_1>(source));
    func_08969244(game, handle_holder, address_of(source->f4));

    u32 target = word(game, target_holder);
    u32 value = word(game, value_holder);
    if (target == 0u) {
        gt_core_null_object_check(game);
        value = word(game, value_holder);
    }
    Ptr<Object_089F5660_target>(target)->f1C = value;

    target = word(game, target_holder);
    u32 handle = word(game, handle_holder);
    if (target == 0u) {
        gt_core_null_object_check(game);
        handle = word(game, handle_holder);
    }
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = Ptr<Object_089F5660_target_v2>(target)->f20;
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    Ptr<Object_089F5660_target_v2>(target)->f20 = handle;

    gt_core_holder_destroy(game, handle_holder);
    gt_core_holder_destroy(game, value_holder);
    return gt_core_holder_destroy(game, target_holder);
}

// Stores the item at self+0x78 and, when it is an instance of the class 0x08A06E14 names for self, also at self+0x9C.
GT_FUNCTION(0x089F6218u, func_089F6218, Void, (Game &game, Ptr<Object_089F6128> self, Ptr<Object_08808D54> item)) {
    Frame frame(game, 0x10u);
    self->f78 = item;
    const u32 type = func_08A06E14(game);
    if (gt_game_isInstanceOf(game, item, type) != 0u) {
        const Ptr<Object_08808D54> stored = self->f78;
        self->f9C = stored;
    }
}

// Initialiser of a screen object: calls its virtual +0x108 with a formatted name, takes a new reference to the handle of
// 0x08A0F03C into +0x38, and registers its handlers and its named properties (their 8-byte delegates come from static data).
GT_FUNCTION(0x089F7298u, func_089F7298, Word, (Game &game, Ptr<Object_08808D54> object)) {
    u32 result = 0u;
    Frame frame(game, 0x70u);
    const u32 text = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, text, 0x08CA83ECu, frame.at(1u));
    call_address(game, method, {object, text});
    release_string_079(game.rt, game.ctx, word(game, text), frame.at(0u));

    const Ptr<Object_08808D54> handle = func_08A0F03C(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    func_08B8850C(game, object, 0x08CF6F14u, 0x089F6EA0u);
    result = func_08B8A004(game, object, 0x08CF6F24u, 0x089F6C34u);

    struct Accessors {
        u32 getter;
        u32 setter;
        u32 getter_slot;
        u32 setter_slot;
        u32 name;
        u32 add;
    };
    static constexpr Accessors kAccessors[] = {
        {0x08C8DA54u, 0x08C8DA4Cu, 0x58u, 0x50u, 0x08CA8398u, 0x08C0B958u},
        {0x08C8DA44u, 0x08C8DA3Cu, 0x48u, 0x40u, 0x08CA8480u, 0x08C0B958u},
        {0x08C8DA34u, 0x08C8DA2Cu, 0x38u, 0x30u, 0x08CA848Cu, 0x08C0B958u},
        {0x08C8DA24u, 0x08C8DA1Cu, 0x28u, 0x20u, 0x08CA83B8u, 0x08C0B7DCu},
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
        {0x08C8DA14u, 0x18u, 0x08CA838Cu},
        {0x08C8DA0Cu, 0x10u, 0x08CA8498u},
        {0x08C8DA04u, 0x8u, 0x08CA84A0u},
    };
    for (const Single &entry : kSingles) {
        const u32 high = word(game, entry.source + 4u);
        const u32 low = word(game, entry.source);
        const u32 delegate = frame.at(entry.slot);
        put(game, delegate, low);
        put(game, delegate + 4u, high);
        result = func_08C0C1EC(game, object, entry.name, 0u, delegate);
    }
    return result;
}

// Address of byte 0x30 of the object's current 64-byte record.
GT_FUNCTION(0x089F7CB4u, func_089F7CB4, Word, (Game &game, Ptr<Object_089F78A4> object)) {
    return record_address_079(game, object, 0x30u);
}

// Address of byte 0x20 of the object's current 64-byte record.
GT_FUNCTION(0x089F7EFCu, func_089F7EFC, Word, (Game &game, Ptr<Object_089F78A4> object)) {
    return record_address_079(game, object, 0x20u);
}

// Applies `object` to the list by mode (third argument): 0 takes a value from it and stores it in the list holder, 1 hands it
// the value made from `point` (fourth argument). Other modes do nothing and return 1.
GT_FUNCTION(0x089F83A8u, func_089F83A8, Void, (Game &game, u32 list, u32 object, u32 mode, u32 point)) {
    Frame frame(game, 0x50u);
    if (mode == 0u) {
        const u32 owner_holder = frame.at(4u);
        func_089F7E5C(game, owner_holder, object);
        const Ptr<Object_089F7D1C> owner = word(game, owner_holder);
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089F9B34> item = func_089F7D1C(game, owner, 0u);
        const u32 item_holder = frame.at(0xCu);
        func_089FA280(game, item_holder, item);
        const u32 value_holder = frame.at(8u);
        func_08C0C384(game, value_holder, item_holder);
        const u32 value = word(game, value_holder);
        if (list != value_holder) gt_core_holder_reset(game, list, value);
        gt_core_holder_destroy(game, value_holder);
        func_089F9B74(game, item_holder);
        gt_core_holder_destroy(game, owner_holder);
        return;
    }
    if (mode != 1u) return;
    const u32 point_holder = frame.at(0x1Cu);
    func_08C0C3C4(game, point_holder, point);
    const u32 owner_holder = frame.at(0u);
    func_089F7E5C(game, owner_holder, object);
    const Ptr<Object_089F7BD4> owner = word(game, owner_holder);
    if (owner == 0u) gt_core_null_object_check(game);
    func_089F7BD4(game, owner, point_holder);
    gt_core_holder_destroy(game, owner_holder);
    func_089F9B74(game, point_holder);
}

} // namespace gt::game
