// Functions from 088CC000 on, in address order.
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// 0x088CC114 (self, position): 34 steps of a three-vec3 ring buffer (36 entries of 0x24 bytes at self+0x640, its head
// word(self+0xB50) advancing by the step) turned into four 16-byte records each ({colour, x, y, z} at the buffer that
// 0x08B550E0(0x880) hands out), the colour from 0x088CB53C and the geometry from 0x088CC058. v0 = 0 when the flag byte
// self+0x28 is clear, -1 when the s32 self+0x2C is negative or self+0x30 is -1, else the last draw call's v0.
GT_FUNCTION(0x088CC114u, func_088CC114, Word, (Game &game, Ptr<Object_088CB910> self, u32 a1)) {
    Frame frame(game, 0x210u);
    const Ptr<Vector3> place = func_08AF26F0(game, a1);
    put_float(game, frame.at(0x40u), place->x);
    put_float(game, frame.at(0x44u), place->y);
    put_float(game, frame.at(0x48u), place->z);
    put_float(game, frame.at(0x4Cu), 1.0f);
    if (self->f28 == 0u) {
        return 0u;
    }
    if (static_cast<s32>(self->f2C) < 0) {
        return 0xFFFFFFFFu;
    }
    if (self->f30 == 0xFFFFFFFFu) {
        return 0xFFFFFFFFu;
    }
    func_08AFBEF4(game);
    func_08B5711C(game, 0x481u);
    func_08B54FB8(game, 0x64u);
    func_08B54FB8(game, 0x78u);
    func_08B54FB8(game, 0x6Cu);
    func_08B58874(game, 0x70u);
    func_08B587A8(game, 5u);
    func_08B58A74(game, 0u);
    func_08B58AD0(game, 1u, 1u, 1u, 1u);
    func_08B54FB8(game, 0x6Du);
    func_08B58874(game, 0x8002u);
    func_08B58874(game, 0x6Fu);
    func_08B5877C(game, 6u, 0.0f);
    func_08B584D0(game, 0x400u, 0x302u, 0x303u);
    func_08B57104(game);
    const Ptr<Object_088CC114_head> head = address_of(self->fB50);
    func_08B570FC(game);
    func_08B54FB8(game, 2u);
    const Ptr<Vector4> buffer = func_08B550E0(game, 0x880u);
    func_08B56A00(game, 0u);
    const float colour_end = std::bit_cast<float>(0x3E000000u);
    const float colour_mid = std::bit_cast<float>(0x3EBC0000u);
    const float colour_high = std::bit_cast<float>(0x3F7F0000u);
    const auto copy_vec3 = [&](Ptr<Object_088CC114_destination_copy_vec3> destination, Ptr<Object_088CC114_current> source) {
        destination->f0 = source->f0;
        destination->f4 = source->f4;
        destination->f8 = source->f8;
    };
    u32 written = 0u;
    for (u32 step = 0u; step < 0x22u; ++step) {
        const u32 base = head->f0 + step;
        const u32 index = static_cast<s32>(base) < 0x24 ? base : base - 0x24u;
        const u32 after = index + 1u;
        const u32 next = static_cast<s32>(after) < 0x24 ? after : after - 0x24u;
        const Ptr<Object_088CC114_current> current = address_of(self->f640[index]);
        const Ptr<Object_088CC114_current> following = address_of(self->f640[next]);
        copy_vec3(frame.at(0x148u), current);
        copy_vec3(frame.at(0x148u) + 0xCu, current + 0xCu);
        const float current_mid = current->f1C;  // f21
        put_float(game, frame.at(0x160u), current->f18);
        put_float(game, frame.at(0x164u), current_mid);
        put_float(game, frame.at(0x168u), current->f20);
        copy_vec3(frame.at(0x124u), following);
        copy_vec3(frame.at(0x124u) + 0xCu, following + 0xCu);
        const float following_mid = following->f1C;  // f22
        put_float(game, frame.at(0x13Cu), following->f18);
        put_float(game, frame.at(0x140u), following_mid);
        put_float(game, frame.at(0x144u), following->f20);
        copy_vec3(frame.at(0x100u), current);
        copy_vec3(frame.at(0x100u) + 0xCu, current + 0xCu);
        put_float(game, frame.at(0x118u), current->f18);
        put_float(game, frame.at(0x11Cu), current_mid);
        put_float(game, frame.at(0x120u), current->f20);
        const float current_high = current->f20;  // f20
        // The first colour: (0.125, 0.3671875, 0.99609375) scaled by the entry's high float, added to (1, 0, 0) scaled
        // by one minus its middle float.
        put_float(game, frame.at(0x30u), 1.0f);
        put_float(game, frame.at(0x34u), 0.0f);
        put_float(game, frame.at(0x38u), 0.0f);
        put_float(game, frame.at(0x3Cu), current_high);
        func_08B4A6A0(game, frame.at(0x30u), 1.0f - current_mid);
        put_float(game, frame.at(0x20u), colour_end);
        put_float(game, frame.at(0x24u), colour_mid);
        put_float(game, frame.at(0x28u), colour_high);
        put_float(game, frame.at(0x2Cu), current_high);
        func_08B4A6A0(game, frame.at(0x20u), current_mid);
        for (u32 part = 0u; part < 4u; ++part) {
            put(game, frame.at(0x50u) + part * 4u, word(game, frame.at(0x30u) + part * 4u));
        }
        func_08B4A890(game, frame.at(0x50u), frame.at(0x50u), frame.at(0x20u));
        // The second colour, from the following entry.
        put_float(game, frame.at(0x10u), 1.0f);
        put_float(game, frame.at(0x14u), 0.0f);
        put_float(game, frame.at(0x18u), 0.0f);
        put_float(game, frame.at(0x1Cu), current_high);
        func_08B4A6A0(game, frame.at(0x10u), 1.0f - following_mid);
        put_float(game, frame.at(0x00u), colour_end);
        put_float(game, frame.at(0x04u), colour_mid);
        put_float(game, frame.at(0x08u), colour_high);
        put_float(game, frame.at(0x0Cu), current_high);
        func_08B4A6A0(game, frame.at(0x00u), following_mid);
        for (u32 part = 0u; part < 4u; ++part) {
            put(game, frame.at(0x60u) + part * 4u, word(game, frame.at(0x10u) + part * 4u));
        }
        func_08B4A890(game, frame.at(0x60u), frame.at(0x60u), frame.at(0x00u));
        // Both colours, with the alpha words the second call reads set first (0x6C before the first call, 0x5C in its
        // delay slot).
        put_float(game, frame.at(0x6Cu), current_high);
        put_float(game, frame.at(0x5Cu), current_high);
        const u32 first_colour = func_088CB53C(game, frame.at(0x50u));  // s7
        const u32 second_colour = func_088CB53C(game, frame.at(0x60u));  // s5
        // Three spare cycles before the four picks (the original's own wait loop).
        for (u32 wait = 0u; wait < 3u; ++wait) {
        }
        // The four picks: the current entry's two vec3s and the following entry's two, each widened to a vec4.
        copy_vec3(frame.at(0xDCu), current);
        copy_vec3(frame.at(0xDCu) + 0xCu, current + 0xCu);
        put_float(game, frame.at(0xF4u), current->f18);
        put_float(game, frame.at(0xF8u), current_mid);
        put_float(game, frame.at(0xFCu), current_high);
        func_088CB910(game, self, frame.at(0xDCu), frame.at(0x16Cu));
        copy_vec3(frame.at(0xB8u), current);
        copy_vec3(frame.at(0xB8u) + 0xCu, current + 0xCu);
        put_float(game, frame.at(0xD0u), current->f18);
        put_float(game, frame.at(0xD4u), current_mid);
        put_float(game, frame.at(0xD8u), current_high);
        func_088CB910(game, self, frame.at(0xC4u), frame.at(0x17Cu));
        copy_vec3(frame.at(0x94u), following);
        copy_vec3(frame.at(0x94u) + 0xCu, following + 0xCu);
        put_float(game, frame.at(0xACu), following->f18);
        put_float(game, frame.at(0xB0u), following_mid);
        put_float(game, frame.at(0xB4u), following->f20);
        func_088CB910(game, self, frame.at(0x94u), frame.at(0x18Cu));
        copy_vec3(frame.at(0x70u), following);
        copy_vec3(frame.at(0x70u) + 0xCu, following + 0xCu);
        put_float(game, frame.at(0x88u), following->f18);
        put_float(game, frame.at(0x8Cu), following_mid);
        put_float(game, frame.at(0x90u), following->f20);
        func_088CB910(game, self, frame.at(0x7Cu), frame.at(0x19Cu));
        // 0x088CC058 extends each pick along the stroke and 0x08B5A7F0 normalises it; the first two records take the
        // current colour, the last two the following one.
        u32 quad = frame.at(0x16Cu);
        for (u32 part = 0u; part < 4u; ++part, quad += 0x10u) {
            func_088CC058(game, self, frame.at(0x40u), quad);
            func_08B5A7F0(game, quad, quad);
            const Ptr<Vector4> record = buffer + written * 16u;
            bits(record->x) = part < 2u ? first_colour : second_colour;
            record->y = float_at(game, quad);
            record->z = float_at(game, quad + 4u);
            record->w = float_at(game, quad + 8u);
            ++written;
        }
    }
    func_08B569A0(game);
    func_08B56510(game);
    func_08B555F8(game, buffer);
    func_08B556A0(game, 0u, 0u, 0x103u, 0u, 3u, 0u);
    func_08B55588(game, 4u, written);
    func_08B56940(game);
    func_08B54FB8(game, 0x8002u);
    func_08B58A74(game, 1u);
    return func_08B58874(game, 0x6Du);
}

