// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x0888D5E4u, Class_08CC1B78_add_speed_scaled_values, Void, (Game &game, Ptr<Object_0888B1F8> manager, u32 holder, Ptr<u16> ids, s32 total)) {
    GT_FRAME(0x60u);
    if (total <= 0) return;

    for (s32 index = 0; index != total; ++index, ++ids) {
        const u32 id = *ids;
        const Ptr<Object_0888C228_1> record = get_slot_subobject(game, manager->entry_list, id);
        const float measured = record->current_position;
        const Ptr<u32> block = func_0889414C(game, manager->fC);
        if (*block != 1u) continue;

        const float low = static_cast<float>(static_cast<s32>(get_big_endian_table_value(game, holder, 0u)));
        const float high = static_cast<float>(static_cast<s32>(get_big_endian_table_value(game, holder, 1u)));
        const u32 entry = get_entry_vehicle(game, manager->entry_list, id);
        const s32 samples = static_cast<s32>(call_virtual(game, entry, 0x8Cu, {entry}).v0);
        if (samples > 0) {
            put(game, frame.at(0x10u), 1u);
            for (s32 sample = 0; sample != samples; ++sample) {
                const u32 object = get_entry_vehicle(game, manager->entry_list, id);
                call_virtual(game, object, 0xA0u, {object, frame.at(0u), static_cast<u32>(sample)});
                const float value =
                    get_clamped_track_position(game, pointer_cast<Object_088D2C8C>(manager->entry_list->race_session.channel.tail), frame.at(0u), measured);
                if (value < low) put(game, frame.at(0x10u), 0u);
                if (high < value) put(game, frame.at(0x10u), 0u);
            }
            if (word(game, frame.at(0x10u)) == 0u) continue;
        }

        const u32 object = get_entry_vehicle(game, manager->entry_list, id);
        call_virtual(game, object, 0x24u, {frame.at(0u), object});
        const float x = float_at(game, frame.at(0u));
        const float y = float_at(game, frame.at(4u));
        const float z = float_at(game, frame.at(8u));
        const float length = std::sqrt(x * x + y * y + z * z);
        const s32 scaled = trunc_w_s(length / std::bit_cast<float>(0x3E8E38E4u) * std::bit_cast<float>(0x42480000u));
        u32 sum = record->accumulated_value;
        const u32 second = is_mask_bit_set_2(game, manager->entry_list, id);
        sum += static_cast<u32>(scaled);
        set_value_and_update_table(game, manager, record, sum, second);
        put8(game, manager->entry_list->race_session.channel.head, 0u);
        check_limit_then_call_virtual(game, manager, holder, id, sum, 0u);
    }
}

} // namespace gt::game
