// Structured rewrites of functions from 088DB3CC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DB3CC {

using namespace gt::game::structured;

// Resets entry a1's two row words (at a0 + a1 * 8) and lets 0x088E7F14 claim something for its car; if the claim is not -1 and the
// second count of a0 is below the first, the claim's flag byte is set to -1, then 0x088E7EBC runs on the car with -1.
void func_088DB3CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 car = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 row = self + index * 8u;
        const u32 cars = word(rt, self + 0xC0u);
        put(rt, row + 0x5Cu, 0u);
        car = cars + index * 760u;
        put(rt, row + 0x58u, 0u);
        give(ctx, 0u);
        const u32 claim = call(rt, ctx, 0x088E7F14u, {car, row});
        if (claim == 0xFFFFFFFFu) return;
        const s32 first = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
        const s32 second = signed_of(call(rt, ctx, 0x088DAA8Cu, {self}));
        if (second < first) {
            const u32 flags = claim + word(rt, self + 0x130u);
            put8(rt, flags + 0x50u, 0xFFFFFFFFu);
            give(ctx, flags);
        }
    }
    tail_call(ctx, 0x088E7EBCu, {car, 0xFFFFFFFFu});
}

// Hands driver a0 (its first byte is the car index) over to owner a2: sets the car up from the parameters at a1 and records them in
// the driver's slot under the owner's lock. With no driver or index -1 it goes to the owner's callback at +0x118 instead.
void func_088DB990(Runtime &rt, AllegrexContext &ctx) {
    const u32 driver = argument(ctx, 0);
    const u32 params = argument(ctx, 1);
    const u32 owner = argument(ctx, 2);
    if (driver == 0u) {
        tail_call(ctx, word(rt, owner + 0x118u), {0xFFFFFFFFu, params, owner});
        return;
    }
    const s32 index = s8_at(rt, driver);
    const u32 car_offset = static_cast<u32>(index) * 760u;
    give(ctx, car_offset);
    if (index == -1) {
        tail_call(ctx, word(rt, owner + 0x118u), {0xFFFFFFFFu, params, static_cast<u32>(index)});
        return;
    }
    u32 car = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 lock = owner + 0xC8u;
        const s32 index = s8_at(rt, driver);
        const u32 car_offset = static_cast<u32>(index) * 760u;
        give(ctx, car_offset);
        if (index == -1) {
            tail_call(ctx, word(rt, owner + 0x118u), {0xFFFFFFFFu, params, static_cast<u32>(index)});
            return;
        }
        const u32 cars = word(rt, owner + 0xC0u);
        const u32 field_C = word(rt, params + 0xCu);
        const u32 field_8 = word(rt, params + 8u);
        car = cars + car_offset;
        call(rt, ctx, 0x088E7E94u, {car, field_8, field_C});
        call(rt, ctx, 0x088E7F94u, {car, word(rt, params), driver, word(rt, params + 0x14u)});
        const s32 slot_index = s8_at(rt, driver);
        const u32 slot = word(rt, owner + 0x77Cu) + static_cast<u32>(slot_index) * 56u;
        give(ctx, static_cast<u32>(slot_index) * 56u);
        call(rt, ctx, guest::heap_lock, {lock});
        const u32 car_index = static_cast<u32>(s8_at(rt, driver));
        put(rt, slot + 0x20u, car_index);
        put(rt, slot + 0x1Cu, word(rt, owner + 0xC0u) + car_index * 760u);
        put(rt, slot + 0x24u, word(rt, owner + 0x118u));
        const u32 value_0 = word(rt, params);
        const u32 value_4 = word(rt, params + 4u);
        const u32 value_8 = word(rt, params + 8u);
        const u32 value_18 = word(rt, params + 0x18u);
        const u32 value_C = word(rt, params + 0xCu);
        const u32 value_10 = word(rt, params + 0x10u);
        const u32 value_14 = word(rt, params + 0x14u);
        put(rt, slot, value_0);
        put(rt, slot + 4u, value_4);
        put(rt, slot + 8u, value_8);
        put(rt, slot + 0x28u, owner);
        put(rt, slot + 0xCu, value_C);
        put(rt, slot + 0x10u, value_10);
        put(rt, slot + 0x14u, value_14);
        put(rt, slot + 0x18u, value_18);
        put(rt, slot + 0x30u, 0xFFFFFFFFu);
        put(rt, slot + 0x34u, 0xFFFFFFFFu);
        put8(rt, slot + 0x2Cu, 0u);
        give(ctx, 0xFFFFFFFFu);
        call(rt, ctx, guest::heap_unlock, {lock});
    }
    tail_call(ctx, 0x088E8A84u, {car, 0u});
}

