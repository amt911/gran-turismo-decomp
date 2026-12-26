// 0x08A192D4 (a0 = this, a1 = out context): the sibling of 0x08A91AEC that names its context frame. The name of this's
// class (0x08A7F8E8 with the literal 0x08CA9CCC) is pushed with 0x08A8DB8C, then every member of the class's copied
// member tree (0x08A7D1F8) is registered as in 0x08A91AEC: a member owned by this's own class goes through its virtual
// method +0x28(member, out); another member with an owner looks the owner's name up in the context (0x08A8CE2C),
// registers a wrapper (0x08A7B544) when it is missing, and stores its own entry (0x08A9032C). The frame is popped with
// 0x08A8C1C4 and the tree copy erased (0x08C00860); the name string is released last. The 0x08A5BB7C error stub is a
// `jr ra` that leaves v0/v1/f0 alone, so every call goes through call_keep.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08A192D4 {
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
constexpr u32 kNullMember = 0x08CA9CD0u;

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

// Drops a reference of the string whose data pointer is `data` (representation 12 bytes before).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 rep = data - 0xCu;
    ctx.gpr[2] = kEmptyRep;  // the compare's address is the result when nothing is dropped
    if (rep == kEmptyRep) return;
    if (static_cast<s32>(call_keep(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}).v0) > 0) return;
    call_keep(rt, ctx, 0x08B8542Cu, {rep, scratch});
}

} // namespace
} // namespace big_08A192D4
} // namespace gt::game

