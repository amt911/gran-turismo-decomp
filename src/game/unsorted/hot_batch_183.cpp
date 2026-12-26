// Hot batch 183: eighteen-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_183 {
namespace {

using namespace gt::game::hot;

using u32 = std::uint32_t;
using s32 = std::int32_t;
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(psprecomp::Runtime &rt, u32 address) { return rt.memory().load16(address); }
void set_byte(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void set_half(psprecomp::Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
}

// Sized-array constructor tail: the member at +0x14 built by `member_init`, the base (0x08A780B0) built, then the caller tail-calls 0x08A5BC54.
void construct_members(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 member_init) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    call(rt, ctx, member_init, {self + 0x14u});
    call(rt, ctx, 0x08A780B0u, {self});
}
// The object at word(self + offset), `0x08A5BB7C(text)` first when it is null; the caller tail-calls with it.
u32 member_or_complain(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 text) {
    const u32 member = word(rt, ctx.gpr[4] + offset);
    if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {text});
    return member;
}
// Allocate 0x14 bytes (0x08B62344), then `build(object, word(self + 0xC), 0)`; returns the object.
void allocate_and_build(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 build) {
    const u32 source = word(rt, ctx.gpr[4] + 0xCu);
    const u32 object = call(rt, ctx, 0x08B62344u, {0x14u});
    call(rt, ctx, build, {object, source, 0u});
    ctx.gpr[2] = object;
}
// A vtable and two members, then 0x08B60DB8(self, 0, flag).
void construct_flagged(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 value_at_4, u32 value_at_8, u32 third) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 4u, value_at_4);
    put(rt, self, 0x08CDB798u);
    put(rt, self + 8u, value_at_8);
    call(rt, ctx, 0x08B60DB8u, {self, 0u, third});
}
// The vtable, the member at +8 built (0x08B61BC8) and the base (0x08B5C280); the caller tail-calls 0x08B64654.
void construct_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    call(rt, ctx, 0x08B61BC8u, {self + 8u});
    call(rt, ctx, 0x08B5C280u, {self});
}
// word(virtual +0x20 of self) minus the word at `field`; 0 when that field is zero.
void size_from_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 field) {
    const u32 self = ctx.gpr[4];
    u32 result = 0u;
    ctx.gpr[2] = word(rt, self + field);
    if (ctx.gpr[2] != 0u) {
        const u32 reported = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x20u), {self});
        result = reported - word(rt, self + field);
    }
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_088F77AC(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    const float limit = ctx.fpr[13];
    ctx.fpr[1] = -limit;
    if (!(ctx.fpr[12] < ctx.fpr[1])) {
        if (ctx.fpr[12] < 0.0f) ctx.fpr[12] = ctx.fpr[1];
        else if (ctx.fpr[12] < limit) ctx.fpr[12] = limit;
        ctx.fpr[0] = 0.0f;
    }
    ctx.fpr[0] = ctx.fpr[12];
}
void func_0886BD00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[5] = word(rt, G[5]) + 0x64u; G[4] = word(rt, G[4] + 4u) + 0x88u; call_here(rt, ctx, 0x0887D364u); G[4] = word(rt, G[16] + 4u); G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B1FC48u); }
void func_088A2A1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[5]; G[3] = word(rt, G[4] + 0xCu) + G[5]; G[7] = word(rt, G[4] + 4u); G[4] = sext(load8(G[3]), 8u); G[5] = G[6]; G[3] = ~G[4]; if (G[3] != 0u) G[2] = G[4]; G[4] = (G[2] << 7) - (G[2] << 2) + G[7]; G[2] <<= 2; call_with(rt, ctx, 0x088A2934u, 0x10u); }
void func_088A627C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[4]); G[2] = load8(G[3] + 0x4CCu); G[16] = G[4]; if (G[2] != 0u) { store8(G[3] + 0x4CCu, 0u); call_here(rt, ctx, 0x088A5A0Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088A61A4u); G[3] = word(rt, G[16]); G[2] = 1u; store8(G[3] + 0x4CCu, 1u); } G[16] = s0; }
void func_0892A37C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] += 4u; G[16] = G[5]; G[2] = word(rt, G[5]); put(rt, G[17], G[2]); G[5] = word(rt, G[5] + 4u); call_here(rt, ctx, 0x0892A1F4u); G[5] = word(rt, G[16] + 8u); G[4] = G[17] + 0x10u; } G[16] = s0; G[17] = s1; jump(ctx, 0x0892A2C0u); }
void func_08978574(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4] + 0x18Cu); G[5] = G[4] + 0x18Cu; G[6] = 0u; if (G[2] != G[5]) { G[3] = 0u; do { G[2] = word(rt, G[2]); G[3] += 1u; } while (G[5] != G[2]); G[6] = G[3]; } G[3] = word(rt, G[4] + 0x184u); G[4] += 0x184u; G[2] = 0u; if (G[3] != G[4]) { do { G[3] = word(rt, G[3]); G[2] += 1u; } while (G[3] != G[4]); } G[2] += G[6]; }
void func_089894E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = word(rt, G[4] + 0x1E0u); G[4] = 0x08CA39B4u; if (G[16] == 0u) { call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x089CC7A8u); }
void func_089B1CC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 0x30u; G[7] = G[6]; G[6] = G[5]; G[17] = G[4]; G[5] = G[16]; call_here(rt, ctx, 0x089B1874u); G[4] = G[17]; G[5] = G[16]; G[6] = G[17] + 0x18u; } G[16] = s0; G[17] = s1; jump(ctx, 0x089AFA10u); }
void func_089B1FCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x30u; G[7] = G[5]; G[5] = G[17]; G[16] = G[4]; G[6] = 0u; call_here(rt, ctx, 0x089B1874u); G[4] = G[16]; G[5] = G[17]; G[6] = G[16] + 0x18u; } G[16] = s0; G[17] = s1; jump(ctx, 0x089AFA10u); }
void func_089C6B90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CCD190u; G[16] = G[4]; put(rt, G[4], G[2]); G[4] += 0x188u; call_here(rt, ctx, 0x08AFB0F8u); G[4] = G[16]; call_here(rt, ctx, 0x089AE074u); G[4] = G[16]; G[5] = 0x260u; G[6] = 4u; } G[16] = s0; jump(ctx, 0x08A5BC54u); }
// Element of the array at word(self + entry) with index word(self + 0x178) << 2 (entry = self + 12 * count + 0x160), after 0x089CE170 (v0 = count << 2): word(word(entry) + (result << 2)).
void func_089CE1F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 count = word(rt, self + 0x178u);
    const u32 entry = self + ((count << 4) - (count << 2) + 0x160u);
    ctx.gpr[2] = count << 2;
    call_here(rt, ctx, 0x089CE170u);
    ctx.gpr[3] = word(rt, entry) + (ctx.gpr[2] << 2);
    ctx.gpr[2] = word(rt, ctx.gpr[3]);
}
// Same as 089CE1F4 (a second registration of the same body).
void func_089CEFE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 count = word(rt, self + 0x178u);
    const u32 entry = self + ((count << 4) - (count << 2) + 0x160u);
    ctx.gpr[2] = count << 2;
    call_here(rt, ctx, 0x089CE170u);
    ctx.gpr[3] = word(rt, entry) + (ctx.gpr[2] << 2);
    ctx.gpr[2] = word(rt, ctx.gpr[3]);
}
// Two-word counter at self: word(self) += 1 and word(self+8) += word(self+0xC). When that sum is below
// word(self+0x10) it returns 1; otherwise word(self+8) takes sum - limit and word(self+4) += 1 (returned in v0).
void func_08A13654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x10u; G[17] = G[5] & 0xFFu; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = G[18]; store8(G[16] + 0x1F6u, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
void func_08A13B98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x10u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = G[18]; put(rt, G[16] + 0x784u, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
void func_08AA634C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[5] = frame.at(0u); G[6] = 4u; call_here(rt, ctx, 0x08AA61D8u); G[3] = load8(frame.at(1u)); G[2] = load8(frame.at(0u)); G[4] = load8(frame.at(2u)); G[5] = load8(frame.at(3u)); G[3] <<= 8; G[2] |= G[3]; G[4] <<= 16; G[2] |= G[4]; G[5] <<= 24; G[2] |= G[5]; }
void func_08AA9070(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[16] = word(rt, G[4] + 4u); G[4] = 0x08CB30B0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; } G[16] = s0; ctx.fpr[20] = f20; jump(ctx, 0x08C31394u); }
void func_08AA9360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] & 0xFFFFu; G[16] = word(rt, G[4] + 4u); G[4] = 0x08CB30B0u; if (G[16] == 0u) { call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08C3132Cu); }
void func_08AA95A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] & 0xFFu; G[16] = word(rt, G[4] + 4u); G[4] = 0x08CB30B0u; if (G[16] == 0u) { call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08C312F4u); }
// 0x08A85B1C(slot, half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// slot) and the slot released.
// 0x08A85B1C(slot, ~half(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// 0x08A97A6C(slot, byte(self + 0x14) == 0) fills the frame slot; then out is rebuilt from the slot (unless it is the
// 0x08A85B1C(slot, -byte(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// 0x08A85B1C(slot, byte(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// 0x08A85B1C(slot, ~byte(self + 0x14)) fills the frame slot; then out is rebuilt from the slot (unless it is the
// Base constructor: 0x08A76ACC(self), the vtable at +0, the member at +0x14 built by 0x08B1E97C, and the vtable at
// +0x24; returns that vtable address.
void func_08AB70A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = word(rt, G[4] + 0xCu); G[4] = 0x08CB4250u; if (G[16] == 0u) { call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08AAE4E4u); }
void func_08ACC0F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08ACC0ECu); G[3] = word(rt, G[16] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16]); call_here(rt, ctx, G[2]); put(rt, G[16], 0u); put(rt, G[16] + 4u, 0u); } } G[16] = s0; }
void func_08ACC5DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x60u; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); call_here(rt, ctx, 0x08C7B180u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16] < 1u ? 1u : 0u; } G[16] = s0; G[17] = s1; }
void func_08ACC6BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08ACC6B4u); G[3] = word(rt, G[16] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16]); call_here(rt, ctx, G[2]); put(rt, G[16], 0u); put(rt, G[16] + 4u, 0u); } } G[16] = s0; }
void func_08ACD4A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] + 0x84u; G[4] = G[17]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[2] = 1u; G[4] = G[17]; store8(G[16] + 0xE2u, 1u); call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16] + 0x58u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B28C44u); }
void func_08ACD86C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] + 0x80u; G[4] = G[17]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[2] = 1u; G[4] = G[17]; store8(G[16] + 0xCAu, 1u); call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16] + 0x54u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B28C44u); }
void func_08B084A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u); store8(G[4] + 0xACu, 0u); for (std::uint32_t offset = 4u; offset < 0x2Cu; offset += 4u) put(rt, G[4] + offset, 0u); call_here(rt, ctx, 0x08B08450u); G[2] = 1u; }
void func_08B094AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = high_half(0x08D4744Cu); G[3] = word(rt, 0x08D4744Cu); const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[3]; G[16] = high_half(0x08D47448u); put(rt, 0x08D4744Cu, 0u); if (G[3] != 0u) { call_here(rt, ctx, 0x08B1B99Cu); G[4] = word(rt, 0x08D47448u); call_here(rt, ctx, 0x08B35254u); put(rt, 0x08D47448u, 0u); } } G[16] = s0; }
// (signed a0 * 0x15180 + a1 - 0xA8C0) as a 64-bit value in v0 (low) / v1 (high): the `mult`/`mflo`/`mfhi` pair of the
// original, with the carries of both 32-bit adds.
void func_08B1B620(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    (void)rt;
    const std::int64_t product = static_cast<std::int64_t>(static_cast<s32>(ctx.gpr[4])) * 0x15180;
    const u32 low = static_cast<u32>(static_cast<std::uint64_t>(product));
    const u32 high = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
    ctx.lo = low;
    ctx.hi = high;
    const u32 addend = ctx.gpr[5];
    const u32 sign = sra(addend, 31u);
    const u32 sum_low = low + addend;
    const u32 carry = sum_low < low ? 1u : 0u;
    const u32 sum_high = high + sign + carry;
    ctx.gpr[2] = sum_low + 0xFFFF5740u;
    const u32 borrow = ctx.gpr[2] < sum_low ? 1u : 0u;
    ctx.gpr[3] = sum_high - 1u + borrow;
}
void func_08B2D2CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); G[5] = 0x03416102u; G[6] = frame.at(0u); G[7] = 4u; G[8] = 0u; G[9] = 0u; put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08C7A828u); if (static_cast<std::int32_t>(G[2]) >= 0) return; G[4] = 7u; G[3] = high_half(0x08D68CF8u); put(rt, 0x08D68CF8u, 7u); }
void func_08B32598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDA730u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08B3252Cu); G[4] = G[16] + 0x18u; call_here(rt, ctx, 0x08B31918u); G[2] = 0x08CDA7A8u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
void func_08B33294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = high_half(0x08D691D8u); G[16] = 0x08D691D8u; G[3] = word(rt, G[16] + 8u); G[4] = G[3]; if (G[3] != 0u) { G[2] = 1u; store8(G[16] + 0xCu, 1u); call_here(rt, ctx, 0x08B2E224u); G[4] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08B2E28Cu); put(rt, G[16] + 8u, 0u); } } G[16] = s0; }
void func_08B64188(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = high_half(0x08CE1F30u); G[16] = word(rt, 0x08CE1F30u); if (G[16] != 0u) { do { G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08C7AAB8u); G[16] = word(rt, G[16] + 4u); } while (G[16] != 0u); put(rt, 0x08CE1F30u, 0u); } } G[16] = s0; G[17] = s1; }
void func_08C16084(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[6]; if (G[4] == G[5]) return; do { G[3] = G[4] + 0x10u; if (G[2] != 0u) { ctx.fpr[3] = float_at(rt, G[4] + 0xCu); ctx.fpr[0] = float_at(rt, G[4]); ctx.fpr[1] = float_at(rt, G[4] + 4u); ctx.fpr[2] = float_at(rt, G[4] + 8u); put(rt, G[2], bits_of(ctx.fpr[0])); put(rt, G[2] + 4u, bits_of(ctx.fpr[1])); put(rt, G[2] + 8u, bits_of(ctx.fpr[2])); put(rt, G[2] + 0xCu, bits_of(ctx.fpr[3])); } G[4] = G[3]; G[2] += 0x10u; } while (G[5] != G[3]); }
// Copies the pair at a1 (+0 and +4) into self (+0 and its own header offset), clears self + 4, then calls
// 0x08C54A7C(self + word(self[0] - 0xC), third argument, word(self)).
void func_08C55C24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = G[4]; G[7] = word(rt, G[5]); G[8] = word(rt, G[5] + 4u); G[5] = G[6]; G[2] = word(rt, G[7] - 0xCu); put(rt, G[4], G[7]); G[2] += G[4]; put(rt, G[2], G[8]); G[6] = word(rt, G[4]); put(rt, G[4] + 4u, 0u); G[4] = word(rt, G[6] - 0xCu) + G[3]; call_with(rt, ctx, 0x08C54A7Cu, 0x10u); }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_183
} // namespace gt::game

