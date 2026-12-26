// Structured rewrites of functions from 08AC1EAC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Constructs the object a0 over the data block a1: vtable, member at +4, and a pointer into the block when its header is
// "FSEV" with version 0xFFFE; otherwise the block pointers are cleared.
GT_FUNCTION(0x08AC1EACu, func_08AC1EAC, Void, (Game &game, u32 object, u32 data)) {
    Frame frame(game, 0x10u);
    put(game, object, 0x08CD6530u);
    func_08AC263C(game, object + 4u);
    put16(game, object + 0x3Cu, 0u);
    const u32 flags = word(game, object + 0x3Cu);
    put(game, object + 0x30u, data);
    put(game, object + 0x3Cu, with_bit_field(flags, 0u, 16, 1));
    put(game, object + 0x38u, 0u);
    put(game, object + 0x40u, 0u);
    constexpr u32 magic = 0x45565346u;
    if (word(game, data) != magic) {
        put(game, object + 0x34u, 0u);
        put(game, object + 0x30u, 0u);
    } else if (u16_at(game, data + 8u) != 0xFFFEu) {
        put(game, object + 0x34u, 0u);
        put(game, object + 0x30u, 0u);
    } else {
        const u32 entries = data + word(game, data + 0xCu);
        put(game, object + 0x34u, entries);
    }
}

// Calls the virtual function at slot 0xC of the object a0 with what 0x08AC26BC returns for its field +0x14.
GT_FUNCTION(0x08AC2460u, func_08AC2460, Word, (Game &game, u32 object)) {
    u32 method = 0u;
    u32 value = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 table = word(game, object);
        const u32 field_14 = word(game, object + 0x14u);
        method = word(game, table + 0xCu);
        value = func_08AC26BC(game, field_14);
    }
    return call_address(game, method, {object, value}).v0;
}

// Looks the key a2 up in the variable-stride table of a1 (entry: key byte at +0, stride byte at +2) and hands the entry
// found, or 0, to 0x08AC26D4 on the object a0. Returns a0.
GT_FUNCTION(0x08AC2730u, func_08AC2730, Void, (Game &game, u32 self, u32 table, u32 key)) {
    Frame frame(game, 0x10u);
    const u32 header = word(game, table);
    const s32 count = signed_of(func_08AC26C8(game, table));
    u32 found = 0u;
    u32 entry = header + 8u;
    for (s32 index = 0; index < count; ++index) {
        if (u8_at(game, entry) == key) {
            found = entry;
            break;
        }
        entry += u8_at(game, entry + 2u);
    }
    func_08AC26D4(game, self, found);
}

// Copies to a2 the name of entry a1 (taken modulo the entry count) of the object a0, when the entry has flag 0x2000 and
// the name is shorter than a3. Returns 1 when it was copied, else 0.
GT_FUNCTION(0x08AC39B0u, func_08AC39B0, Word, (Game &game, u32 self, s32 index, u32 out, s32 limit)) {
    const u32 mutex = self + 0x18Cu;
    Frame frame(game, 0x180u);
    put8(game, out, 0u);
    const s32 count = signed_of(func_08AC38AC(game, self));
    if (count < 0) {
        return 0u;
    }
    if (count > 0) index = remainder(index, count);
    gt_libc_page_heap_heap_lock(game, mutex);
    put(game, frame.at(0x158u), 0u);
    bool copied = false;
    if (func_08AC35F0(game, self, frame.at(0u), static_cast<u32>(index)) != 0u &&
        (word(game, frame.at(0u)) & 0x2000u) != 0u) {
        const u32 name = frame.at(0x58u);
        if (signed_of(gt_libc_strlen(game, name)) < limit) {
            func_08B7BB6C(game, out, name);
            copied = true;
        }
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
    return copied ? 1u : 0u;
}

// Under the lock of the object a1, writes to the non-null outputs: a2 the inverted byte +0x25B4, a3 the integer +0x25E4
// scaled to float, t0 zero. A null object goes to 0x08AB9ED0 with the same arguments.
GT_FUNCTION(0x08AC4794u, func_08AC4794, Void, (Game &game, u32 a0, u32 object, u32 out_flag, u32 out_time, u32 out_word)) {
    const u32 mutex = object + 8u;
    if (object == 0u) {
        { Frame frame(game, 0x20u); }
        func_08AB9ED0(game, a0, object, out_flag, out_time, out_word);
        return;
    }
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, mutex);
        if (out_flag != 0u) {
            const u32 flag = u8_at(game, object + 0x25B4u) ^ 1u;
            put8(game, out_flag, flag);
        }
        if (out_time != 0u) {
            const float ticks = static_cast<float>(s32_at(game, object + 0x25E4u));
            put_float(game, out_time, ticks * float_of(0x37BE37C6u));
        }
        if (out_word != 0u) put(game, out_word, 0u);
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
}

