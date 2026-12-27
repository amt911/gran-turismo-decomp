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

// The byte accessor of 0x08851E7C. Same as attribute_accessor (false), except for the original's `lw $a1, 0($sp)` in the
// delay slot of `beq $s1, $sp`: it runs before the branch, so a1 = the temporary text also when the assignment is
// skipped. Kept apart from attribute_accessor so the other family members do not change.
u32 attribute_accessor_byte(Game &game, u32 text, u32 a1, u32 a2, u32 holder, u32 field) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const u32 owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 container = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const u32 object = CarParameter_selected_block_address(game, container);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_pointer(game, word(game, word(game, subject) + 0x3Cu), {subject}).v0;
        put8(game, object + field, static_cast<u8>(value));
        return value;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const u32 owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 container = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const u32 object = func_088A65E8(game, container);
    const u32 value = u8_at(game, object + field);
    adhoc_new_integer_object(game, frame.at(0u), value);
    const u32 temporary = word(game, frame.at(0u));
     // delay slot of beq: executes on both paths
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, temporary);
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace

GT_FUNCTION(0x08851E7Cu, func_08851E7C, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_08851E7C_3> holder)) {
    return attribute_accessor_byte(game, text, a1, a2, holder, 0x13Fu);
}

} // namespace gt::game
