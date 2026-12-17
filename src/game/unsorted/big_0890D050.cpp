// Main-session batch 3599 (draft, for proof): structured C from tools.disasm. No game route reaches it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0890D050 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

constexpr u32 kAllocate = 0x08B62344u;
constexpr u32 kGuardAcquire = 0x08B6441Cu;
constexpr u32 kGuardRelease = 0x08B64494u;
constexpr u32 kMakeHandle = 0x08BDB2C0u;
constexpr u32 kAttach = 0x08AF188Cu;
constexpr u32 kAttachShort = 0x08AF1B78u;

// A direct call: v0, v1 and f0 are the callee's afterwards.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Atomic decrement (ll/sc) of the counter at `address`; answers the old value.
u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

void call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    call_indirect(rt, ctx, word(rt, vtable + slot), {object});
}

// Drops the reference of the control block whose pointer sits at `slot_address`.
void release(Runtime &rt, AllegrexContext &ctx, u32 slot_address) {
    const u32 control = word(rt, slot_address);
    if (control == 0u) return;
    if (decrement(rt, control + 4u) != 1u) return;
    call_virtual(rt, ctx, control, 8u);
    if (decrement(rt, control + 8u) != 1u) return;
    call_virtual(rt, ctx, control, 0xCu);
}

// A function-local static holding only a vtable word, built once under its guard.
void init_static(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 object, u32 vtable) {
    if (static_cast<std::int8_t>(rt.memory().load8(guard)) != 0) return;
    if (call(rt, ctx, kGuardAcquire, {guard}) == 0u) return;
    put(rt, object, vtable);
    call(rt, ctx, kGuardRelease, {guard});
}

// The 0x24-byte item (vtable 0x08CD7080).
u32 new_plain_item(Runtime &rt, AllegrexContext &ctx, u32 item) {
    put(rt, item + 0xCu, 0u);
    put(rt, item + 8u, 0u);
    put(rt, item, 0x08CD7080u);
    put_float(rt, item + 0x1Cu, 1.0f);
    rt.memory().store8(item + 0x20u, 1u);
    put(rt, item + 4u, 0u);
    rt.memory().store8(item + 0x14u, 0u);
    rt.memory().store8(item + 0x15u, 0u);
    put(rt, item + 0x18u, 0u);
    return item;
}

// The shared control block of `item`, stored at `slot_address`, then the hook 0x08B8E380.
void new_control(Runtime &rt, AllegrexContext &ctx, u32 item, u32 vtable, u32 slot_address) {
    const u32 control = call(rt, ctx, kAllocate, {0x10u});
    put(rt, control + 4u, 1u);
    put(rt, control + 8u, 1u);
    put(rt, control + 0xCu, item);
    put(rt, control, vtable);
    put(rt, slot_address, control);
    ctx.gpr[3] = vtable;
    call(rt, ctx, 0x08B8E380u, {slot_address, item, item, 1u});
}

// A 0x18-byte item built by 0x08BDB2F4 and wrapped into the handle at `first`, then `second`.
void wrap_flag_item(Runtime &rt, AllegrexContext &ctx, u32 flag, u32 first, u32 second) {
    const u32 item = call(rt, ctx, kAllocate, {0x18u});
    call(rt, ctx, 0x08BDB2F4u, {item, flag, flag});
    call(rt, ctx, 0x08BDB3C0u, {first, item});
    call(rt, ctx, kMakeHandle, {second, first});
}

// A 0x14-byte item (vtable 0x08CD70B0) wrapped the same way.
void wrap_small_item(Runtime &rt, AllegrexContext &ctx, u32 first, u32 second) {
    const u32 item = call(rt, ctx, kAllocate, {0x14u});
    put(rt, item, 0x08CD70B0u);
    put(rt, item + 0xCu, 0u);
    put(rt, item + 4u, 0u);
    put(rt, item + 8u, 0u);
    call(rt, ctx, 0x08BDB33Cu, {first, item, item + 4u});
    call(rt, ctx, kMakeHandle, {second, first});
}