// Moves entry a1 of the byte table at a0 to place a2: unless it is there already, entry a3 (-1: a1 itself) takes over its
// occupant byte at +0x54, swapping with the previous occupant, and a2 is stored at +0x58.
void func_088DC180(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 place = argument(ctx, 2);
    u32 entry = argument(ctx, 3);
    const u32 row = index + table;
    const s32 current = s8_at(rt, row + 0x58u);
    give(ctx, ~entry);
    if (entry == 0xFFFFFFFFu) entry = index;
    if (static_cast<u32>(current) == place) return;
    const s32 occupant = s8_at(rt, row + 0x54u);
    give(ctx, static_cast<u32>(occupant));
    if (entry != static_cast<u32>(occupant)) {
        const u32 other = static_cast<u32>(occupant) + table;
        put8(rt, other + 0x54u, static_cast<u32>(occupant));
        put8(rt, other + 0x58u, 0u);
        put8(rt, row + 0x54u, entry);
    }
    put8(rt, row + 0x58u, place);
}

// Asks 0x088DC858 about entry a0 of object a1; when it answers nonzero, 0x088E4DFC fills stack buffers from the object's +0x640
// and 0x088D2594 passes them to its +0x618. Marks byte +0x28 of the object.
void func_088DCF58(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 self = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 wanted = call(rt, ctx, 0x088DC858u, {self, index, argument(ctx, 2), argument(ctx, 3)});
    if (wanted != 0u) {
        const u32 source = word(rt, self + 0x640u);
        const u32 target = word(rt, self + 0x618u);
        call(rt, ctx, 0x088E4DFCu, {source, frame.at(0u), frame.at(8u), frame.at(4u), frame.at(0x10u)});
        call(rt, ctx, 0x088D2594u, {target, word(rt, frame.at(8u)), frame.at(0x10u)});
    }
    put8(rt, self + 0x28u, 1u);
    give(ctx, 1u);
}

