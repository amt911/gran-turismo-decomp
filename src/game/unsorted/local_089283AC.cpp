// Functions that share the helpers of this file.
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Sets the four animation-state pairs through the global state table.
void set_state_pairs(Game &game, const u32 (&pairs)[4][2]) {
    for (const auto &pair : pairs) {
        const u32 table = get_static_zero_flag_instance(game);
        func_089161A0(game, table, 0u, pair[0], pair[1]);
    }
}

} // namespace

// Advances the state machine of the actor (self) for the given input/other object: updates its
// state pairs, runs the current phase and dispatches the pending step/list handling.
GT_FUNCTION(0x089283ACu, update_state_machine, Void, (Game &game, Ptr<Object_0891FC34_3> self, Ptr<Object_08865F04_2> other)) {
    Frame frame(game, 0x20u);
    Game &entry_game = game;
    Saved saved(entry_game.rt, entry_game.ctx, frame,
                {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    if (self->mode == 0xAu) {
        const u32 state = self->state_machine.kind;
        if (state == 1u || state == 2u) {
            set_state_pairs(game, {{1u, 1u}, {0u, 0u}, {2u, 0u}, {3u, 0u}});
        } else if (state == 3u) {
            set_state_pairs(game, {{1u, 0u}, {0u, 0u}, {2u, 1u}, {3u, 0u}});
        } else if (state == 4u) {
            set_state_pairs(game, {{1u, 0u}, {0u, 0u}, {2u, 0u}, {3u, 1u}});
        } else {
            set_state_pairs(game, {{1u, 0u}, {0u, 1u}, {2u, 0u}, {3u, 0u}});
        }
    } else {
        set_state_pairs(game, {{0u, 0u}, {1u, 0u}, {2u, 0u}, {3u, 0u}});
    }
    const Ptr<Object_08927148_1> phase = self->mode;
    if (phase == 0xBu) {
        if (is_neither_flag_set(game, self) != 0u) return;
        const u32 object = func_089273D8(game, self);
        if (call_virtual(game, object, 0xCu, {object, 0x20u}).v0 == 0u) return;
        frame.close();
        set_mode_and_apply(game, self, 3u);
        return;
    }
    if (phase != 0u && phase != 3u) return;
    if (is_neither_flag_set(game, self) != 0u) {
        if (phase == 0u && self->state == 0x22u) return;
        frame.close();
        step_cursor_on_input(game, self, address_of(self->modes[0u]));
        return;
    }
    const u32 previous = cycle_selected_entry(game, self, other);
    const u32 step = has_entry_data_field(game, self, other);
    u32 mode = 1u;
    u32 answer = 0u;
    if (step != 1u) {
        answer = cycle_counter_on_query(game, self);
        mode = self->mode_counter;
    }
    const bool same = previous == 1u;
    if (same || answer == 1u || u32(self->step) != step) {
        if (mode == 0u) set_mode_and_apply(game, self, 3u);
        else select_entry_from_record(game, self, address_of(self->modes[1u]));
    }
    self->step = step;
    if (mode != 1u) return;
    const Ptr<Object_08927148_1> slot = address_of(self->modes[1u]);
    step_cursor_on_input(game, self, slot);
    if (same) {
        slot->current_index = slot->next_index;
        select_entry_from_record(game, self, slot);
        set_target_vehicle(game, self, other, self->f1FB0);
    }
    frame.close();
    skip_to_usable_entry(game, self, slot, 0u, 0u);
}

} // namespace gt::game
