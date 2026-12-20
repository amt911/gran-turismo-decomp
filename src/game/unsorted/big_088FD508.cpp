// 0x088FD508 (a0 = self, a1 = source, a2 = other): installs a new counted object on `self` and hands it to a delegate.
// Written from `tools/disasm` as structured C (b74; an earlier register-level draft of it mismatched on real routes).
//
//   * 0x089624FC(source, source, other) decides first: 0 returns 0; a null `other` returns 0 as well (the delay slot
//     of that test zeroes v0). `other` answers its virtual slot 0x38 as a 64-bit value: -1 in both words returns 0.
//   * A 0x548-byte object (vtable 0x08CC51A8) is built by 0x088FCA30(object, source, other, 0) and wrapped in a
//     0x10-byte counted holder (vtable 0x08CC51B8, counts 1 / 1, the object at +0xC) through 0x08B8E380, which fills
//     the frame slot at +4 (the holder is read back from there). self + 0x10 / 0x14 (object / holder) are replaced and
//     the previous holder is released through its counted slots 8 / 0xC.
//   * The global pair at 0x08C8A4E8 goes to 0x08BBC08C(frame + 8, ...), which answers a 64-bit (member pointer,
//     adjustment) pair; the object's owner (word at object + 4) is locked with 0x08B34888. A non-zero owner word
//     +0x2C queues a 0x14-byte node (vtable 0x08CC51D0) into the owner's slot at +0x34 / +0x38; zero calls the member
//     directly (bit 0 of the adjustment tags a virtual slot, the adjustment halved is the `this` offset).
//   * The owner is unlocked (0x08B34B24) and the holder is released twice. v0 = 1 on every exit after the early ones.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088FD508 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kAllocate = 0x08B62344u;
constexpr u32 kGuardAcquire = 0x08B6441Cu;
constexpr u32 kGuardRelease = 0x08B64494u;
constexpr u32 kLock = 0x08B34888u;
constexpr u32 kUnlock = 0x08B34B24u;
constexpr u32 kGuard = 0x08D761B8u;
constexpr u32 kStatic = 0x08D76498u;
constexpr u32 kPair = 0x08C8A4E8u;

// A direct call: v0, v1 and f0 are the callee's afterwards.
GuestResult call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// ll / sc decrement of the counter at `address`; answers the old value.
u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

void increment(Runtime &rt, u32 address) { put(rt, address, word(rt, address) + 1u); }

// `lw v1, 0(object); lw v0, slot(v1); jalr v0` with a0 = object.
void call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    call_indirect(rt, ctx, word(rt, vtable + slot), {object});
}

// Drops one reference of the counted block `control` (no-op when it is null).
void release(Runtime &rt, AllegrexContext &ctx, u32 control) {
    if (control == 0u) return;
    if (decrement(rt, control + 4u) != 1u) return;
    call_virtual(rt, ctx, control, 8u);
    if (decrement(rt, control + 8u) != 1u) return;
    call_virtual(rt, ctx, control, 0xCu);
}

void acquire(Runtime &rt, u32 control) {
    if (control != 0u) increment(rt, control + 4u);
}

