// Structured rewrites of functions from 088C41AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA0.hpp"
#include "gt/types/088C.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Stores value (a1) at self + 0x18 (or clears it when zero) and, when set, looks up the three names 0x08CA0A7C,
// 0x08CA0A8C and 0x08CA0AA0 with 0x08AF6EA8(value, name), storing the results at +0x1C, +0x20 and +0x24.
// v0 = value on entry and on exit.
GT_FUNCTION(0x088C9630u, set_source_and_find_three_entries, Void, (Game &game, Ptr<Object_088C9630> self, Ptr<Object_088C7844_1> value)) {
    GT_FRAME(0x10u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    self->source = 0u;
    if (value == 0u) return;
    self->source = value;
    self->first_entry_index = find_entry_index_by_name(game, value, text_08CA0A7C);
    self->f20 = find_entry_index_by_name(game, self->source, text_08CA0A8C);
    self->f24 = find_entry_index_by_name(game, self->source, text_08CA0AA0);
}

} // namespace gt::game
