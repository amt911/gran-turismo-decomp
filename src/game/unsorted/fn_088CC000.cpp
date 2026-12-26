// Functions from 088CC000 on, in address order.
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
GT_FUNCTION(0x088CC114u, func_088CC114, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x210u);
    const u32 place = func_08AF26F0(game, a1);
    put_float(game, frame.at(0x40u), float_at(game, place));
    put_float(game, frame.at(0x44u), float_at(game, place + 4u));
    put_float(game, frame.at(0x48u), float_at(game, place + 8u));
    put_float(game, frame.at(0x4Cu), 1.0f);
    if (u8_at(game, self + 0x28u) == 0u) {
        return 0u;
    }
    if (static_cast<s32>(word(game, self + 0x2Cu)) < 0) {
        return 0xFFFFFFFFu;
    }
    if (word(game, self + 0x30u) == 0xFFFFFFFFu) {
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
    const u32 head = self + 0xB50u;
    func_08B570FC(game);
    func_08B54FB8(game, 2u);
    const u32 buffer = func_08B550E0(game, 0x880u);
    func_08B56A00(game, 0u);
    const float colour_end = std::bit_cast<float>(0x3E000000u);
    const float colour_mid = std::bit_cast<float>(0x3EBC0000u);
    const float colour_high = std::bit_cast<float>(0x3F7F0000u);
    const auto copy_vec3 = [&](u32 destination, u32 source) {
        put(game, destination, word(game, source));
        put(game, destination + 4u, word(game, source + 4u));
        put(game, destination + 8u, word(game, source + 8u));
    };
    u32 written = 0u;
    for (u32 step = 0u; step < 0x22u; ++step) {
        const u32 base = word(game, head) + step;
        const u32 index = static_cast<s32>(base) < 0x24 ? base : base - 0x24u;
        const u32 after = index + 1u;
        const u32 next = static_cast<s32>(after) < 0x24 ? after : after - 0x24u;
        const u32 current = self + 0x640u + index * 36u;
        const u32 following = self + 0x640u + next * 36u;
        copy_vec3(frame.at(0x148u), current);
        copy_vec3(frame.at(0x148u) + 0xCu, current + 0xCu);
        const float current_mid = float_at(game, current + 0x1Cu);  // f21
        put_float(game, frame.at(0x160u), float_at(game, current + 0x18u));
        put_float(game, frame.at(0x164u), current_mid);
        put_float(game, frame.at(0x168u), float_at(game, current + 0x20u));
        copy_vec3(frame.at(0x124u), following);
        copy_vec3(frame.at(0x124u) + 0xCu, following + 0xCu);
        const float following_mid = float_at(game, following + 0x1Cu);  // f22
        put_float(game, frame.at(0x13Cu), float_at(game, following + 0x18u));
        put_float(game, frame.at(0x140u), following_mid);
        put_float(game, frame.at(0x144u), float_at(game, following + 0x20u));
        copy_vec3(frame.at(0x100u), current);
        copy_vec3(frame.at(0x100u) + 0xCu, current + 0xCu);
        put_float(game, frame.at(0x118u), float_at(game, current + 0x18u));
        put_float(game, frame.at(0x11Cu), current_mid);
        put_float(game, frame.at(0x120u), float_at(game, current + 0x20u));
        const float current_high = float_at(game, current + 0x20u);  // f20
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
        put_float(game, frame.at(0xF4u), float_at(game, current + 0x18u));
        put_float(game, frame.at(0xF8u), current_mid);
        put_float(game, frame.at(0xFCu), current_high);
        func_088CB910(game, self, frame.at(0xDCu), frame.at(0x16Cu));
        copy_vec3(frame.at(0xB8u), current);
        copy_vec3(frame.at(0xB8u) + 0xCu, current + 0xCu);
        put_float(game, frame.at(0xD0u), float_at(game, current + 0x18u));
        put_float(game, frame.at(0xD4u), current_mid);
        put_float(game, frame.at(0xD8u), current_high);
        func_088CB910(game, self, frame.at(0xC4u), frame.at(0x17Cu));
        copy_vec3(frame.at(0x94u), following);
        copy_vec3(frame.at(0x94u) + 0xCu, following + 0xCu);
        put_float(game, frame.at(0xACu), float_at(game, following + 0x18u));
        put_float(game, frame.at(0xB0u), following_mid);
        put_float(game, frame.at(0xB4u), float_at(game, following + 0x20u));
        func_088CB910(game, self, frame.at(0x94u), frame.at(0x18Cu));
        copy_vec3(frame.at(0x70u), following);
        copy_vec3(frame.at(0x70u) + 0xCu, following + 0xCu);
        put_float(game, frame.at(0x88u), float_at(game, following + 0x18u));
        put_float(game, frame.at(0x8Cu), following_mid);
        put_float(game, frame.at(0x90u), float_at(game, following + 0x20u));
        func_088CB910(game, self, frame.at(0x7Cu), frame.at(0x19Cu));
        // 0x088CC058 extends each pick along the stroke and 0x08B5A7F0 normalises it; the first two records take the
        // current colour, the last two the following one.
        u32 quad = frame.at(0x16Cu);
        for (u32 part = 0u; part < 4u; ++part, quad += 0x10u) {
            func_088CC058(game, self, frame.at(0x40u), quad);
            func_08B5A7F0(game, quad, quad);
            const u32 record = buffer + written * 16u;
            put(game, record, part < 2u ? first_colour : second_colour);
            put_float(game, record + 4u, float_at(game, quad));
            put_float(game, record + 8u, float_at(game, quad + 4u));
            put_float(game, record + 0xCu, float_at(game, quad + 8u));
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
GT_FUNCTION(0x088CC7B0u, func_088CC7B0, Word, (Game &game, u32 self, u32 x)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    if ((result = func_088CB430(game, self, 0u)) == 0u) return result;
    for (u32 i = 0; i < 4u; ++i) {
        const u32 entry = func_088CB360(game, i);
        result = func_088CC114(game, entry, x);
    }
    return result;
}

// func_088CC828(this, source, a, b): the four lights (func_088CB360(i)) are enabled (+0x28) when a is not
// off (virtual +0x44), b's flags (virtual +0x5C) have 0x400 without 0x1000 and b's id (virtual +0x64)
// matches the light's +0x2C; then +0x10 = source's +0x1C and the shared light table (a static, vtable
// 0x08CC3508) is uploaded (func_08AF1DC8).
GT_FUNCTION(0x088CC828u, func_088CC828, Void, (Game &game, u32 self, u32 source, u32 a, u32 b)) {
    constexpr u32 kGuard = 0x08CE9B90u, kTable = 0x08CE9BB8u;
    put(game, self + 16u, word(game, source + 28u));
    {
        Frame frame(game, 0x20u);
        const auto method = [&](u32 object, u32 offset) { return word(game, word(game, object) + offset); };
        for (u32 i = 0u; i < 4u; ++i) {
            u32 on = (call_pointer(game, method(a, 68u), {a}).v0 ^ 1u) & 0xFFu;
            if ((call_pointer(game, method(b, 92u), {b}).v0 & 1024u) == 0u) on = 0u;
            if ((call_pointer(game, method(b, 92u), {b}).v0 & 4096u) != 0u) on = 0u;
            const u32 id = call_pointer(game, method(b, 100u), {b}).v0;
            const u32 light = func_088CB360(game, i);
            if ((id ^ word(game, light + 44u)) != 0u) on = 0u;
            put8(game, light + 40u, static_cast<u8>(static_cast<u8>(on)));
        }
        if (u8_at(game, kGuard) == 0u && static_cast<u32>(func_08B6441C(game, kGuard)) != 0u) {
            put(game, kTable, 0x08CC3508u);
            (void)func_08B64494(game, kGuard);
            (void)func_08B77B1C(game, 0x088CC970u);
        }
    }
    func_08AF1DC8(game, word(game, source + 4u), kTable, 1u);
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
GT_FUNCTION(0x088CC988u, func_088CC988, DoubleWord, (Game &game, u32 obj, u32 md, u32 dsc, u32 ix, u32 tg1, u32 tg2, u32 adj, float scl, float hgt)) {
    Frame frame(game, 0xF0u);
    SavedAndReloaded saved(game, frame, {{16u, 0xA0u}, {17u, 0xA4u}, {18u, 0xA8u}, {19u, 0xACu}, {20u, 0xB0u},
                                          {21u, 0xB4u}, {22u, 0xB8u}, {23u, 0xBCu}, {30u, 0xC0u}, {31u, 0xC4u}});
    save_floats(game, frame, 0xD0u, 6u);
    auto &context = (&game)->ctx;
    const u32 unit = frame.at(0x0u);
    const u32 matrix = frame.at(0x10u);
    const u32 request = frame.at(0x48u);
    const float raised = hgt + 1.0f;
    const u32 state = word(game, obj + 0x63Cu);
    put_float(game, request + 0x10u, scl);
    put(game, request + 0xCu, dsc);
    put(game, request + 0x8u, md);
    put(game, request, 3u);
    put(game, request + 0x4u, md == 4u ? 2u : 0u);
    put(game, request + 0x14u, 0u);
    const u32 inner = call_virtual(game, state, 0x1Cu, {state}).v0;
    call_virtual(game, inner, 0x8u, {inner, word(game, obj + 0x63Cu), request});
    const float mirrored = -float_at(game, request + 0x2Cu);
    const float across = float_at(game, request + 0x28u);
    const float upward = float_at(game, request + 0x30u);
    func_089545BC(game, matrix);
    const u32 offset = ix * 40u;
    const u32 entry = obj + offset + 0x30u;
    const u32 record = obj + offset;
    const u32 position = entry + 0x8u;
    const u32 direction = entry + 0x14u;
    put8(game, frame.at(0x3Cu), 1u);
    put_float(game, matrix + 0x4u, raised);
    put_float(game, matrix, across);
    put_float(game, matrix + 0x8u, mirrored);
    put_float(game, position, across);
    put_float(game, position + 0x8u, mirrored);
    put_float(game, record + 0x58u, scl);
    put(game, frame.at(0x40u), tg1);
    put(game, frame.at(0x44u), tg2);
    if (adj != 0u) call_virtual(game, adj, 0x18u, {adj, matrix});
    if (u8_at(game, frame.at(0x3Cu)) != 0u) {
        put_float(game, position + 0x4u, upward);
        put(game, record + 0x50u, tg1);
        put(game, record + 0x54u, tg2);
        put(game, direction, 0u);
        put_float(game, direction + 0x4u, 1.0f);
        put(game, direction + 0x8u, 0u);
    } else {
        put_float(game, position + 0x4u, float_at(game, matrix + 0xCu));
        tg1 = word(game, frame.at(0x40u));
        tg2 = word(game, frame.at(0x44u));
        const float y = float_at(game, frame.at(0x2Cu));
        const float z = float_at(game, frame.at(0x30u));
        const float x = float_at(game, frame.at(0x28u));
        put(game, record + 0x50u, tg1);
        put(game, record + 0x54u, tg2);
        put_float(game, direction, x);
        put_float(game, direction + 0x4u, y);
        put_float(game, direction + 0x8u, z);
        const float squared = func_08B4A720(game, direction);
        func_08B4A5E8(game, direction, 1.0f / std::sqrt(squared));
    }
    put_float(game, unit, float_at(game, direction));
    put_float(game, unit + 0x4u, float_at(game, direction + 0x4u));
    put_float(game, unit + 0x8u, float_at(game, direction + 0x8u));
    func_08B4A5E8(game, unit, float_of(0x3D23D70Au));
    func_08B4AA34(game, position, position, unit);
    for (unsigned n = 0u; n < 6u; ++n) context.fpr[20u + n] = float_at(game, frame.at(0xD0u + 4u * n));
    return pair(tg1, tg2);
}

// Stepped setup of self: two virtual calls on object (slots 0x18, 0x1C) give a source and a target; 36 steps of the source's
// base value, wrapped into [0, period), go through 0x088CC988 (option is its seventh argument).
GT_FUNCTION(0x088CCBCCu, func_088CCBCC, Void, (Game &game, u32 self, u32 object, u32 option)) {
    Frame frame(game, 0x40u);
    const u32 context = word(game, self + 0x2Cu);
    const u32 source = call_virtual(game, object, 0x18u, {object, context}).v0;
    const u32 context_again = word(game, self + 0x2Cu);
    const GuestResult target_result = call_virtual(game, object, 0x1Cu, {object, context_again});
    const u32 target = target_result.v0;
    if (target == 0u || source == 0u) return;
    // The next virtual calls do not set a1: each callee sees what the previous one left there.
    const u32 stepper = word(game, self + 0x63Cu);
    const GuestResult period_result = call_virtual(game, stepper, 0x14u, {stepper, target_result.a1});
    const float period = period_result.f0;
    const GuestResult base_result = call_virtual(game, source, 0x50u, {source, period_result.a1});
    const float base = base_result.f0;
    const float scale = float_at(game, self + 0x608u);
    put(game, self + 0x5D8u, 0x23u);
    put(game, self + 0x5DCu, 0u);
    put_float(game, self + 0x5E0u, base + psp_mul(scale, 35.0f));
    put_float(game, self + 0x5E4u, base + psp_mul(scale, -0.0f));
    put_float(game, self + 0x5E8u, base);
    // f0 still holds the 35.0 of the multiplication: a period getter that writes nothing hands it back.
    float_before(game, 35.0f);
    func_088CBEB0(game, self);
    put(game, self + 0x5F8u, 0u);
    put(game, self + 0x5FCu, 0u);
    call_virtual(game, target, 0x10u, {target, frame.at(0u)});
    float value = base - psp_mul(float_at(game, self + 0x608u), 0.0f);
    float element = float_at(game, frame.at(4u));
    while (period <= value) value = value - period;
    while (value < 0.0f) value = value + period;
    u32 mode = word(game, self + 0x30u);
    float_before(game, 0.0f);  // f0 at the call, as the wrap above leaves it
    const u64 first = func_088CC988(game, self, mode, 0u, 0u, word(game, self + 0x5F8u), word(game, self + 0x5FCu), option, value, element);
    element = float_at(game, self + 0x3Cu);
    put(game, self + 0x5F8u, static_cast<u32>(first));
    put(game, self + 0x5FCu, static_cast<u32>(first >> 32));
    put(game, self + 0x5F0u, 0u);
    put(game, self + 0x5F4u, 0u);
    u32 cursor = self + 0x64u;
    for (u32 index = 1u; index != 0x24u; ++index) {
        const float offset = psp_mul(float_at(game, self + 0x608u), static_cast<float>(signed_of(index)));
        value = base + offset;
        while (period <= value) value = value - period;
        // f0 at the call: the offset, or the 0.0 the test for a negative value loaded.
        float_before(game, value < 0.0f ? 0.0f : offset);
        while (value < 0.0f) value = value + period;
        mode = word(game, self + 0x30u);
        const u64 stepped =
            func_088CC988(game, self, mode, 0u, index, word(game, self + 0x5F0u), word(game, self + 0x5F4u), option, value, element);
        put(game, self + 0x5F0u, static_cast<u32>(stepped));
        put(game, self + 0x5F4u, static_cast<u32>(stepped >> 32));
        element = float_at(game, cursor);
        cursor += 0x28u;
    }
    put8(game, self + 0x635u, 1u);
}

// 0x088CD2FC (a0 = object, a1 = index): builds the normal/tangent frame of element `index` (stride 40 at +0x30) from its own
// floats and the next element's (index+1, or index-35 when that reaches 0x24), normalises both, and writes three vectors at
// +0x640, +0x64C and +0x658 of the 36-byte slot. The 0x46 element takes the other operand order. v0 = object + index * 40.
// Fix over the old draft: the element floats are +8 / +0xC / +0x10 (the old draft read +0x14 / +0x18).
GT_FUNCTION(0x088CD2FCu, func_088CD2FC, Void, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0xD0u);
    const u32 s7 = index << 3;
    const u32 s6 = index << 5;
    const u32 element = object + (s7 + s6 + 0x30u);
    const u32 limit = (signed_of(index + 1u) < 0x24) ? (index + 1u) : (index - 0x23u);
    const u32 next = object + (limit * 40u + 0x30u);
    const float one = 1.0f;

    const float f7 = float_at(game, element + 8u);
    const float f6 = float_at(game, element + 0xCu);
    const float f5 = float_at(game, element + 0x10u);
    const float f4 = float_at(game, next + 8u);
    const float f3 = float_at(game, next + 0xCu);
    const float f2 = float_at(game, next + 0x10u);
    put_float(game, frame.at(0x48u), f7);
    put_float(game, frame.at(0x4Cu), f6);
    put_float(game, frame.at(0x50u), f5);
    put_float(game, frame.at(0x54u), f4);
    put_float(game, frame.at(0x58u), f3);
    put_float(game, frame.at(0x5Cu), f2);
    put_float(game, frame.at(0x60u), float_at(game, next + 0x14u));
    put_float(game, frame.at(0x64u), float_at(game, next + 0x18u));
    put_float(game, frame.at(0x68u), float_at(game, next + 0x1Cu));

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
    const u32 out0 = object + (slot + 0x640u);
    const u32 out1 = object + (slot + 0x64Cu);

    const float third_length = std::sqrt(func_08B4A720(game, frame.at(0x6Cu)));
    func_08B4A5E8(game, frame.at(0x6Cu), one / third_length);
    put_float(game, frame.at(0x18u), float_at(game, frame.at(0x6Cu)));
    put_float(game, frame.at(0x1Cu), float_at(game, frame.at(0x70u)));
    put_float(game, frame.at(0x20u), float_at(game, frame.at(0x74u)));
    func_08B4A5E8(game, frame.at(0x18u), float_at(game, object + 0x604u));

    put_float(game, frame.at(0x24u), float_at(game, frame.at(0x48u)));
    put_float(game, frame.at(0x28u), float_at(game, frame.at(0x4Cu)));
    put_float(game, frame.at(0x2Cu), float_at(game, frame.at(0x50u)));
    func_08B4AA68(game, frame.at(0x24u), frame.at(0x24u), frame.at(0x18u));
    put_float(game, out0 + 4u, float_at(game, frame.at(0x28u)));
    put_float(game, out0 + 0u, float_at(game, frame.at(0x24u)));
    put_float(game, out0 + 8u, float_at(game, frame.at(0x2Cu)));

    put_float(game, frame.at(0x00u), float_at(game, frame.at(0x6Cu)));
    put_float(game, frame.at(0x04u), float_at(game, frame.at(0x70u)));
    put_float(game, frame.at(0x08u), float_at(game, frame.at(0x74u)));
    func_08B4A5E8(game, frame.at(0x00u), float_at(game, object + 0x604u));

    put_float(game, frame.at(0x0Cu), float_at(game, frame.at(0x48u)));
    put_float(game, frame.at(0x10u), float_at(game, frame.at(0x4Cu)));
    put_float(game, frame.at(0x14u), float_at(game, frame.at(0x50u)));
    func_08B4AA34(game, frame.at(0x0Cu), frame.at(0x0Cu), frame.at(0x00u));
    put_float(game, out1 + 4u, float_at(game, frame.at(0x10u)));
    put_float(game, out1 + 0u, float_at(game, frame.at(0x0Cu)));
    put_float(game, out1 + 8u, float_at(game, frame.at(0x14u)));
    put_float(game, object + slot + 0x658u, float_at(game, object + index * 40u + 0x58u));
}

GT_FUNCTION(0x088CD5DCu, func_088CD5DC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    for (u32 index = 0u; index != 0x24u; ++index) func_088CD2FC(game, self, index);
}

// func_088CD6D8(_, object, x): func_088CD62C(func_088CB360(i), x, the float at +0x20 of object) for i 0..3.
GT_FUNCTION(0x088CD6D8u, func_088CD6D8, Void, (Game &game, u32, u32 object, u32 x)) {
    Frame frame(game, 0x20u);
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 entry = func_088CB360(game, i);
        func_088CD62C(game, entry);
    }
}

// func_088CDC48(this, object): func_088CDE3C(this, object); this[0x11] = slot 0x48 of `object` (float); bits 0-3 of this[0x12] = the answers of slots 0x24, 0x28, 0x30, 0x34 (each inserted with
// `ins`, the word reloaded and stored after every call). v0 = the last answer.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x088CDC48u, func_088CDC48, Void, (Game &game, u32 self, u32 object)) {
    Frame frame(game, 0x10u);
    func_088CDE3C(game, self, object);
    GuestResult result = call_pointer(game, word(game, word(game, object) + 0x48u), {object});
    put_float(game, self + 0x44u, result.f0);
    result = call_pointer(game, word(game, word(game, object) + 0x24u), {object});
    put(game, self + 0x48u, (word(game, self + 0x48u) & ~1u) | (result.v0 & 1u));
    unsigned bit = 1u;
    for (const u32 slot : {0x28u, 0x30u, 0x34u}) {
        const u32 vtable = word(game, object);
        const u32 answer = call_pointer(game, word(game, vtable + slot), {object, vtable}).v0;
        const u32 current = word(game, self + 0x48u);
        const u32 value = (current & ~(1u << bit)) | ((answer & 1u) << bit);
        put(game, self + 0x48u, value);
        ++bit;
    }
}

// func_088CDCFC(this, other): func_088CDE3C(this, other), then three values read from `other` through its vtable: this[0x44] = (byte) slot 0x24, this[0x48] =
// slot 0x28 (a float), this[0x4C] = slot 0x2C, this[0x50] = slot 0x30. v0 / v1 / f0 are the last call's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x088CDCFCu, func_088CDCFC, Void, (Game &game, u32 self, u32 other)) {
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        func_088CDE3C(game, self, other);
        u32 slot = word(game, word(game, other) + 0x24u);
        result = call_pointer(game, slot, {other});
        put8(game, self + 0x44u, static_cast<u8>(result.v0));
        slot = word(game, word(game, other) + 0x28u);
        low_word_before(game, word(game, other));
        result = call_address(game, slot, {other});
        put(game, self + 0x48u, std::bit_cast<u32>(result.f0));
        slot = word(game, word(game, other) + 0x2Cu);
        low_word_before(game, word(game, other));
        result = call_address(game, slot, {other});
        put(game, self + 0x4Cu, std::bit_cast<u32>(result.f0));
        slot = word(game, word(game, other) + 0x30u);
        low_word_before(game, word(game, other));
        result = call_address(game, slot, {other});
        put(game, self + 0x50u, std::bit_cast<u32>(result.f0));
    }
}

