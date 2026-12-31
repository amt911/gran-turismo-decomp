// Functions that share the helpers of this file.
#include "gt/types/08A8.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

GuestResult call_table_a1(Game &game, u32 object, u32 slot) {
    const u32 table = word(game, object);
    const u32 method = word(game, table + slot);
    low_word_before(game, table);
    return call_address(game, method, {object, method});
}

} // namespace

GT_FUNCTION(0x08A8B36Cu, multiply_self_by_virtual_double, Word, (Game &game, Ptr<Object_08A8B36C> self, u32 destination, u32, Ptr<Object_08A8B36C_3> callable_holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A8B36C_object> object = callable_holder->f0;
    const u32 low = self->low;
    const u32 high = self->high;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult method = call_table_a1(game, object, 0x58u);
    const u64 compared = multiply_doubles(game, low, high, method.v0, method.v1);
    construct_double_holder_in_place(game, &local_0, high, static_cast<u32>(compared), static_cast<u32>(compared >> 32));
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
