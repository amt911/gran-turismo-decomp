// Structured rewrites of functions from 0887894C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object method (a0 = object): builds a pair of shared pointers and a temporary, converts the pair into the frame,
// frees the pair's first word when non-null, then runs 0x0896275C(object) and clears +0x30 and +0x2C.
GT_FUNCTION(0x0887B060u, reset_entry, Void, (Game &game, Ptr<Object_0887B060> self)) {
    GT_FRAME(0x30u);
    const u32 pair = frame.at(4u);
    clear_seven_words_3(game, pair);
    copy_assign_holder(game, address_of(self->pair_holder), pair);
    release_shared_blocks_2(game, frame.at(0x10u));
    destroy_shared_entry_range_2(game, word(game, frame.at(4u)), word(game, frame.at(8u)), frame.at(0u));
    const u32 pending = word(game, frame.at(4u));
    if (pending != 0u) gt_libc_free(game, pending);
    destroy_two_shared_pointer_members(game, pointer_cast<Object_088D8B20_1>(self));
    self->second_source = 0u;
    self->source = 0u;
}

// Object method (a0 = self, a1 = source, a2 = second): stores source and second at +0x2C/+0x30, builds two shared
// pointers through 0x08963418 and assigns them to self->+0/+4 and +8/+0xC (retain new block, release old), then
// releases the temporary and finishes with 0x0887B40C(self, 0, 0).
GT_FUNCTION(0x0887B980u, set_sources_and_rebuild_entries, Void, (Game &game, Ptr<Object_0887B060> self, u32 source, u32 second)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08963418_1, local_0, 0u);
    self->source = source;
    self->second_source = second;
    local_0.first_id = source;
    local_0.second_id = second;
    construct_shared_object_pair(game, frame.at(8u), &local_0);
    const auto assign_slot = [&](Ptr<Object_0887B980_slot_assign_slot> slot, u32 block) {
        if (block != slot->f0) {
            retain_block(game, block);
            release_block(game, slot->f0);
            slot->f0 = block;
        }
    };
    self->f0 = word(game, frame.at(8u));
    assign_slot(address_of(self->first_slot), word(game, frame.at(0xCu)));
    self->f8 = word(game, frame.at(0x10u));
    assign_slot(address_of(self->second_slot), word(game, frame.at(0x14u)));
    release_shared_blocks_2(game, frame.at(8u));
    rebuild_two_position_entries(game, self, 0u, 0u);
}

// Object method (a0 = self, a1 = value): runs 0x0887BB3C(self->+4) and tail-calls 0x0887B768(self->+4, value).
GT_FUNCTION(0x0887BC90u, Class_08CBFDA8_add_car_after_building_children, Word, (Game &game, Ptr<Object_08869D28_1> self, Ptr<Object_08838DA8_1> value)) {
    {
        GT_FRAME(0x10u);
        build_missing_child_objects(game, self->entry_store);
    }
    return add_car_to_free_slot(game, self->entry_store, value);
}

// Object method (self = object) returning float: the virtual +0x3C of object->+0x50 (tail call), or 0.0f when null.
GT_FUNCTION(0x0887D310u, get_child_float, Float, (Game &game, Ptr<Object_0887D310> self)) {
    const u32 object = self->f50;
    if (object == 0u) return 0.0f;
    float_before(game, 0.0f);
    return call_slot(game, object, 0x3Cu, {object}).f0;
}

// Object method (self = object): the virtual +0x20 of object->+0x50 (tail call); nothing when it is null.
GT_FUNCTION(0x0887D33Cu, forward_to_child, Void, (Game &game, Ptr<Object_0887D33C> self, u32 a1)) {
    const Ptr<Object_0887D33C_child> child = self->child;
    if (child == 0u) return;
    const u32 target = child->f0->f20;
    call_address(game, target, {child, a1});
}

} // namespace gt::game
