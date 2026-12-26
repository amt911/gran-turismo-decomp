// Functions from 088E0000 on, in address order.
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x088E06E8(self): gated on func_088DAA84(self); the slot walk over self+0xC0 (stride 0x2F8),
// each slot with a flag at +4 and a per-slot callback. v0 on each exit as the asm:
// 0 (gate closed or loop done), the object self+0x130 (its +0x40/+0x44 nonzero), or the count
// from func_088DAA8C when self+0x660 slot span is below it.
GT_FUNCTION(0x088E06E8u, func_088E06E8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    if (func_088DAA84(game, self) == 0u) {
        return;
    }
    const u32 obj = word(game, self + 0x130u);
    if ((word(game, obj + 0x40u) | word(game, obj + 0x44u)) != 0u) {
        return;
    }
    const s32 span = (static_cast<s32>(word(game, self + 0x660u)) - static_cast<s32>(word(game, self + 0x65Cu))) >> 4;
    const s32 count = static_cast<s32>(func_088DAA8C(game, self));
    if (span < count) {
        return;
    }

    // Pass 1: while index < func_088D9F80(self), call func_088E86D0 on each slot (out words at sp+0, sp+4).
    const u32 table640 = word(game, self + 0x640u);
    bool run_first = true;
    if (table640 != 0u) {
        run_first = func_088E5218(game, table640) != 0u;
    }
    u32 cursor = 0u;
    s32 index = 0;
    if (run_first) {
        for (;;) {
            const s32 n = static_cast<s32>(func_088D9F80(game, self));
            if (!(index < n)) {
                break;
            }
            const u32 base = word(game, self + 0xC0u);
            const u32 flag = func_088E86D0(game, base + cursor, frame.at(0u), frame.at(4u));
            cursor += 0x2F8u;
            const s32 slot = index;
            index += 1;
            if (flag != 0u) {
                func_088DC180(game, word(game, self + 0x130u), static_cast<u32>(slot), word(game, frame.at(0u)), word(game, frame.at(4u)));
            }
        }
    }

    // Pass 2: per slot (cursor = slot index, entry = byte offset of the slot), while cursor < func_088D9F80(self).
    cursor = 0u;
    u32 entry = 0u;
    for (;; cursor += 1u, entry += 0x2F8u) {
        const s32 n = static_cast<s32>(func_088D9F80(game, self));
        if (!(static_cast<s32>(cursor) < n)) {
            return;
        }
        const u32 e = word(game, self + 0xC0u) + entry;
        if (word(game, e + 4u) != 1u) {
            continue;
        }
        const u32 obj2 = word(game, self + 0x130u);
        const u32 s5 = static_cast<u32>(s8_at(game, obj2 + cursor + 0x58u));
        const u32 s4 = static_cast<u32>(s8_at(game, obj2 + cursor + 0x54u));
        if (func_088E85E8(game, e) == 0u) {
            continue;
        }
        if (func_088E8778(game, e, s5, s4) == 0u) {
            continue;
        }
        const u32 fp = func_088F8D58(game, word(game, self + 0x14Cu), cursor);
        func_088F8A84(game, word(game, self + 0x14Cu), cursor, s5);
        const u32 s7 = func_088F8D58(game, word(game, self + 0x14Cu), cursor);

        // Virtual call on the object at self+0x148, with the entry picked by s4 (stride 0x2F8).
        const u32 e2 = word(game, self + 0xC0u) + s4 * 0x2F8u;
        const u32 target = word(game, self + 0x148u);
        const u32 vt = word(game, target);
        const u32 method = word(game, vt + 0x60u);
        const u32 e2_flag = (word(game, e2 + 0x1Cu) == 1u) ? 1u : 0u;
        const u32 e2_t1 = word(game, e2 + 0x2Cu);
        call_address(game, method, {target, cursor, e2_flag, s7, s4, e2_t1});

        if (s7 != 0u) {
            const u32 r = func_088E85C4(game, e);
            const u32 vt7 = word(game, s7);
            if (r - 4u < 2u) {
                call_address(game, word(game, vt7 + 0x10u), {s7, 1u});
                call_address(game, word(game, word(game, s7) + 0x1Cu), {s7, 1u});
            } else {
                const u32 flag_b = static_cast<u32>(u8_at(game, fp + 9u));
                call_address(game, word(game, vt7 + 0x10u), {s7, flag_b});
                call_address(game, word(game, word(game, s7) + 0x1Cu), {s7, 0u});
            }
            put8(game, s7 + 0xCu, static_cast<u8>(1u));
            put8(game, s7 + 0xBu, static_cast<u8>(0u));
        }

        const u32 p = word(game, self + 0x134u);
        if (p != 0u) {
            const u32 vt3 = word(game, p);
            call_address(game, word(game, vt3 + 0x18u), {p, cursor, s5, s4});
        }
    }
}

