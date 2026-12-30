// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void relink_members(Game &game, u32 self, u32 other, u32 member_offset) {
    {
        GT_FRAME(0x20u);
        RecursiveLock_acquire(game, self + 0x14u);
        RecursiveLock_acquire(game, other + 4u);
        remove_node_if_present(game, self + member_offset, other + 0x3Cu);
        put(game, other + 0xA4u, 0u);
        RecursiveLock_release(game, other + 4u);
    }
    RecursiveLock_release(game, self + 0x14u);
}

} // namespace

GT_FUNCTION(0x08B10CC4u, relink_members_at_58, Void, (Game &game, Ptr<Object_08B10A7C> self, Ptr<Object_08AC0248_1> other)) {
    relink_members(game, self, other, 0x58u);
}

GT_FUNCTION(0x08B11434u, relink_members_at_4c, Void, (Game &game, Ptr<Object_08B10A7C> self, Ptr<Object_08AC0248_1> other)) {
    relink_members(game, self, other, 0x4Cu);
}

} // namespace gt::game