// func_088CDD7C(this, object): this[0] = slot 8, this[1] = slot 0x10, this[2] = slot 0x14, this[3] = slot 0xC, this[4] = slot 0x1C of `object` (floats, in f0); slot 0x18 fills this + 0x14 (a1 = this + 0x14),
// and the byte at this + 0x20 = slot 0x20. v0 = the last answer (a byte).
// Branches: none, the function is straight-line.
GT_FUNCTION(0x088CDD7Cu, func_088CDD7C, Void, (Game &game, u32 self, u32 object)) {
    Frame frame(game, 0x10u);
    GuestResult result = call_pointer(game, word(game, word(game, object) + 8u), {object});
    put_float(game, self, result.f0);
    result = call_slot(game, object, 0x10u, {object});
    put_float(game, self + 4u, result.f0);
    result = call_slot(game, object, 0x14u, {object});
    put_float(game, self + 8u, result.f0);
    result = call_slot(game, object, 0xCu, {object});
    put_float(game, self + 0xCu, result.f0);
    result = call_slot(game, object, 0x1Cu, {object});
    put_float(game, self + 0x10u, result.f0);
    call_slot(game, object, 0x18u, {object, self + 0x14u});
    const u32 vtable = word(game, object);
    const u32 value = call_pointer(game, word(game, vtable + 0x20u), {object, vtable}).v0;
    put8(game, self + 0x20u, static_cast<u8>(value));
}

