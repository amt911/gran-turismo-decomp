// Structured rewrites of functions from 08865FF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Per-frame update of the object in a0: decides from 0x088DE9CC / 0x088D9CCC (and, with byte +0x19, the state of 0x0892BB10)
// whether to run an action and which of two kinds, then reports it to 0x088936A4 when word +0x10 is set.
GT_FUNCTION(0x08865FF4u, func_08865FF4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0xC0u);
    const u32 object = word(game, self + 8u);
    if (object == 0u) return;
    const u32 enabled = u8_at(game, self + 0x18u);
    if (enabled == 0u) return;
    const u32 owner = word(game, self + 4u);
    if (owner == 0u) return;
    const u32 uses_state = u8_at(game, self + 0x19u);
    bool run = false;
    u32 kind = 0u;
    if (uses_state != 0u) {
        const u32 state = func_0892BB10(game, owner);
        const u32 state_flags = word(game, state + 0x20u);
        const u32 changed = state_flags & (state_flags ^ word(game, self + 0x1Cu));
        run = bit_field(changed, 7u, 1u) != 0u;
        const u32 state_value = word(game, state + 0x28u);
        if (run) {
            if (func_088DE9CC(game, word(game, self + 8u)) != 0u) {
                const u32 field_24 = u8_at(game, self + 0x24u);
                kind = field_24 == 0u ? 1u : 0u;
            } else {
                kind = func_088D9CCC(game, word(game, self + 8u)) != 0u ? 0u : 1u;
            }
        }
        put(game, self + 0x1Cu, state_flags);
        put(game, self + 0x20u, state_value);
    } else {
        if (func_088DE9CC(game, object) != 0u) {
            const u32 field_24 = u8_at(game, self + 0x24u);
            run = field_24 != 0u;
        } else {
            run = func_088D9CCC(game, word(game, self + 8u)) != 0u;
        }
        put(game, self + 0x1Cu, 0u);
        put(game, self + 0x20u, 0u);
    }
    if (!run) return;
    if (func_088DA0BC(game, word(game, self + 8u)) == 0u) return;
    if (func_088DE9CC(game, word(game, self + 8u)) != 0u) {
        func_08865F7C(game, self, kind);
    } else {
        func_088D7744(game, word(game, self + 8u), kind);
    }
    const u32 listener = word(game, self + 0x10u);
    if (listener == 0u) return;
    const u32 target = word(game, self + 8u);
    put8(game, frame.at(8u), kind);
    put(game, frame.at(0u), 0u);
    const u32 answer = func_088DE9CC(game, target);
    const u32 receiver = word(game, self + 0x10u);
    put8(game, frame.at(9u), answer);
    func_088936A4(game, receiver, frame.at(0u));
}

// a0 = phase, a1 = priority: at priority 0xFFFF, phase 1 jumps to 0x08B28DCC and phase 0 to 0x08B28DC4 for the object at 0x08CE2DCC.
GT_FUNCTION(0x088664B4u, func_088664B4, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08B28DCC(game, 0x08CE2DCCu);
    } else if (phase == 0u) {
        if (priority == 0xFFFFu) return func_08B28DC4(game, 0x08CE2DCCu);
    }
    return 0xFFFFu;
}

// a0 = owner, a1 = source object: for each row of the table 0x08893788 returns, asks the source (virtual +0x1C) for the row's
// item, lets the item fill a stack buffer (virtual +0x10) and hands it to 0x088679D4 with the row's float and 0x80-byte cell.
GT_FUNCTION(0x08867D0Cu, func_08867D0C, Void, (Game &game, u32 owner, u32 source)) {
    Frame frame(game, 0x40u);
    const u32 table = func_08893788(game, owner + 0x600u);
    const s32 count = s32_at(game, table + 0x263Cu);
    for (s32 i = 0; i < count; ++i) {
        const u32 row = table + static_cast<u32>(i) * 4u;
        const u32 cell = table + 0x230Cu + static_cast<u32>(i) * 0x80u;
        const u32 key = word(game, row + 0x22F4u);
        const float amount = float_at(game, row + 0x22C4u);
        const u32 item = call_virtual(game, source, 0x1Cu, {source, key}).v0;
        if (item != 0u) {
            const u32 methods = word(game, item);
            low_word_before(game, methods);
            call_address(game, word(game, methods + 0x10u), {item, frame.at(0u)});
            func_088679D4(game, owner, frame.at(0u), cell, 50.0f, amount, 1.0f);
        }
    }
}

