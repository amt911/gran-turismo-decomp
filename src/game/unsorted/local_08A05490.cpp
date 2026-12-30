// Functions that share the helpers of this file.
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 assign_records(Game &game, u32 self, u32 source, u32 member) {
    GT_FRAME(0x20u);
    u32 offset = 0u;
    for (s32 index = 0; index < static_cast<s32>(call_virtual(game, self, 0x1C8u, {self}).v0); ++index) {
        const u32 slot = word(game, self + 0xA8u) + offset + member;
        offset += 0x60u;
        if (source != slot) {
            Vector4_assign(game, slot, source);
            put(game, slot + 0x10u, word(game, source + 0x10u));
        }
    }
    return 0u;
}

} // namespace

// Copies the record `source` into the member at +0x20 of each 0x60-byte entry at self+0xA8; the count is virtual slot 0x1C8.
GT_FUNCTION(0x08A05490u, set_all_first_colors, Word, (Game &game, Ptr<Object_08A05490> self, Ptr<Object_08A05490_1> source)) {
    return assign_records(game, self, source, 0x20u);
}

// Copies the record `source` into the member at +0x40 of each 0x60-byte entry at self+0xA8; the count is virtual slot 0x1C8.
GT_FUNCTION(0x08A05640u, set_all_second_colors, Word, (Game &game, Ptr<Object_08A05490> self, Ptr<Object_08A05490_1> source)) {
    return assign_records(game, self, source, 0x40u);
}

// 1 when entry `first` sorts before entry `second`. Same owner: signed words at +0x28, then unsigned words at +0. Different
// owners: the owners' bounds, top then left; on a tie the entries' own bounds, then the words at +0. NaN falls through.
GT_FUNCTION(0x08A15BA8u, is_entry_before, Word, (Game &game, Ptr<Object_08A15534>, Ptr<Object_08A15800_1> first, Ptr<Object_08A15800_1> second)) {
    GT_FRAME(0x30u);
    const u32 owner_first = func_08965CE0(game, first->owner);
    const u32 owner_second = func_08965CE0(game, second->owner);
    if (owner_first == owner_second) {
        const s32 key_first = signed_of(first->signed_key);
        const s32 key_second = signed_of(second->signed_key);
        if (key_first < key_second) return 1u;
        if (key_second < key_first) return 0u;
        return first->owner < second->owner ? 1u : 0u;
    }
    GT_LOCAL(float[2], near_pair, 0u);  // left at +0, top at +4
    GT_LOCAL(float[2], far_pair, 8u);   // left at +8, top at +0xC
    get_screen_box(game, owner_first, &near_pair[0], &near_pair[1], 0u, 0u);
    get_screen_box(game, owner_second, &far_pair[0], &far_pair[1], 0u, 0u);
    // 1 or 0 when the two pairs differ, -1 on a tie.
    const auto compare = [&]() -> s32 {
        const float top_first = near_pair[1];
        const float top_second = far_pair[1];
        if (top_first < top_second) return 1;
        if (top_second < top_first) return 0;
        const float left_first = near_pair[0];
        const float left_second = far_pair[0];
        if (left_first < left_second) return 1;
        if (left_second < left_first) return 0;
        return -1;
    };
    const s32 by_owner = compare();
    if (by_owner >= 0) return static_cast<u32>(by_owner);
    get_screen_box(game, pointer_cast<Object_08965BE0>(first->owner), &near_pair[0], &near_pair[1], 0u, 0u);
    get_screen_box(game, pointer_cast<Object_08965BE0>(second->owner), &far_pair[0], &far_pair[1], 0u, 0u);
    const s32 by_entry = compare();
    if (by_entry >= 0) return static_cast<u32>(by_entry);
    return first->owner < second->owner ? 1u : 0u;
}

} // namespace gt::game
