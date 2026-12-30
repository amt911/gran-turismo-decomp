// Structured rewrites of functions from 08994F84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns 0x08CF0000 in v0 and tail-calls 0x08994E6C with the global word at 0x08CF4468 as its argument.
GT_FUNCTION(0x08994F84u, mScrollable_fill_class, Word, (Game &game)) {
    const Ptr<Object_08808D54> global = g_scrollable_class;
    return mScrollable_register_members(game, global);
}

// Tail-calls 0x08995188 with (1, 0xFFFF).
GT_FUNCTION(0x089952B0u, mScrollRange_enlist_at_start, Word, (Game &game)) {
    return mScrollRange_enlist_class(game, 1u, 0xFFFFu);
}

// Writes the two vtables 0x08CC9D40 (+0x38) and 0x08CC9AE8 (+0) into the object and tail-calls 0x08994D78(object).
GT_FUNCTION(0x08995714u, mScrollRange_destroy_2, Word, (Game &game, Ptr<mScrollRange> object)) {
    object->method_table_2 = methods_08CC9D40;
    object->method_table = methods_of_mScrollRange;
    return mScrollable_destroy_2(game, pointer_cast<mScrollable>(object));
}

// Same as 0x08995714: writes the vtables 0x08CC9D40 (+0x38) and 0x08CC9AE8 (+0) and tail-calls 0x08994D78(object).
GT_FUNCTION(0x08995730u, mScrollRange_destroy, Word, (Game &game, Ptr<mScrollRange> object)) {
    object->method_table_2 = methods_08CC9D40;
    object->method_table = methods_of_mScrollRange;
    return mScrollable_destroy_2(game, pointer_cast<mScrollable>(object));
}

// Returns 0x08CF0000 in v0 and tail-calls 0x08995794 with the global word at 0x08CF44BC as its argument.
GT_FUNCTION(0x08995894u, mScrollRange_fill_class, Word, (Game &game)) {
    const Ptr<Object_08808D54> global = g_scroll_range_class;
    return mScrollRange_register_members(game, global);
}

// Calls 0x08BF0A98(); if the word at result+0x14 is null, tail-calls 0x08A027C8(object).
GT_FUNCTION(0x089959D4u, mScrollRange_property_map, Word, (Game &game, Ptr<mScrollRange> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089959D4_answer> answer = get_empty_scroll_range_property_map(game);
        if (answer->f14 != 0u) return answer;
    }
    return mComposite_property_map(game, object);
}

// Tail-calls 0x08995F54 with (1, 0xFFFF).
GT_FUNCTION(0x0899619Cu, mScrollClip_enlist_at_start, Word, (Game &game)) {
    return mScrollClip_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08995F54 with (0, 0xFFFF).
GT_FUNCTION(0x089961A8u, mScrollClip_enlist_at_end, Word, (Game &game)) {
    return mScrollClip_enlist_class(game, 0u, 0xFFFFu);
}

// When flag (a1) is set: calls 0x089966DC(object, flag, &x, &y) to fill two floats, copies them (y into the second slot)
// and calls 0x0896A9C4(word(object+0x130), &x, &y, 0, 0).
GT_FUNCTION(0x089969BCu, mScrollClip_warp, Void, (Game &game, Ptr<Object_089699D8> object, Ptr<Object_08808D54> flag)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, x, 0u);
    GT_LOCAL(float, y, 4u);
    if (flag == 0u) return;
    compute_target_scroll_position(game, object, flag, &x, &y);
    bits(local_C) = bits(x);
    bits(local_8) = bits(y);
    set_bounds_2(game, pointer_cast<Object_08808D54>(object->scrollbar), &local_C, &local_8, 0u, 0u);
}

// Calls 0x08BF19D4(); if the word at result+0x14 is null, tail-calls 0x08A027C8(object).
GT_FUNCTION(0x089978C8u, mScrollClip_property_map, Word, (Game &game, Ptr<Object_089699D8> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089978C8_answer> answer = get_empty_scroll_clip_property_map(game);
        if (answer->f14 != 0u) return answer;
    }
    return mComposite_property_map(game, object);
}

// Destructor (a0 = object): writes the vtables 0x08CCBE20 (+0) and 0x08CCC078 (+0x38), destroys the members at +0x184
// and +0x180, tears down the two 0xC-byte vector records at +0x164 and +0x158, releases the weak member at +0x154 and
// continues in 0x08994D78(object).
GT_FUNCTION(0x0899796Cu, mScrollClip_destroy_2, Word, (Game &game, Ptr<Object_089699D8> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_089699D8_0>(methods_of_mScrollClip);
    self->secondary_method_table = methods_08CCC078;
    gt_core_holder_destroy(game, self + 0x184u);
    gt_core_holder_destroy(game, address_of(self->current_array_element));
    if (self + 0x158u != 0u && self + 0x158u != self + 0x170u) {
        for (u32 record = self + 0x164u; record >= self + 0x158u; record -= 0xCu) {
            func_08BF0F4C(game, Ptr<Object_0899796C_record>(record)->f0, Ptr<Object_0899796C_record>(record)->f4);
            const u32 current = Ptr<Object_0899796C_record>(record)->f0;
            if (current != 0u) free_memory(game, current);
        }
    }
    const Ptr<Object_08808D54> member = self->source.f4;
    if (member != 0u) gt_core_object_release_weak(game, member);
    return mScrollable_destroy_2(game, pointer_cast<mScrollable>(self));
}

// Returns 0x08CF0000 in v0 and tail-calls 0x08998CF4 with the global word at 0x08CF4518 as its argument.
GT_FUNCTION(0x08999208u, mScrollClip_fill_class, Word, (Game &game)) {
    const Ptr<Object_08808D54> global = g_scroll_clip_class;
    return mScrollClip_register_members(game, global);
}

} // namespace gt::game
