// Structured rewrites of functions from 089F1550 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Address `offset` bytes into the 64-byte record of the object's current index: the stored index, or, when the flag at +0x8C
// is set, the one counted back from the result of virtual +0x1C8.
static void record_address_079(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 index;
    if (u8_at(rt, object + 0x8Cu) != 0u) {
        const u32 total = call_virtual(rt, ctx, object, 0x1C8u, {object});
        index = total - word(rt, object + 0xA4u) - 1u;
    } else {
        index = word(rt, object + 0xA4u);
    }
    give(ctx, word(rt, object + 0xA8u) + index * 64u + offset);
}

} // namespace

// Brings the list at owner+0x20 to `count` items (second argument): a longer list loses its tail through 0x08B85798, a
// shorter one gets the missing ones from 0x08B85F30. The scratch value built by 0x08A76AA0 is destroyed afterwards.
void func_089F1550(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 list = owner + 0x20u;
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    call(rt, ctx, 0x08A76AA0u, {scratch, count});
    const u32 first = word(rt, owner + 0x20u);
    const u32 end = word(rt, list + 4u);
    const u32 size = static_cast<u32>(signed_of(end - first) >> 2);
    if (count < size) {
        call(rt, ctx, 0x08B85798u, {list, first + count * 4u, end, scratch, size});
    } else {
        call(rt, ctx, 0x08B85F30u, {list, end, count - size, scratch, size});
    }
    call(rt, ctx, guest::holder_destroy, {scratch});
}

// Builds eight position / texture-coordinate pairs from the two coordinate tables (scaled by the floats at size+0x18/+0x1C)
// and passes them to the sink's virtual +0x10C. Model kind 1 has no colours; kind 4 blends its four corner colours.
void func_089F2028(Runtime &rt, AllegrexContext &ctx) {
    const u32 model = argument(ctx, 0);
    const u32 sink = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    const u32 table_a = argument(ctx, 3);
    const u32 table_b = argument(ctx, 4);
    constexpr u32 kLabelAddress = 0x08C8CC14u;
    GuestFrame frame(ctx, 0x160u);
    const u32 blended = frame.at(0u);
    const u32 positions = frame.at(0x10u);
    const u32 coordinates = frame.at(0x50u);
    const u32 colours = frame.at(0x90u);
    for (u32 offset = 0u; offset < 0x80u; offset += 4u) put_float(rt, colours + offset, 1.0f);
    const float scale_b = float_at(rt, size + 0x1Cu);
    const float scale_a = float_at(rt, size + 0x18u);

    const auto draw = [&](u32 colour_array) {
        const u32 vtable = word(rt, sink);
        const u32 label = word(rt, kLabelAddress);
        const u32 method = word(rt, vtable + 0x10Cu);
        give(ctx, vtable);
        call(rt, ctx, method, {sink, label, 8u, positions, coordinates, colour_array});
    };

    if (call(rt, ctx, 0x08A06EC8u, {model}) == 1u) {
        for (u32 i = 0u; i < 8u; ++i) {
            const u32 row_a = table_a + i / 2u * 4u;
            const u32 row_b = table_b + (i & 1u) * 4u;
            float u_b = float_at(rt, row_b + 0x10u);
            float u_a = float_at(rt, row_a + 0x10u);
            const float position_b = float_at(rt, row_b);
            u_b = scale_b * u_b;
            u_a = scale_a * u_a;
            const float position_a = float_at(rt, row_a);
            put_float(rt, positions + i * 8u + 4u, position_b);
            put_float(rt, positions + i * 8u, position_a);
            put_float(rt, coordinates + i * 8u + 4u, u_b);
            put_float(rt, coordinates + i * 8u, u_a);
        }
        draw(0u);
        return;
    }
    if (call(rt, ctx, 0x08A06EC8u, {model}) != 4u) return;

    const u32 corner0 = call(rt, ctx, 0x08A06E94u, {model, 0u});
    const u32 corner1 = call(rt, ctx, 0x08A06E94u, {model, 1u});
    const u32 corner2 = call(rt, ctx, 0x08A06E94u, {model, 2u});
    const u32 corner3 = call(rt, ctx, 0x08A06E94u, {model, 3u});
    for (u32 i = 0u; i < 8u; ++i) {
        const u32 row_a = table_a + i / 2u * 4u;
        const u32 row_b = table_b + (i & 1u) * 4u;
        const float s = float_at(rt, row_a + 0x10u);
        const float t = float_at(rt, row_b + 0x10u);
        const float position_b = float_at(rt, row_b);
        const float u_a = scale_a * s;
        const float u_b = scale_b * t;
        const float position_a = float_at(rt, row_a);
        put_float(rt, positions + i * 8u + 4u, position_b);
        const float rest_s = 1.0f - s;
        const float rest_t = 1.0f - t;
        put_float(rt, positions + i * 8u, position_a);
        put_float(rt, coordinates + i * 8u + 4u, u_b);
        put_float(rt, coordinates + i * 8u, u_a);

        float colour[4];
        for (u32 channel = 0u; channel < 4u; ++channel) {
            const float c0 = float_at(rt, corner0 + channel * 4u);
            const float c1 = float_at(rt, corner1 + channel * 4u);
            const float c3 = float_at(rt, corner3 + channel * 4u);
            const float c2 = float_at(rt, corner2 + channel * 4u);
            const float top = rest_s * c0 + s * c1;
            const float bottom = rest_s * c3 + s * c2;
            colour[channel] = top * rest_t + t * bottom;
        }
        for (u32 channel = 0u; channel < 4u; ++channel) put_float(rt, blended + channel * 4u, colour[channel]);
        call(rt, ctx, 0x089641C4u, {colours + i * 16u, blended});
    }
    draw(colours);
}

