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

} // namespace
} // namespace big_0890D050
} // namespace gt::game


#define BIG(address, name, kind) GT_DECOMP(address, gt::game::big_0890D050::name, gt::ReturnKind::kind)