// Sets up the car and screen of entry a1 of race a0: a2 is the kind passed to the info builder (replaced for start type 2),
// a3 (byte) skips the on-screen updates and t0 (byte) skips the last view notification.
void func_088DD144(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 kind = argument(ctx, 2);
    const u32 hidden = argument(ctx, 3) & 0xFFu;
    const u32 quiet = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0xA0u);
    const u32 car = word(rt, self + 0xC0u) + index * 760u;
    call(rt, ctx, 0x088E7F1Cu, {car});
    if (call(rt, ctx, 0x088E8920u, {car, hidden}) == 0u) return;

    const u32 race = self + 4u;
    u32 mode = call(rt, ctx, guest::start_type, {race});
    const u32 entry = call(rt, ctx, 0x088F8D58u, {word(rt, self + 0x14Cu), index});
    const u32 is_one = word(rt, car + 0x1Cu) == 1u ? 1u : 0u;
    u32 full = 1u;
    if (call(rt, ctx, guest::race_type, {race}) != 0u) {
        full = u8_at(rt, word(rt, self + 0x130u) + 0x18u) != 0u ? 1u : 0u;
    }
    if (is_one != 0u) {
        const u32 source = word(rt, self + 0x640u);
        if (source != 0u && call_wide(rt, ctx, 0x088E4860u, {source, index}) != 0u) full = 1u;
    }
    const u32 info = frame.at(0x24u);
    const u32 info_2 = frame.at(0x30u);
    call(rt, ctx, 0x088D2F9Cu, {info});
    s32 laps = 0;
    if (is_one == 0u || full != 0u) {
        mode = call(rt, ctx, guest::start_type, {race});
        if (mode == 2u && call(rt, ctx, guest::race_type, {race}) == 1u) {
            mode = call(rt, ctx, 0x088DB2C8u, {self, index}) == 0u ? 1u : 2u;
        }
        if (mode == 0u || mode == 10u || mode == 13u || mode == 14u) {
            call(rt, ctx, 0x088E8A44u, {car, 1u});
        } else if (mode == 2u) {
            call(rt, ctx, 0x088E8A44u, {car, 3u});
            kind = call(rt, ctx, 0x088E7F14u, {car});
        } else {
            call(rt, ctx, 0x088E8A44u, {car, 7u});
        }
        call(rt, ctx, 0x088D414Cu, {frame.at(0u), word(rt, self + 0x620u), kind, mode});
        call(rt, ctx, 0x088D2FC8u, {info, frame.at(0u)});
        laps = s32_at(rt, frame.at(0x40u));
        call(rt, ctx, 0x088E7FA4u, {car, info, info_2});
    } else {
        call(rt, ctx, 0x088E7FECu, {car, info, info_2});
    }
    call(rt, ctx, 0x088E8CC0u, {car});
    put8(rt, word(rt, self + 0x598u) + index * 8u, 1u);
    if (hidden == 0u) {
        const u32 view = word(rt, self + 0x148u);
        call_virtual(rt, ctx, view, 0x24u, {view, index});
    }

    const u32 screen = word(rt, self + 0x130u);
    const u32 cars = word(rt, self + 0xC0u);
    const u32 view = word(rt, self + 0x148u);
    const s32 other = s8_at(rt, index + screen + 0x54u);
    const u32 view_table = word(rt, view);
    const u32 other_state = word(rt, static_cast<u32>(other) * 760u + cars + 0x1Cu);
    const u32 pick = call(rt, ctx, 0x088DD0E4u, {self, index});
    const u32 other_is_one = other_state == 1u ? 1u : 0u;
    call(rt, ctx, word(rt, view_table + 0x30u),
         {view, index, info, info_2, other_is_one, pick, entry, word(rt, self + 0x5D0u)});

    if (mode != 12u && laps > 0) {
        const u32 board = word(rt, self + 0x14Cu);
        const float shown_speed = float_at(rt, frame.at(0x3Cu));
        const s32 limit = signed_of(call_virtual(rt, ctx, board, 0x34u, {board, index}, {shown_speed}));
        if (limit > 0) laps = limit < laps ? limit : laps;
        const float speed = static_cast<float>(laps) * float_of(0x3E8E38E4u);
        const u32 target = word(rt, self + 0x148u);
        call_virtual(rt, ctx, target, 0x44u, {target, index}, {speed});
    }
    const u32 found = call(rt, ctx, 0x088F8D58u, {word(rt, self + 0x14Cu), index});
    if (found != 0u) put(rt, found + 0x10u, 0u);
    const u32 sound = word(rt, car + 0xCu);
    call(rt, ctx, 0x088DA704u, {self, index});
    call(rt, ctx, 0x088DA74Cu, {self, index});
    if (s32_at(rt, car + 0x1FCu) < -1) {
        call_virtual(rt, ctx, sound, 0x60u, {sound});
        call(rt, ctx, 0x088DA964u, {self, index});
    }
    const u32 clock_source = word(rt, self + 0x14u);
    const u32 timer = word(rt, self + 0x618u);
    const u32 clock = call(rt, ctx, 0x088FE518u, {clock_source});
    const float level = float_at(rt, frame.at(0x3Cu));
    u32 running = 1u;
    if (call(rt, ctx, guest::race_type, {race}) != 1u) {
        running = call(rt, ctx, guest::race_type, {race}) == 2u ? 1u : 0u;
    }
    call(rt, ctx, 0x088E9054u, {car, timer, clock, running}, {level});

    if (hidden == 0u) {
        const u32 board = word(rt, self + 0x14Cu);
        call_virtual(rt, ctx, board, 8u, {board, index});
        const u32 overlay = word(rt, self + 0x5CCu);
        if (overlay != 0u) call_virtual(rt, ctx, overlay, 0x14u, {overlay, index});
    }
    if (word(rt, self + 0x5CCu) != 0u) {
        u32 penalty = call(rt, ctx, guest::penalty_level, {race});
        const u32 target = call(rt, ctx, 0x088DA588u, {self, index});
        if (is_one != 0u || target == 0u || call_virtual(rt, ctx, target, 0x58u, {target}) == 0u) penalty = 0u;
        const u32 overlay = word(rt, self + 0x5CCu);
        call_virtual(rt, ctx, overlay, 0x28u, {overlay, index, penalty});
        const u32 again = word(rt, self + 0x5CCu);
        call_virtual(rt, ctx, again, 0x20u, {again, index});
    }
    const u32 clock_owner = word(rt, self + 0x14u);
    const u32 count = call(rt, ctx, 0x088DAA84u, {self});
    call(rt, ctx, 0x088E8C88u, {car, clock_owner, index, count});
    if (call(rt, ctx, 0x088D5D34u, {race}) != 0xFFFFFFFFu) {
        const u64 time = call_wide(rt, ctx, 0x088D9C70u, {self});
        call(rt, ctx, 0x088E84B8u, {car, 0u, static_cast<u32>(time), static_cast<u32>(time >> 32)});
    }
    const u32 marker = word(rt, self + 0x134u);
    if (marker != 0u && hidden == 0u) {
        const u32 table = word(rt, marker);
        const u32 field_C = word(rt, car + 0xCu);
        const u32 function = word(rt, table + 0x10u);
        give(ctx, table);
        call(rt, ctx, function, {marker, index, is_one, field_C, entry});
    }
    const u32 driver = call(rt, ctx, 0x088DA588u, {self, index});
    if (driver != 0u && call(rt, ctx, 0x088DC858u, {self, index}) == 0u &&
        call_virtual(rt, ctx, driver, 0x58u, {driver}) != 0u) {
        const u32 audio = call(rt, ctx, 0x088CBFD4u);
        call(rt, ctx, 0x088CB3A4u, {audio});
    }
    if (call(rt, ctx, 0x088DA0BCu, {self}) == 0u || quiet != 0u) return;
    const u32 view_now = word(rt, self + 0x148u);
    const u32 state = word(rt, car + 0x1Cu);
    const u32 table = word(rt, view_now);
    const u32 state_is_one = state == 1u ? 1u : 0u;
    const u32 function = word(rt, table + 0x3Cu);
    give(ctx, table);
    call(rt, ctx, function, {view_now, index, state_is_one, driver});
}

