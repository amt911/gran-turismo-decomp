// Functions that share the helpers of this file.
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Queries the object held at *cell through `slot` of its table, builds a temporary from the answer with `convert`,
// copies it into `out` and destroys the temporary. Returns `out`.
u32 query_cell_into(Game &game, u32 out, u32 second, u32 cell, u32 slot, u32 convert) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 object = word(game, cell);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult answer = call_virtual(game, object, slot, {object, second});
    if (convert == 0x08A5DEE8u) {
        adhoc_new_long_object(game, &local_0, answer.a1, answer.v0, answer.v1);
    } else {
        new_long_holder_from_words(game, &local_0, answer.a1, answer.v0, answer.v1);
    }
    Holder_copy_3(game, out, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return out;
}

} // namespace

// Query of the object at *cell (slot 0x40), its answer passed to 0x08A83160 and copied into `out`.
GT_FUNCTION(0x08A831D0u, hLong_converted, Word, (Game &game, Ptr<hLong> out, u32 second, u32 cell)) {
    return query_cell_into(game, out, second, cell, 0x40u, 0x08A83160u);
}

// Query of the object at *cell (slot 0x50), its answer passed to 0x08A5DEE8 and copied into `out`.
GT_FUNCTION(0x08AA2330u, convert_cell_to_ulong, Void, (Game &game, u32 out, Ptr<Object_08A5DC48_1> cell)) {
    query_cell_into(game, out, cell, cell, 0x50u, 0x08A5DEE8u);
}

// Query of the object at *cell (slot 0x40), its answer passed to 0x08A83160 and copied into `out`.
GT_FUNCTION(0x08AA23A8u, func_08AA23A8, Void, (Game &game, u32 out, u32 cell)) {
    query_cell_into(game, out, cell, cell, 0x40u, 0x08A83160u);
}

// Frame loop of the object: while +0x25B3 is set, runs the pass at +0x30 and waits while +0x25B1 stays clear.
GT_FUNCTION(0x08AC50DCu, run_stream_playback_loop, Word, (Game &game, Ptr<Object_08AC4B78> self)) {
    const Ptr<Object_08ACD404_1> stream = address_of(self->stream_lock);
    const Ptr<Object_08B242AC> list = address_of(self->counter);
    GT_FRAME(0x20u);
    while (self->f25B3 != 0u) {
        if (self->f25B1 == 0u) {
            for (;;) {
                RecursiveLock_acquire(game, stream);
                const u32 base = list->f10;
                const u32 factor = list->read_index;
                const u32 other = list->stride;
                const u32 count = list->count;
                const u32 amount = base + factor * other;
                RecursiveLock_release(game, stream);
                if (count == 0u) break;
                float value = psp_mul(self->f2598, self->f259C);
                value = psp_mul(value, self->fade_level);
                value = psp_mul(value, self->last_value);
                set_channel_volumes_from_floats(game, self->counter.f20, value, value);
                write_to_channel_ring(game, self->counter.f20, amount, 0x1000u, 1u);
                RecursiveLock_acquire(game, stream);
                advance_read_position(game, list, 1u);
                if (u8_at(game, self + 0x25DCu) != 0u) {
                    put8(game, self + 0x25DCu, 0u);
                    pulse_first_waiter(game, stream);
                }
                RecursiveLock_release(game, stream);
                update_fade_level(game, self, float_of(0x3CBE37C6u));
                add_to_counter_locked(game, self, 0x400u);
                if (self->f25B3 == 0u) break;
                if (self->f25B1 != 0u) break;
            }
        }
        if (self->f25B3 == 0u) break;
        func_08B2EFDC(game, 0xFFFFFFFFu, 0xFFFFFFFFu);
    }
    return 0u;
}

} // namespace gt::game
