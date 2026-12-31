// Structured rewrites of functions from 088B243C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Redraws the text object a0: retires every plain ASCII character record, links each character with every later equal one,
// then draws the plain ASCII records again. Returns 0, or the left-over low half of the text length when the text is empty.
GT_FUNCTION(0x088B243Cu, redraw_ascii_characters, Void, (Game &game, Ptr<Object_088B16E0> object)) {
    GT_FRAME(0x40u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    const Ptr<Object_088B3D38> text = address_of(object->settings_buffer);
    refresh_every_third_call(game, text, object);
    u32 length = text->length;
    GT_LOCAL(u32, records_at, 4u);
    GT_LOCAL(u32, last_at, 0u);
    u32 records = object->element_pool.elements;
    records_at = object + 0x2DCu;
    if (length == 0u) {
        return;
    }

    u32 record = records;
    for (u32 i = 0u; i < length; ++i, record += 0x400u) {
        if (text->f0[i] >= 0) {
            forward_unless_type_four(game, record);
            length = text->length;
        }
    }

    records = word(game, records_at);
    const u32 total = length;
    if (total == 0u) {
        return;
    }
    const u32 last = total - 1u;
    last_at = last;
    if (last != 0u) {
        for (u32 i = 0u; i < last; ++i) {
            if (text->f0[i] < 0) continue;
            const Ptr<Object_088B45BC> start = records + i * 0x400u;
            for (u32 j = i + 1u; j != total; ++j) {
                const Ptr<s8> characters = text->f0;
                const s32 wanted = characters[i];
                const s32 found = characters[j];
                if (wanted == found) {
                    update_car_pair_interaction(game, start, records + j * 0x400u);
                }
            }
        }
        records = word(game, records_at);
        length = text->length;
    }

    record = records;
    for (u32 i = 0u; i < length; ++i, record += 0x400u) {
        if (text->f0[i] >= 0) {
            reset_unless_type_four(game, record);
            length = text->length;
        }
    }
}

// Sets up the car and screen of entry index (a1) of race self (a0): kind (a2) goes to the info builder,
// hidden (hidden_flag, byte) skips the on-screen updates and quiet (t0, byte) skips the last view notification.
GT_FUNCTION(0x088DD144u, set_up_race_entry, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index, u32 kind, u32 hidden_flag, u32 quiet_flag)) {
    Frame frame(game, 0xA0u);
    const Ptr<Object_088E7E94> car = address_of(self->slot_table->entries[index]);
    const u32 is_one_at = frame.at(0x50u);
    const u32 entry_at = frame.at(0x54u);
    const u32 hidden_at = frame.at(0x58u);
    const u32 quiet_at = frame.at(0x5Cu);
    put(game, hidden_at, hidden_flag & 0xFFu);
    put(game, quiet_at, quiet_flag & 0xFFu);
    enter_state_three(game, car);
    if (can_act(game, car, word(game, hidden_at)) == 0u) return;

    const Ptr<Object_08861CB0_1> race = address_of(self->course_codes[0u]);
    u32 mode = RaceParameter_start_type(game, race);
    put(game, entry_at, get_selected_slot_object(game, word(game, self + 0x14Cu), index));
    put(game, is_one_at, car->is_player == 1u ? 1u : 0u);
    u32 full = 1u;
    if (RaceParameter_race_type(game, race) != 0u) {
        full = u8_at(game, word(game, self + 0x130u) + 0x18u) != 0u ? 1u : 0u;
    }
    if (word(game, is_one_at) != 0u) {
        const Ptr<Object_088DE24C_2> source = self->race_session.channel.node.f4;
        if (source != 0u && func_088E4860(game, source, index) != 0u) full = 1u;
    }
    const u32 info = frame.at(0x24u);
    const u32 info_2 = frame.at(0x30u);
    clear_contact_record(game, info);
    s32 laps = 0;
    if (word(game, is_one_at) == 0u || full != 0u) {
        mode = RaceParameter_start_type(game, race);
        if (mode == 2u && RaceParameter_race_type(game, race) == 1u) {
            mode = is_mask_bit_set_2(game, self, index) == 0u ? 1u : 2u;
        }
        if (mode == 0u || mode == 10u || mode == 13u || mode == 14u) {
            set_mode(game, car, 1u);
        } else if (mode == 2u) {
            set_mode(game, car, 3u);
            kind = func_088E7F14(game, car);
        } else {
            set_mode(game, car, 7u);
        }
        get_start_pose_by_kind(game, frame.at(0u), pointer_cast<Object_088D2A74>(self->race_session.channel.first_node), kind, mode);
        copy_contact_record(game, info, frame.at(0u));
        laps = s32_at(game, frame.at(0x40u));
        set_attached_vector(game, car, info, info_2);
    } else {
        get_attached_vector(game, car, info, info_2);
    }
    reset_car_entry_state(game, car);
    self->entry_flags[index].f0 = 1u;
    if (word(game, hidden_at) == 0u) {
        const Ptr<Object_08891080_2> view = word(game, self + 0x148u);
        call_virtual(game, view, 0x24u, {view, index});
    }

    const Ptr<Object_088DC180> screen = word(game, self + 0x130u);
    const Ptr<Object_088D9B9C_table> cars = self->slot_table;
    const Ptr<Object_08891080_2> view = word(game, self + 0x148u);
    const s32 other = screen->other_slots[index];
    const Ptr<Object_0887B1F4_table_v2> view_table = view->method_table;
    const u32 other_state = cars->entries[other].is_player;
    const u32 pick = is_entry_value_below_minus_one(game, self, index);
    const u32 other_is_one = other_state == 1u ? 1u : 0u;
    call_address(game, view_table->race_entry_setup, {view, index, info, info_2, other_is_one, pick, word(game, entry_at), self->list_table});

    if (mode != 12u && laps > 0) {
        const Ptr<Object_08865F04_2> board = word(game, self + 0x14Cu);
        const float shown_speed = float_at(game, frame.at(0x3Cu));
        const s32 limit = signed_of(call_virtual(game, board, 0x34u, {board, index}, {shown_speed}).v0);
        if (limit > 0) laps = limit < laps ? limit : laps;
        const float speed = static_cast<float>(laps) * float_of(0x3E8E38E4u);
        const Ptr<Object_08891080_2> target = word(game, self + 0x148u);
        call_virtual(game, target, 0x44u, {target, index}, {speed});
    }
    const Ptr<Object_088DD144_found> found = get_selected_slot_object(game, word(game, self + 0x14Cu), index);
    if (found != 0u) found->f10 = 0u;
    const Ptr<Object_088A3710> sound = car->linked_object;
    run_first_slot_routine_with_one(game, self, index);
    run_second_slot_routine_with_zero(game, self, index);
    if (signed_of(car->f1FC) < -1) {
        call_virtual(game, sound, 0x60u, {sound});
        clear_slot_flags_and_object(game, self, index);
    }
    const Ptr<Object_088CEF14_4> clock_source = word(game, self + 0x14u);
    const Ptr<Object_088D1858_2> timer = pointer_cast<Object_088D1858_2>(self->race_session.channel.head);
    const Ptr<Object_08898918_1> clock = func_088FE518(game, pointer_cast<Object_088FE518>(clock_source));
    const float level = float_at(game, frame.at(0x3Cu));
    u32 running = 1u;
    if (RaceParameter_race_type(game, race) != 1u) {
        running = RaceParameter_race_type(game, race) == 2u ? 1u : 0u;
    }
    init_progress_from_object(game, car, timer, clock, running, level);

    if (word(game, hidden_at) == 0u) {
        const Ptr<Object_08865F04_2> board = word(game, self + 0x14Cu);
        call_virtual(game, board, 8u, {board, index});
        const Ptr<Object_088DB5CC_1> overlay = self->f5CC;
        if (overlay != 0u) call_virtual(game, overlay, 0x14u, {overlay, index});
    }
    if (self->f5CC != 0u) {
        u32 penalty = RaceParameter_penalty_level(game, race);
        const u32 target = get_slot_selected_object(game, self, index);
        if (word(game, is_one_at) != 0u || target == 0u || call_virtual(game, target, 0x58u, {target}).v0 == 0u) penalty = 0u;
        const Ptr<Object_088DB5CC_1> overlay = self->f5CC;
        call_virtual(game, overlay, 0x28u, {overlay, index, penalty});
        const Ptr<Object_088DB5CC_1> again = self->f5CC;
        call_virtual(game, again, 0x20u, {again, index});
    }
    func_088DAA84(game, self);
    flag_and_enter_state_three(game, car);
    if (func_088D5D34(game, race) != 0xFFFFFFFFu) {
        const u64 time = get_time_milliseconds(game, self);
        set_timestamp(game, pointer_cast<Object_088E84B8>(car), 0u, static_cast<u32>(time), static_cast<u32>(time >> 32));
    }
    const Ptr<Object_0888B208> marker = word(game, self + 0x134u);
    if (marker != 0u && word(game, hidden_at) == 0u) {
        const Ptr<Object_088DB0AC_table> table = marker->method_table;
        const Ptr<Object_088A3710> field_C = car->linked_object;
        const u32 function = table->f10;
        low_word_before(game, table);
        call_address(game, function, {marker, index, word(game, is_one_at), field_C, word(game, entry_at)});
    }
    const u32 driver = get_slot_selected_object(game, self, index);
    if (driver != 0u && get_entry_control_type(game, self, index) == 0u &&
        call_virtual(game, driver, 0x58u, {driver}).v0 != 0u) {
        get_driving_line_disp_flags(game);
        set_all_entry_flags(game);
    }
    if (func_088DA0BC(game, self) == 0u || word(game, quiet_at) != 0u) return;
    const Ptr<Object_08891080_2> view_now = word(game, self + 0x148u);
    const u32 state = car->is_player;
    const Ptr<Object_0887B1F4_table_v2> table = view_now->method_table;
    const u32 state_is_one = state == 1u ? 1u : 0u;
    const u32 function = table->f3C;
    low_word_before(game, table);
    call_address(game, function, {view_now, index, state_is_one, driver});
}

} // namespace gt::game
