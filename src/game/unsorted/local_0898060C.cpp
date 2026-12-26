// Functions that share the helpers of this file.
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Reads a float property through an object handle and stores it into a new float object; mode 1 sets it from a holder instead.
u32 virtual_float_property(Game &game, u32 out, u32 mode, u32 holder, u32 fill_handle) {
    Frame frame(game, 0x20u);
    if (mode == 0u) {
        const u32 handle_slot = frame.at(4u);
        const u32 result_slot = frame.at(8u);
        call_address(game, fill_handle, {handle_slot});
        const u32 object = word(game, handle_slot);
        if (object == 0u) gt_core_null_object_check(game);
        const GuestResult value = call_virtual(game, object, 0x1ACu, {object});
        adhoc_new_float_object(game, result_slot, value.f0);
        const u32 result = word(game, result_slot);
        if (out != result_slot) gt_core_holder_reset(game, out, result);
        gt_core_holder_destroy(game, result_slot);
        return gt_core_holder_destroy(game, handle_slot);
    }
    if (mode != 1u) return 1u;
    const u32 handle_slot = frame.at(0u);
    call_address(game, fill_handle, {handle_slot});
    const u32 object = word(game, handle_slot);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = word(game, holder);
    const u32 table = word(game, object);
    const u32 setter = word(game, table + 0x1B4u);
    if (member == 0u) gt_core_null_object_check(game);
    const GuestResult value = call_virtual(game, member, 0x54u, {member});
    call_address(game, setter, {object}, {value.f0});
    return gt_core_holder_destroy(game, handle_slot);
}

} // namespace

// Reads or writes the float property of an object handle, with the first property filler.
GT_FUNCTION(0x0898060Cu, func_0898060C, Word, (Game &game, u32 out, u32, u32 mode, u32 holder)) {
    return virtual_float_property(game, out, mode, holder, 0x0897E844u);
}

// Reads or writes the float property of an object handle, with the second property filler.
GT_FUNCTION(0x0898B42Cu, func_0898B42C, Word, (Game &game, u32 out, u32, u32 mode, u32 holder)) {
    return virtual_float_property(game, out, mode, holder, 0x089896CCu);
}

// Reads or writes the float property of an object handle, with the third property filler.
GT_FUNCTION(0x0898E594u, func_0898E594, Word, (Game &game, u32 out, u32, u32 mode, u32 holder)) {
    return virtual_float_property(game, out, mode, holder, 0x0898E170u);
}

} // namespace gt::game