// Initialiser of a screen object: calls its virtual +0x108 with a formatted name, takes a new reference to the handle of
// 0x089DF9E4 into +0x38, and registers its handlers.
void func_089F4360(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CA8158u, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    release_string_079(rt, ctx, word(rt, text), frame.at(0u));

    const u32 handle = call(rt, ctx, 0x089DF9E4u);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    give(ctx, previous);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);

    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x089F3C90u});
    static constexpr u32 kHandlers[][2] = {
        {0x08CA81D8u, 0x089F2A10u}, {0x08CA81E8u, 0x089F2A98u}, {0x08CA81F8u, 0x089F2B20u}, {0x08CA8208u, 0x089F2BA8u},
        {0x08CA8218u, 0x089F2C30u}, {0x08CA8228u, 0x089F2CB8u}, {0x08CA8238u, 0x089F2D40u}, {0x08CA8248u, 0x089F2558u},
    };
    for (const auto &handler : kHandlers) call(rt, ctx, 0x08B87108u, {object, handler[0], handler[1]});
}

// When the mode (third argument) is 2: builds a target and two values from `source` (fourth argument), stores the first
// value at target+0x1C and a new reference to the second at target+0x20.
void func_089F5660(Runtime &rt, AllegrexContext &ctx) {
    const u32 second = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    constexpr u32 kClassName = 0x08CA82D8u;
    GuestFrame frame(ctx, 0x30u);
    give(ctx, 2u);
    if (mode != 2u) return;
    const u32 target_holder = frame.at(0u);
    const u32 value_holder = frame.at(4u);
    const u32 handle_holder = frame.at(8u);
    call(rt, ctx, 0x089F5620u, {target_holder, second, mode, source});
    call(rt, ctx, 0x089AB370u, {value_holder, source});
    call(rt, ctx, 0x08969244u, {handle_holder, source + 4u});

    u32 target = word(rt, target_holder);
    u32 value = word(rt, value_holder);
    if (target == 0u) {
        give(ctx, value);
        call(rt, ctx, guest::null_object_check, {kClassName});
        value = word(rt, value_holder);
    }
    put(rt, target + 0x1Cu, value);

    target = word(rt, target_holder);
    u32 handle = word(rt, handle_holder);
    if (target == 0u) {
        give(ctx, handle);
        call(rt, ctx, guest::null_object_check, {kClassName});
        handle = word(rt, handle_holder);
    }
    give(ctx, handle);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, target + 0x20u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, target + 0x20u, handle);

    call(rt, ctx, guest::holder_destroy, {handle_holder});
    call(rt, ctx, guest::holder_destroy, {value_holder});
    call(rt, ctx, guest::holder_destroy, {target_holder});
}

