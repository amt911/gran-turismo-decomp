// Functions that share the helpers of this file.
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Script binding of a bool property. Mode 0 reads the flag byte of the object at `field` into `out` as a script integer;
// mode 1 sets the property at `record` of the object from the truth of the value in `holder`; other modes give 1.
u32 bool_property(Game &game, u32 out, u32 source, u32 mode, u32 holder, void (*fill_handle)(Game &, u32, u32), u32 field, u32 record) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        GT_LOCAL(u32, handle_slot, 4u);
        GT_LOCAL(u32, result_slot, 8u);
        fill_handle(game, address_of(handle_slot), source);
        const u32 object = handle_slot;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 flag = u8_at(game, object + field) != 0u ? 1u : 0u;
        adhoc_new_integer_object(game, address_of(result_slot), flag);
        const u32 value = result_slot;
        if (out != address_of(result_slot)) gt_core_holder_reset(game, out, value);
        gt_core_holder_destroy(game, &result_slot);
        return gt_core_holder_destroy(game, &handle_slot);
    }
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, handle_slot, 0u);
    fill_handle(game, address_of(handle_slot), source);
    const u32 object = handle_slot;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = word(game, holder);
    if (member == 0u) gt_core_null_object_check(game);
    const u32 truth = call_virtual(game, member, 0x3Cu, {member}).v0 != 0u ? 1u : 0u;
    const u32 base = object + record;
    put8(game, base + 0xC4u, mode);
    put8(game, base + 0x34u, truth);
    put8(game, base + 0x35u, truth);
    return gt_core_holder_destroy(game, &handle_slot);
}

} // namespace

// Bool property at object byte 0x124 / record 0xF0: read into `out` (mode 0) or set from `holder` (mode 1).
GT_FUNCTION(0x08980870u, mToolTipFace_proportional, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return bool_property(game, out, source, mode, holder, mToolTipFace_holder_from, 0x124u, 0xF0u);
}

// Bool property at object byte 0x124 / record 0xF0: read into `out` (mode 0) or set from `holder` (mode 1).
GT_FUNCTION(0x0898B690u, mTextFace_proportional, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return bool_property(game, out, source, mode, holder, mTextFace_holder_from, 0x124u, 0xF0u);
}

// Bool property at object byte 0x164 / record 0x130: read into `out` (mode 0) or set from `holder` (mode 1).
GT_FUNCTION(0x0898E6A4u, mTextBoxFace_proportional, Word, (Game &game, u32 out, u32 source, u32 mode, u32 holder)) {
    return bool_property(game, out, source, mode, holder, mTextBoxFace_holder_from, 0x164u, 0x130u);
}

} // namespace gt::game
