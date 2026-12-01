// Hot batch 207: forty-two-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_207 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
// `ins value, source, position, 1`: the bit at `position` replaced by source's lowest bit.
constexpr std::uint32_t ins(std::uint32_t value, std::uint32_t source, unsigned position) {
    return (value & ~(1u << position)) | ((source & 1u) << position);
}
// The `lui` half of an address whose `lo` is added as a signed 16-bit immediate.
constexpr std::uint32_t high_half(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
std::int32_t trunc_w_s(float value) {
    if (!(value >= -2147483648.0f && value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<std::int32_t>(value);
}
// `div`: lo the quotient, hi the remainder, both toward zero; INT_MIN / -1 gives INT_MIN and 0 (no host trap), and a
// zero divisor leaves hi = the dividend and lo = -1 (dividend >= 0) or 1, as Allegrex does.
void divide(psprecomp::AllegrexContext &ctx, std::uint32_t dividend, std::uint32_t divisor) {
    const auto a = static_cast<std::int32_t>(dividend);
    const auto b = static_cast<std::int32_t>(divisor);
    if (b == 0) { ctx.lo = a >= 0 ? 0xFFFFFFFFu : 1u; ctx.hi = dividend; return; }
    if (b == -1) { ctx.lo = static_cast<std::uint32_t>(0u - dividend); ctx.hi = 0u; return; }
    ctx.lo = static_cast<std::uint32_t>(a / b);
    ctx.hi = static_cast<std::uint32_t>(a % b);
}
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

using u32 = std::uint32_t;
using s32 = std::int32_t;
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// A `lw v0, slot(vtable); jalr v0` call: v0 holds the target when the callee starts.
u32 call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = target;
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// Calls `convert` with the registers as they stand; its answer is turned into a temporary string at frame + 4 (0x08B85EB8 with the
// scratch byte at frame + 1), copied into the one at frame + 8 (0x08A6D2D4), assigned to a0 unless a0 is that one (0x08A5BAD8),
// and both temporaries are released (0x08A5B9EC, then the string representation unless it is the shared empty one at 0x08D74FD0,
// where 0x08B60804 drops a reference and 0x08B8542C frees it at zero).
void convert_and_assign_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 convert) {
    const u32 destination = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 temp = frame.at(8u);
    call_here(rt, ctx, convert);
    const u32 text = frame.at(4u);
    call_args(rt, ctx, 0x08B85EB8u, {text, ctx.gpr[2], frame.at(1u)});
    call_args(rt, ctx, 0x08A6D2D4u, {temp, text});
    ctx.gpr[4] = destination;
    if (destination != temp) call_args(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temp)});
    call_args(rt, ctx, 0x08A5B9ECu, {temp});
    const u32 data = word(rt, text);
    const u32 representation = data - 0xCu;
    ctx.gpr[2] = 0x08D74FD0u;
    if (representation != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(call_args(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_args(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
    }
}
// Destructor body of an object that shares a counted object at `offset`: the vtable becomes `first`, the use count (+4) drops,
// at zero its virtual +8 runs and the weak count (+8) drops, at zero its virtual `offset` runs; the vtable then becomes `last`.
void release_shared_member(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 offset, u32 first, u32 last) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 shared = word(rt, self + offset);
    put(rt, self, first);
    if (shared != 0u) {
        const u32 uses = word(rt, shared + 4u);
        put(rt, shared + 4u, uses - 1u);
        if (uses == 1u) {
            call_virtual(rt, ctx, word(rt, word(rt, shared) + 8u), {shared});
            const u32 weak = word(rt, shared + 8u);
            put(rt, shared + 8u, weak - 1u);
            if (weak == 1u) call_virtual(rt, ctx, word(rt, word(rt, shared) + offset), {shared});
        }
    }
    ctx.gpr[2] = last;
    put(rt, self, last);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_0883BAA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x089311CCu);
}
void func_08A26340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[5] = 0x08CAB280u; G[16] = frame.at(4u); G[6] = frame.at(1u); G[18] = frame.at(8u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088B276C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = 0x08D70000u; G[2] = 0x08D75F5Cu; G[16] = word(rt, G[2] + 4u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; while (G[16] != G[5]) { G[4] = word(rt, G[2] - 4u); G[16] = G[2] - 4u; call_here(rt, ctx, 0x08BB1534u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; } G[16] = 0x08D75F5Cu; G[6] = word(rt, G[16] + 4u); G[4] = G[16]; call_here(rt, ctx, 0x08BB1324u); G[4] = word(rt, 0x08D75F5Cu); G[5] = word(rt, G[16] + 4u); G[2] = 0x08D75F68u; G[6] = frame.at(0u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 0x10u, 0u); put(rt, G[16] + 0x1Cu, 0u); put(rt, G[16] + 0x20u, 0u); put(rt, G[16] + 0x24u, 0u); put(rt, G[16] + 0x14u, 0u); call_here(rt, ctx, 0x08BB1304u); G[4] = word(rt, 0x08D75F5Cu); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); } G[16] = s0; G[17] = s1; }
void func_08BAD614(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_shared_member(rt, ctx, 0xCu, 0x08CC2530u, 0x08CC2548u);
}
void func_08C5A7B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = G[6]; G[17] = G[4]; call_here(rt, ctx, 0x08B6475Cu); G[2] = 0x08CDBA68u; put(rt, G[17], G[2]); G[5] = 0x08CB57E4u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[17] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A281F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD5A8u);
}
void func_08A2829C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD820u);
}
void func_08A28344(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD864u);
}
void func_08A283EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD8A8u);
}
void func_08A28494(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD8ECu);
}
void func_08A2853C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD930u);
}
void func_08A285E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD974u);
}
void func_08A28734(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABD9FCu);
}
void func_08A287DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDA40u);
}
void func_08A2899C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDAD4u);
}
void func_08A28A44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDB18u);
}
void func_08A28AEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDB5Cu);
}
void func_08A28B94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDBA0u);
}
void func_08A28C3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDBE4u);
}
void func_08A28EC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDCF8u);
}
void func_08A28F68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDD54u);
}
void func_08A29010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    convert_and_assign_string(rt, ctx, 0x08ABDDB0u);
}
void func_08BB0360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC2FA8u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x14u); put(rt, G[4], G[2]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x14u); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[2] = 0x08CBF488u; put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; }
void func_08BB04B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC2F90u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x14u); put(rt, G[4], G[2]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x14u); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[2] = 0x08CBF488u; put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; }
void func_08BC0554(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC51D0u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x8u); put(rt, G[4], G[2]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x8u); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[2] = 0x08CC2548u; put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; }
void func_08BC06A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC4388u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x8u); put(rt, G[4], G[2]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x8u); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[2] = 0x08CC2548u; put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; }
void func_08BC7138(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC52B8u; G[17] = G[4]; G[16] = word(rt, G[4] + 0x14u); put(rt, G[4], G[2]); if (G[16] != 0u) { G[3] = G[16] + 4u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = G[16] + 8u; G[4] = word(rt, G[3]); G[2] = G[4] - 1u; put(rt, G[3], G[2]); G[2] = 1u; if (G[4] == G[2]) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x14u); G[4] = G[16]; call_here(rt, ctx, G[2]); } } } G[2] = 0x08CBF488u; put(rt, G[17], G[2]); } G[16] = s0; G[17] = s1; }
void func_08BC77F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    release_shared_member(rt, ctx, 0x14u, 0x08CC5258u, 0x08CBF488u);
}
void func_08A27808(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[5] = 0x08CAB500u; G[16] = frame.at(4u); G[6] = frame.at(1u); G[18] = frame.at(8u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A3119C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[5] = 0x08C8E67Cu; G[16] = frame.at(4u); G[6] = frame.at(1u); G[18] = frame.at(8u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A6B640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[5] = 0x08C8EDC4u; G[16] = frame.at(4u); G[6] = frame.at(1u); G[18] = frame.at(8u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08A6B5E0u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A89E08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[5] = 0x08C8F614u; G[16] = frame.at(4u); G[6] = frame.at(1u); G[18] = frame.at(8u); G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x08A89DA8u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088B4E94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = 0x08D70000u; G[2] = 0x08D75F5Cu; G[16] = word(rt, G[2] + 4u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; while (G[16] != G[5]) { G[4] = word(rt, G[2] - 4u); G[16] = G[2] - 4u; call_here(rt, ctx, 0x08BB1534u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; } G[16] = 0x08D75F5Cu; G[6] = word(rt, G[16] + 4u); G[4] = G[16]; call_here(rt, ctx, 0x08BB1324u); G[4] = word(rt, 0x08D75F5Cu); G[5] = word(rt, G[16] + 4u); G[2] = 0x08D75F68u; G[6] = frame.at(0u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 0x10u, 0u); put(rt, G[16] + 0x1Cu, 0u); put(rt, G[16] + 0x20u, 0u); put(rt, G[16] + 0x24u, 0u); put(rt, G[16] + 0x14u, 0u); call_here(rt, ctx, 0x08BB1304u); G[4] = word(rt, 0x08D75F5Cu); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); } G[16] = s0; G[17] = s1; }
void func_088C3548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = 0x08D70000u; G[2] = 0x08D75F5Cu; G[16] = word(rt, G[2] + 4u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; while (G[16] != G[5]) { G[4] = word(rt, G[2] - 4u); G[16] = G[2] - 4u; call_here(rt, ctx, 0x08BB1534u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; } G[16] = 0x08D75F5Cu; G[6] = word(rt, G[16] + 4u); G[4] = G[16]; call_here(rt, ctx, 0x08BB1324u); G[4] = word(rt, 0x08D75F5Cu); G[5] = word(rt, G[16] + 4u); G[2] = 0x08D75F68u; G[6] = frame.at(0u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 0x10u, 0u); put(rt, G[16] + 0x1Cu, 0u); put(rt, G[16] + 0x20u, 0u); put(rt, G[16] + 0x24u, 0u); put(rt, G[16] + 0x14u, 0u); call_here(rt, ctx, 0x08BB1304u); G[4] = word(rt, 0x08D75F5Cu); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); } G[16] = s0; G[17] = s1; }
void func_088C4868(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = 0x08D70000u; G[2] = 0x08D75F5Cu; G[16] = word(rt, G[2] + 4u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; while (G[16] != G[5]) { G[4] = word(rt, G[2] - 4u); G[16] = G[2] - 4u; call_here(rt, ctx, 0x08BB1534u); G[5] = word(rt, 0x08D75F5Cu); G[2] = G[16]; } G[16] = 0x08D75F5Cu; G[6] = word(rt, G[16] + 4u); G[4] = G[16]; call_here(rt, ctx, 0x08BB1324u); G[4] = word(rt, 0x08D75F5Cu); G[5] = word(rt, G[16] + 4u); G[2] = 0x08D75F68u; G[6] = frame.at(0u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 0x10u, 0u); put(rt, G[16] + 0x1Cu, 0u); put(rt, G[16] + 0x20u, 0u); put(rt, G[16] + 0x24u, 0u); put(rt, G[16] + 0x14u, 0u); call_here(rt, ctx, 0x08BB1304u); G[4] = word(rt, 0x08D75F5Cu); if (G[4] != 0u) call_here(rt, ctx, 0x08B35254u); } G[16] = s0; G[17] = s1; }
void func_08C5A86C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = G[6]; G[17] = G[4]; call_here(rt, ctx, 0x08B6475Cu); G[2] = 0x08CDBA68u; put(rt, G[17], G[2]); G[5] = 0x08CB57E4u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[17] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C5E120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = G[6]; G[17] = G[4]; call_here(rt, ctx, 0x08C5E0C8u); G[2] = 0x08CDBA48u; put(rt, G[17], G[2]); G[5] = 0x08CB57E4u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[17] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C5E1DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = G[6]; G[17] = G[4]; call_here(rt, ctx, 0x08C5E0C8u); G[2] = 0x08CDBA48u; put(rt, G[17], G[2]); G[5] = 0x08CB57E4u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); G[5] = 0x08CB0000u; if (G[2] != 0u) { G[5] = 0x08CB57E8u; G[4] = G[16]; call_here(rt, ctx, 0x08B35FD8u); if (G[2] != 0u) { G[18] = G[17] + 8u; G[4] = G[18]; call_here(rt, ctx, 0x08B61BC8u); G[4] = G[18]; G[5] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x08B61B90u); } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A3FAD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08A3F684u); G[4] = G[18]; call_here(rt, ctx, 0x08A3F848u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADA84u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADA5Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x14u; G[5] = G[17] + 0x1Cu; call_here(rt, ctx, 0x08B2171Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B92DB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[16] = G[5] - G[4]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 3); G[2] = static_cast<std::int32_t>(G[2]) < 2 ? 1u : 0u; G[20] = G[4]; G[18] = G[5]; if (G[2] == 0u) { G[19] = G[16] - 8u; G[17] = G[5] - 4u; do { G[2] = word(rt, G[17]); ctx.fpr[0] = float_at(rt, G[17] - 4u); G[3] = word(rt, G[20]); put(rt, frame.at(4u), G[2]); G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[19]) >> 3); G[18] -= 8u; put_float(rt, frame.at(0u), ctx.fpr[0]); G[6] = G[16]; G[4] = G[20]; G[2] = word(rt, G[20] + 4u); G[5] = 0u; put(rt, G[18], G[3]); G[7] = frame.at(0u); G[16] = static_cast<std::int32_t>(G[16]) < 2 ? 1u : 0u; put(rt, G[18] + 4u, G[2]); call_here(rt, ctx, 0x08B92850u); G[17] -= 8u; G[19] -= 8u; } while (G[16] == 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08BE9B60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[17] = G[5]; if (G[5] != 0u) { G[2] = 0x08D70000u; G[20] = 0x08D74FD0u; do { G[5] = word(rt, G[17] + 0xCu); G[4] = G[19]; call_here(rt, ctx, 0x08BE9B60u); G[2] = word(rt, G[17] + 0x10u); G[5] = 0xFFFFFFFFu; G[18] = word(rt, G[17] + 8u); G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[16] != G[20]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[17]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[17] = G[18]; } while (G[18] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08C32494(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = G[5]; G[5] = frame.at(0u); G[16] = G[6]; G[19] = frame.at(8u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31BE0u); G[17] = word(rt, G[16]); G[4] = G[18]; if (G[17] == 0u) { G[5] = load8(frame.at(0u)); G[4] = G[19]; call_here(rt, ctx, 0x08C314D8u); G[4] = G[16]; if (G[16] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[5] = load8(frame.at(0u)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C314D8u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C700E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 4u); G[2] = word(rt, G[3]); G[4] = word(rt, G[2] - 0xCu); G[3] += G[4]; G[2] = word(rt, G[3] + 0xCu) & 0x2000u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B62318u); if (G[2] == 0u) { G[2] = word(rt, G[16] + 4u); G[3] = word(rt, G[2]); G[4] = word(rt, G[3] - 0xCu); G[2] += G[4]; G[3] = word(rt, G[2] + 0x78u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); G[3] = 0xFFFFFFFFu; if (G[2] == G[3]) { G[4] = word(rt, G[16] + 4u); G[2] = word(rt, G[4]); G[3] = word(rt, G[2] - 0xCu); G[4] += G[3]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 1u; tail = true; } } } } } G[16] = s0; if (tail) jump(ctx, 0x08C54CFCu); }
void func_08C301B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[17] = G[5]; if (G[5] != 0u) { G[2] = 0x08D70000u; G[20] = 0x08D74FD0u; do { G[5] = word(rt, G[17] + 0xCu); G[4] = G[19]; call_here(rt, ctx, 0x08BE9B60u); G[2] = word(rt, G[17] + 0x10u); G[5] = 0xFFFFFFFFu; G[18] = word(rt, G[17] + 8u); G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[16] != G[20]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[17]; G[5] = 0x18u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[17] = G[18]; } while (G[18] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08C345A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[17] = G[5]; if (G[5] != 0u) { G[2] = 0x08D70000u; G[20] = 0x08D74FD0u; do { G[5] = word(rt, G[17] + 0xCu); G[4] = G[19]; call_here(rt, ctx, 0x08BE9B60u); G[2] = word(rt, G[17] + 0x10u); G[5] = 0xFFFFFFFFu; G[18] = word(rt, G[17] + 8u); G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[16] != G[20]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[17]; G[5] = 0x1Cu; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[17] = G[18]; } while (G[18] != 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08A3FCB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[4]; G[4] = frame.at(0u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08A3F76Cu); G[4] = G[18]; call_here(rt, ctx, 0x08A3F848u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADA50u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADA5Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x14u; G[5] = G[17] + 0x1Cu; call_here(rt, ctx, 0x08B2171Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C327CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = G[5]; G[5] = frame.at(0u); G[16] = G[6]; G[19] = frame.at(8u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31CE8u); G[17] = word(rt, G[16]); G[4] = G[18]; if (G[17] == 0u) { G[5] = load8(frame.at(0u)); G[4] = G[19]; call_here(rt, ctx, 0x08B8C564u); G[4] = G[16]; if (G[16] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[5] = load8(frame.at(0u)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08B8C564u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C70190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[3] = word(rt, G[4] + 4u); G[2] = word(rt, G[3]); G[4] = word(rt, G[2] - 0xCu); G[3] += G[4]; G[2] = word(rt, G[3] + 0xCu) & 0x2000u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B62318u); if (G[2] == 0u) { G[2] = word(rt, G[16] + 4u); G[3] = word(rt, G[2]); G[4] = word(rt, G[3] - 0xCu); G[2] += G[4]; G[3] = word(rt, G[2] + 0x78u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x18u); call_here(rt, ctx, G[2]); G[3] = 0xFFFFFFFFu; if (G[2] == G[3]) { G[4] = word(rt, G[16] + 4u); G[2] = word(rt, G[4]); G[3] = word(rt, G[2] - 0xCu); G[4] += G[3]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 1u; tail = true; } } } } } G[16] = s0; if (tail) jump(ctx, 0x08C54CFCu); }
void func_08C3ED78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[16] = G[5] - G[4]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[16]) >> 3); G[2] = static_cast<std::int32_t>(G[2]) < 2 ? 1u : 0u; G[20] = G[4]; G[18] = G[5]; if (G[2] == 0u) { G[19] = G[16] - 8u; G[17] = G[5] - 4u; do { G[2] = word(rt, G[17] - 4u); ctx.fpr[0] = float_at(rt, G[17]); G[3] = word(rt, G[20]); put(rt, frame.at(0u), G[2]); G[16] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[19]) >> 3); G[18] -= 8u; put_float(rt, frame.at(4u), ctx.fpr[0]); G[6] = G[16]; G[4] = G[20]; G[2] = word(rt, G[20] + 4u); G[5] = 0u; put(rt, G[18], G[3]); G[7] = frame.at(0u); G[16] = static_cast<std::int32_t>(G[16]) < 2 ? 1u : 0u; put(rt, G[18] + 4u, G[2]); call_here(rt, ctx, 0x08C3E6F0u); G[17] -= 8u; G[19] -= 8u; } while (G[16] == 0u); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_0880AD64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[4] = G[18]; G[17] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x0880AD24u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C98334u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[17]; G[4] = frame.at(0u); G[17] = word(rt, G[16] + 0xE8u); call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C9834Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x0880AA54u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0880C134(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[2] = 0u; G[18] = G[7]; G[17] = G[4]; G[4] = G[19]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x0880B8F8u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08C9848Cu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = word(rt, G[16] + 0xE8u); G[5] = G[18]; call_here(rt, ctx, 0x0880C0ACu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[2] = 1u; } G[4] = frame.at(0u); G[5] = G[2]; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08818168(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x64u; G[16] = G[4] + 4u; G[3] = word(rt, G[16] + 0xCu); G[17] = G[5]; if (G[3] == G[2]) { G[4] = G[16]; G[5] = 1u; call_here(rt, ctx, 0x08B89DACu); } G[2] = word(rt, G[16] + 4u); G[7] = G[17]; G[8] = G[17] + 0x90u; G[3] = G[2] << 2; G[4] = G[2] << 5; G[3] += G[4]; G[3] += G[2]; G[3] <<= 2; G[3] += 0x10u; G[6] = G[16] + G[3]; do { G[2] = word(rt, G[7]); G[3] = word(rt, G[7] + 4u); G[4] = word(rt, G[7] + 8u); G[5] = word(rt, G[7] + 0xCu); put(rt, G[6], G[2]); G[7] += 0x10u; G[6] += 0x10u; put(rt, G[6] - 0xCu, G[3]); put(rt, G[6] - 8u, G[4]); put(rt, G[6] - 4u, G[5]); } while (G[7] != G[8]); G[2] = word(rt, G[7]); G[4] = G[16]; G[5] = 1u; put(rt, G[6], G[2]); } G[16] = s0; G[17] = s1; jump(ctx, 0x08B89DD4u); }
void func_0882BC68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C9A2F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[2]; call_here(rt, ctx, 0x0885EDF8u); G[4] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); G[4] = 0x08C9A2B4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x638u); G[3] = (G[3] & ~(1u << 0)) | ((G[2] & 1u) << 0); put(rt, G[17] + 0x638u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0882BD10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C9A2F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[2]; call_here(rt, ctx, 0x0885EDF8u); G[4] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); G[4] = 0x08C9A2B4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x638u); G[3] = (G[3] & ~(1u << 1)) | ((G[2] & 1u) << 1); put(rt, G[17] + 0x638u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0882BDB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C9A2F8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[4] = G[2]; call_here(rt, ctx, 0x0885EDF8u); G[4] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18]); G[4] = 0x08C9A2B4u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x638u); G[3] = (G[3] & ~(1u << 2)) | ((G[2] & 1u) << 2); put(rt, G[17] + 0x638u, G[3]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0885765C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[17] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088A7618u); ctx.fpr[1] = std::bit_cast<float>(G[2]); G[1] = 0x38D1B717u; ctx.fpr[12] = std::bit_cast<float>(G[1]); G[4] = frame.at(0u); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[2])); ctx.fpr[12] = psp_mul(ctx.fpr[0], ctx.fpr[12]); call_here(rt, ctx, 0x08A87EECu); G[4] = G[17]; if (G[17] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088788A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[18] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; G[17] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B77BFCu); G[5] = G[2]; G[2] = word(rt, frame.at(0xCu)); G[6] = G[17]; if (static_cast<std::int32_t>(G[2]) > 0) { G[4] = word(rt, G[18]); call_here(rt, ctx, 0x0886D3ACu); } G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08878A18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; G[18] = G[5]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088757ECu); G[4] = G[17]; G[5] = G[18]; G[6] = 0u; G[7] = 0u; call_here(rt, ctx, 0x08876188u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08878AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = frame.at(4u); G[17] = G[4]; G[4] = G[16]; G[18] = G[5]; call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x088757ECu); G[4] = G[17]; G[5] = G[18]; G[6] = 1u; G[7] = 0u; call_here(rt, ctx, 0x08876188u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08884BD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = word(rt, G[4] + 0x44u); G[16] = G[4]; if (G[17] != 0u) { G[3] = word(rt, G[4] + 0x48u); G[4] = G[3]; bool load = true; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x14u); call_here(rt, ctx, G[2]); G[5] = G[18]; if (G[2] != 0u) { G[4] = word(rt, G[16] + 0x48u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); call_here(rt, ctx, G[2]); load = false; } G[17] = word(rt, G[16] + 0x44u); } if (load) ctx.fpr[0] = float_at(rt, G[16] + 0x164u); G[2] = word(rt, G[16] + 0x78u); G[1] = 0x3F800000u; ctx.fpr[13] = std::bit_cast<float>(G[1]); G[2] = (G[2] >> 14) & 1u; ctx.fpr[12] = ctx.fpr[0]; if (G[2] != 0u) call_here(rt, ctx, 0x08B6728Cu); put_float(rt, G[17] + 0x1Cu, ctx.fpr[0]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08884EF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[6] = word(rt, G[4] + 0x48u); store16(G[4] + 0x7Au, 0u); if (G[6] != 0u) { G[2] = 0x08C90000u; G[3] = 0x08C89A10u; G[5] = word(rt, 0x08C89A10u); G[4] = word(rt, G[3] + 4u); G[17] = frame.at(4u); G[2] = G[5]; put(rt, frame.at(4u), G[4]); put(rt, frame.at(0u), G[5]); if (G[5] != 0u) { bool first = true; do { if (!first) G[6] = word(rt, G[16] + 0x48u); first = false; G[3] = word(rt, G[6]); G[5] = G[2]; G[2] = word(rt, G[3] + 0x30u); G[4] = G[6]; call_here(rt, ctx, G[2]); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[3] = load16(G[16] + 0x7Au); G[2] = sext(G[3], 16); G[2] <<= 1; G[2] += G[16]; G[3] += 1u; store16(G[2] + 0x7Cu, G[4]); store16(G[16] + 0x7Au, G[3]); } G[2] = word(rt, G[17]); G[17] += 4u; } while (G[2] != 0u); } } } G[16] = s0; G[17] = s1; }
void func_08891D60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5] & 0xFFu; G[2] = load8(G[4] + 0x6Bu); G[16] = G[4]; if (G[2] != 0u) { G[4] = word(rt, G[4] + 0x24u); store8(G[16] + 0x6Bu, 0u); call_here(rt, ctx, 0x088963F0u); G[2] = word(rt, G[16] + 0x70u); G[3] = word(rt, G[16] + 0x24u); G[6] = word(rt, G[16] + 4u); G[2] <<= 2; G[2] += G[16]; G[5] = word(rt, G[3] + 0xF4u); G[4] = word(rt, G[2] + 0x44u); G[7] = word(rt, G[16] + 0x18u); G[8] = G[17]; call_here(rt, ctx, 0x08890D80u); G[4] = word(rt, G[16] + 4u); G[5] = word(rt, G[16] + 0x18u); call_here(rt, ctx, 0x088DA788u); G[3] = load8(G[2] + 0x199u); bool mark = true; if (G[3] == 0u) { G[2] = 1u; if (G[17] != 0u) { store8(G[16] + 0x6Cu, G[2]); mark = false; } } if (mark) { G[3] = word(rt, G[16] + 0x70u); G[2] = 0x481907FFu; G[3] <<= 2; G[3] += G[16]; put(rt, G[3] + 0x50u, G[2]); } } } G[16] = s0; G[17] = s1; }
void func_08896BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1F60u; G[16] = G[4]; G[18] = G[16] + 0x8Cu; G[17] = G[16] + 0xD0u; put(rt, G[4], G[2]); G[4] = G[4] + 0xDCu; call_here(rt, ctx, 0x08B1C950u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xD0u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xD0u, 0u); } G[4] = G[16] + 0x98u; call_here(rt, ctx, 0x08B1C950u); G[3] = word(rt, G[18] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x8Cu); call_here(rt, ctx, G[2]); put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0x8Cu, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08898F78u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B64654u); }
void func_088A5C18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[6] = 0u; G[4] = G[5]; G[3] = word(rt, G[2] + 0x4C8u); G[7] = 0xCu; G[8] = G[3] + 0x1C30u; do { G[6] += 1u; store16(G[4] + 4u, 0u); store16(G[4] + 0x1Cu, 0u); store16(G[4] + 0x34u, 0u); G[4] += 2u; } while (G[6] != G[7]); G[3] = word(rt, G[8]); put(rt, G[5], G[3]); G[2] = word(rt, G[8]) + 1u; G[6] = G[8]; if (static_cast<std::int32_t>(G[2]) <= 0) return; G[4] = G[8]; G[7] = 0u; G[1] = 0x40666666u; ctx.fpr[1] = std::bit_cast<float>(G[1]); do { ctx.fpr[0] = float_at(rt, G[6] + 0x54u); G[7] += 1u; G[6] += 4u; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); G[2] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[2]); store16(G[5] + 4u, G[2]); G[3] = load16(G[4] + 4u); store16(G[5] + 0x1Cu, G[3]); G[2] = load16(G[4] + 0x18u); G[4] += 2u; store16(G[5] + 0x34u, G[2]); G[2] = word(rt, G[8]) + 1u; G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[5] += 2u; } while (G[2] != 0u); }
void func_088B260C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x40u); G[6] = frame.at(0x10u); G[2] = load8(G[4] + 0x328u); G[16] = G[4]; if (G[2] != 0u) { G[4] = word(rt, G[4] + 0x2E4u); G[5] = word(rt, G[16] + 0x2ECu); G[2] = 0x088B46A8u; put(rt, frame.at(0x10u), G[2]); put(rt, frame.at(0x14u), 0u); call_here(rt, ctx, 0x08BB0C98u); G[5] = word(rt, G[16] + 8u); put(rt, frame.at(0x18u), G[2]); put(rt, frame.at(0x1Cu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); G[2] = word(rt, G[5]); G[3] = word(rt, G[2] + 0x14u); G[4] = G[5]; call_here(rt, ctx, G[3]); ctx.fpr[12] = ctx.fpr[0]; G[4] = G[16]; call_here(rt, ctx, 0x088B243Cu); G[5] = word(rt, G[16] + 0x2ECu); G[4] = word(rt, G[16] + 0x2E4u); G[2] = 0x088B4640u; G[6] = frame.at(0u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08BB0C98u); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); put(rt, frame.at(0x24u), G[3]); } } G[16] = s0; }
void func_088CBBC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0xFFFFFFFFu; put(rt, G[4] + 0x2Cu, G[2]); G[3] = G[4]; G[5] = 0u; G[6] = 0x24u; G[2] = G[4] + 0x30u; G[8] = 0u; G[9] = 0u; do { G[5] += 1u; for (std::uint32_t off = 8u; off <= 0x1Cu; off += 4u) put(rt, G[2] + off, 0u); G[2] += 0x28u; put(rt, G[3] + 0x50u, G[8]); put(rt, G[3] + 0x54u, G[9]); put(rt, G[3] + 0x58u, 0u); G[3] += 0x28u; } while (G[5] != G[6]); G[3] = G[4]; G[5] = 0u; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[6] = 0x24u; G[2] = G[4] + 0x64Cu; do { G[5] += 1u; put(rt, G[2] - 0xCu, 0u); put(rt, G[2] - 8u, 0u); put(rt, G[2] - 4u, 0u); put(rt, G[2], 0u); put(rt, G[2] + 4u, 0u); put(rt, G[2] + 8u, 0u); G[2] += 0x24u; put_float(rt, G[3] + 0x65Cu, ctx.fpr[0]); put(rt, G[3] + 0x660u, 0u); put(rt, G[3] + 0x658u, 0u); G[3] += 0x24u; } while (G[5] != G[6]); put(rt, G[4] + 0x63Cu, 0u); }
void func_088DE348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4] + 0x640u); call_here(rt, ctx, 0x088E4AA8u); if (G[2] != 0u) { G[4] = word(rt, G[17] + 0x640u); call_here(rt, ctx, 0x088E59A0u); } G[4] = G[17]; call_here(rt, ctx, 0x088DA168u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = word(rt, G[17] + 0x148u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x70u); G[16] = word(rt, G[17] + 0x640u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x088E49D0u); G[16] = word(rt, G[17] + 0x640u); G[5] = 1u; G[6] = 0u; G[4] = G[17]; call_here(rt, ctx, 0x088DE24Cu); G[4] = G[16]; call_here(rt, ctx, 0x088E57CCu); G[4] = G[17]; G[5] = 1u; G[6] = 0u; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x088D9BBCu); }
void func_088F3564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = static_cast<std::int32_t>(G[5]) < 4 ? 1u : 0u; G[2] = G[5] << 2; if (static_cast<std::int32_t>(G[5]) < 4) return; G[3] = G[5] << 4; G[9] = G[5] << 1; G[3] -= G[2]; G[4] = G[9] + G[5]; G[3] += G[6]; G[4] -= 9u; ctx.fpr[1] = float_at(rt, G[3] - 4u); ctx.fpr[3] = float_at(rt, G[3] - 8u); G[2] = G[3] - 0xCu; ctx.fpr[2] = float_at(rt, G[3] - 0xCu); if (static_cast<std::int32_t>(G[4]) > 0) { G[8] = 0u; do { G[2] -= 4u; ctx.fpr[0] = float_at(rt, G[2]); G[3] -= 4u; G[8] += 1u; put_float(rt, G[3], ctx.fpr[0]); } while (G[8] != G[4]); } G[2] = G[5] << 3; G[2] += G[7]; put_float(rt, G[6] + 0x20u, ctx.fpr[1]); G[4] = G[9] - 6u; G[8] = G[2] - 8u; put_float(rt, G[6] + 0x18u, ctx.fpr[2]); put_float(rt, G[6] + 0x1Cu, ctx.fpr[3]); ctx.fpr[1] = float_at(rt, G[2] - 4u); ctx.fpr[2] = float_at(rt, G[2] - 8u); if (static_cast<std::int32_t>(G[4]) > 0) { G[3] = 0u; do { G[8] -= 4u; ctx.fpr[0] = float_at(rt, G[8]); G[2] -= 4u; G[3] += 1u; put_float(rt, G[2], ctx.fpr[0]); } while (G[3] != G[4]); } put_float(rt, G[7] + 0x14u, ctx.fpr[1]); put_float(rt, G[7] + 0x10u, ctx.fpr[2]); }
void func_088FE470(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[18] = G[4]; G[17] = G[6]; G[16] = G[5]; G[4] = word(rt, G[4]); call_here(rt, ctx, 0x088FAF74u); G[2] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[3] = 0u; if (static_cast<std::int32_t>(G[16]) >= 0) { G[5] = G[16]; if (G[2] != 0u) { G[4] = word(rt, G[18]); call_here(rt, ctx, 0x088FAF9Cu); ctx.fpr[1] = float_at(rt, G[2]); G[3] = 1u; put_float(rt, G[17], ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[2] + 4u); put_float(rt, G[17] + 4u, ctx.fpr[0]); ctx.fpr[1] = float_at(rt, G[2] + 8u); put_float(rt, G[17] + 8u, ctx.fpr[1]); G[1] = 0x40490FDBu; ctx.fpr[1] = std::bit_cast<float>(G[1]); put(rt, G[19], 0u); ctx.fpr[0] = float_at(rt, G[2] + 0xCu); put(rt, G[19] + 8u, 0u); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[1]; put_float(rt, G[19] + 4u, ctx.fpr[0]); } } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08900F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[8] = word(rt, G[4] + 0x58u); ctx.fpr[1] = 0.0f; ctx.fpr[2] = float_at(rt, G[8] + 0x24u); ctx.fpr[12] = ctx.fpr[12] - ctx.fpr[2]; const bool neg = ctx.fpr[12] < ctx.fpr[1]; G[6] = word(rt, G[4] + 0x54u); if (neg) { ctx.fpr[0] = float_at(rt, G[4] + 0x14u); ctx.fpr[12] = ctx.fpr[12] + ctx.fpr[0]; } G[2] = static_cast<std::int32_t>(G[6]) < 2 ? 1u : 0u; G[3] = 0u; if (G[2] != 0u) { G[2] = G[3]; return; } ctx.fpr[3] = ctx.fpr[1]; G[7] = 1u; G[3] = G[6] + G[7]; for (;;) { G[2] = G[3] >> 31; G[2] += G[3]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[3] = G[5] << 3; G[2] = G[5] << 5; G[3] += G[2]; G[3] += G[8]; ctx.fpr[0] = float_at(rt, G[3] + 0x24u); ctx.fpr[1] = ctx.fpr[0] - ctx.fpr[2]; if (ctx.fpr[1] < ctx.fpr[3]) { ctx.fpr[0] = float_at(rt, G[4] + 0x14u); ctx.fpr[1] = ctx.fpr[1] + ctx.fpr[0]; } if (ctx.fpr[1] < ctx.fpr[12]) G[7] = G[5] + 1u; else G[6] = G[5]; G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[3] = G[6] + G[7]; if (G[2] == 0u) break; } G[3] = G[7] - 1u; G[2] = G[3]; }
void func_08958D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x50u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x0894CFF8u); G[3] = word(rt, G[2] + 8u); G[2] = 4u; G[4] = sext(load8(G[3] + 3u), 8); G[5] = G[17]; if (G[4] != G[2]) { G[3] = word(rt, G[16] + 0x1Cu); G[6] = frame.at(0u); G[4] = G[3]; if (G[3] != 0u) { G[2] = 0xFFFFFFFFu; put(rt, frame.at(0u), G[2]); for (std::uint32_t off = 4u; off <= 0x30u; off += 4u) put(rt, frame.at(off), 0u); G[2] = word(rt, G[3]); G[3] = word(rt, G[2] + 8u); call_here(rt, ctx, G[3]); } } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089593DCu); } G[16] = s0; G[17] = s1; }
void func_0898D484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; call_here(rt, ctx, 0x0896BDF8u); G[2] = 0x08CBC030u; put(rt, G[16], G[2]); G[2] = 0x08CBC26Cu; put(rt, G[16] + 0x38u, G[2]); G[4] = G[16] + 0xF0u; call_here(rt, ctx, 0x08984824u); G[4] = G[16] + 0x1E0u; call_here(rt, ctx, 0x089CC6C0u); G[2] = 0x08D74FDCu; put(rt, G[16] + 0x1F4u, G[2]); G[4] = G[16]; G[7] = frame.at(4u); put(rt, G[16] + 0x1E4u, 0u); G[8] = frame.at(0u); G[1] = 0x43800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); store8(G[16] + 0x1E8u, 0u); G[1] = 0x41C00000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); G[5] = 0u; store8(G[16] + 0x1E9u, 0u); G[6] = 0u; store8(G[16] + 0x1EAu, 0u); store8(G[16] + 0x1EBu, 0u); put(rt, G[16] + 0x1ECu, 0u); put(rt, G[16] + 0x1F0u, 0u); put_float(rt, frame.at(4u), ctx.fpr[0]); put_float(rt, frame.at(0u), ctx.fpr[1]); call_here(rt, ctx, 0x0896A9C4u); } G[16] = s0; }
void func_089A41A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[5] = G[6]; G[16] = G[4]; G[4] += 0x154u; G[16] += 0x158u; call_here(rt, ctx, 0x08BF6204u); bool ok = false; if (G[16] != G[2]) { G[3] = word(rt, G[2] + 0x14u); G[4] = G[2] + 0x14u; if (G[3] != 0u) { G[2] = word(rt, G[3] + 4u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[16] = frame.at(4u); if (G[2] != 0u) { G[4] = G[16]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x089FE2E0u); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); ok = true; } } } } G[2] = ok ? 1u : 0u; } G[16] = s0; G[17] = s1; }
void func_089AC200(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = 0x08CF0000u; G[16] = G[4]; G[4] = 0x08CF4ACCu; call_here(rt, ctx, 0x08B344E0u); G[5] = frame.at(0u); G[2] = load8(G[16] + 0x6Cu); G[4] = G[16]; if (G[2] != 0u) { G[2] = word(rt, G[16]); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[3] = word(rt, G[2] + 0x108u); put_float(rt, frame.at(0xCu), ctx.fpr[0]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); call_here(rt, ctx, G[3]); ctx.fpr[12] = 0.0f; G[2] = 0x08CE0000u; G[3] = 0x08CE0000u; ctx.fpr[13] = ctx.fpr[12]; ctx.fpr[14] = float_at(rt, 0x08CDE764u); ctx.fpr[15] = float_at(rt, 0x08CDE760u); G[4] = G[16]; call_here(rt, ctx, 0x089AC0A0u); } G[2] = word(rt, G[16] + 0x68u); G[5] = G[16]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x089A73B8u); G[4] = 0x08CF4ACCu; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; }
void func_089BD844(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; G[18] = frame.at(4u); G[4] = G[18]; G[16] = G[7]; if (G[6] == G[2]) { call_here(rt, ctx, 0x089BB3A8u); G[17] = word(rt, frame.at(4u)); G[4] = 0x08CA5CB0u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CA5CA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x089BD694u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089BFA78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[4] = G[18]; G[16] = G[5]; G[5] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A85940u); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x089BEE4Cu); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CA5EB4u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA5EACu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A855E8u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x089BEA14u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089F9ED4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08D74FDCu; G[19] = G[4]; G[18] = G[5]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x089F9E54u); G[16] = word(rt, G[2] + 0xCu); call_here(rt, ctx, 0x089F9E54u); G[17] = G[2] + 4u; G[5] = G[16] + 0x10u; while (G[16] != G[17]) { G[2] = word(rt, G[5] + 4u); if (G[18] == G[2]) { G[4] = G[19]; call_here(rt, ctx, 0x08B855E0u); break; } G[4] = G[16]; call_here(rt, ctx, 0x08B5F100u); G[16] = G[2]; G[5] = G[2] + 0x10u; } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A24D04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x10u; G[16] = G[4]; call_here(rt, ctx, 0x08AB9270u); G[17] = G[16] + 0x34u; G[4] = G[18]; call_here(rt, ctx, 0x08AB9284u); G[4] = G[17]; call_here(rt, ctx, 0x08AB9284u); G[2] = 0x08D74FDCu; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put(rt, G[16] + 0x68u, G[2]); G[4] = 0u; put_float(rt, G[16] + 0x88u, ctx.fpr[0]); put(rt, G[16] + 0x58u, 0u); put(rt, G[16] + 0x5Cu, 0u); put(rt, G[16] + 0x60u, 0u); put(rt, G[16] + 0x64u, G[2]); put(rt, G[16] + 0x6Cu, 0u); put(rt, G[16] + 0x70u, 0u); put_float(rt, G[16] + 0x74u, ctx.fpr[0]); put(rt, G[16] + 0x78u, 0u); put_float(rt, G[16] + 0x7Cu, ctx.fpr[0]); put_float(rt, G[16] + 0x80u, ctx.fpr[0]); put(rt, G[16] + 0x84u, 0u); call_here(rt, ctx, 0x08ABB9E8u); put(rt, G[16] + 0x58u, G[2]); put(rt, G[18] + 0x10u, G[16]); put(rt, G[17] + 0x10u, G[16]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A38B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = float_at(rt, G[4] + 0x40u); G[3] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[3]); G[2] = static_cast<std::int32_t>(G[3]) < 0x259 ? 1u : 0u; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 31); G[4] = static_cast<std::int32_t>(G[3]) < 0x3D ? 1u : 0u; if (G[2] == 0u) { G[2] = 0x88888889u; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[2] = ctx.hi; G[2] += G[3]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 5); G[2] -= G[5]; G[3] = G[2] << 6; G[2] <<= 2; G[3] -= G[2]; G[2] = G[3]; return; } if (G[4] == 0u) { G[2] = 0x66666667u; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[2] = ctx.hi; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); G[2] -= G[5]; G[3] = G[2] << 3; G[2] <<= 1; G[3] = G[2] + G[3]; G[2] = G[3]; return; } G[2] = static_cast<std::int32_t>(G[3]) < 0x1F ? 1u : 0u; G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 31); if (G[2] == 0u) { G[2] = 0x66666667u; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[2] = ctx.hi; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] -= G[4]; G[3] = G[2] << 2; G[3] += G[2]; } G[2] = G[3]; }
void func_08A41824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[4] = G[18]; G[16] = G[5]; G[5] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A6C410u); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08A40E90u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADBFCu; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADC64u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A6BF80u); G[5] = G[2]; G[4] = G[17] + 0x44u; call_here(rt, ctx, 0x08B855E0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Fills a scratch record at the frame from `this` and `other` (0x08A4DEC8), then either has 0x08A4E198 build the object the
// +0x58 flag word's 0x1000 bit selects or measures `other` (0x08B35F60) into 0x08A4E084; passes that object to 0x08A4E6F4
// (a1 = 0, a2 = the inverted byte flag) and drops the scratch record with 0x08A4DF28. v0 = the object either path built.
void func_08A4E58C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x40u);
        const u32 self = G[4];
        const u32 other = G[5];
        const u32 inverted = (G[6] & 0xFFu) ^ 1u;
        G[18] = inverted;
        G[17] = self;
        G[16] = other;
        G[4] = frame.at(0u);
        G[5] = self;
        G[6] = inverted;
        call_here(rt, ctx, 0x08A4DEC8u);
        u32 built;
        if ((word(rt, self + 0x58u) & 0x1000u) != 0u) {
            G[4] = frame.at(0u);
            G[5] = other;
            G[6] = inverted;
            call_here(rt, ctx, 0x08A4E198u);
            built = G[2];
        } else {
            G[4] = other;
            call_here(rt, ctx, 0x08B35F60u);
            G[4] = frame.at(0u);
            G[5] = other;
            G[6] = G[2];
            call_here(rt, ctx, 0x08A4E084u);
            built = G[2];
        }
        G[4] = self;
        G[5] = 0u;
        G[6] = inverted;
        call_here(rt, ctx, 0x08A4E6F4u);
        G[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A4DF28u);
        G[2] = built;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Releases the four children a container keeps at +0xC, +8, +4 and +0: the first through 0x08A514DC and then 0x08B28BE0 on