// Stores the item at self+0x78 and, when it is an instance of the class 0x08A06E14 names for self, also at self+0x9C.
void func_089F6218(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 item = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self + 0x78u, item);
    const u32 type = call(rt, ctx, 0x08A06E14u, {self, item});
    if (call(rt, ctx, guest::isInstanceOf, {item, type}) != 0u) {
        const u32 stored = word(rt, self + 0x78u);
        put(rt, self + 0x9Cu, stored);
        give(ctx, stored);
    }
}

// Initialiser of a screen object: calls its virtual +0x108 with a formatted name, takes a new reference to the handle of
// 0x08A0F03C into +0x38, and registers its handlers and its named properties (their 8-byte delegates come from static data).
void func_089F7298(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x70u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CA83ECu, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    release_string_079(rt, ctx, word(rt, text), frame.at(0u));

    const u32 handle = call(rt, ctx, 0x08A0F03Cu);
    if (handle != 0u) call(rt, ctx, guest::object_retain_weak, {handle});
    const u32 previous = word(rt, object + 0x38u);
    if (previous != 0u) call(rt, ctx, guest::object_release_weak, {previous});
    put(rt, object + 0x38u, handle);

    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x089F6EA0u});
    call(rt, ctx, 0x08B8A004u, {object, 0x08CF6F24u, 0x089F6C34u});

    struct Accessors {
        u32 getter, setter, getter_slot, setter_slot, name, add;
    };
    static constexpr Accessors kAccessors[] = {
        {0x08C8DA54u, 0x08C8DA4Cu, 0x58u, 0x50u, 0x08CA8398u, 0x08C0B958u},
        {0x08C8DA44u, 0x08C8DA3Cu, 0x48u, 0x40u, 0x08CA8480u, 0x08C0B958u},
        {0x08C8DA34u, 0x08C8DA2Cu, 0x38u, 0x30u, 0x08CA848Cu, 0x08C0B958u},
        {0x08C8DA24u, 0x08C8DA1Cu, 0x28u, 0x20u, 0x08CA83B8u, 0x08C0B7DCu},
    };
    for (const Accessors &entry : kAccessors) {
        const u32 getter_high = word(rt, entry.getter + 4u);
        const u32 setter_high = word(rt, entry.setter + 4u);
        const u32 getter_low = word(rt, entry.getter);
        const u32 setter_low = word(rt, entry.setter);
        const u32 getter = frame.at(entry.getter_slot);
        const u32 setter = frame.at(entry.setter_slot);
        put(rt, getter, getter_low);
        put(rt, getter + 4u, getter_high);
        put(rt, setter, setter_low);
        put(rt, setter + 4u, setter_high);
        give(ctx, getter_low);
        call(rt, ctx, entry.add, {object, entry.name, getter, setter, getter_high, setter_high});
    }

    struct Single {
        u32 source, slot, name;
    };
    static constexpr Single kSingles[] = {
        {0x08C8DA14u, 0x18u, 0x08CA838Cu},
        {0x08C8DA0Cu, 0x10u, 0x08CA8498u},
        {0x08C8DA04u, 0x8u, 0x08CA84A0u},
    };
    for (const Single &entry : kSingles) {
        const u32 high = word(rt, entry.source + 4u);
        const u32 low = word(rt, entry.source);
        const u32 delegate = frame.at(entry.slot);
        put(rt, delegate, low);
        put(rt, delegate + 4u, high);
        give(ctx, entry.source);
        call(rt, ctx, 0x08C0C1ECu, {object, entry.name, 0u, delegate, low, high});
    }
}