// func_088CC7B0(this, x): when func_088CB430(this, 0) holds, func_088CC114(func_088CB360(i), x, +0x10,
// +0x14) for i 0..3.
GT_FUNCTION(0x088CC7B0u, func_088CC7B0, Word, (Game &game, Ptr<Object_088CB414> self, u32 x)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    if ((result = func_088CB430(game, self, 0u)) == 0u) return result;
    for (u32 i = 0; i < 4u; ++i) {
        const Ptr<Object_088CB910> entry = func_088CB360(game, i);
        result = func_088CC114(game, entry, x);
    }
    return result;
}

// func_088CC828(this, source, a, b): the four lights (func_088CB360(i)) are enabled (+0x28) when a is not
// off (virtual +0x44), b's flags (virtual +0x5C) have 0x400 without 0x1000 and b's id (virtual +0x64)
// matches the light's +0x2C; then +0x10 = source's +0x1C and the shared light table (a static, vtable
// 0x08CC3508) is uploaded (func_08AF1DC8).
GT_FUNCTION(0x088CC828u, func_088CC828, Void, (Game &game, Ptr<Object_088CB414> self, Ptr<Object_088CC828_1> source, u32 a, u32 b)) {
    constexpr Ptr<u8> kGuard = 0x08CE9B90u;
    constexpr u32 kTable = 0x08CE9BB8u;
    self->f10 = source->f1C;
    {
        Frame frame(game, 0x20u);
        const auto method = [&](Ptr<Object_088CC828_object_method> object, u32 offset) { return word(game, object->f0 + offset); };
        for (u32 i = 0u; i < 4u; ++i) {
            u32 on = (call_pointer(game, method(a, 68u), {a}).v0 ^ 1u) & 0xFFu;
            if ((call_pointer(game, method(b, 92u), {b}).v0 & 1024u) == 0u) on = 0u;
            if ((call_pointer(game, method(b, 92u), {b}).v0 & 4096u) != 0u) on = 0u;
            const u32 id = call_pointer(game, method(b, 100u), {b}).v0;
            const Ptr<Object_088CC828_light> light = func_088CB360(game, i);
            if ((id ^ light->f2C) != 0u) on = 0u;
            light->f28 = static_cast<u8>(static_cast<u8>(on));
        }
        if (*kGuard == 0u && static_cast<u32>(func_08B6441C(game, pointer_cast<s8>(kGuard))) != 0u) {
            put(game, kTable, 0x08CC3508u);
            (void)func_08B64494(game, pointer_cast<Object_08B64494>(kGuard));
            (void)func_08B77B1C(game, 0x088CC970u);
        }
    }
    func_08AF1DC8(game, source->f4, kTable, 1u);
}

GT_FUNCTION(0x088CC95Cu, func_088CC95C, Word, (Game &game)) {
    put(game, 0x08CE9BA0u, 0x08CBF518u);
    return 0x08CBF518u;
}

GT_FUNCTION(0x088CC970u, func_088CC970, Word, (Game &game)) {
    put(game, 0x08CE9BB8u, 0x08CC1730u);
    return func_08AF20E8(game, 0x08CE9BB8u);
}

// Fills entry index (40 bytes each) of object with a placement for mode and descriptor
// (scale = f12, height = f13); adjuster, when not null, may adjust the matrix.
// first_tag and second_tag are stored in the entry and returned as a pair.
GT_FUNCTION(0x088CC988u, func_088CC988, DoubleWord, (Game &game, Ptr<Object_088CB668> obj, u32 md, u32 dsc, u32 ix, u32 tg1, u32 tg2, Ptr<Object_088C4D5C> adj, float scl, float hgt)) {
    Frame frame(game, 0xF0u);
    SavedAndReloaded saved(game, frame, {{16u, 0xA0u}, {17u, 0xA4u}, {18u, 0xA8u}, {19u, 0xACu}, {20u, 0xB0u},
                                          {21u, 0xB4u}, {22u, 0xB8u}, {23u, 0xBCu}, {30u, 0xC0u}, {31u, 0xC4u}});
    save_floats(game, frame, 0xD0u, 6u);
    auto &context = (&game)->ctx;
    const u32 unit = frame.at(0x0u);
    const u32 matrix = frame.at(0x10u);
    const u32 request = frame.at(0x48u);
    const float raised = hgt + 1.0f;
    const Ptr<Object_088CB668_state> state = obj->f63C;
    put_float(game, request + 0x10u, scl);
    put(game, request + 0xCu, dsc);
    put(game, request + 0x8u, md);
    put(game, request, 3u);
    put(game, request + 0x4u, md == 4u ? 2u : 0u);
    put(game, request + 0x14u, 0u);
    const u32 inner = call_virtual(game, state, 0x1Cu, {state}).v0;
    call_virtual(game, inner, 0x8u, {inner, obj->f63C, request});
    const float mirrored = -float_at(game, request + 0x2Cu);
    const float across = float_at(game, request + 0x28u);
    const float upward = float_at(game, request + 0x30u);
    func_089545BC(game, matrix);
    const u32 offset = ix * 40u;
    const Ptr<Object_088CC988_entry> entry = obj + offset + 0x30u;
    const Ptr<Object_088CC988_record> record = obj + offset;
    const Ptr<Vector3> position = address_of(entry->f8);
    const Ptr<Vector3> direction = address_of(entry->f14);
    put8(game, frame.at(0x3Cu), 1u);
    put_float(game, matrix + 0x4u, raised);
    put_float(game, matrix, across);
    put_float(game, matrix + 0x8u, mirrored);
    position->x = across;
    position->z = mirrored;
    record->f58 = scl;
    put(game, frame.at(0x40u), tg1);
    put(game, frame.at(0x44u), tg2);
    if (adj != 0u) call_virtual(game, adj, 0x18u, {adj, matrix});
    if (u8_at(game, frame.at(0x3Cu)) != 0u) {
        position->y = upward;
        record->f50 = tg1;
        record->f54 = tg2;
        direction->x = 0.0f;
        direction->y = 1.0f;
        direction->z = 0.0f;
    } else {
        position->y = float_at(game, matrix + 0xCu);
        tg1 = word(game, frame.at(0x40u));
        tg2 = word(game, frame.at(0x44u));
        const float y = float_at(game, frame.at(0x2Cu));
        const float z = float_at(game, frame.at(0x30u));
        const float x = float_at(game, frame.at(0x28u));
        record->f50 = tg1;
        record->f54 = tg2;
        direction->x = x;
        direction->y = y;
        direction->z = z;
        const float squared = func_08B4A720(game, direction);
        func_08B4A5E8(game, address_of(direction->x), 1.0f / std::sqrt(squared));
    }
    put_float(game, unit, direction->x);
    put_float(game, unit + 0x4u, direction->y);
    put_float(game, unit + 0x8u, direction->z);
    func_08B4A5E8(game, unit, float_of(0x3D23D70Au));
    func_08B4AA34(game, address_of(position->x), address_of(position->x), unit);
    for (unsigned n = 0u; n < 6u; ++n) context.fpr[20u + n] = float_at(game, frame.at(0xD0u + 4u * n));
    return pair(tg1, tg2);
}

// Stepped setup of self: two virtual calls on object (slots 0x18, 0x1C) give a source and a target; 36 steps of the source's
// base value, wrapped into [0, period), go through 0x088CC988 (option is its seventh argument).
GT_FUNCTION(0x088CCBCCu, func_088CCBCC, Void, (Game &game, Ptr<Object_088CB668> self, Ptr<Object_088CB668_1> object, Ptr<Object_088C4D5C> option)) {
    Frame frame(game, 0x40u);
    const u32 context = self->f2C;
    const u32 source = call_virtual(game, object, 0x18u, {object, context}).v0;
    const u32 context_again = self->f2C;
    const GuestResult target_result = call_virtual(game, object, 0x1Cu, {object, context_again});
    const u32 target = target_result.v0;
    if (target == 0u || source == 0u) return;
    // The next virtual calls do not set a1: each callee sees what the previous one left there.
    const Ptr<Object_088CB668_state> stepper = self->f63C;
    const GuestResult period_result = call_virtual(game, stepper, 0x14u, {stepper, target_result.a1});
    const float period = period_result.f0;
    const GuestResult base_result = call_virtual(game, source, 0x50u, {source, period_result.a1});
    const float base = base_result.f0;
    const float scale = self->f608;
    self->f5D8 = 0x23u;
    self->f5DC = 0u;
    self->f5E0 = base + psp_mul(scale, 35.0f);
    self->f5E4 = base + psp_mul(scale, -0.0f);
    self->f5E8 = base;
    // f0 still holds the 35.0 of the multiplication: a period getter that writes nothing hands it back.
    float_before(game, 35.0f);
    func_088CBEB0(game, self);
    self->f5F8 = 0u;
    self->f5FC = 0u;
    call_virtual(game, target, 0x10u, {target, frame.at(0u)});
    float value = base - psp_mul(self->f608, 0.0f);
    float element = float_at(game, frame.at(4u));
    while (period <= value) value = value - period;
    while (value < 0.0f) value = value + period;
    u32 mode = self->f30;
    float_before(game, 0.0f);  // f0 at the call, as the wrap above leaves it
    const u64 first = func_088CC988(game, self, mode, 0u, 0u, self->f5F8, self->f5FC, option, value, element);
    element = self->f3C[0u].f0;
    self->f5F8 = static_cast<u32>(first);
    self->f5FC = static_cast<u32>(first >> 32);
    self->f5F0 = 0u;
    self->f5F4 = 0u;
    Ptr<Object_088CCBCC_cursor> cursor = address_of(self->f64);
    for (u32 index = 1u; index != 0x24u; ++index) {
        const float offset = psp_mul(self->f608, static_cast<float>(signed_of(index)));
        value = base + offset;
        while (period <= value) value = value - period;
        // f0 at the call: the offset, or the 0.0 the test for a negative value loaded.
        float_before(game, value < 0.0f ? 0.0f : offset);
        while (value < 0.0f) value = value + period;
        mode = self->f30;
        const u64 stepped =
            func_088CC988(game, self, mode, 0u, index, self->f5F0, self->f5F4, option, value, element);
        self->f5F0 = static_cast<u32>(stepped);
        self->f5F4 = static_cast<u32>(stepped >> 32);
        element = cursor->f0;
        ++cursor;
    }
    self->f635 = 1u;
}

