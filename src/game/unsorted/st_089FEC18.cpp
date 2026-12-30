// Structured rewrites of functions from 089FEC18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08A0E050(object) unless the word at +0x14 of what 0x08C0EEA8 returns is set (then returns that pointer).
GT_FUNCTION(0x089FEC18u, mDBox_property_map, Word, (Game &game, u32 object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089FEC18_state> state = func_08C0EEA8(game);
        if (state->f14 != 0u) return state;
    }
    return mBox_property_map(game, object);
}

// Tail call of 0x089FEE40(1, 0xFFFF).
GT_FUNCTION(0x089FEE90u, mCrossingEvent_enlist_at_start, Word, (Game &game)) {
    return mCrossingEvent_enlist_class(game, 1u, 0xFFFFu);
}

// Passes the word at 0x08CF5C44 to 0x089FEE9C.
GT_FUNCTION(0x089FEF64u, mCrossingEvent_fill_class, Word, (Game &game)) {
    return mCrossingEvent_register_members(game, g_m_crossing_event_class);
}

// Tail call of 0x089FF260(1, 0xFFFF).
GT_FUNCTION(0x089FF388u, mCompositeActor_enlist_at_start, Word, (Game &game)) {
    return mCompositeActor_enlist_class(game, 1u, 0xFFFFu);
}

// Teardown of an object: sets its two vtables (+0 and +0x38), runs 0x089B8884 on the member at +0x78, then 0x08A101F8.
GT_FUNCTION(0x089FFDA0u, mCompositeActor_destroy, Word, (Game &game, Ptr<mCompositeActor> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_of_mCompositeActor;
        object->secondary_method_table = methods_08CC7588;
        Class_08CCEF10_destroy(game, address_of(object->child_list));
    }
    return mActor_destroy_2(game, pointer_cast<mActor>(object));
}

// Calls 0x08A10154(object) unless the word at +0x14 of what 0x08C0F084 returns is set (then returns that pointer).
GT_FUNCTION(0x089FFF6Cu, mCompositeActor_property_map, Word, (Game &game, u32 object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_089FFF6C_state> state = get_composite_actor_property_map(game);
        if (state->f14 != 0u) return state;
    }
    return mActor_property_map(game, object);
}

// Passes the word at 0x08CF5C70 to 0x08A00010.
GT_FUNCTION(0x08A001C8u, mCompositeActor_fill_class, Word, (Game &game)) {
    return mCompositeActor_register_members(game, g_m_composite_actor_class);
}

// Tail call of 0x08A00648(1, 0xFFFF).
GT_FUNCTION(0x08A00844u, mComposite_enlist_at_start, Word, (Game &game)) {
    return mComposite_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call of 0x08A00648(0, 0xFFFF).
GT_FUNCTION(0x08A00850u, mComposite_enlist_at_end, Word, (Game &game)) {
    return mComposite_enlist_class(game, 0u, 0xFFFFu);
}

// Script call on virtual slot +0x23C of the object 0x08A01338 returns; a2 = mode, a3 = the argument values.
// Mode 2 calls it with (object, 0, args[0], args[1]), mode 3 with (object, args[0] by 0x089AB370, args[1], args[2]).
GT_FUNCTION(0x08A01A24u, MComposite_replaceChild, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_08A01A24_3> args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    if (mode == 2u) {
        mComposite_holder_from(game, address_of(local_8), source);
        mWidget_holder_from(game, address_of(local_4), address_of(args->f0));
        mWidget_holder_from(game, address_of(local_0), address_of(args->f4));
        const Ptr<Object_08A01A24_object> object = local_8;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A01A24_table> table = object->f0;
        const u32 first = local_4;
        const u32 second = local_0;
        low_word_before(game, table);
        call_address(game, table->f23C, {object, 0u, first, second});
        gt_core_holder_destroy(game, &local_0);
        gt_core_holder_destroy(game, &local_4);
        return gt_core_holder_destroy(game, &local_8);
    }
    if (mode != 3u) return 3u;
    mComposite_holder_from(game, address_of(local_0), source);
    mRenderContext_holder_from(game, &local_4, pointer_cast<Object_089AB2C4_1>(args));
    mWidget_holder_from(game, address_of(local_8), address_of(args->f4));
    mWidget_holder_from(game, address_of(local_C), address_of(args->f8));
    const Ptr<Object_08A01A24_object_v2> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A01A24_table_v2> table = object->f0;
    const u32 first = local_4;
    const u32 second = local_8;
    const u32 third = local_C;
    low_word_before(game, table);
    call_address(game, table->f23C, {object, first, second, third});
    gt_core_holder_destroy(game, &local_C);
    gt_core_holder_destroy(game, &local_8);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

// Calls 0x0896BA38(object) unless the word at +0x14 of what 0x08C0FAF0 returns is set (then returns that pointer).
GT_FUNCTION(0x08A027C8u, mComposite_property_map, Word, (Game &game, u32 object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08A027C8_state> state = func_08C0FAF0(game);
        if (state->f14 != 0u) return state;
    }
    return mWidget_property_map(game, object);
}

// Passes the word at 0x08CF5CCC to 0x08A02D70.
GT_FUNCTION(0x08A03070u, mComposite_fill_class, Word, (Game &game)) {
    return mComposite_register_members(game, g_m_composite_class);
}

} // namespace gt::game
