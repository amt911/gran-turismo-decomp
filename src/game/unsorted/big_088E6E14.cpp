// 0x088E6E14 (a0 = this, a1 = a value): builds a record for the command writer stored at (*this)+0xAC, written from
// tools.disasm. The writer's entries (0x088EF430 / 0x088EF438 / 0x088EF440) are bare `jr ra` stubs in this build, so
// the record only matters through the arguments they receive; the reads of *this (+0xA8, +0x548, +0x54C, +0x550) and the
// locked lookup 0x088E6D90 (vtable slot 0x50 of *this, answering a 64-bit pair) are what the function really does.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088E6E14 {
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

// The sign word of a 32-bit value (the `sra 31` that widens it for the 64-bit entry argument).
u32 sign_word(u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 31); }

void func_088E6E14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 command = word(rt, word(rt, self) + 0xACu);
    GuestFrame frame(ctx, 0x10u);
    {
        const GuestResult pair = call_guest(rt, ctx, 0x088E6D90u, {self, 0xFFFFFFFFu}, {});
        ctx.gpr[2] = pair.v0;
        (void)call(rt, ctx, 0x088EF438u, {command, 0x50u, pair.v0, pair.v1});
    }
    const u32 manager = call(rt, ctx, 0x08B0979Cu);
    const u32 name = call(rt, ctx, 0x08B09974u, {manager});
    (void)call(rt, ctx, 0x088EF430u, {command, 3u, name});
    const u32 first = call(rt, ctx, 0x08B08A88u, {word(rt, word(rt, self) + 0xA8u)});
    (void)call(rt, ctx, 0x088EF438u, {command, 0x18u, first, 0u});
    const u32 second = call(rt, ctx, 0x08B08A70u, {word(rt, word(rt, self) + 0xA8u)});
    (void)call(rt, ctx, 0x088EF438u, {command, 5u, second, sign_word(second)});
    // The writer stubs are bare `jr ra`: they leave v0 / v1 as the preceding loads did, so each value the asm loads
    // into v0 / v1 is kept in the context before the stub is called (the function answers the last v0).
    ctx.gpr[2] = word(rt, word(rt, self) + 0x550u);
    const u32 third = ctx.gpr[2];
    ctx.gpr[3] = word(rt, self);
    (void)call(rt, ctx, 0x088EF438u, {command, 6u, third, sign_word(third)});
    const u32 object = word(rt, self);
    const u32 current = word(rt, object + 0x548u);
    // beql: a current index of -1 takes the branch and its delay slot clears the flag.
    u32 flag = 0u;
    ctx.gpr[2] = 0xFFFFFFFFu;
    ctx.gpr[3] = current;
    if (current != 0xFFFFFFFFu) {
        ctx.gpr[2] = word(rt, object + 0x54Cu);
        if (current == ctx.gpr[2]) flag = 1u;
    }
    (void)call(rt, ctx, 0x088EF438u, {command, 4u, flag, 0u});
    ctx.gpr[3] = word(rt, self);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x548u);
    const u32 fourth = ctx.gpr[2];
    (void)call(rt, ctx, 0x088EF438u, {command, 1u, fourth, sign_word(fourth)});
    const u32 fifth = call(rt, ctx, 0x08B08AA0u, {word(rt, word(rt, self) + 0xA8u)});
    (void)call(rt, ctx, 0x088EF430u, {command, 0x2Eu, fifth});
    ctx.gpr[3] = word(rt, self);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x54Cu);
    const u32 sixth = ctx.gpr[2];
    (void)call(rt, ctx, 0x088EF438u, {command, 2u, sixth, sign_word(sixth)});
    (void)call(rt, ctx, 0x088EF438u, {command, 0x17u, value, sign_word(value)});
    tail_call(ctx, 0x088EF440u, {command});
}

} // namespace
} // namespace big_088E6E14
} // namespace gt::game

GT_DECOMP(0x088E6E14u, gt::game::big_088E6E14::func_088E6E14, gt::ReturnKind::Word);
