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

// Converts the value built from `source` (through the holder slot) into the looked-up object.
u32 resolve_value(Game &game, u32 holder, u32 source) {
    mCarParameter_holder_from(game, holder, source);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 converted = func_08854678(game, object);
    gt_core_holder_destroy(game, holder);
    return converted;
}
// Stores `number` in *output as a new integer object, using `holder` as the temporary slot; gives the holder destroy's result.
u32 assign_integer(Game &game, u32 output, u32 holder, u32 number) {
    adhoc_new_integer_object(game, holder, number);
    if (output != holder) gt_core_holder_reset(game, output, word(game, holder));
    return gt_core_holder_destroy(game, holder);
}

} // namespace

// With mode > 0 passes the number of the value object in *value_slot to 0x088A5D30, else stores what 0x088A5D24 answers in *output.
GT_FUNCTION(0x08850574u, mCarParameter_slot, Word, (Game &game, u32 output, u32 source, u32 mode, Ptr<Object_08850574_3> value_slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (signed_of(mode) > 0) {
        const Ptr<Object_088A5D30> converted = resolve_value(game, address_of(local_8), source);
        const u32 subject = value_slot->slot;
        if (subject == 0u) gt_core_null_object_check(game);
        const u32 value = call_virtual(game, subject, 0x3Cu, {subject}).v0;
        return func_088A5D30(game, converted, value);
    }
    const Ptr<Object_088A5D24> converted = resolve_value(game, address_of(local_4), source);
    const u32 number = func_088A5D24(game, converted);
    return assign_integer(game, output, frame.at(0u), number);
}

// With mode > 0 combines two numbers of the value object in *value_slot (virtual +0xDC and +0xD8) with the looked-up data through
// 0x088A7628 and stores the result in *output as an integer; otherwise does nothing.
GT_FUNCTION(0x08850750u, adhoc_init_04B808_setSettingData, Void, (Game &game, u32 output, u32 source, u32 mode, Ptr<Object_08850750_3> value_slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    if (signed_of(mode) <= 0) return;
    const Ptr<Object_088A7628> converted = resolve_value(game, address_of(local_4), source);
    const u32 subject = value_slot->setting_data;
    if (subject == 0u) gt_core_null_object_check(game);
    const Ptr<Object_088A7628_1> field_dc = call_virtual(game, subject, 0xDCu, {subject, 0u}).v0;
    const u32 again = value_slot->setting_data;
    if (again == 0u) gt_core_null_object_check(game);
    call_virtual(game, again, 0xD8u, {again});
    const u32 number = set_setting_data(game, converted, field_dc);
    assign_integer(game, output, frame.at(0u), number);
}

} // namespace gt::game
