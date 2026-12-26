// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call_float(Game &game, u32 target, std::initializer_list<u32> arguments, float value) {
    const u32 result = call_address(game, target, arguments, {value}).v0;
    return result;
}

} // namespace

// Rebuilds a list owner: clears its bounds record, orders pending items into the list, moves the current item and refreshes it.
GT_FUNCTION(0x089B09CCu, func_089B09CC, Word, (Game &game, u32 self, float argument_value)) {
    Frame frame(game, 0x30u);
    const u32 record = word(game, self + 0xB0u);
    put_float(game, self + 0x110u, argument_value);
    put(game, self + 0xB4u, 0u);
    put(game, record, 0u);
    put(game, record + 0x4u, 0u);
    put(game, record + 0x8u, word(game, 0x08CDE764u));
    put(game, record + 0x10u, 0x3F800000u);
    put(game, record + 0xCu, word(game, 0x08CDE760u));
    const u32 tail = record + 0x10u;
    put(game, tail + 0x20u, 0x3F800000u);
    put(game, tail + 0xCu, 0u);
    put(game, tail + 0x18u, 0u);
    put(game, tail + 0x4u, 0u);
    put(game, tail + 0x10u, 0x3F800000u);
    put(game, tail + 0x1Cu, 0u);
    put(game, tail + 0x8u, 0u);
    put(game, tail + 0x14u, 0u);
    put(game, record + 0x34u, 0x3F800000u);
    if (u8_at(game, self + 0xFCu) != 0u && u8_at(game, self + 0xF8u) == 0u &&
        u8_at(game, self + 0xF9u) == 0u) {
        const u32 pending = word(game, self + 0x4Cu);
        if (pending != 0u) gt_core_object_release_weak(game, pending);
        put(game, self + 0x4Cu, 0u);
    }
    func_089AA658(game, frame.at(0u), self);
    const u32 handle = word(game, frame.at(0u));
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 reference = func_089A717C(game, handle);
    gt_core_holder_destroy(game, frame.at(0u));

    u32 item = word(game, self + 0x24u);
    const u32 end = word(game, self + 0x28u);
    bool stopped = false;
    while (item != end) {
        const u32 entry = word(game, item);
        if (reference != 0u &&
            static_cast<s32>(word(game, reference + 0x134u)) < static_cast<s32>(word(game, entry + 0x134u))) {
            stopped = true;
            break;
        }
        func_089A89A0(game, self, entry);
        item += 4u;
    }
    bool placed = false;
    if (reference != 0u && stopped) {
        func_089AC200(game, self);
        placed = true;
    }
    while (item != end) {
        const u32 entry = word(game, item);
        item += 4u;
        func_089A89A0(game, self, entry);
    }

    const u32 current = func_089AB0C8(game, self);
    if (current != 0u) {
        const u32 wanted = func_089BD4DC(game, current);
        if (wanted == func_089AAC8C(game, self)) {
            put(game, current + 0xE0u, word(game, current + 0xE0u) | 0x4000u);
            func_08969F64(game, current, 0u);
            const u32 value = func_089A8A68(game, self);
            func_089AD2F8(game, self, value);
            func_089A89A0(game, self, current);
            func_089A8EB0(game, self);
            func_0896A254(game, current, 0u);
            put(game, current + 0xE0u, word(game, current + 0xE0u) & ~0x4000u);
        }
    }

    if (func_089AA4E8(game, self) != 0u) {
        const u32 value = func_089AA4E8(game, self);
        func_089AAD34(game, self, value);
        if (u8_at(game, self + 0xFDu) == 0u) {
            const u32 first = func_089AA48C(game, self);
            if (first == func_089AB068(game, self)) {
                gt_libc_page_heap_heap_lock(game, 0x08CF4A2Cu);
                const u32 first_vector = self + 0x74u;
                put(game, first_vector + 0x4u, 0u);
                const u32 second_vector = self + 0x80u;
                const u32 third_vector = self + 0x8Cu;
                put(game, first_vector + 0x8u, word(game, self + 0xE4u));
                const u32 second = word(game, self + 0xE8u);
                put(game, second_vector + 0x4u, 0u);
                put(game, second_vector + 0x8u, second);
                const u32 third = word(game, self + 0xECu);
                put(game, self + 0x74u, 0u);
                put(game, third_vector + 0x8u, third);
                put(game, third_vector + 0x4u, 0u);
                put(game, self + 0x80u, 0u);
                put8(game, self + 0xFDu, 1u);
                put(game, self + 0x8Cu, 0u);
                gt_libc_page_heap_heap_unlock(game, 0x08CF4A2Cu);
            }
        }
    } else if (u8_at(game, self + 0xF8u) == 0u && u8_at(game, self + 0xF9u) == 0u) {
        put8(game, self + 0xFDu, 1u);
    }

    if (word(game, self + 0xC0u) != 0u && u8_at(game, self + 0xFCu) != 0u && u8_at(game, self + 0xFDu) != 0u &&
        func_089AAC8C(game, self) != 0u) {
        if (u8_at(game, self + 0x6Du) == 0u && u8_at(game, self + 0xFBu) != 0u) {
            func_089DFAC0(game, word(game, self + 0xC0u), frame.at(0x8u), frame.at(0x4u));
            const u32 target_x = word(game, self + 0xF0u);
            u32 x = word(game, frame.at(0x8u));
            const u32 target_y = word(game, self + 0xF4u);
            u32 y = word(game, frame.at(0x4u));
            const s32 dx = static_cast<s32>(target_x - x);
            const s32 dy = static_cast<s32>(target_y - y);
            if ((dx | dy) == 0) {
                put8(game, self + 0xFBu, 0u);
            } else {
                if (dx < 0) put(game, frame.at(0x8u), --x);
                else if (dx > 0) put(game, frame.at(0x8u), ++x);
                if (dy < 0) put(game, frame.at(0x4u), --y);
                else if (dy > 0) put(game, frame.at(0x4u), ++y);
                func_089E0270(game, word(game, self + 0xC0u), x, y);
            }
        }
        const u32 source = func_089AA5A0(game, self);
        const u32 target = word(game, self + 0xC0u);
        if (source != 0u) {
            const u32 bits = word(game, source + 0xE0u);
            put(game, target + 0xE0u, (word(game, target + 0xE0u) & ~0xFu) | (bits & 0xFu));
        } else {
            put(game, target + 0xE0u, word(game, target + 0xE0u) & ~0xFu);
        }
        own_call_float(game, 0x0896855Cu, {word(game, self + 0xC0u)}, 0.0f);
        own_call_float(game, 0x08967510u, {word(game, self + 0xC0u)}, float_at(game, self + 0x94u));
        own_call_float(game, 0x0896B9CCu, {word(game, self + 0xC0u)}, -0.5f);
        gt_libc_page_heap_heap_lock(game, 0x08CF4A2Cu);
        const u32 high = word(game, self + 0x88u);
        const u32 low = word(game, self + 0x7Cu);
        const u32 object = word(game, self + 0xC0u);
        put(game, frame.at(0x8u), low);
        put(game, frame.at(0x4u), high);
        func_08969D2C(game, object, frame.at(0x8u), frame.at(0x4u), 0u, 0u);
        gt_libc_page_heap_heap_unlock(game, 0x08CF4A2Cu);
        func_089A8978(game, self, word(game, self + 0xC0u));
        func_089A89A0(game, self, word(game, self + 0xC0u));
    }

    call_pointer(game, word(game, word(game, self) + 0x180u), {self});
    if (!placed) func_089AC200(game, self);
    u32 flag = u8_at(game, self + 0xFCu);
    if (flag == 0u) {
        return 0u;
    }
    flag = u8_at(game, self + 0xF8u);
    if (flag == 0u) flag = u8_at(game, self + 0xF9u);
    if (flag != 0u) {
        return flag;
    }
    const u32 pending = word(game, self + 0x4Cu);
    u32 argument_object = 0u;
    if (pending != 0u && word(game, pending + 0x4u) != 0u) argument_object = word(game, self + 0x4Cu);
    return func_089B08E4(game, self, argument_object);
}