// Runs 0x088DD144 on every entry of race a0 (kind from 0x088D636C, visible unless its car says otherwise), then goes to
// 0x088E96F4.
void func_088DD7D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 index = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        for (; signed_of(index) < signed_of(call(rt, ctx, 0x088D9F80u, {self})); ++index) {
            const u32 kind = call(rt, ctx, 0x088D636Cu, {self + 4u, index});
            const u32 hidden = call(rt, ctx, 0x088E85E8u, {word(rt, self + 0xC0u) + index * 760u});
            call(rt, ctx, 0x088DD144u, {self, index, kind, hidden, 0u});
        }
        give(ctx, 0u);  // the failed `index < count` test
    }
    tail_call(ctx, 0x088E96F4u, {self, index});
}

// Takes the next free car of race a0, searching round from the slot at +0xC4: returns its index, or -1 when every one is refused.
void func_088DE5F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088DE24Cu, {self, 1u, 0u});
    const s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
    u32 found = 0xFFFFFFFFu;
    if (count > 0) {
        for (s32 step = 0; step != count;) {
            const u32 cursor = word(rt, self + 0xC4u);
            const u32 cars = word(rt, self + 0xC0u);
            const s32 slot = signed_of(static_cast<u32>(step) + cursor) % count;
            ++step;
            const u32 car = cars + static_cast<u32>(slot) * 760u;
            if (call(rt, ctx, 0x088E7F6Cu, {car}) != 0u) continue;
            const u32 source = word(rt, self + 0x640u);
            if (source != 0u && call(rt, ctx, 0x088E4B48u, {source, static_cast<u32>(slot)}) != 0u) continue;
            call(rt, ctx, 0x088E8A84u, {car, 0u});
            call(rt, ctx, 0x088E7F1Cu, {car});
            put(rt, self + 0xC4u, static_cast<u32>((slot + 1) % count));
            found = static_cast<u32>(slot);
            break;
        }
    }
    call(rt, ctx, 0x088D9BBCu, {self, 0u, 0u});
    give(ctx, found);
}