// Calls 0x08869CCC and 0x08869CE8 with 0 on the member at a0 + 0x1B0, then jumps to 0x08869148(a0).
GT_FUNCTION(0x088691D8u, func_088691D8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08869CCC(game, self + 0x1B0u, 0u);
        func_08869CE8(game, self + 0x1B0u, 0u);
    }
    func_08869148(game, self);
}

// Under the lock of a0, looks up an object by (a1, a2) in the member at +0x1B0 and returns its virtual +0x18, or 0 without one.
GT_FUNCTION(0x088693CCu, func_088693CC, Word, (Game &game, u32 self, u32 first_key, u32 second_key)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, self);
    const u32 object = func_0886A020(game, self + 0x1B0u, first_key, second_key);
    u32 answer = 0u;
    if (object != 0u) answer = call_virtual(game, object, 0x18u, {object}).v0;
    gt_libc_page_heap_heap_unlock(game, self);
    return answer;
}

// a0 = this: resets the member at +0x90, reloads it from the source at +0x1B0 when 0x08869E84 says so, then builds a 0x30-byte
// description of it for 0x089098B8 and passes it to the listener at +0x1C0 (virtual +0x30), refreshed under the lock.
GT_FUNCTION(0x08869514u, func_08869514, Void, (Game &game, u32 self)) {
    const u32 state = self + 0x90u;
    const u32 source = self + 0x1B0u;
    Frame frame(game, 0x50u);
    func_0890B56C(game, state);
    func_0890B3D8(game, state);
    if (func_08869E84(game, source, 0u) != 0u) {
        const u32 data = func_08869EC0(game, source, 0u);
        const u32 count = func_08869ECC(game, source, 0u);
        func_0890B3E0(game, state, data, 0u, 1.0f);
        put(game, state + 0x30u, count);
        if (count != 0u) {
            const u32 field_8 = word(game, state + 8u);
            const u32 field_20 = word(game, state + 0x20u);
            func_0890B00C(game);
        }
    }
    const u32 field_E0 = word(game, state + 0xE0u);
    const u32 current = func_08869ECC(game, source, 0u);
    // All loads come before the first store into the record.
    const u32 field_28 = word(game, state + 0x28u);
    const u32 field_20 = word(game, state + 0x20u);
    const u32 field_8 = word(game, state + 8u);
    const u32 field_10 = word(game, state + 0x10u);
    const u32 field_18 = word(game, state + 0x18u);
    put(game, frame.at(4u), field_20);
    put(game, frame.at(8u), field_8);
    put(game, frame.at(0xCu), field_10);
    put(game, frame.at(0x10u), field_18);
    put(game, frame.at(0x14u), field_28);
    put(game, frame.at(0x18u), current);
    put(game, frame.at(0u), self + 0x1A0u);
    put(game, frame.at(0x24u), field_E0);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x20u), 0u);
    put8(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    func_089098B8(game, frame.at(0u), 0u);
    const u32 listener = word(game, self + 0x1C0u);
    call_virtual(game, listener, 0x30u, {listener, frame.at(0u)});
    gt_libc_page_heap_heap_lock(game, self);
    const u32 locked_listener = word(game, self + 0x1C0u);
    call_virtual(game, locked_listener, 0x14u, {locked_listener});
    gt_libc_page_heap_heap_unlock(game, self);
    const u32 last_listener = word(game, self + 0x1C0u);
    call_virtual(game, last_listener, 0x30u, {last_listener, 0u});
}

// Jumps to 0x0886B9AC for the member at +0x4238 of the object in word +4 of a0, with 0 and the constant at 0x08C9F654.
GT_FUNCTION(0x08869D58u, func_08869D58, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 4u);
    return func_0886B9AC(game, object + 0x4238u, 0u, 0x08C9F654u);
}

