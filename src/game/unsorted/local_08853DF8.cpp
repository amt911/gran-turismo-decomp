// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 looked_up_018(Game &game, u32 holder, u32 key) {
    mCarParameter_holder_from(game, holder, key);
    const u32 found = word(game, holder);
    if (found == 0u) gt_core_null_object_check(game);
    const u32 entry = func_08854678(game, found);
    gt_core_holder_destroy(game, holder);
    return entry;
}

u32 hand_over_018(Game &game, u32 output, u32 holder) {
    const u32 value = word(game, holder);
    if (output != holder) gt_core_holder_reset(game, output, value);
    return gt_core_holder_destroy(game, holder);
}

} // namespace

// (output, key, count, object_pointer): with count > 0 stores the object's virtual +0x3C result in byte +0x162 of the
// key's selected block; otherwise gives `output` an integer object holding that byte.
GT_FUNCTION(0x08853DF8u, mCarParameter_RearBrakeBalanceLevel, Word, (Game &game, u32 output, u32 key, u32 count_arg, Ptr<Object_08853DF8_3> object_pointer)) {
    const s32 count = signed_of(count_arg);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (count > 0) {
        const u32 entry = looked_up_018(game, address_of(local_8), key);
        const Ptr<Object_08853DF8_block> block = CarParameter_selected_block_address(game, entry);
        const u32 source = object_pointer->rear_brake_balance_level;
        if (source == 0u) gt_core_null_object_check(game);
        const GuestResult result = call_virtual(game, source, 0x3Cu, {source});
        block->f162 = result.v0;
        return result.v0;
    }
    const u32 entry = looked_up_018(game, address_of(local_4), key);
    const Ptr<Object_08853DF8_block_v2> block = get_selected_parameter_block(game, entry);
    adhoc_new_integer_object(game, address_of(local_0), block->f162);
    return hand_over_018(game, output, address_of(local_0));
}

// (output, key, count, object_pointer): with count > 0 stores the object's virtual +0x3C result in byte +0x163 of the
// key's selected block; otherwise gives `output` an integer object holding that byte.
GT_FUNCTION(0x08853EFCu, mCarParameter_ABSCorneringControlLevel, Word, (Game &game, u32 output, u32 key, u32 count_arg, Ptr<Object_08853EFC_3> object_pointer)) {
    const s32 count = signed_of(count_arg);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (count > 0) {
        const u32 entry = looked_up_018(game, address_of(local_8), key);
        const Ptr<Object_08853EFC_block> block = CarParameter_selected_block_address(game, entry);
        const u32 source = object_pointer->abs_cornering_level;
        if (source == 0u) gt_core_null_object_check(game);
        const GuestResult result = call_virtual(game, source, 0x3Cu, {source});
        block->f163 = result.v0;
        return result.v0;
    }
    const u32 entry = looked_up_018(game, address_of(local_4), key);
    const Ptr<Object_08853EFC_block_v2> block = get_selected_parameter_block(game, entry);
    adhoc_new_integer_object(game, address_of(local_0), block->f163);
    return hand_over_018(game, output, address_of(local_0));
}

} // namespace gt::game
