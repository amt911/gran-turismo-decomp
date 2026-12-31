// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_holder(Game &game, u32 value) {
    if (value == 0u) return;
    const u32 count = word(game, value + 4u);
    put(game, value + 4u, count - 1u);
    if (count != 1u) return;
    {
        const u32 table = word(game, value);
        const u32 function = word(game, table + 0x08u);
        const GuestResult result = call_pointer(game, function, {value});
    }
    const u32 weak = word(game, value + 8u);
    put(game, value + 8u, weak - 1u);
    if (weak == 1u) {
                        const u32 table = word(game, value);
                        const u32 function = word(game, table + 0x0Cu);
                        const GuestResult result = call_pointer(game, function, {value});
                    }
}

void assign_holder(Game &game, u32 slot, u32 value) {
    if (value == word(game, slot)) return;
    if (value != 0u) {
        put(game, value + 4u, word(game, value + 4u) + 1u);
    }
    release_holder(game, word(game, slot));
    put(game, slot, value);
}

} // namespace

GT_FUNCTION(0x0886473Cu, reset_entry_members, Void, (Game &game, Ptr<Object_0885F3C0> self)) {
    GT_FRAME(0x50u);
    const u32 temporary = frame.at(0x10u);
    for (u32 i = 0u; i < 7u; ++i) put(game, temporary + i * 4u, 0u);
    if (self + 0x44A0u != temporary) {
        const Ptr<Object_088E884C_1> first = self->holder.begin;
        const u32 second = self->holder.end;
        const u32 third = self->holder.capacity_end;
        self->holder.begin = 0u;
        self->holder.end = 0u;
        self->holder.capacity_end = 0u;
        put(game, frame.at(0x0Cu), third);
        put(game, frame.at(0x04u), first);
        put(game, frame.at(0x08u), second);
        destroy_shared_entry_range_2(game, first, second, frame.at(0x01u));
        const u32 begin = word(game, frame.at(0x04u));
        if (begin != 0u) gt_libc_free(game, begin);
        assign_shared_entry_vector(game, address_of(self->holder), temporary);
        const u32 answer = word(game, frame.at(0x1Cu));
        self->holder.fC = answer;
        assign_holder(game, self + 0x44B0u, word(game, frame.at(0x20u)));
        const u32 answer_2 = word(game, frame.at(0x24u));
        self->holder.f14 = answer_2;
        assign_holder(game, self + 0x44B8u, word(game, frame.at(0x28u)));
    }
    release_holder(game, word(game, frame.at(0x28u)));
    release_holder(game, word(game, frame.at(0x20u)));
    destroy_shared_entry_range_2(game, word(game, frame.at(0x10u)), word(game, frame.at(0x14u)), frame.at(0x00u));
    const u32 begin = word(game, frame.at(0x10u));
    if (begin != 0u) gt_libc_free(game, begin);
    destroy_two_shared_pointer_members(game, address_of(self->f4490));
}

} // namespace gt::game
