// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

struct CallResult {
    u32 v0;
    u32 v1;
    float f0;
};

CallResult own_call(Game &game, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_address(game, target, arguments, {});
    return {result.v0, result.v1, result.f0};
}

// (a0 = this, child = a flag, parent = an end pointer, member = a pointer to a member) When the flag is clear and the end is not
// `this + 4`, the 12-byte headers of the member and of the word at `end + 0x10` are compared with 0x08B36170 (the
// smaller header word is the length argument). A 0x18-byte block comes from 0x08A5BC20, is initialized from the member
// (0x08B88F44 and `second_target`) and handed to 0x08B5F2B8 with the flag, the end and `this + 4`; +0x14 counts up.
// v0 = the block.
u32 insert_pair(Game &game, u32 self, u32 child, u32 parent, u32 member, u32 second_target) {
    u32 end_node = 0u;
    u32 end_sentinel = 0u;
    u32 saved_member = 0u;
    u32 insert_left = 0u;
    GT_FRAME(0x30u);
    end_node = parent;
    end_sentinel = self + 4u;
    saved_member = member;
    insert_left = 0u;
    if (child == 0u && parent != self + 4u) {
        const u32 left = word(game, member);
        const u32 right = word(game, parent + 0x10u);
        const u32 lhead = word(game, left - 0xCu);
        put(game, frame.at(0u), lhead);
        const u32 rhead = word(game, right - 0xCu);
        put(game, frame.at(4u), rhead);
        const u32 selected = (rhead < lhead) ? frame.at(4u) : frame.at(0u);  // the shorter length
        u32 difference = lhead - rhead;
        const u32 answer = own_call(game, 0x08B36170u, {left, right, word(game, selected), member}).v0;
        if (answer != 0u) difference = answer;
        if (static_cast<s32>(difference) < 0) insert_left = 1u;
    } else {
        insert_left = 1u;
    }
    const u32 block = own_call(game, 0x08A5BC20u, {0x18u, 4u}).v0;
    const u32 inner = block + 0x10u;
    if (inner != 0u) {
        own_call(game, 0x08B88F44u, {inner, saved_member});
        own_call(game, second_target, {block + 0x14u, saved_member + 4u});
    }
    own_call(game, 0x08B5F2B8u, {insert_left, block, end_node, end_sentinel});
    const u32 count = word(game, self + 0x14u) + 1u;
    put(game, self + 0x14u, count);
    return block;
}

} // namespace

// inserts a new tree node holding a copy of `value` below `parent`
GT_FUNCTION(0x08BF7448u, insert_holder_tree_node, Word, (Game &game, Ptr<Object_08BF7448> self, u32 child, Ptr<Object_08B5F174> parent, u32 value)) {
    return insert_pair(game, self, child, parent, value, 0x089FE2F0u);
}

// inserts a new tree node holding a copy of `value` below `parent`
GT_FUNCTION(0x08C016FCu, insert_node_at, Word, (Game &game, Ptr<Object_08BF7448> self, u32 child, Ptr<Object_08B5F174> parent, Ptr<Object_08C016FC_3> value)) {
    return insert_pair(game, self, child, parent, value, 0x089F09ECu);
}

} // namespace gt::game