// Address of byte 0x30 of the object's current 64-byte record.
void func_089F7CB4(Runtime &rt, AllegrexContext &ctx) {
    record_address_079(rt, ctx, 0x30u);
}

// Address of byte 0x20 of the object's current 64-byte record.
void func_089F7EFC(Runtime &rt, AllegrexContext &ctx) {
    record_address_079(rt, ctx, 0x20u);
}

// Applies `object` to the list by mode (third argument): 0 takes a value from it and stores it in the list holder, 1 hands it
// the value made from `point` (fourth argument). Other modes do nothing and return 1.
void func_089F83A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    const u32 point = argument(ctx, 3);
    constexpr u32 kClassName = 0x08CA8554u;
    GuestFrame frame(ctx, 0x50u);
    if (mode == 0u) {
        const u32 owner_holder = frame.at(4u);
        call(rt, ctx, 0x089F7E5Cu, {owner_holder, object, mode, point});
        const u32 owner = word(rt, owner_holder);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {kClassName});
        const u32 item = call(rt, ctx, 0x089F7D1Cu, {owner, 0u});
        const u32 item_holder = frame.at(0xCu);
        call(rt, ctx, 0x089FA280u, {item_holder, item});
        const u32 value_holder = frame.at(8u);
        call(rt, ctx, 0x08C0C384u, {value_holder, item_holder});
        const u32 value = word(rt, value_holder);
        if (list != value_holder) call(rt, ctx, guest::holder_reset, {list, value});
        call(rt, ctx, guest::holder_destroy, {value_holder});
        call(rt, ctx, 0x089F9B74u, {item_holder});
        call(rt, ctx, guest::holder_destroy, {owner_holder});
        return;
    }
    give(ctx, 1u);
    if (mode != 1u) return;
    const u32 point_holder = frame.at(0x1Cu);
    call(rt, ctx, 0x08C0C3C4u, {point_holder, point});
    const u32 owner_holder = frame.at(0u);
    call(rt, ctx, 0x089F7E5Cu, {owner_holder, object});
    const u32 owner = word(rt, owner_holder);
    if (owner == 0u) call(rt, ctx, guest::null_object_check, {kClassName});
    call(rt, ctx, 0x089F7BD4u, {owner, point_holder});
    call(rt, ctx, guest::holder_destroy, {owner_holder});
    call(rt, ctx, 0x089F9B74u, {point_holder});
}

} // namespace st_089F1550
} // namespace gt::game

GT_DECOMP(0x089F1550u, gt::game::st_089F1550::func_089F1550, gt::ReturnKind::Word);
GT_DECOMP(0x089F2028u, gt::game::st_089F1550::func_089F2028, gt::ReturnKind::Word);
GT_DECOMP(0x089F4360u, gt::game::st_089F1550::func_089F4360, gt::ReturnKind::Word);
GT_DECOMP(0x089F5660u, gt::game::st_089F1550::func_089F5660, gt::ReturnKind::Word);
GT_DECOMP(0x089F6218u, gt::game::st_089F1550::func_089F6218, gt::ReturnKind::Word);
GT_DECOMP(0x089F7298u, gt::game::st_089F1550::func_089F7298, gt::ReturnKind::Word);
GT_DECOMP(0x089F7CB4u, gt::game::st_089F1550::func_089F7CB4, gt::ReturnKind::Word);
GT_DECOMP(0x089F7EFCu, gt::game::st_089F1550::func_089F7EFC, gt::ReturnKind::Word);
GT_DECOMP(0x089F83A8u, gt::game::st_089F1550::func_089F83A8, gt::ReturnKind::Word);
