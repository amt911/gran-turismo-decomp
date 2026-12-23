// Structured rewrites of functions from 088E9B90 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E9B90 {

using namespace gt::game::structured;

namespace {

// A car the notice passes leave out: any of its bytes +0x55, +0x57 or +0x56 is set.
static bool car_left_out_r51(Runtime &rt, u32 car) {
    return u8_at(rt, car + 0x55u) != 0u || u8_at(rt, car + 0x57u) != 0u || u8_at(rt, car + 0x56u) != 0u;
}

// Appends a car key to the list at race->+0x13C.
static void list_car_r51(Runtime &rt, u32 race, u32 &listed, u32 key) {
    put16(rt, word(rt, race + 0x13Cu) + listed * 2u, key);
    ++listed;
}

// Fills the session's record (race->+0x640) for every listed car without +0x1C. `lap_report` is the second kind of record
// (byte +5 set), made for the cars of the state pass.
static void record_cars_r51(Runtime &rt, AllegrexContext &ctx, u32 race, u32 listed, bool lap_report) {
    for (u32 index = 0u; index < listed; ++index) {
        const u32 key = u16_at(rt, word(rt, race + 0x13Cu) + index * 2u);
        const u32 car = word(rt, race + 0xC0u) + key * 0x2F8u;
        if (word(rt, car + 0x1Cu) != 0u) continue;
        const u32 state = car + 0x30u;
        const u32 record = call(rt, ctx, 0x088E4C08u, {word(rt, race + 0x640u), key});
        const u32 slot = word(rt, state + 0x30u);
        put16(rt, record, key);
        put16(rt, record + 2u, word(rt, state + 0x10u));
        if (lap_report) {
            put8(rt, record + 4u, slot);
            put8(rt, record + 5u, 1u);
        } else {
            const u32 stored_slot = word(rt, state + 0x30u);
            put8(rt, record + 5u, 0u);
            put8(rt, record + 4u, stored_slot);
        }
        put(rt, record + slot * 4u + 0x10u, call(rt, ctx, 0x088D09A8u, {state, slot}));
        const u32 body = word(rt, word(rt, race + 0xC0u) + key * 0x2F8u + 0xCu);
        const u32 table = word(rt, body);
        const u32 method = word(rt, table + 0x1Cu);
        give_pair(ctx, method, table);
        const float speed = call_float(rt, ctx, method, {body}) * float_of(0x40666666u);  // 3.6: m/s to km/h
        if (lap_report) {
            put16(rt, record + 0xCu, 0u);
            put16(rt, record + 0xEu, 0u);
        }
        // `trunc.w.s` leaves the integer's bits in f0: a speed getter that returns nothing hands them to the next record.
        const u32 km_h = static_cast<u32>(gt::trunc_word(speed));
        give_float(ctx, float_of(km_h));
        put16(rt, record + slot * 2u + 0x50u, km_h);
        if (lap_report) {
            put(rt, record + 8u, word(rt, state + 0x78u));
            put(rt, record + 0x70u, word(rt, state + 0x70u));
        } else {
            put(rt, record + 0x70u, word(rt, state + 0x140u));
        }
        const u32 stamp_low = word(rt, race + 0x80u), stamp_high = word(rt, race + 0x84u);
        put(rt, record + 0x78u, stamp_low);
        put(rt, record + 0x7Cu, stamp_high);
        call(rt, ctx, 0x088E4BC8u, {word(rt, race + 0x640u), key});
    }
}

} // namespace

