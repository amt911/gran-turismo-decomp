// Structured rewrites of functions from 088DF790 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x088D390C(owner->+0x61C, &first, &second, 6) with floats f12 = the f12 argument and f13 = 0, then
// 0x088E7894(self, a1, &first, &second) with float f12 = the f13 argument.
GT_FUNCTION(0x088E798Cu, set_up_slot_at_distance, Void, (Game &game, Ptr<Object_088E7790> self, u32 value, float ahead, float weight)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Vector3, local_C, 0xCu);
    const Ptr<Object_08865F04_2> owner = self->f0;
    compute_view_from_track(game, pointer_cast<Object_088C9544_1>(owner->f5E8.f28.fC), frame.at(0u), &local_C, 6u, ahead, 0.0f);
    set_up_slot_with_speed(game, self, value, frame.at(0u), address_of(local_C), weight);
}

// Attaches (`owner` (a1) nonzero: waits while +0x11 is set, sets +0x2C4 and +0xC; 0 when busy) or detaches
// (`owner` zero: clears +0x2C4 / +0xC, calls the old owner's virtual +0xD0, resets through 0x088E7EBC and 0x088E8A44),
// then resets the state block and the record at +0x2E4; returns 1 (0 when attach finds it busy).
GT_FUNCTION(0x088E8A84u, set_owner, Word, (Game &game, Ptr<Object_088E7E94> self, Ptr<Object_088A3710> owner)) {
    GT_FRAME(0x20u);
    u32 attached;
    if (owner != 0u) {
        if (self->f11 != 0u) {
            u32 tries = 1u;
            do {
                sleep_microseconds(game, 0x7D0u);
                ++tries;
            } while (self->f11 != 0u && tries != 0x1389u);
        }
        if (self->f4 != 0u && self->f2C4 != 0u) {
            return 0u;
        }
        attached = 1u;
        self->f2C4 = 1u;
        self->fC = owner;
    } else {
        const Ptr<Object_088A3710> old = self->fC;
        self->f2C4 = 0u;
        self->fC = 0u;
        if (old != 0u) call_virtual(game, old, 0xD0u, {old});
        self->f10 = 0u;
        set_mirrored_index(game, self, 0xFFFFFFFFu);
        self->f12 = 0u;
        set_mode(game, self, 9u);
        self->f1FC = 0xFFFFFFFFu;
        attached = 0u;
    }
    self->f15 = 1u;
    self->f2D8 = 0xFFFFFFFFu;
    self->f2DC = 0xFFFFFFFFu;
    self->f13 = 0u;
    self->f14 = 0u;
    self->f2B7 = 0u;
    self->f22 = 0u;
    self->f2A2 = 0u;
    self->f20 = 0xFFFFu;
    reset_race_times_and_state(game, address_of(self->f30));
    self->f2BC = 0xFFFFFFFFu;
    self->f2A0 = 0xFFu;
    self->f18 = 0u;
    self->f2C0 = 0u;
    self->f2A1 = 0u;
    for (u32 i = 0u; i != 3u; ++i) self->f2A4[i] = 0u;
    const Ptr<Object_088E82AC_mirror> first_record = pointer_cast<Object_088E82AC_mirror>(self->f2E4);
    if (first_record != 0u) {
        const Ptr<Object_088E8A84_slot> slot = get_sum_if_set(game, self);
        if (self->f1C == 0u) {
            first_record->f3 = 0u;  // the pointer read before the call
            put8(game, self->f2E4 + 0x36u, 0u);
            put8(game, self->f2E4 + 1u, 0u);
            put8(game, self->f2E4 + 0x3Du, 0xFFu);
            put8(game, self->f2E4 + 0x3Eu, 0u);
            if (self->fC == 0u) {
                slot->f0 = attached;
            } else {
                const Ptr<u8> counter = self->f2E4 + 0x3Fu;
                *counter += 1u;
                slot->f4 = u8_at(game, self->f2E4 + 0x3Fu);
                slot->f0 = attached;
            }
            put(game, self->f2E4 + 0x14u, attached);
        }
    }
    self->f2B4 = 1u;
    self->f2D0 = 0u;
    self->f2D4 = 0u;
    return 1u;
}

} // namespace gt::game
