// Structured rewrites of functions from 088A61A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Checks the three 0x180-byte records of (self->+0) against two wanted values (arguments 4 and 5) according to the course condition of
// arguments 2 and 3: condition 0 refills all records on a hit; conditions 2 and 3 re-key them inside a parts change on a mismatch.
GT_FUNCTION(0x088A66A4u, func_088A66A4, Void, (Game &game, u32 self, u32, u32 course, u32 extra, u32 first_wanted, u32 second_wanted)) {
    u32 ended = 0u;
    {
        Frame frame(game, 0x40u);
        put(game, frame.at(0u), self);
        const u32 condition = SpecDB_get_course_condition(game, course, extra);
        const u32 records = word(game, word(game, frame.at(0u))) + 0x38u;
        u32 record = records;
        u32 walked = 0u;
        for (;;) {
            const u32 front = func_08932D40(game, record);
            const u32 rear = func_08932DA0(game, record);
            if (condition == 0u) {
                if (front == first_wanted || front == second_wanted || rear == first_wanted || rear == second_wanted) {
                    const u32 selected = CarParameter_selected_block_address(game, word(game, frame.at(0u)));
                    const u64 found = func_08932558(game, selected);
                    func_08934F78(game, static_cast<u32>(found), static_cast<u32>(found >> 32));
                    const u64 pair_a = func_0893389C(game);
                    const u64 pair_b = func_089338B0(game);
                    func_0893388C(game);
                    record = records;
                    for (u32 index = 0u; index != 3u; ++index, record += 0x180u) {
                        func_089348D0(game, record, 0u, static_cast<u32>(pair_a), static_cast<u32>(pair_a >> 32));
                        func_089348D0(game, record, 0u, static_cast<u32>(pair_b), static_cast<u32>(pair_b >> 32));
                    }
                      // the loop bound
                    return;
                }
            } else if (condition == 2u || condition == 3u) {
                const u32 wanted = condition == 2u ? first_wanted : second_wanted;
                if ((front != wanted || rear != wanted) && first_wanted != 0xFFFFFFFFu) break;
            }
            if (++walked == 3u) return;
            record += 0x180u;
        }

        CarParameter_begin_parts_change(game, word(game, frame.at(0u)));
        const auto rekey = [&](u32 kind) {
            const u32 owner = word(game, word(game, frame.at(0u)));
            return func_0892F95C(game, word(game, owner + 0x4C0u), kind, first_wanted);
        };
        const auto rewrite = [&](u64 value) {
            u32 target = records;
            for (u32 index = 0u; index != 3u; ++index, target += 0x180u) {
                func_089348D0(game, target, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32));
            }
        };
        const u64 front_key = rekey(0x19u);
        if (front_key != ~u64{0}) {
            rewrite(front_key);
        }
        const u64 rear_key = rekey(0x1Au);
        if (rear_key != ~u64{0}) rewrite(rear_key);
        ended = word(game, frame.at(0u));
    }
    CarParameter_end_parts_change(game, ended);
}

// Copies the object's two positions (+0x1C and +0x3C) and its angle (+0x28, folded by whole turns from 8 turns on) into the
// output, then stores at +0x2C what 0x088AC0C4 gives for the float at +0x48. Arguments: object, output.
GT_FUNCTION(0x088AC10Cu, func_088AC10C, Void, (Game &game, u32 object, u32 out)) {
    const float two_pi = float_of(0x40C90FDBu);
    Frame frame(game, 0x10u);
    put(game, out, word(game, object + 0x1Cu));
    put(game, out + 4u, word(game, object + 0x20u));
    put(game, out + 8u, word(game, object + 0x24u));
    put(game, out + 0xCu, word(game, object + 0x3Cu));
    put(game, out + 0x10u, word(game, object + 0x40u));
    put(game, out + 0x14u, word(game, object + 0x44u));
    float angle = float_at(game, object + 0x28u);
    const s32 turns = gt::trunc_word((std::fabs(angle) + float_of(0x40490FDBu)) / two_pi);
    if (turns >= 8) {
        const float step = angle < 0.0f ? two_pi : -two_pi;
        angle = angle + step * static_cast<float>(turns);
    }
    put_float(game, out + 0x20u, angle);
    const float value = float_at(game, object + 0x48u);
    put_float(game, out + 0x2Cu, func_088AC0C4(game, value));
}

// Runs 0x08B4AC0C with the two floats (f12, f13) on the vector at object+8 and on the eight 0x44-byte entries from +0x74.
GT_FUNCTION(0x088AC66Cu, func_088AC66C, Void, (Game &game, u32 object, float x, float y)) {
    Frame frame(game, 0x20u);
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(4u), y);
    func_08B4AC0C(game, object + 8u, object + 8u, frame.at(0u));
    u32 entry = object + 0x74u;
    for (u32 index = 0u; index != 8u; ++index, entry += 0x44u) {
        func_08B4AC0C(game, entry, entry, frame.at(0u));
    }
}

} // namespace gt::game
