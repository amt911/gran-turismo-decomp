// Structured rewrites of functions from 088E1C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E1C04_r2193 {

using namespace gt::game::structured;

// One frame of a race (race, step): under the race's mutex (race+0xF0, released by the tail call) it advances the clock,
// the physics substeps, the cars, the session and the frame/replay counters. v0 is the unlock result.
void func_088E1C04(Runtime &rt, AllegrexContext &ctx) {
    const u32 race = argument(ctx, 0);
    const u32 step = argument(ctx, 1);
    const u32 lock = race + 0xF0u;
    u32 unlock = 0u;
    {
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{23u, 0x3Cu}, {18u, 0x28u}, {31u, 0x44u}, {30u, 0x40u}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u},
                                        {19u, 0x2Cu}, {17u, 0x24u}, {16u, 0x20u}});
    if (word(rt, race + 0x154u) != 0u) (void)call(rt, ctx, 0x088F4BE0u, {word(rt, race + 0x154u)});
    const u64 clock = call_wide(rt, ctx, 0x088D9C70u, {race});
    const u32 now_lo = static_cast<u32>(clock);
    const u32 now_hi = static_cast<u32>(clock >> 32);
    u32 substeps = 1u;
    put(rt, frame.at(0xCu), substeps);
    u32 delta = 0x32u;
    if (step != 0u) {
        delta = ctx.fpu_float_to_word(psp_mul(float_at(rt, step), float_of(0x453B8000u)), 1u);
        substeps = word(rt, step + 0xCu);
        put(rt, frame.at(0xCu), substeps);
    }
    const u32 session = word(rt, race + 0x640u);
    if (session != 0u) delta = (now_lo - word(rt, race + 0xB8u)) * 3u;
    put(rt, frame.at(0x10u), lock);
    put(rt, race + 0xB8u, now_lo);
    put(rt, race + 0xBCu, now_hi);
    // a1, a2 and a3 as the original holds them at this call: a1 and a3 are its own arguments, a2 is the delta computed above
    const u32 held = session != 0u ? delta : step != 0u ? substeps : argument(ctx, 2);
    (void)call(rt, ctx, 0x08B344E0u, {lock, argument(ctx, 1), held, argument(ctx, 3)});
    bool skip_update = false;
    // a race that has just been opened reaches the common tail with its deadline still in the argument registers
    bool opened_now = false, soon_held = false;
    u32 deadline = 0u, due_lo = 0u, due_hi = 0u, soon_hi = 0u;
    // a1 keeps the step when the camera update makes no call after loading it
    bool step_held = false;
    const u32 session_again = word(rt, race + 0x640u);
    if (session_again != 0u && u8_at(rt, race + 0x5B9u) == 0u) {
        (void)call(rt, ctx, 0x088E5454u, {session_again, word(rt, race + 0x130u), word(rt, race + 0x30u)});
        (void)call(rt, ctx, 0x088E1808u, {race});
        if (u8_at(rt, race + 0x5BBu) == 0u && u8_at(rt, race + 0x5B5u) != 0u) {
            const u32 opened = call(rt, ctx, 0x088DDA18u, {race});
            put(rt, race + 0x5B0u, opened);
            if (opened != 0u) {
                put8(rt, race + 0x5BCu, 0u);
                put8(rt, race + 0x5BBu, call(rt, ctx, 0x088E49ECu, {word(rt, race + 0x640u), opened}));
                opened_now = true;
                deadline = word(rt, race + 0x130u);
                due_lo = word(rt, deadline + 0x30u);
                due_hi = word(rt, deadline + 0x34u);
                if (static_cast<s32>(due_hi) > 0 || (due_hi == 0u && due_lo != 0u)) {
                    soon_held = true;
                    const u32 soon_lo = now_lo + 1000u;
                    soon_hi = now_hi + (soon_lo < now_lo ? 1u : 0u);
                    const bool earlier = signed_of(soon_hi) < signed_of(due_hi) || (soon_hi == due_hi && soon_lo < due_lo);
                    if (earlier) {
                        put(rt, deadline + 0x30u, soon_lo);
                        put(rt, deadline + 0x34u, soon_hi);
                    }
                }
                skip_update = true;
            }
        }
    }
    if (!skip_update) {
        (void)call(rt, ctx, 0x088DF220u, {race});
        (void)call(rt, ctx, 0x088E1404u, {race});
        (void)call(rt, ctx, 0x088DEF1Cu, {race});
        skip_update = call(rt, ctx, 0x088DE874u, {race}) == 0u;
    }
    if (!skip_update) {
        if (u8_at(rt, race + 0x22u) != 0u || (word(rt, race + 0x30u) == 2u && u8_at(rt, race + 0x1Fu) != 0u)) {
            (void)call(rt, ctx, 0x088D776Cu, {race, 0u});
        }
        const u32 viewer = word(rt, race + 0x630u);
        if (viewer != 0u && call(rt, ctx, 0x088D9CC4u, {race}) == 0u) (void)call(rt, ctx, 0x088E7BECu, {viewer});
        if (call(rt, ctx, 0x088D9CCCu, {race}) != 0u) {
            u32 watching = 0u;
            if (word(rt, race + 0x630u) != 0u) watching = call(rt, ctx, 0x088E77B4u, {word(rt, race + 0x630u)});
            bool update_camera = true;
            if (call(rt, ctx, 0x088D9CC4u, {race}) != 0u) {
                (void)call(rt, ctx, 0x088D9DD0u, {race, step});
            } else if (watching != 0u && word(rt, race + 0x5C8u) != 0u) {
                const u32 mode = call(rt, ctx, 0x08917918u, {word(rt, race + 0x5C8u), 1u});
                if (mode == 7u || call(rt, ctx, 0x08917918u, {word(rt, race + 0x5C8u), 1u}) == 6u) {
                    update_camera = false;
                } else {
                    const u32 object = word(rt, race + 0x5C8u);
                    (void)call_virtual(rt, ctx, object, 0x30u, {object, race, step});
                }
            } else {
                step_held = true;
            }
            if (update_camera && word(rt, race + 0x14Cu) != 0u) {
                const u32 camera = word(rt, race + 0x14Cu);
                if (step_held) (void)call(rt, ctx, 0x088F9350u, {camera, step});
                else (void)call(rt, ctx, 0x088F9350u, {camera});
                step_held = false;
            }
            skip_update = true;
        }
    }
    if (!skip_update) {
        (void)call(rt, ctx, 0x088E1310u, {race});
        (void)call(rt, ctx, 0x088D1F68u, {word(rt, race + 0x618u), delta});
        bool substep = true;
        if (word(rt, race + 0x640u) != 0u) {
            substep = call(rt, ctx, 0x088DA0BCu, {race}) != 0u;
            put(rt, frame.at(8u), 0u);
        }
        // a2 is still 1 after a substep loop that never ran
        bool one_held = false;
        if (substep) {
            one_held = signed_of(word(rt, frame.at(0xCu))) <= 0;
            float seconds = float_of(0x3C888889u);
            if (step != 0u) seconds = float_at(rt, step) / static_cast<float>(signed_of(word(rt, frame.at(0xCu))));
            if (signed_of(word(rt, frame.at(0xCu))) > 0) for (s32 k = 0; k != signed_of(word(rt, frame.at(0xCu))); ++k) {
                const s32 ms = gt::trunc_word(psp_mul(psp_mul(seconds, static_cast<float>(k)), 1000.0f));
                const u64 at = clock + static_cast<u64>(ms);
                const u32 at_lo = static_cast<u32>(at), at_hi = static_cast<u32>(at >> 32);
                const u32 world = word(rt, race + 0x148u);
                const u32 world_table = word(rt, world);
                const u32 advance = word(rt, world_table + 0x14u);
                (void)call(rt, ctx, advance, {world, world_table, at_lo, at_hi, advance});
                const u32 camera = word(rt, race + 0x14Cu);
                if (camera != 0u) (void)call_virtual(rt, ctx, camera, 0x24u, {camera, argument(ctx, 1), at_lo, at_hi, 0x088DC850u, race});
                const u32 world_again = word(rt, race + 0x148u);
                const u32 fifth = camera != 0u ? argument(ctx, 4) : 0x088DC850u;
                const u32 sixth = camera != 0u ? argument(ctx, 5) : race;
                (void)call(rt, ctx, word(rt, word(rt, world_again) + 0x18u),
                           {world_again, argument(ctx, 1), at_lo, at_hi, fifth, sixth}, {seconds});
                if (word(rt, race + 0x5D0u) != 0u) {
                    (void)call(rt, ctx, 0x08B344E0u, {race + 0x5E8u});
                    (void)call(rt, ctx, 0x08B046B8u, {word(rt, race + 0x5D0u)}, {seconds});
                    (void)call(rt, ctx, 0x08B3457Cu, {race + 0x5E8u});
                }
            }
            put(rt, frame.at(8u), 1u);
        }
        put(rt, frame.at(0u), 0u);
        const u32 owner = word(rt, race + 0x14u);
        const u32 context = one_held ? call(rt, ctx, 0x088FE518u, {owner, argument(ctx, 1), 1u})
                                     : call(rt, ctx, 0x088FE518u, {owner});
        put(rt, frame.at(4u), context);
        // without a session a2 keeps the replay offset into the next count of the cars
        bool offset_held = false;
        u32 held_offset = 0u;
        for (u32 i = 0u;; ++i, put(rt, frame.at(0u), word(rt, frame.at(0u)) + 0xD0u)) {
            const u32 cars = offset_held ? call(rt, ctx, 0x088D9F80u, {race, argument(ctx, 1), held_offset})
                                         : call(rt, ctx, 0x088D9F80u, {race});
            offset_held = false;
            if (signed_of(i) >= signed_of(cars)) break;
            const u32 car = word(rt, race + 0xC0u) + i * 0x2F8u;
            (void)call(rt, ctx, 0x088E8EB0u, {car, word(rt, race + 0x618u), word(rt, frame.at(4u)), race, i});
            if (word(rt, car + 0xCu) == 0u || word(rt, car + 4u) != 1u || call(rt, ctx, 0x088E85E8u, {car}) == 0u) continue;
            if (word(rt, car + 0x1Cu) == 0u) {
                const u32 driver = word(rt, car + 0xCu);
                if (driver != 0u) {
                    const u32 first = call_virtual(rt, ctx, driver, 0x38u, {driver});
                    const u32 second = call_virtual(rt, ctx, driver, 0x3Cu, {driver});
                    (void)call(rt, ctx, 0x088E7FA4u, {car, first, second});
                }
            }
            if (word(rt, race + 0x640u) == 0u) {
                offset_held = true;
                held_offset = word(rt, frame.at(0u));
                continue;
            }
            const u32 world = word(rt, race + 0x148u);
            const u32 entry = word(rt, race + 0x644u) + word(rt, frame.at(0u));
            if (call_virtual(rt, ctx, world, 0x78u, {world, i, entry}) == 0u || word(rt, race + 0x38u) != 0x384u) continue;
            u32 record[6];
            for (u32 k = 0u; k < 6u; ++k) record[k] = word(rt, entry + k * 4u);
            for (u32 k = 0u; k < 6u; ++k) put(rt, entry + 0x18u + k * 4u, record[k]);
            put(rt, entry + 0x30u, call(rt, ctx, 0x088DAAF4u, {race, record[2], record[3], record[4], record[5]}));
        }
        if (word(rt, race + 0x14Cu) != 0u) {
            const u32 camera = word(rt, race + 0x14Cu);
            (void)call_virtual(rt, ctx, camera, 0x28u, {camera, step});
        }
        if (word(rt, race + 0x5CCu) != 0u) {
            const u32 object = word(rt, race + 0x5CCu);
            (void)call_virtual(rt, ctx, object, 0x24u, {object});
        }
        if (word(rt, race + 0x628u) != 0u) (void)call(rt, ctx, 0x088D00B0u, {word(rt, race + 0x628u), word(rt, race + 0x618u)});
        if (word(rt, race + 0x630u) != 0u) (void)call(rt, ctx, 0x088E77ACu, {word(rt, race + 0x630u), word(rt, race + 0x618u)});
        const u32 stepped = word(rt, frame.at(8u));
        u32 third = stepped;  // a2 until something else is called
        if (word(rt, race + 0x5C8u) != 0u && stepped != 0u) {
            if (call(rt, ctx, 0x088D9CCCu, {race, argument(ctx, 1), stepped}) == 0u || u8_at(rt, race + 0x44u) != 0u) {
                const u32 object = word(rt, race + 0x5C8u);
                (void)call_virtual(rt, ctx, object, 0x30u, {object, race, step});
            }
            third = argument(ctx, 2);
        }
        if (word(rt, race + 0x594u) != 0u) {
            (void)call(rt, ctx, 0x088E7698u, {word(rt, race + 0x594u), race, third});
            third = argument(ctx, 2);
        }
        if (call(rt, ctx, 0x088DA0BCu, {race, argument(ctx, 1), third}) != 0u) {
            const u32 state = race + 4u;
            if (call(rt, ctx, 0x088D62FCu, {state}) != 0u && call(rt, ctx, 0x088D62FCu, {state}) != 4u &&
                word(rt, race + 0x30u) == 2u) {
                (void)call(rt, ctx, 0x088EA900u, {race});
            } else {
                (void)call(rt, ctx, 0x088E9B90u, {race, argument(ctx, 1), now_lo, now_hi});
            }
        }
        if (u8_at(rt, race + 0x24u) != 0u) {
            (void)call(rt, ctx, 0x088D78D8u, {race, 0u});
            put8(rt, race + 0x24u, 0u);
        }
    }
    // the frame counter and the replay length
    u32 counting = 0u;
    if (opened_now) {
        const u32 second = soon_held ? soon_hi : argument(ctx, 1);
        counting = call(rt, ctx, 0x088DA0BCu, {race, second, due_lo, due_hi, deadline});
    } else if (step_held) {
        counting = call(rt, ctx, 0x088DA0BCu, {race, step});
    } else {
        counting = call(rt, ctx, 0x088DA0BCu, {race});
    }
    // a1 and a2 keep the frame limit and the frame number until the next call
    bool limit_held = false;
    u32 limit = 0u, frames = 0u;
    if (counting != 0u && (call(rt, ctx, 0x088D9CCCu, {race}) == 0u || u8_at(rt, race + 0x44u) != 0u)) {
        frames = word(rt, race + 0x38u) + 1u;
        put(rt, race + 0x38u, frames);
        limit = word(rt, race + 0x3Cu);
        if (limit == 0u) {
            limit = word(rt, race + 0x40u);
        } else if (word(rt, race + 0x40u) != 0u && word(rt, race + 0x40u) < limit) {
            limit = word(rt, race + 0x40u);
        }
        limit_held = true;
        if (u8_at(rt, race + 0x45u) == 0u && limit != 0u) {
            const u32 warning = limit - 0x3Cu;
            if (limit < frames) {
                if (word(rt, race + 0x134u) != 0u) {
                    const u32 object = word(rt, race + 0x134u);
                    (void)call_virtual(rt, ctx, object, 0xACu, {object, limit, frames});
                    limit_held = false;
                }
                put8(rt, race + 0x45u, 1u);
            } else if (frames == warning && word(rt, race + 0x134u) != 0u) {
                const u32 object = word(rt, race + 0x134u);
                (void)call_virtual(rt, ctx, object, 0xB0u, {object, limit, frames});
                limit_held = false;
            }
        }
        if (word(rt, race + 0x4Cu) != 0u) {
            if (word(rt, race + 0x14Cu) != 0u) {
                const u32 second = limit_held ? limit : argument(ctx, 1);
                const u32 count = limit_held ? frames : argument(ctx, 2);
                put(rt, race + 0x48u, call(rt, ctx, 0x088F8E10u, {word(rt, race + 0x14Cu), second, count}));
                limit_held = false;
            }
            if (word(rt, race + 0x4Cu) < word(rt, race + 0x48u) && u8_at(rt, race + 0x50u) == 0u) {
                const u32 object = word(rt, race + 0x134u);
                const u32 second = limit_held ? limit : argument(ctx, 1);
                (void)call_virtual(rt, ctx, object, 0xB4u, {object, second, now_lo});
                limit_held = false;
                put8(rt, race + 0x50u, 1u);
                if (word(rt, race + 0x14Cu) != 0u) (void)call(rt, ctx, 0x088F9350u, {word(rt, race + 0x14Cu)});
            }
        }
    }
    const u32 second = limit_held ? limit : argument(ctx, 1);
    (void)call(rt, ctx, 0x088DFF0Cu, {race, second, now_lo, now_hi, word(rt, frame.at(0xCu))});
    if (u8_at(rt, race + 0x5BCu) == 0u && word(rt, race + 0x640u) != 0u) (void)call(rt, ctx, 0x088DE348u, {race});
    unlock = word(rt, frame.at(0x10u));
    }
    tail_call(ctx, 0x08B3457Cu, {unlock});
}