// 0x088E0CB8 (race): the race's shut-down. func_088DA0BC says it is not over yet (or +0x5C1 is clear) and the clock
// func_088D9C70 is still inside the race's window at (+0x130)+0x28 / +0x2C: the late-finish tally goes up and that
// count is the answer. Otherwise: +0x5D0 released, the clock stored at +0xB8 / +0xBC, +0x2C set to -1 and the flags
// +0x45 / +0x50 / +0x26 / +0x1F / +0x5B9 cleared, the world +0x148, camera +0x14C, warner +0x134 and sound +0x154
// shut down, the observer +0x5C8 and viewer +0x630 told (their slots), the mixer +0x5CC closed, one byte per car
// (+0x78..) from func_088D4D14, then the session +0x640 is fed its results (func_088E4360 with codes 0xD, 0x12, 0x14,
// 0x16, 0xC, 0x4F and the deadline minus now as 64 bits through 0x4E) and finishes; +0x24 becomes 1 and +0x27 the
// "not in state 2" flag. Last the race's counters at (+0x130)+0x30..0x34 / +0x13 / +0xF are cleared, (+0x130)+0x14 is
// bumped, and +0x5C1 / +0x23 / +0x22 are cleared; the answer is that bumped counter.
GT_FUNCTION(0x088E0CB8u, func_088E0CB8, Void, (Game &game, u32 self)) {
    constexpr u32 kLateFinishes = 0x08CE9C34u;
    const u32 body = self + 4u;  // s2: the object every func_088D4C.. / func_088D6.. call gets
    Frame frame(game, 0x20u);

    if (func_088DA0BC(game, self) != 0u) return;  // v0 = its answer
    if (u8_at(game, self + 0x5C1u) != 0u) {
        if (func_088DA0B4(game) == 0u) {
            return;
        }
    }

    u32 table = word(game, self + 0x130u);
    if ((word(game, table + 0x28u) | word(game, table + 0x2Cu)) != 0u) {
        const u64 now = func_088D9C70(game, self);
        table = word(game, self + 0x130u);
        const u32 due_hi = word(game, table + 0x2Cu);
        bool early = static_cast<u32>(now >> 32) < due_hi;  // sltu a1, v1
        if (!early && static_cast<u32>(now >> 32) == due_hi) early = static_cast<u32>(now) < word(game, table + 0x28u);
        if (early) {
            const u32 late = word(game, kLateFinishes) + 1u;
            put(game, kLateFinishes, late);
            return;
        }
    }

    func_088DB8DC(game, self);
    func_088E0C50(game, self);
    func_08B03A48(game, word(game, self + 0x5D0u));
    put(game, kLateFinishes, 0u);
    const u32 timing = word(game, self + 0x618u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    func_088D1F14(game, timing);

    const u64 clock = func_088D9C70(game, self);
    put(game, self + 0xB8u, static_cast<u32>(clock));
    put(game, self + 0xBCu, static_cast<u32>(clock >> 32));
    put(game, self + 0x2Cu, 0xFFFFFFFFu);
    put8(game, self + 0x45u, 0u);
    put8(game, self + 0x50u, 0u);
    put8(game, self + 0x26u, 0u);  // the delay slot of the next call
    func_088DC1B8(game, self, 0u);

    put8(game, self + 0x1Fu, 0u);
    put8(game, self + 0x5B9u, 0u);
    const u32 opened = RaceParameter_course_layout_no(game, body);
    func_088FD974(game, opened);

    const u32 world = word(game, self + 0x148u);
    call_virtual(game, world, 0x34u, {world});

    if (RaceParameter_race_type(game, body) == 2u) {
        const u32 context = word(game, self + 0x14u);
        const u32 entry = RaceParameter_course_layout_no(game, body);
        func_088FE528(game, context, entry);
        const u32 observer = word(game, self + 0x5C8u);
        if (observer != 0u) {
            const u32 slot = word(game, word(game, observer) + 0x34u);
            const u32 a = func_088FE6A0(game, word(game, self + 0x14u));
            const u32 b = func_088FE3A4(game, word(game, self + 0x14u));
            call_address(game, slot, {observer, a, b});
        }
        const u32 progress = func_088DA4B0(game, self);
        if (static_cast<s32>(func_088FD9D0(game, progress)) > 0) {
            if (RaceParameter_endless(game, body) == 0u) (void)RaceParameter_set_start_type(game, body, 9u);
        }
    }

    const u32 session = word(game, self + 0x628u);
    if (session != 0u) {
        func_088CEF38(game, session, 0u);
        const u32 value = RaceParameter_endless(game, body);
        func_088CEF50(game, word(game, self + 0x628u), value);
        func_088CEF58(game, word(game, self + 0x628u), value);
        if (func_088CEF48(game, word(game, self + 0x628u)) != 0u) {
            const u32 stream = func_088CA548(game);
            func_088C97A4(game, stream, 0u, 0u);
        } else {
            const u32 stream = func_088CA548(game);
            func_088C97A4(game, stream, 0u, 1u);
        }
        func_088CFDC8(game, word(game, self + 0x628u));
    } else {
        const u32 stream = func_088CA548(game);
        func_088C97A4(game, stream, 0u, 0u);
    }

    const u32 camera = word(game, self + 0x14Cu);
    call_virtual(game, camera, 0x30u, {camera});
    const u32 warner = word(game, self + 0x134u);
    if (warner != 0u) (void)call_virtual(game, warner, 0x2Cu, {warner});

    func_088E0A58(game, self);
    const u32 world2 = word(game, self + 0x148u);
    const u32 world2_slot = word(game, word(game, world2) + 0x54u);
    const u32 paused = RaceParameter_disable_collision(game, body);
    call_address(game, world2_slot, {world2, (paused ^ 1u) & 0xFFu});

    if (RaceParameter_start_type(game, body) == 7u) {
        const u32 first = word(game, self + 0x148u);
        call_virtual(game, first, 0x54u, {first, 0u});
        const u32 second = word(game, self + 0x148u);
        call_virtual(game, second, 0x5Cu, {second, 0u});
    }

    // One byte per car from func_088D4D14(body, i) at +0x78 + i; the count is asked again every round and the
    // pointer advances in the loop's back edge (the asm bumps it in the branch's delay slot).
    u32 byte_at = self;
    for (u32 i = 0u; static_cast<s32>(i) < static_cast<s32>(func_088D9F80(game, self)); ++i) {
        ++byte_at;
        const u32 value = RaceParameter_delay_start_second(game, body, i);
        put8(game, byte_at + 0x77u, value);
    }

    func_088DD7D8(game, self);
    const u32 camera2 = word(game, self + 0x14Cu);
    call_virtual(game, camera2, 0x10u, {camera2});
    const u32 sound = word(game, self + 0x154u);
    if (sound != 0u) (void)func_088F4A90(game, sound);

    const u32 mixer = word(game, self + 0x5CCu);
    if (mixer != 0u) {
        u32 value = 0u;
        u32 extra = 0u;
        if (RaceParameter_online_on(game, body) != 0u) {
            RaceParameter_penalty_condition(game, body);
            value = 1u;
            const u32 mode = func_088D4FF0(game, body);
            if (mode != 0u) value = mode;  // movn s0, v0, v0
            extra = mode;
        }
        call_virtual(game, mixer, 0x1Cu, {mixer, value, extra});
    }

    const u32 handler = word(game, self + 0x134u);
    if (handler != 0u) (void)call_virtual(game, handler, 0x30u, {handler, body});

    const u32 limit = u16_at(game, word(game, self + 0x130u) + 0xAu);
    if (static_cast<s32>(func_088D9F80(game, self)) < static_cast<s32>(limit)) {
        if (RaceParameter_race_type(game, body) == 0u) {
            const u32 target = word(game, self + 0x130u);
            put16(game, target + 0xAu, func_088DAA8C(game, self));
        } else {
            put16(game, word(game, self + 0x130u) + 0xAu, 1u);
        }
    }

    if (RaceParameter_auto_start_with_session(game, body) != 0u) {
        func_088D7794(game, self, 0xFFFFFFFFu);
        if (word(game, self + 0x640u) != 0u) {
            // a1 is still the -1 of the call above: the asm never reloads it.
            func_088DA0CC(game, self, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu);
        } else {
            func_088DA14C(game, self);
        }
    } else {
        func_088DA14C(game, self);
    }
    func_088D776C(game, self, 0u);

    put8(game, self + 0x24u, 1u);  // the delay slot of the call below
    const u32 state = RaceParameter_race_type(game, body);
    put8(game, self + 0x27u, state != 2u ? 1u : 0u);  // xori 2 + sltu
    const u32 viewer = word(game, self + 0x630u);
    if (viewer != 0u) (void)func_088E7ABC(game, viewer);

    if (word(game, self + 0x640u) != 0u) {
        const u32 a = RaceParameter_over_entry_max(game, body);
        func_088E4360(game, word(game, self + 0x640u));
        const u32 b = RaceParameter_race_type(game, body);
        func_088E4360(game, word(game, self + 0x640u));
        RaceParameter_disable_collision(game, body);
        func_088E4360(game, word(game, self + 0x640u));
        func_088DA160(game, self);
        func_088E4360(game, word(game, self + 0x640u));
        func_088DA168(game, self);
        func_088E4360(game, word(game, self + 0x640u));
        func_088E4360(game, word(game, self + 0x640u));

        const u32 deadline = word(game, self + 0x130u);
        const u32 due_hi = word(game, deadline + 0x34u);
        const u64 now = func_088D9C70(game, self);
        func_088E4360(game, word(game, self + 0x640u));

        if (func_088D9D50(game, self) == 0u)
            func_088E6E14(game, word(game, self + 0x640u), 2u);
        const u32 flag = u8_at(game, self + 0x27u) ^ 1u;
        func_088E4BBC(game, word(game, self + 0x640u), flag);
        func_088E4DD4(game, word(game, self + 0x640u), 0x088DCF58u, self);
        func_088E4DE8(game, word(game, self + 0x640u), 0x088DAFECu, self);
    }

    const u32 counters = word(game, self + 0x130u);
    put(game, counters + 0x30u, 0u);
    put(game, counters + 0x34u, 0u);
    put8(game, word(game, self + 0x130u) + 0x13u, 0u);
    put8(game, word(game, self + 0x130u) + 0xFu, 0u);
    const u32 table_end = word(game, self + 0x130u);
    const u32 bumped = word(game, table_end + 0x14u) + 1u;
    put(game, table_end + 0x14u, bumped);
    put8(game, self + 0x5C1u, 0u);
    put8(game, self + 0x23u, 0u);
    put8(game, self + 0x22u, 0u);
}

// (race): per-frame pass over the race's cars (0x2F8 bytes each) that fills the 0x38-byte record of the first car that qualifies.
// race is the race object; a1 is carried only between calls whose declared parameters do not read it.
GT_FUNCTION(0x088E1808u, func_088E1808, Void, (Game &game, u32 race)) {
    Frame frame(game, 0x30u);
    if (func_088E4AA8(game, word(game, race + 0x640u)) == 0u) return;
    const s32 completed = signed_of(word(game, race + 0x660u) - word(game, race + 0x65Cu)) >> 4;
    if (completed < signed_of(func_088DAA8C(game, race))) return;
    if (u8_at(game, race + 0x5B5u) == 0u) func_088DC784(game, race, 1u);
    put8(game, race + 0x5B5u, 1u);
    RaceParameter_race_type(game, race + 4u);
    const u32 active = func_088D9E58(game, race);
    if (active != 0u) {
        const u32 session = word(game, race + 0x130u);
        func_088D5ED0(game, race + 4u, 0u, word(game, session + 0x20u), word(game, session + 0x24u), 0u);
    }
    const u64 now = func_088D9C70(game, race);
    const u32 now_low = static_cast<u32>(now);
    const u32 now_high = static_cast<u32>(now >> 32);
    for (s32 index = 0;; ++index) {
        if (!(index < signed_of(func_088D9F80(game, race)))) return;
        const u32 number = static_cast<u32>(index);
        const u32 car = word(game, race + 0xC0u) + number * 0x2F8u;
        if (word(game, race + 0x640u) != 0u) {
            if (func_088D9E58(game, race) != 0u && word(game, car + 0xCu) != 0u) {
                if (word(game, car + 4u) == 1u && func_088E85E8(game, car) != 0u) {
                    const u64 started_at = func_088E4860(game, word(game, race + 0x640u), number);
                    const u32 low = static_cast<u32>(started_at);
                    const u32 high = static_cast<u32>(started_at >> 32);
                    const bool started = signed_of(high) > 0 || (high == 0u && low != 0u);
                    if (started && (signed_of(high) < signed_of(now_high) || (high == now_high && low < now_low))) {
                        const u32 found = func_088E47B4(game, word(game, race + 0x640u), number);
                        const u32 value = found != 0xFFFFFFFFu ? found : 0u;
                        func_088F8A84(game, word(game, race + 0x14Cu), number, value);
                        const u32 produced = func_088E7F14(game, car);
                        func_088DD714(game, race, number, produced);
                        func_088E4804(game, word(game, race + 0x640u), number);
                    }
                }
            }
        }
        const u32 state = word(game, car + 0x1Cu);
        if (state != 1u) continue;
        if (func_088E8394(game, car, frame.at(0u)) == 0u) continue;
        const u32 kind = word(game, car + 4u);
        if (kind != 0u) {
            if (kind == 1u && word(game, frame.at(0u)) == 0u) func_088D6ECC(game, race, number);
            continue;
        }
        if (word(game, frame.at(0u)) != state) continue;
        const u32 record = word(game, race + 0x77Cu) + number * 0x38u;
        const u32 previous = word(game, record + 0x20u);
        if (previous != 0xFFFFFFFFu) return;
        put(game, record + 0x1Cu, car);
        const u32 field_118 = word(game, race + 0x118u);
        put(game, record + 0x30u, 0xFFFFFFFFu);
        put(game, record + 0x34u, 0xFFFFFFFFu);
        put(game, record + 0x24u, field_118);
        put(game, record + 0x28u, race);
        put8(game, record + 0x2Cu, 0u);
        put(game, record, word(game, car + 0x1Cu));
        put(game, record + 4u, word(game, race + 0x124u));
        put(game, record + 8u, word(game, car + 0x24u));
        put(game, record + 0xCu, word(game, car + 0x28u));
        const u32 field_2c = word(game, car + 0x2Cu);
        put(game, record + 0x10u, previous);
        put(game, record + 0x14u, field_2c);
        put8(game, record + 0x18u, u8_at(game, car + 0x19u));
        put(game, record + 0x20u, number);
        return;
    }
}

// func_088E1ADC(self, index) -> flag bits of the index-th 0x2F8-byte record r of self->+0xC0: 1 unless r->+0xC and the byte
// r->+0x10 are both set; 2 when r->+0xC is 0, r->+4 is not 1, or func_088E85E8(r) is 0 (asked only otherwise); 4 when a
// second func_088E85E8(r) is 0; 8 when the signed r->+0x1FC is below -1.
GT_FUNCTION(0x088E1ADCu, func_088E1ADC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 record = word(game, a0 + 0xC0u) + a1 * 0x2F8u;
    Frame frame(game, 0x10u);
    const u32 linked = word(game, record + 0xCu);
    u32 flags = linked != 0u && u8_at(game, record + 0x10u) != 0u ? 0u : 1u;
    if (linked == 0u || word(game, record + 4u) != 1u || func_088E85E8(game, record) == 0u) flags |= 2u;
    if (func_088E85E8(game, record) == 0u) flags |= 4u;
    if (signed_of(word(game, record + 0x1FCu)) < -1) flags |= 8u;
    return flags;
}

// func_088E1B90(this, i) -> whether entry i (760 bytes, +0xC0) is ready: with +0x1FC below -1, both bytes
// +0x14 / +0x15 set; otherwise func_088E1ADC(this, i) failing.
GT_FUNCTION(0x088E1B90u, func_088E1B90, Word, (Game &game, u32 self, u32 i)) {
    const u32 entry = word(game, self + 0xC0u) + i * 760u;
    u32 result;
    if (static_cast<s32>(word(game, entry + 0x1FCu)) < -1) {
        result = u8_at(game, entry + 0x14u) != 0u && u8_at(game, entry + 0x15u) != 0u ? 1u : 0u;
    } else {
        Frame frame(game, 0x10u);
        result = func_088E1ADC(game, self, i) == 0u ? 1u : 0u;
    }
    return result;
}

// One frame of a race under the lock race+0xF0: stores the clock, handles the session start, then (unless it only watches) runs the
// physics substeps and the cars, the frame and replay limits, and the race state. `step` (may be null): seconds at +0, substeps at +0xC.
GT_FUNCTION(0x088E1C04u, func_088E1C04, Void, (Game &game, u32 race, u32 step)) {
    Frame frame(game, 0x60u);
    // The frame keeps what the original reads back: car record offset +0, context +4, stepped +8, substeps +0xC, lock +0x10.
    if (word(game, race + 0x154u) != 0u) func_088F4BE0(game, word(game, race + 0x154u));
    const u64 clock = func_088D9C70(game, race);
    const u32 now_low = static_cast<u32>(clock);
    const u32 now_high = static_cast<u32>(clock >> 32);
    put(game, frame.at(0xCu), 1u);
    u32 delta = 0x32u;
    if (step != 0u) {
        delta = truncated_word(psp_mul(float_at(game, step), float_of(0x453B8000u)));
        put(game, frame.at(0xCu), word(game, step + 0xCu));
    }
    if (word(game, race + 0x640u) != 0u) delta = (now_low - word(game, race + 0xB8u)) * 3u;
    const u32 lock = race + 0xF0u;
    put(game, frame.at(0x10u), lock);
    put(game, race + 0xB8u, now_low);
    put(game, race + 0xBCu, now_high);
    gt_libc_page_heap_heap_lock(game, lock);

    const auto session = [&] { return word(game, race + 0x640u); };
    // True when a new session event was opened: the frame ends there.
    const auto open_event = [&] {
        if (session() == 0u || u8_at(game, race + 0x5B9u) != 0u) return false;
        func_088E5454(game, session(), word(game, race + 0x130u), word(game, race + 0x30u));
        func_088E1808(game, race);
        if (u8_at(game, race + 0x5BBu) != 0u || u8_at(game, race + 0x5B5u) == 0u) return false;
        const u32 opened = func_088DDA18(game, race);
        put(game, race + 0x5B0u, opened);
        if (opened == 0u) return false;
        put8(game, race + 0x5BCu, 0u);
        put8(game, race + 0x5BBu, func_088E49EC(game, session(), opened));
        const u32 deadline = word(game, race + 0x130u);
        const s64 due = static_cast<s64>(pair(word(game, deadline + 0x30u), word(game, deadline + 0x34u)));
        if (due > 0) {
            const u64 soon = pair(now_low, now_high) + 1000u;
            if (static_cast<s64>(soon) < due) {
                put(game, deadline + 0x30u, static_cast<u32>(soon));
                put(game, deadline + 0x34u, static_cast<u32>(soon >> 32));
            }
        }
        return true;
    };
    // A replay-like mode only updates its viewers.
    const auto watch = [&] {
        u32 watching = 0u;
        if (word(game, race + 0x630u) != 0u) watching = func_088E77B4(game, word(game, race + 0x630u));
        if (func_088D9CC4(game) != 0u) {
            func_088D9DD0(game, race, step);
        } else if (watching != 0u && word(game, race + 0x5C8u) != 0u) {
            if (func_08917918(game, word(game, race + 0x5C8u)) == 7u) return;
            if (func_08917918(game, word(game, race + 0x5C8u)) == 6u) return;
            const u32 view = word(game, race + 0x5C8u);
            call_virtual(game, view, 0x30u, {view, race, step});
        }
        if (word(game, race + 0x14Cu) != 0u) func_088F9350(game, word(game, race + 0x14Cu));
    };
    // The physics substeps: each gives the world, the camera and the sound its time.
    const auto run_substeps = [&] {
        float seconds = float_of(0x3C888889u);
        if (step != 0u) seconds = float_at(game, step) / static_cast<float>(s32_at(game, frame.at(0xCu)));
        for (s32 index = 0; index < s32_at(game, frame.at(0xCu)); ++index) {
            const s32 milliseconds = signed_of(truncated_word(psp_mul(psp_mul(seconds, static_cast<float>(index)), 1000.0f)));
            const u64 time = pair(now_low, now_high) + static_cast<u64>(static_cast<s64>(milliseconds));
            const u32 time_low = static_cast<u32>(time);
            const u32 time_high = static_cast<u32>(time >> 32);
            const u32 world = word(game, race + 0x148u);
            const u32 world_table = word(game, world);
            u32 second = call_pointer(game, word(game, world_table + 0x14u), {world, world_table, time_low, time_high}).a1;
            const u32 camera = word(game, race + 0x14Cu);
            if (camera != 0u) second = call_virtual(game, camera, 0x24u, {camera, second, time_low, time_high, 0x088DC850u, race}).a1;
            const u32 next_world = word(game, race + 0x148u);
            call_virtual(game, next_world, 0x18u, {next_world, second, time_low, time_high}, {seconds});
            if (word(game, race + 0x5D0u) != 0u) {
                gt_libc_page_heap_heap_lock(game, race + 0x5E8u);
                func_08B046B8(game, word(game, race + 0x5D0u), seconds);
                gt_libc_page_heap_heap_unlock(game, race + 0x5E8u);
            }
        }
    };
    const auto next_record = [&] { put(game, frame.at(0u), word(game, frame.at(0u)) + 0xD0u); };
    const auto update_cars = [&] {
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), func_088FE518(game, word(game, race + 0x14u)));
        for (u32 index = 0u; signed_of(index) < signed_of(func_088D9F80(game, race)); ++index, next_record()) {
            const u32 car = word(game, race + 0xC0u) + index * 0x2F8u;
            func_088E8EB0(game, car, word(game, race + 0x618u), word(game, frame.at(4u)), race, index);
            if (word(game, car + 0xCu) == 0u || word(game, car + 4u) != 1u || func_088E85E8(game, car) == 0u) continue;
            if (word(game, car + 0x1Cu) == 0u) {
                const u32 driver = word(game, car + 0xCu);
                if (driver != 0u) {
                    const u32 first = call_virtual(game, driver, 0x38u, {driver}).v0;
                    const u32 other = call_virtual(game, driver, 0x3Cu, {driver}).v0;
                    func_088E7FA4(game, car, first, other);
                }
            }
            if (session() == 0u) continue;
            const u32 world = word(game, race + 0x148u);
            const u32 entry = word(game, race + 0x644u) + word(game, frame.at(0u));
            if (call_virtual(game, world, 0x78u, {world, index, entry}).v0 == 0u || word(game, race + 0x38u) != 0x384u) continue;
            for (u32 offset = 0u; offset != 0x18u; offset += 4u) put(game, entry + 0x18u + offset, word(game, entry + offset));
            put(game, entry + 0x30u, static_cast<u32>(func_088DAAF4(game, race)));
        }
    };
    const auto update_race = [&] {
        func_088E1310(game, race);
        func_088D1F68(game, word(game, race + 0x618u), delta);
        bool substep = true;
        if (session() != 0u) {
            substep = func_088DA0BC(game, race) != 0u;
            put(game, frame.at(8u), 0u);
        }
        if (substep) {
            run_substeps();
            put(game, frame.at(8u), 1u);
        }
        update_cars();
        if (word(game, race + 0x14Cu) != 0u) {
            const u32 camera = word(game, race + 0x14Cu);
            call_virtual(game, camera, 0x28u, {camera, step});
        }
        if (word(game, race + 0x5CCu) != 0u) {
            const u32 object = word(game, race + 0x5CCu);
            call_virtual(game, object, 0x24u, {object});
        }
        if (word(game, race + 0x628u) != 0u) func_088D00B0(game, word(game, race + 0x628u), word(game, race + 0x618u));
        if (word(game, race + 0x630u) != 0u) func_088E77AC(game);
        if (word(game, race + 0x5C8u) != 0u && word(game, frame.at(8u)) != 0u) {
            if (func_088D9CCC(game, race) == 0u || u8_at(game, race + 0x44u) != 0u) {
                const u32 view = word(game, race + 0x5C8u);
                call_virtual(game, view, 0x30u, {view, race, step});
            }
        }
        if (word(game, race + 0x594u) != 0u) func_088E7698(game);
        if (func_088DA0BC(game, race) != 0u) {
            const u32 state = race + 4u;
            if (RaceParameter_race_type(game, state) != 0u && RaceParameter_race_type(game, state) != 4u &&
                word(game, race + 0x30u) == 2u) {
                func_088EA900(game, race);
            } else {
                func_088E9B90(game, race, 0u, now_low, now_high);
            }
        }
        if (u8_at(game, race + 0x24u) != 0u) {
            func_088D78D8(game, race, 0u);
            put8(game, race + 0x24u, 0u);
        }
    };

    if (!open_event()) {
        func_088DF220(game, race);
        func_088E1404(game, race);
        func_088DEF1C(game, race);
        if (func_088DE874(game, race) != 0u) {
            if (u8_at(game, race + 0x22u) != 0u || (word(game, race + 0x30u) == 2u && u8_at(game, race + 0x1Fu) != 0u))
                func_088D776C(game, race, 0u);
            const u32 viewer = word(game, race + 0x630u);
            if (viewer != 0u && func_088D9CC4(game) == 0u) func_088E7BEC(game, viewer);
            if (func_088D9CCC(game, race) != 0u) {
                watch();
            } else {
                update_race();
            }
        }
    }

    // The frame counter and the replay length.
    u32 second = 0u;  // a1 at func_088DFF0C (not read by it): the frame limit, when no call came after it
    if (func_088DA0BC(game, race) != 0u && (func_088D9CCC(game, race) == 0u || u8_at(game, race + 0x44u) != 0u)) {
        const u32 frames = word(game, race + 0x38u) + 1u;
        put(game, race + 0x38u, frames);
        u32 limit = word(game, race + 0x3Cu);
        if (limit == 0u) {
            limit = word(game, race + 0x40u);
        } else if (word(game, race + 0x40u) != 0u && word(game, race + 0x40u) < limit) {
            limit = word(game, race + 0x40u);
        }
        second = limit;
        if (u8_at(game, race + 0x45u) == 0u && limit != 0u) {
            const u32 warning = limit - 0x3Cu;
            if (limit < frames) {
                if (word(game, race + 0x134u) != 0u) {
                    const u32 listener = word(game, race + 0x134u);
                    call_virtual(game, listener, 0xACu, {listener});
                }
                put8(game, race + 0x45u, 1u);
            } else if (frames == warning && word(game, race + 0x134u) != 0u) {
                const u32 listener = word(game, race + 0x134u);
                call_virtual(game, listener, 0xB0u, {listener});
            }
        }
        if (word(game, race + 0x4Cu) != 0u) {
            if (word(game, race + 0x14Cu) != 0u) put(game, race + 0x48u, func_088F8E10(game, word(game, race + 0x14Cu)));
            if (word(game, race + 0x4Cu) < word(game, race + 0x48u) && u8_at(game, race + 0x50u) == 0u) {
                const u32 listener = word(game, race + 0x134u);
                call_virtual(game, listener, 0xB4u, {listener});
                put8(game, race + 0x50u, 1u);
                if (word(game, race + 0x14Cu) != 0u) func_088F9350(game, word(game, race + 0x14Cu));
            }
        }
    }
    func_088DFF0C(game, race, second, now_low, now_high, word(game, frame.at(0xCu)));
    if (u8_at(game, race + 0x5BCu) == 0u && session() != 0u) func_088DE348(game, race);
    const u32 held = word(game, frame.at(0x10u));
    frame.close();
    gt_libc_page_heap_heap_unlock(game, held);
}

} // namespace gt::game