GT_FUNCTION(0x088CDE34u, func_088CDE34, Void, (Game &)) {
}

// 0x088CDE3C (a0 = an object, a1 = another one; v0 = the last virtual's answer): calls the virtual at +0x14 of a1 with
// (a1, a0), then the ones at +0x10, +0x18, +0x1C and +0x20 of a1 with a0 and the out-params at +0x10, +0x1C, +0x28 and
// +0x34; a zero answer from the last clears the 16 bytes at +0x34.
GT_FUNCTION(0x088CDE3Cu, func_088CDE3C, Void, (Game &game, u32 self, u32 object)) {
    Frame frame(game, 0x10u);
    call_pointer(game, word(game, word(game, object) + 0x14u), {object, self});
    const u32 table = word(game, object);  // the compiler leaves the table pointer in a2 for the rest
    call_pointer(game, word(game, table + 0x10u), {object, self + 0x10u, table});
    call_pointer(game, word(game, word(game, object) + 0x18u), {object, self + 0x1Cu, table});
    call_pointer(game, word(game, word(game, object) + 0x1Cu), {object, self + 0x28u, table});
    if (call_pointer(game, word(game, word(game, object) + 0x20u), {object, self + 0x34u, table}).v0 == 0u) {
        const u32 state = self + 0x34u;
        put(game, state, 0u);
        put(game, state + 0xCu, 0u);
        put(game, state + 4u, 0u);
        put(game, state + 8u, 0u);
    }
}