// Fills the point list of a named object from a script value (indexed pairs or a registered resource) and stores it.
GT_FUNCTION(0x089EED04u, func_089EED04, Word, (Game &game, u32 self, u32 a1, s32 count, u32 values)) {
    Frame frame(game, 0x70u);
    func_089EE140(game, frame.at(0x18u), a1);
    u32 owner = word(game, frame.at(0x18u));
    if (count > 0) {
        u32 value = word(game, values);
        if (value == 0u) gt_core_null_object_check(game);
        const u32 array_class = func_08A98330(game);
        if (gt_game_isInstanceOf(game, value, array_class) != 0u) {
            const u32 target = word(game, frame.at(0x18u));
            if (target == 0u) gt_core_null_object_check(game);
            func_08A98674(game, frame.at(0x20u), values);
            u32 array = word(game, frame.at(0x20u));
            if (array == 0u) gt_core_null_object_check(game);
            u32 out = target + 0x268u;
            const u32 first = word(game, array + 0x14u);
            const u32 last = word(game, array + 0x18u);
            const u32 shared = word(game, frame.at(0x18u));
            const s32 size = static_cast<s32>(last - first) >> 2;
            if (shared == 0u) gt_core_null_object_check(game);
            func_089EDA28(game, shared, static_cast<u32>(size));
            for (s32 index = 0; index < size;) {
                u32 object = word(game, frame.at(0x20u));
                if (object == 0u) gt_core_null_object_check(game);
                call_pointer(game, word(game, word(game, object) + 0x84u), {frame.at(0x14u), object, static_cast<u32>(index)});
                func_08A98674(game, frame.at(0x1Cu), frame.at(0x14u));
                gt_core_holder_destroy(game, frame.at(0x14u));
                object = word(game, frame.at(0x1Cu));
                if (object == 0u) gt_core_null_object_check(game);
                call_pointer(game, word(game, word(game, object) + 0x84u), {frame.at(0x10u), object, 0u});
                object = word(game, frame.at(0x10u));
                if (object == 0u) gt_core_null_object_check(game);
                const float answer = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
                object = word(game, frame.at(0x1Cu));
                const float x = answer;
                if (object == 0u) gt_core_null_object_check(game);
                call_pointer(game, word(game, word(game, object) + 0x84u), {frame.at(0xCu), object, 1u});
                object = word(game, frame.at(0xCu));
                if (object == 0u) gt_core_null_object_check(game);
                const float answer_2 = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
                ++index;
                put_float(game, out + 0x4u, answer_2);
                put_float(game, out, x);
                gt_core_holder_destroy(game, frame.at(0xCu));
                gt_core_holder_destroy(game, frame.at(0x10u));
                gt_core_holder_destroy(game, frame.at(0x1Cu));
                out += 8u;
                }
            gt_core_holder_destroy(game, frame.at(0x20u));
        } else {
            value = word(game, values);
            if (value == 0u) gt_core_null_object_check(game);
            const u32 resource_class = func_08A443E0(game);
            if (gt_game_isInstanceOf(game, value, resource_class) != 0u) {
                func_08A449B8(game, frame.at(0x8u), values);
                const u32 holder = word(game, frame.at(0x8u));
                if (holder == 0u) gt_core_null_object_check(game);
                const u32 data = word(game, holder + 0x14u);
                gt_core_holder_destroy(game, frame.at(0x8u));
                if (data != 0u) {
                    const u32 target = word(game, frame.at(0x18u));
                    if (target == 0u) gt_core_null_object_check(game);
                    func_089EDA30(game, target, data);
                }
            }
        }
    } else {
        const u32 original = owner;
        if (owner == 0u) {
            gt_core_null_object_check(game);
            owner = word(game, frame.at(0x18u));
        }
        const s32 size = static_cast<s32>(word(game, original + 0x264u));
        if (owner == 0u) gt_core_null_object_check(game);
        func_08A98A70(game, frame.at(0x1Cu));
        u32 in = owner + 0x268u;
        for (s32 index = 0; index < size;) {
            func_08A98A70(game, frame.at(0x20u));
            u32 object = word(game, frame.at(0x20u));
            if (object == 0u) gt_core_null_object_check(game);
            float number = float_at(game, in);
            own_call_float(game, 0x08A87EECu, {frame.at(0x4u)}, number);
            object += 0x14u;
            u32 cursor = word(game, object + 0x4u);
            if (cursor != word(game, object + 0x8u)) {
                if (cursor != 0u) {
                    func_08A76ABC(game, cursor, frame.at(0x4u));
                    cursor = word(game, object + 0x4u);
                }
                put(game, object + 0x4u, cursor + 4u);
            } else {
                func_08B8A03C(game, object, cursor, frame.at(0x4u));
            }
            gt_core_holder_destroy(game, frame.at(0x4u));

            object = word(game, frame.at(0x20u));
            if (object == 0u) gt_core_null_object_check(game);
            number = float_at(game, in + 0x4u);
            own_call_float(game, 0x08A87EECu, {frame.at(0x0u)}, number);
            object += 0x14u;
            cursor = word(game, object + 0x4u);
            if (cursor != word(game, object + 0x8u)) {
                if (cursor != 0u) {
                    func_08A76ABC(game, cursor, frame.at(0x0u));
                    cursor = word(game, object + 0x4u);
                }
                put(game, object + 0x4u, cursor + 4u);
            } else {
                func_08B8A03C(game, object, cursor, frame.at(0x0u));
            }
            gt_core_holder_destroy(game, frame.at(0x0u));

            object = word(game, frame.at(0x1Cu));
            if (object == 0u) gt_core_null_object_check(game);
            object += 0x14u;
            cursor = word(game, object + 0x4u);
            if (cursor != word(game, object + 0x8u)) {
                if (cursor != 0u) {
                    func_08A76ABC(game, cursor, frame.at(0x20u));
                    cursor = word(game, object + 0x4u);
                }
                put(game, object + 0x4u, cursor + 4u);
            } else {
                func_08B8A03C(game, object, cursor, frame.at(0x20u));
            }
            gt_core_holder_destroy(game, frame.at(0x20u));
            ++index;
            in += 8u;
        }
        if (self != frame.at(0x1Cu)) gt_core_holder_reset(game, self, word(game, frame.at(0x1Cu)));
        gt_core_holder_destroy(game, frame.at(0x1Cu));
    }

    const u32 kept = word(game, frame.at(0x18u));
    u32 holder = kept;
    if (kept == 0u) {
        gt_core_null_object_check(game);
        holder = word(game, frame.at(0x18u));
    }
    if (holder == 0u) gt_core_null_object_check(game);
    func_089EDEDC(game, kept, word(game, holder + 0x264u));
    return gt_core_holder_destroy(game, frame.at(0x18u));
}

