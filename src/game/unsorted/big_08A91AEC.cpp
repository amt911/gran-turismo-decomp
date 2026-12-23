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

void func_08A91AEC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 tree = frame.at(0x30u);
    const u32 header = frame.at(0x34u);
    // Callees spill s0-s7 where later stale reads find them (the fake objects lead there): keep the original's.
    const SavedS saved(ctx);
    ctx.gpr[23] = self;
    ctx.gpr[22] = header;
    ctx.gpr[20] = out;
    const u32 name = call_keep(rt, ctx, 0x08A5D444u, {self}).v0;
    call_keep(rt, ctx, 0x08A8DB4Cu, {out, name});
    const u32 klass = word(rt, self + 0x14u);
    rt.memory().store32(frame.at(0x44u), 0u);
    rt.memory().store32(header, 0u);
    rt.memory().store32(frame.at(0x38u), 0u);
    rt.memory().store32(frame.at(0x3Cu), header);
    rt.memory().store32(frame.at(0x40u), header);
    if (klass == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB1EA8u});
    ctx.gpr[16] = klass;
    call_keep(rt, ctx, 0x08A7D1F8u, {klass, tree});

    const u32 owner_ref = frame.at(8u);
    const u32 owner_slot = frame.at(4u);
    const u32 text = frame.at(0x0Cu);
    const u32 found = frame.at(0x10u);
    const u32 wrapper = frame.at(0x14u);
    const u32 entry_name = frame.at(0x18u);
    const u32 lookup_name = frame.at(0x24u);
    for (u32 node = word(rt, frame.at(0x3Cu)); node != header;
         node = call_keep(rt, ctx, 0x08B5F100u, {node}).v0) {
        ctx.gpr[17] = node;
        u32 member = member_of(rt, ctx, node);
        ctx.gpr[16] = member;
        const u32 first_owner = owner_of(rt, member);
        const u32 own_class = word(rt, self + 0x14u);
        member = word(rt, node + 0x14u);
        if (first_owner == own_class) {
            member = member_of(rt, ctx, node);
            const u32 table = word(rt, member);
            const u32 method = word(rt, table + 0x28u);
            ctx.gpr[3] = table;
            call_keep(rt, ctx, method, {member, out});
            continue;
        }
        if (member == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {kNullMember});
        const u32 owner_pointer = word(rt, member + 0x10u);
        if (owner_pointer == 0u) continue;
        if (word(rt, owner_pointer + 4u) == 0u) continue;

        member = member_of(rt, ctx, node);
        rt.memory().store32(owner_slot, owner_of(rt, member));
        call_keep(rt, ctx, 0x08A7C0E0u, {owner_ref, owner_slot});
        const u32 owner = word(rt, owner_ref);
        if (owner == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB1ED8u});
        call_keep(rt, ctx, 0x08A7F8E8u, {text, owner, 0u, 0x08CB1EE0u});
        call_keep(rt, ctx, 0x08A76724u, {lookup_name, text});
        call_keep(rt, ctx, 0x08A8CE2Cu, {found, out, lookup_name});
        call_keep(rt, ctx, 0x08A75A88u, {lookup_name});
        if (word(rt, found) == 0u) {
            const u32 registered = word(rt, owner_ref);
            if (registered == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB1ED8u});
            const u32 owner_name = call_keep(rt, ctx, 0x08A7BCC0u, {registered}).v0;
            call_keep(rt, ctx, 0x08A7B544u, {wrapper, owner_name, owner_ref});
            const u32 object = word(rt, wrapper);
            if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB1EE4u});
            const u32 table = word(rt, object);
            const u32 method = word(rt, table + 0x28u);
            ctx.gpr[3] = table;
            call_keep(rt, ctx, method, {object, out});
            call_keep(rt, ctx, 0x08A5B9ECu, {wrapper});
        }
        call_keep(rt, ctx, 0x08A76724u, {entry_name, text});
        member = member_of(rt, ctx, node);
        const u32 member_name = call_keep(rt, ctx, 0x08A5D444u, {member}).v0;
        call_keep(rt, ctx, 0x08A9032Cu, {out, entry_name, member_name, node + 0x10u});
        call_keep(rt, ctx, 0x08A75A88u, {entry_name});
        call_keep(rt, ctx, 0x08A5B9ECu, {found});
        const u32 data = word(rt, text);
        const u32 rep = data - 0xCu;
        if (rep != kEmptyRep &&
            static_cast<s32>(call_keep(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}).v0) <= 0)
            call_keep(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
        call_keep(rt, ctx, 0x08A5B9ECu, {owner_ref});
    }
    call_keep(rt, ctx, 0x08A8C1BCu, {out});
    call_keep(rt, ctx, 0x08C00860u, {tree, word(rt, frame.at(0x38u))});
}

} // namespace
} // namespace big_08A91AEC
} // namespace gt::game

GT_DECOMP(0x08A91AECu, gt::game::big_08A91AEC::func_08A91AEC, gt::ReturnKind::Word);
