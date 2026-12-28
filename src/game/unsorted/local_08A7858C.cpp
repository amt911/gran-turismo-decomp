// Functions that share the helpers of this file.
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The table chain: the slot [kind * 4 + 0x3C] of a table whose object is set (+4); else the next table (+0x38), which needs +4.
u32 find_method_slot(Game &game, u32 table, u32 kind) {
    for (;;) {
        const u32 slot = word(game, table + kind * 4u + 0x3Cu);
        if (slot != 0u && word(game, slot + 4u) != 0u) return slot;
        table = word(game, table + 0x38u);
        if (table == 0u || word(game, table + 4u) == 0u) return 0u;
    }
}

// Virtual slot 0x2C(slot, out, mode, arg) of the object found; v0 holds its table and v1 the target at the call.
void invoke_method_slot(Game &game, u32 slot, u32 out, u32 mode, u32 arg) {
    const u32 table = word(game, slot);
    const u32 target = word(game, table + 0x2Cu);
    low_word_before(game, table);
    high_word_before(game, target);
    call_address(game, target, {slot, out, mode, arg});
}

// Assigns the temporary value object to the target (unless they are the same) and destroys the temporary.
void move_temporary(Game &game, u32 target, u32 temporary) {
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    gt_core_holder_destroy(game, temporary);
}

} // namespace

// Runs a binary operation of kind holder->+0->+8 on the operands arg->+0 and arg->+4, writing to out; mode selects the form.
// The method is looked up in the operand's table chain. Without both operands, kinds 4 / 0xD give a boolean (== / !=).
// Returns 1 when something was done, else 0.
GT_FUNCTION(0x08A7858Cu, func_08A7858C, Word, (Game &game, u32 out, Ptr<Object_08808608> holder, u32 mode, Ptr<Object_08A7858C_3> arg)) {
    Frame frame(game, 0x50u);
    const u32 kind = word(game, holder->f0[0u] + 8u);
    if (mode == 1u) {
        const u32 object = arg->f0;
        if (object == 0u) return 0u;
        const Ptr<Object_08A7858C_table> table = call_virtual(game, object, 0x24u, {object}).v0;
        if (table == 0u) return 0u;
        const u32 slot = find_method_slot(game, table, kind);
        if (slot == 0u) return 0u;
        invoke_method_slot(game, slot, out, 1u, arg);
        return 1u;
    }
    const u32 first = arg->f0;
    if (first == 0u || arg->f4.f0 == 0u) {
        if (kind != 4u && kind != 0xDu) return 0u;
        const u32 temporary = frame.at(kind == 4u ? 8u : 4u);
        const u32 difference = first ^ arg->f4.f0;
        const bool value = kind == 4u ? difference == 0u : difference != 0u;
        adhoc_new_bool_object(game, temporary, value ? 1u : 0u);
        move_temporary(game, out, temporary);
        return 1u;
    }
    const Ptr<Object_08A7858C_second_operand> second_operand = address_of(arg->f4);
    const u32 count_first = call_virtual(game, first, 0x2Cu, {first}).v0;
    u32 object = second_operand->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 count_second = call_virtual(game, object, 0x2Cu, {object}).v0;
    if (count_first >= count_second) {
        object = arg->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A7858C_table> table = call_virtual(game, object, 0x24u, {object}).v0;
        if (table == 0u) return 0u;
        const u32 slot = find_method_slot(game, table, kind);
        if (slot == 0u) return 0u;
        invoke_method_slot(game, slot, out, mode, arg);
        return 1u;
    }
    const u32 operands = frame.at(0xCu);
    func_08A76AA0(game, operands);
    func_08A76AA0(game, operands + 4u);
    object = second_operand->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x68u, {frame.at(0u), object, arg});
    move_temporary(game, operands, frame.at(0u));
    u32 result = 0u;
    if (word(game, operands) != 0u) {
        if (operands + 4u != second_operand) gt_core_holder_reset(game, operands + 4u, second_operand->f0);
        object = word(game, operands);
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08A7858C_table> table = call_virtual(game, object, 0x24u, {object}).v0;
        if (table != 0u) {
            const u32 slot = find_method_slot(game, table, kind);
            if (slot != 0u) {
                invoke_method_slot(game, slot, out, mode, operands);
                result = 1u;
            }
        }
    }
    gt_core_holder_destroy(game, operands + 4u);
    gt_core_holder_destroy(game, operands);
    return result;
}

} // namespace gt::game
