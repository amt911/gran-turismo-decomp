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
    Frame frame(game, 0x20u);
    u32 offset = 0u;
    for (s32 index = 0; index < static_cast<s32>(call_virtual(game, self, 0x1C8u, {self}).v0); ++index) {
        const u32 slot = word(game, self + 0xA8u) + offset + member;
        offset += 0x60u;
        if (source != slot) {
            func_089641C4(game, slot, source);
            put(game, slot + 0x10u, word(game, source + 0x10u));
        }
    }
    return 0u;
}

} // namespace

// Copies the record `source` into the member at +0x20 of each 0x60-byte entry at self+0xA8; the count is virtual slot 0x1C8.
GT_FUNCTION(0x08A05490u, func_08A05490, Word, (Game &game, Ptr<Object_08A05490> self, Ptr<Object_08A05490_1> source)) {
    return assign_records(game, self, source, 0x20u);
}

// Copies the record `source` into the member at +0x40 of each 0x60-byte entry at self+0xA8; the count is virtual slot 0x1C8.
GT_FUNCTION(0x08A05640u, func_08A05640, Word, (Game &game, Ptr<Object_08A05490> self, Ptr<Object_08A05490_1> source)) {
    return assign_records(game, self, source, 0x40u);
}

// 1 when entry `first` sorts before entry `second`. Same owner: signed words at +0x28, then unsigned words at +0. Different
// owners: the owners' bounds, top then left; on a tie the entries' own bounds, then the words at +0. NaN falls through.
GT_FUNCTION(0x08A15BA8u, func_08A15BA8, Word, (Game &game, Ptr<Object_08A15534>, Ptr<Object_08A15800_1> first, Ptr<Object_08A15800_1> second)) {
    Frame frame(game, 0x30u);
    const u32 owner_first = func_08965CE0(game, first->f0);
    const u32 owner_second = func_08965CE0(game, second->f0);
    if (owner_first == owner_second) {
        const s32 key_first = signed_of(first->f28);
        const s32 key_second = signed_of(second->f28);
        if (key_first < key_second) return 1u;
        if (key_second < key_first) return 0u;
        return first->f0 < second->f0 ? 1u : 0u;
    }
    const u32 near_pair = frame.at(0u);  // left at +0, top at +4
    const u32 far_pair = frame.at(8u);   // left at +8, top at +0xC
    func_08969B98(game, owner_first, near_pair, near_pair + 4u, 0u, 0u);
    func_08969B98(game, owner_second, far_pair, far_pair + 4u, 0u, 0u);
    // 1 or 0 when the two pairs differ, -1 on a tie.
    const auto compare = [&]() -> s32 {
        const float top_first = float_at(game, frame.at(0x4u));
        const float top_second = float_at(game, frame.at(0xCu));
        if (top_first < top_second) return 1;
        if (top_second < top_first) return 0;
        const float left_first = float_at(game, frame.at(0u));
        const float left_second = float_at(game, frame.at(0x8u));
        if (left_first < left_second) return 1;
        if (left_second < left_first) return 0;
        return -1;
    };
    const s32 by_owner = compare();
    if (by_owner >= 0) return static_cast<u32>(by_owner);
    func_08969B98(game, pointer_cast<Object_08965BE0>(first->f0), near_pair, near_pair + 4u, 0u, 0u);
    func_08969B98(game, pointer_cast<Object_08965BE0>(second->f0), far_pair, far_pair + 4u, 0u, 0u);
    const s32 by_entry = compare();
    if (by_entry >= 0) return static_cast<u32>(by_entry);
    return first->f0 < second->f0 ? 1u : 0u;
}

} // namespace gt::game
