// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The byte accessor of 0x08851E7C. Same as attribute_accessor (false), except for the original's `lw $source, 0($sp)` in the
// delay slot of `beq $s1, $sp`: it runs before the branch, so source = the temporary text also when the assignment is
// skipped. Kept apart from attribute_accessor so the other family members do not change.
u32 attribute_accessor_byte(Game &game, u32 text, u32 source, u32 count, u32 holder, u32 field) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) > 0) {
        GT_LOCAL(u32, handle, 8u);
        mCarParameter_holder_from(game, &handle, source);
        const u32 owner = handle;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, &handle);
        const u32 object = CarParameter_selected_block_address(game, container);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, word(game, word(game, subject) + 0x3Cu), {subject}).v0;
        put8(game, object + field, static_cast<u8>(value));
        return value;
    }
    GT_LOCAL(u32, handle, 4u);
    mCarParameter_holder_from(game, &handle, source);
    const u32 owner = handle;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, &handle);
    const u32 object = get_selected_parameter_block(game, container);
    const u32 value = u8_at(game, object + field);
    adhoc_new_integer_object(game, address_of(local_0), value);
    const u32 temporary = local_0;
     // delay slot of beq: executes on both paths
    if (text != address_of(local_0)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08851E7Cu, mCarParameter_FrontDamperF2B, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> source, u32 count, Ptr<Object_08851E7C_3> holder)) {
    return attribute_accessor_byte(game, text, source, count, holder, 0x13Fu);
}

} // namespace gt::game