// its +0x30 plus 0x08B64654, the second through 0x08A4FC60 and 0x08B64654, the last two through 0x08C7AC88. The child at
// +0 is released by a tail call, so the frame is closed before it.
void func_08A5058C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A514DCu); G[16] = word(rt, G[17] + 0xCu); G[4] = G[16] + 0x30u; if (G[16] != 0u) { call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } } G[16] = word(rt, G[17] + 8u); G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08A4FC60u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[2] = word(rt, G[17] + 4u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08C7AC88u); G[2] = word(rt, G[17]); G[4] = G[2]; tail = G[2] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08C7AC88u); }
// Forwards `count = end - begin` to 0x08A98C1C (a0 = self, a1 = count) and, when the signed range ascends, hands each of
// the `count` elements at begin..end-1 of the array at `other`+0x14 to 0x08A5BAD8 at the matching slot of the array at
// self's head object +0x14, skipping the slots that already hold it. v0 = self on every path.
void func_08A99728(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7] - G[6]; G[17] = G[6]; G[16] = G[7]; G[16] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[16]) ? 1u : 0u; G[20] = G[5]; G[5] = G[19]; G[18] = G[4]; call_here(rt, ctx, 0x08A98C1Cu); G[2] = G[18]; if (G[16] != 0u) { G[16] = G[17] << 2; G[17] = 0u; G[3] = word(rt, G[18]); for (;;) { G[4] = word(rt, G[20] + 0x14u); G[5] = G[17] << 2; G[2] = word(rt, G[3] + 0x14u); G[3] = G[16] + G[4]; G[17] += 1u; G[2] += G[5]; G[16] += 4u; G[4] = G[2]; if (G[2] != G[3]) { G[5] = word(rt, G[3]); call_here(rt, ctx, 0x08A5BAD8u); } if (G[19] == G[17]) break; G[3] = word(rt, G[18]); } G[2] = G[18]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// With `object` set and its +0xA8 still zero, asks the vtable +8 of the object at object+0x54 for a slot, clears the slot's
// +0x30 byte, copies self+0x10's two words at +8/+0xC into the slot's +0x28/+0x2C and gives it to 0x08AB9168 with the
// size at object+0xB8 rounded up to 16. Then, when self+0x14 holds a callback, tail-calls it with a0 = self+0x18 and
// a1 = object.
void func_08AB930C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; bool chk = true; if (G[5] != 0u) { G[2] = word(rt, G[5] + 0xA8u); if (G[2] == 0u) { G[4] = word(rt, G[5] + 0x54u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x10u); store8(G[2] + 0x30u, 0u); G[4] = G[3]; G[5] = word(rt, G[3] + 8u); G[8] = word(rt, G[3] + 0xCu); put(rt, G[2] + 0x28u, G[5]); put(rt, G[2] + 0x2Cu, G[8]); G[2] = word(rt, G[16] + 0xB8u); G[6] = G[2] + 0xFu; G[6] &= ~0xFu; G[5] = G[6]; call_here(rt, ctx, 0x08AB9168u); } } (void)chk; G[25] = word(rt, G[17] + 0x14u); G[5] = G[16]; G[4] = G[17] + 0x14u; if (G[25] != 0u) { G[4] = word(rt, G[4] + 4u); tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, G[25]); }
// Looks `key` up in the character-table whose header the call 0x08AC26C8 returns the entry count of: entries start at the
// table's +8 and each one's byte +2 is the stride to the next, a byte +0 equal to `key` being a hit. The entry found (or 0)
// goes to 0x08AC26D4 as a1 with a0 = self; v0 = self.
void func_08AC2730(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 table = G[5];
        const u32 key = G[6];
        G[18] = self;
        G[16] = key;
        G[4] = table;
        G[17] = word(rt, table);
        call_here(rt, ctx, 0x08AC26C8u);
        const s32 count = static_cast<s32>(G[2]);
        u32 entry = 0u;
        if (count > 0) {
            entry = G[17] + 8u;
            if (load8(entry) != key) {
                bool found = false;
                u32 index = 0u;
                for (;;) {
                    entry += load8(entry + 2u);
                    ++index;
                    if (index == static_cast<u32>(count)) break;
                    if (load8(entry) == key) {
                        found = true;
                        break;
                    }
                }
                if (!found) entry = 0u;
            }
        }
        G[4] = self;
        G[5] = entry;
        call_here(rt, ctx, 0x08AC26D4u);
        G[2] = self;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Locks self's head object +0xA8, marks it (0x08ACBC10), and when its +0xA5 and +0xA4 bytes are both clear calls
// 0x08ACB788 on it, runs its virtual +0x1C and sets +0xA5; then unlocks and returns 1 or, when either byte was set, 0.
void func_08ACBC78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0u; G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[4]); G[18] = G[2] + 0xA8u; G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08ACBC10u); G[3] = word(rt, G[16]); G[2] = load8(G[3] + 0xA5u); G[5] = G[17]; if (G[2] == 0u) { G[2] = load8(G[3] + 0xA4u); G[4] = G[3]; if (G[2] == 0u) { G[19] = 1u; call_here(rt, ctx, 0x08ACB788u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1Cu); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); G[2] = 1u; store8(G[3] + 0xA5u, G[2]); } } G[4] = G[18]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Looks up slot `index` in the table at 0x08D40674 (count at +0x28, base at +0x24, 0x100 bytes per slot): a valid index
// whose slot's +0xC bit 0 is set and whose +0x8B byte lacks bit 1 owns the slot, which is returned; anything else reports
// through 0x08AD83B8 when `report` is set (0x08CDFB3C bit 1 selects it) and gives 0.
void func_08ADDD88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 index = G[4];
    const u32 report = G[5];
    const u32 table = 0x08D40674u;
    if (static_cast<s32>(index) >= 0 && static_cast<s32>(word(rt, table + 0x28u) - 1u) >= static_cast<s32>(index)) {
        const u32 slot = word(rt, table + 0x24u) + (index << 8);
        if ((word(rt, slot + 0xCu) & 1u) != 0u && (load8(slot + 0x8Bu) & 2u) == 0u) {
            G[2] = slot;
            return;
        }
    }
    if (report != 0u) {
        G[2] = 0x08CE0000u;
        G[5] = 0x08C90FE4u;
        G[6] = 0x6Au;
        G[7] = 0x08C90FF0u;
        G[9] = index;
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u) {
            G[4] = word(rt, 0x08CDFB44u);
            call_here(rt, ctx, 0x08AD83B8u);
        }
    }
    G[5] = 0u;
    G[2] = 0u;
}
// Under the lock at self+4, adds the f0 of every node reached through self+0xFC's +8 link (each node's virtual +0x14) onto
// the count at self+0x108 converted to float, then divides by the count at self+0x104 (1.0 when it is zero) and unlocks.
// f0 = the ratio; f20 / f21 are kept in the frame across the calls, as the original spills them.
void func_08B0E4B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 4u; G[17] = G[4]; G[4] = G[18]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); put_float(rt, frame.at(0x14u), ctx.fpr[21]); call_here(rt, ctx, 0x08B34888u); ctx.fpr[0] = float_at(rt, G[17] + 0x108u); G[16] = word(rt, G[17] + 0xFCu); ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); while (G[16] != 0u) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x14u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 8u); ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0]; G[16] = G[3]; } G[4] = word(rt, G[17] + 0x104u); G[1] = 0x3F800000u; ctx.fpr[21] = std::bit_cast<float>(G[1]); ctx.fpr[1] = std::bit_cast<float>(G[4]); if (G[4] != 0u) { ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[4])); ctx.fpr[21] = ctx.fpr[20] / ctx.fpr[0]; } G[4] = G[18]; call_here(rt, ctx, 0x08B34B24u); ctx.fpr[0] = ctx.fpr[21]; ctx.fpr[21] = float_at(rt, frame.at(0x14u)); ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; G[18] = s2; }
// Takes the handle at `owner`+0x10: with none, records 0x15 at owner+4 and returns -1; otherwise hands the object behind it
// to 0x08B33A24 after clearing the handle (the table at 0x08D477F0 locked around it, 0x08B2B800 on 0x08D477D4 with the
// object) and, when 0x08B33A24 answers a value, passes it to 0x08B1830C, stores the answer at owner+4 and returns -1.
void func_08B12CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 owner = G[5];
        G[18] = owner;
        call_here(rt, ctx, 0x08B104F8u);
        G[4] = 0x08D477F0u;
        const u32 handle = word(rt, owner + 0x10u);
        s32 result = -1;
        if (handle == 0u) {
            put(rt, owner + 4u, 0x15u);
        } else {
            const u32 object = word(rt, handle);
            call_here(rt, ctx, 0x08B344E0u);
            G[4] = 0x08D477D4u;
            G[5] = handle;
            call_here(rt, ctx, 0x08B2B800u);
            G[4] = 0x08D477F0u;
            call_here(rt, ctx, 0x08B3457Cu);
            G[4] = object;
            put(rt, owner + 0x10u, 0u);
            call_here(rt, ctx, 0x08B33A24u);
            result = 0;
            if (G[2] != 0u) {
                G[4] = G[2];
                call_here(rt, ctx, 0x08B1830Cu);
                put(rt, owner + 4u, G[2]);
                result = -1;
            }
        }
        G[2] = static_cast<u32>(result);
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
}
// Constructor: runs the base 0x08B26AD4, sets the vtable 0x08CD9270, builds the sub-object at +0x182C (0x08B28D34),
// copies the two words at `source` +0/+4 into +0x185C/+0x1860, clears the two 8-byte entries at +0x1864, then sets the
// +0x28 byte, zeroes +0x1874 and derives +0x1868/+0x1870 (the count at +0x1860 halved) and +0x186C (that base plus the
// second entry's). v0 ends as that sum, as the original leaves it.
void func_08B18264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 source = G[5];
        G[17] = self;
        G[16] = source;
        call_here(rt, ctx, 0x08B26AD4u);
        put(rt, self, 0x08CD9270u);
        G[4] = self + 0x182Cu;
        call_here(rt, ctx, 0x08B28D34u);
        put(rt, self + 0x1858u, 0u);
        const u32 entries = self + 0x1864u;
        put(rt, self + 0x1860u, word(rt, source + 4u));
        put(rt, self + 0x185Cu, word(rt, source));
        u32 cursor = entries;
        for (u32 remaining = 2u; remaining != 0u; --remaining) {
            put(rt, cursor, 0u);
            put(rt, cursor + 4u, 0u);
            cursor += 8u;
        }
        const u32 half = word(rt, self + 0x1860u) >> 1;
        store8(self + 0x28u, 1u);
        put(rt, self + 0x1874u, 0u);
        put(rt, self + 0x1868u, half);
        put(rt, self + 0x1870u, half);
        const u32 base = word(rt, self + 0x185Cu);
        G[2] = base + word(rt, entries + 4u);
        put(rt, self + 0x186Cu, G[2]);
        put(rt, self + 0x1864u, base);
    }
    G[16] = s0;
    G[17] = s1;
}
// Two startup paths selected by `mode` and guarded by `argument` being 0xFFFF: mode 1 clears 0x08D68A0C / 0x08CB5344 and
// logs 0x08D689E4 (0x08C19C20, 0x08B28DCC) before tail-calling 0x08C19CEC with 0x08D689D0 / 0x08CB5354 / 0; mode 0
// does the same through 0x08C19DB8, 0x08B28DC4 and a tail call to 0x08C19C60. Otherwise v0 = 0xFFFF when mode is 1 or 0
// and 1 for any other mode.
void func_08B1A904(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 mode = G[4];
        const u32 argument = G[5];
        G[2] = 1u;
        if (mode == 1u) {
            G[5] = 0x08CB5344u;
            G[4] = 0x08D68A0Cu;
            G[2] = 0xFFFFu;
            if (argument != 0xFFFFu) return;
            call_here(rt, ctx, 0x08C19C20u);
            G[4] = 0x08D689E4u;
            call_here(rt, ctx, 0x08B28DCCu);
            G[4] = 0x08D689D0u;
            G[5] = 0x08CB5354u;
            G[6] = 0u;
            target = 0x08C19CECu;
        } else {
            if (mode != 0u) return;
            G[2] = 0xFFFFu;
            G[4] = 0x08D689D0u;
            if (argument != 0xFFFFu) return;
            call_here(rt, ctx, 0x08C19DB8u);
            G[4] = 0x08D689E4u;
            call_here(rt, ctx, 0x08B28DC4u);
            G[4] = 0x08D68A0Cu;
            target = 0x08C19C60u;
        }
    }
    jump(ctx, target);
}
// Advances a five-slot ring cursor: the cursor (+0) moves into +0xC, the number it displaced (+0xC) into +0x10, then the
// cursor steps on and keeps stepping while it names one of the three remembered slots (+4, +8, the old +0xC). The bit of
// the slot it stops on is cleared in the +0x14 mask; v0 = the complement mask the original leaves behind.
void func_08B1BB44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 cursor = word(rt, self);
    const u32 remembered = word(rt, self + 0xCu);
    const u32 skip_a = word(rt, self + 4u);
    const u32 skip_b = word(rt, self + 8u);
    // The compiler's signed division by 5: `mult` by 0x66666667, `mfhi`, `sra 1`, minus the sign.
    const auto divided_by_five = [](u32 value) {
        const s32 signed_value = static_cast<s32>(value);
        const std::int64_t product = static_cast<std::int64_t>(signed_value) * 0x66666667LL;
        const s32 high = static_cast<s32>(static_cast<std::uint64_t>(product) >> 32);
        return static_cast<u32>((high >> 1) - (signed_value >> 31));
    };
    put(rt, self + 0xCu, cursor);
    put(rt, self + 0x10u, remembered);
    u32 index = (cursor + 1u) - 5u * divided_by_five(cursor + 1u);
    put(rt, self, index);
    for (;;) {
        const u32 next = index + 1u;
        if (skip_a != index && skip_b != index && remembered != index) break;
        index = next - 5u * divided_by_five(next);
        put(rt, self, index);
    }
    G[2] = ~(1u << (index & 31u));
    put(rt, self + 0x14u, word(rt, self + 0x14u) & G[2]);
}
// Under self+4's lock, checks the entry (a2 unsigned count, a3 signed bound) against the bounds a container keeps at
// self+0x38 (+0x44 signed, +0x40 unsigned): when the signed bound is below a3, or equals it and the unsigned count is
// below a2, asks 0x08B23FA0 (a0 = a1) and returns 1 for a non-zero answer. 0 otherwise; the lock is released first.
void func_08B23DA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    const u32 s4 = G[20];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        const u32 argument = G[5];
        const u32 count = G[6];
        const u32 bound = G[7];
        const u32 lock = self + 4u;
        G[20] = lock;
        G[18] = self;
        G[19] = argument;
        G[17] = bound;
        G[16] = count;
        G[4] = lock;
        call_here(rt, ctx, 0x08B344E0u);
        u32 result = 0u;
        if (word(rt, self + 0x38u) != 0u) {
            const u32 limit = word(rt, self + 0x44u);
            if (static_cast<s32>(limit) < static_cast<s32>(bound) || (limit == bound && word(rt, self + 0x40u) < count)) {
                G[4] = argument;
                call_here(rt, ctx, 0x08B23FA0u);
                result = G[2] != 0u ? 1u : 0u;
            }
        }
        G[4] = lock;
        call_here(rt, ctx, 0x08B3457Cu);
        G[2] = result;
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
    G[20] = s4;
}
// Zeroes the `+0x14 + +0x18` bytes at `buffer` (the count re-read each round, as the original does), then walks the list at
// self+0x10 marking, with 1, the byte at `buffer` plus each node's virtual +0x10 answer (virtual called with a0 = self,
// a1 = node). v0 ends as the terminating link (0).
void func_08B2B828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x14u); G[2] += G[3]; G[17] = G[4]; if (G[2] != 0u) { G[4] = 0u; G[2] = G[18] + G[4]; do { store8(G[2], 0u); G[4] += 1u; G[2] = word(rt, G[17] + 0x14u); G[3] = word(rt, G[17] + 0x18u); G[2] += G[3]; G[2] = G[4] < G[2] ? 1u : 0u; const bool more = G[2] != 0u; G[2] = G[18] + G[4]; if (!more) break; } while (true); } G[16] = word(rt, G[17] + 0x10u); G[19] = 1u; while (G[16] != 0u) { G[3] = word(rt, G[17]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x10u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] += G[18]; store8(G[2], G[19]); G[2] = word(rt, G[16]); G[16] = G[2]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Looks the element `key` belongs to up in the table at self: the count at +0x24 bounds the scan of the presence bytes at
// +0x20, the first set one selects the bucket at self + 4*index, whose chain nodes keep the element at +0 and the next node
// at +8; the element matches when its +8 word is `key`. v0 = the element, or 0 when the table or the chain has none.
void func_08B3F210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 key = G[5];
    const u32 count = word(rt, self + 0x24u);
    if (count == 0u) {
        G[2] = 0u;
        return;
    }
    u32 index = 0u;
    if (load8(self + 0x20u) == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                G[2] = 0u;
                return;
            }
            if (load8(self + 0x20u + index) != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            G[2] = 0u;
            return;
        }
    }
    u32 node = word(rt, self + (index << 2));
    while (node != 0u) {
        const u32 element = word(rt, node);
        if (word(rt, element + 8u) == key) {
            G[2] = element;
            return;
        }
        node = word(rt, node + 8u);
    }
    G[2] = 0u;
}
// Same bucket scan as the lookup beside it (count at +0x24, presence bytes at +0x20, bucket at self + 4*index, chain nodes
// with the element at +0 and the next node at +8), but the first element whose +4 byte is set is returned, whatever a1
// holds. v0 = that element, or 0.
void func_08B3F2B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 count = word(rt, self + 0x24u);
    if (count == 0u) {
        G[2] = 0u;
        return;
    }
    u32 index = 0u;
    if (load8(self + 0x20u) == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                G[2] = 0u;
                return;
            }
            if (load8(self + 0x20u + index) != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            G[2] = 0u;
            return;
        }
    }
    u32 node = word(rt, self + (index << 2));
    while (node != 0u) {
        const u32 element = word(rt, node);
        if (load8(element + 4u) != 0u) {
            G[2] = element;
            return;
        }
        node = word(rt, node + 8u);
    }
    G[2] = 0u;
}
// Gives the greatest 16-bit id (plus one) held by the elements of the first occupied bucket of the table at self: state at
// +0x28 must not be 4, the count at +0x24 bounds the scan of the presence bytes at +0x20, the bucket at self + 4*index
// starts a chain of nodes (element at +0, next at +8) and each element's +0 halfword is its id (unsigned, as `lhu`).
// v0 = the id plus one, or -1 when the state, the table or the bucket gives nothing.
void func_08B3F3D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    if (word(rt, self + 0x28u) == 4u) {
        G[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 count = word(rt, self + 0x24u);
    if (count == 0u) {
        G[2] = 0xFFFFFFFFu;
        return;
    }
    u32 index = 0u;
    if (load8(self + 0x20u) == 0u) {
        for (;;) {
            ++index;
            if (index == count) {
                G[2] = 0xFFFFFFFFu;
                return;
            }
            if (load8(self + 0x20u + index) != 0u) break;
        }
        if (static_cast<s32>(index) < 0) {
            G[2] = 0xFFFFFFFFu;
            return;
        }
    }
    u32 node = word(rt, self + (index << 2));
    s32 greatest = -1;
    while (node != 0u) {
        const u32 element = word(rt, node);
        node = word(rt, node + 8u);
        const s32 id = static_cast<s32>(load16(element));
        if (id > greatest) greatest = id;
    }
    G[2] = greatest >= 0 ? static_cast<u32>(greatest + 1) : 0xFFFFFFFFu;
}
// Resolves a4/a5 through the two globals at 0x08CB6910 and 0x08CB6914: 0x08B71B30(a0, a1, low, high) answers a code that
// is negative for the failure path, where 0x08B71DC8(self, a1) is returned as it is; otherwise 0x08B712B0's offset pair is
// handed to 0x08B71DC8 and the address returned is its result plus 0x80000000.
void func_08B6F110(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 self = G[4];
        const u32 argument = G[5];
        const u32 low = word(rt, 0x08CB6910u);
        const u32 high = word(rt, 0x08CB6914u);
        G[17] = high;
        G[16] = low;
        G[19] = argument;
        G[18] = self;
        G[6] = low;
        G[7] = high;
        call_here(rt, ctx, 0x08B71B30u);
        G[6] = low;
        G[7] = high;
        G[4] = self;
        G[5] = argument;
        if (static_cast<s32>(G[2]) < 0) {
            call_here(rt, ctx, 0x08B71DC8u);
        } else {
            call_here(rt, ctx, 0x08B712B0u);
            G[4] = G[2];
            G[5] = G[3];
            call_here(rt, ctx, 0x08B71DC8u);
            G[2] += 0x80000000u;
        }
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    G[19] = s3;
}
// Compares two keys a1 and a2 under the sequence this object carries at +0x10 (its field at bits 3..10): 0x08B75EDC maps
// that field, 0x08B75DA0 writes each key's +8 word into the frame (sp+0 for a1, sp+4 for a2), and the two words decide:
// 1 when the second is below the first, 0 when the first is below the second, -1 when they are equal.
void func_08B760A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[6]; G[18] = G[5]; G[16] = G[4]; G[5] = G[16]; G[4] = word(rt, G[4] + 0x10u); G[4] = (G[4] >> 3) & 0xFFu; call_here(rt, ctx, 0x08B75EDCu); G[4] = word(rt, G[16] + 0x10u); G[6] = G[18] + 8u; G[5] = G[2]; G[4] = (G[4] >> 3) & 0xFFu; G[7] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08B75DA0u); G[4] = word(rt, G[16] + 0x10u); G[5] = G[17]; G[6] = G[19] + 8u; G[4] = (G[4] >> 3) & 0xFFu; G[7] = frame.at(4u); call_here(rt, ctx, 0x08B75DA0u); G[5] = word(rt, frame.at(0u)); G[4] = word(rt, frame.at(4u)); G[2] = G[4] < G[5] ? 1u : 0u; G[3] = 1u; if (G[2] == 0u) { G[2] = G[5] < G[4] ? 1u : 0u; G[3] = 0xFFFFFFFFu; if (G[2] == 0u) G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// The range a0..a1-1 stepped by 4 with the two words of a2: the callable at a2+0 and a2+4, whose bit 0 selects the indirect
// form (the word at a0 + (a2+4 >> 1) read as an offset into the offset table and added to the callable, then called) or the
// callable itself. v0 = the callable and v1 = the second word, as the original returns them.
void func_08BBB790(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s6 = G[22]; const std::uint32_t s7 = G[23]; { GuestFrame frame(ctx, 0x40u); G[22] = G[5]; G[16] = G[4]; G[17] = word(rt, G[6]); G[23] = word(rt, G[6] + 4u); if (G[4] != G[5]) { G[19] = G[23] & 1u; G[18] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[23]) >> 1); G[3] = G[4]; do { G[4] = G[3] + G[18]; G[2] = G[17]; if (G[19] != 0u) { G[2] = word(rt, G[4]); G[2] += G[17]; G[2] = word(rt, G[2]); } call_here(rt, ctx, G[2]); G[3] = G[16] + 4u; G[16] = G[3]; } while (G[22] != G[3]); } G[2] = G[17]; G[3] = G[23]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[22] = s6; G[23] = s7; }
void func_08BC1F40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC5270u; G[18] = frame.at(4u); G[16] = G[4]; G[6] = frame.at(1u); G[4] = G[18]; G[17] = word(rt, G[16] + 4u); put(rt, G[16], G[2]); if (G[17] != 0u) { G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08B93CD8u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08BC1CB4u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D75298u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B93554u); } } G[2] = 0x08CC5288u; put(rt, G[16], G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08C2B458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[17] = word(rt, G[4]); G[19] = G[4]; if (G[17] != G[4]) { G[16] = G[17] + 0xCu; do { G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[17] + 0xCu); G[6] = frame.at(0u); G[18] = word(rt, G[17]); call_here(rt, ctx, 0x08C2AA40u); G[5] = word(rt, G[16] + 8u); G[2] = word(rt, G[17] + 0xCu); G[6] = 4u; G[16] = G[17] + 8u; G[5] -= G[2]; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[5]) >> 2); G[4] = G[2]; G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); G[4] = G[16]; call_here(rt, ctx, 0x08A69D68u); G[4] = G[17]; G[5] = 0x18u; G[6] = 4u; G[17] = G[18]; call_here(rt, ctx, 0x08A5BC54u); G[16] = G[17] + 0xCu; } while (G[18] != G[19]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C323EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = G[5]; G[5] = frame.at(0u); G[16] = G[6]; G[19] = frame.at(8u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31AD8u); G[17] = word(rt, G[16]); G[4] = G[18]; if (G[17] == 0u) { G[5] = load16(frame.at(0u)); G[4] = G[19]; call_here(rt, ctx, 0x08C31490u); G[4] = G[16]; if (G[16] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[5] = load16(frame.at(0u)); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C31490u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C3267C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = G[5]; G[5] = frame.at(0u); G[16] = G[6]; G[19] = frame.at(8u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31B5Cu); G[17] = word(rt, G[16]); G[4] = G[18]; if (G[17] == 0u) { G[5] = sext(load16(frame.at(0u)), 16); G[4] = G[19]; call_here(rt, ctx, 0x08C31550u); G[4] = G[16]; if (G[16] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[5] = sext(load16(frame.at(0u)), 16); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C31550u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C32724(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[4] = G[5]; G[5] = frame.at(0u); G[16] = G[6]; G[19] = frame.at(8u); G[18] = frame.at(4u); call_here(rt, ctx, 0x08C31C64u); G[17] = word(rt, G[16]); G[4] = G[18]; if (G[17] == 0u) { G[5] = sext(load8(frame.at(0u)), 8); G[4] = G[19]; call_here(rt, ctx, 0x08C31598u); G[4] = G[16]; if (G[16] != G[19]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = word(rt, G[17]); G[5] = sext(load8(frame.at(0u)), 8); G[16] = word(rt, G[2] + 0xF4u); call_here(rt, ctx, 0x08C31598u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C328B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[6]; G[7] = 0x10u; G[17] = G[4]; G[16] = G[5]; G[5] = 0u; G[6] = word(rt, G[4] + 8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A950D0u); G[2] = word(rt, frame.at(0u)); G[16] = word(rt, G[16] + 4u); G[4] = 0x08CB30B0u; G[18] = word(rt, G[17] + 8u); G[17] = word(rt, G[2] + 0x14u); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[4] = G[16]; G[5] = G[17]; G[2] = word(rt, G[3] + 0x110u); G[6] = G[18]; call_here(rt, ctx, G[2]); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C52670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[5]; G[17] = G[4]; G[16] = G[7]; ctx.fpr[12] = float_at(rt, G[4] + 4u); call_here(rt, ctx, 0x08C5250Cu); ctx.fpr[12] = ctx.fpr[0]; put_float(rt, G[16], ctx.fpr[0]); call_here(rt, ctx, 0x08B499B8u); ctx.fpr[1] = 0.0f; if (ctx.fpr[0] == ctx.fpr[1]) { put_float(rt, G[18], ctx.fpr[1]); ctx.fpr[13] = float_at(rt, G[17] + 0x20u); ctx.fpr[12] = float_at(rt, G[17] + 0x18u); call_here(rt, ctx, 0x08B4A430u); put_float(rt, G[19], ctx.fpr[0]); } else { ctx.fpr[12] = float_at(rt, G[17] + 0x1Cu); ctx.fpr[13] = float_at(rt, G[17] + 0x10u); ctx.fpr[12] = -ctx.fpr[12]; call_here(rt, ctx, 0x08B4A430u); put_float(rt, G[18], ctx.fpr[0]); ctx.fpr[12] = float_at(rt, G[17] + 8u); ctx.fpr[13] = float_at(rt, G[17]); ctx.fpr[12] = -ctx.fpr[12]; call_here(rt, ctx, 0x08B4A430u); put_float(rt, G[19], ctx.fpr[0]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C52718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7]; G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; ctx.fpr[12] = float_at(rt, G[4] + 8u); ctx.fpr[12] = -ctx.fpr[12]; call_here(rt, ctx, 0x08C5250Cu); ctx.fpr[12] = ctx.fpr[0]; put_float(rt, G[16], ctx.fpr[0]); call_here(rt, ctx, 0x08B499B8u); ctx.fpr[1] = 0.0f; if (ctx.fpr[0] == ctx.fpr[1]) { put_float(rt, G[18], ctx.fpr[1]); ctx.fpr[12] = float_at(rt, G[17] + 0xCu); ctx.fpr[13] = float_at(rt, G[17] + 0x10u); ctx.fpr[12] = -ctx.fpr[12]; call_here(rt, ctx, 0x08B4A430u); put_float(rt, G[19], ctx.fpr[0]); } else { ctx.fpr[12] = float_at(rt, G[17] + 0x14u); ctx.fpr[13] = float_at(rt, G[17] + 0x20u); call_here(rt, ctx, 0x08B4A430u); put_float(rt, G[18], ctx.fpr[0]); ctx.fpr[13] = float_at(rt, G[17]); ctx.fpr[12] = float_at(rt, G[17] + 4u); call_here(rt, ctx, 0x08B4A430u); put_float(rt, G[19], ctx.fpr[0]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08C550E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0xCu; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B65660u); G[2] = 0x08CDB0E0u; G[3] = word(rt, G[2] + 4u); G[5] = word(rt, G[2] + 0xCu); store8(G[17] + 0x74u, 0u); G[4] = word(rt, G[3] - 0xCu); put(rt, G[16] + 4u, 0u); G[4] = G[16] + G[4]; G[3] = word(rt, G[5] - 0xCu); G[6] = word(rt, G[2] + 0x10u); G[5] = word(rt, G[2] + 8u); G[3] = G[16] + G[3]; G[2] = 0x08CDB120u; put(rt, G[4], G[5]); put(rt, G[3] + 8u, G[6]); G[3] = 0x08CDB134u; put(rt, G[16] + 8u, G[2]); G[2] = 0x08CDB10Cu; put(rt, G[17] + 0x84u, 0u); put(rt, G[16], G[2]); put(rt, G[16] + 0xCu, G[3]); put(rt, G[17] + 0x70u, 0u); store8(G[17] + 0x75u, 0u); put(rt, G[17] + 0x78u, 0u); put(rt, G[17] + 0x7Cu, 0u); put(rt, G[17] + 0x80u, 0u); } G[16] = s0; G[17] = s1; }
void func_08C575B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[6] = 0u; G[4] = frame.at(0u); G[16] = G[5]; G[5] = G[17]; call_here(rt, ctx, 0x08C55FDCu); G[2] = load8(frame.at(0u)); bool fail; if (G[2] == 0u) fail = G[16] == 0u; else if (G[16] == 0u) fail = true; else { G[3] = word(rt, G[17]); G[5] = G[16]; G[2] = word(rt, G[3] - 0xCu); G[2] = G[17] + G[2]; G[4] = word(rt, G[2] + 0x78u); call_here(rt, ctx, 0x08B6065Cu); fail = G[2] == 0u; } if (fail) { G[2] = word(rt, G[17]); G[4] = word(rt, G[2] - 0xCu); G[4] += G[17]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 4u; call_here(rt, ctx, 0x08C54CFCu); } G[2] = G[17]; } G[16] = s0; G[17] = s1; }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_207
} // namespace gt::game

#define HOT207(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_207::name, gt::ReturnKind::kind)
HOT207(0x0883BAA0u, func_0883BAA0, Word);
HOT207(0x08A26340u, func_08A26340, Word);
// HOT207(0x088B276Cu, func_088B276C, Word);  // no comparable synthetic case yet
HOT207(0x08BAD614u, func_08BAD614, Word);
// HOT207(0x08C5A7B0u, func_08C5A7B0, Word);  // no comparable synthetic case yet
HOT207(0x08A281F4u, func_08A281F4, Word);
HOT207(0x08A2829Cu, func_08A2829C, Word);
HOT207(0x08A28344u, func_08A28344, Word);
HOT207(0x08A283ECu, func_08A283EC, Word);
HOT207(0x08A28494u, func_08A28494, Word);
HOT207(0x08A2853Cu, func_08A2853C, Word);
HOT207(0x08A285E4u, func_08A285E4, Word);
HOT207(0x08A28734u, func_08A28734, Word);
HOT207(0x08A287DCu, func_08A287DC, Word);
HOT207(0x08A2899Cu, func_08A2899C, Word);
HOT207(0x08A28A44u, func_08A28A44, Word);
HOT207(0x08A28AECu, func_08A28AEC, Word);
HOT207(0x08A28B94u, func_08A28B94, Word);
HOT207(0x08A28C3Cu, func_08A28C3C, Word);
HOT207(0x08A28EC0u, func_08A28EC0, Word);
HOT207(0x08A28F68u, func_08A28F68, Word);
HOT207(0x08A29010u, func_08A29010, Word);
HOT207(0x08BB0360u, func_08BB0360, Word);
HOT207(0x08BB04B4u, func_08BB04B4, Word);
HOT207(0x08BC0554u, func_08BC0554, Word);
HOT207(0x08BC06A8u, func_08BC06A8, Word);
HOT207(0x08BC7138u, func_08BC7138, Word);
HOT207(0x08BC77F4u, func_08BC77F4, Word);
HOT207(0x08A27808u, func_08A27808, Word);
HOT207(0x08A3119Cu, func_08A3119C, Word);
HOT207(0x08A6B640u, func_08A6B640, Word);
HOT207(0x08A89E08u, func_08A89E08, Word);
// HOT207(0x088B4E94u, func_088B4E94, Word);  // no comparable synthetic case yet
// HOT207(0x088C3548u, func_088C3548, Word);  // no comparable synthetic case yet
// HOT207(0x088C4868u, func_088C4868, Word);  // no comparable synthetic case yet
// HOT207(0x08C5A86Cu, func_08C5A86C, Word);  // no comparable synthetic case yet
// HOT207(0x08C5E120u, func_08C5E120, Word);  // no comparable synthetic case yet
// HOT207(0x08C5E1DCu, func_08C5E1DC, Word);  // no comparable synthetic case yet
// HOT207(0x08A3FAD8u, func_08A3FAD8, Word);  // no comparable synthetic case yet
HOT207(0x08B92DB0u, func_08B92DB0, Word);
HOT207(0x08BE9B60u, func_08BE9B60, Word);
// HOT207(0x08C32494u, func_08C32494, Word);  // no comparable synthetic case yet
HOT207(0x08C700E8u, func_08C700E8, Word);
HOT207(0x08C301B0u, func_08C301B0, Word);
HOT207(0x08C345A8u, func_08C345A8, Word);
// HOT207(0x08A3FCB0u, func_08A3FCB0, Word);  // no comparable synthetic case yet
// HOT207(0x08C327CCu, func_08C327CC, Word);  // no comparable synthetic case yet
HOT207(0x08C70190u, func_08C70190, Word);
HOT207(0x08C3ED78u, func_08C3ED78, Word);
HOT207(0x0880AD64u, func_0880AD64, Word);
HOT207(0x0880C134u, func_0880C134, Word);
HOT207(0x08818168u, func_08818168, Word);
HOT207(0x0882BC68u, func_0882BC68, Word);
HOT207(0x0882BD10u, func_0882BD10, Word);
HOT207(0x0882BDB8u, func_0882BDB8, Word);
// HOT207(0x0885765Cu, func_0885765C, Word);  // no comparable synthetic case yet
HOT207(0x088788A4u, func_088788A4, Word);
// HOT207(0x08878A18u, func_08878A18, Word);  // no comparable synthetic case yet
// HOT207(0x08878AC0u, func_08878AC0, Word);  // no comparable synthetic case yet
HOT207(0x08884BD8u, func_08884BD8, Word);
HOT207(0x08884EF8u, func_08884EF8, Word);
HOT207(0x08891D60u, func_08891D60, Word);
// HOT207(0x08896BE0u, func_08896BE0, Word);  // no comparable synthetic case yet
HOT207(0x088A5C18u, func_088A5C18, Word);
HOT207(0x088B260Cu, func_088B260C, Word);
HOT207(0x088CBBC8u, func_088CBBC8, Word);
// HOT207(0x088DE348u, func_088DE348, Word);  // no comparable synthetic case yet
HOT207(0x088F3564u, func_088F3564, Word);
HOT207(0x088FE470u, func_088FE470, Word);
HOT207(0x08900F94u, func_08900F94, Word);
// HOT207(0x08958D50u, func_08958D50, Word);  // no comparable synthetic case yet
HOT207(0x0898D484u, func_0898D484, Word);
HOT207(0x089A41A8u, func_089A41A8, Word);
HOT207(0x089AC200u, func_089AC200, Word);
HOT207(0x089BD844u, func_089BD844, Word);
HOT207(0x089BFA78u, func_089BFA78, Word);
HOT207(0x089F9ED4u, func_089F9ED4, Word);
HOT207(0x08A24D04u, func_08A24D04, Word);
HOT207(0x08A38B2Cu, func_08A38B2C, Word);
HOT207(0x08A41824u, func_08A41824, Word);
HOT207(0x08A4E58Cu, func_08A4E58C, Word);
HOT207(0x08A5058Cu, func_08A5058C, Word);
// HOT207(0x08A99728u, func_08A99728, Word);  // no comparable synthetic case yet
HOT207(0x08AB930Cu, func_08AB930C, Word);
HOT207(0x08AC2730u, func_08AC2730, Word);
// HOT207(0x08ACBC78u, func_08ACBC78, Word);  // no comparable synthetic case yet
HOT207(0x08ADDD88u, func_08ADDD88, Word);
// HOT207(0x08B0E4B8u, func_08B0E4B8, Float);  // no comparable synthetic case yet
HOT207(0x08B12CA8u, func_08B12CA8, Word);
HOT207(0x08B18264u, func_08B18264, Word);
HOT207(0x08B1A904u, func_08B1A904, Word);
HOT207(0x08B1BB44u, func_08B1BB44, Word);
HOT207(0x08B23DA8u, func_08B23DA8, Word);
HOT207(0x08B2B828u, func_08B2B828, Word);
HOT207(0x08B3F210u, func_08B3F210, Word);
HOT207(0x08B3F2B8u, func_08B3F2B8, Word);
HOT207(0x08B3F3D0u, func_08B3F3D0, Word);
HOT207(0x08B6F110u, func_08B6F110, Word);
HOT207(0x08B760A8u, func_08B760A8, Word);
// HOT207(0x08BBB790u, func_08BBB790, DoubleWord);  // no comparable synthetic case yet
HOT207(0x08BC1F40u, func_08BC1F40, Word);
// HOT207(0x08C2B458u, func_08C2B458, Word);  // no comparable synthetic case yet
// HOT207(0x08C323ECu, func_08C323EC, Word);  // no comparable synthetic case yet
// HOT207(0x08C3267Cu, func_08C3267C, Word);  // no comparable synthetic case yet
// HOT207(0x08C32724u, func_08C32724, Word);  // no comparable synthetic case yet
// HOT207(0x08C328B4u, func_08C328B4, Word);  // no comparable synthetic case yet
HOT207(0x08C52670u, func_08C52670, Word);
HOT207(0x08C52718u, func_08C52718, Word);
HOT207(0x08C550E4u, func_08C550E4, Word);
HOT207(0x08C575B8u, func_08C575B8, Word);
