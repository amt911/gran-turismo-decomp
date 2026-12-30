// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

void copy_record(Game &game, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x1CCu; offset += 4u) {
        if (offset == 0x34u || offset == 0x3Cu || offset == 0x48u || offset == 0x198u) {
            put8(game, destination + offset, u8_at(game, source + offset));
            if (offset == 0x198u) put8(game, destination + offset + 1u, u8_at(game, source + offset + 1u));
            continue;
        }
        put(game, destination + offset, word(game, source + offset));
    }
}

} // namespace

// Builds the per-id race state, event records and list descriptors for a course; arguments are the owner, course, id list and count.
GT_FUNCTION(0x0888DD84u, Class_08CC1B78_update_race_states, Word, (Game &game, Ptr<Object_0888B1F8> self, Ptr<Object_08861CB0_1> course, Ptr<u16> ids, u32 count_argument)) {
    GT_FRAME(0x2E0u);
    GT_LOCAL(Object_088D1D90, local_0, 0u);
    GT_LOCAL(Object_0888B24C_3, local_C, 0xCu);
    GT_LOCAL(Object_0888B24C_3, local_14, 0x14u);
    const s32 count = static_cast<s32>(count_argument);
    const Ptr<Object_088D1858_2> scene = pointer_cast<Object_088D1858_2>(self->entry_list->race_session.channel.head);
    put(game, frame.at(0x290u), scene);
    put(game, frame.at(0x294u), ids);
    const u32 record_copy = frame.at(0xB8u);
    // the frame words the original reads back, by their offsets in the record copy (+0xB8)
    const auto copy_word = [&](u32 record_offset) { return word(game, record_copy + record_offset); };
    if (count <= 0) return scene;

    const auto world = [&] { return u32(self->entry_list); };
    const auto manager = [&] { return u32(self->race_manager); };

    Ptr<u16> cursor = ids;
    for (s32 done = 0; done != count; ++done, ++cursor) {
        const u32 id = *cursor;
        const Ptr<u8> record = get_slot_subobject(game, world(), id);
        copy_record(game, record_copy, record);
        Ptr<Object_0888A878> element = 0u;   // s2

        const bool early = is_entry_value_below_minus_one(game, world(), id) != 0u ||
                           get_entry_control_type(game, world(), id) != 0u;
        if (!early) {
            local_0.f4 = copy_word(0x70u);
            local_0.f8 = copy_word(0x14u);
            local_0.key = id;
            const u32 lookup = get_extra_input_step(game, word(game, frame.at(0x290u)), &local_0);
            put(game, frame.at(0xF0u), lookup);   // the delay slot of the state test: always stored
            if (self->state == 1u)
                store_entry_with_sector_values(game, word(game, frame.at(0x290u)), world(), pointer_cast<Object_088D2808_2>(&local_0), copy_word(0x7Cu));

            if (self->record_table != 0u && static_cast<s32>(copy_word(0x14u)) >= 2) {
                const u32 driver = get_entry_vehicle(game, world(), id);
                const float scale = call_virtual(game, driver, 0x1Cu, {driver}).f0;
                const Ptr<Object_08861538_1> base = self->record_table;
                const Ptr<Object_0888A878> slot = address_of(base->rows[id]);
                element = address_of(base->rows[id + 4u]);
                slot->flagged = 1u;
                slot->f11 = 1u;
                slot->level = 0u;
                slot->position = copy_word(0x10u);
                slot->key_high = 0u;
                slot->key_low = copy_word(0x78u);
                const u32 position = copy_word(0x30u);
                const u32 sample = get_entry_difference(game, record_copy, position);
                const float scaled = psp_mul(scale, float_of(0x40666666u));
                const u32 quantised = static_cast<u32>(static_cast<s32>(static_cast<s16>(truncated_word(scaled))));
                const u32 flag = element->f11;
                slot->time_gaps[position] = sample;
                slot->scaled_time_gaps[position] = quantised;
                bool write_back = true;   // the flag byte clear goes straight to the call
                if (flag != 0u) {
                    const u32 low = slot->key_low;
                    const u32 high = slot->key_high;
                    const u32 other_low = element->key_low;
                    const u32 other_high = element->key_high;
                    const u32 stored = self->record_table->descending;
                    if (low == other_low && high == other_high) {
                        write_back = false;
                    } else {
                        const bool below = high < other_high || (high == other_high && low < other_low);
                        write_back = stored != (below ? 1u : 0u);
                    }
                }
                if (write_back) copy_record_2(game, element, slot);
                insert_into_ranked_list(game, self->record_table, slot);
                merge_record_into_slot(game, self->record_table, id, slot);

                const Ptr<Object_0888B88C_uses> third = address_of(self->record_table->counters[id]);
                const s32 value = static_cast<s16>(copy_word(0x14u) + u32(third->f2) - 1u);
                third->f4 = static_cast<u32>(value);
                const s32 remainder = (value - 1) % 100;
                third->f1C[remainder] = slot->key_low;

                const Ptr<Object_088D0590> target = get_slot_tail_subobject(game, world(), id);
                func_088D0580(game, pointer_cast<u32>(target), copy_word(0x30u), scale);
                if (has_matching_valid_time(game, record_copy) != 0u) copy_floats_and_transfer_record(game, target);
                transfer_and_reset_record(game, target);
            }
        }

        // the end-of-entry checks
        const u32 answer = get_entry_object_value(game, world(), id);
        if (answer != func_088D4FC0(game, course)) continue;
        if (get_entry_control_type(game, world(), id) != 0u) continue;
        local_C.x = 0u;
        local_C.y = 0u;
        local_14.x = 0u;
        local_14.y = 0u;
        const u32 enabled = RaceParameter_race_type(game, course);
        bool checked = false;
        u32 armed = 0u;
        if (enabled == 1u) {
            checked = is_mask_bit_set_2(game, world(), id) != 0u;
            const Ptr<u8> current_scene = word(game, frame.at(0x290u));
            armed = *current_scene;
            if (checked && armed == 0u) {
                *current_scene = enabled;
                return 0u;
            }
        } else {
            armed = u8_at(game, word(game, frame.at(0x290u)));
        }
        if (armed == 0u) continue;

        if (static_cast<s32>(copy_word(0x14u)) < 2) {
            element = 0x481907FFu;
        } else {
            element = get_entry_data_word(game, world(), id);
            if (RaceParameter_race_type(game, course) != 0u) {
                if (get_best_lap_time(game, world(), id, 0u) != 0x481907FFu) {
                    const u32 first = get_entry_data_word(game, world(), id);
                    const u32 difference = first - get_best_lap_time(game, world(), id, 0u);
                    local_C.x = difference;
                    if (difference == 0u) {
                        const Ptr<Object_0888DD84_current_scene_v2> current_scene = word(game, frame.at(0x290u));
                        if (id == current_scene->f22C && static_cast<s32>(current_scene->f300) >= 0) {
                            const u32 again = get_entry_data_word(game, world(), id);
                            local_C.x = again - word(game, word(game, frame.at(0x290u)) + 0x2FCu);
                        }
                    }
                }
            } else {
                if (word(game, frame.at(0xF0u)) != 0u) {
                    const u64 result = get_entry_differences(game, self, id, 1u, 0u);
                    local_C.x = static_cast<u32>(result);
                    local_C.y = static_cast<u32>(result >> 32);
                }
                if (find_position_of_id(game, world(), id) == 1u) {
                    const u64 result = get_entry_differences(game, self, id, 1u, 1u);
                    local_14.x = static_cast<u32>(result);
                    local_14.y = static_cast<u32>(result >> 32);
                }
            }
        }
        if (self->state == 2u) continue;
        if (func_08917898(game, manager()) == 1u) continue;
        for (u32 index = 0u; static_cast<s32>(index) < static_cast<s32>(func_08917840(game, manager())); ++index) {
            if (is_value_matching(game, manager(), id, static_cast<s32>(index)) != 0u)
                post_message_eighteen(game, self, index, element, &local_C);
            if (is_value_matching(game, manager(), word(game, word(game, frame.at(0x290u)) + 0x20Cu), static_cast<s32>(index)) != 0u)
                post_message_eighteen(game, self, index, 0u, &local_14);
        }
    }

    // second pass: one 5-word descriptor per id for the list at +0x18 (0xC tag, the id, two record words, a flag byte)
    cursor = word(game, frame.at(0x294u));
    u32 last = 0u;
    for (s32 done = 0; done != count; ++done) {
        const u32 id = *cursor;
        put(game, frame.at(0x20u), 0xCu);
        put(game, frame.at(0x28u), id);
        const Ptr<Object_0888DD84_first_v2> first = get_slot_subobject(game, world(), id);
        put(game, frame.at(0x2Cu), first->f74);
        const Ptr<Object_0888DD84_second> second = get_slot_subobject(game, world(), id);
        put(game, frame.at(0x30u), second->f14);
        ++cursor;
        const Ptr<Object_0888DD84_third> third = get_slot_subobject(game, world(), id);
        put8(game, frame.at(0x34u), third->f199 != 0u ? 1u : 0u);
        last = invoke_object_callback(game, pointer_cast<Object_088936A4>(self->callback_target), frame.at(0x20u));
    }
    return last;
}

} // namespace gt::game
