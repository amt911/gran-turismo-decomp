// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// virtual_name_assign(this, other) with the member's message, slot and maker: o = *other (null:
// gt_core_null_object_check(message) first), t = maker(o's virtual at that slot (o)); unless this is t itself,
// gt_core_holder_reset(this, t's word); t destroyed (gt_core_holder_destroy; its v0 back).
u32 virtual_name_assign_u32(Game &game, u32 self, u32 source, u32 message, u32 slot, u32 maker) {
    u32 answer = 0u;
    u32 vtable = 0u;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    const u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    vtable = word(game, object);
    answer = word(game, vtable + slot);
    const GuestResult got = call_pointer(game, answer, {object});
    low_word_before(game, got.v0);
    call_address(game, maker, {address_of(temporary), got.v0});
    if (self != address_of(temporary)) gt_core_holder_reset(game, self, temporary);
    return gt_core_holder_destroy(game, &temporary);
}

} // namespace

GT_FUNCTION(0x08A789D8u, hObject_rc_size, Word, (Game &game, u32 self, u32 source)) {
    return virtual_name_assign_u32(game, self, source, text_08CB0E38, 0x14u, 0x08A85B1Cu);
}

GT_FUNCTION(0x08A78DF8u, Object_toByte, Word, (Game &game, u32 self, u32 source)) {
    return virtual_name_assign_u32(game, self, source, text_08CB0E38, 0x34u, 0x08A960C0u);
}

GT_FUNCTION(0x08AB4CECu, adhoc_init_2B0EE8_toInt, Word, (Game &game, u32 self, u32 source)) {
    return virtual_name_assign_u32(game, self, source, text_08CB3E0C, 0x3Cu, 0x08A85B1Cu);
}

} // namespace gt::game
