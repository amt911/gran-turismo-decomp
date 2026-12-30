// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Reads the string of the member that `holder` points to and, if it is accepted, parses it as a 64-bit number into `out`.
// Nothing happens when `count` is not positive; `parse` is the signed or unsigned parser.
void parse_string_member(Game &game, u32 out, u32 count, u32 holder, u64 (*parse)(Game &, u32, u32, u32, u32)) {
    GT_FRAME(0x20u);
    const u32 text_slot = frame.at(8u);
    GT_LOCAL(u32, result_slot, 4u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 member = word(game, holder);
    if (member == 0u) gt_core_null_object_check(game);
    call_virtual(game, member, 0xCu, {text_slot, member});
    const GuestResult accepted = call_address(game, 0x08B1D7BCu, {word(game, text_slot)});
    u32 data = word(game, text_slot);
    if (accepted.v0 != 0u) {
        const u64 value = parse(game, data, accepted.a1, 0u, 0u);
        new_long_holder_from_words(game, &result_slot, member, static_cast<u32>(value), static_cast<u32>(value >> 32));
        const u32 result = result_slot;
        if (out != address_of(result_slot)) gt_core_holder_reset(game, out, result);
        gt_core_holder_destroy(game, &result_slot);
        data = word(game, text_slot);
    }
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
}

} // namespace

// Product information member as an unsigned 64-bit number: `out` receives the holder of the value.
GT_FUNCTION(0x08A290B8u, MProductInformation_GetProductInformationUInt64, Void, (Game &game, u32 out, u32 count, u32 holder)) {
    parse_string_member(game, out, count, holder, get_value_as_int64);
}

// Product information member as a signed 64-bit number: `out` receives the holder of the value.
GT_FUNCTION(0x08A29190u, MProductInformation_GetProductInformationInt64, Void, (Game &game, u32 out, u32 count, u32 holder)) {
    parse_string_member(game, out, count, holder, get_int64_value_or_default);
}

} // namespace gt::game