// Reads a command name and its arguments from a script line and runs it.
GT_FUNCTION(0x08AEA378u, func_08AEA378, Void, (Game &game, u32 input)) {
    Frame frame(game, 0x140u);
    const u32 text = frame.at(0x0u);
    const u32 p0 = frame.at(0x110u);
    const u32 p1 = frame.at(0x114u);
    const u32 p2 = frame.at(0x118u);
    const u32 p3 = frame.at(0x11Cu);
    u32 rest = func_08AEA178(game, input, text, 0x100u, 0x08C91D1Cu);
    if (u8_at(game, text) == 0u) {
        return;
    }
    const u32 size = word(game, 0x08D41AC4u + 0x8u);
    const u32 base = word(game, 0x08D41AC4u + 0x4u);
    put(game, frame.at(0x100u), text);
    const u32 found = gt_libc_bsearch(game, frame.at(0x100u), base, size, 0x8u, 0x08AE9F78u);
    if (found == 0u) {
        if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
            func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C91D20u, 0x1F7u, 0x08C91D2Cu, text);
        return;
    }
    const u32 command = word(game, found + 0x4u);
    // The next argument of the line.
    const auto take = [&](u32 from, u32 destination, u32 third) { return func_08AEA204(game, from, destination, third); };
    // Positive values are a time in the script's unit; scale them to seconds.
    const auto scaled = [&](u32 value) {
        return static_cast<float>(static_cast<s32>(value)) / float_at(game, 0x08CB6154u);
    };
    switch (command) {
    case 0u: {
        put(game, p0, 0u);
        for (;;) {
            rest = func_08AEA178(game, rest, text, 0x100u, 0x08C91D1Cu);
            const u32 more = u8_at(game, rest);
            u32 next = u8_at(game, text);
            if (more == 0u && next == 0u) break;
            u32 cursor = text;
            bool numeric = true;
            while (next != 0u) {
                const s32 c = static_cast<s8>(next);
                const u32 type = u8_at(game, 0x08C96BD9u + static_cast<u32>(c));
                ++cursor;
                if ((type & 0x4u) == 0u && c != 0x2D && c != 0x2B && c != 0x2E) {
                    numeric = false;
                    break;
                }
                next = u8_at(game, cursor);
            }
            u32 bits;
            if (numeric) {
                bits = func_08B77BFC(game, text);
                bits |= word(game, p0);
            } else {
                const u32 index = func_08AEA0F0(game, 0x08CE095Cu, text, 0u);
                const u32 flag = word(game, 0x08CE0970u + (index << 2));
                bits = word(game, p0) | flag;
            }
            put(game, p0, bits);
        }
        func_08AD9768(game, word(game, p0));
        break;
    }
    case 1u:
        func_08AEA27C(game, rest, p0, 0x08CE0980u, 1u);
        func_08AD97D8(game, word(game, p0));
        break;
    case 7u: {
        const u32 next = take(rest, p0, 0x80u);
        take(next, p1, word(game, p0));
        func_08AE1F58(game, word(game, p0), word(game, p1));
        break;
    }
    case 8u: {
        const u32 next = take(rest, p0, 0x80u);
        take(next, p1, 0x80u);
        func_08ADEA5C(game, word(game, p0), word(game, p1));
        break;
    }
    case 9u: {
        u32 next = func_08AEA27C(game, rest, p0, 0x08CE098Cu, 0u);
        next = take(next, p1, 0x80u);
        take(next, p2, word(game, p1));
        func_08AE2434(game, word(game, p0), word(game, p1), word(game, p2));
        break;
    }
    case 10u: {
        u32 next = func_08AEA27C(game, rest, p0, 0x08CE098Cu, 0u);
        next = take(next, p1, 0u);
        take(next, p2, 0u);
        func_08AE21E8(game, word(game, p0), word(game, p1), word(game, p2));
        break;
    }
    case 12u: {
        u32 next = func_08AEA27C(game, rest, p0, 0x08CE098Cu, 0u);
        next = take(next, p1, 0u);
        next = take(next, p2, 0u);
        take(next, p3, 0u);
        func_08AE9630(game, word(game, p0), word(game, p1), word(game, p2), word(game, p3));
        break;
    }
    case 13u: {
        take(rest, p0, 0u);
        const u32 value = word(game, p0);
        if (static_cast<s32>(value) > 0) own_call_float(game, 0x08ADFC40u, {}, scaled(value));
        else func_08ADFC20(game, 0u);
        break;
    }
    case 14u: {
        const u32 next = func_08AEA178(game, rest, text, 0x100u, 0x08C91D1Cu);
        take(next, p1, 0u);
        if (static_cast<s32>(word(game, p1)) > 0) {
            const u32 object = func_08ADBD84(game, text);
            own_call_float(game, 0x08ADF930u, {object}, scaled(word(game, p1)));
        } else {
            const u32 object = func_08ADBD84(game, text);
            func_08ADF910(game, object, 0u);
        }
        break;
    }
    case 15u: {
        const u32 next = func_08AEA178(game, rest, text, 0x100u, 0x08C91D1Cu);
        take(next, p1, 0u);
        const u32 value = word(game, p1);
        if (static_cast<s32>(value) > 0) own_call_float(game, 0x08ADF9FCu, {text}, scaled(value));
        else func_08ADF9DC(game, text, 0u);
        break;
    }
    case 16u: {
        const u32 next = func_08AEA27C(game, rest, p0, 0x08CE098Cu, 0u);
        take(next, p1, 0u);
        const u32 value = word(game, p1);
        const u32 name = word(game, p0);
        if (static_cast<s32>(value) > 0) own_call_float(game, 0x08ADFB7Cu, {name}, scaled(value));
        else func_08ADFB5C(game, name, 0u);
        break;
    }
    case 18u:
        func_08AEA27C(game, rest, p0, 0x08CE09A4u, 0u);
        func_08AEFB40(game, 0u, word(game, p0));
        break;
    case 19u: {
        const u32 next = take(rest, p0, 0u);
        take(next, p1, word(game, p0));
        func_08AEFC14(game, 0u, word(game, p0), word(game, p1));
        break;
    }
    case 20u:
        take(rest, p0, 0u);
        func_08AEFC74(game, 0u, 0u, word(game, p0));
        break;
    case 21u:
        take(rest, p0, 0u);
        func_08AEFC74(game, 0u, 1u, word(game, p0));
        break;
    default:
        break;
    }
}

} // namespace gt::game