// Under the lock of the object a0, sets the rate +0x25AC of a running fade to 1 / f12 (64 for very short times), or clears
// the fade when its level +0x25A0 is not positive or the byte +0x25B1 is set.
GT_FUNCTION(0x08AC4ED4u, func_08AC4ED4, Void, (Game &game, u32 object, float duration)) {
    const u32 mutex = object + 8u;
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, mutex);
        bool clear = float_at(game, object + 0x25A0u) <= 0.0f;
        if (!clear) {
            const u32 stopping = u8_at(game, object + 0x25B1u);
            if (stopping != 0u) {
                clear = true;
            } else {
                put_float(game, object + 0x25A8u, 0.0f);
                const float rate = 0.015625f < duration ? 1.0f / duration : 64.0f;
                put_float(game, object + 0x25ACu, rate);
            }
        }
        if (clear) {
            put8(game, object + 0x25B1u, 0u);
            put(game, object + 0x25A0u, 0u);
            put8(game, object + 0x25B2u, 0u);
            put(game, object + 0x25A8u, 0u);
            put(game, object + 0x25ACu, 0u);
        }
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
}

// Takes an object from the pool at 0x08CFFCF4 and sets it up with owner a0, name a1, flag byte a2, time f12 and the value
// f13. Returns the object, or 0 when there is no name or no object.
GT_FUNCTION(0x08AC683Cu, func_08AC683C, Word, (Game &game, u32 owner, u32 name, u32 a2, float duration, float value)) {
    const u32 flag = a2 & 0xFFu;
    constexpr u32 mutex = 0x08CFFCCCu;
    constexpr u32 pool = 0x08CFFCF4u;
    Frame frame(game, 0x30u);
    if (name == 0u) {
        return 0u;
    }
    u32 object = 0u;
    gt_libc_page_heap_heap_lock(game, mutex);
    const u32 available = word(game, pool + 0x18u);
    if (available != 0u) {
        object = func_08B2B7D8(game, pool);
        if (object != 0u) func_08AC6658(game, object);
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
    if (object == 0u) {
        return 0u;
    }
    put(game, object, owner);
    func_08B7C830(game, object + 0x5Cu, name, 0x3FFu);
    func_08AC4E60(game, object, duration);
    put_float(game, object + 0x2598u, value);
    put8(game, object + 0x25B0u, flag);
    func_08AC67B0(game, object);
    return object;
}

// Under the lock of the object a0, reads three words for its handle +0x2C into the outputs a1, a2 and a3. Returns 1 on
// success; on failure sets the byte +0x28 and returns 0.
GT_FUNCTION(0x08AC7384u, func_08AC7384, Word, (Game &game, u32 object, u32 out_first, u32 out_second, u32 out_third)) {
    Frame frame(game, 0x30u);
    gt_libc_page_heap_heap_lock(game, object);
    const s32 status = signed_of(call_address(game, 0x08C7AB30u, {word(game, object + 0x2Cu), frame.at(0u), frame.at(4u), frame.at(8u)}).v0);
    u32 success = 0u;
    if (status >= 0) {
        const u32 second = word(game, frame.at(4u));
        const u32 third = word(game, frame.at(8u));
        const u32 first = word(game, frame.at(0u));
        success = 1u;
        put(game, out_first, first);
        put(game, out_second, second);
        put(game, out_third, third);
    } else {
        put8(game, object + 0x28u, 1u);
    }
    gt_libc_page_heap_heap_unlock(game, object);
    return success;
}

// Under the lock of the object a0, calls 0x08C7AB40 on its handle +0x2C with a1 and a2. Returns 0 on success (byte +0x29
// gets the flag), 1 for two specific error codes (*a2 cleared), 2 for any other error (byte +0x28 set).
GT_FUNCTION(0x08AC7548u, func_08AC7548, Word, (Game &game, u32 object, u32 buffer, u32 destination)) {
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, object);
    const u32 handle = word(game, object + 0x2Cu);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    const u32 status = call_address(game, 0x08C7AB40u, {handle, buffer, destination, frame.at(0u), frame.at(4u)}).v0;
    u32 answer = 0u;
    if (signed_of(status) >= 0) {
        put8(game, object + 0x29u, word(game, frame.at(0u)) != 0u ? 1u : 0u);
    } else if (status + 0x7F9CFFDDu < 2u) {
        put(game, destination, 0u);
        answer = 1u;
    } else {
        put8(game, object + 0x28u, 1u);
        answer = 2u;
    }
    gt_libc_page_heap_heap_unlock(game, object);
    return answer;
}