// Initialises the transform: zero vectors with a w of 1 in the first and last.
GT_FUNCTION(0x088CDEF0u, func_088CDEF0, Void, (Game &game, u32 self)) {
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put_float(game, self + 0xCu, 1.0f);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x20u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x34u, 0u);
    put_float(game, self + 0x38u, 1.0f);
    put(game, self + 0x40u, 0u);
    put(game, self + 0x3Cu, 0u);
}

// Signed byte +1 of the object at +4, or -1 without one.
GT_FUNCTION(0x088CDF50u, func_088CDF50, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    s32 value = -1;
    if (object != 0u) value = s8_at(game, object + 0x1u);
    return static_cast<u32>(value);
}

// Whether the object at +4 exists and has bit 0 of its first word set.
GT_FUNCTION(0x088CDF68u, func_088CDF68, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 result = 0u;
    if (object != 0u && (word(game, object) & 0x1u) != 0u) result = 1u;
    return result;
}

// Whether the attached record exists and has flag 0x2 set.
GT_FUNCTION(0x088CDF90u, func_088CDF90, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x0u) & 0x2u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x4 set.
GT_FUNCTION(0x088CDFB8u, func_088CDFB8, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x0u) & 0x4u) != 0u ? 1u : 0u;
    return result;
}

// func_088CDF50 with other constants:
GT_FUNCTION(0x088CDFE0u, func_088CDFE0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    s32 value = -1;
    if (object != 0u) value = s8_at(game, object + 0x2u);
    return static_cast<u32>(value);
}

// Signed halfword +4 of the object at +4, or 0 without one.
GT_FUNCTION(0x088CDFF8u, func_088CDFF8, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    s32 value = 0;
    if (object != 0u) value = s16_at(game, object + 0x4u);
    return static_cast<u32>(value);
}

GT_FUNCTION(0x088CE010u, func_088CE010, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return object == 0u ? 0u : word(game, object + 0x8u);
}

GT_FUNCTION(0x088CE028u, func_088CE028, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return object == 0u ? 0u : word(game, object + 0xCu);
}

GT_FUNCTION(0x088CE040u, func_088CE040, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return object == 0u ? 0u : word(game, object + 0x10u);
}

GT_FUNCTION(0x088CE058u, func_088CE058, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return object == 0u ? 0u : word(game, object + 0x14u);
}

GT_FUNCTION(0x088CE070u, func_088CE070, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return object == 0u ? 0u : word(game, object + 0x18u);
}

// Element `a1` of the table at +4 (field 0x1C), or 0 without a table.
GT_FUNCTION(0x088CE088u, func_088CE088, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 table = word(game, a0 + 0x4u);
    const u32 entry = a1 * 4u + table;
    const u32 value = table != 0u ? word(game, entry + 0x1Cu) : 0u;
    return value;
}

// func_088CE088 with other constants:
GT_FUNCTION(0x088CE0A8u, func_088CE0A8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 table = word(game, a0 + 0x4u);
    const u32 entry = a1 * 4u + table;
    const u32 value = table != 0u ? word(game, entry + 0x5Cu) : 0u;
    return value;
}

// Whether the attached record exists and has flag 0x8 set.
GT_FUNCTION(0x088CE0C8u, func_088CE0C8, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x0u) & 0x8u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x10 set.
GT_FUNCTION(0x088CE0F0u, func_088CE0F0, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x0u) & 0x10u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x20 set.
GT_FUNCTION(0x088CE118u, func_088CE118, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x0u) & 0x20u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x40 set.
GT_FUNCTION(0x088CE140u, func_088CE140, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x0u) & 0x40u) != 0u ? 1u : 0u;
    return result;
}

// Whether the attached record exists and has flag 0x80 set.
GT_FUNCTION(0x088CE168u, func_088CE168, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x0u) & 0x80u) != 0u ? 1u : 0u;
    return result;
}

// Float +0x9C of the object at +4, or 0 without one.
GT_FUNCTION(0x088CE190u, func_088CE190, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    float value = 0.0f;
    if (object != 0u) value = float_at(game, object + 0x9Cu);
    return value;
}

// func_088CDF68 with other constants:
GT_FUNCTION(0x088CE1A8u, func_088CE1A8, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 result = 0u;
    if (object != 0u && (word(game, object + 0xA0u) & 0x1u) != 0u) result = 1u;
    return result;
}

GT_FUNCTION(0x088CE1D0u, func_088CE1D0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    s32 value = -1;
    if (object != 0u) value = s8_at(game, object + 0xA1u);
    return static_cast<u32>(value);
}

// Whether the object at +4 has bit 16 of its flags (+0xA0) set.
GT_FUNCTION(0x088CE1E8u, func_088CE1E8, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(game, object + 0xA0u) & 0x10000u) != 0u) set = 1u;
    return set;
}

// func_088CE1E8 with other constants:
GT_FUNCTION(0x088CE214u, func_088CE214, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(game, object + 0xA0u) & 0x20000u) != 0u) set = 1u;
    return set;
}

// func_088A1420 with other constants:
GT_FUNCTION(0x088CE240u, func_088CE240, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return object != 0u ? u8_at(game, object + 0x24u) : 0u;
}

GT_FUNCTION(0x088CE258u, func_088CE258, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return object != 0u ? u8_at(game, object + 0x25u) : 0u;
}

GT_FUNCTION(0x088CE270u, func_088CE270, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return object != 0u ? u8_at(game, object + 0x26u) : 0u;
}

GT_FUNCTION(0x088CE288u, func_088CE288, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return object != 0u ? u8_at(game, object + 0x27u) : 0u;
}

// The 64-bit value behind the pointer at +4, or 0.
GT_FUNCTION(0x088CE2A0u, func_088CE2A0, DoubleWord, (Game &game, u32 a0)) {
    u64 result = 0u;
    const u32 pointer = word(game, a0 + 0x4u);
    result = pair(0u, 0u);
    if (pointer != 0u) {
        return pair(word(game, pointer), word(game, pointer + 0x4u));
    }
    return result;
}

GT_FUNCTION(0x088CE2C0u, func_088CE2C0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return object != 0u ? u8_at(game, object + 0x34u) : 0u;
}

GT_FUNCTION(0x088CE2D8u, func_088CE2D8, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(game, object + 0x34u) & 0x10000u) != 0u) set = 1u;
    return set;
}

GT_FUNCTION(0x088CE304u, func_088CE304, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(game, object + 0x34u) & 0x20000u) != 0u) set = 1u;
    return set;
}

// Five-bit field (bits 8-12) of the object at +4, or 0 without one.
GT_FUNCTION(0x088CE330u, func_088CE330, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 field = 0u;
    if (object != 0u) field = (word(game, object + 0x34u) >> 8) & 0x1Fu;
    return field;
}

// Whether the attached record exists and has flag 0x2000 set.
GT_FUNCTION(0x088CE34Cu, func_088CE34C, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x34u) & 0x2000u) != 0u ? 1u : 0u;
    return result;
}

// Signed halfword of the record, 0 without one.
GT_FUNCTION(0x088CE374u, func_088CE374, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(s16_at(game, record + 0x28u));
    return value;
}

// Signed halfword of the record, 0 without one.
GT_FUNCTION(0x088CE38Cu, func_088CE38C, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(s16_at(game, record + 0x2Au));
    return value;
}

// Whether the attached record exists and has flag 0x4000 set.
GT_FUNCTION(0x088CE3A4u, func_088CE3A4, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x34u) & 0x4000u) != 0u ? 1u : 0u;
    return result;
}

// Signed halfword of the record, 0 without one.
GT_FUNCTION(0x088CE3ECu, func_088CE3EC, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    u32 value = 0u;
    if (record != 0u) value = static_cast<u32>(s16_at(game, record + 0x2Cu));
    return value;
}

GT_FUNCTION(0x088CE404u, func_088CE404, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return object == 0u ? 0u : word(game, object + 0x18u);
}

GT_FUNCTION(0x088CE41Cu, func_088CE41C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(game, object + 0x34u) & 0x40000u) != 0u) set = 1u;
    return set;
}

