// Structured rewrites of functions from 08A589C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A5.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A589C4 {

using namespace gt::game::structured;

} // namespace st_08A589C4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A589C4;

// Tail call 0x08A58974 with a0 = 1, a1 = 0xFFFF (arguments set in the delay slot).
GT_FUNCTION(0x08A589C4u, stObject_enlist_at_start, Word, (Game &game)) {
    return stObject_enlist_class(game, 1u, 0xFFFFu);
}

// Builds a string local through 0x08A76AA0/0x08A77C54 from *(self + 4), retains the body pointer it yields (reporting
// 0x08CAF878 if null through 0x08A5BB7C), destroys the string and returns the body pointer.
GT_FUNCTION(0x08A58BB8u, Class_08CD2168_get_attribute_object, Word, (Game &game, Ptr<Object_08A58910> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Holder_make_empty(game, address_of(local_0));
    call_attribute_method(game, self->attribute, address_of(local_0), table_08CF6FE0, 0u, 0u);
    const u32 body = local_0;
    if (body == 0u) {
        gt_core_null_object_check(game);
    }
    gt_core_object_retain(game, body);
    const u32 result = local_0;
    gt_core_holder_destroy(game, &local_0);
    return result;
}

// Tail call 0x08A58CE8 with a0 = *(0x08CF6E40); v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A58DE0u, stObject_fill_class, Word, (Game &game)) {
    return stObject_register_members(game, g_stobject_class);
}

// Tail call 0x08A591A4 with a0 = 1, a1 = 0xFFFF.
GT_FUNCTION(0x08A591F4u, stLong_enlist_at_start, Word, (Game &game)) {
    return stLong_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call 0x08A594A8 with a0 = *(0x08CF6E60); v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A59588u, stLong_fill_class, Word, (Game &game)) {
    return stLong_register_members(game, g_stlong_class);
}

// Tail call 0x08A59674 with a0 = 1, a1 = 0xFFFF.
GT_FUNCTION(0x08A596C4u, stInt_enlist_at_start, Word, (Game &game)) {
    return stInt_enlist_class(game, 1u, 0xFFFFu);
}

// target = a1's slot at +0x1C, or +0xC of the object at a1+0x18 (reported as 0x08CAF9AC if null through 0x08A5BB7C);
// if *a2 is non-null, stores virtual slot 0x3C of it into *target.
GT_FUNCTION(0x08A598FCu, stInt_set_value, Void, (Game &game, Ptr<stInt>, Ptr<Object_08A598FC_1> owner, Ptr<Object_08A598FC_2> source_holder)) {
    GT_FRAME(0x10u);
    Ptr<Object_08A598FC_target> target = owner->f1C;
    if (target == 0u) {
        const Ptr<Object_08A598FC_object> object = owner->f18;
        if (object == 0u) gt_core_null_object_check(game);
        target = object->target;
    }
    const u32 source = source_holder->f0;
    if (source != 0u) {
        const u32 result = call_virtual(game, source, 0x3Cu, {source}).v0;
        target->f0 = result;
    }
}

// Tail call 0x08A5996C with a0 = *(0x08CF6E7C); v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A59A4Cu, stInt_fill_class, Word, (Game &game)) {
    return stInt_register_members(game, g_stint_class);
}

// Tail call 0x08A59B38 with a0 = 1, a1 = 0xFFFF.
GT_FUNCTION(0x08A59B88u, stFloat_enlist_at_start, Word, (Game &game)) {
    return stFloat_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call 0x08A59E34 with a0 = *(0x08CF6E98); v0 holds 0x08CF0000 on entry to the callee.
GT_FUNCTION(0x08A59F14u, stFloat_fill_class, Word, (Game &game)) {
    return stFloat_register_members(game, g_stfloat_class);
}

// Tail call 0x08A5A000 with a0 = 1, a1 = 0xFFFF.
GT_FUNCTION(0x08A5A050u, stByte_enlist_at_start, Word, (Game &game)) {
    return stByte_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game

