// Functions that share the helpers of this file.
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Destructor step: sets the vtable, hands the handle in the slot (+0 handle, +4 owner) back to its owner and clears it, then runs `finish`.
void release_slot(Game &game, u32 self, u32 vtable, u32 slot, u32 (*finish)(Game &, u32)) {
    GT_FRAME(0x10u);
    const u32 holder = self + slot;
    put(game, self, vtable);
    const u32 owner = word(game, holder + 4u);
    if (owner != 0u) {
        call_virtual(game, owner, 0u, {owner, word(game, holder)});
        put(game, holder + 4u, 0u);
        put(game, holder, 0u);
    }
    finish(game, self);
}
// Adds up the 64-bit results of a virtual method over the objects of the global list (node: +0 next, +4 object).
u64 total_over_list(Game &game, u32 slot) {
    GT_FRAME(0x10u);
    u32 low_total = 0u;
    u32 high_total = 0u;
    for (u32 node = g_item_list_head; node != 0u;) {
        const u32 object = word(game, node + 4u);
        const GuestResult result = call_virtual(game, object, slot, {object});
        node = word(game, node);
        const u32 sum = low_total + result.v0;
        high_total = high_total + result.v1 + (sum < low_total ? 1u : 0u);
        low_total = sum;
    }
    return pair(low_total, high_total);
}

} // namespace

// Destructor of `self`: releases the handle held at +0x70.
GT_FUNCTION(0x0887E290u, Class_08CC0FE8_destroy_and_free, Void, (Game &game, Ptr<Object_0887E1F8> self)) {
    release_slot(game, self, methods_08CC0FE8, 0x70u, with_words<func_0886A858>);
    operator_delete(game, self);
}

// Destructor of `self`: releases the handle held at +0x70.
GT_FUNCTION(0x0887E2F8u, Class_08CC1020_destroy_and_free, Void, (Game &game, Ptr<Object_0887E218> self)) {
    release_slot(game, self, methods_08CC1020, 0x70u, with_words<func_0886A858>);
    operator_delete(game, self);
}

// Destructor of `self`: releases the handle held at +0x70.
GT_FUNCTION(0x0887E3C8u, Class_08CC1090_destroy_and_free, Void, (Game &game, Ptr<Object_0887E268> self)) {
    release_slot(game, self, methods_08CC1090, 0x70u, with_words<func_0886A858>);
    operator_delete(game, self);
}

// Total over the global list of the objects' virtual method at table +0x48.
GT_FUNCTION(0x08B0D580u, sum_item_values, DoubleWord, (Game &game)) {
    return total_over_list(game, 0x48u);
}

// Total over the global list of the objects' virtual method at table +0x4C.
GT_FUNCTION(0x08B0D5FCu, sum_item_values_2, DoubleWord, (Game &game)) {
    return total_over_list(game, 0x4Cu);
}

// Destructor of `self`: releases the handle held at +0x4.
GT_FUNCTION(0x08C3F0A0u, Class_08CD7000_destroy, Void, (Game &game, Ptr<Object_08AF11A0> self)) {
    release_slot(game, self, methods_08CD7000, 0x4u, with_words<func_08AF20E8>);
    operator_delete(game, self);
}

} // namespace gt::game
