// Structured rewrites of functions from 088DB3CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets entry a1's two row words (at a0 + a1 * 8) and lets 0x088E7F14 claim something for its car; if the claim is not -1 and the
// second count of a0 is below the first, the claim's flag byte is set to -1, then 0x088E7EBC runs on the car with -1.
GT_FUNCTION(0x088DB3CCu, func_088DB3CC, Void, (Game &game, u32 self, u32 index)) {
    u32 car = 0u;
    {
        Frame frame(game, 0x20u);
        const u32 row = self + index * 8u;
        const u32 cars = word(game, self + 0xC0u);
        put(game, row + 0x5Cu, 0u);
        car = cars + index * 760u;
        put(game, row + 0x58u, 0u);
        const u32 claim = func_088E7F14(game, car);
        if (claim == 0xFFFFFFFFu) return;
        const s32 first = signed_of(func_088D9F80(game, self));
        const s32 second = signed_of(func_088DAA8C(game, self));
        if (second < first) {
            const u32 flags = claim + word(game, self + 0x130u);
            put8(game, flags + 0x50u, 0xFFFFFFFFu);
        }
    }
    func_088E7EBC(game, car, 0xFFFFFFFFu);
}

// Hands driver a0 (its first byte is the car index) over to owner a2: sets the car up from the parameters at a1 and records them in
// the driver's slot under the owner's lock. With no driver or index -1 it goes to the owner's callback at +0x118 instead.
GT_FUNCTION(0x088DB990u, func_088DB990, Word, (Game &game, u32 driver, u32 params, u32 owner)) {
    if (driver == 0u) {
        return call_address(game, word(game, owner + 0x118u), {0xFFFFFFFFu, params, owner}).v0;
    }
    const s32 index = s8_at(game, driver);
    const u32 car_offset = static_cast<u32>(index) * 760u;
    if (index == -1) {
        return call_address(game, word(game, owner + 0x118u), {0xFFFFFFFFu, params, static_cast<u32>(index)}).v0;
    }
    u32 car = 0u;
    {
        Frame frame(game, 0x20u);
        const u32 lock = owner + 0xC8u;
        const s32 index = s8_at(game, driver);
        const u32 car_offset = static_cast<u32>(index) * 760u;
        if (index == -1) {
            frame.close();
            return call_address(game, word(game, owner + 0x118u), {0xFFFFFFFFu, params, static_cast<u32>(index)}).v0;
        }
        const u32 cars = word(game, owner + 0xC0u);
        const u32 field_C = word(game, params + 0xCu);
        const u32 field_8 = word(game, params + 8u);
        car = cars + car_offset;
        func_088E7E94(game, car, field_8, field_C);
        func_088E7F94(game, car, word(game, params), driver, word(game, params + 0x14u));
        const s32 slot_index = s8_at(game, driver);
        const u32 slot = word(game, owner + 0x77Cu) + static_cast<u32>(slot_index) * 56u;
        gt_libc_page_heap_heap_lock(game, lock);
        const u32 car_index = static_cast<u32>(s8_at(game, driver));
        put(game, slot + 0x20u, car_index);
        put(game, slot + 0x1Cu, word(game, owner + 0xC0u) + car_index * 760u);
        put(game, slot + 0x24u, word(game, owner + 0x118u));
        const u32 value_0 = word(game, params);
        const u32 value_4 = word(game, params + 4u);
        const u32 value_8 = word(game, params + 8u);
        const u32 value_18 = word(game, params + 0x18u);
        const u32 value_C = word(game, params + 0xCu);
        const u32 value_10 = word(game, params + 0x10u);
        const u32 value_14 = word(game, params + 0x14u);
        put(game, slot, value_0);
        put(game, slot + 4u, value_4);
        put(game, slot + 8u, value_8);
        put(game, slot + 0x28u, owner);
        put(game, slot + 0xCu, value_C);
        put(game, slot + 0x10u, value_10);
        put(game, slot + 0x14u, value_14);
        put(game, slot + 0x18u, value_18);
        put(game, slot + 0x30u, 0xFFFFFFFFu);
        put(game, slot + 0x34u, 0xFFFFFFFFu);
        put8(game, slot + 0x2Cu, 0u);
        gt_libc_page_heap_heap_unlock(game, lock);
    }
    return func_088E8A84(game, car, 0u);
}

// Moves entry a1 of the byte table at a0 to place a2: unless it is there already, entry a3 (-1: a1 itself) takes over its
// occupant byte at +0x54, swapping with the previous occupant, and a2 is stored at +0x58.
GT_FUNCTION(0x088DC180u, func_088DC180, Void, (Game &game, u32 table, u32 index, u32 place, u32 entry)) {
    const u32 row = index + table;
    const s32 current = s8_at(game, row + 0x58u);
    if (entry == 0xFFFFFFFFu) entry = index;
    if (static_cast<u32>(current) == place) return;
    const s32 occupant = s8_at(game, row + 0x54u);
    if (entry != static_cast<u32>(occupant)) {
        const u32 other = static_cast<u32>(occupant) + table;
        put8(game, other + 0x54u, static_cast<u32>(occupant));
        put8(game, other + 0x58u, 0u);
        put8(game, row + 0x54u, entry);
    }
    put8(game, row + 0x58u, place);
}