// 0x088CD2FC (a0 = object, a1 = index): builds the normal/tangent frame of element `index` (stride 40 at +0x30) from its own
// floats and the next element's (index+1, or index-35 when that reaches 0x24), normalises both, and writes three vectors at
// +0x640, +0x64C and +0x658 of the 36-byte slot. The 0x46 element takes the other operand order. v0 = object + index * 40.
// Fix over the old draft: the element floats are +8 / +0xC / +0x10 (the old draft read +0x14 / +0x18).
GT_FUNCTION(0x088CD2FCu, func_088CD2FC, Void, (Game &game, Ptr<Object_088CB9B0> object, u32 index)) {
    Frame frame(game, 0xD0u);
    const u32 s7 = index << 3;
    const u32 s6 = index << 5;
    const Ptr<Object_088CD2FC_element> element = object + (s7 + s6 + 0x30u);
    const u32 limit = (signed_of(index + 1u) < 0x24) ? (index + 1u) : (index - 0x23u);
    const Ptr<Object_088CD2FC_next> next = address_of(object->f30[limit]);
    const float one = 1.0f;

    const float f7 = element->f8;
    const float f6 = element->fC;
    const float f5 = element->f10;
    const float f4 = next->f8;
    const float f3 = next->fC;
    const float f2 = next->f10;
    put_float(game, frame.at(0x48u), f7);
    put_float(game, frame.at(0x4Cu), f6);
    put_float(game, frame.at(0x50u), f5);
    put_float(game, frame.at(0x54u), f4);
    put_float(game, frame.at(0x58u), f3);
    put_float(game, frame.at(0x5Cu), f2);
    put_float(game, frame.at(0x60u), next->f14);
    put_float(game, frame.at(0x64u), next->f18);
    put_float(game, frame.at(0x68u), next->f1C);

    if (index == 0x46u) {
        put_float(game, frame.at(0x3Cu), f4);
        put_float(game, frame.at(0x40u), f3);
        put_float(game, frame.at(0x44u), f2);
        func_08B4AA68(game, frame.at(0x3Cu), frame.at(0x3Cu), frame.at(0x48u));
        put_float(game, frame.at(0x78u), float_at(game, frame.at(0x3Cu)));
        put_float(game, frame.at(0x7Cu), float_at(game, frame.at(0x40u)));
        put_float(game, frame.at(0x80u), float_at(game, frame.at(0x44u)));
    } else {
        put_float(game, frame.at(0x30u), f7);
        put_float(game, frame.at(0x34u), f6);
        put_float(game, frame.at(0x38u), f5);
        func_08B4AA68(game, frame.at(0x30u), frame.at(0x30u), frame.at(0x54u));
        put_float(game, frame.at(0x78u), float_at(game, frame.at(0x30u)));
        put_float(game, frame.at(0x7Cu), float_at(game, frame.at(0x34u)));
        put_float(game, frame.at(0x80u), float_at(game, frame.at(0x38u)));
    }

    const float normal_length = std::sqrt(func_08B4A720(game, frame.at(0x78u)));
    func_08B4A5E8(game, frame.at(0x78u), one / normal_length);
    const float second_length = std::sqrt(func_08B4A720(game, frame.at(0x60u)));
    func_08B4A5E8(game, frame.at(0x60u), one / second_length);
    func_08B4A9D0(game, frame.at(0x84u), frame.at(0x60u), frame.at(0x78u));

    put_float(game, frame.at(0x6Cu), float_at(game, frame.at(0x84u)));
    put_float(game, frame.at(0x70u), float_at(game, frame.at(0x88u)));
    put_float(game, frame.at(0x74u), float_at(game, frame.at(0x8Cu)));
    const u32 slot = (index << 2) + s6;
    const Ptr<Vector3> out0 = object + (slot + 0x640u);
    const Ptr<Vector3> out1 = object + (slot + 0x64Cu);

    const float third_length = std::sqrt(func_08B4A720(game, frame.at(0x6Cu)));
    func_08B4A5E8(game, frame.at(0x6Cu), one / third_length);
    put_float(game, frame.at(0x18u), float_at(game, frame.at(0x6Cu)));
    put_float(game, frame.at(0x1Cu), float_at(game, frame.at(0x70u)));
    put_float(game, frame.at(0x20u), float_at(game, frame.at(0x74u)));
    func_08B4A5E8(game, frame.at(0x18u), object->f604);

    put_float(game, frame.at(0x24u), float_at(game, frame.at(0x48u)));
    put_float(game, frame.at(0x28u), float_at(game, frame.at(0x4Cu)));
    put_float(game, frame.at(0x2Cu), float_at(game, frame.at(0x50u)));
    func_08B4AA68(game, frame.at(0x24u), frame.at(0x24u), frame.at(0x18u));
    out0->y = float_at(game, frame.at(0x28u));
    out0->x = float_at(game, frame.at(0x24u));
    out0->z = float_at(game, frame.at(0x2Cu));

    put_float(game, frame.at(0x00u), float_at(game, frame.at(0x6Cu)));
    put_float(game, frame.at(0x04u), float_at(game, frame.at(0x70u)));
    put_float(game, frame.at(0x08u), float_at(game, frame.at(0x74u)));
    func_08B4A5E8(game, frame.at(0x00u), object->f604);

    put_float(game, frame.at(0x0Cu), float_at(game, frame.at(0x48u)));
    put_float(game, frame.at(0x10u), float_at(game, frame.at(0x4Cu)));
    put_float(game, frame.at(0x14u), float_at(game, frame.at(0x50u)));
    func_08B4AA34(game, frame.at(0x0Cu), frame.at(0x0Cu), frame.at(0x00u));
    out1->y = float_at(game, frame.at(0x10u));
    out1->x = float_at(game, frame.at(0x0Cu));
    out1->z = float_at(game, frame.at(0x14u));
    put_float(game, object + slot + 0x658u, object->f58[index].f0);
}

GT_FUNCTION(0x088CD5DCu, func_088CD5DC, Void, (Game &game, Ptr<Object_088CB9B0> self)) {
    Frame frame(game, 0x10u);
    for (u32 index = 0u; index != 0x24u; ++index) func_088CD2FC(game, self, index);
}

// func_088CD6D8(_, object, x): func_088CD62C(func_088CB360(i), x, the float at +0x20 of object) for i 0..3.
GT_FUNCTION(0x088CD6D8u, func_088CD6D8, Void, (Game &game, Ptr<Object_088CB414>, u32 object, u32 x)) {
    Frame frame(game, 0x20u);
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_088CB9B0> entry = func_088CB360(game, i);
        func_088CD62C(game, entry);
    }
}

// func_088CDC48(this, object): func_088CDE3C(this, object); this[0x11] = slot 0x48 of `object` (float); bits 0-3 of this[0x12] = the answers of slots 0x24, 0x28, 0x30, 0x34 (each inserted with
// `ins`, the word reloaded and stored after every call). v0 = the last answer.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x088CDC48u, func_088CDC48, Void, (Game &game, Ptr<Object_0888233C_1> self, Ptr<Object_0889DE44_2> object)) {
    Frame frame(game, 0x10u);
    func_088CDE3C(game, self, pointer_cast<Object_088CDE3C_1>(object));
    GuestResult result = call_pointer(game, object->f0->f48, {object});
    self->f44 = result.f0;
    result = call_pointer(game, object->f0->f24, {object});
    self->f48 = (self->f48 & ~1u) | (result.v0 & 1u);
    unsigned bit = 1u;
    for (const u32 slot : {0x28u, 0x30u, 0x34u}) {
        const Ptr<Object_088CDC48_vtable> vtable = object->f0;
        const u32 answer = call_pointer(game, word(game, vtable + slot), {object, vtable}).v0;
        const u32 current = self->f48;
        const u32 value = (current & ~(1u << bit)) | ((answer & 1u) << bit);
        self->f48 = value;
        ++bit;
    }
}

