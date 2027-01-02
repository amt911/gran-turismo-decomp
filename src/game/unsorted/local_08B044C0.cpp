// Functions that share the helpers of this file.
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08C4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 entry_at(Game &game, u32 container, s32 index) {
    if (index < 0) return 0u;
    return word(game, container) + (static_cast<u32>(index) << 8) - (static_cast<u32>(index) << 4);
}

} // namespace

GT_FUNCTION(0x08B044C0u, step_body_simulation, Void, (Game &game, Ptr<Object_08AFD994_1> self, float dt)) {
    const Ptr<Object_08C48120_1> view = self + 0x1Cu;
    GT_FRAME(0x80u);

    // The original also loads the second chain's first entry address (a dead value) and so reads through +0x24.
    if (view->position >= 0) (void)word(game, word(game, self + 0x24u));
    Ptr<Object_08B02938_table> container = view->table;
    u32 entry = entry_at(game, container, view->index);
    while (entry != 0u) {
        const u32 flags = Ptr<Object_08AFF62C>(entry)->fE2;
        if ((flags & 0x4u) == 0u && (flags & 0x80u) == 0u && (flags & 0x100u) == 0u)
            integrate_forces(game, entry, self + 0xB4u, dt);
        entry = entry_at(game, container, Ptr<Object_08AFF62C>(entry)->fE8);
    }

    update_element_collisions(game, self);
    solve_record_chain_constraints(game, self, dt);

    container = view->table;
    entry = entry_at(game, container, view->index);
    while (entry != 0u) {
        const u32 flags = Ptr<Object_08AFD67C>(entry)->flags;
        if ((flags & 0x4u) == 0u && (flags & 0x80u) == 0u) {
            advance_motion_step(game, entry, dt);
            const Ptr<Object_08B03BD0_first> first = self->record_array.row_count;
            if (first != self->record_array.constraint_count) (void)update_downward_query(game, entry, first->f0);
        }
        entry = entry_at(game, container, Ptr<Object_08AFD67C>(entry)->fE8);
    }
}

} // namespace gt::game
