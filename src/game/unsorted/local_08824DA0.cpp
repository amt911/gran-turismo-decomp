// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Destroys every holder (one word each) in the range [first, last).
void destroy_holders(Game &game, u32 first, u32 last) {
    GT_FRAME(0x10u);
    for (u32 holder = first; holder != last; holder += 4u) gt_core_holder_destroy(game, holder);
}

} // namespace

// When `apply` is positive, sets the replay mode of the race operator taken from the context to the value (virtual +0x30)
// of the object held at `holder`.
GT_FUNCTION(0x08824DA0u, MRaceOperator_setReplayMode, Void, (Game &game, u32, u32 context, u32 apply, Ptr<Object_08824DA0_3> holder)) {
    GT_FRAME(0x20u);
    if (signed_of(apply) <= 0) return;
    GT_LOCAL(u32, slot, 0u);
    mRaceOperator_holder_from(game, &slot, context);
    const Ptr<Object_08824DA0_held> held = slot;
    if (held == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885BE34> operator_object = held->operator_object;
    gt_core_holder_destroy(game, &slot);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 mode = call_virtual(game, object, 0x30u, {object}).v0;
    RaceOperator_set_replay_mode(game, operator_object, mode);
}

// Passes three sums of floats of the object at self+0xC, each converted by 0x08B70F28, to 0x08B96B54 on the output under
// the keys 0x08C9F858, 0x08C9F868 and 0x08C9F878.
GT_FUNCTION(0x08871614u, Class_08CBF9A0_append_three_float_sums, Void, (Game &game, Ptr<Object_08871338> self, Ptr<Object_08871614_1> output)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088713A4_bound_holder> source = self->bound_holder;
    const float x = source->first_part.f18 + source->first_part.f0;
    const float y = source->second_part.f18 + source->second_part.f0;
    const float z = source->third_part.f0 + source->third_part.f18;
    const u64 first = float_to_double(game, x);
    append_formatted_string_2(game, output, text_08C9F858, static_cast<u32>(first), static_cast<u32>(first >> 32));
    const u64 second = float_to_double(game, y);
    append_formatted_string_2(game, output, text_08C9F868, static_cast<u32>(second), static_cast<u32>(second >> 32));
    const u64 third = float_to_double(game, z);
    frame.close();
    append_formatted_string_2(game, output, text_08C9F878, static_cast<u32>(third), static_cast<u32>(third >> 32));
}

// Clears the pointer pair at +0x14 of the object held by `self` and releases the control block that was at +0x18.
GT_FUNCTION(0x089069ACu, release_shared_pointer_2, Word, (Game &game, Ptr<Object_089069AC> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089069AC_result> inner = self->f0;
    const Ptr<Object_089069AC_block> block = inner->block;
    inner->f14 = 0u;
    inner->block = 0u;
    if (block == 0u) return inner;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    const Ptr<Object_089069AC_table> table = block->table;
    const u32 destroy = table->fC;
    frame.close();
    low_word_before(game, table);
    high_word_before(game, block + 8u);
    low_word_before(game, table);
    return call_address(game, destroy, {block}).v0;
}

// Destructor of the object without freeing it: releases its two members and leaves the base vtable.
GT_FUNCTION(0x08BBBD1Cu, Class_08CC40C0_destroy, Word, (Game &game, Ptr<Object_08BBB988> self)) {
    GT_FRAME(0x20u);
    const u32 list_begin = word(game, self + 0x10u);
    const u32 list_end = self->second_list.f4;
    self->head = pointer_cast<Object_08889D4C_1>(methods_08CC40C0);
    func_08BBB838(game, list_begin, list_end);
    const u32 list = word(game, self + 0x10u);
    if (list != 0u) gt_libc_free(game, list);
    func_08BBBA34(game, word(game, self + 4u), self->first_list.f4);
    const Ptr<Object_08889D4C_1> buffer = word(game, self + 4u);
    if (buffer != 0u) gt_libc_free(game, buffer);
    self->head = pointer_cast<Object_08889D4C_1>(methods_08CC4040);
    return methods_08CC4040;
}

// Destroys the holders in [first, last).
GT_FUNCTION(0x08C2AD88u, destroy_holder_range_3, Void, (Game &game, u32 first, u32 last, u32)) {
    destroy_holders(game, first, last);
}

// Destroys the holders in [first, last).
GT_FUNCTION(0x08C3BB10u, destroy_holders_via_helper, Void, (Game &game, Ptr<u32> first, Ptr<Object_08B859C4_1> last, u32)) {
    destroy_holders(game, first, last);
}

} // namespace gt::game
