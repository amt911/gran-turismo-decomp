// Functions that share the helpers of this file.
#include "gt/globals/08CB2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// float_name_assign(this, _, other) with the member's message, slot, converter and maker: o = *other (null:
// gt_core_null_object_check(message) first), t = maker(converter(o's float virtual at that slot (o))); unless this is t itself,
// gt_core_holder_reset(this, t's word); t destroyed (gt_core_holder_destroy; its v0 back).
u32 float_name_assign_u32(Game &game, u32 self, u32 arguments, u32 message, u32 slot, u32 converter, u32 maker) {
    u32 answer = 0u;
    u32 vtable = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 object = word(game, arguments);
    if (object == 0u) gt_core_null_object_check(game);
    vtable = word(game, object);
    answer = word(game, vtable + slot);
    const GuestResult got = call_pointer(game, answer, {object});
    low_word_before(game, got.v0);
    const float converted = call_address(game, converter, {}, {got.f0}).f0;
    call_address(game, maker, {address_of(temporary)}, {converted});
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

} // namespace

GT_FUNCTION(0x08AA35E4u, Math_cos, Word, (Game &game, u32 self, u32, u32 arguments)) {
    return float_name_assign_u32(game, self, arguments, text_08CB2BB8, 0x54u, 0x08B662C4u, 0x08A87EECu);
}

GT_FUNCTION(0x08AA3660u, Math_tan, Word, (Game &game, u32 self, u32, u32 arguments)) {
    return float_name_assign_u32(game, self, arguments, text_08CB2BB8, 0x54u, 0x08B66604u, 0x08A87EECu);
}

GT_FUNCTION(0x08AA36DCu, Math_asin, Word, (Game &game, u32 self, u32, u32 arguments)) {
    return float_name_assign_u32(game, self, arguments, text_08CB2BB8, 0x54u, 0x08B66E88u, 0x08A87EECu);
}

GT_FUNCTION(0x08AA3C5Cu, Math_log, Word, (Game &game, u32 self, u32, u32 arguments)) {
    return float_name_assign_u32(game, self, arguments, text_08CB2BB8, 0x54u, 0x08B67418u, 0x08A87EECu);
}

GT_FUNCTION(0x08AA3D54u, Math_ceil, Word, (Game &game, u32 self, u32, u32 arguments)) {
    return float_name_assign_u32(game, self, arguments, text_08CB2BB8, 0x54u, 0x08B661E8u, 0x08A87EECu);
}

GT_FUNCTION(0x08AA3EC8u, Math_trunc, Word, (Game &game, u32 self, u32, u32 arguments)) {
    return float_name_assign_u32(game, self, arguments, text_08CB2BB8, 0x54u, 0x08B66684u, 0x08A87EECu);
}

} // namespace gt::game
