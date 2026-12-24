// Structured rewrites of functions from 088E0B78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088E0B78 {

using namespace gt::game::structured;

// self = object, value = a1: when +0x5D0 or +0x5D4 is zero, locks and unlocks +0x5E8 and re-reads +0x5D4; then
// tail-calls 0x088F9E38(word at +0x5D4, value) with that word also in v0.
void func_088E0B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 member = self + 0x5E8u;
    u32 target = word(rt, self + 0x5D4u);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 0x5D0u) == 0u || target == 0u) {
        (void)call(rt, ctx, 0x08B344E0u, {member});
        (void)call(rt, ctx, 0x08B3457Cu, {member});
        target = word(rt, self + 0x5D4u);
    }
    give(ctx, target);
    tail_call(ctx, 0x088F9E38u, {target, value});
}

// self = object, value = a1, a2 passed on: when +0x5D0 or +0x5D4 is zero, locks and unlocks +0x5E8 and re-reads +0x5D4;
// then tail-calls 0x088F9C80(word at +0x5D4, value, a2).
void func_088E0BE4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 member = self + 0x5E8u;
    u32 target = word(rt, self + 0x5D4u);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 0x5D0u) == 0u || target == 0u) {
        (void)call(rt, ctx, 0x08B344E0u, {member});
        (void)call(rt, ctx, 0x08B3457Cu, {member});
        target = word(rt, self + 0x5D4u);
    }
    tail_call(ctx, 0x088F9C80u, {target, value, third});
}