// Under the lock of the object a0, stores the byte a1 at +0x565 when the float +0x560 is zero.
GT_FUNCTION(0x08AC766Cu, func_08AC766C, Word, (Game &game, u32 object, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    const u32 mutex = object + 8u;
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, mutex);
        if (float_at(game, object + 0x560u) == 0.0f) put8(game, object + 0x565u, flag);
    }
    return static_cast<u32>(func_08B34B24(game, mutex));
}

// Under the lock of the object a0, sets the rate +0x560 of a running fade to 1 / f12 (64 for very short times), or clears
// the fade when its level +0x558 is not positive or the byte +0x565 is set.
GT_FUNCTION(0x08AC76E8u, func_08AC76E8, Void, (Game &game, u32 object, float duration)) {
    const u32 mutex = object + 8u;
    {
        Frame frame(game, 0x20u);
        func_08B34888(game, mutex);
        bool clear = float_at(game, object + 0x558u) <= 0.0f;
        if (!clear) {
            const u32 stopping = u8_at(game, object + 0x565u);
            if (stopping != 0u) {
                clear = true;
            } else {
                put_float(game, object + 0x55Cu, 0.0f);
                const float rate = 0.015625f < duration ? 1.0f / duration : 64.0f;
                put_float(game, object + 0x560u, rate);
            }
        }
        if (clear) {
            put(game, object + 0x558u, 0u);
            put(game, object + 0x55Cu, 0u);
            put(game, object + 0x560u, 0u);
            func_08AC766C(game, object, 0u);
        }
    }
    func_08B34B24(game, mutex);
}

// Under the lock of the object a0, advances the position +0x5A8 by a1; on reaching the end +0x5B4 it counts a loop at
// +0x5B8 and takes off the end plus the word +0x5B0.
GT_FUNCTION(0x08AC793Cu, func_08AC793C, Void, (Game &game, u32 object, u32 amount)) {
    const u32 mutex = object + 8u;
    u32 position = 0u;
    {
        Frame frame(game, 0x10u);
        func_08B34888(game, mutex);
        const u32 current = word(game, object + 0x5A8u);
        const u32 end = word(game, object + 0x5B4u);
        position = current + amount;
        if (signed_of(position) < signed_of(end)) {
        } else {
            const u32 loops = word(game, object + 0x5B8u) + 1u;
            const u32 length = end + word(game, object + 0x5B0u);
            position -= length;
            put(game, object + 0x5B8u, loops);
        }
        put(game, object + 0x5A8u, position);
    }
    func_08B34B24(game, mutex);
}

} // namespace gt::game
