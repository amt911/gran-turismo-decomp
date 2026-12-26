// shape_batch_24: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_v2.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_24 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Static initialiser (priority 0xFFFF, initialise): constructs the unit's object and registers ten named entries.
void func_08A19834(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[2] = 1u;
    if (initialise != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x0897D534u, {0x08CF6298u, 0x08CA9D1Cu, 0x08A1A08Cu, 0x08A19F24u});
    const auto add = [&](u32 entry, u32 name, u32 pair, u32 slot) {
        const u32 second = word(rt, pair + 4u);
        const u32 first = word(rt, pair);
        put(rt, frame.at(slot), first);
        put(rt, frame.at(slot + 4u), second);
        call(rt, ctx, 0x08C18EB0u, {entry, name, frame.at(slot), 0x08CF6298u, first, second});
    };
    add(0x08CF633Cu, 0x08CA9D2Cu, 0x08C8E418u, 0x48u);
    add(0x08CF632Cu, 0x08CA9D38u, 0x08C8E410u, 0x40u);
    add(0x08CF631Cu, 0x08CA9D44u, 0x08C8E408u, 0x38u);
    add(0x08CF630Cu, 0x08CA9D54u, 0x08C8E400u, 0x30u);
    add(0x08CF62FCu, 0x08CA9D60u, 0x08C8E3F8u, 0x28u);
    add(0x08CF62ECu, 0x08CA9D68u, 0x08C8E3F0u, 0x20u);
    add(0x08CF62DCu, 0x08CA9D70u, 0x08C8E3E8u, 0x18u);
    add(0x08CF62CCu, 0x08CA9D78u, 0x08C8E3E0u, 0x10u);
    add(0x08CF62BCu, 0x08CA9D7Cu, 0x08C8E3D8u, 0x8u);
    add(0x08CF62ACu, 0x08CA9D88u, 0x08C8E3D0u, 0x0u);
}

// Script binding: resolves the target object, reads a 64-bit argument (a number or a name) and applies it, then
// lets up to two optional listeners from the argument array contribute.
void func_0884ED44(Runtime &rt, AllegrexContext &ctx) {
    const u32 incoming = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 arguments = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    if (count <= 0) return;
    call(rt, ctx, 0x0884D660u, {frame.at(0x4u), incoming});
    const u32 handle = word(rt, frame.at(0x4u));
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D198u});
    const u32 target = call(rt, ctx, 0x0884D3D8u, {handle});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0x4u)});
    call(rt, ctx, 0x08897574u, {target, 1u});

    u32 value = word(rt, arguments);
    if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D158u});
    const u32 kind = call(rt, ctx, 0x08A6BF34u, {});
    const u32 matches = call(rt, ctx, 0x08A76F20u, {value, kind});
    value = word(rt, arguments);

    const auto listener = [&](u32 slot, u32 routine) {
        const u32 object = word(rt, arguments + slot);
        if (object == 0u) return;
        const u32 reported = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x3Cu), {object});
        call(rt, ctx, routine, {target, reported});
    };
    // Releases a temporary string (its refcounted header sits 12 bytes before the text).
    const auto drop = [&](u32 text) {
        if (text - 0xCu == 0x08D74FD0u) {
            ctx.gpr[2] = 0x08D74FD0u;
            return;
        }
        const u32 left = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(left) <= 0) call(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0x0u)});
    };

    u32 low;
    u32 high;
    if (matches == 0u) {
        if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D158u});
        low = call_indirect(rt, ctx, word(rt, word(rt, value) + 0x50u), {value});
        high = ctx.gpr[3];
    } else {
        if (value == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9D158u});
        call_indirect(rt, ctx, word(rt, word(rt, value) + 0xCu), {frame.at(0x8u), value});
        low = call(rt, ctx, 0x08930308u, {word(rt, frame.at(0x8u))});
        high = ctx.gpr[3];
        if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
            ctx.gpr[2] = static_cast<u32>(count < 3);
            if (count != 1) listener(4u, 0x08897290u);
            if (count >= 3) listener(8u, 0x088970ECu);
            drop(word(rt, frame.at(0x8u)));
            return;
        }
        drop(word(rt, frame.at(0x8u)));
    }
    call(rt, ctx, 0x08897190u, {target, ctx.gpr[5], low, high});
    ctx.gpr[2] = 1u;
    if (count != 1) listener(4u, 0x08897290u);
}

// Destructor: drops the helper object, destroys the eight embedded members and releases four shared holders.
void func_08BD5394(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 helper = word(rt, self + 0x13Cu);
    put(rt, self, 0x08CC5488u);
    if (helper != 0u) call(rt, ctx, 0x08AF75A0u, {helper});
    call(rt, ctx, 0x08909D98u, {self + 0x144u});
    const auto release = [&](u32 holder) {
        if (holder != 0u) gt::game::hot_v2::release_holder(rt, ctx, holder, false);
    };
    release(word(rt, self + 0x140u));
    const auto destroy = [&](u32 member) {
        put(rt, self + member, 0x08CC1730u);
        call(rt, ctx, 0x08AF20E8u, {self + member});
    };
    destroy(0x110u);
    destroy(0xE4u);
    destroy(0xC8u);
    destroy(0x9Cu);
    destroy(0x80u);
    destroy(0x64u);
    destroy(0x48u);
    destroy(0x1Cu);
    release(word(rt, self + 0x18u));
    release(word(rt, self + 0x10u));
    release(word(rt, self + 8u));
    put(rt, self, 0x08CD7118u);
    ctx.gpr[2] = 0x08CD7118u;
}

// Refreshes the cached state at +0x4508 from a lookup, keeping the two shared holders it returns.
void func_08863630(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 state = self + 0x4508u;
    if (call(rt, ctx, 0x089624FCu, {state, key}) != 0u) return;
    put(rt, frame.at(0x0u), key);
    put(rt, frame.at(0x4u), 0u);
    call(rt, ctx, 0x08963418u, {frame.at(0x8u), frame.at(0x0u)});
    const auto release = [&](u32 holder) {
        if (holder != 0u) gt::game::hot_v2::release_holder(rt, ctx, holder, false);
    };
    // Shared-pointer assignment: take a use of the new holder, drop the old one, store.
    const auto adopt = [&](u32 field, u32 holder) {
        if (holder != 0u) {
            put(rt, holder + 4u, word(rt, holder + 4u) + 1u);
            ctx.gpr[2] = 1u;
        }
        release(word(rt, field));
        put(rt, field, holder);
    };
    const u32 head = word(rt, frame.at(0x8u));
    const u32 current = word(rt, self + 0x450Cu);
    const u32 first = word(rt, frame.at(0xCu));
    put(rt, self + 0x4508u, head);
    if (first != current) adopt(self + 0x450Cu, first);
    const u32 middle = word(rt, frame.at(0x10u));
    const u32 previous = word(rt, state + 0xCu);
    const u32 second = word(rt, frame.at(0x14u));
    put(rt, state + 8u, middle);
    if (second != previous) adopt(state + 0xCu, second);
    release(word(rt, frame.at(0x14u)));
    release(word(rt, frame.at(0xCu)));
}

} // namespace shape_batch_24
} // namespace gt::game

#define SHAPE24(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_24::name, gt::ReturnKind::kind)

SHAPE24(0x08A19834u, func_08A19834, Void);
SHAPE24(0x0884ED44u, func_0884ED44, Void);
SHAPE24(0x08BD5394u, func_08BD5394, Void);
SHAPE24(0x08863630u, func_08863630, Void);