// func_088CDCFC(this, other): func_088CDE3C(this, other), then three values read from `other` through its vtable: this[0x44] = (byte) slot 0x24, this[0x48] =
// slot 0x28 (a float), this[0x4C] = slot 0x2C, this[0x50] = slot 0x30. v0 / v1 / f0 are the last call's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x088CDCFCu, func_088CDCFC, Void, (Game &game, Ptr<Object_088A84B0> self, Ptr<Object_088A84B0_1> other)) {
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        func_088CDE3C(game, pointer_cast<Object_0888233C_1>(self), pointer_cast<Object_088CDE3C_1>(other));
        u32 slot = other->f0->f24;
        result = call_pointer(game, slot, {other});
        self->f44 = static_cast<u8>(result.v0);
        slot = other->f0->f28;
        low_word_before(game, other->f0);
        result = call_address(game, slot, {other});
        bits(self->f48) = std::bit_cast<u32>(result.f0);
        slot = other->f0->f2C;
        low_word_before(game, other->f0);
        result = call_address(game, slot, {other});
        self->f4C = std::bit_cast<u32>(result.f0);
        slot = other->f0->f30;
        low_word_before(game, other->f0);
        result = call_address(game, slot, {other});
        self->f50 = std::bit_cast<u32>(result.f0);
    }
}

// func_088CDD7C(this, object): this[0] = slot 8, this[1] = slot 0x10, this[2] = slot 0x14, this[3] = slot 0xC, this[4] = slot 0x1C of `object` (floats, in f0); slot 0x18 fills this + 0x14 (a1 = this + 0x14),
// and the byte at this + 0x20 = slot 0x20. v0 = the last answer (a byte).
// Branches: none, the function is straight-line.
GT_FUNCTION(0x088CDD7Cu, func_088CDD7C, Void, (Game &game, Ptr<Object_088CDD7C> self, Ptr<Object_088CDD7C_1> object)) {
    Frame frame(game, 0x10u);
    GuestResult result = call_pointer(game, object->f0->f8, {object});
    self->f0 = result.f0;
    result = call_slot(game, object, 0x10u, {object});
    self->f4 = result.f0;
    result = call_slot(game, object, 0x14u, {object});
    self->f8 = result.f0;
    result = call_slot(game, object, 0xCu, {object});
    self->fC = result.f0;
    result = call_slot(game, object, 0x1Cu, {object});
    self->f10 = result.f0;
    call_slot(game, object, 0x18u, {object, self + 0x14u});
    const Ptr<Object_088CDD7C_vtable> vtable = object->f0;
    const u32 value = call_pointer(game, vtable->f20, {object, vtable}).v0;
    self->f20 = static_cast<u8>(value);
}

GT_FUNCTION(0x088CDE34u, func_088CDE34, Void, (Game &)) {
}

// 0x088CDE3C (a0 = an object, a1 = another one; v0 = the last virtual's answer): calls the virtual at +0x14 of a1 with
// (a1, a0), then the ones at +0x10, +0x18, +0x1C and +0x20 of a1 with a0 and the out-params at +0x10, +0x1C, +0x28 and
// +0x34; a zero answer from the last clears the 16 bytes at +0x34.
GT_FUNCTION(0x088CDE3Cu, func_088CDE3C, Void, (Game &game, Ptr<Object_0888233C_1> self, Ptr<Object_088CDE3C_1> object)) {
    Frame frame(game, 0x10u);
    call_pointer(game, object->f0->f14, {object, self});
    const Ptr<Object_088CDE3C_table> table = object->f0;  // the compiler leaves the table pointer in a2 for the rest
    call_pointer(game, table->f10, {object, self + 0x10u, table});
    call_pointer(game, object->f0->f18, {object, self + 0x1Cu, table});
    call_pointer(game, object->f0->f1C, {object, self + 0x28u, table});
    if (call_pointer(game, object->f0->f20, {object, self + 0x34u, table}).v0 == 0u) {
        const Ptr<Object_088CDE3C_state> state = address_of(self->f34);
        state->f0 = 0u;
        state->fC = 0u;
        state->f4 = 0u;
        state->f8 = 0u;
    }
}

// Initialises the transform: zero vectors with a w of 1 in the first and last.
GT_FUNCTION(0x088CDEF0u, func_088CDEF0, Void, (Game &game, Ptr<Object_088CDEF0> self)) {
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 1.0f;
    self->f10 = 0u;
    self->f18 = 0u;
    self->f14 = 0u;
    self->f1C = 0u;
    self->f24 = 0u;
    self->f20 = 0u;
    self->f28 = 0u;
    self->f30 = 0u;
    self->f2C = 0u;
    self->f34 = 0u;
    self->f38 = 1.0f;
    self->f40 = 0u;
    self->f3C = 0u;
}

// Signed byte +1 of the object at +4, or -1 without one.
GT_FUNCTION(0x088CDF50u, func_088CDF50, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    s32 value = -1;
    if (object != 0u) value = s8_at(game, object + 0x1u);
    return static_cast<u32>(value);
}

// Whether the object at +4 exists and has bit 0 of its first word set.
GT_FUNCTION(0x088CDF68u, func_088CDF68, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    u32 result = 0u;
    if (object != 0u && (object->f0 & 0x1u) != 0u) result = 1u;
    return result;
}

