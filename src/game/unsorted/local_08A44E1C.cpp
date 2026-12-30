// Functions that share the helpers of this file.
#include "gt/globals/08CAD.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Makes a bool object in `output`: whether the record equals the record in *other_slot (sizes by method 0xD8, bytes by 0xDC),
// or, with when_different, whether they differ. The methods get as second argument what the call before left in a1.
u32 compare_records_091(Game &game, u32 record, u32 output, u32 other_slot, bool when_different) {
    GT_FRAME(0x30u);
    const GuestResult size = call_virtual(game, record, 0xD8u, {record, output});
    u32 leftover = size.a1;
    u32 other = word(game, other_slot);
    if (other == 0u) leftover = call_address(game, 0x08A5BB7Cu, {text_08CADDF4, leftover}).a1;
    const GuestResult other_size = call_virtual(game, other, 0xD8u, {other, leftover});
    leftover = other_size.a1;

    u32 holder = frame.at(0u);
    if (size.v0 != other_size.v0) {
        adhoc_new_bool_object(game, holder, when_different ? 1u : 0u);
    } else {
        const GuestResult bytes = call_virtual(game, record, 0xDCu, {record, 0u});
        leftover = bytes.a1;
        other = word(game, other_slot);
        if (other == 0u) call_address(game, 0x08A5BB7Cu, {text_08CADDF4, leftover});
        const GuestResult other_bytes = call_virtual(game, other, 0xDCu, {other, 0u});
        const GuestResult length = call_virtual(game, record, 0xD8u, {record, other_bytes.a1});
        const u32 order = gt_libc_memcmp(game, bytes.v0, other_bytes.v0, length.v0);
        holder = frame.at(4u);
        const bool answer = when_different ? order != 0u : order == 0u;
        adhoc_new_bool_object(game, holder, answer ? 1u : 0u);
    }
    const u32 made = word(game, holder);
    if (output != holder) gt_core_holder_reset(game, output, made);
    return gt_core_holder_destroy(game, holder);
}

} // namespace

// (record, result holder, -, slot of the other record): makes a bool object, true when the two records are equal.
GT_FUNCTION(0x08A44E1Cu, Class_08C8E464_make_records_equal_result, Word, (Game &game, u32 record, u32 output, u32, u32 other_slot)) {
    return compare_records_091(game, record, output, other_slot, false);
}

// (record, result holder, -, slot of the other record): makes a bool object, true when the two records differ.
GT_FUNCTION(0x08A44F5Cu, Class_08C8E464_make_records_differ_result, Word, (Game &game, u32 record, u32 output, u32, u32 other_slot)) {
    return compare_records_091(game, record, output, other_slot, true);
}

} // namespace gt::game
