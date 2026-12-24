// 0x08A91AEC (a0 = this, a1 = out context): registers the members of this's class in the context. After pushing this's
// name vector (this + 0xC, 0x08A8DB4C) the class object at this+0x14 gives a copy of its member tree (0x08A7D1F8: a
// std::map whose nodes hold a member object at +0x14). A member whose owner (the Ref at member+0x10, when its +4 is
// set) is this's own class goes through the member's virtual method +0x28(member, out). Every other member with an
// owner looks its name up in the context (0x08A7F8E8 builds the name from the owner, 0x08A8CE2C looks it up); a
// missing one first gets a wrapper (0x08A7B544) of the owner's name registered through the wrapper's +0x28, and the
// member's own entry is then stored (0x08A9032C). Finally the context frame is popped (0x08A8C1BC) and the copy of
// the tree erased (0x08C00860). The 0x08A5BB7C error stub is a `jr ra` that leaves v0/v1/f0 alone, so every call goes
// through call_keep.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A91AEC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

constexpr u32 kEmptyRep = 0x08D74FD0u;  // the shared empty string representation
constexpr u32 kNullMember = 0x08CB1ED0u;

// s0-s7 come back as they were: the original saves and restores them.
class SavedS {
public:
    explicit SavedS(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedS() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
    }
    SavedS(const SavedS &) = delete;
    SavedS &operator=(const SavedS &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
};

// The owner Ref of a member: its pointer when set and its +4 is non-zero, else 0.
u32 owner_of(Runtime &rt, u32 member) {
    const u32 owner = word(rt, member + 0x10u);
    if (owner == 0u) return 0u;
    return word(rt, owner + 4u) != 0u ? owner : 0u;
}

// The member object of a tree node (error when null).
u32 member_of(Runtime &rt, AllegrexContext &ctx, u32 node) {
    const u32 member = word(rt, node + 0x14u);
    if (member == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {kNullMember});
    return member;
}

} // namespace
} // namespace big_08A91AEC
} // namespace gt::game

