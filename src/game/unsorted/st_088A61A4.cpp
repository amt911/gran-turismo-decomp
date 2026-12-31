// Structured rewrites of functions from 088A61A4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088A.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x088A66A4u, apply_suitable_tires, Void, (Game &game, u32 self, u32, u32 course, u32 extra, u32 first_wanted, u32 second_wanted)) {
    u32 ended = 0u;
    {
        GT_FRAME(0x40u);
        GT_LOCAL(u32, local_0, 0u);
        local_0 = self;
        const u32 condition = SpecDB_get_course_condition(game, course, extra);
        const Ptr<Object_0892C9F0> records = word(game, local_0) + 0x38u;
        Ptr<Object_0892C9F0> record = records;
        u32 walked = 0u;
        for (;;) {
            const u32 front = get_front_tire_category(game, record);
            const u32 rear = get_rear_tire_category(game, record);
            if (condition == 0u) {
                if (front == first_wanted || front == second_wanted || rear == first_wanted || rear == second_wanted) {
                    const Ptr<Object_0892C9F0> selected = CarParameter_selected_block_address(game, local_0);
                    const u64 found = func_08932558(game, selected);
                    create_linked_record_copy(game, static_cast<u32>(found), static_cast<u32>(found >> 32));
                    const u64 pair_a = func_0893389C(game);
                    const u64 pair_b = func_089338B0(game);
                    func_0893388C(game);
                    record = records;
                    for (u32 index = 0u; index != 3u; ++index, ++record) {
                        set_setup_value_by_kind(game, record, 0u, static_cast<u32>(pair_a), static_cast<u32>(pair_a >> 32));
                        set_setup_value_by_kind(game, record, 0u, static_cast<u32>(pair_b), static_cast<u32>(pair_b >> 32));
                    }
                      // the loop bound
                    return;
                }
            } else if (condition == 2u || condition == 3u) {
                const u32 wanted = condition == 2u ? first_wanted : second_wanted;
                if ((front != wanted || rear != wanted) && first_wanted != 0xFFFFFFFFu) break;
            }
            if (++walked == 3u) return;
            ++record;
        }

        CarParameter_begin_parts_change(game, local_0);
        const auto rekey = [&](u32 kind) {
            const Ptr<Object_088A66A4_owner> owner = word(game, local_0);
            return find_entry_by_rank_and_value(game, owner->tire_table, kind, first_wanted);
        };
        const auto rewrite = [&](u64 value) {
            Ptr<Object_0892C9F0> target = records;
            for (u32 index = 0u; index != 3u; ++index, ++target) {
                set_setup_value_by_kind(game, target, 0u, static_cast<u32>(value), static_cast<u32>(value >> 32));
            }
        };
        const u64 front_key = rekey(0x19u);
        if (front_key != ~u64{0}) {
            rewrite(front_key);
        }
        const u64 rear_key = rekey(0x1Au);
        if (rear_key != ~u64{0}) rewrite(rear_key);
        ended = local_0;
    }
    CarParameter_end_parts_change(game, ended);
}

// Copies the object's two positions (+0x1C and +0x3C) and its angle (+0x28, folded by whole turns from 8 turns on) into the
// output, then stores at +0x2C what 0x088AC0C4 gives for the float at +0x48. Arguments: object, output.
GT_FUNCTION(0x088AC10Cu, export_positions_and_angle, Void, (Game &game, Ptr<Object_088AC10C> object, Ptr<Object_088ABCA8_1> out)) {
    const float two_pi = float_of(0x40C90FDBu);
    GT_FRAME(0x10u);
    bits(out->positions[0u]) = object->position_x;
    out->f4 = object->position_y;
    out->f8 = object->position_z;
    bits(out->rates[0u]) = object->rate_x;
    out->f10 = object->rate_y;
    out->f14 = object->rate_z;
    float angle = object->angle;
    const s32 turns = gt::trunc_word((std::fabs(angle) + float_of(0x40490FDBu)) / two_pi);
    if (turns >= 8) {
        const float step = angle < 0.0f ? two_pi : -two_pi;
        angle = angle + step * static_cast<float>(turns);
    }
    out->angle = angle;
    const float value = object->f48;
    out->angular_rate = clamp_magnitude(game, value);
}

// Runs 0x08B4AC0C with the two floats (f12, f13) on the vector at object+8 and on the eight 0x44-byte entries from +0x74.
GT_FUNCTION(0x088AC66Cu, translate_body_and_corners, Void, (Game &game, Ptr<Object_088AB42C> object, float x, float y)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float[2], local_0, 0u);
    local_0[0] = x;
    local_0[1] = y;
    add_vector2(game, address_of(object->pose.x), address_of(object->pose.x), &local_0[0]);
    Ptr<Object_088AC66C_entry> entry = object + 0x74u;
    for (u32 index = 0u; index != 8u; ++index, ++entry) {
        add_vector2(game, address_of(entry->position), address_of(entry->position), &local_0[0]);
    }
}

} // namespace gt::game
