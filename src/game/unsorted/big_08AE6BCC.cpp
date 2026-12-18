// 0x08AE6BCC (a0 = the ring list of slots, a1 = the owner key, a2 = the kind 0..12+, a3 = the target value,
// t0 = the step count, t1 = a flag): schedules a value change. It drops the slot a previous call queued for the
// same kind (0x08AE6E94 walks the ring a0 and removes the slot whose half +0x14 is the kind), measures the current
// value of that kind (0x08AE69A0), adds it to the target when the flag is set, clamps the result per kind (the
// jump table at 0x08C919A8: +-0x1000, 0..0x1000, a 0x2000 wrap, 1..0x4000, +-0x1800, or unclamped) and, when it
// differs from the measured one, takes a free slot from the pool whose head the word at 0x08D409C0 holds and fills
// it: owner key +0x10, kind +0x14, clamped value +0x16, measured value +0x18, the float step count*0x08CB6138 at
// +0x20 and 0x08CB613C / that at +0x24, then links it into the ring a0. A zero step count applies the value at once
// (0x08AE6920). v0 is the slot or 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AE6BCC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_min(s32 a, s32 b) { return a < b ? a : b; }

void func_08AE6BCC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 list = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 kind = ctx.gpr[6];
    const u32 mark = ctx.gpr[7];
    const u32 count = ctx.gpr[8];
    const u32 flag = ctx.gpr[9];
    call(rt, ctx, 0x08AE6E94u, {list, kind, kind, mark});
    const u32 measured = call(rt, ctx, 0x08AE69A0u, {first, kind});
    const u32 unclamped = flag != 0u ? measured + mark : mark;
    u32 limit = unclamped;
    switch (kind) {
    case 2u: case 3u: case 8u: case 12u:
        limit = static_cast<s32>(limit) < -0x1000 ? 0xFFFFF000u : static_cast<u32>(signed_min(static_cast<s32>(limit), 0x1000));
        break;
    case 4u: case 6u: case 7u:
        limit = static_cast<s32>(unclamped) >= 0 ? static_cast<u32>(signed_min(static_cast<s32>(limit), 0x1000)) : 0u;
        break;
    case 5u:
        limit = ((limit + 0x1000u) & 0x1FFFu) - 0x1000u;
        break;
    case 9u: case 10u:
        limit = static_cast<s32>(unclamped) > 0 ? static_cast<u32>(signed_min(static_cast<s32>(limit), 0x4000)) : 1u;
        break;
    case 11u:
        limit = static_cast<s32>(limit) < -0x1800 ? 0xFFFFE800u : static_cast<u32>(signed_min(static_cast<s32>(limit), 0x1800));
        break;
    default:
        break;
    }
    if (measured == limit) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (static_cast<s32>(count) <= 0) {
        call(rt, ctx, 0x08AE6920u, {first, kind, limit, measured});
        ctx.gpr[2] = 0u;
        return;
    }
    u32 slot = word(rt, 0x08D409C0u);
    if (static_cast<s32>(word(rt, slot + 8u)) < 0) slot = 0u;
    if (slot == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), 0x08C91908u, 0x2EAu, 0x08C91994u});
        }
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 next = word(rt, slot);
    const float scaled_count = static_cast<float>(static_cast<s32>(count)) * float_at(rt, 0x08CB6138u);
    put(rt, slot + 0x10u, first);
    const float step = float_at(rt, 0x08CB613Cu) / scaled_count;
    rt.memory().store16(slot + 0x14u, static_cast<std::uint16_t>(kind));
    rt.memory().store16(slot + 0x16u, static_cast<std::uint16_t>(limit));
    rt.memory().store16(slot + 0x18u, static_cast<std::uint16_t>(measured));
    put(rt, slot + 0x1Cu, 0u);
    put_float(rt, slot + 0x20u, scaled_count);
    put_float(rt, slot + 0x24u, step);
    if (next != slot) {
        const u32 link = word(rt, slot + 4u);
        put(rt, next + 4u, link);
        const u32 back = word(rt, slot + 4u);
        put(rt, slot + 4u, slot);
        put(rt, back, next);
        put(rt, slot, slot);
    }
    const u32 head = word(rt, list);
    put(rt, slot + 4u, list);
    put(rt, head + 4u, slot);
    const u32 back = word(rt, slot + 4u);
    put(rt, slot, head);
    put(rt, back, slot);
    ctx.gpr[2] = slot;
}

} // namespace
} // namespace big_08AE6BCC
} // namespace gt::game

GT_DECOMP(0x08AE6BCCu, gt::game::big_08AE6BCC::func_08AE6BCC, gt::ReturnKind::Word);