void func_088FD508(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 other = ctx.gpr[6];

    // a3 and the temporaries are the caller's own for this call.
    if (call(rt, ctx, 0x089624FCu, {source, source, other}).v0 == 0u || other == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call_virtual(rt, ctx, other, 0x38u);
    if (ctx.gpr[2] == 0xFFFFFFFFu && ctx.gpr[3] == 0xFFFFFFFFu) {
        ctx.gpr[2] = 0u;
        return;
    }

    const u32 object = call(rt, ctx, kAllocate, {0x548u}).v0;
    call(rt, ctx, 0x088FCA30u, {object, source, other, 0u});
    put(rt, object, 0x08CC51A8u);
    put(rt, frame.at(0u), object);

    const u32 made = call(rt, ctx, kAllocate, {0x10u}).v0;
    put(rt, made + 4u, 1u);
    put(rt, made, 0x08CC51B8u);
    put(rt, made + 8u, 1u);
    put(rt, made + 0xCu, object);
    put(rt, frame.at(4u), made);
    call(rt, ctx, 0x08B8E380u, {frame.at(4u), object, object, 1u});

    // Swap the new (object, holder) pair into self; the old one goes through the frame.
    const u32 previous = word(rt, self + 0x14u);
    const u32 installed_object = word(rt, frame.at(0u));
    const u32 installed_holder = word(rt, frame.at(4u));
    put(rt, frame.at(0u), word(rt, self + 0x10u));
    put(rt, self + 0x14u, installed_holder);
    put(rt, self + 0x10u, installed_object);
    put(rt, frame.at(4u), previous);
    release(rt, ctx, previous);

    const u32 pair_second = word(rt, kPair + 4u);
    const u32 pair_first = word(rt, kPair);
    put(rt, frame.at(0xCu), pair_second);
    put(rt, frame.at(8u), pair_first);
    const GuestResult member = call(rt, ctx, 0x08BBC08Cu, {frame.at(8u), pair_second, pair_first, installed_object});
    const u32 keep = word(rt, self + 0x14u);
    put(rt, frame.at(0x10u), member.v0);
    put(rt, frame.at(0x14u), member.v1);
    put(rt, frame.at(0x20u), member.v0);
    put(rt, frame.at(0x24u), member.v1);
    acquire(rt, keep);
    const u32 target_object = word(rt, self + 0x10u);
    const u32 owner = word(rt, installed_object + 4u);
    const u32 adjustment = word(rt, frame.at(0x14u));
    acquire(rt, keep);
    const u32 function = word(rt, frame.at(0x10u));
    call(rt, ctx, kLock, {owner});

    if (word(rt, owner + 0x2Cu) == 0u) {
        // Direct call of the member: bit 0 of the adjustment tags a virtual slot.
        const u32 argument = target_object + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
        const u32 target = (adjustment & 1u) != 0u ? word(rt, word(rt, argument) + function) : function;
        call_indirect(rt, ctx, target, {argument});
    } else {
        const u32 slot = owner + 0x34u;
        acquire(rt, keep);
        const u32 node = call(rt, ctx, kAllocate, {0x14u}).v0;
        put(rt, node, 0x08CC51D0u);
        put(rt, node + 4u, target_object);
        put(rt, node + 8u, keep);
        acquire(rt, keep);
        put(rt, node + 0x10u, adjustment);
        put(rt, node + 0xCu, function);
        if (word(rt, slot) != node) {
            const u32 old_node = word(rt, slot + 4u);
            if (old_node == 0u) {
                put(rt, slot, node);
            } else {
                call_indirect(rt, ctx, word(rt, word(rt, old_node)), {old_node});
                put(rt, slot + 4u, 0u);
                put(rt, slot, 0u);
                put(rt, slot, node);
            }
            // The function-local static (a vtable word) is built once under its guard.
            if (static_cast<std::int8_t>(rt.memory().load8(kGuard)) == 0 &&
                call(rt, ctx, kGuardAcquire, {kGuard}).v0 != 0u) {
                put(rt, kStatic, 0x08CC51E8u);
                call(rt, ctx, kGuardRelease, {kGuard});
            }
            put(rt, slot + 4u, kStatic);
        }
        release(rt, ctx, keep);
    }

    call(rt, ctx, kUnlock, {owner});
    release(rt, ctx, keep);
    release(rt, ctx, keep);
    ctx.gpr[2] = 1u;
}

} // namespace
} // namespace big_088FD508
} // namespace gt::game

#define BIG(address, name, kind) GT_DECOMP(address, gt::game::big_088FD508::name, gt::ReturnKind::kind)
BIG(0x088FD508u, func_088FD508, Word);