// Asks 0x088DC858 about entry a0 of object a1; when it answers nonzero, 0x088E4DFC fills stack buffers from the object's +0x640
// and 0x088D2594 passes them to its +0x618. Marks byte +0x28 of the object.
GT_FUNCTION(0x088DCF58u, func_088DCF58, Word, (Game &game, u32 index, u32 self)) {
    Frame frame(game, 0x60u);
    const u32 wanted = func_088DC858(game, self, index);
    if (wanted != 0u) {
        const u32 source = word(game, self + 0x640u);
        const u32 target = word(game, self + 0x618u);
        func_088E4DFC(game, source, frame.at(0u), frame.at(8u), frame.at(4u), frame.at(0x10u));
        func_088D2594(game, target, word(game, frame.at(8u)), frame.at(0x10u));
    }
    put8(game, self + 0x28u, 1u);
    return 1u;
}

// Runs 0x088DD144 on every entry of race a0 (kind from 0x088D636C, visible unless its car says otherwise), then goes to
// 0x088E96F4.
GT_FUNCTION(0x088DD7D8u, func_088DD7D8, Void, (Game &game, u32 self)) {
    u32 index = 0u;
    {
        Frame frame(game, 0x20u);
        for (; signed_of(index) < signed_of(func_088D9F80(game, self)); ++index) {
            const u32 kind = func_088D636C(game, self + 4u, index);
            const u32 hidden = func_088E85E8(game, word(game, self + 0xC0u) + index * 760u);
            func_088DD144(game, self, index, kind, hidden, 0u);
        }
          // the failed `index < count` test
    }
    func_088E96F4(game, self);
}

// Takes the next free car of race a0, searching round from the slot at +0xC4: returns its index, or -1 when every one is refused.
GT_FUNCTION(0x088DE5F4u, func_088DE5F4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_088DE24C(game, self, 1u, 0u);
    const s32 count = signed_of(func_088D9F80(game, self));
    u32 found = 0xFFFFFFFFu;
    if (count > 0) {
        for (s32 step = 0; step != count;) {
            const u32 cursor = word(game, self + 0xC4u);
            const u32 cars = word(game, self + 0xC0u);
            const s32 slot = signed_of(static_cast<u32>(step) + cursor) % count;
            ++step;
            const u32 car = cars + static_cast<u32>(slot) * 760u;
            if (func_088E7F6C(game, car) != 0u) continue;
            const u32 source = word(game, self + 0x640u);
            if (source != 0u && func_088E4B48(game, source, static_cast<u32>(slot)) != 0u) continue;
            func_088E8A84(game, car, 0u);
            func_088E7F1C(game, car);
            put(game, self + 0xC4u, static_cast<u32>((slot + 1) % count));
            found = static_cast<u32>(slot);
            break;
        }
    }
    func_088D9BBC(game, self, 0u, 0u);
    return found;
}

// Restarts race a0: every car with byte +0x2B4 set that 0x088E85E8 accepts gets the race's 64-bit value at +0x90 converted into
// +0x2D0, then the attached objects are told and bytes +0x21 and +0x1E cleared.
GT_FUNCTION(0x088DE740u, func_088DE740, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_088D6FD4(game, self, 0u, 0u, 0xFFFFFFFFu);
    u32 offset = 0u;
    for (s32 index = 0; index < signed_of(func_088D9F80(game, self)); ++index) {
        const u32 car = offset + word(game, self + 0xC0u);
        func_088DE24C(game, self, 1u, 0u);
        const u32 pending = u8_at(game, car + 0x2B4u);
        offset += 0x2F8u;
        if (pending != 0u && func_088E85E8(game, car) != 0u) {
            put(game, car + 0x2C8u, 1u);
            const u32 low = word(game, self + 0x90u);
            const u32 high = word(game, self + 0x94u);
            const u64 time = func_088D9C24(game, self, 0u, low, high);
            put(game, car + 0x2D0u, static_cast<u32>(time));
            put(game, car + 0x2D4u, static_cast<u32>(time >> 32));
            put8(game, car + 0x2B4u, 0u);
        }
        func_088D9BBC(game, self, 0u, 0u);
    }
      // the failed `index < count` test
    const u32 held = word(game, self + 0x594u);
    if (held != 0u) func_088E7690(game);
    func_088DC1B8(game, self, 3u);
    const u32 view = word(game, self + 0x148u);
    call_virtual(game, view, 0x6Cu, {view});
    const u32 board = word(game, self + 0x14Cu);
    if (board != 0u) call_virtual(game, board, 0x18u, {board});
    put8(game, self + 0x21u, 0u);
    put8(game, self + 0x1Eu, 0u);
}

} // namespace gt::game