// Whether the attached record exists and has flag 0x2 set.
GT_FUNCTION(0x088CDF90u, func_088CDF90, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> record = a0->f4;
    const u32 result = record != 0u && (record->f0 & 0x2u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x4 set.
GT_FUNCTION(0x088CDFB8u, func_088CDFB8, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> record = a0->f4;
    const u32 result = record != 0u && (record->f0 & 0x4u) != 0u ? 1u : 0u;
    return result;
}

// func_088CDF50 with other constants:
GT_FUNCTION(0x088CDFE0u, func_088CDFE0, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    s32 value = -1;
    if (object != 0u) value = s8_at(game, object + 0x2u);
    return static_cast<u32>(value);
}

// Signed halfword +4 of the object at +4, or 0 without one.
GT_FUNCTION(0x088CDFF8u, func_088CDFF8, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    s32 value = 0;
    if (object != 0u) value = object->f4;
    return static_cast<u32>(value);
}

GT_FUNCTION(0x088CE010u, func_088CE010, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    return object == 0u ? 0u : u32(object->f8);
}

GT_FUNCTION(0x088CE028u, func_088CE028, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    return object == 0u ? 0u : u32(object->fC);
}

GT_FUNCTION(0x088CE040u, func_088CE040, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    return object == 0u ? 0u : u32(object->f10);
}

GT_FUNCTION(0x088CE058u, func_088CE058, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    return object == 0u ? 0u : u32(object->f14);
}

GT_FUNCTION(0x088CE070u, func_088CE070, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    return object == 0u ? 0u : u32(object->f18);
}

// Element `a1` of the table at +4 (field 0x1C), or 0 without a table.
GT_FUNCTION(0x088CE088u, func_088CE088, Word, (Game &game, Ptr<Object_088CDF50> a0, u32 a1)) {
    const Ptr<Object_088CDF50_object> table = a0->f4;
    const u32 value = table != 0u ? u32(table->f1C[a1]) : 0u;
    return value;
}

// func_088CE088 with other constants:
GT_FUNCTION(0x088CE0A8u, func_088CE0A8, Word, (Game &game, Ptr<Object_088CDF50> a0, u32 a1)) {
    const Ptr<Object_088CDF50_object> table = a0->f4;
    const u32 value = table != 0u ? u32(table->f5C[a1]) : 0u;
    return value;
}

// Whether the attached record exists and has flag 0x8 set.
GT_FUNCTION(0x088CE0C8u, func_088CE0C8, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> record = a0->f4;
    const u32 result = record != 0u && (record->f0 & 0x8u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x10 set.
GT_FUNCTION(0x088CE0F0u, func_088CE0F0, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> record = a0->f4;
    const u32 result = record != 0u && (record->f0 & 0x10u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x20 set.
GT_FUNCTION(0x088CE118u, func_088CE118, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> record = a0->f4;
    const u32 result = record != 0u && (record->f0 & 0x20u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x40 set.
GT_FUNCTION(0x088CE140u, func_088CE140, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> record = a0->f4;
    const u32 result = record != 0u && (record->f0 & 0x40u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x80 set.
GT_FUNCTION(0x088CE168u, func_088CE168, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> record = a0->f4;
    const u32 result = record != 0u && (record->f0 & 0x80u) != 0u ? 1u : 0u;
    return result;
}

// Float +0x9C of the object at +4, or 0 without one.
GT_FUNCTION(0x088CE190u, func_088CE190, Float, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    float value = 0.0f;
    if (object != 0u) value = object->f9C;
    return value;
}

// func_088CDF68 with other constants:
GT_FUNCTION(0x088CE1A8u, func_088CE1A8, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    u32 result = 0u;
    if (object != 0u && (object->fA0 & 0x1u) != 0u) result = 1u;
    return result;
}

GT_FUNCTION(0x088CE1D0u, func_088CE1D0, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    s32 value = -1;
    if (object != 0u) value = s8_at(game, object + 0xA1u);
    return static_cast<u32>(value);
}

// Whether the object at +4 has bit 16 of its flags (+0xA0) set.
GT_FUNCTION(0x088CE1E8u, func_088CE1E8, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    u32 set = 0u;
    if (object != 0u && (object->fA0 & 0x10000u) != 0u) set = 1u;
    return set;
}

// func_088CE1E8 with other constants:
GT_FUNCTION(0x088CE214u, func_088CE214, Word, (Game &game, Ptr<Object_088CDF50> a0)) {
    const Ptr<Object_088CDF50_object> object = a0->f4;
    u32 set = 0u;
    if (object != 0u && (object->fA0 & 0x20000u) != 0u) set = 1u;
    return set;
}

// func_088A1420 with other constants:
GT_FUNCTION(0x088CE240u, func_088CE240, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    return object != 0u ? u32(object->f24) : 0u;
}

GT_FUNCTION(0x088CE258u, func_088CE258, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    return object != 0u ? u32(object->f25) : 0u;
}

GT_FUNCTION(0x088CE270u, func_088CE270, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    return object != 0u ? u32(object->f26) : 0u;
}

GT_FUNCTION(0x088CE288u, func_088CE288, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    return object != 0u ? u32(object->f27) : 0u;
}

// The 64-bit value behind the pointer at +4, or 0.
GT_FUNCTION(0x088CE2A0u, func_088CE2A0, DoubleWord, (Game &game, Ptr<Object_088CE240> a0)) {
    u64 result = 0u;
    const Ptr<Object_088CE240_object> pointer = a0->f4;
    result = pair(0u, 0u);
    if (pointer != 0u) {
        return pair(pointer->f0, pointer->f4);
    }
    return result;
}

GT_FUNCTION(0x088CE2C0u, func_088CE2C0, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    return object != 0u ? u8_at(game, object + 0x34u) : 0u;
}

GT_FUNCTION(0x088CE2D8u, func_088CE2D8, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    u32 set = 0u;
    if (object != 0u && (object->f34 & 0x10000u) != 0u) set = 1u;
    return set;
}

GT_FUNCTION(0x088CE304u, func_088CE304, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    u32 set = 0u;
    if (object != 0u && (object->f34 & 0x20000u) != 0u) set = 1u;
    return set;
}

// Five-bit field (bits 8-12) of the object at +4, or 0 without one.
GT_FUNCTION(0x088CE330u, func_088CE330, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    u32 field = 0u;
    if (object != 0u) field = (object->f34 >> 8) & 0x1Fu;
    return field;
}

// Whether the attached record exists and has flag 0x2000 set.
GT_FUNCTION(0x088CE34Cu, func_088CE34C, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> record = a0->f4;
    const u32 result = record != 0u && (record->f34 & 0x2000u) != 0u ? 1u : 0u;
    return result;
}

// Signed halfword of the record, 0 without one.
GT_FUNCTION(0x088CE374u, func_088CE374, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> record = a0->f4;
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(record->f28);
    return value;
}

// Signed halfword of the record, 0 without one.
GT_FUNCTION(0x088CE38Cu, func_088CE38C, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> record = a0->f4;
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(record->f2A);
    return value;
}

// Whether the attached record exists and has flag 0x4000 set.
GT_FUNCTION(0x088CE3A4u, func_088CE3A4, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> record = a0->f4;
    const u32 result = record != 0u && (record->f34 & 0x4000u) != 0u ? 1u : 0u;
    return result;
}

// Signed halfword of the record, 0 without one.
GT_FUNCTION(0x088CE3ECu, func_088CE3EC, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> record = a0->f4;
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(record->f2C);
    return value;
}

GT_FUNCTION(0x088CE404u, func_088CE404, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    return object == 0u ? 0u : u32(object->f18);
}

GT_FUNCTION(0x088CE41Cu, func_088CE41C, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    u32 set = 0u;
    if (object != 0u && (object->f34 & 0x40000u) != 0u) set = 1u;
    return set;
}

// Whether the attached record exists and has flag 0x8000 set.
GT_FUNCTION(0x088CE448u, func_088CE448, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> record = a0->f4;
    const u32 result = record != 0u && (record->f34 & 0x8000u) != 0u ? 1u : 0u;
    return result;
}

GT_FUNCTION(0x088CE470u, func_088CE470, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    u32 set = 0u;
    if (object != 0u && (object->f34 & 0x80000u) != 0u) set = 1u;
    return set;
}

// Word of the record, -1 without one.
GT_FUNCTION(0x088CE49Cu, func_088CE49C, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> record = a0->f4;
    return record != 0u ? u32(record->f30) : 0xFFFFFFFFu;
}

GT_FUNCTION(0x088CE4B4u, func_088CE4B4, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    u32 set = 0u;
    if (object != 0u && (object->f34 & 0x100000u) != 0u) set = 1u;
    return set;
}

GT_FUNCTION(0x088CE4E0u, func_088CE4E0, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> object = a0->f4;
    u32 set = 0u;
    if (object != 0u && (object->f34 & 0x200000u) != 0u) set = 1u;
    return set;
}

// Word of the record, -1 without one.
GT_FUNCTION(0x088CE52Cu, func_088CE52C, Word, (Game &game, Ptr<Object_088CE240> a0)) {
    const Ptr<Object_088CE240_object> record = a0->f4;
    return record != 0u ? u32(record->f3C) : 0xFFFFFFFFu;
}

// Start value of the record at +4 less its rate (+0xC) over 60, times the time at +0xC.
GT_FUNCTION(0x088CE56Cu, func_088CE56C, Float, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE56C_record> record = self->f4;
    const float time = self->fC;
    const float scaled = hot::psp_mul(record->fC, std::bit_cast<float>(0xBC888889u));
    return record->f0 + hot::psp_mul(scaled, time);
}

GT_FUNCTION(0x088CE598u, func_088CE598, Float, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE56C_record> left = self->f4;
    const Ptr<Object_088CE598_right> right = self->f8;
    const float rightWeight = self->f10;
    const float leftValue = left->fC;
    const float rightValue = right->fC;
    const float leftWeight = self->fC;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE5C0u, func_088CE5C0, Float, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE56C_record> left = self->f4;
    const Ptr<Object_088CE598_right> right = self->f8;
    const float rightWeight = self->f10;
    const float leftValue = left->f4;
    const float rightValue = right->f4;
    const float leftWeight = self->fC;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE5E8u, func_088CE5E8, Float, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE56C_record> left = self->f4;
    const Ptr<Object_088CE598_right> right = self->f8;
    const float rightWeight = self->f10;
    const float leftValue = left->f8;
    const float rightValue = right->f8;
    const float leftWeight = self->fC;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE610u, func_088CE610, Float, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE56C_record> left = self->f4;
    const Ptr<Object_088CE598_right> right = self->f8;
    const float rightWeight = self->f10;
    const float leftValue = left->f10;
    const float rightValue = right->f10;
    const float leftWeight = self->fC;
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE638u, func_088CE638, Word, (Game &game, Ptr<Object_088CE56C> self)) {
    const Ptr<Object_088CE598_right> inner = self->f8;
    return inner->f20;
}

GT_FUNCTION(0x088CE714u, func_088CE714, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088D9F80(game, self->f4);
}

GT_FUNCTION(0x088CE71Cu, func_088CE71C, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DA168(game, self->f4);
}

GT_FUNCTION(0x088CE724u, func_088CE724, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DA160(game, self->f4);
}

GT_FUNCTION(0x088CE72Cu, func_088CE72C, Word, (Game &game, Ptr<Object_08867D0C_1> self, u32 a1)) {
    return func_088DB758(game, self->f4, a1);
}

// Looks the object up and forwards to its vtable slot 8.
GT_FUNCTION(0x088CE734u, func_088CE734, Word, (Game &game, Ptr<Object_08867D0C_1> a0, u32 a1)) {
    u32 result = 0u;
    Ptr<Object_088CE734_found> found = 0u;
    {
        Frame frame(game, 0x10u);
        found = (result = func_088DCD90(game, a0->f4, a1));
    }
    if (found == 0u) return result;
    const Ptr<Object_088CE734_table> table = found->f0;
    const u32 method = table->f8;
    low_word_before(game, method);
    return call_pointer(game, method, {found}).v0;
}

GT_FUNCTION(0x088CE7F0u, func_088CE7F0, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DB7D8(game, self->f4);
}

GT_FUNCTION(0x088CE7F8u, func_088CE7F8, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DA660(game, self->f4);
}

GT_FUNCTION(0x088CE800u, func_088CE800, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DA680(game, self->f4);
}

GT_FUNCTION(0x088CE808u, func_088CE808, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DA6A0(game);
}

GT_FUNCTION(0x088CE820u, func_088CE820, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DA880(game, self->f4);
}

// Calls the routine on the object at +0x5C8 of the one at +4.
GT_FUNCTION(0x088CE828u, func_088CE828, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    const Frame frame(game, 0x10u);
    const Ptr<Object_08865F04_2> owner = a0->f4;
    return func_08917888(game, owner->f5C8);
}

// func_088CE848(this) -> race_parameter::online_on(&this->ptr4->member4).
GT_FUNCTION(0x088CE848u, func_088CE848, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    Frame frame(game, 0x10u);
    return RaceParameter_online_on(game, a0->f4 + 0x4u);
}

GT_FUNCTION(0x088CE868u, func_088CE868, DoubleWord, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DB018(game, self->f4);
}

// Asks the object (vtable slot 0x44) for a value and hands it to the target object at +4.
GT_FUNCTION(0x088CE870u, func_088CE870, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    Ptr<Object_08865F04_2> target_object = 0u;
    u32 value = 0u;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_088CD73C_table> table = self->f0;
        const u32 method = table->f44;
        target_object = self->f4;
        value = call_pointer(game, method, {self}).v0;
    }
    return func_088DAE00(game, target_object, value);
}

// Follows a0+4, then +0x618, and reads +0x230.
GT_FUNCTION(0x088CE8A4u, func_088CE8A4, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    const Ptr<Object_08865F04_2> first = a0->f4;
    const Ptr<Object_088D1858_2> second = pointer_cast<Object_088D1858_2>(first->f5E8.f28.f8);
    return second->f22C.f4;
}

// func_088CE8B4(this) -> whether this->ptr4 has any slot (func_088D9F80).
GT_FUNCTION(0x088CE8B4u, func_088CE8B4, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    Frame frame(game, 0x10u);
    return func_088D9F80(game, a0->f4) != 0u ? 1u : 0u;
}

// func_088CE8D4(this) -> func_088D9E58(the object at +0x4).
GT_FUNCTION(0x088CE8D4u, func_088CE8D4, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    const Ptr<Object_08865F04_2> object = a0->f4;
    Frame frame(game, 0x10u);
    return func_088D9E58(game, object);
}

GT_FUNCTION(0x088CE8F0u, func_088CE8F0, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    const Ptr<Object_08865F04_2> object = a0->f4;
    Frame frame(game, 0x10u);
    return func_088DA0BC(game, object);
}

GT_FUNCTION(0x088CE90Cu, func_088CE90C, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088DAD08(game, self->f4);
}

// func_088CE914(this) -> 1 when func_088D9E58(this->ptr4) holds and ptr4's byte at +0x5B8 is clear.
GT_FUNCTION(0x088CE914u, func_088CE914, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_088D9E58(game, self->f4) != 0u &&
        self->f4->f5B8 == 0u) {
        result = 1u;
    }
    return result;
}

GT_FUNCTION(0x088CE95Cu, func_088CE95C, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    const Ptr<Object_08865F04_2> inner = self->f4;
    return inner->f5B6;
}

GT_FUNCTION(0x088CE968u, func_088CE968, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return static_cast<u32>(func_088D9C70(game, self->f4));
}

GT_FUNCTION(0x088CE970u, func_088CE970, Word, (Game &game, Ptr<Object_08867D0C_1> self)) {
    return func_088D699C(game);
}

// Next value of a global 64-bit id whose high word is zero.
GT_FUNCTION(0x088CE978u, func_088CE978, DoubleWord, (Game &game)) {
    u64 result = 0u;
    const Frame frame(game, 0x10u);
    const u32 id = word(game, 0x08CE9BC8u);
    put(game, frame.at(0x4u), 0u);
    result = pair(id, word(game, frame.at(0x4u)));
    put(game, 0x08CE9BC8u, id + 1u);
    return result;
}

// func_088CE9A0(this): func_088DCDF8(object, the byte func_088D4FC0(object + 4)) for the object at +0x4.
GT_FUNCTION(0x088CE9A0u, func_088CE9A0, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    const Ptr<Object_08865F04_2> object = a0->f4;
    u32 value;
    {
        Frame frame(game, 0x10u);
        value = func_088D4FC0(game, address_of(object->f4[0u]));
    }
    return func_088DCDF8(game, object, value);
}

GT_FUNCTION(0x088CE9D0u, func_088CE9D0, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    return RaceParameter_race_type(game, a0->f4 + 0x4u);
}

// func_0886B180 with other constants:
GT_FUNCTION(0x088CE9DCu, func_088CE9DC, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    Frame frame(game, 0x10u);
    return RaceParameter_with_ghost(game, a0->f4 + 0x4u);
}

GT_FUNCTION(0x088CE9FCu, func_088CE9FC, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    return RaceParameter_race_limit_laps(game, a0->f4 + 0x4u);
}

GT_FUNCTION(0x088CEA08u, func_088CEA08, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    return RaceParameter_complete_laps(game, a0->f4 + 0x4u);
}

// Calls the routine on the object at +0x5C8 of the one at +4.
GT_FUNCTION(0x088CEA14u, func_088CEA14, Word, (Game &game, Ptr<Object_08867D0C_1> a0)) {
    const Frame frame(game, 0x10u);
    const Ptr<Object_08865F04_2> owner = a0->f4;
    return func_08917898(game, owner->f5C8);
}

// 0x088CEA34: initialise the fields at +0xE8 (1.0f) and +0x130 (0x78) and clear the five words at
// +0x128/+0x12C/+0x134/+0x138/+0x13C.
GT_FUNCTION(0x088CEA34u, func_088CEA34, Void, (Game &game, Ptr<Object_088CEA34> self)) {
    const u32 one = bits_of(1.0f);
    bits(self->fE8) = one;
    self->f130 = 0x78u;
    self->f134 = 0u;
    self->f128 = 0u;
    self->f12C = 0u;
    self->f138 = 0.0f;
    self->f13C = 0.0f;
}

GT_FUNCTION(0x088CEA60u, func_088CEA60, Void, (Game &game, Ptr<Object_088CEA34> a0)) {
    for (const u32 at : {0xC4u, 0x114u, 0x118u, 0x11Cu, 0x120u, 0xC0u}) put(game, a0 + at, 0u);
}

// 0x088CEA7C: decodes the record at a1 (bytes) into the structure at a0 (floats from +0x14, flag and byte copies from +0x34,
// halfwords and words as multiples of the bytes).
GT_FUNCTION(0x088CEA7Cu, func_088CEA7C, Void, (Game &game, Ptr<Object_088CEA34> dest, Ptr<Object_088CEA7C_1> src)) {
    const u32 byte_1 = static_cast<u32>(src->f0);
    const float value_2 = std::bit_cast<float>(0x3C8EFA35u);
    const float value_3 = std::bit_cast<float>(0x3C23D70Au);
    const float value_5 = std::bit_cast<float>(0x3E8E38E4u);
    const float value_6 = std::bit_cast<float>(0x41200000u);
    const float value_7 = static_cast<float>(static_cast<s32>(byte_1));
    const float value_8 = std::bit_cast<float>(0x3DCCCCCDu);
    const float value_9 = hot::psp_mul(value_7, value_2);
    dest->f14 = value_9;
    const u32 byte_10 = static_cast<u32>(src->f1);
    const float value_12 = static_cast<float>(static_cast<s32>(byte_10));
    const float value_13 = hot::psp_mul(value_12, value_3);
    dest->f18 = value_13;
    const u32 byte_14 = static_cast<u32>(src->f2);
    const float value_16 = static_cast<float>(static_cast<s32>(byte_14));
    const float value_17 = hot::psp_mul(value_16, value_2);
    dest->f1C = value_17;
    const u32 byte_18 = static_cast<u32>(src->f3);
    const float value_20 = static_cast<float>(static_cast<s32>(byte_18));
    const float value_21 = hot::psp_mul(value_20, value_2);
    dest->f20 = value_21;
    const u32 byte_22 = static_cast<u32>(src->f4);
    const float value_24 = static_cast<float>(static_cast<s32>(byte_22));
    const float value_25 = hot::psp_mul(value_24, value_2);
    dest->f24 = value_25;
    const u32 byte_26 = static_cast<u32>(src->f5);
    const float value_28 = static_cast<float>(static_cast<s32>(byte_26));
    const float value_29 = hot::psp_mul(value_28, value_2);
    dest->f28 = value_29;
    const u32 byte_30 = static_cast<u32>(src->f6);
    const float value_32 = static_cast<float>(static_cast<s32>(byte_30));
    const float value_33 = hot::psp_mul(value_32, value_2);
    dest->f2C = value_33;
    const u32 byte_34 = static_cast<u32>(src->f7);
    const float value_36 = static_cast<float>(static_cast<s32>(byte_34));
    const float value_37 = hot::psp_mul(value_36, value_2);
    dest->f30 = value_37;
    const u32 byte_38 = static_cast<u32>(src->f8);
    const u32 byte_39 = byte_38 != 0u ? 1u : 0u;
    dest->f34 = byte_39;
    const u32 byte_40 = static_cast<u32>(src->f9);
    const float value_42 = static_cast<float>(static_cast<s32>(byte_40));
    const float value_43 = hot::psp_mul(value_42, value_5);
    dest->f38 = value_43;
    const u32 byte_44 = static_cast<u32>(src->fA);
    const float value_46 = static_cast<float>(static_cast<s32>(byte_44));
    const float value_47 = hot::psp_mul(value_46, value_3);
    dest->f3C = value_47;
    const u32 byte_48 = static_cast<u32>(src->fB);
    const float value_50 = static_cast<float>(static_cast<s32>(byte_48));
    const float value_51 = hot::psp_mul(value_50, value_5);
    dest->f40 = value_51;
    const u32 byte_52 = static_cast<u32>(src->fC);
    dest->f44 = byte_52;
    const u32 byte_53 = static_cast<u32>(src->fD);
    dest->f45 = byte_53;
    const u32 byte_54 = static_cast<u32>(src->fE);
    dest->f46 = byte_54;
    const u32 byte_55 = static_cast<u32>(src->fF);
    dest->f47 = byte_55;
    const u32 byte_56 = static_cast<u32>(src->f10);
    dest->f48 = byte_56;
    const u32 byte_57 = static_cast<u32>(src->f11);
    dest->f49 = byte_57;
    const u32 byte_58 = static_cast<u32>(src->f13);
    dest->f4A = (byte_58 * 60u);
    const u32 byte_59 = static_cast<u32>(src->f15);
    dest->f4C = (byte_59 * 60u);
    const u32 byte_60 = static_cast<u32>(src->f17);
    dest->f4E = (byte_60 * 60u);
    const u32 byte_61 = static_cast<u32>(src->f12);
    const float value_63 = static_cast<float>(static_cast<s32>(byte_61));
    const float value_64 = value_63 / value_6;
    dest->f50 = value_64;
    const u32 byte_65 = static_cast<u32>(src->f14);
    const float value_67 = static_cast<float>(static_cast<s32>(byte_65));
    const float value_68 = value_67 / value_6;
    dest->f54 = value_68;
    const u32 byte_69 = static_cast<u32>(src->f16);
    const float value_71 = static_cast<float>(static_cast<s32>(byte_69));
    const float value_72 = value_71 / value_6;
    dest->f58 = value_72;
    const u32 byte_73 = static_cast<u32>(src->f18);
    dest->f5C = (byte_73 * 100u);
    const u32 byte_74 = static_cast<u32>(src->f19);
    dest->f60 = (byte_74 * 6u);
    const u32 byte_75 = static_cast<u32>(src->f1A);
    dest->f64 = (byte_75 * 60u);
    const u32 byte_76 = static_cast<u32>(src->f1B);
    dest->f68 = (byte_76 * 60u);
    const u32 byte_77 = static_cast<u32>(src->f1C);
    dest->f6C = (byte_77 * 6u);
    const u32 byte_78 = static_cast<u32>(src->f1D);
    dest->f70 = (byte_78 * 10u);
    const u32 byte_79 = static_cast<u32>(src->f1E);
    dest->f74 = (byte_79 * 10u);
    const u32 byte_80 = static_cast<u32>(src->f1F);
    dest->f78 = (byte_80 * 10u);
    const u32 byte_81 = static_cast<u32>(src->f20);
    const float value_83 = static_cast<float>(static_cast<s32>(byte_81));
    const float value_84 = hot::psp_mul(value_83, value_8);
    dest->f7C = value_84;
    const u32 byte_85 = static_cast<u32>(src->f21);
    const float value_87 = static_cast<float>(static_cast<s32>(byte_85));
    const float value_88 = hot::psp_mul(value_87, value_3);
    dest->f80 = value_88;
    const u32 byte_89 = static_cast<u32>(src->f22);
    const float value_91 = static_cast<float>(static_cast<s32>(byte_89));
    const float value_92 = hot::psp_mul(value_91, value_8);
    dest->f84 = value_92;
    const u32 byte_93 = static_cast<u32>(src->f23);
    const float value_95 = static_cast<float>(static_cast<s32>(byte_93));
    const float value_96 = hot::psp_mul(value_95, value_3);
    dest->f88 = value_96;
    const u32 byte_97 = static_cast<u32>(src->f24);
    const float value_99 = static_cast<float>(static_cast<s32>(byte_97));
    const float value_100 = hot::psp_mul(value_99, value_8);
    dest->f8C = value_100;
    const u32 byte_101 = static_cast<u32>(src->f25);
    const float value_103 = static_cast<float>(static_cast<s32>(byte_101));
    const float value_104 = hot::psp_mul(value_103, value_3);
    dest->f90 = value_104;
       // the last byte the original loads into v0
}

// func_088CEE6C(this): the members of the record cleared (+0x130 = 120), func_088CEA34(this), func_088CEA60(this), +0x13C = 1.0,
// +0x140..+0x158 = 0, func_088CEA7C(this, 0x08CDD21C), +0xA0 = 0, bytes +0xA4 / +0xA5 = 0, then func_088CED68(this) (tail call).
GT_FUNCTION(0x088CEE6Cu, func_088CEE6C, Void, (Game &game, Ptr<Object_088CEA34> self)) {
    self->f130 = 120u;
    for (const u32 offset : {0u, 4u, 8u, 12u, 16u, 152u, 156u}) put(game, self + offset, 0u);
    self->f94 = 0u;
    self->f95 = 0u;
    self->f134 = 0u;
    self->f124 = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_088CEA34(game, self);
        (void)func_088CEA60(game, self);
        self->f13C = float_of(0x3F800000u);
        for (const u32 offset : {320u, 324u, 328u, 332u, 336u, 340u, 344u}) put(game, self + offset, 0u);
        (void)func_088CEA7C(game, self, 0x08CDD21Cu);
    }
    self->fA0 = 0u;
    self->fA4 = 0u;
    self->fA5 = 0u;
    func_088CED68(game, self);
}

// func_088CEF38(this, value): +0x98 = 1, +0x10 = value.
GT_FUNCTION(0x088CEF38u, func_088CEF38, Void, (Game &game, Ptr<Object_088CEA34> a0, u32 a1)) {
    a0->f98 = 1u;
    a0->f10 = a1;
}

GT_FUNCTION(0x088CEF48u, func_088CEF48, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    return self->f95;
}

GT_FUNCTION(0x088CEF50u, func_088CEF50, Void, (Game &game, Ptr<Object_088CEA34> self, u32 value)) {
    self->f95 = value;
}

GT_FUNCTION(0x088CEF58u, func_088CEF58, Void, (Game &game, Ptr<Object_088CEA34> self, u32 value)) {
    self->f94 = value;
}

GT_FUNCTION(0x088CEF60u, func_088CEF60, Word, (Game &game, Ptr<Object_088CEF60> self)) {
    return self->fBC;
}

GT_FUNCTION(0x088CEF68u, func_088CEF68, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    return self->fA8;
}

GT_FUNCTION(0x088CEF70u, func_088CEF70, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    return self->fAC;
}

GT_FUNCTION(0x088CEF78u, func_088CEF78, Word, (Game &game, Ptr<Object_088CEF78> self)) {
    return self->fA0;
}

GT_FUNCTION(0x088CEF80u, func_088CEF80, Word, (Game &game, Ptr<Object_088CEF80> self)) {
    return self->fE0;
}

GT_FUNCTION(0x088CEF88u, func_088CEF88, Float, (Game &game, Ptr<Object_088CEA34> a0)) {
    float answer = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = a0->fD4;
    answer = a0->fD0;
    return answer + kept_f1;
}

// Divides the value of 0x088CEF88 by f20, then by 0.2f. f20 is the float at +0x13C when the word at +0x12C is below 2, else
// the float at +0xE8; the caller's f20 is saved in the frame and restored.
GT_FUNCTION(0x088CEF98u, func_088CEF98, Float, (Game &game, Ptr<Object_088CEA34> a0)) {
    float returned = 0.0f;
    float answer = 0.0f;
    float kept_f20 = 0.0f;
    const float saved_f20 = kept_f20;
    {
        Frame frame(game, 0x20u);
        put(game, frame.at(0x10u), bits_of(saved_f20));
        const bool short_mode = static_cast<s32>(a0->f12C) < 2;
        kept_f20 = short_mode ? float(a0->f13C) : float(a0->fE8);
        {
            const float result = func_088CEF88(game, a0);
            answer = result;
        }
        const float ratio = answer / kept_f20;
        returned = ratio / std::bit_cast<float>(0x3E4CCCCDu);
    }
    kept_f20 = saved_f20;
    return returned;
}

// func_088CEFE8(this) -> the float at +0xDC when the mode at +0x12C is 2 or 3, else the one at +0xE4.
GT_FUNCTION(0x088CEFE8u, func_088CEFE8, Float, (Game &game, Ptr<Object_088CEFE8> a0)) {
    u32 answer = 0u;
    answer = a0->f12C - 2u < 2u ? 1u : 0u;
    return float_of(word(game, a0 + (answer != 0u ? 0xDCu : 0xE4u)));
}

// func_088CF00C(self) -> a grade 0-4 of the mean of the self->+0x124 floats from self->+0xEC, divided by 0.8: below 0.25,
// 0.5, 0.75 and 1.0 give 0-3, anything else (NaN included) 4. A leaf.
GT_FUNCTION(0x088CF00Cu, func_088CF00C, Word, (Game &game, Ptr<Object_088CF00C> self)) {
    const u32 count = self->f124;
    float sum = 0.0f;
    for (u32 index = 0u; signed_of(count) > 0 && index != count; ++index) sum = sum + self->fEC[index];
    const float mean = sum / static_cast<float>(signed_of(count));
    const float scaled = mean / std::bit_cast<float>(0x3F4CCCCDu);
    u32 grade = 4u;
    if (scaled < 0.25f) grade = 0u;
    else if (scaled < 0.5f) grade = 1u;
    else if (scaled < 0.75f) grade = 2u;
    else if (scaled < 1.0f) grade = 3u;
    return grade;
}

GT_FUNCTION(0x088CF0B8u, func_088CF0B8, Float, (Game &game, Ptr<Object_088CF0B8> self)) {
    return self->f114;
}

GT_FUNCTION(0x088CF0C0u, func_088CF0C0, Float, (Game &game, Ptr<Object_088CF0C0> self)) {
    return self->f118;
}

// func_08AD5F74 with other constants:
GT_FUNCTION(0x088CF0C8u, func_088CF0C8, Float, (Game &game, Ptr<Object_088CF0C8> a0)) {
    const float factor = a0->f120;
    const float value = a0->f11C;
    return hot::psp_mul(value, factor);
}

GT_FUNCTION(0x088CF0D8u, func_088CF0D8, Word, (Game &game, Ptr<Object_088CF0D8> self)) {
    return self->fC0;
}

GT_FUNCTION(0x088CF0E0u, func_088CF0E0, Void, (Game &game, Ptr<Object_088CEA34> a0)) {
    a0->f98 = 1u;
}

GT_FUNCTION(0x088CF0ECu, func_088CF0EC, Void, (Game &game, Ptr<Object_088CEA34> a0)) {
    for (const u32 at : {0xD4u, 0xB4u, 0xB8u, 0xBCu, 0xCCu, 0xD0u}) put(game, a0 + at, 0u);
}

GT_FUNCTION(0x088CF320u, func_088CF320, Void, (Game &)) {
}

GT_FUNCTION(0x088CF414u, func_088CF414, Float, (Game &game, Ptr<Object_088CEA34> a0, float t)) {
    const float low = a0->f14;
    float result = 0.0f;
    if (!(t <= low)) {
        const float high = a0->f24;
        if (!(high <= t)) {
            const float start = a0->f20;
            if (start < t) {
                const float span = high - start;
                const float along = t - start;
                const float slope = -1.0f / span;
                result = along * slope + 1.0f;
            } else {
                const float end = a0->f1C;
                if (end <= t) {
                    result = 1.0f;
                } else {
                    const float base = a0->f18;
                    const float width = end - low;
                    const float along = t - low;
                    const float share = (1.0f - base) / width;
                    result = base + along * share;
                }
            }
        }
    }
    return result;
}

// Piecewise-linear value of a0's float at +0x148 minus the one at +0x14C (magnitude), over the knots at +0x7C (span), +0x80, +0x84,
// +0x88, +0x8C and +0x90 (asm 088CF554). Answers in f0.
GT_FUNCTION(0x088CF554u, func_088CF554, Float, (Game &game, Ptr<Object_088CEA34> self)) {
    const float distance = std::fabs(self->f148 - float(self->f14C));
    const float span = self->f7C;
    float result = 0.0f;
    if (distance < span) {
        result = distance * self->f80 / span;
    } else {
        const float knot1 = self->f84;
        if (distance < knot1) {
            const float low = self->f80;
            const float high = self->f88;
            result = low + (high - low) * (distance - span) / (knot1 - span);
        } else {
            const float knot2 = self->f8C;
            if (distance < knot2) {
                const float low = self->f88;
                const float high = self->f90;
                result = low + (high - low) * (distance - knot1) / (knot2 - knot1);
            } else {
                result = self->f90;
            }
        }
    }
    return result;
}

GT_FUNCTION(0x088CF6D0u, func_088CF6D0, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    return self->f128;
}

GT_FUNCTION(0x088CFA28u, func_088CFA28, Word, (Game &game, Ptr<Object_088CEA34> self)) {
    Frame frame(game, 0x10u);
    const u32 base = func_088CF978(game, self);
    return self->fB4 + base;
}

GT_FUNCTION(0x088CFA8Cu, func_088CFA8C, Word, (Game &game, Ptr<Object_088CFA8C> self)) {
    return self->f124;
}

GT_FUNCTION(0x088CFA94u, func_088CFA94, Word, (Game &game, Ptr<Object_088CFA94> self)) {
    return self->f12C;
}

// func_088CFDC8(self): resets a state: +0x98 = 2, +0x9C = 0; func_088CED68, func_088CEA34 and func_088CEA60 on self; the
// words +0x140 to +0x154 cleared; +0x158 = func_088DA788(self->+0, self->+0x10)->+0xC; +0x124 = func_088FDA60(t) when
// t = func_088FE2FC(self->+0xC) is set, then 1 when the byte +0x95 is set; func_088CF328(self). When
// e = func_088984C4(self->+0->+0x14C, self->+0x10, 0) is set, +0xA0 is cleared if the byte +0xA4 differs from
// func_08897014(e + 0x20) or the byte +0xA5 differs from +0x95.
GT_FUNCTION(0x088CFDC8u, func_088CFDC8, Void, (Game &game, Ptr<Object_088CEA34> self)) {
    Frame frame(game, 0x10u);
    self->f98 = 2u;
    self->f9C = 0u;
    func_088CED68(game, self);
    func_088CEA34(game, self);
    func_088CEA60(game, self);
    const u32 key = self->f10;
    const Ptr<Object_08865F04_2> owner = self->f0;
    for (u32 offset = 0x140u; offset <= 0x154u; offset += 4u) put(game, self + offset, 0u);
    const Ptr<Object_088CFDC8_entry> entry = func_088DA788(game, owner, key);
    bits(self->f158) = entry->fC;
    const Ptr<Object_088FD9AC> table = func_088FE2FC(game, self->fC);
    if (table != 0u) self->f124 = func_088FDA60(game, table);
    if (self->f95 != 0u) self->f124 = 1u;
    func_088CF328(game, self);
    const u32 found = func_088984C4(game, word(game, self->f0 + 0x14Cu), self->f10, 0u);
    if (found == 0u) return;
    const u32 expected = self->fA4;
    if (expected != CarDriverParameter_physics_pro(game, found + 0x20u)) self->fA0 = 0u;
    if (self->fA5 != self->f95) self->fA0 = 0u;
     // the last load stays in v0
}

// 0x088CFEB0 (self = a0, source = a1): 088DA788(self->[0], self->+0x10) answers the vector kept in s4; 088FE518(self->+0x0C)
// answers the state 088FAB84 (then 088FAC80) turn the source's virtual 0x38 into a vector at sp+0x28 / sp+0 with f12 = s4's first
// float, 088D390C(task = self->[0]->+0x61C, sp+0x10, sp+0x1C, 6) with (that float, 0.0), and the last 088FAC80(sp+8, state,
// sp+0x10) lands in self + 0x14C (sp+8) and self + 0x148 (sp+0). self->[0]->+0x14C, when set, gives +0x40 a node whose virtual
// 0x1C(self->+0x10) answer's own virtual 0x1C leaves the float in self + 0x150. The source's virtual 0x3C gives an object whose
// +4 float minus its virtual 0x18's answer goes through 088D2DE0(task) into self + 0x140 as a magnitude, the virtual 0x18 answer
// itself into self + 0x144 (in the 088FE518 delay slot). 088FB100(state, 0) with (s4->+0x0C, self + 0x158) gives self + 0x154
// (floored at 0), and self + 0x158 takes s4->+0x0C. v0 = 088FB100's answer, f0 = s4->+0x0C.
GT_FUNCTION(0x088CFEB0u, func_088CFEB0, Void, (Game &game, Ptr<Object_088CEA34> self, Ptr<Object_088CF168_1> source)) {
    float answer_5 = 0.0f;
    float kept_f22 = 0.0f;
    Frame frame(game, 0x90u);
    kept_f22 = 0.0f;
    // 0x088CFEB8: $v0 = -1, kept (not just stored) until the first call's answer replaces it, so a callee that leaves
    // $v0 alone hands -1 back to the caller; the word at sp+0x5C is that same $v0.
    put(game, frame.at(0x5Cu), 0xFFFFFFFFu);
    put(game, frame.at(0x58u), 0u);
    // Every `jal` leaves $v0, $v1 and $f0 as the callee left them, and a callee may leave any of the three alone (a
    // `jr $ra` stub): each call below is written through callf (no float argument, the repo's call_setf(..., {})) so the
    // three registers carry the callee's answer, not the value the previous call left.
    const Ptr<Object_088CFEB0_first> first = func_088DA788(game, self->f0, self->f10);
    const Ptr<Object_088C9544_1> task = pointer_cast<Object_088C9544_1>(self->f0->f5E8.f28.fC);
    u32 state = func_088FE518(game, pointer_cast<Object_088FE518>(self->fC));
    Ptr<Object_088CFEB0_table> table = source->f0;
    u32 target = table->f38;
    const Ptr<Vector3> first_key = call_pointer(game, target, {source}).v0;
    func_088FAB84(game, state, frame.at(0x28u), first_key);
    state = func_088FE518(game, pointer_cast<Object_088FE518>(self->fC));
    table = source->f0;
    target = table->f38;
    const u32 second_key = call_pointer(game, target, {source}).v0;
    func_088FAC80(game, frame.at(0u), state, second_key, first->f0);
    func_088D390C(game, task, frame.at(0x10u), frame.at(0x1Cu), 6u, first->f0, kept_f22);
    state = func_088FE518(game, pointer_cast<Object_088FE518>(self->fC));
    func_088FAC80(game, frame.at(8u), state, frame.at(0x10u), first->f0);
    const float moved = float_at(game, frame.at(8u));
    const float start = float_at(game, frame.at(0u));
    const Ptr<Object_08865F04_2> owner = self->f0;
    self->f14C = moved;
    self->f148 = start;
    const Ptr<Object_08865F04_2> holder = word(game, owner + 0x14Cu);
    if (holder != 0u) {
        const Ptr<Object_088984E4> node = word(game, holder + 0x40u);
        if (node != 0u) {
            const u32 next = call_pointer(game, node->f0->f1C, {node, self->f10}).v0;
            if (next != 0u) {
                const float answer = call_slot(game, next, 0x1Cu, {next}).f0;
                self->f150 = answer;
            }
        }
    }
    table = source->f0;
    target = table->f3C;
    const Ptr<Object_088CFEB0_previous_object> previous_object = call_pointer(game, target, {source}).v0;
    const float previous = previous_object->f4;
    table = source->f0;
    target = table->f18;
    const float answer_2 = call_pointer(game, target, {source}).f0;
    const float current = answer_2;
    const float answer_3 = func_088D2DE0(game, previous - current);
    const float distance = answer_3;
    self->f140 = distance;
    if (distance < 0.0f) self->f140 = -distance;
    self->f144 = current;
    state = func_088FE518(game, pointer_cast<Object_088FE518>(self->fC));
    const float answer_4 = func_088FB100(game, state, 0u, first->fC, self->f158);
    const float height = answer_4;
    self->f154 = height;
    if (height < 0.0f) self->f154 = kept_f22;
    answer_5 = first->fC;
    self->f158 = answer_5;
}

} // namespace gt::game
