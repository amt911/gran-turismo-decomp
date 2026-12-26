// Structured rewrites of functions from 088BF82C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Picks the entry of the list built by 0x088C50B8 for `self` (a0): the first whose float at +0x14 exceeds the scale sets the
// selection at owner+0x11, then the entry at (count + selection - 1) mod count is applied to the owner record.
GT_FUNCTION(0x088BF82Cu, func_088BF82C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 list = frame.at(0u);
    const u32 owner = word(game, self + 0x24u);
    func_088C50B8(game, list, word(game, self + 0x1Cu), u8_at(game, owner + 0x10u));
    const u32 first_field = word(game, self + 0xCu);
    const u32 second_field = word(game, self + 0x10u);
    const s32 count = s32_at(game, list);
    const float scale = float_at(game, func_088DF13C(game, first_field, second_field));
    put8(game, owner + 0x11u, static_cast<u32>(count));
    if (count > 0) {
        for (s32 index = 0; index != count; ++index) {
            const u32 candidate = func_088C50C4(game, list, static_cast<u32>(index));
            if (scale < float_at(game, candidate + 0x14u)) {
                put8(game, owner + 0x11u, static_cast<u32>(index));
                break;
            }
        }
    }
    s32 position = signed_of(static_cast<u32>(count) + u8_at(game, owner + 0x11u) - 1u);
    while (position >= count) position = signed_of(static_cast<u32>(position) - static_cast<u32>(count));
    const u32 entry = func_088C52A0(game, list, static_cast<u32>(position));
    const u32 item = func_088C50C4(game, list, entry);
    const u32 kind = u8_at(game, item);
    put8(game, owner + 0x13u, kind);
    if (kind == 0u) {
        const u32 holder = word(game, self + 4u);
        put_float(game, owner + 0x1Cu, float_at(game, holder + 0x1360u));
    } else {
        put_float(game, owner + 0x1Cu, func_088BDEE0(game, self, entry));
    }
    func_088BE160(game, self);
}

// For the argument pair (a0, a1) == (1, 0xFFFF): counts a call in the 64-bit counter at 0x08D75F48 and, on the first one, fills
// the record at 0x08D75F5C under the guard byte at 0x08D75F50 and tail-calls 0x08B77B1C with 0x088C3548.
GT_FUNCTION(0x088C35F0u, func_088C35F0, Word, (Game &game, u32 key, u32 priority)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        if (key != 1u) {
            return 1u;
        }
        if (priority != 0xFFFFu) {
            return 0xFFFFu;
        }
        const u32 old_low = word(game, 0x08D75F48u);
        const u32 old_high = word(game, 0x08D75F4Cu);
        const u32 low = old_low + 1u;
        put(game, 0x08CE304Cu, 0x3F0E38E4u);  // a float
        const u32 carry = low < old_low ? 1u : 0u;
        const u32 high = carry + old_high;
        put(game, 0x08D75F48u, low);
        put(game, 0x08D75F4Cu, high);
        if (low != key || high != 0u) {
            return carry;
        }
        const u32 guard = 0x08D75F50u;
        const s32 initialised = s8_at(game, guard);
        if (initialised != 0) {
            return static_cast<u32>(initialised);
        }
        if ((result = static_cast<u32>(func_08B6441C(game, guard))) == 0u) return result;
        const u32 record = 0x08D75F5Cu;
        const u32 buffer = 0x08D75F68u;
        put(game, record + 0x18u, 0x1001u);
        put(game, record + 0xCu, buffer);
        put(game, record + 0x10u, 0u);
        put(game, record + 4u, 0u);
        put(game, record + 8u, 0u);
        put(game, record + 0x14u, buffer);
        put(game, record + 0x1Cu, 0u);
        put(game, record + 0x20u, 0u);
        put(game, record + 0x24u, 0u);
        put(game, record, 0u);
        func_08B64494(game, guard);
    }
    return func_08B77B1C(game, 0x088C3548u);
}

// Calls virtual +8 of `object` (a0) on a frame query built from (f12, f14, -f13) and the two words at a1; stores the flag byte
// it leaves to a2 and, when clear, writes the two words back to a1. Returns the frame float at +0xC, or 0 when the flag is set.
GT_FUNCTION(0x088C5834u, func_088C5834, Float, (Game &game, u32 object, u32 pair, u32 flag_out, float x, float f1, float z)) {
    const float y = -f1;
    Frame frame(game, 0x60u);
    const u32 query = frame.at(0u);
    func_089545BC(game, query);
    const u32 first = word(game, pair);
    const u32 second = word(game, pair + 4u);
    const u32 table = word(game, object);
    put_float(game, query, x);
    put(game, frame.at(0x34u), second);
    put_float(game, query + 4u, z);
    put_float(game, query + 8u, y);
    put(game, frame.at(0x30u), first);
    call_virtual(game, object, 8u, {object, query, table});
    const u32 flag = u8_at(game, frame.at(0x2Cu));
    float height = 0.0f;
    put(game, flag_out, flag);
    if (flag == 0u) {
        const u32 new_first = word(game, frame.at(0x30u));
        const u32 new_second = word(game, frame.at(0x34u));
        height = float_at(game, frame.at(0xCu));
        put(game, pair, new_first);
        put(game, pair + 4u, new_second);
    }
    return height;
}

