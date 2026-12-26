// Functions that share the helpers of this file.
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Sets the four animation-state pairs through the global state table.
void set_state_pairs(Game &game, const u32 (&pairs)[4][2]) {
    for (const auto &pair : pairs) {
        const u32 table = func_08916474(game);
        func_089161A0(game, table, 0u, pair[0], pair[1]);
    }
}

} // namespace

// Advances the state machine of the actor (self) for the given input/other object: updates its
// state pairs, runs the current phase and dispatches the pending step/list handling.
GT_FUNCTION(0x089283ACu, func_089283AC, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x20u);
    Game &entry_game = game;
    Saved saved(entry_game.rt, entry_game.ctx, frame,
                {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    if (word(game, self + 0x1FB8u) == 0xAu) {
        const u32 state = word(game, self + 0x1D1Cu);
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
    const u32 phase = word(game, self + 0x1FB8u);
    if (phase == 0xBu) {
        if (func_089273B4(game, self) != 0u) return;
        const u32 object = func_089273D8(game, self);
        if (call_virtual(game, object, 0xCu, {object, 0x20u}).v0 == 0u) return;
        frame.close();
        func_089281E4(game, self, 3u);
        return;
    }
    if (phase != 0u && phase != 3u) return;
    if (func_089273B4(game, self) != 0u) {
        if (phase == 0u && word(game, self + 0x1FCu) == 0x22u) return;
        frame.close();
        func_08927D14(game, self, self + 0x2184u);
        return;
    }
    const u32 previous = func_089275B0(game, self, other);
    const u32 step = func_08927EAC(game, self, other);
    u32 mode = 1u;
    u32 answer = 0u;
    if (step != 1u) {
        answer = func_08927E4C(game, self);
        mode = word(game, self + 0x2050u);
    }
    const bool same = previous == 1u;
    if (same || answer == 1u || u8_at(game, self + 0x2054u) != step) {
        if (mode == 0u) func_089281E4(game, self, 3u);
        else func_089274C8(game, self, self + 0x2194u);
    }
    put8(game, self + 0x2054u, step);
    if (mode != 1u) return;
    const u32 slot = self + 0x2194u;
    func_08927D14(game, self, slot);
    if (same) {
        put(game, slot + 8u, word(game, slot + 0xCu));
        func_089274C8(game, self, slot);
        func_089200CC(game, self, other, word(game, self + 0x1FB0u));
    }
    frame.close();
    func_08927BE4(game, self, slot, 0u, 0u);
}

} // namespace gt::game