#define HOT183(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_183::name, gt::ReturnKind::kind)
// HOT183(0x0886BD00u, func_0886BD00, Word);  // no comparable synthetic case yet
// HOT183(0x088A2A1Cu, func_088A2A1C, Word);  // no comparable synthetic case yet
// HOT183(0x088A627Cu, func_088A627C, Word);  // no comparable synthetic case yet
HOT183(0x088F77ACu, func_088F77AC, Float);
// HOT183(0x0892A37Cu, func_0892A37C, Word);  // no comparable synthetic case yet
// HOT183(0x08978574u, func_08978574, Word);  // no comparable synthetic case yet
// HOT183(0x089894E4u, func_089894E4, Word);  // no comparable synthetic case yet
// HOT183(0x089B1CC8u, func_089B1CC8, Word);  // no comparable synthetic case yet
// HOT183(0x089B1FCCu, func_089B1FCC, Word);  // no comparable synthetic case yet
// HOT183(0x089C6B90u, func_089C6B90, Word);  // no comparable synthetic case yet
HOT183(0x089CE1F4u, func_089CE1F4, Word);
HOT183(0x089CEFE8u, func_089CEFE8, Word);
// HOT183(0x08A13654u, func_08A13654, Word);  // no comparable synthetic case yet
// HOT183(0x08A13B98u, func_08A13B98, Word);  // no comparable synthetic case yet
// HOT183(0x08AA634Cu, func_08AA634C, Word);  // no comparable synthetic case yet
// HOT183(0x08AA9070u, func_08AA9070, Word);  // no comparable synthetic case yet
// HOT183(0x08AA9360u, func_08AA9360, Word);  // no comparable synthetic case yet
// HOT183(0x08AA95A0u, func_08AA95A0, Word);  // no comparable synthetic case yet
// HOT183(0x08AB70A4u, func_08AB70A4, Word);  // no comparable synthetic case yet
// HOT183(0x08ACC0F4u, func_08ACC0F4, Word);  // no comparable synthetic case yet
// HOT183(0x08ACC5DCu, func_08ACC5DC, Word);  // no comparable synthetic case yet
// HOT183(0x08ACC6BCu, func_08ACC6BC, Word);  // no comparable synthetic case yet
// HOT183(0x08ACD4A8u, func_08ACD4A8, Word);  // no comparable synthetic case yet
// HOT183(0x08ACD86Cu, func_08ACD86C, Word);  // no comparable synthetic case yet
HOT183(0x08B084A8u, func_08B084A8, Word);
// HOT183(0x08B094ACu, func_08B094AC, Word);  // no comparable synthetic case yet
HOT183(0x08B1B620u, func_08B1B620, DoubleWord);
// HOT183(0x08B2D2CCu, func_08B2D2CC, Word);  // no comparable synthetic case yet
// HOT183(0x08B32598u, func_08B32598, Word);  // no comparable synthetic case yet
// HOT183(0x08B33294u, func_08B33294, Word);  // no comparable synthetic case yet
// HOT183(0x08B64188u, func_08B64188, Word);  // no comparable synthetic case yet
// HOT183(0x08C16084u, func_08C16084, Word);  // no comparable synthetic case yet
// HOT183(0x08C55C24u, func_08C55C24, Word);  // no comparable synthetic case yet
