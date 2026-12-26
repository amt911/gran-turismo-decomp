// New batch main-1591 (draft, unverified): twenty-six functions written as structured C by hand from tools.disasm.
// The three re-drafted 0x08AE1xxx writers keep the `lui` base v0 holds across their last call (the callee
// 0x08AE0F64 returns early when its count is <= 0, leaving v0 untouched), 0x08B01070 keeps its batch-18 shape, and
// each body keeps the asm's register value on every exit path and the delay-slot stores before the call or branch
// they belong to.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1591 {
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
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// The `lui` half a register holds for an absolute address whose low half goes in as a signed 16-bit immediate (the
// value the recompiler sees: 0x08CB22F8 -> 0x08CB0000, 0x08CFFAAC -> 0x08D00000).
constexpr u32 high_half(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

// 0x08B17848 (a0 = self, a1..a3 + t0/t1 to the setup): registers the object with 0x08B34888 (a0 = 0x08D61100), keeps
// self on the frame, sets the vtable 0x08D51100 at +0x24, the byte t1 & 0xFF at +0x28, the span a1 + a2 at +0x1C and
// a1 at +0x14 / +0x18, builds through 0x08B26B28 (self, a3, t0), asks 0x08B7B2E4 about self+0x2C (a zero answer goes to
// 0x08B25968(self)), unregisters 0x08B34B24(0x08D61100) and answers word(self+0x1C) - word(self+0x14).

// 0x0882D758 (a0 = self): base constructor 0x08A2A154, the vtable 0x08CBBBC0 at +0, a 0x10-byte block built by
// 0x08865D1C with 0x08A21F8C(block+8, 0x08CF6ED8) and 0x08835AA8(block+0xC), stored at +0x18; the guarded global at
// 0x08D75160 / 0x08D75168 (vtable 0x08CBE908) is registered once, and 0x08860050(word(self+0x18)) answers into +0x14.

// 0x0888A6AC / 0x0888A78C (a0 = out): a 0x120-byte block, vtable 0x08CC1A10 at +0, +4 = 0, 0x0888A600(block+8), three
// 0x50-byte records from +0x10 with their +0x40 / +0x44 / +0x48 zeroed, 0x08B1C2BC(block+0x100), +0x110..+0x11C zero,
// *out = block; the guarded global at 0x08D75E70 / 0x08D75E80 (vtable 0x08CC1B18) goes to out+4.
void make_block_120(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x120u});
    put(rt, block, 0x08CC1A10u);
    put(rt, block + 4u, 0u);
    call(rt, ctx, 0x0888A600u, {block + 8u});
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 record = block + 0x10u + i * 0x50u;
        put(rt, record + 0x40u, 0u);
        put(rt, record + 0x44u, 0u);
        put(rt, record + 0x48u, 0u);
    }
    call(rt, ctx, 0x08B1C2BCu, {block + 0x100u});
    put(rt, block + 0x110u, 0u);
    put(rt, block + 0x114u, 0u);
    put(rt, block + 0x118u, 0u);
    put(rt, block + 0x11Cu, 0u);
    put(rt, out, block);
    u32 answer = high_half(0x08D75E80u);
    if (signed_byte(rt, 0x08D75E70u) == 0) {
        answer = call(rt, ctx, 0x08B6441Cu, {0x08D75E70u});
        if (answer != 0u) {
            put(rt, 0x08D75E80u, 0x08CC1B18u);
            answer = call(rt, ctx, 0x08B64494u, {0x08D75E70u});
        }
    }
    put(rt, out + 4u, 0x08D75E80u);
    ctx.gpr[2] = answer;
}
// 0x089EFC90 (a0 = self): base constructor 0x089E20D0, vtable 0x08CBF080 at +0 and 0x08CBF2BC at +0x38, 2.0f at +0x234,
// 1 at +0x22C, the guarded object 0x08D74FDC at +0x238 / +0x23C, 0 at +0x230, two 0x089E4C14 members at +0x240 / +0x244
// (both with 0x08CF6ED8), floats 1.0f / -1.0f / 1.0f at +0x254 / +0x258 / +0x24C, zeros through +0x25C, three zero bytes,
// a 0x100-step delay spin, then +0x264 / +0xA68 / +0xE68 / +0xE6C zeroed; v0 is -1 at exit (the spin's last delay).

// 0x08BE0DD8 (a0 = self): the base destructor: vtable 0x08CC6888, then the holder at +0x2C (use count +4, weak count
// +8; its virtuals +8 / +0xC run when each count reaches zero), then the holder at +0x24 (only its +8 count and virtual
// +0xC), and the vtable becomes 0x08CC3000.

// 0x08AA6824 (a0 = self): base constructor 0x08A71E28; the list head at +0x14 / +0x10 points at self+8, +8 / +0xC /
// +0x18 zero, +0x1C / +0x20 / +0x24 zero, then a 4-word block from 0x08A5BC20(0, 4) is stored at +0x1C and also at +0x20
// / +0x24 and 0x08C30E0C(block, 0, &0x08D74FDC, &byte) runs; unless the 0x08C30E0C answer is the 0x08D74FD0 sentinel,
// 0x08B60804(word-4, -1) and (when it is not positive) 0x08B8542C(word-0xC) follow. +0x28 = 0xC and v0 = word(self+0x1C),
// which also lands at +0x20.

// 0x08B01070 (a0 = self, a1 = container): walks the container's 84-byte records from the signed half at self+4, each
// record's signed half at +0x52 (negative = none) naming the next, and 0x08B014BC(container, record, 84 * next, next)
// rewriting it. Running out sets self+4 = -1 and v0 = -1; an index below zero answers that index and writes nothing.

// 0x088F9888 (a0 = self, a1 = value): vtable 0x08CC3F08 at +0, +4 = 0, a 0x18-byte block (vtable 0x08CC3FD8 +0, 0x08CC4004
// +4, zeros through +0x14) at +8; the guarded global 0x08D76140 / 0x08D7614C (vtable 0x08CC4090) goes to word(self+8)+4
// and `value` to word(self+8)+0x10. v0 = word(self+8).

} // namespace
} // namespace new_batch_main_1591
} // namespace gt::game

#define NEW1591(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1591::name, gt::ReturnKind::kind)
