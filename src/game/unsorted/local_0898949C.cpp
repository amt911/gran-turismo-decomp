// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CAC.hpp"
#include "gt/globals/08CB3.hpp"
#include "gt/types/08A7.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

u32 member_or_complain(Game &game, u32 self, u32 offset, u32 text) {
    const u32 member = word(game, self + offset);
    if (member == 0u) gt_core_null_object_check(game);
    return member;
}

} // namespace

GT_FUNCTION(0x0898949Cu, set_localized_text_from_holder, Void, (Game &game, u32 self, Ptr<u32> second)) {
    u32 member;
    {
        GT_FRAME(0x10u);
        member = member_or_complain(game, self, 0x1E0u, text_08CA39B4);
    }
    func_089CBFD4(game, member, second);
}

GT_FUNCTION(0x08A352F4u, set_stream_paused, Void, (Game &game, u32 created, u32 second)) {
    u32 member;
    {
        GT_FRAME(0x10u);
        member = member_or_complain(game, created, 0x18u, text_08CACEC8);
    }
    set_paused_2(game, member, second & 0xFFu);
}

// 0x08A97A6C(slot, half(self + 0x14) == 0) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A73C54u, logical_not_signed_half, Word, (Game &game, Ptr<Object_08A73C54> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = sext(self->f14, 16u);
    adhoc_new_bool_object(game, address_of(slot), value < 1u ? 1u : 0u);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

// 0x08A85B1C(slot, -half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A73C9Cu, negate_signed_half, Word, (Game &game, Ptr<Object_08A73C9C> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = sext(self->f14, 16u);
    adhoc_new_integer_object(game, address_of(slot), 0u - value);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

// 0x08A85B1C(slot, half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A73CE4u, get_integer_value, Word, (Game &game, Ptr<Object_08A73CE4> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = sext(self->f14, 16u);
    adhoc_new_integer_object(game, address_of(slot), value);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

// 0x08A85B1C(slot, ~half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A74104u, bitwise_not_signed_half, Word, (Game &game, Ptr<Object_08A74104> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 value = sext(self->f14, 16u);
    adhoc_new_integer_object(game, address_of(slot), ~value);
    if (out != address_of(slot)) gt_core_holder_reset(game, out, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x08AA9480u, forward_byte_to_held, Void, (Game &game, u32 self, u32 second)) {
    u32 member;
    {
        GT_FRAME(0x10u);
        member = member_or_complain(game, self, 4u, text_08CB30B0);
    }
    func_08C31314(game, member, second & 0xFFu);
}

} // namespace gt::game