// Whether the attached record exists and has flag 0x8000 set.
GT_FUNCTION(0x088CE448u, func_088CE448, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    const u32 result = record != 0u && (word(game, record + 0x34u) & 0x8000u) != 0u ? 1u : 0u;
    return result;
}

GT_FUNCTION(0x088CE470u, func_088CE470, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(game, object + 0x34u) & 0x80000u) != 0u) set = 1u;
    return set;
}

// Word of the record, -1 without one.
GT_FUNCTION(0x088CE49Cu, func_088CE49C, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    return record != 0u ? word(game, record + 0x30u) : 0xFFFFFFFFu;
}

GT_FUNCTION(0x088CE4B4u, func_088CE4B4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(game, object + 0x34u) & 0x100000u) != 0u) set = 1u;
    return set;
}

GT_FUNCTION(0x088CE4E0u, func_088CE4E0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 set = 0u;
    if (object != 0u && (word(game, object + 0x34u) & 0x200000u) != 0u) set = 1u;
    return set;
}

// Word of the record, -1 without one.
GT_FUNCTION(0x088CE52Cu, func_088CE52C, Word, (Game &game, u32 a0)) {
    const u32 record = word(game, a0 + 0x4u);
    return record != 0u ? word(game, record + 0x3Cu) : 0xFFFFFFFFu;
}

// Start value of the record at +4 less its rate (+0xC) over 60, times the time at +0xC.
GT_FUNCTION(0x088CE56Cu, func_088CE56C, Float, (Game &game, u32 self)) {
    const u32 record = word(game, self + 0x4u);
    const float time = float_at(game, self + 0xCu);
    const float scaled = hot::psp_mul(float_at(game, record + 0xCu), std::bit_cast<float>(0xBC888889u));
    return float_at(game, record) + hot::psp_mul(scaled, time);
}

GT_FUNCTION(0x088CE598u, func_088CE598, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x4u);
    const u32 right = word(game, self + 0x8u);
    const float rightWeight = float_at(game, self + 0x10u);
    const float leftValue = float_at(game, left + 0xCu);
    const float rightValue = float_at(game, right + 0xCu);
    const float leftWeight = float_at(game, self + 0xCu);
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE5C0u, func_088CE5C0, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x4u);
    const u32 right = word(game, self + 0x8u);
    const float rightWeight = float_at(game, self + 0x10u);
    const float leftValue = float_at(game, left + 0x4u);
    const float rightValue = float_at(game, right + 0x4u);
    const float leftWeight = float_at(game, self + 0xCu);
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE5E8u, func_088CE5E8, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x4u);
    const u32 right = word(game, self + 0x8u);
    const float rightWeight = float_at(game, self + 0x10u);
    const float leftValue = float_at(game, left + 0x8u);
    const float rightValue = float_at(game, right + 0x8u);
    const float leftWeight = float_at(game, self + 0xCu);
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE610u, func_088CE610, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x4u);
    const u32 right = word(game, self + 0x8u);
    const float rightWeight = float_at(game, self + 0x10u);
    const float leftValue = float_at(game, left + 0x10u);
    const float rightValue = float_at(game, right + 0x10u);
    const float leftWeight = float_at(game, self + 0xCu);
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088CE638u, func_088CE638, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 8u);
    return u8_at(game, inner + 32u);
}

GT_FUNCTION(0x088CE714u, func_088CE714, Word, (Game &game, u32 self)) {
    return func_088D9F80(game, word(game, self + 0x00000004u));
}

GT_FUNCTION(0x088CE71Cu, func_088CE71C, Word, (Game &game, u32 self)) {
    return func_088DA168(game, word(game, self + 0x00000004u));
}

GT_FUNCTION(0x088CE724u, func_088CE724, Word, (Game &game, u32 self)) {
    return func_088DA160(game, word(game, self + 0x00000004u));
}

GT_FUNCTION(0x088CE72Cu, func_088CE72C, Word, (Game &game, u32 self, u32 a1)) {
    return func_088DB758(game, word(game, self + 0x00000004u), a1);
}

// Looks the object up and forwards to its vtable slot 8.
GT_FUNCTION(0x088CE734u, func_088CE734, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 found = 0u;
    {
        Frame frame(game, 0x10u);
        found = (result = func_088DCD90(game, word(game, a0 + 0x4u), a1));
    }
    if (found == 0u) return result;
    const u32 table = word(game, found);
    const u32 method = word(game, table + 0x8u);
    low_word_before(game, method);
    return call_pointer(game, method, {found}).v0;
}

GT_FUNCTION(0x088CE7F0u, func_088CE7F0, Word, (Game &game, u32 self)) {
    return func_088DB7D8(game, word(game, self + 0x00000004u));
}

GT_FUNCTION(0x088CE7F8u, func_088CE7F8, Word, (Game &game, u32 self)) {
    return func_088DA660(game, word(game, self + 0x00000004u));
}

GT_FUNCTION(0x088CE800u, func_088CE800, Word, (Game &game, u32 self)) {
    return func_088DA680(game, word(game, self + 0x00000004u));
}

GT_FUNCTION(0x088CE808u, func_088CE808, Word, (Game &game, u32 self)) {
    return func_088DA6A0(game);
}

GT_FUNCTION(0x088CE820u, func_088CE820, Word, (Game &game, u32 self)) {
    return func_088DA880(game, word(game, self + 0x00000004u));
}

// Calls the routine on the object at +0x5C8 of the one at +4.
GT_FUNCTION(0x088CE828u, func_088CE828, Word, (Game &game, u32 a0)) {
    const Frame frame(game, 0x10u);
    const u32 owner = word(game, a0 + 4u);
    return func_08917888(game, word(game, owner + 0x5C8u));
}

// func_088CE848(this) -> race_parameter::online_on(&this->ptr4->member4).
GT_FUNCTION(0x088CE848u, func_088CE848, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return RaceParameter_online_on(game, word(game, a0 + 0x4u) + 0x4u);
}

GT_FUNCTION(0x088CE868u, func_088CE868, DoubleWord, (Game &game, u32 self)) {
    return func_088DB018(game, word(game, self + 0x00000004u));
}

// Asks the object (vtable slot 0x44) for a value and hands it to the target object at +4.
GT_FUNCTION(0x088CE870u, func_088CE870, Word, (Game &game, u32 self)) {
    u32 target_object = 0u;
    u32 value = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 table = word(game, self);
        const u32 method = word(game, table + 0x44u);
        target_object = word(game, self + 0x4u);
        value = call_pointer(game, method, {self}).v0;
    }
    return func_088DAE00(game, target_object, value);
}

// Follows a0+4, then +0x618, and reads +0x230.
GT_FUNCTION(0x088CE8A4u, func_088CE8A4, Word, (Game &game, u32 a0)) {
    const u32 first = word(game, a0 + 0x4u);
    const u32 second = word(game, first + 0x618u);
    return word(game, second + 0x230u);
}

// func_088CE8B4(this) -> whether this->ptr4 has any slot (func_088D9F80).
GT_FUNCTION(0x088CE8B4u, func_088CE8B4, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_088D9F80(game, word(game, a0 + 0x4u)) != 0u ? 1u : 0u;
}

// func_088CE8D4(this) -> func_088D9E58(the object at +0x4).
GT_FUNCTION(0x088CE8D4u, func_088CE8D4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    Frame frame(game, 0x10u);
    return func_088D9E58(game, object);
}

GT_FUNCTION(0x088CE8F0u, func_088CE8F0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x00000004u);
    Frame frame(game, 0x10u);
    return func_088DA0BC(game, object);
}

GT_FUNCTION(0x088CE90Cu, func_088CE90C, Word, (Game &game, u32 self)) {
    return func_088DAD08(game, word(game, self + 0x00000004u));
}

// func_088CE914(this) -> 1 when func_088D9E58(this->ptr4) holds and ptr4's byte at +0x5B8 is clear.
GT_FUNCTION(0x088CE914u, func_088CE914, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (func_088D9E58(game, word(game, self + 0x4u)) != 0u &&
        u8_at(game, word(game, self + 0x4u) + 0x5B8u) == 0u) {
        result = 1u;
    }
    return result;
}

GT_FUNCTION(0x088CE95Cu, func_088CE95C, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    return u8_at(game, inner + 1462u);
}

GT_FUNCTION(0x088CE968u, func_088CE968, Word, (Game &game, u32 self)) {
    return static_cast<u32>(func_088D9C70(game, word(game, self + 0x00000004u)));
}