// Draws particle a1 of system a0 as a rotated quad: colour from 0x088F3084, corners from the rotation 0x08B580F0 gives
// for the record's angle, texture coordinates chosen by the top bits of the record's byte +2.
void func_088F3140(Runtime &rt, AllegrexContext &ctx) {
    const u32 system = argument(ctx, 0);
    const u32 particle = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 record = word(rt, system + 4u) + (word(rt, particle + 0xCu) << 6);
    const u32 colour = call(rt, ctx, 0x088F3084u, {system, particle});
    const float angle = float_at(rt, record + 0x14u);
    const u32 frame_index = u8_at(rt, record + 2u) >> 6;
    const u32 low_slot = frame.at(0u);
    const u32 high_slot = frame.at(4u);
    call(rt, ctx, 0x08B580F0u, {low_slot, high_slot}, {angle});
    const float low = float_at(rt, low_slot);
    const float high = float_at(rt, high_slot);
    const float size = float_at(rt, record + 8u);
    const float x = float_at(rt, particle);
    const float y = float_at(rt, particle + 4u);
    const float z = float_at(rt, particle + 8u);
    const float sum = size * (high + low);
    const float difference = (high - low) * size;
    const u32 corners = frame.at(8u);
    put_float(rt, corners + 0x0u, difference + x);
    put_float(rt, corners + 0x4u, sum + y);
    put_float(rt, corners + 0x8u, z);
    put_float(rt, corners + 0xCu, x - sum);
    put_float(rt, corners + 0x10u, difference + y);
    put_float(rt, corners + 0x14u, z);
    put_float(rt, corners + 0x18u, sum + x);
    put_float(rt, corners + 0x1Cu, y - difference);
    put_float(rt, corners + 0x20u, z);
    put_float(rt, corners + 0x24u, x - difference);
    put_float(rt, corners + 0x28u, y - sum);
    put_float(rt, corners + 0x2Cu, z);
    call(rt, ctx, 0x088F2F90u, {system, corners, 0x08C8A2A0u + frame_index * 32u, colour, colour, 4u});
}

} // namespace st_088E1C04_r2193
} // namespace gt::game

GT_DECOMP(0x088E1C04u, gt::game::st_088E1C04_r2193::func_088E1C04, gt::ReturnKind::Word);
GT_DECOMP(0x088F3140u, gt::game::st_088E1C04_r2193::func_088F3140, gt::ReturnKind::Word);