// a0 = this, a1 = text, a2 = flag byte. With the flag, appends the text to the 128-entry ring (0x84 bytes each) of the object
// in word +4, under its lock, unless the ring is full; without it, jumps to 0x088750C8 for the member at +8.
GT_FUNCTION(0x0886A074u, func_0886A074, Void, (Game &game, u32 self, u32 text, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    if (flag == 0u) {
        const u32 member_owner = word(game, self + 4u);
        func_088750C8(game, member_owner + 8u, text);
        return;
    }
    u32 mutex = 0u;
    {
        Frame frame(game, 0x20u);
        const u32 owner = word(game, self + 4u);
        mutex = owner + 0x4210u;
        const u32 ring = owner + 0xCu;
        gt_libc_page_heap_heap_lock(game, mutex);
        const u32 index = u16_at(game, ring + 0x4200u);
        const u32 read_index = u16_at(game, ring + 0x4202u);
        const u32 offset = index * 0x84u;
        const u32 entry = ring + offset;
        const u32 next = (index + 1u) & 0x7Fu;
        if (read_index != next) {
            put8(game, entry + 4u, 1u);
            func_08B7C830(game, entry + 5u, text, 0x7Eu);
            put(game, entry, 0u);
            put16(game, ring + 0x4200u, next);
        }
    }
    gt_libc_page_heap_heap_unlock(game, mutex);
}

// Constructor of the object in a0: vtable 0x08CBF680, a new 0x4244-byte block at +4 and the static instance 0x08D752D8 at +8,
// which is set up on first use (guard byte at 0x08D752D0).
GT_FUNCTION(0x0886A658u, func_0886A658, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    put(game, object, 0x08CBF680u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x4244u));
    func_0886A5C8(game, block);
    put(game, object + 4u, block);
    const s32 initialised = s8_at(game, 0x08D752D0u);
    if (initialised == 0) {
        if (static_cast<u32>(func_08B6441C(game, 0x08D752D0u)) != 0u) {
            put(game, 0x08D752D8u, 0x08CBF690u);
            func_08B64494(game, 0x08D752D0u);
        }
    }
    put(game, object + 8u, 0x08D752D8u);
}

// a0 = this, a1 = index, a2 = value: stores the value in the array at +0x10 and forwards (index, value) to the virtual +0x14
// of each of the eight children at +0x24.
GT_FUNCTION(0x0886A8B8u, func_0886A8B8, Word, (Game &game, u32 self, u32 index, u32 value)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    result = self + index * 4u;
    put(game, self + index * 4u + 0x10u, value);
    for (u32 i = 0u; i < 8u; ++i) {
        const u32 child = word(game, self + 0x24u + i * 4u);
        result = child;
        if (child != 0u) {
            const u32 methods = word(game, child);
            low_word_before(game, methods);
            result = call_address(game, word(game, methods + 0x14u), {child, index, value}).v0;
        }
    }
    return result;
}

// a0 = this, a1 = index: removes child `index` (below 8) at +0x24: its virtual +0x14 with (0..2, 0), then 0x0887E1C8, then null.
GT_FUNCTION(0x0886AA0Cu, func_0886AA0C, Void, (Game &game, u32 self, u32 index)) {
    Frame frame(game, 0x20u);
    if (index >= 8u) {
        return;
    }
    const u32 slot = self + index * 4u;
    const u32 child = word(game, slot + 0x24u);
    if (child != 0u) {
        for (u32 channel = 0u; channel < 3u; ++channel) {
            const u32 object = word(game, slot + 0x24u);
            call_virtual(game, object, 0x14u, {object, channel, 0u});
        }
        func_0887E1C8(game, word(game, slot + 0x24u), 0u);
    }
    put(game, slot + 0x24u, 0u);
}

// a0 = this, a1 = flag byte: passes the three parts of the member at +0x1C to this's virtual +8, refreshes +4 and +0x64 from
// that member and stores the flag at +0x20.
GT_FUNCTION(0x0886ADECu, func_0886ADEC, Void, (Game &game, u32 self, u32 a1)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 methods = word(game, self);
        const u32 member = word(game, self + 0x1Cu);
        const u32 method = word(game, methods + 8u);
        const u32 part = func_0886AF70(game, member, i);
        call_address(game, method, {self, i, part});
    }
    func_0886BD48(game, word(game, self + 0x1Cu), self + 4u);
    const u32 object = func_0886B438(game, word(game, self + 0x1Cu));
    func_0887D33C(game, object, self + 0x64u);
    put8(game, self + 0x20u, flag);
}

} // namespace gt::game