// The race's per-frame notices to the listener (race->+0x134): per-car events, lap and finish state, and the cars past the
// time limit. Arguments: race, unused, the current time (64 bits, a2:a3). Nothing without a world (race->+0x148).
void func_088E9B90(Runtime &rt, AllegrexContext &ctx) {
    const u32 race = argument(ctx, 0);
    const u32 time_low = argument(ctx, 2);
    const u32 time_high = argument(ctx, 3);
    u32 late = 0u;
    {
        GuestFrame frame(ctx, 0x70u);
        if (word(rt, race + 0x148u) == 0u) {
            give(ctx, 0u);
            return;
        }
        const u32 rules = race + 4u;
        if (call(rt, ctx, 0x088D4D9Cu, {rules}) == 0u) call(rt, ctx, 0x088E9A6Cu, {race});
        const s32 count = signed_of(call(rt, ctx, 0x088DA160u, {race}));
        call(rt, ctx, 0x088E9614u, {race});
        const u64 clock = call_wide(rt, ctx, 0x088DAAF4u, {race});
        const u32 minute_now = call(rt, ctx, 0x08B702B4u, {static_cast<u32>(clock), static_cast<u32>(clock >> 32), 0xEA60u, 0u});
        const u32 mode = call(rt, ctx, 0x088D63D4u, {rules});

        const auto key_at = [&](s32 index) { return u16_at(rt, word(rt, race + 0x138u) + index * 2u); };
        const auto car_of = [&](u32 key) { return word(rt, race + 0xC0u) + key * 0x2F8u; };

        u32 listed = 0u;
        for (s32 index = 0; index < count; ++index) {
            const u32 key = key_at(index);
            const u32 car = car_of(key);
            if (car_left_out_r51(rt, car)) continue;
            if (u8_at(rt, car + 0x8Bu) != 0u) list_car_r51(rt, race, listed, key);
        }
        u32 listener = word(rt, race + 0x134u);
        if (listener != 0u && listed != 0u) {
            call_virtual(rt, ctx, listener, 0x60u, {listener, rules, word(rt, race + 0x13Cu), listed});
        }

        listed = 0u;
        for (s32 index = 0; index < count; ++index) {
            const u32 key = key_at(index);
            const u32 car = car_of(key);
            if (car_left_out_r51(rt, car)) continue;
            if (u8_at(rt, word(rt, race + 0x618u)) == 0u || word(rt, car + 0x1Cu) != 0u) continue;
            if (u8_at(rt, car + 0x88u) == 0u || u8_at(rt, car + 0x89u) != 0u) continue;
            list_car_r51(rt, race, listed, key);
        }
        listener = word(rt, race + 0x134u);
        if (listener != 0u && listed != 0u) {
            call_virtual(rt, ctx, listener, 0x64u, {listener, rules, word(rt, race + 0x13Cu), listed});
        }

        if (count > 0) {
            listed = 0u;
            for (s32 index = 0; index < count; ++index) {
                const u32 key = key_at(index);
                const u32 car = car_of(key);
                if (car_left_out_r51(rt, car)) continue;
                if (word(rt, car + 0x1Cu) == 0u && u8_at(rt, car + 0x8Au) != 0u) list_car_r51(rt, race, listed, key);
            }
            if (listed != 0u) {
                listener = word(rt, race + 0x134u);
                if (listener != 0u) {
                    call_virtual(rt, ctx, listener, 0x68u, {listener, rules, word(rt, race + 0x13Cu), listed});
                }
            }

            listed = 0u;
            for (s32 index = 0; index < count; ++index) {
                const u32 key = key_at(index);
                const u32 car = car_of(key);
                if (car_left_out_r51(rt, car)) continue;
                if (u8_at(rt, car + 0x64u) == 0u || s32_at(rt, car + 0x5Cu) <= 0) continue;
                if (s32_at(rt, car + 0x1FCu) >= -1) list_car_r51(rt, race, listed, key);
            }
            if (listed != 0u) {
                listener = word(rt, race + 0x134u);
                if (listener != 0u) {
                    call_virtual(rt, ctx, listener, 0x5Cu, {listener, rules, word(rt, race + 0x13Cu), listed});
                }
                if (word(rt, race + 0x640u) != 0u && u8_at(rt, race + 0x27u) != 0u) {
                    record_cars_r51(rt, ctx, race, listed, false);
                }
            }
        }

        // The state pass: which cars passed a lap, which finished, and position changes.
        const u32 lap_limit = call(rt, ctx, 0x088D5D98u, {rules});
        const u32 time_limit = call(rt, ctx, 0x088D5D88u, {rules});
        u32 states = 0u;
        u32 passed = 0u;
        u32 first_passed = ~0u;
        u32 done = 0u;
        u32 first_done = ~0u;
        for (s32 index = 0; index < count; ++index) {
            const u32 key = key_at(index);
            const u32 car = car_of(key);
            if (car_left_out_r51(rt, car)) continue;
            const u32 state = car + 0x30u;
            if (u8_at(rt, state + 0x24u) != 0u) {
                put16(rt, word(rt, race + 0x13Cu) + states * 2u, key);
                const u32 next = states + 1u;
                bool counts_lap = call(rt, ctx, 0x088D6358u, {rules}) == 1u;
                if (!counts_lap) counts_lap = call(rt, ctx, 0x088D6358u, {rules}) == 6u;
                if (counts_lap && word(rt, state + 0x14u) == 1u) {
                    if (signed_of(call(rt, ctx, 0x088DB2E4u, {race})) < 0 || signed_of(call(rt, ctx, 0x088D4FA8u, {rules})) < 0) {
                        if (first_passed == ~0u) first_passed = states;
                        ++passed;
                    } else if (call(rt, ctx, 0x088DB2E4u, {race}) == key) {
                        listener = word(rt, race + 0x134u);
                        if (listener != 0u) {
                            call_virtual(rt, ctx, listener, 0x44u,
                                         {listener, rules, word(rt, race + 0x138u), static_cast<u32>(count)});
                        }
                    }
                }

                bool finished = false;
                if (mode == 1u) {
                    finished = time_limit != 0u && signed_of(minute_now) >= signed_of(time_limit);
                } else if (mode == 0u && lap_limit != 0u) {
                    finished = word(rt, state + 0x14u) == lap_limit + 1u;
                }
                if (finished) {
                    if (first_done == ~0u) first_done = states;
                    ++done;
                    call(rt, ctx, 0x088E8518u, {car, 1u, done});
                }

                if (word(rt, race + 0x134u) != 0u && call(rt, ctx, 0x088D6310u, {rules}) == 1u) {
                    if (call(rt, ctx, 0x088D4D9Cu, {rules}) != 0u) {
                        const s32 position = s32_at(rt, car + 0x1FCu);
                        if (position >= 0) {
                            listener = word(rt, race + 0x134u);
                            call_virtual(rt, ctx, listener, 0xBCu, {listener, key, static_cast<u32>(position)});
                            const u32 world = word(rt, race + 0x148u);
                            call_virtual(rt, ctx, world, 0x48u, {world, static_cast<u32>(position)});
                        } else if (position < -1) {
                            listener = word(rt, race + 0x134u);
                            call_virtual(rt, ctx, listener, 0xBCu, {listener, key, ~0u});
                        }
                    } else {
                        listener = word(rt, race + 0x134u);
                        call_virtual(rt, ctx, listener, 0xBCu, {listener, key, key});
                    }
                }
                states = next;
            }

            // `states` already counts this car; the report below does not depend on it.
            if (call(rt, ctx, 0x088DAA84u, {race}) == 0u) continue;
            listener = word(rt, race + 0x134u);
            if (listener == 0u) continue;
            const u32 previous = word(rt, state + 0x40u);
            if (word(rt, state + 0x44u) == previous) continue;
            const u32 viewer = word(rt, race + 0x630u);
            u32 behind = word(rt, car + 0x70u);
            u32 ahead = word(rt, car + 0x74u);
            if (viewer != 0u && signed_of(behind) < signed_of(ahead)) {
                const u32 other = u16_at(rt, word(rt, race + 0x138u) + ahead * 2u);
                call(rt, ctx, 0x088E77D0u, {viewer, key, other, ahead, behind});
                behind = word(rt, car + 0x70u);
                listener = word(rt, race + 0x134u);
                ahead = word(rt, car + 0x74u);
            }
            call_virtual(rt, ctx, listener, 0x74u, {listener, rules, key, ahead, behind});
        }

        listener = word(rt, race + 0x134u);
        if (listener != 0u) {
            if (states != 0u) {
                call_virtual(rt, ctx, listener, 0x50u, {listener, rules, word(rt, race + 0x13Cu), states});
                if (word(rt, race + 0x640u) != 0u && u8_at(rt, race + 0x27u) != 0u) {
                    record_cars_r51(rt, ctx, race, states, true);
                }
            }
            if (passed != 0u) {
                listener = word(rt, race + 0x134u);
                call_virtual(rt, ctx, listener, 0x44u,
                             {listener, rules, word(rt, race + 0x13Cu) + first_passed * 2u, passed});
            }
            for (s32 index = 0; index < count; ++index) {
                const u32 key = key_at(index);
                const u32 car = car_of(key);
                const u32 status = word(rt, car + 0x84u);
                u32 slot;
                if (status == 1u) {
                    call(rt, ctx, 0x088E8A44u, {car, 3u, car});
                    slot = 0x9Cu;
                } else if (status == 3u) {
                    call(rt, ctx, 0x088E8A44u, {car, 4u, car});
                    slot = 0xA0u;
                } else if (status - 5u < 2u && u8_at(rt, car + 0x57u) == 0u) {
                    call(rt, ctx, 0x088E8A44u, {car, 7u, car});
                    slot = 0xA4u;
                } else {
                    continue;
                }
                listener = word(rt, race + 0x134u);
                call_virtual(rt, ctx, listener, slot, {listener, key});
            }
        }

        // The closing report of the race mode.
        if (mode == 1u) {
            if (time_limit != 0u && word(rt, race + 0x134u) != 0u && signed_of(minute_now) >= signed_of(time_limit)) {
                if (call(rt, ctx, 0x088D4C34u, {rules}) != 0u) {
                    done = 0u;
                    for (s32 index = 0; index < count; ++index) {
                        const u32 key = key_at(index);
                        const u32 car = car_of(key);
                        const u32 offset = done * 2u;
                        if (u8_at(rt, car + 0x55u) != 0u) continue;
                        const u32 entry = offset + word(rt, race + 0x13Cu);
                        ++done;
                        put16(rt, entry, key);
                        call(rt, ctx, 0x088E8518u, {car, 0u, key, offset});
                    }
                    first_done = 0u;
                }
                if (done != 0u) {
                    listener = word(rt, race + 0x134u);
                    call_virtual(rt, ctx, listener, 0x6Cu,
                                 {listener, rules, word(rt, race + 0x13Cu) + first_done * 2u, done, 0u, 1u});
                }
            }
        } else if (mode == 3u) {
            listener = word(rt, race + 0x134u);
            if (listener != 0u) {
                call_virtual(rt, ctx, listener, 0xA8u,
                             {listener, rules, word(rt, race + 0x138u), static_cast<u32>(count), 0u, 1u});
            }
        } else if (mode == 0u && done != 0u) {
            listener = word(rt, race + 0x134u);
            call_virtual(rt, ctx, listener, 0xA8u,
                         {listener, rules, word(rt, race + 0x13Cu) + first_done * 2u, done, 0u, 1u});
        }

        // The cars whose time is up.
        const s32 minutes = signed_of(call(rt, ctx, 0x088D5D34u, {rules}));
        if (minutes < 0) return;
        const u64 limit = static_cast<u64>(minutes) * 0xEA60u;
        give(ctx, 0xEA60u);
        for (s32 index = 0; index < count; ++index) {
            const u32 key = key_at(index);
            const u32 car = car_of(key);
            const u32 out = u8_at(rt, car + 0x55u);
            give(ctx, out);
            if (out != 0u) continue;
            const u64 left = limit - call_wide(rt, ctx, 0x088E855Cu, {car, 0u, time_low, time_high});
            if (static_cast<s64>(left) > 0) continue;
            const u32 entry = word(rt, race + 0x13Cu) + late * 2u;
            ++late;
            put16(rt, entry, key);
            give(ctx, entry);
            call(rt, ctx, 0x088E8518u, {car, 0u, static_cast<u32>(left), static_cast<u32>(left >> 32)});
        }
        if (word(rt, race + 0x134u) == 0u || late == 0u) return;
    }
    const u32 listener = word(rt, race + 0x134u);
    const u32 table = word(rt, listener);
    const u32 method = word(rt, table + 0x6Cu);
    give(ctx, table);
    tail_call(ctx, method, {listener, race + 4u, word(rt, race + 0x13Cu), late, 0u, 1u});
}

} // namespace st_088E9B90
} // namespace gt::game

GT_DECOMP(0x088E9B90u, gt::game::st_088E9B90::func_088E9B90, gt::ReturnKind::Word);
