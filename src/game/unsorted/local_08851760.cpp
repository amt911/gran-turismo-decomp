// Functions that share the helpers of this file.
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The context object held by the engine holder built in `local`; the holder is destroyed before returning.
u32 context_of_holder(Game &game, u32 local, u32 source) {
    mCarParameter_holder_from(game, local, source);
    const u32 object = word(game, local);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 context = func_08854678(game, object);
    gt_core_holder_destroy(game, local);
    return context;
}

// Script accessor of one 16-bit field of the car parameter block. With arguments, stores the integer of argv[0] in it;
// without, puts the field (sign or zero extended) in `out` as a new integer object.
void half_field_native(Game &game, u32 out, u32 source, s32 argc, u32 argv, u32 offset, bool is_signed) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (argc > 0) {
        const u32 context = context_of_holder(game, address_of(local_8), source);
        const u32 entry = CarParameter_selected_block_address(game, context);
        const u32 argument = word(game, argv);
        if (argument == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, argument, 0x3Cu, {argument}).v0;
        put16(game, entry + offset, value);
        return;
    }
    const u32 context = context_of_holder(game, address_of(local_4), source);
    const u32 entry = get_selected_parameter_block(game, context);
    const u32 field = is_signed ? static_cast<u32>(s16_at(game, entry + offset)) : u16_at(game, entry + offset);
    adhoc_new_integer_object(game, address_of(local_0), field);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Gets or sets the signed 16-bit field at +0x15A of the car parameter block.
GT_FUNCTION(0x08851760u, mCarParameter_powerModifyRatio, Void, (Game &game, u32 out, u32 source, u32 argc, u32 argv)) {
    half_field_native(game, out, source, static_cast<s32>(argc), argv, 0x15Au, true);
}

// Gets or sets the unsigned 16-bit field at +0x158 of the car parameter block.
GT_FUNCTION(0x08851864u, mCarParameter_weightModifyRatio, Void, (Game &game, u32 out, u32 source, u32 argc, u32 argv)) {
    half_field_native(game, out, source, static_cast<s32>(argc), argv, 0x158u, false);
}

} // namespace gt::game