GT_FUNCTION(0x088CE970u, func_088CE970, Word, (Game &game, u32 self)) {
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
GT_FUNCTION(0x088CE9A0u, func_088CE9A0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    u32 value;
    {
        Frame frame(game, 0x10u);
        value = func_088D4FC0(game, object + 0x4u);
    }
    return func_088DCDF8(game, object, value);
}

GT_FUNCTION(0x088CE9D0u, func_088CE9D0, Word, (Game &game, u32 a0)) {
    return RaceParameter_race_type(game, word(game, a0 + 4u) + 0x4u);
}

// func_0886B180 with other constants:
GT_FUNCTION(0x088CE9DCu, func_088CE9DC, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return RaceParameter_with_ghost(game, word(game, a0 + 4u) + 0x4u);
}

GT_FUNCTION(0x088CE9FCu, func_088CE9FC, Word, (Game &game, u32 a0)) {
    return RaceParameter_race_limit_laps(game, word(game, a0 + 4u) + 0x4u);
}

GT_FUNCTION(0x088CEA08u, func_088CEA08, Word, (Game &game, u32 a0)) {
    return RaceParameter_complete_laps(game, word(game, a0 + 4u) + 0x4u);
}

// Calls the routine on the object at +0x5C8 of the one at +4.
GT_FUNCTION(0x088CEA14u, func_088CEA14, Word, (Game &game, u32 a0)) {
    const Frame frame(game, 0x10u);
    const u32 owner = word(game, a0 + 4u);
    return func_08917898(game, word(game, owner + 0x5C8u));
}

// 0x088CEA34: initialise the fields at +0xE8 (1.0f) and +0x130 (0x78) and clear the five words at
// +0x128/+0x12C/+0x134/+0x138/+0x13C.
GT_FUNCTION(0x088CEA34u, func_088CEA34, Void, (Game &game, u32 self)) {
    const u32 one = bits_of(1.0f);
    put(game, self + 0xE8u, one);
    put(game, self + 0x130u, 0x78u);
    put(game, self + 0x134u, 0u);
    put(game, self + 0x128u, 0u);
    put(game, self + 0x12Cu, 0u);
    put(game, self + 0x138u, 0u);
    put(game, self + 0x13Cu, 0u);
}

GT_FUNCTION(0x088CEA60u, func_088CEA60, Void, (Game &game, u32 a0)) {
    for (const u32 at : {0xC4u, 0x114u, 0x118u, 0x11Cu, 0x120u, 0xC0u}) put(game, a0 + at, 0u);
}

// 0x088CEA7C: decodes the record at a1 (bytes) into the structure at a0 (floats from +0x14, flag and byte copies from +0x34,
// halfwords and words as multiples of the bytes).
GT_FUNCTION(0x088CEA7Cu, func_088CEA7C, Void, (Game &game, u32 dest, u32 src)) {
    const u32 byte_1 = static_cast<u32>(u8_at(game, src + 0x0u));
    const float value_2 = std::bit_cast<float>(0x3C8EFA35u);
    const float value_3 = std::bit_cast<float>(0x3C23D70Au);
    const float value_5 = std::bit_cast<float>(0x3E8E38E4u);
    const float value_6 = std::bit_cast<float>(0x41200000u);
    const float value_7 = static_cast<float>(static_cast<s32>(byte_1));
    const float value_8 = std::bit_cast<float>(0x3DCCCCCDu);
    const float value_9 = hot::psp_mul(value_7, value_2);
    put_float(game, dest + 0x14u, value_9);
    const u32 byte_10 = static_cast<u32>(u8_at(game, src + 0x1u));
    const float value_12 = static_cast<float>(static_cast<s32>(byte_10));
    const float value_13 = hot::psp_mul(value_12, value_3);
    put_float(game, dest + 0x18u, value_13);
    const u32 byte_14 = static_cast<u32>(u8_at(game, src + 0x2u));
    const float value_16 = static_cast<float>(static_cast<s32>(byte_14));
    const float value_17 = hot::psp_mul(value_16, value_2);
    put_float(game, dest + 0x1Cu, value_17);
    const u32 byte_18 = static_cast<u32>(u8_at(game, src + 0x3u));
    const float value_20 = static_cast<float>(static_cast<s32>(byte_18));
    const float value_21 = hot::psp_mul(value_20, value_2);
    put_float(game, dest + 0x20u, value_21);
    const u32 byte_22 = static_cast<u32>(u8_at(game, src + 0x4u));
    const float value_24 = static_cast<float>(static_cast<s32>(byte_22));
    const float value_25 = hot::psp_mul(value_24, value_2);
    put_float(game, dest + 0x24u, value_25);
    const u32 byte_26 = static_cast<u32>(u8_at(game, src + 0x5u));
    const float value_28 = static_cast<float>(static_cast<s32>(byte_26));
    const float value_29 = hot::psp_mul(value_28, value_2);
    put_float(game, dest + 0x28u, value_29);
    const u32 byte_30 = static_cast<u32>(u8_at(game, src + 0x6u));
    const float value_32 = static_cast<float>(static_cast<s32>(byte_30));
    const float value_33 = hot::psp_mul(value_32, value_2);
    put_float(game, dest + 0x2Cu, value_33);
    const u32 byte_34 = static_cast<u32>(u8_at(game, src + 0x7u));
    const float value_36 = static_cast<float>(static_cast<s32>(byte_34));
    const float value_37 = hot::psp_mul(value_36, value_2);
    put_float(game, dest + 0x30u, value_37);
    const u32 byte_38 = static_cast<u32>(u8_at(game, src + 0x8u));
    const u32 byte_39 = byte_38 != 0u ? 1u : 0u;
    put8(game, dest + 0x34u, byte_39);
    const u32 byte_40 = static_cast<u32>(u8_at(game, src + 0x9u));
    const float value_42 = static_cast<float>(static_cast<s32>(byte_40));
    const float value_43 = hot::psp_mul(value_42, value_5);
    put_float(game, dest + 0x38u, value_43);
    const u32 byte_44 = static_cast<u32>(u8_at(game, src + 0xAu));
    const float value_46 = static_cast<float>(static_cast<s32>(byte_44));
    const float value_47 = hot::psp_mul(value_46, value_3);
    put_float(game, dest + 0x3Cu, value_47);
    const u32 byte_48 = static_cast<u32>(u8_at(game, src + 0xBu));
    const float value_50 = static_cast<float>(static_cast<s32>(byte_48));
    const float value_51 = hot::psp_mul(value_50, value_5);
    put_float(game, dest + 0x40u, value_51);
    const u32 byte_52 = static_cast<u32>(u8_at(game, src + 0xCu));
    put8(game, dest + 0x44u, byte_52);
    const u32 byte_53 = static_cast<u32>(u8_at(game, src + 0xDu));
    put8(game, dest + 0x45u, byte_53);
    const u32 byte_54 = static_cast<u32>(u8_at(game, src + 0xEu));
    put8(game, dest + 0x46u, byte_54);
    const u32 byte_55 = static_cast<u32>(u8_at(game, src + 0xFu));
    put8(game, dest + 0x47u, byte_55);
    const u32 byte_56 = static_cast<u32>(u8_at(game, src + 0x10u));
    put8(game, dest + 0x48u, byte_56);
    const u32 byte_57 = static_cast<u32>(u8_at(game, src + 0x11u));
    put8(game, dest + 0x49u, byte_57);
    const u32 byte_58 = static_cast<u32>(u8_at(game, src + 0x13u));
    put16(game, dest + 0x4Au, (byte_58 * 60u));
    const u32 byte_59 = static_cast<u32>(u8_at(game, src + 0x15u));
    put16(game, dest + 0x4Cu, (byte_59 * 60u));
    const u32 byte_60 = static_cast<u32>(u8_at(game, src + 0x17u));
    put16(game, dest + 0x4Eu, (byte_60 * 60u));
    const u32 byte_61 = static_cast<u32>(u8_at(game, src + 0x12u));
    const float value_63 = static_cast<float>(static_cast<s32>(byte_61));
    const float value_64 = value_63 / value_6;
    put_float(game, dest + 0x50u, value_64);
    const u32 byte_65 = static_cast<u32>(u8_at(game, src + 0x14u));
    const float value_67 = static_cast<float>(static_cast<s32>(byte_65));
    const float value_68 = value_67 / value_6;
    put_float(game, dest + 0x54u, value_68);
    const u32 byte_69 = static_cast<u32>(u8_at(game, src + 0x16u));
    const float value_71 = static_cast<float>(static_cast<s32>(byte_69));
    const float value_72 = value_71 / value_6;
    put_float(game, dest + 0x58u, value_72);
    const u32 byte_73 = static_cast<u32>(u8_at(game, src + 0x18u));
    put(game, dest + 0x5Cu, (byte_73 * 100u));
    const u32 byte_74 = static_cast<u32>(u8_at(game, src + 0x19u));
    put(game, dest + 0x60u, (byte_74 * 6u));
    const u32 byte_75 = static_cast<u32>(u8_at(game, src + 0x1Au));
    put(game, dest + 0x64u, (byte_75 * 60u));
    const u32 byte_76 = static_cast<u32>(u8_at(game, src + 0x1Bu));
    put(game, dest + 0x68u, (byte_76 * 60u));
    const u32 byte_77 = static_cast<u32>(u8_at(game, src + 0x1Cu));
    put(game, dest + 0x6Cu, (byte_77 * 6u));
    const u32 byte_78 = static_cast<u32>(u8_at(game, src + 0x1Du));
    put(game, dest + 0x70u, (byte_78 * 10u));
    const u32 byte_79 = static_cast<u32>(u8_at(game, src + 0x1Eu));
    put(game, dest + 0x74u, (byte_79 * 10u));
    const u32 byte_80 = static_cast<u32>(u8_at(game, src + 0x1Fu));
    put(game, dest + 0x78u, (byte_80 * 10u));
    const u32 byte_81 = static_cast<u32>(u8_at(game, src + 0x20u));
    const float value_83 = static_cast<float>(static_cast<s32>(byte_81));
    const float value_84 = hot::psp_mul(value_83, value_8);
    put_float(game, dest + 0x7Cu, value_84);
    const u32 byte_85 = static_cast<u32>(u8_at(game, src + 0x21u));
    const float value_87 = static_cast<float>(static_cast<s32>(byte_85));
    const float value_88 = hot::psp_mul(value_87, value_3);
    put_float(game, dest + 0x80u, value_88);
    const u32 byte_89 = static_cast<u32>(u8_at(game, src + 0x22u));
    const float value_91 = static_cast<float>(static_cast<s32>(byte_89));
    const float value_92 = hot::psp_mul(value_91, value_8);
    put_float(game, dest + 0x84u, value_92);
    const u32 byte_93 = static_cast<u32>(u8_at(game, src + 0x23u));
    const float value_95 = static_cast<float>(static_cast<s32>(byte_93));
    const float value_96 = hot::psp_mul(value_95, value_3);
    put_float(game, dest + 0x88u, value_96);
    const u32 byte_97 = static_cast<u32>(u8_at(game, src + 0x24u));
    const float value_99 = static_cast<float>(static_cast<s32>(byte_97));
    const float value_100 = hot::psp_mul(value_99, value_8);
    put_float(game, dest + 0x8Cu, value_100);
    const u32 byte_101 = static_cast<u32>(u8_at(game, src + 0x25u));
    const float value_103 = static_cast<float>(static_cast<s32>(byte_101));
    const float value_104 = hot::psp_mul(value_103, value_3);
    put_float(game, dest + 0x90u, value_104);
       // the last byte the original loads into v0
}

// func_088CEE6C(this): the members of the record cleared (+0x130 = 120), func_088CEA34(this), func_088CEA60(this), +0x13C = 1.0,
// +0x140..+0x158 = 0, func_088CEA7C(this, 0x08CDD21C), +0xA0 = 0, bytes +0xA4 / +0xA5 = 0, then func_088CED68(this) (tail call).
GT_FUNCTION(0x088CEE6Cu, func_088CEE6C, Void, (Game &game, u32 self)) {
    put(game, self + 304u, 120u);
    for (const u32 offset : {0u, 4u, 8u, 12u, 16u, 152u, 156u}) put(game, self + offset, 0u);
    put8(game, self + 148u, 0u);
    put8(game, self + 149u, 0u);
    put(game, self + 308u, 0u);
    put(game, self + 292u, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_088CEA34(game, self);
        (void)func_088CEA60(game, self);
        put(game, self + 316u, 0x3F800000u);
        for (const u32 offset : {320u, 324u, 328u, 332u, 336u, 340u, 344u}) put(game, self + offset, 0u);
        (void)func_088CEA7C(game, self, 0x08CDD21Cu);
    }
    put(game, self + 160u, 0u);
    put8(game, self + 164u, 0u);
    put8(game, self + 165u, 0u);
    func_088CED68(game, self);
}

// func_088CEF38(this, value): +0x98 = 1, +0x10 = value.
GT_FUNCTION(0x088CEF38u, func_088CEF38, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 0x98u, 1u);
    put(game, a0 + 0x10u, a1);
}

