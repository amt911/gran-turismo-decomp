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

// func_088530C4 only: the accessor above with a1 kept. The original never writes a1 before its calls, so every call that
// sets no a1 passes the entry value; the read path loads a1 = word(sp) in the delay slot of the beq, before the second
// assign and the final release. The shared helper above leaves a1 out and is used by the other accessors.
u32 attribute_accessor_keep_a1(Game &game, u32 text, u32 a1, u32 a2, u32 holder, u32 field) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(a2) > 0) {
        const u32 handle = frame.at(8u);
        func_088547C4(game, handle, a1);
        const u32 owner = word(game, handle);
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 middle = func_08854678(game, owner);
        gt_core_holder_destroy(game, handle);
        const u32 storage = CarParameter_selected_block_address(game, middle);
        const u32 subject = word(game, holder);
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 vtable = word(game, subject);
        const u32 value = call_pointer(game, word(game, vtable + 0x3Cu), {subject, a1}).v0;
        put16(game, storage + field, static_cast<u16>(value));
        return value;
    }
    const u32 handle = frame.at(4u);
    func_088547C4(game, handle, a1);
    const u32 owner = word(game, handle);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 middle = func_08854678(game, owner);
    gt_core_holder_destroy(game, handle);
    const u32 storage = func_088A65E8(game, middle);
    const u32 value = u16_at(game, storage + field);
    adhoc_new_integer_object(game, frame.at(0u), value);
    const u32 sp_word = word(game, frame.at(0u));  // lw a1, 0(sp) sits in the beq delay slot: always executed
    if (text != frame.at(0u)) gt_core_holder_reset(game, text, sp_word);
    return gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace

GT_FUNCTION(0x088530C4u, func_088530C4, Word, (Game &game, u32 text, Ptr<Object_0881BF5C_2> a1, u32 a2, Ptr<Object_088530C4_3> holder)) {
    return attribute_accessor_keep_a1(game, text, a1, a2, holder, 0x10Cu);
}

} // namespace gt::game