// Restarts race a0: every car with byte +0x2B4 set that 0x088E85E8 accepts gets the race's 64-bit value at +0x90 converted into
// +0x2D0, then the attached objects are told and bytes +0x21 and +0x1E cleared.
void func_088DE740(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088D6FD4u, {self, 0u, 0u, 0xFFFFFFFFu});
    u32 offset = 0u;
    for (s32 index = 0; index < signed_of(call(rt, ctx, 0x088D9F80u, {self})); ++index) {
        const u32 car = offset + word(rt, self + 0xC0u);
        call(rt, ctx, 0x088DE24Cu, {self, 1u, 0u});
        const u32 pending = u8_at(rt, car + 0x2B4u);
        offset += 0x2F8u;
        if (pending != 0u && call(rt, ctx, 0x088E85E8u, {car}) != 0u) {
            put(rt, car + 0x2C8u, 1u);
            const u32 low = word(rt, self + 0x90u);
            const u32 high = word(rt, self + 0x94u);
            const u64 time = call_wide(rt, ctx, 0x088D9C24u, {self, 0u, low, high});
            put(rt, car + 0x2D0u, static_cast<u32>(time));
            put(rt, car + 0x2D4u, static_cast<u32>(time >> 32));
            put8(rt, car + 0x2B4u, 0u);
        }
        call(rt, ctx, 0x088D9BBCu, {self, 0u, 0u});
    }
    give(ctx, 0u);  // the failed `index < count` test
    const u32 held = word(rt, self + 0x594u);
    if (held != 0u) call(rt, ctx, 0x088E7690u, {held, 1u, 0u});
    call(rt, ctx, 0x088DC1B8u, {self, 3u});
    const u32 view = word(rt, self + 0x148u);
    call_virtual(rt, ctx, view, 0x6Cu, {view});
    const u32 board = word(rt, self + 0x14Cu);
    if (board != 0u) call_virtual(rt, ctx, board, 0x18u, {board});
    put8(rt, self + 0x21u, 0u);
    put8(rt, self + 0x1Eu, 0u);
}

} // namespace st_088DB3CC
} // namespace gt::game

GT_DECOMP(0x088DB3CCu, gt::game::st_088DB3CC::func_088DB3CC, gt::ReturnKind::Word);
GT_DECOMP(0x088DB990u, gt::game::st_088DB3CC::func_088DB990, gt::ReturnKind::Word);
GT_DECOMP(0x088DC180u, gt::game::st_088DB3CC::func_088DC180, gt::ReturnKind::Word);
GT_DECOMP(0x088DCF58u, gt::game::st_088DB3CC::func_088DCF58, gt::ReturnKind::Word);
GT_DECOMP(0x088DD144u, gt::game::st_088DB3CC::func_088DD144, gt::ReturnKind::Word);
GT_DECOMP(0x088DD7D8u, gt::game::st_088DB3CC::func_088DD7D8, gt::ReturnKind::Word);
GT_DECOMP(0x088DE5F4u, gt::game::st_088DB3CC::func_088DE5F4, gt::ReturnKind::Word);
GT_DECOMP(0x088DE740u, gt::game::st_088DB3CC::func_088DE740, gt::ReturnKind::Word);