// One frame of a race (race, step): under the race's mutex (race+0xF0, released by the tail call) it advances the clock,
// the physics substeps, the cars, the session and the frame/replay counters. v0 is the unlock result.
void func_088E1C04(Runtime &rt, AllegrexContext &ctx) {
    const u32 race = argument(ctx, 0);
    const u32 step = argument(ctx, 1);
    const u32 lock = race + 0xF0u;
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
    (void)call(rt, ctx, 0x08B344E0u, {lock});
    bool skip_update = false;
    const u32 session_again = word(rt, race + 0x640u);
    if (session_again != 0u && u8_at(rt, race + 0x5B9u) == 0u) {
        (void)call(rt, ctx, 0x088E5454u, {session_again, word(rt, race + 0x130u), word(rt, race + 0x30u)});
        (void)call(rt, ctx, 0x088E1808u, {race});
        if (u8_at(rt, race + 0x5BBu) == 0u && u8_at(rt, race + 0x5B5u) != 0u) {
            const u32 opened = call(rt, ctx, 0x088DDA18u, {race});
            put(rt, race + 0x5B0u, opened);
            if (opened != 0u) {
                put8(rt, race + 0x5BCu, 0u);
                put8(rt, race + 0x5BBu, call(rt, ctx, 0x088E49ECu, {session_again, opened}));
                const u32 deadline = word(rt, race + 0x130u);
                const u32 due_lo = word(rt, deadline + 0x30u);
                const u32 due_hi = word(rt, deadline + 0x34u);
                if (static_cast<s32>(due_hi) > 0 || (due_hi == 0u && due_lo != 0u)) {
                    const u32 soon_lo = now_lo + 1000u;
                    const u32 soon_hi = now_hi + (soon_lo < now_lo ? 1u : 0u);
                    const bool earlier = soon_hi < due_hi || (soon_hi == due_hi && soon_lo < due_lo);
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
                if (call(rt, ctx, 0x08917918u, {word(rt, race + 0x5C8u), 1u}) == 7u) {
                    update_camera = false;
                } else if (call(rt, ctx, 0x08917918u, {word(rt, race + 0x5C8u), 1u}) == 6u) {
                    update_camera = false;
                } else {
                    const u32 camera_object = word(rt, race + 0x5C8u);
                    (void)call_virtual(rt, ctx, camera_object, 0x30u, {camera_object, race, step});
                }
            }
            if (update_camera && word(rt, race + 0x14Cu) != 0u) (void)call(rt, ctx, 0x088F9350u, {word(rt, race + 0x14Cu)});
            skip_update = true;
        }
    }
    if (!skip_update) {
        (void)call(rt, ctx, 0x088E1310u, {race});
        (void)call(rt, ctx, 0x088D1F68u, {word(rt, race + 0x618u), delta});
        bool substep = true;
        if (word(rt, race + 0x640u) != 0u) substep = call(rt, ctx, 0x088DA0BCu, {race}) != 0u;
        bool stepped = false;
        if (substep) {
            float seconds = float_of(0x3C888889u);
            if (step != 0u) seconds = float_at(rt, step) / static_cast<float>(signed_of(word(rt, frame.at(0xCu))));
            for (s32 k = 0; k < signed_of(word(rt, frame.at(0xCu))); ++k) {
                const s32 ms = gt::trunc_word(psp_mul(psp_mul(seconds, static_cast<float>(k)), 1000.0f));
                const u64 at = clock + static_cast<u64>(ms);
                const u32 at_lo = static_cast<u32>(at), at_hi = static_cast<u32>(at >> 32);
                const u32 world = word(rt, race + 0x148u);
                const u32 world_table = word(rt, world);
                (void)call(rt, ctx, word(rt, world_table + 0x14u), {world, world_table, at_lo, at_hi});
                const u32 camera = word(rt, race + 0x14Cu);
                if (camera != 0u) (void)call_virtual(rt, ctx, camera, 0x24u, {camera, step, at_lo, at_hi, 0x088DC850u, race});
                const u32 world_again = word(rt, race + 0x148u);
                (void)call(rt, ctx, word(rt, word(rt, world_again) + 0x18u), {world_again, step, at_lo, at_hi}, {seconds});
                if (word(rt, race + 0x5D0u) != 0u) {
                    (void)call(rt, ctx, 0x08B344E0u, {race + 0x5E8u});
                    (void)call(rt, ctx, 0x08B046B8u, {word(rt, race + 0x5D0u)}, {seconds});
                    (void)call(rt, ctx, 0x08B3457Cu, {race + 0x5E8u});
                }
            }
            put(rt, frame.at(8u), 1u);
            stepped = true;
        }
        put(rt, frame.at(0u), 0u);
        const u32 context = call(rt, ctx, 0x088FE518u, {word(rt, race + 0x14u)});
        put(rt, frame.at(4u), context);
        for (u32 i = 0u; signed_of(i) < signed_of(call(rt, ctx, 0x088D9F80u, {race})); ++i) {
            const u32 record_offset = i * 0xD0u;
            const u32 car = word(rt, race + 0xC0u) + i * 0x2F8u;
            (void)call(rt, ctx, 0x088E8EB0u, {car, word(rt, race + 0x618u), context, race, i});
            if (word(rt, car + 0xCu) == 0u || word(rt, car + 4u) != 1u || call(rt, ctx, 0x088E85E8u, {car}) == 0u) continue;
            if (word(rt, car + 0x1Cu) == 0u) {
                const u32 driver = word(rt, car + 0xCu);
                if (driver != 0u) {
                    const u32 first = call_virtual(rt, ctx, driver, 0x38u, {driver});
                    const u32 second = call_virtual(rt, ctx, driver, 0x3Cu, {driver});
                    (void)call(rt, ctx, 0x088E7FA4u, {car, first, second});
                }
            }
            if (word(rt, race + 0x640u) == 0u) continue;
            const u32 world = word(rt, race + 0x148u);
            const u32 entry = word(rt, race + 0x644u) + record_offset;
            if (call_virtual(rt, ctx, world, 0x78u, {world, i, entry}) == 0u || word(rt, race + 0x38u) != 0x384u) continue;
            for (u32 k = 0u; k != 0x18u; k += 4u) put(rt, entry + 0x18u + k, word(rt, entry + k));
            put(rt, entry + 0x30u, call(rt, ctx, 0x088DAAF4u, {race}));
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
        if (word(rt, race + 0x5C8u) != 0u && stepped) {
            if (call(rt, ctx, 0x088D9CCCu, {race}) == 0u || u8_at(rt, race + 0x44u) != 0u) {
                const u32 object = word(rt, race + 0x5C8u);
                (void)call_virtual(rt, ctx, object, 0x30u, {object, race, step});
            }
        }
        if (word(rt, race + 0x594u) != 0u) (void)call(rt, ctx, 0x088E7698u, {word(rt, race + 0x594u), race});
        if (call(rt, ctx, 0x088DA0BCu, {race}) != 0u) {
            const u32 state = race + 4u;
            if (call(rt, ctx, 0x088D62FCu, {state}) != 0u && call(rt, ctx, 0x088D62FCu, {state}) != 4u &&
                word(rt, race + 0x30u) == 2u) {
                (void)call(rt, ctx, 0x088EA900u, {race});
            } else {
                (void)call(rt, ctx, 0x088E9B90u, {race, step, now_lo, now_hi});
            }
        }
        if (u8_at(rt, race + 0x24u) != 0u) {
            (void)call(rt, ctx, 0x088D78D8u, {race, 0u});
            put8(rt, race + 0x24u, 0u);
        }
    }
    // the frame counter and the replay length
    if (call(rt, ctx, 0x088DA0BCu, {race}) != 0u &&
        (call(rt, ctx, 0x088D9CCCu, {race}) == 0u || u8_at(rt, race + 0x44u) != 0u)) {
        const u32 frames = word(rt, race + 0x38u) + 1u;
        put(rt, race + 0x38u, frames);
        u32 limit = word(rt, race + 0x3Cu);
        if (limit == 0u) {
            limit = word(rt, race + 0x40u);
        } else if (word(rt, race + 0x40u) != 0u && word(rt, race + 0x40u) < limit) {
            limit = word(rt, race + 0x40u);
        }
        if (u8_at(rt, race + 0x45u) == 0u && limit != 0u) {
            const u32 warning = limit - 0x3Cu;
            if (limit < frames) {
                if (word(rt, race + 0x134u) != 0u) {
                    const u32 object = word(rt, race + 0x134u);
                    (void)call_virtual(rt, ctx, object, 0xACu, {object});
                }
                put8(rt, race + 0x45u, 1u);
            } else if (frames == warning && word(rt, race + 0x134u) != 0u) {
                const u32 object = word(rt, race + 0x134u);
                (void)call_virtual(rt, ctx, object, 0xB0u, {object});
            }
        }
        if (word(rt, race + 0x4Cu) != 0u) {
            if (word(rt, race + 0x14Cu) != 0u) put(rt, race + 0x48u, call(rt, ctx, 0x088F8E10u, {word(rt, race + 0x14Cu)}));
            if (word(rt, race + 0x4Cu) < word(rt, race + 0x48u) && u8_at(rt, race + 0x50u) == 0u) {
                const u32 object = word(rt, race + 0x134u);
                (void)call_virtual(rt, ctx, object, 0xB4u, {object});
                put8(rt, race + 0x50u, 1u);
                if (word(rt, race + 0x14Cu) != 0u) (void)call(rt, ctx, 0x088F9350u, {word(rt, race + 0x14Cu)});
            }
        }
    }
    (void)call(rt, ctx, 0x088DFF0Cu, {race, step, now_lo, now_hi, substeps});
    if (u8_at(rt, race + 0x5BCu) == 0u && word(rt, race + 0x640u) != 0u) (void)call(rt, ctx, 0x088DE348u, {race});
    const u32 unlock = word(rt, frame.at(0x10u));
    (void)unlock;
    tail_call(ctx, 0x08B3457Cu, {lock});
}

} // namespace st_088E0B78
} // namespace gt::game

GT_DECOMP(0x088E0B78u, gt::game::st_088E0B78::func_088E0B78, gt::ReturnKind::Word);
GT_DECOMP(0x088E0BE4u, gt::game::st_088E0B78::func_088E0BE4, gt::ReturnKind::Word);
GT_DECOMP(0x088E1C04u, gt::game::st_088E0B78::func_088E1C04, gt::ReturnKind::Word);
