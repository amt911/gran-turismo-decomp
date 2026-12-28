// Functions that share the helpers of this file.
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

u32 member_or_complain(Game &game, u32 a0, u32 offset, u32 text) {
    const u32 member = word(game, a0 + offset);
    if (member == 0u) gt_core_null_object_check(game);
    return member;
}

} // namespace

GT_FUNCTION(0x0898949Cu, func_0898949C, Void, (Game &game, u32 a0, Ptr<Object_08808608> second)) {
    u32 member;
    {
        Frame frame(game, 0x10u);
        member = member_or_complain(game, a0, 0x1E0u, 0x08CA39B4u);
    }
    func_089CBFD4(game, member, second);
}

GT_FUNCTION(0x08A352F4u, func_08A352F4, Void, (Game &game, u32 a0, u32 second)) {
    u32 member;
    {
        Frame frame(game, 0x10u);
        member = member_or_complain(game, a0, 0x18u, 0x08CACEC8u);
    }
    func_08A3A4A0(game, member, second & 0xFFu);
}

// 0x08A97A6C(slot, half(self + 0x14) == 0) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A73C54u, func_08A73C54, Word, (Game &game, Ptr<Object_08A73C54> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 value = sext(self->f14, 16u);
    adhoc_new_bool_object(game, slot, value < 1u ? 1u : 0u);
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// 0x08A85B1C(slot, -half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A73C9Cu, func_08A73C9C, Word, (Game &game, Ptr<Object_08A73C9C> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 value = sext(self->f14, 16u);
    adhoc_new_integer_object(game, slot, 0u - value);
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// 0x08A85B1C(slot, half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A73CE4u, func_08A73CE4, Word, (Game &game, Ptr<Object_08A73CE4> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 value = sext(self->f14, 16u);
    adhoc_new_integer_object(game, slot, value);
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

// 0x08A85B1C(slot, ~half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
GT_FUNCTION(0x08A74104u, func_08A74104, Word, (Game &game, Ptr<Object_08A74104> self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 value = sext(self->f14, 16u);
    adhoc_new_integer_object(game, slot, ~value);
    if (out != slot) gt_core_holder_reset(game, out, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

GT_FUNCTION(0x08AA9480u, func_08AA9480, Void, (Game &game, u32 a0, u32 second)) {
    u32 member;
    {
        Frame frame(game, 0x10u);
        member = member_or_complain(game, a0, 4u, 0x08CB30B0u);
    }
    func_08C31314(game, member, second & 0xFFu);
}

} // namespace gt::game
