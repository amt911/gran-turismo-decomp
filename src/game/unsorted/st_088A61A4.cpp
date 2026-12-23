// Structured rewrites of functions from 088A61A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A61A4 {

using namespace gt::game::structured;

// Checks the three 0x180-byte records of (self->+0) against two wanted values (arguments 4 and 5) according to the course condition of
// arguments 2 and 3: condition 0 refills all records on a hit; conditions 2 and 3 re-key them inside a parts change on a mismatch.
void func_088A66A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first_wanted = argument(ctx, 4);
    const u32 second_wanted = argument(ctx, 5);
    const u32 course = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    u32 ended = 0u;
    {
        GuestFrame frame(ctx, 0x40u);
        put(rt, frame.at(0u), self);
        const u32 condition = call(rt, ctx, guest::get_course_condition, {course, extra});
        const u32 records = word(rt, word(rt, frame.at(0u))) + 0x38u;
        u32 record = records;
        u32 walked = 0u;
        for (;;) {
            const u32 front = call(rt, ctx, 0x08932D40u, {record});
            const u32 rear = call(rt, ctx, 0x08932DA0u, {record});
            if (condition == 0u) {
                if (front == first_wanted || front == second_wanted || rear == first_wanted || rear == second_wanted) {
                    const u32 selected = call(rt, ctx, guest::selected_block_address, {word(rt, frame.at(0u))});
                    const u64 found = call_wide(rt, ctx, 0x08932558u, {selected});
                    call(rt, ctx, 0x08934F78u, {static_cast<u32>(found), static_cast<u32>(found >> 32)});
                    const u64 pair_a = call_wide(rt, ctx, 0x0893389Cu);
                    const u64 pair_b = call_wide(rt, ctx, 0x089338B0u);
                    call(rt, ctx, 0x0893388Cu);
                    record = records;
                    for (u32 index = 0u; index != 3u; ++index, record += 0x180u) {
                        call(rt, ctx, 0x089348D0u, {record, 0u, static_cast<u32>(pair_a), static_cast<u32>(pair_a >> 32)});
                        call(rt, ctx, 0x089348D0u, {record, 0u, static_cast<u32>(pair_b), static_cast<u32>(pair_b >> 32)});
                    }
                    give(ctx, 3u);  // the loop bound
                    return;
                }
            } else if (condition == 2u || condition == 3u) {
                const u32 wanted = condition == 2u ? first_wanted : second_wanted;
                if ((front != wanted || rear != wanted) && first_wanted != 0xFFFFFFFFu) break;
            }
            if (++walked == 3u) return;
            record += 0x180u;
        }

        call(rt, ctx, guest::begin_parts_change, {word(rt, frame.at(0u))});
        const auto rekey = [&](u32 kind) {
            const u32 owner = word(rt, word(rt, frame.at(0u)));
            return call_wide(rt, ctx, 0x0892F95Cu, {word(rt, owner + 0x4C0u), kind, first_wanted});
        };
        const auto rewrite = [&](u64 value) {
            u32 target = records;
            for (u32 index = 0u; index != 3u; ++index, target += 0x180u) {
                call(rt, ctx, 0x089348D0u, {target, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32)});
            }
        };
        const u64 front_key = rekey(0x19u);
        if (front_key != ~u64{0}) {
            rewrite(front_key);
        }
        const u64 rear_key = rekey(0x1Au);
        give(ctx, 0xFFFFFFFFu);
        if (rear_key != ~u64{0}) rewrite(rear_key);
        ended = word(rt, frame.at(0u));
    }
    tail_call(ctx, guest::end_parts_change, {ended});
}

// Copies the object's two positions (+0x1C and +0x3C) and its angle (+0x28, folded by whole turns from 8 turns on) into the
// output, then stores at +0x2C what 0x088AC0C4 gives for the float at +0x48. Arguments: object, output.
void func_088AC10C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const float two_pi = float_of(0x40C90FDBu);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out, word(rt, object + 0x1Cu));
    put(rt, out + 4u, word(rt, object + 0x20u));
    put(rt, out + 8u, word(rt, object + 0x24u));
    put(rt, out + 0xCu, word(rt, object + 0x3Cu));
    put(rt, out + 0x10u, word(rt, object + 0x40u));
    put(rt, out + 0x14u, word(rt, object + 0x44u));
    float angle = float_at(rt, object + 0x28u);
    const s32 turns = gt::trunc_word((std::fabs(angle) + float_of(0x40490FDBu)) / two_pi);
    if (turns >= 8) {
        const float step = angle < 0.0f ? two_pi : -two_pi;
        angle = angle + step * static_cast<float>(turns);
    }
    put_float(rt, out + 0x20u, angle);
    give(ctx, turns < 8 ? 1u : 0u);
    const float value = float_at(rt, object + 0x48u);
    put_float(rt, out + 0x2Cu, call_float(rt, ctx, 0x088AC0C4u, {object, static_cast<u32>(turns)}, {value}));
}

// Runs 0x08B4AC0C with the two floats (f12, f13) on the vector at object+8 and on the eight 0x44-byte entries from +0x74.
void func_088AC66C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), y);
    give(ctx, object);
    call(rt, ctx, 0x08B4AC0Cu, {object + 8u, object + 8u, frame.at(0u)});
    u32 entry = object + 0x74u;
    for (u32 index = 0u; index != 8u; ++index, entry += 0x44u) {
        call(rt, ctx, 0x08B4AC0Cu, {entry, entry, frame.at(0u)});
    }
}

} // namespace st_088A61A4
} // namespace gt::game

GT_DECOMP(0x088A66A4u, gt::game::st_088A61A4::func_088A66A4, gt::ReturnKind::Word);
GT_DECOMP(0x088AC10Cu, gt::game::st_088A61A4::func_088AC10C, gt::ReturnKind::Word);
GT_DECOMP(0x088AC66Cu, gt::game::st_088A61A4::func_088AC66C, gt::ReturnKind::Word);