// Stores the four values 0x088D6218(source a1, i) as floats in the four 0x84-byte blocks of `object` (a0), feeding the first one
// (when not negative) to 0x088C85E4; then hands values 0 and 1 to 0x088C8AE8, or only value 0 to 0x088C9088, when not negative.
GT_FUNCTION(0x088C93C4u, func_088C93C4, Void, (Game &game, u32 object, u32 source)) {
    u32 target = 0u;
    float first = 0.0f;
    float second = 0.0f;
    {
        Frame frame(game, 0x30u);
        for (u32 index = 0u; index != 4u; ++index) {
            const s32 value = signed_of(func_088D6218(game, source, index));
            put_float(game, object + 0xC4u + index * 0x84u, static_cast<float>(value));
            if (index != 0u) continue;
            const float level = float_at(game, object + 0xC4u);
            if (0.0f <= level) {
                func_088C85E4(game, object, object + 0x44u, 1u, level);
                func_088C85E4(game, object, object + 0x84u, 0u, float_at(game, object + 0xC4u));
            }
        }
        if (signed_of(func_088D6218(game, source, 0u)) >= 0 &&
            signed_of(func_088D6218(game, source, 1u)) >= 0) {
            const s32 first_value = signed_of(func_088D6218(game, source, 0u));
            const s32 second_value = signed_of(func_088D6218(game, source, 1u));
            first = static_cast<float>(first_value);
            second = static_cast<float>(second_value);
            target = 0x088C8AE8u;
        } else if (signed_of(func_088D6218(game, source, 0u)) >= 0) {
            first = static_cast<float>(signed_of(func_088D6218(game, source, 0u)));
            target = 0x088C9088u;
        }
    }
    // Calls after the frame is closed, not tail_call: the callees take float arguments.
    if (target == 0x088C8AE8u) {
        call_address(game, target, {object}, {first, second});
    } else if (target != 0u) {
        call_address(game, target, {object}, {first});
    }
}