void func_0890D050(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x100u);
    const u32 self = ctx.gpr[4];

    const u32 root = call(rt, ctx, kAllocate, {8u});
    call(rt, ctx, 0x08AF2ECCu, {root, 0u, 0u});
    put(rt, self, root);
    init_static(rt, ctx, 0x08D769E8u, 0x08D769F0u, 0x08CC56D8u);
    put(rt, self + 4u, 0x08D769F0u);
    put(rt, self + 8u, 0u);
    put(rt, self + 0xCu, 0u);

    constexpr u32 kGuard = 0x08D769E0u;
    constexpr u32 kShared = 0x08D769F4u;
    constexpr u32 kSharedVtable = 0x08CC5708u;

    u32 list = call(rt, ctx, kAllocate, {0xCu});
    call(rt, ctx, 0x08AF1FC0u, {list});
    put(rt, self + 0x10u, list);
    init_static(rt, ctx, kGuard, kShared, kSharedVtable);
    put(rt, self + 0x14u, kShared);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);

    list = call(rt, ctx, kAllocate, {0xCu});
    call(rt, ctx, 0x08AF1FC0u, {list});
    put(rt, self + 0x20u, list);
    init_static(rt, ctx, kGuard, kShared, kSharedVtable);
    put(rt, self + 0x24u, kShared);

    list = call(rt, ctx, kAllocate, {0xCu});
    call(rt, ctx, 0x08AF1FC0u, {list});
    put(rt, self + 0x28u, list);
    init_static(rt, ctx, kGuard, kShared, kSharedVtable);

    const u32 first_list = word(rt, self + 0x10u);
    put(rt, self + 0x2Cu, kShared);
    put(rt, self + 0xE8u, 2u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x5Cu, 0u);
    put(rt, self + 0xE0u, 0u);
    rt.memory().store8(self + 0xE4u, 0u);
    put_float(rt, self + 0xECu, 1.0f);
    put(rt, self + 0xFCu, 0u);
    put(rt, self + 0x100u, 0u);
    call(rt, ctx, 0x08AF11A0u, {first_list, 0x08CA1744u});

    u32 owner;
    u32 item;

    owner = word(rt, self + 0x10u);
    item = new_plain_item(rt, ctx, call(rt, ctx, kAllocate, {0x24u}));
    ctx.gpr[3] = 1u;
    call(rt, ctx, 0x08BDB484u, {frame.at(0xC0u), item, 0x08CD7080u});
    call(rt, ctx, kMakeHandle, {frame.at(0xC8u), frame.at(0xC0u)});
    call(rt, ctx, kAttach, {owner, frame.at(0xC8u), 0x20u, 0u, 1u, 1u});
    release(rt, ctx, frame.at(0xCCu));
    release(rt, ctx, frame.at(0xC4u));

    owner = word(rt, self + 0x10u);
    wrap_flag_item(rt, ctx, 0u, frame.at(0xB0u), frame.at(0xB8u));
    call(rt, ctx, kAttach, {owner, frame.at(0xB8u), 8u, 0u, 1u, 1u});
    release(rt, ctx, frame.at(0xBCu));
    release(rt, ctx, frame.at(0xB4u));

    call(rt, ctx, 0x08AF12B0u, {word(rt, self + 0x10u), 0u});
    call(rt, ctx, 0x08AF11A0u, {word(rt, self + 0x20u), 0x08CA174Cu});

    owner = word(rt, self + 0x20u);
    item = call(rt, ctx, kAllocate, {0x24u});
    ctx.fpr[0] = 1.0f;
    new_plain_item(rt, ctx, item);
    ctx.gpr[3] = 1u;
    call(rt, ctx, 0x08BDB484u, {frame.at(0xA0u), item, 0x08CD7080u});
    call(rt, ctx, kMakeHandle, {frame.at(0xA8u), frame.at(0xA0u)});
    call(rt, ctx, kAttach, {owner, frame.at(0xA8u), 0x20u, 0u, 1u, 1u});
    release(rt, ctx, frame.at(0xACu));
    release(rt, ctx, frame.at(0xA4u));

    owner = word(rt, self + 0x20u);
    item = call(rt, ctx, kAllocate, {0x28u});
    put(rt, item + 0xCu, 0u);
    put(rt, item + 8u, 0u);
    put_float(rt, item + 0x1Cu, 1.0f);
    ctx.fpr[0] = 25.0f;
    put_float(rt, item + 0x20u, 25.0f);
    put(rt, item, 0x08CD7068u);
    put(rt, item + 4u, 0u);
    rt.memory().store8(item + 0x14u, 0u);
    rt.memory().store8(item + 0x15u, 0u);
    put(rt, item + 0x18u, 0u);
    rt.memory().store8(item + 0x24u, 0u);
    put(rt, frame.at(0x90u), item);
    new_control(rt, ctx, item, 0x08CC5750u, frame.at(0x94u));
    call(rt, ctx, kMakeHandle, {frame.at(0x98u), frame.at(0x90u)});
    call(rt, ctx, kAttach, {owner, frame.at(0x98u), 0x20000u, 1u, 1u, 1u});
    release(rt, ctx, frame.at(0x9Cu));
    release(rt, ctx, frame.at(0x94u));

    owner = word(rt, self + 0x20u);
    item = call(rt, ctx, kAllocate, {0x28u});
    put(rt, item + 0xCu, 0u);
    ctx.fpr[1] = std::bit_cast<float>(0x3F7FFF00u);
    put(rt, item + 8u, 0u);
    put(rt, item + 0x18u, 0xBB160000u);
    ctx.fpr[0] = 25.0f;
    put(rt, item + 0x1Cu, 0x3F7FFF00u);
    put_float(rt, item + 0x20u, 25.0f);
    put(rt, item, 0x08CD7068u);
    rt.memory().store8(item + 0x24u, 1u);
    put(rt, item + 4u, 0u);
    rt.memory().store8(item + 0x14u, 0u);
    rt.memory().store8(item + 0x15u, 0u);
    put(rt, frame.at(0x80u), item);
    new_control(rt, ctx, item, 0x08CC5750u, frame.at(0x84u));
    call(rt, ctx, kMakeHandle, {frame.at(0x88u), frame.at(0x80u)});
    call(rt, ctx, kAttach, {owner, frame.at(0x88u), 0x40000u, 2u, 0u, 0u});
    release(rt, ctx, frame.at(0x8Cu));
    release(rt, ctx, frame.at(0x84u));

    owner = word(rt, self + 0x20u);
    wrap_flag_item(rt, ctx, 0u, frame.at(0x70u), frame.at(0x78u));
    call(rt, ctx, kAttachShort, {owner, frame.at(0x78u), 0x800u, 1u, 1u});
    release(rt, ctx, frame.at(0x7Cu));
    release(rt, ctx, frame.at(0x74u));

    owner = word(rt, self + 0x20u);
    wrap_flag_item(rt, ctx, 0u, frame.at(0x60u), frame.at(0x68u));
    call(rt, ctx, kAttach, {owner, frame.at(0x68u), 8u, 1u, 1u, 1u});
    release(rt, ctx, frame.at(0x6Cu));
    release(rt, ctx, frame.at(0x64u));

    owner = word(rt, self + 0x20u);
    item = call(rt, ctx, kAllocate, {0x20u});
    ctx.fpr[0] = std::bit_cast<float>(0xBB160000u);
    ctx.fpr[1] = std::bit_cast<float>(0x3F7FFF00u);
    put(rt, item + 0xCu, 0u);
    put(rt, item + 8u, 0u);
    put(rt, item + 4u, 0u);
    put(rt, item + 0x18u, 0xBB160000u);
    put(rt, item + 0x1Cu, 0x3F7FFF00u);
    put(rt, item, 0x08CD7098u);
    rt.memory().store8(item + 0x14u, 0u);
    rt.memory().store8(item + 0x15u, 0u);
    put(rt, frame.at(0x50u), item);
    new_control(rt, ctx, item, 0x08CC5768u, frame.at(0x54u));
    call(rt, ctx, kMakeHandle, {frame.at(0x58u), frame.at(0x50u)});
    call(rt, ctx, kAttach, {owner, frame.at(0x58u), 1u, 2u, 0u, 0u});
    release(rt, ctx, frame.at(0x5Cu));
    release(rt, ctx, frame.at(0x54u));

    owner = word(rt, self + 0x20u);
    wrap_flag_item(rt, ctx, 1u, frame.at(0x40u), frame.at(0x48u));
    call(rt, ctx, kAttachShort, {owner, frame.at(0x48u), 0x10u, 0u, 0u});
    release(rt, ctx, frame.at(0x4Cu));
    release(rt, ctx, frame.at(0x44u));

    owner = word(rt, self + 0x20u);
    wrap_small_item(rt, ctx, frame.at(0x30u), frame.at(0x38u));
    call(rt, ctx, kAttach, {owner, frame.at(0x38u), 0x10000u, 0u, 1u, 1u});
    release(rt, ctx, frame.at(0x3Cu));
    release(rt, ctx, frame.at(0x34u));

    owner = word(rt, self + 0x20u);
    wrap_small_item(rt, ctx, frame.at(0x20u), frame.at(0x28u));
    call(rt, ctx, kAttachShort, {owner, frame.at(0x28u), 0x400u, 0u, 0u});
    release(rt, ctx, frame.at(0x2Cu));
    release(rt, ctx, frame.at(0x24u));

    call(rt, ctx, 0x08AF12D0u, {word(rt, self + 0x20u), 0u, 1u, 1u});

    owner = word(rt, self + 0x20u);
    wrap_small_item(rt, ctx, frame.at(0x10u), frame.at(0x18u));
    call(rt, ctx, kAttachShort, {owner, frame.at(0x18u), 0x2000u, 0u, 0u});
    release(rt, ctx, frame.at(0x1Cu));
    release(rt, ctx, frame.at(0x14u));

    call(rt, ctx, 0x08AF11A0u, {word(rt, self + 0x28u), 0x08CA1754u});

    owner = word(rt, self + 0x28u);
    wrap_small_item(rt, ctx, frame.at(0u), frame.at(8u));
    call(rt, ctx, kAttachShort, {owner, frame.at(8u), 0x2000u, 0u, 0u});
    release(rt, ctx, frame.at(0xCu));
    release(rt, ctx, frame.at(4u));

    call(rt, ctx, 0x08AF12B0u, {word(rt, self + 0x28u), 0u});
    call(rt, ctx, 0x0890B5A0u, {self});
}

} // namespace
} // namespace big_0890D050
} // namespace gt::game


#define BIG(address, name, kind) GT_DECOMP(address, gt::game::big_0890D050::name, gt::ReturnKind::kind)
BIG(0x0890D050u, func_0890D050, Word);
