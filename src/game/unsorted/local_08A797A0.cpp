// Functions that share the helpers of this file.
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls the null-object check when the object pointer is null.
void require_object_r512(Game &game, u32 object) {
    if (object == 0u) gt_core_null_object_check(game);
}

// Moves the holder at `temporary` into `out` (resetting `out` when they differ) and destroys `temporary`.
// Returns the destroy result left in v0.
u32 move_holder_r512(Game &game, u32 out, u32 temporary) {
    const u32 value = word(game, temporary);
    if (out != temporary) gt_core_holder_reset(game, out, value);
    return gt_core_holder_destroy(game, temporary);
}

} // namespace

// Text substring into the holder `out`. Mode 0 copies the whole text of the object in `source`; mode 1 drops as many
// characters as virtual +0x3C of the object in `skip_source` says (empty text if that is all of them). Else returns 1.
GT_FUNCTION(0x08A797A0u, Object_getByteData, Word, (Game &game, u32 out, Ptr<Object_08A797A0_1> source, u32 mode, Ptr<Object_08A797A0_3> skip_source)) {
    GT_FRAME(0x30u);
    if (mode == 0u) {
        u32 object = source->f0;
        require_object_r512(game, object);
        const Ptr<u8> characters = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
        object = source->f0;
        require_object_r512(game, object);
        const u32 length = call_virtual(game, object, 0xD8u, {object}).v0;
        GT_LOCAL(u32, temporary, 8u);
        make_holder_from_source(game, address_of(temporary), characters, length, 0x10u);
        return move_holder_r512(game, out, address_of(temporary));
    }
    if (mode != 1u) return 1u;
    u32 object = skip_source->f0;
    require_object_r512(game, object);
    const u32 skip = call_virtual(game, object, 0x3Cu, {object}).v0;
    object = source->f0;
    require_object_r512(game, object);
    if (skip < call_virtual(game, object, 0xD8u, {object}).v0) {
        object = source->f0;
        require_object_r512(game, object);
        const Ptr<u8> characters = call_virtual(game, object, 0xDCu, {object, skip}).v0;
        object = source->f0;
        require_object_r512(game, object);
        const u32 length = call_virtual(game, object, 0xD8u, {object}).v0;
        GT_LOCAL(u32, temporary, 4u);
        make_holder_from_source(game, address_of(temporary), characters, length - skip, 0x10u);
        return move_holder_r512(game, out, address_of(temporary));
    }
    GT_LOCAL(u32, temporary, 0u);
    func_08A94CE8(game, &temporary);
    return move_holder_r512(game, out, address_of(temporary));
}

// Into the holder `out`: 0x08B712B0 applied to the 64-bit value at self+0x18 and the one virtual +0x58 of the object in
// `operand` returns, wrapped by 0x08A8B098.
GT_FUNCTION(0x08A8B2C8u, subtract_virtual_double_from_self, Word, (Game &game, Ptr<Object_08A8B2C8> self, u32 out, u32, Ptr<Object_08A8B2C8_3> operand)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A8B2C8_object> object = operand->f0;
    const u32 own_low = self->low;
    const u32 own_high = self->high;
    require_object_r512(game, object);
    const Ptr<Object_08A8B2C8_table> table = object->method_table;
    const u32 method = table->method;
    low_word_before(game, table);
    const GuestResult other = call_address(game, method, {object, method});
    const u64 outcome = subtract_doubles(game, own_low, own_high, other.v0, other.v1);
    const u32 outcome_low = static_cast<u32>(outcome);
    const u32 outcome_high = static_cast<u32>(outcome >> 32);
    GT_LOCAL(u32, temporary, 0u);
    construct_double_holder_in_place(game, &temporary, 0u, outcome_low, outcome_high);
    return move_holder_r512(game, out, address_of(temporary));
}

} // namespace gt::game