// Stores a1 at object+4; unless the ready byte at object+8 is set, runs 0x088C93C4(object, a2) under the lock at object+0x1C
// and sets the byte.
GT_FUNCTION(0x088C9544u, func_088C9544, Void, (Game &game, u32 object, u32 value, u32 source)) {
    const u32 mutex = object + 0x1Cu;
    {
        Frame frame(game, 0x10u);
        const u32 ready = u8_at(game, object + 8u);
        put(game, object + 4u, value);
        if (ready != 0u) {
            return;
        }
        gt_libc_page_heap_heap_lock(game, mutex);
        func_088C93C4(game, object, source);
        put8(game, object + 8u, 1u);
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
}

// Queries from the point at t0 raised by 200, through virtual +0x18 of the object at self+0x14 (self = a0) when there is one.
// If the flag it leaves is clear, the point's y takes the query height and the pair (a2, a3) is replaced; returns the pair.
GT_FUNCTION(0x088C969Cu, func_088C969C, DoubleWord, (Game &game, u32 self, u32, u32 first, u32 second, u32 point)) {
    Frame frame(game, 0x70u);
    const u32 query = frame.at(0u);
    float y = float_at(game, point + 4u);
    const float x = float_at(game, point);
    const float z = float_at(game, point + 8u);
    y = y + 200.0f;
    func_089545BC(game, query);
    const u32 target = word(game, self + 0x14u);
    put8(game, frame.at(0x2Cu), 1u);
    put_float(game, query, x);
    put_float(game, query + 4u, y);
    put_float(game, query + 8u, z);
    put(game, frame.at(0x30u), first);
    put(game, frame.at(0x34u), second);
    if (target != 0u) call_virtual(game, target, 0x18u, {target, query});
    const u32 refused = u8_at(game, frame.at(0x2Cu));
    const float height = float_at(game, frame.at(0xCu));
    if (refused == 0u) {
        first = word(game, frame.at(0x30u));
        second = word(game, frame.at(0x34u));
        put_float(game, point + 4u, height);
    }
    return pair(first, second);
}

// For each of the self+0x28 entries (self = a0): takes two values of the object at self+0x10, applies each to two of the four
// 0x108-stride tables through 0x088CA740, and records them at +0x160 / +0x164 of the entry.
GT_FUNCTION(0x088CAB30u, func_088CAB30, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const s32 count = s32_at(game, self + 0x28u);
    if (count <= 0) {
        return;
    }
    s32 index = 0;
    u32 offset = 0u;
    do {
        const float first = func_088FDC78(game, word(game, self + 0x10u), static_cast<u32>(index));
        const float second = func_088FDB9C(game, word(game, self + 0x10u), static_cast<u32>(index));
        ++index;
        func_088CA740(game, self, self + 0x60u + offset, 1u, first);
        func_088CA740(game, self, self + 0xA0u + offset, 0u, first);
        func_088CA740(game, self, self + 0xE0u + offset, 1u, second);
        func_088CA740(game, self, self + 0x120u + offset, 0u, second);
        put_float(game, self + offset + 0x160u, first);
        put_float(game, self + offset + 0x164u, second);
        offset += 0x108u;
    } while (index < s32_at(game, self + 0x28u));
}

// For each of the self+0x28 entries (self = a0): takes two values of the object at self+0x10 and hands them to 0x088CAC4C
// as channels 0 and 1 of that entry.
GT_FUNCTION(0x088CB1CCu, func_088CB1CC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const s32 count = s32_at(game, self + 0x28u);
    if (count <= 0) {
        return;
    }
    s32 index = 0;
    do {
        const u32 entry = static_cast<u32>(index);
        const float first = func_088FDC78(game, word(game, self + 0x10u), entry);
        const float second = func_088FDB9C(game, word(game, self + 0x10u), entry);
        func_088CAC4C(game, self, entry, 0u, first);
        func_088CAC4C(game, self, entry, 1u, second);
        ++index;
    } while (index < s32_at(game, self + 0x28u));
}

// Normalises the four-float vector at a1 in a local copy (0x08B4A744 gives its squared length), then passes a copy of it
// scaled by 0.3 with the output (a2) to 0x08B4A890.
GT_FUNCTION(0x088CC058u, func_088CC058, Void, (Game &game, u32, u32 source, u32 output)) {
    Frame frame(game, 0x30u);
    const u32 direction = frame.at(0x10u);
    const u32 offset = frame.at(0u);
    for (u32 i = 0u; i < 4u; ++i) put(game, direction + i * 4u, word(game, source + i * 4u));
    func_08B4A8D4(game, direction, direction, output);
    const float length = std::sqrt(func_08B4A744(game, direction));
    func_08B4A6A0(game, direction, 1.0f / length);
    for (u32 i = 0u; i < 4u; ++i) put(game, offset + i * 4u, word(game, direction + i * 4u));
    func_08B4A6A0(game, offset, 0.3f);
    func_08B4A890(game, output, output, offset);
}

// Returns the word at +0x38 of the object held at a0+4, or 0 when there is none (the second result word is 0).
GT_FUNCTION(0x088CE544u, func_088CE544, DoubleWord, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 4u);
    u32 value = 0u;
    if (object != 0u) value = word(game, object + 0x38u);
    return pair(value, 0u);
}

// Fills two three-float records from the block at (*self)+0x61C (self = a0) with 0x088D390C (f13 = its float argument), then
// returns the magnitude of 0x088D2DE0(block, f12 - second record's middle float).
GT_FUNCTION(0x088CFA9Cu, func_088CFA9C, Float, (Game &game, u32 self, float target, float other)) {
    Frame frame(game, 0x40u);
    const u32 block = word(game, word(game, self) + 0x61Cu);
    func_088D390C(game, block, frame.at(0u), frame.at(0xCu), 6u, other, 0.0f);
    float result = func_088D2DE0(game, target - float_at(game, frame.at(0x10u)));
    if (result < 0.0f) result = -result;
    return result;
}

// For self (a0): looks up an entry with 0x088DA788; when its words +0x14 and +0x18 agree and its float +0 is not below +0xC,
// returns whether 0x088FB144 on it gives a positive value. Returns 0 otherwise.
GT_FUNCTION(0x088CFC48u, func_088CFC48, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 key = word(game, self + 0x10u);
    const u32 entry = func_088DA788(game, word(game, self), key);
    u32 result = 0u;
    if (word(game, entry + 0x14u) == word(game, entry + 0x18u)) {
        const float limit = float_at(game, entry + 0xCu);
        const float value = float_at(game, entry);
        if (!(value < limit)) {
            const u32 found = func_088FE518(game, word(game, self + 0xCu));
            const float scale = float_at(game, self + 0x138u);
            const float along = float_at(game, entry);
            const float across = float_at(game, entry + 4u);
            result = signed_of(func_088FB144(game, found, scale, across, along)) > 0 ? 1u : 0u;
        }
    }
    return result;
}

} // namespace gt::game
