// Structured rewrites of functions from 0885F430 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE2.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0890.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/video_memory.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Passes two members of the object (argument 0) as arguments 2 and 0 to 0x0890F1C0.
GT_FUNCTION(0x0885F430u, func_0885F430, Void, (Game &game, Ptr<Object_0885F430> self, u32 owner)) {
    read_file_into_shared_buffer(game, address_of(self->shared_buffer), owner, self + 0x4508u);
}

// Sets two flag bytes on the object reached through *self and its +0x5AC member; leaves *self in v0.
GT_FUNCTION(0x0885F444u, set_two_flags, Word, (Game &game, Ptr<Object_0885F444> self)) {
    self->f0->f5AA = 1u;
    const Ptr<Object_08829FB8_result> owner = self->f0;
    owner->f5AC->f5C0 = 1u;
    return owner;
}

// Calls 0x0885FAA4(*self, index, -1); returns its result.
GT_FUNCTION(0x0885FC2Cu, set_up_entry_by_index, Word, (Game &game, Ptr<Object_0885FC2C> self, u32 index)) {
    GT_FRAME(0x10u);
    return set_up_entry_from_record(game, self->record, index, 0xFFFFFFFFu);
}

// Calls 0x08860C80(*self, index, value, -1); returns its result.
GT_FUNCTION(0x08860FD8u, build_entry_car_without_partner, Word, (Game &game, Ptr<Object_08860FD8> self, u32 index, Ptr<Object_0881AFA0_1> source)) {
    GT_FRAME(0x10u);
    return build_entry_car(game, self->f0, index, source, 0xFFFFFFFFu);
}

// When index (a1) is not negative: looks up the car in the owner's table, deep-copies it into `source` (a2) when both
// are set, then tail-calls 0x088D7D04(table, index). Returns a2 untouched when index is negative.
GT_FUNCTION(0x08861C2Cu, withdraw_entry_and_copy_car, Void, (Game &game, Ptr<Object_0885E430> self, u32 index, Ptr<Object_0881AFA0_1> source)) {
    if (signed_of(index) < 0) return;
    GT_FRAME(0x10u);
    const Ptr<Object_08861C2C_found> found = get_entry_vehicle(game, self->owner->session, index);
    if (found != 0u && source != 0u) CarParameter_deep_copy(game, source, address_of(found->car_parameters));
    const Ptr<Object_08865F04_2> table = self->owner->session;
    frame.close();
    withdraw_entry_and_linked(game, table, index);
}

// Sets byte +0x5C0 of the owner's +0x5AC member to 1; returns the owner.
GT_FUNCTION(0x088622B8u, func_088622B8, Word, (Game &game, Ptr<Object_088622B8> self)) {
    const Ptr<Object_0882A588_result> owner = self->owner;
    owner->f5AC->f5C0 = 1u;
    return owner;
}

// Forwards to 0x08864B60 with the object's fields +0x74 and +0x84 as arguments 2 and 3.
GT_FUNCTION(0x08865D10u, func_08865D10, Void, (Game &game, Ptr<Object_08863348> self, u32 count)) {
    carve_request_buffers(game, self, count, self->f74, self->f84);
}

// Tail-calls 0x088664B4(1, 0xFFFF).
GT_FUNCTION(0x088664F8u, func_088664F8, Word, (Game &game)) {
    return init_or_delete_static_mutex(game, 1u, 0xFFFFu);
}

// Tail-calls 0x088664B4(0, 0xFFFF).
GT_FUNCTION(0x08866504u, func_08866504, Word, (Game &game)) {
    return init_or_delete_static_mutex(game, 0u, 0xFFFFu);
}

// mode 1 sets f0 = 1.0 and v0 = 0xFFFF, and for which 0xFFFF clears the slot at 0x08CE2E0C and the block at 0x08CE2DF4
// (with 1.0 at +8, +0xC, +0x10); mode 0 with which 0xFFFF calls 0x08B59ADC(slot) and clears the slot. v0 = 0xFFFF else.
GT_FUNCTION(0x088669F8u, init_or_release_static_state, Word, (Game &game, u32 mode, u32 which)) {
    constexpr u32 kSlot = &g_owner_view_record;
    constexpr u32 kBlock = &g_owner_view_x;
    GT_FRAME(0x10u);
    if (mode == 1u) {
        const float one = 1.0f;
        if (which == 0xFFFFu) {
            put(game, kSlot + 4u, 0u);
            put_float(game, kBlock + 0x10u, one);
            put(game, kBlock + 0x14u, 0u);
            put(game, kSlot, 0u);
            put(game, kBlock, 0u);
            put(game, kBlock + 4u, 0u);
            put_float(game, kBlock + 8u, one);
            put_float(game, kBlock + 0xCu, one);
        }
    } else if (mode == 0u) {
        if (which == 0xFFFFu) {
            render::give_video_memory(game, word(game, kSlot));
            put(game, kSlot + 4u, 0u);
            put(game, kSlot, 0u);
            return kSlot;
        }
    }
    return 0xFFFFu;
}

// Tail-calls 0x088669F8(1, 0xFFFF).
GT_FUNCTION(0x08866A84u, func_08866A84, Word, (Game &game)) {
    return init_or_release_static_state(game, 1u, 0xFFFFu);
}

} // namespace gt::game
