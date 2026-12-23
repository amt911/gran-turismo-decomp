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

void func_08A192D4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 name = frame.at(0x0Cu);
    const u32 name_vector = frame.at(0x34u);
    u32 klass = word(rt, self + 0x14u);
    if (klass == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CA9C88u});
    call_keep(rt, ctx, 0x08A7F8E8u, {name, klass, 0u, 0x08CA9CCCu});
    call_keep(rt, ctx, 0x08A76724u, {name_vector, name});
    call_keep(rt, ctx, 0x08A8DB8Cu, {out, name_vector});
    call_keep(rt, ctx, 0x08A75A88u, {name_vector});

    const u32 tree = frame.at(0x40u);
    const u32 header = frame.at(0x44u);
    klass = word(rt, self + 0x14u);
    rt.memory().store32(frame.at(0x54u), 0u);
    rt.memory().store32(header, 0u);
    rt.memory().store32(frame.at(0x48u), 0u);
    rt.memory().store32(frame.at(0x4Cu), header);
    rt.memory().store32(frame.at(0x50u), header);
    if (klass == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CA9C88u});
    call_keep(rt, ctx, 0x08A7D1F8u, {klass, tree});

    const u32 owner_ref = frame.at(0x10u);
    const u32 owner_slot = frame.at(8u);
    const u32 text = frame.at(0x14u);
    const u32 found = frame.at(0x18u);
    const u32 wrapper = frame.at(4u);
    const u32 entry_name = frame.at(0x1Cu);
    const u32 lookup_name = frame.at(0x28u);
    u32 node = word(rt, frame.at(0x4Cu));
    while (node != header) {
        u32 member = member_of(rt, ctx, node);
        const u32 first_owner = owner_of(rt, member);
        const u32 own_class = word(rt, self + 0x14u);
        member = word(rt, node + 0x14u);
        if (first_owner == own_class) {
            member = member_of(rt, ctx, node);
            const u32 table = word(rt, member);
            const u32 method = word(rt, table + 0x28u);
            ctx.gpr[3] = table;
            call_keep(rt, ctx, method, {member, out});
        } else {
            if (member == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {kNullMember});
            const u32 owner_pointer = word(rt, member + 0x10u);
            if (owner_pointer != 0u && word(rt, owner_pointer + 4u) != 0u) {
                member = member_of(rt, ctx, node);
                rt.memory().store32(owner_slot, owner_of(rt, member));
                call_keep(rt, ctx, 0x08A7C0E0u, {owner_ref, owner_slot});
                const u32 owner = word(rt, owner_ref);
                if (owner == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CA9CD8u});
                call_keep(rt, ctx, 0x08A7F8E8u, {text, owner, 0u, 0x08CA9CCCu});
                call_keep(rt, ctx, 0x08A76724u, {lookup_name, text});
                call_keep(rt, ctx, 0x08A8CE2Cu, {found, out, lookup_name});
                call_keep(rt, ctx, 0x08A75A88u, {lookup_name});
                if (word(rt, found) == 0u) {
                    const u32 registered = word(rt, owner_ref);
                    if (registered == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CA9CD8u});
                    const u32 owner_name = call_keep(rt, ctx, 0x08A7BCC0u, {registered}).v0;
                    call_keep(rt, ctx, 0x08A7B544u, {wrapper, owner_name, owner_ref});
                    const u32 object = word(rt, wrapper);
                    if (object == 0u) call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CA9CE0u});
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
                    call_keep(rt, ctx, 0x08B8542Cu, {rep, frame.at(1u)});
                call_keep(rt, ctx, 0x08A5B9ECu, {owner_ref});
            }
        }
        node = call_keep(rt, ctx, 0x08B5F100u, {node}).v0;
    }
    call_keep(rt, ctx, 0x08A8C1C4u, {out});
    call_keep(rt, ctx, 0x08C00860u, {tree, word(rt, frame.at(0x48u))});
    release_string(rt, ctx, word(rt, name), frame.at(0u));
}

} // namespace
} // namespace big_08A192D4
} // namespace gt::game

GT_DECOMP(0x08A192D4u, gt::game::big_08A192D4::func_08A192D4, gt::ReturnKind::Word);