GT_FUNCTION(0x088CEF48u, func_088CEF48, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 149u);
}

GT_FUNCTION(0x088CEF50u, func_088CEF50, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 149u, value);
}

GT_FUNCTION(0x088CEF58u, func_088CEF58, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 148u, value);
}

GT_FUNCTION(0x088CEF60u, func_088CEF60, Word, (Game &game, u32 self)) {
    return word(game, self + 188u);
}

GT_FUNCTION(0x088CEF68u, func_088CEF68, Word, (Game &game, u32 self)) {
    return word(game, self + 168u);
}

GT_FUNCTION(0x088CEF70u, func_088CEF70, Word, (Game &game, u32 self)) {
    return word(game, self + 172u);
}

GT_FUNCTION(0x088CEF78u, func_088CEF78, Word, (Game &game, u32 self)) {
    return word(game, self + 160u);
}

GT_FUNCTION(0x088CEF80u, func_088CEF80, Word, (Game &game, u32 self)) {
    return word(game, self + 224u);
}

GT_FUNCTION(0x088CEF88u, func_088CEF88, Float, (Game &game, u32 a0)) {
    float answer = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a0 + 0xD4u);
    answer = float_at(game, a0 + 0xD0u);
    return answer + kept_f1;
}

// Divides the value of 0x088CEF88 by f20, then by 0.2f. f20 is the float at +0x13C when the word at +0x12C is below 2, else
// the float at +0xE8; the caller's f20 is saved in the frame and restored.
GT_FUNCTION(0x088CEF98u, func_088CEF98, Float, (Game &game, u32 a0)) {
    float returned = 0.0f;
    float answer = 0.0f;
    float kept_f20 = 0.0f;
    const float saved_f20 = kept_f20;
    {
        Frame frame(game, 0x20u);
        put(game, frame.at(0x10u), bits_of(saved_f20));
        const bool short_mode = static_cast<s32>(word(game, a0 + 0x12Cu)) < 2;
        kept_f20 = short_mode ? float_at(game, a0 + 0x13Cu) : float_at(game, a0 + 0xE8u);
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
GT_FUNCTION(0x088CEFE8u, func_088CEFE8, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x12Cu) - 2u < 2u ? 1u : 0u;
    return float_of(word(game, a0 + (answer != 0u ? 0xDCu : 0xE4u)));
}

// func_088CF00C(self) -> a grade 0-4 of the mean of the self->+0x124 floats from self->+0xEC, divided by 0.8: below 0.25,
// 0.5, 0.75 and 1.0 give 0-3, anything else (NaN included) 4. A leaf.
GT_FUNCTION(0x088CF00Cu, func_088CF00C, Word, (Game &game, u32 self)) {
    const u32 count = word(game, self + 0x124u);
    float sum = 0.0f;
    for (u32 index = 0u; signed_of(count) > 0 && index != count; ++index) sum = sum + float_at(game, self + 0xECu + index * 4u);
    const float mean = sum / static_cast<float>(signed_of(count));
    const float scaled = mean / std::bit_cast<float>(0x3F4CCCCDu);
    u32 grade = 4u;
    if (scaled < 0.25f) grade = 0u;
    else if (scaled < 0.5f) grade = 1u;
    else if (scaled < 0.75f) grade = 2u;
    else if (scaled < 1.0f) grade = 3u;
    return grade;
}

GT_FUNCTION(0x088CF0B8u, func_088CF0B8, Float, (Game &game, u32 self)) {
    return float_at(game, self + 276u);
}

GT_FUNCTION(0x088CF0C0u, func_088CF0C0, Float, (Game &game, u32 self)) {
    return float_at(game, self + 280u);
}

// func_08AD5F74 with other constants:
GT_FUNCTION(0x088CF0C8u, func_088CF0C8, Float, (Game &game, u32 a0)) {
    const float factor = float_at(game, a0 + 0x120u);
    const float value = float_at(game, a0 + 0x11Cu);
    return hot::psp_mul(value, factor);
}

GT_FUNCTION(0x088CF0D8u, func_088CF0D8, Word, (Game &game, u32 self)) {
    return word(game, self + 192u);
}

GT_FUNCTION(0x088CF0E0u, func_088CF0E0, Void, (Game &game, u32 a0)) {
    put(game, a0 + 0x98u, 1u);
}

GT_FUNCTION(0x088CF0ECu, func_088CF0EC, Void, (Game &game, u32 a0)) {
    for (const u32 at : {0xD4u, 0xB4u, 0xB8u, 0xBCu, 0xCCu, 0xD0u}) put(game, a0 + at, 0u);
}

GT_FUNCTION(0x088CF320u, func_088CF320, Void, (Game &)) {
}

GT_FUNCTION(0x088CF414u, func_088CF414, Float, (Game &game, u32 a0, float t)) {
    const float low = float_at(game, a0 + 0x14u);
    float result = 0.0f;
    if (!(t <= low)) {
        const float high = float_at(game, a0 + 0x24u);
        if (!(high <= t)) {
            const float start = float_at(game, a0 + 0x20u);
            if (start < t) {
                const float span = high - start;
                const float along = t - start;
                const float slope = -1.0f / span;
                result = along * slope + 1.0f;
            } else {
                const float end = float_at(game, a0 + 0x1Cu);
                if (end <= t) {
                    result = 1.0f;
                } else {
                    const float base = float_at(game, a0 + 0x18u);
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
GT_FUNCTION(0x088CF554u, func_088CF554, Float, (Game &game, u32 self)) {
    const float distance = std::fabs(float_at(game, self + 0x148u) - float_at(game, self + 0x14Cu));
    const float span = float_at(game, self + 0x7Cu);
    float result = 0.0f;
    if (distance < span) {
        result = distance * float_at(game, self + 0x80u) / span;
    } else {
        const float knot1 = float_at(game, self + 0x84u);
        if (distance < knot1) {
            const float low = float_at(game, self + 0x80u);
            const float high = float_at(game, self + 0x88u);
            result = low + (high - low) * (distance - span) / (knot1 - span);
        } else {
            const float knot2 = float_at(game, self + 0x8Cu);
            if (distance < knot2) {
                const float low = float_at(game, self + 0x88u);
                const float high = float_at(game, self + 0x90u);
                result = low + (high - low) * (distance - knot1) / (knot2 - knot1);
            } else {
                result = float_at(game, self + 0x90u);
            }
        }
    }
    return result;
}

GT_FUNCTION(0x088CF6D0u, func_088CF6D0, Word, (Game &game, u32 self)) {
    return word(game, self + 296u);
}

GT_FUNCTION(0x088CFA28u, func_088CFA28, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 base = func_088CF978(game, self);
    return word(game, self + 0xB4u) + base;
}

GT_FUNCTION(0x088CFA8Cu, func_088CFA8C, Word, (Game &game, u32 self)) {
    return word(game, self + 292u);
}

GT_FUNCTION(0x088CFA94u, func_088CFA94, Word, (Game &game, u32 self)) {
    return word(game, self + 300u);
}

// func_088CFDC8(self): resets a state: +0x98 = 2, +0x9C = 0; func_088CED68, func_088CEA34 and func_088CEA60 on self; the
// words +0x140 to +0x154 cleared; +0x158 = func_088DA788(self->+0, self->+0x10)->+0xC; +0x124 = func_088FDA60(t) when
// t = func_088FE2FC(self->+0xC) is set, then 1 when the byte +0x95 is set; func_088CF328(self). When
// e = func_088984C4(self->+0->+0x14C, self->+0x10, 0) is set, +0xA0 is cleared if the byte +0xA4 differs from
// func_08897014(e + 0x20) or the byte +0xA5 differs from +0x95.
GT_FUNCTION(0x088CFDC8u, func_088CFDC8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self + 0x98u, 2u);
    put(game, self + 0x9Cu, 0u);
    func_088CED68(game, self);
    func_088CEA34(game, self);
    func_088CEA60(game, self);
    const u32 key = word(game, self + 0x10u);
    const u32 owner = word(game, self);
    for (u32 offset = 0x140u; offset <= 0x154u; offset += 4u) put(game, self + offset, 0u);
    const u32 entry = func_088DA788(game, owner, key);
    put(game, self + 0x158u, word(game, entry + 0xCu));
    const u32 table = func_088FE2FC(game, word(game, self + 0xCu));
    if (table != 0u) put(game, self + 0x124u, func_088FDA60(game, table));
    if (u8_at(game, self + 0x95u) != 0u) put(game, self + 0x124u, 1u);
    func_088CF328(game, self);
    const u32 found = func_088984C4(game, word(game, word(game, self) + 0x14Cu), word(game, self + 0x10u), 0u);
    if (found == 0u) return;
    const u32 expected = u8_at(game, self + 0xA4u);
    if (expected != CarDriverParameter_physics_pro(game, found + 0x20u)) put(game, self + 0xA0u, 0u);
    if (u8_at(game, self + 0xA5u) != u8_at(game, self + 0x95u)) put(game, self + 0xA0u, 0u);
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
GT_FUNCTION(0x088CFEB0u, func_088CFEB0, Void, (Game &game, u32 self, u32 source)) {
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
    const u32 first = func_088DA788(game, word(game, self), word(game, self + 0x10u));
    const u32 task = word(game, word(game, self) + 0x61Cu);
    u32 state = func_088FE518(game, word(game, self + 0x0Cu));
    u32 table = word(game, source);
    u32 target = word(game, table + 0x38u);
    const u32 first_key = call_pointer(game, target, {source}).v0;
    func_088FAB84(game, state, frame.at(0x28u), first_key);
    state = func_088FE518(game, word(game, self + 0x0Cu));
    table = word(game, source);
    target = word(game, table + 0x38u);
    const u32 second_key = call_pointer(game, target, {source}).v0;
    func_088FAC80(game, frame.at(0u), state, second_key, float_at(game, first));
    func_088D390C(game, task, frame.at(0x10u), frame.at(0x1Cu), 6u, float_at(game, first), kept_f22);
    state = func_088FE518(game, word(game, self + 0x0Cu));
    func_088FAC80(game, frame.at(8u), state, frame.at(0x10u), float_at(game, first));
    const float moved = float_at(game, frame.at(8u));
    const float start = float_at(game, frame.at(0u));
    const u32 owner = word(game, self);
    put_float(game, self + 0x14Cu, moved);
    put_float(game, self + 0x148u, start);
    const u32 holder = word(game, owner + 0x14Cu);
    if (holder != 0u) {
        const u32 node = word(game, holder + 0x40u);
        if (node != 0u) {
            const u32 next = call_pointer(game, word(game, word(game, node) + 0x1Cu), {node, word(game, self + 0x10u)}).v0;
            if (next != 0u) {
                const float answer = call_slot(game, next, 0x1Cu, {next}).f0;
                put_float(game, self + 0x150u, answer);
            }
        }
    }
    table = word(game, source);
    target = word(game, table + 0x3Cu);
    const u32 previous_object = call_pointer(game, target, {source}).v0;
    const float previous = float_at(game, previous_object + 4u);
    table = word(game, source);
    target = word(game, table + 0x18u);
    const float answer_2 = call_pointer(game, target, {source}).f0;
    const float current = answer_2;
    const float answer_3 = func_088D2DE0(game, previous - current);
    const float distance = answer_3;
    put_float(game, self + 0x140u, distance);
    if (distance < 0.0f) put_float(game, self + 0x140u, -distance);
    put_float(game, self + 0x144u, current);
    state = func_088FE518(game, word(game, self + 0x0Cu));
    const float answer_4 = func_088FB100(game, state, 0u, float_at(game, first + 0xCu), float_at(game, self + 0x158u));
    const float height = answer_4;
    put_float(game, self + 0x154u, height);
    if (height < 0.0f) put_float(game, self + 0x154u, kept_f22);
    answer_5 = float_at(game, first + 0xCu);
    put_float(game, self + 0x158u, answer_5);
}

} // namespace gt::game
