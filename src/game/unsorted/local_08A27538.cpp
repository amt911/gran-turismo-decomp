// Functions that share the helpers of this file.
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Computes a member percentage from a holder, writes it into a float object on the stack, and replaces the target holder's member.
void convert_member_percentage(Game &game, u32 target, u32 count, u32 holder) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 member = word(game, holder);
    if (member == 0u) gt_core_null_object_check(game);
    const u32 value = call_virtual(game, member, 0x3Cu, {member}).v0;
    const u32 found = func_08A26F3C(game, 0x08CF64FCu, value != 0u ? 1u : 0u);
    float percentage = static_cast<float>(static_cast<s32>(found));
    if (1000000.0f <= percentage) {
        percentage = 100.0f;
    } else if (0.0f < percentage) {
        percentage = percentage / 10000.0f;
    }
    adhoc_new_float_object(game, slot, percentage);
    if (target != slot) gt_core_holder_reset(game, target, word(game, slot));
    gt_core_holder_destroy(game, slot);
}

} // namespace

// Checks the prepare state for a member holder and updates its percentage when the count is positive.
GT_FUNCTION(0x08A27538u, MSystemPatch_checkPrepare, Void, (Game &game, u32 target, u32 count, u32 holder)) {
    convert_member_percentage(game, target, count, holder);
}

// Checks the download state for a member holder and updates its percentage when the count is positive.
GT_FUNCTION(0x08A27610u, MSystemPatch_checkDownload, Void, (Game &game, u32 target, u32 count, u32 holder)) {
    convert_member_percentage(game, target, count, holder);
}

// Checks the install state for a member holder and updates its percentage when the count is positive.
GT_FUNCTION(0x08A276E8u, MSystemPatch_checkInstall, Void, (Game &game, u32 target, u32 count, u32 holder)) {
    convert_member_percentage(game, target, count, holder);
}

} // namespace gt::game
