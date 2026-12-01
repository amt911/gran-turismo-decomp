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
// Pending flush of the object at a0. When the byte at +0x6B is set it is cleared, 0x088963F0 runs on word(+0x24), then
// 0x08890D80 runs on the slot at self + 4 * word(+0x70) (its +0x44 word, the owner's +0xF4 word, +4, +0x18 and a1 & 0xFF),
// then 0x088DA788 on +4 and +0x18. If that result's byte at +0x199 is 0 and a1 & 0xFF is set, +0x6C becomes 1 (v0 = 1);
// otherwise the slot's +0x50 word becomes 0x481907FF (v0 = 0x481907FF). With the byte clear, v0 = 0.
void func_08891D60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 flag = G[5] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const u32 self = G[4];
    G[2] = load8(self + 0x6Bu);
    if (G[2] != 0u) {
        store8(self + 0x6Bu, 0u);
        call_args(rt, ctx, 0x088963F0u, {word(rt, self + 0x24u)});
        const u32 owner = word(rt, self + 0x24u);
        const u32 index = word(rt, self + 0x70u);
        call_args(rt, ctx, 0x08890D80u,
                  {word(rt, self + 4u * index + 0x44u), word(rt, owner + 0xF4u), word(rt, self + 4u),
                   word(rt, self + 0x18u), flag});
        const u32 link = call_args(rt, ctx, 0x088DA788u, {word(rt, self + 4u), word(rt, self + 0x18u)});
        G[3] = load8(link + 0x199u);
        if (G[3] == 0u && flag != 0u) {
            store8(self + 0x6Cu, 1u);
            G[2] = 1u;
        } else {
            const u32 at = self + 4u * word(rt, self + 0x70u);
            G[3] = at;
            put(rt, at + 0x50u, 0x481907FFu);
            G[2] = 0x481907FFu;
        }
    }
}
void func_08896BE0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC1F60u; G[16] = G[4]; G[18] = G[16] + 0x8Cu; G[17] = G[16] + 0xD0u; put(rt, G[4], G[2]); G[4] = G[4] + 0xDCu; call_here(rt, ctx, 0x08B1C950u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xD0u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xD0u, 0u); } G[4] = G[16] + 0x98u; call_here(rt, ctx, 0x08B1C950u); G[3] = word(rt, G[18] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x8Cu); call_here(rt, ctx, G[2]); put(rt, G[18] + 4u, 0u); put(rt, G[16] + 0x8Cu, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08898F78u); G[4] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B64654u); }
// Table reset and copy: clears the three halfwords of each of the 12 slots at a1 (+4, +0x1C, +0x34), stores the table count
// (word at *a0 + 0x4C8 + 0x1C30) at a1, then, while count + 1 is positive, converts each table float (x 3.6, toward zero)
// into the halfwords at a1 + 4, + 0x1C and + 0x34, advancing a1 by 2 per entry. v0 = count + 1 without a copy, else 0.
void func_088A5C18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = word(rt, G[4]); G[6] = 0u; G[4] = G[5]; G[3] = word(rt, G[2] + 0x4C8u); G[7] = 0xCu; G[8] = G[3] + 0x1C30u; do { G[6] += 1u; store16(G[4] + 4u, 0u); store16(G[4] + 0x1Cu, 0u); store16(G[4] + 0x34u, 0u); G[4] += 2u; } while (G[6] != G[7]); G[3] = word(rt, G[8]); put(rt, G[5], G[3]); G[2] = word(rt, G[8]) + 1u; G[6] = G[8]; if (static_cast<std::int32_t>(G[2]) <= 0) return; G[4] = G[8]; G[7] = 0u; G[1] = 0x40666666u; ctx.fpr[1] = std::bit_cast<float>(G[1]); do { ctx.fpr[0] = float_at(rt, G[6] + 0x54u); G[7] += 1u; G[6] += 4u; ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]); G[2] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[2]); store16(G[5] + 4u, G[2]); G[3] = load16(G[4] + 4u); store16(G[5] + 0x1Cu, G[3]); G[2] = load16(G[4] + 0x18u); G[4] += 2u; store16(G[5] + 0x34u, G[2]); G[2] = word(rt, G[8]) + 1u; G[2] = static_cast<std::int32_t>(G[7]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[5] += 2u; } while (G[2] != 0u); }
// Pending pair at +0x328: when that byte is set, 0x08BB0C98 runs on words +0x2E4 and +0x2EC with the record 0x088B46A8 at
// sp+0x10 (sp+0x14 = 0); the results are kept at sp+0x18..0x24. Then the virtual +0x14 of word(+8) runs on that object,
// 0x088B243C on the object, and 0x08BB0C98 again on words +0x2EC / +0x2E4 with the record 0x088B4640 at sp.
// The last call's v0 / v1 stay. With the byte clear, v0 = 0.
void func_088B260C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    GuestFrame frame(ctx, 0x40u);
    G[6] = frame.at(0x10u);
    G[2] = load8(self + 0x328u);
    if (G[2] != 0u) {
        put(rt, frame.at(0x10u), 0x088B46A8u);
        put(rt, frame.at(0x14u), 0u);
        G[4] = word(rt, self + 0x2E4u);
        G[5] = word(rt, self + 0x2ECu);
        call_here(rt, ctx, 0x08BB0C98u);
        put(rt, frame.at(0x18u), G[2]);
        put(rt, frame.at(0x1Cu), G[3]);
        put(rt, frame.at(0x20u), G[2]);
        put(rt, frame.at(0x24u), G[3]);
        const u32 object = word(rt, self + 8u);
        G[5] = object;
        G[2] = word(rt, object);
        G[3] = word(rt, G[2] + 0x14u);
        G[4] = object;
        call_here(rt, ctx, G[3]);
        ctx.fpr[12] = ctx.fpr[0];
        G[4] = self;
        call_here(rt, ctx, 0x088B243Cu);
        G[5] = word(rt, self + 0x2ECu);
        G[4] = word(rt, self + 0x2E4u);
        G[2] = 0x088B4640u;
        G[6] = frame.at(0u);
        put(rt, frame.at(0u), G[2]);
        put(rt, frame.at(4u), 0u);
        call_here(rt, ctx, 0x08BB0C98u);
        put(rt, frame.at(8u), G[2]);
        put(rt, frame.at(0xCu), G[3]);
        put(rt, frame.at(0x20u), G[2]);
        put(rt, frame.at(0x24u), G[3]);
    }
}
// Resets two record tables of the object at a0: word +0x2C = -1; 36 records of 0x28 bytes from +0x30 (words +8..+0x1C
// zeroed, then the record's words +0x50, +0x54 and +0x58 zeroed); then 36 records of 0x24 bytes from +0x64C (words -0xC..+8
// zeroed, float 1.0 at +0x65C, words +0x658 and +0x660 zeroed); word +0x63C = 0.
void func_088CBBC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    put(rt, self + 0x2Cu, 0xFFFFFFFFu);
    u32 record = self;
    u32 slot = self + 0x30u;
    for (u32 n = 0u; n != 36u; ++n) {
        for (u32 off = 8u; off <= 0x1Cu; off += 4u) put(rt, slot + off, 0u);
        slot += 0x28u;
        put(rt, record + 0x50u, 0u);
        put(rt, record + 0x54u, 0u);
        put(rt, record + 0x58u, 0u);
        record += 0x28u;
    }
    ctx.fpr[0] = std::bit_cast<float>(0x3F800000u);
    record = self;
    u32 slot2 = self + 0x64Cu;
    for (u32 n = 0u; n != 36u; ++n) {
        put(rt, slot2 - 0xCu, 0u);
        put(rt, slot2 - 8u, 0u);
        put(rt, slot2 - 4u, 0u);
        put(rt, slot2, 0u);
        put(rt, slot2 + 4u, 0u);
        put(rt, slot2 + 8u, 0u);
        slot2 += 0x24u;
        put_float(rt, record + 0x65Cu, ctx.fpr[0]);
        put(rt, record + 0x660u, 0u);
        put(rt, record + 0x658u, 0u);
        record += 0x24u;
    }
    put(rt, self + 0x63Cu, 0u);
    G[2] = slot2;
    G[3] = record;
}
void func_088DE348(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = word(rt, G[4] + 0x640u); call_here(rt, ctx, 0x088E4AA8u); if (G[2] != 0u) { G[4] = word(rt, G[17] + 0x640u); call_here(rt, ctx, 0x088E59A0u); } G[4] = G[17]; call_here(rt, ctx, 0x088DA168u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = word(rt, G[17] + 0x148u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x70u); G[16] = word(rt, G[17] + 0x640u); call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x088E49D0u); G[16] = word(rt, G[17] + 0x640u); G[5] = 1u; G[6] = 0u; G[4] = G[17]; call_here(rt, ctx, 0x088DE24Cu); G[4] = G[16]; call_here(rt, ctx, 0x088E57CCu); G[4] = G[17]; G[5] = 1u; G[6] = 0u; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x088D9BBCu); }
// Float shift for a1 = n (n < 4: nothing, v0 = 1). top = a2 + 12n. Copies 3n - 9 floats downwards (source top-16-4k,
// destination top-4-4k), stores f1 = [top-4], f2 = [top-12], f3 = [top-8] at a2 +0x20, +0x18, +0x1C. Then with
// base = a3 + 8n it copies 2n - 6 floats downwards (source base-12-4k, destination base-4-4k) and stores [base-4] and
// [base-8] at a3 +0x14 and +0x10. Left in the registers: v0 = a3 + 24, t0 = a3 + 16 (the a3 + 8n base has moved).
void func_088F3564(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = static_cast<std::int32_t>(G[5]) < 4 ? 1u : 0u; G[2] = G[5] << 2; if (static_cast<std::int32_t>(G[5]) < 4) return; G[3] = G[5] << 4; G[9] = G[5] << 1; G[3] -= G[2]; G[4] = G[9] + G[5]; G[3] += G[6]; G[4] -= 9u; ctx.fpr[1] = float_at(rt, G[3] - 4u); ctx.fpr[3] = float_at(rt, G[3] - 8u); G[2] = G[3] - 0xCu; ctx.fpr[2] = float_at(rt, G[3] - 0xCu); if (static_cast<std::int32_t>(G[4]) > 0) { G[8] = 0u; do { G[2] -= 4u; ctx.fpr[0] = float_at(rt, G[2]); G[3] -= 4u; G[8] += 1u; put_float(rt, G[3], ctx.fpr[0]); } while (G[8] != G[4]); } G[2] = G[5] << 3; G[2] += G[7]; put_float(rt, G[6] + 0x20u, ctx.fpr[1]); G[4] = G[9] - 6u; G[8] = G[2] - 8u; put_float(rt, G[6] + 0x18u, ctx.fpr[2]); put_float(rt, G[6] + 0x1Cu, ctx.fpr[3]); ctx.fpr[1] = float_at(rt, G[2] - 4u); ctx.fpr[2] = float_at(rt, G[2] - 8u); if (static_cast<std::int32_t>(G[4]) > 0) { G[3] = 0u; do { G[8] -= 4u; ctx.fpr[0] = float_at(rt, G[8]); G[2] -= 4u; G[3] += 1u; put_float(rt, G[2], ctx.fpr[0]); } while (G[3] != G[4]); } put_float(rt, G[7] + 0x14u, ctx.fpr[1]); put_float(rt, G[7] + 0x10u, ctx.fpr[2]); }
// Entry lookup: count = 0x088FAF74(word(a0)). For index a1 with 0 <= index < count, 0x088FAF9C(word(a0), index) gives the
// entry; its three words are copied to a2, a3 gets 0 at +0 and +8 and (fourth float of the entry + pi) at +4.
// Returns 1; otherwise nothing is written and 0 is returned.
void func_088FE470(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 list = G[4];
    const s32 index = static_cast<s32>(G[5]);
    const u32 out = G[6];
    const u32 pad = G[7];
    const s32 count = static_cast<s32>(call_args(rt, ctx, 0x088FAF74u, {word(rt, list)}));
    if (index >= 0 && index < count) {
        const u32 entry = call_args(rt, ctx, 0x088FAF9Cu, {word(rt, list), static_cast<u32>(index)});
        put(rt, out, word(rt, entry));
        put(rt, out + 4u, word(rt, entry + 4u));
        put(rt, out + 8u, word(rt, entry + 8u));
        put(rt, pad, 0u);
        const float pi = std::bit_cast<float>(0x40490FDBu);
        const float fourth = float_at(rt, entry + 0xCu);
        put(rt, pad + 8u, 0u);
        ctx.fpr[1] = pi;
        ctx.fpr[0] = fourth + pi;
        put_float(rt, pad + 4u, ctx.fpr[0]);
        G[2] = 1u;
    } else {
        G[2] = 0u;
    }
}
// Binary search over the 0x28-byte entries of the table at word(a0+0x58) (key float at +0x24, relative to the first key).
// f12 is shifted by the float at +0x14 when negative; a key that is negative is shifted the same way. The search runs for
// the first entry whose key is not below f12. Fewer than two entries: v0 = 0. Otherwise v0 = the last low index - 1.
void func_08900F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = G[4];
    const u32 table = word(rt, self + 0x58u);
    G[8] = table;
    const s32 count = static_cast<s32>(word(rt, self + 0x54u));
    G[6] = static_cast<u32>(count);
    ctx.fpr[1] = 0.0f;
    ctx.fpr[2] = float_at(rt, table + 0x24u);
    float x = ctx.fpr[12] - ctx.fpr[2];
    if (x < ctx.fpr[1]) {
        ctx.fpr[0] = float_at(rt, self + 0x14u);
        x += ctx.fpr[0];
    }
    if (count < 2) {
        G[2] = 0u;
        G[3] = 0u;
    } else {
        s32 high = count;
        s32 low = 1;
        s32 mid = 0;
        ctx.fpr[3] = ctx.fpr[1];
        do {
            mid = (high + low) / 2;
            ctx.fpr[0] = float_at(rt, table + 40u * static_cast<u32>(mid) + 0x24u);
            ctx.fpr[1] = ctx.fpr[0] - ctx.fpr[2];
            if (ctx.fpr[1] < ctx.fpr[3]) {
                ctx.fpr[0] = float_at(rt, self + 0x14u);
                ctx.fpr[1] += ctx.fpr[0];
            }
            if (ctx.fpr[1] < x) {
                low = mid + 1;
            } else {
                high = mid;
            }
        } while (low < high);
        G[2] = static_cast<u32>(low - 1);
        G[3] = G[2];
        G[5] = static_cast<u32>(mid);
        G[6] = static_cast<u32>(high);
        G[7] = static_cast<u32>(low);
    }
    ctx.fpr[12] = x;
}
// Releases a member of the object at a0 (a1 passed on): 0x0894CFF8 gives the info of a0; unless its tag at word(+8)+3
// is 4 and the owner at +0x1C is set, the owner's virtual +8 runs with a0 = owner, a1 = a1, a2 = a 13-word block at
// sp (word 0 = -1, the rest 0). Then 0x089593DC runs on a0 and a1.
void func_08958D50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x50u); G[17] = G[5]; G[16] = G[4]; call_here(rt, ctx, 0x0894CFF8u); G[3] = word(rt, G[2] + 8u); G[2] = 4u; G[4] = sext(load8(G[3] + 3u), 8); G[5] = G[17]; if (G[4] != G[2]) { G[3] = word(rt, G[16] + 0x1Cu); G[6] = frame.at(0u); G[4] = G[3]; if (G[3] != 0u) { G[2] = 0xFFFFFFFFu; put(rt, frame.at(0u), G[2]); for (std::uint32_t off = 4u; off <= 0x30u; off += 4u) put(rt, frame.at(off), 0u); G[2] = word(rt, G[3]); G[3] = word(rt, G[2] + 8u); call_here(rt, ctx, G[3]); } } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089593DCu); } G[16] = s0; G[17] = s1; }
// Init of the object at a0: 0x0896BDF8 on it, vtable 0x08CBC030 at +0 and 0x08CBC26C at +0x38, 0x08984824 on +0xF0 and
// 0x089CC6C0 on +0x1E0, then +0x1F4 = 0x08D74FDC, zeroes at +0x1E4, +0x1EC, +0x1F0 (words) and +0x1E8..+0x1EB (bytes).
// Last, 0x0896A9C4 runs on the object with a1 = a2 = 0, a3 = &256.0f and a4 = &24.0f (both in the frame); its v0 is returned.
void func_0898D484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = G[4];
    call_args(rt, ctx, 0x0896BDF8u, {self});
    put(rt, self, 0x08CBC030u);
    put(rt, self + 0x38u, 0x08CBC26Cu);
    call_args(rt, ctx, 0x08984824u, {self + 0xF0u});
    call_args(rt, ctx, 0x089CC6C0u, {self + 0x1E0u});
    put(rt, self + 0x1F4u, 0x08D74FD0u + 0xCu);
    put(rt, self + 0x1E4u, 0u);
    store8(self + 0x1E8u, 0u);
    store8(self + 0x1E9u, 0u);
    store8(self + 0x1EAu, 0u);
    store8(self + 0x1EBu, 0u);
    put(rt, self + 0x1ECu, 0u);
    put(rt, self + 0x1F0u, 0u);
    put_float(rt, frame.at(4u), 256.0f);
    put_float(rt, frame.at(0u), 24.0f);
    call_args(rt, ctx, 0x0896A9C4u, {self, 0u, 0u, frame.at(4u), frame.at(0u)});
}
void func_089A41A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[5] = G[6]; G[16] = G[4]; G[4] += 0x154u; G[16] += 0x158u; call_here(rt, ctx, 0x08BF6204u); bool ok = false; if (G[16] != G[2]) { G[3] = word(rt, G[2] + 0x14u); G[4] = G[2] + 0x14u; if (G[3] != 0u) { G[2] = word(rt, G[3] + 4u); if (G[2] != 0u) { G[2] = word(rt, G[4]); G[16] = frame.at(4u); if (G[2] != 0u) { G[4] = G[16]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); call_here(rt, ctx, 0x089FE2E0u); G[5] = word(rt, frame.at(4u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); ok = true; } } } } G[2] = ok ? 1u : 0u; } G[16] = s0; G[17] = s1; }
void func_089AC200(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = 0x08CF0000u; G[16] = G[4]; G[4] = 0x08CF4ACCu; call_here(rt, ctx, 0x08B344E0u); G[5] = frame.at(0u); G[2] = load8(G[16] + 0x6Cu); G[4] = G[16]; if (G[2] != 0u) { G[2] = word(rt, G[16]); G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[3] = word(rt, G[2] + 0x108u); put_float(rt, frame.at(0xCu), ctx.fpr[0]); put(rt, frame.at(0u), 0u); put(rt, frame.at(4u), 0u); put(rt, frame.at(8u), 0u); call_here(rt, ctx, G[3]); ctx.fpr[12] = 0.0f; G[2] = 0x08CE0000u; G[3] = 0x08CE0000u; ctx.fpr[13] = ctx.fpr[12]; ctx.fpr[14] = float_at(rt, 0x08CDE764u); ctx.fpr[15] = float_at(rt, 0x08CDE760u); G[4] = G[16]; call_here(rt, ctx, 0x089AC0A0u); } G[2] = word(rt, G[16] + 0x68u); G[5] = G[16]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x089A73B8u); G[4] = 0x08CF4ACCu; call_here(rt, ctx, 0x08B3457Cu); } G[16] = s0; G[17] = s1; }
void func_089BD844(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; G[18] = frame.at(4u); G[4] = G[18]; G[16] = G[7]; if (G[6] == G[2]) { call_here(rt, ctx, 0x089BB3A8u); G[17] = word(rt, frame.at(4u)); G[4] = 0x08CA5CB0u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16]); G[4] = 0x08CA5CA8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x5Cu); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x089BD694u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089BFA78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[4] = G[18]; G[16] = G[5]; G[5] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A85940u); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x089BEE4Cu); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CA5EB4u; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA5EACu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A855E8u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x089BEA14u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089F9ED4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08D74FDCu; G[19] = G[4]; G[18] = G[5]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x089F9E54u); G[16] = word(rt, G[2] + 0xCu); call_here(rt, ctx, 0x089F9E54u); G[17] = G[2] + 4u; G[5] = G[16] + 0x10u; while (G[16] != G[17]) { G[2] = word(rt, G[5] + 4u); if (G[18] == G[2]) { G[4] = G[19]; call_here(rt, ctx, 0x08B855E0u); break; } G[4] = G[16]; call_here(rt, ctx, 0x08B5F100u); G[16] = G[2]; G[5] = G[2] + 0x10u; } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08A24D04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x10u; G[16] = G[4]; call_here(rt, ctx, 0x08AB9270u); G[17] = G[16] + 0x34u; G[4] = G[18]; call_here(rt, ctx, 0x08AB9284u); G[4] = G[17]; call_here(rt, ctx, 0x08AB9284u); G[2] = 0x08D74FDCu; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put(rt, G[16] + 0x68u, G[2]); G[4] = 0u; put_float(rt, G[16] + 0x88u, ctx.fpr[0]); put(rt, G[16] + 0x58u, 0u); put(rt, G[16] + 0x5Cu, 0u); put(rt, G[16] + 0x60u, 0u); put(rt, G[16] + 0x64u, G[2]); put(rt, G[16] + 0x6Cu, 0u); put(rt, G[16] + 0x70u, 0u); put_float(rt, G[16] + 0x74u, ctx.fpr[0]); put(rt, G[16] + 0x78u, 0u); put_float(rt, G[16] + 0x7Cu, ctx.fpr[0]); put_float(rt, G[16] + 0x80u, ctx.fpr[0]); put(rt, G[16] + 0x84u, 0u); call_here(rt, ctx, 0x08ABB9E8u); put(rt, G[16] + 0x58u, G[2]); put(rt, G[18] + 0x10u, G[16]); put(rt, G[17] + 0x10u, G[16]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A38B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ctx.fpr[0] = float_at(rt, G[4] + 0x40u); G[3] = trunc_w_s(ctx.fpr[0]); ctx.fpr[0] = std::bit_cast<float>(G[3]); G[2] = static_cast<std::int32_t>(G[3]) < 0x259 ? 1u : 0u; G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 31); G[4] = static_cast<std::int32_t>(G[3]) < 0x3D ? 1u : 0u; if (G[2] == 0u) { G[2] = 0x88888889u; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[2] = ctx.hi; G[2] += G[3]; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 5); G[2] -= G[5]; G[3] = G[2] << 6; G[2] <<= 2; G[3] -= G[2]; G[2] = G[3]; return; } if (G[4] == 0u) { G[2] = 0x66666667u; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[2] = ctx.hi; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 2); G[2] -= G[5]; G[3] = G[2] << 3; G[2] <<= 1; G[3] = G[2] + G[3]; G[2] = G[3]; return; } G[2] = static_cast<std::int32_t>(G[3]) < 0x1F ? 1u : 0u; G[4] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 31); if (G[2] == 0u) { G[2] = 0x66666667u; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[3])) * static_cast<std::int32_t>(G[2]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[2] = ctx.hi; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] -= G[4]; G[3] = G[2] << 2; G[3] += G[2]; } G[2] = G[3]; }
void func_08A41824(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = frame.at(4u); G[4] = G[18]; G[16] = G[5]; G[5] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A6C410u); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08A40E90u); G[17] = word(rt, frame.at(0u)); G[4] = 0x08CADBFCu; if (G[17] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADC64u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08A6BF80u); G[5] = G[2]; G[4] = G[17] + 0x44u; call_here(rt, ctx, 0x08B855E0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A4E58C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x40u); G[6] &= 0xFFu; G[18] = G[6] ^ 1u; G[6] = G[18]; G[17] = G[4]; G[4] = frame.at(0u); G[16] = G[5]; G[5] = G[17]; call_here(rt, ctx, 0x08A4DEC8u); G[5] = G[16]; G[2] = word(rt, G[17] + 0x58u) & 0x1000u; G[4] = frame.at(0u); if (G[2] != 0u) { call_here(rt, ctx, 0x08A4E198u); G[16] = G[2]; } else { G[4] = G[16]; call_here(rt, ctx, 0x08B35F60u); G[6] = G[2]; G[5] = G[16]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A4E084u); G[16] = G[2]; } G[6] = G[18]; G[4] = G[17]; G[5] = 0u; call_here(rt, ctx, 0x08A4E6F4u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A4DF28u); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A5058C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x08A514DCu); G[16] = word(rt, G[17] + 0xCu); G[4] = G[16] + 0x30u; if (G[16] != 0u) { call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } } G[16] = word(rt, G[17] + 8u); G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08A4FC60u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[2] = word(rt, G[17] + 4u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08C7AC88u); G[2] = word(rt, G[17]); G[4] = G[2]; tail = G[2] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08C7AC88u); }
void func_08A99728(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[19] = G[7] - G[6]; G[17] = G[6]; G[16] = G[7]; G[16] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[16]) ? 1u : 0u; G[20] = G[5]; G[5] = G[19]; G[18] = G[4]; call_here(rt, ctx, 0x08A98C1Cu); G[2] = G[18]; if (G[16] != 0u) { G[16] = G[17] << 2; G[17] = 0u; G[3] = word(rt, G[18]); for (;;) { G[4] = word(rt, G[20] + 0x14u); G[5] = G[17] << 2; G[2] = word(rt, G[3] + 0x14u); G[3] = G[16] + G[4]; G[17] += 1u; G[2] += G[5]; G[16] += 4u; G[4] = G[2]; if (G[2] != G[3]) { G[5] = word(rt, G[3]); call_here(rt, ctx, 0x08A5BAD8u); } if (G[19] == G[17]) break; G[3] = word(rt, G[18]); } G[2] = G[18]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08AB930C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; bool chk = true; if (G[5] != 0u) { G[2] = word(rt, G[5] + 0xA8u); if (G[2] == 0u) { G[4] = word(rt, G[5] + 0x54u); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[17] + 0x10u); store8(G[2] + 0x30u, 0u); G[4] = G[3]; G[5] = word(rt, G[3] + 8u); G[8] = word(rt, G[3] + 0xCu); put(rt, G[2] + 0x28u, G[5]); put(rt, G[2] + 0x2Cu, G[8]); G[2] = word(rt, G[16] + 0xB8u); G[6] = G[2] + 0xFu; G[6] &= ~0xFu; G[5] = G[6]; call_here(rt, ctx, 0x08AB9168u); } } (void)chk; G[25] = word(rt, G[17] + 0x14u); G[5] = G[16]; G[4] = G[17] + 0x14u; if (G[25] != 0u) { G[4] = word(rt, G[4] + 4u); tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, G[25]); }
void func_08AC2730(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[4] = G[5]; G[16] = G[6]; G[17] = word(rt, G[5]); call_here(rt, ctx, 0x08AC26C8u); G[4] = G[2]; G[5] = G[17] + 8u; bool found = false; if (static_cast<std::int32_t>(G[2]) > 0) { G[2] = load8(G[17] + 8u); G[3] = 0u; if (G[16] == G[2]) found = true; else { for (;;) { G[2] = load8(G[5] + 2u); G[3] += 1u; G[5] += G[2]; if (G[4] == G[3]) break; G[2] = load8(G[5]); if (G[16] == G[2]) { found = true; break; } } } } G[4] = G[18]; if (!found) G[5] = 0u; call_here(rt, ctx, 0x08AC26D4u); G[2] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08ACBC78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0u; G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[4]); G[18] = G[2] + 0xA8u; G[4] = G[18]; call_here(rt, ctx, 0x08B34888u); G[4] = word(rt, G[16]); call_here(rt, ctx, 0x08ACBC10u); G[3] = word(rt, G[16]); G[2] = load8(G[3] + 0xA5u); G[5] = G[17]; if (G[2] == 0u) { G[2] = load8(G[3] + 0xA4u); G[4] = G[3]; if (G[2] == 0u) { G[19] = 1u; call_here(rt, ctx, 0x08ACB788u); G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x1Cu); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); G[2] = 1u; store8(G[3] + 0xA5u, G[2]); } } G[4] = G[18]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08ADDD88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D40000u; G[6] = 0x08D40674u; G[8] = G[5]; if (static_cast<std::int32_t>(G[4]) >= 0) { G[2] = word(rt, G[6] + 0x28u) - 1u; G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[4]) ? 1u : 0u; G[3] = G[4] << 8; if (G[2] == 0u) { G[2] = word(rt, G[6] + 0x24u); G[3] = G[2] + G[3]; G[2] = word(rt, G[3] + 0xCu) & 1u; G[5] = G[3]; if (G[2] != 0u) { G[2] = load8(G[3] + 0x8Bu) & 2u; if (G[2] == 0u) { G[2] = G[5]; return; } } } } G[2] = 0x08CE0000u; if (G[8] != 0u) { G[3] = word(rt, 0x08CDFB3Cu) & 2u; G[5] = 0x08C90FE4u; G[7] = 0x08C90FF0u; G[9] = G[4]; G[6] = 0x6Au; if (G[3] != 0u) { G[2] = 0x08CE0000u; G[4] = word(rt, 0x08CDFB44u); call_here(rt, ctx, 0x08AD83B8u); } } G[5] = 0u; G[2] = 0u; } }
void func_08B0E4B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4] + 4u; G[17] = G[4]; G[4] = G[18]; put_float(rt, frame.at(0x10u), ctx.fpr[20]); put_float(rt, frame.at(0x14u), ctx.fpr[21]); call_here(rt, ctx, 0x08B34888u); ctx.fpr[0] = float_at(rt, G[17] + 0x108u); G[16] = word(rt, G[17] + 0xFCu); ctx.fpr[20] = static_cast<float>(static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(ctx.fpr[0]))); while (G[16] != 0u) { G[4] = word(rt, G[16]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x14u); call_here(rt, ctx, G[2]); G[3] = word(rt, G[16] + 8u); ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0]; G[16] = G[3]; } G[4] = word(rt, G[17] + 0x104u); G[1] = 0x3F800000u; ctx.fpr[21] = std::bit_cast<float>(G[1]); ctx.fpr[1] = std::bit_cast<float>(G[4]); if (G[4] != 0u) { ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[4])); ctx.fpr[21] = ctx.fpr[20] / ctx.fpr[0]; } G[4] = G[18]; call_here(rt, ctx, 0x08B34B24u); ctx.fpr[0] = ctx.fpr[21]; ctx.fpr[21] = float_at(rt, frame.at(0x14u)); ctx.fpr[20] = float_at(rt, frame.at(0x10u)); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B12CA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[19] = 0x08D40000u; call_here(rt, ctx, 0x08B104F8u); G[4] = 0x08D477F0u; G[17] = word(rt, G[18] + 0x10u); G[3] = 0xFFFFFFFFu; if (G[17] == 0u) { G[2] = 0x15u; put(rt, G[18] + 4u, G[2]); } else { G[16] = word(rt, G[17]); call_here(rt, ctx, 0x08B344E0u); G[5] = G[17]; G[4] = 0x08D477D4u; call_here(rt, ctx, 0x08B2B800u); G[4] = 0x08D477F0u; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[16]; put(rt, G[18] + 0x10u, 0u); call_here(rt, ctx, 0x08B33A24u); G[4] = G[2]; G[3] = 0u; if (G[2] != 0u) { call_here(rt, ctx, 0x08B1830Cu); G[3] = 0xFFFFFFFFu; put(rt, G[18] + 4u, G[2]); } } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B18264(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; call_here(rt, ctx, 0x08B26AD4u); G[2] = 0x08CD9270u; put(rt, G[17], G[2]); G[4] = G[17] + 0x182Cu; call_here(rt, ctx, 0x08B28D34u); put(rt, G[17] + 0x1858u, 0u); G[6] = G[17] + 0x1864u; G[4] = G[6]; G[2] = word(rt, G[16] + 4u); G[3] = word(rt, G[16]); G[5] = 2u; put(rt, G[17] + 0x1860u, G[2]); put(rt, G[17] + 0x185Cu, G[3]); do { G[5] -= 1u; put(rt, G[4], 0u); put(rt, G[4] + 4u, 0u); G[4] += 8u; } while (G[5] != 0u); G[3] = word(rt, G[17] + 0x1860u); G[2] = 1u; store8(G[17] + 0x28u, G[2]); G[3] >>= 1; put(rt, G[17] + 0x1874u, 0u); put(rt, G[17] + 0x1868u, G[3]); G[4] = word(rt, G[17] + 0x185Cu); G[2] = word(rt, G[6] + 4u); put(rt, G[17] + 0x1870u, G[3]); G[2] = G[4] + G[2]; put(rt, G[17] + 0x186Cu, G[2]); put(rt, G[17] + 0x1864u, G[4]); } G[16] = s0; G[17] = s1; }
void func_08B1A904(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; G[3] = G[5]; if (G[4] == G[2]) { G[5] = 0x08CB5344u; G[4] = 0x08D68A0Cu; G[2] = 0xFFFFu; if (G[3] != G[2]) return; call_here(rt, ctx, 0x08C19C20u); G[4] = 0x08D689E4u; call_here(rt, ctx, 0x08B28DCCu); G[4] = 0x08D689D0u; G[5] = 0x08CB5354u; G[6] = 0u; target = 0x08C19CECu; } else { const bool nz = G[4] != 0u; G[4] = 0x08D70000u; if (nz) return; G[2] = 0xFFFFu; G[4] = 0x08D689D0u; if (G[5] != G[2]) return; call_here(rt, ctx, 0x08C19DB8u); G[4] = 0x08D689E4u; call_here(rt, ctx, 0x08B28DC4u); G[4] = 0x08D68A0Cu; target = 0x08C19C60u; } } jump(ctx, target); }
void func_08B1BB44(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[4]); G[5] = 0x66666667u; G[8] = G[4]; G[4] = G[7] + 1u; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[4])) * static_cast<std::int32_t>(G[5]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[6] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[4]) >> 31); G[11] = word(rt, G[8] + 0xCu); G[9] = word(rt, G[8] + 4u); G[10] = word(rt, G[8] + 8u); G[3] = ctx.hi; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[3] -= G[6]; G[2] = G[3] << 2; G[2] += G[3]; put(rt, G[8] + 0xCu, G[7]); G[7] = G[4] - G[2]; put(rt, G[8] + 0x10u, G[11]); put(rt, G[8], G[7]); for (;;) { G[4] = G[7] + 1u; G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[4]) >> 31); { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[4])) * static_cast<std::int32_t>(G[5]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[3] = ctx.hi; if (G[9] != G[7] && G[10] != G[7] && G[7] != G[11]) break; G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[3] -= G[2]; G[2] = G[3] << 2; G[2] += G[3]; G[7] = G[4] - G[2]; put(rt, G[8], G[7]); } G[3] = word(rt, G[8] + 0x14u); G[2] = 1u; G[2] <<= (G[7] & 31u); G[2] = ~G[2]; G[3] &= G[2]; put(rt, G[8] + 0x14u, G[3]); }
void func_08B23DA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = G[4] + 4u; G[18] = G[4]; G[4] = G[20]; G[19] = G[5]; G[17] = G[7]; G[16] = G[6]; call_here(rt, ctx, 0x08B344E0u); G[5] = word(rt, G[18] + 0x38u); bool call = false; if (G[5] == 0u) G[16] = 0u; else { G[3] = word(rt, G[18] + 0x44u); G[2] = static_cast<std::int32_t>(G[3]) < static_cast<std::int32_t>(G[17]) ? 1u : 0u; G[4] = G[19]; if (G[2] != 0u) call = true; else if (G[3] != G[17]) G[16] = 0u; else { G[2] = word(rt, G[18] + 0x40u); G[2] = G[2] < G[16] ? 1u : 0u; G[16] = 0u; if (G[2] != 0u) call = true; } } if (call) { G[16] = 1u; call_here(rt, ctx, 0x08B23FA0u); if (G[2] == 0u) G[16] = 0u; } G[4] = G[20]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08B2B828(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[2] = word(rt, G[4] + 0x18u); G[3] = word(rt, G[4] + 0x14u); G[2] += G[3]; G[17] = G[4]; if (G[2] != 0u) { G[4] = 0u; G[2] = G[18] + G[4]; do { store8(G[2], 0u); G[4] += 1u; G[2] = word(rt, G[17] + 0x14u); G[3] = word(rt, G[17] + 0x18u); G[2] += G[3]; G[2] = G[4] < G[2] ? 1u : 0u; const bool more = G[2] != 0u; G[2] = G[18] + G[4]; if (!more) break; } while (true); } G[16] = word(rt, G[17] + 0x10u); G[19] = 1u; while (G[16] != 0u) { G[3] = word(rt, G[17]); G[5] = G[16]; G[2] = word(rt, G[3] + 0x10u); G[4] = G[17]; call_here(rt, ctx, G[2]); G[2] += G[18]; store8(G[2], G[19]); G[2] = word(rt, G[16]); G[16] = G[2]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B3F210(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[4] + 0x24u); G[3] = 0u; if (G[7] == 0u) { G[2] = 0u; return; } G[2] = load8(G[4] + 0x20u); G[8] = 0u; G[6] = G[4]; G[3] = 0u; if (G[2] == 0u) { for (;;) { G[3] += 1u; if (G[7] == G[3]) { G[3] = 0u; G[2] = 0u; return; } G[2] = load8(G[6] + 0x21u); G[6] += 1u; if (G[2] != 0u) break; } G[8] = G[3]; if (static_cast<std::int32_t>(G[3]) < 0) { G[3] = 0u; G[2] = 0u; return; } } G[2] = G[8] << 2; G[2] += G[4]; G[4] = word(rt, G[2]); if (G[4] == 0u) { G[3] = 0u; G[2] = 0u; return; } G[3] = word(rt, G[4]); for (;;) { G[2] = word(rt, G[3] + 8u); if (G[5] == G[2]) { G[2] = G[3]; return; } G[4] = word(rt, G[4] + 8u); if (G[4] == 0u) { G[3] = 0u; G[2] = 0u; return; } G[3] = word(rt, G[4]); } }
void func_08B3F2B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[6] = word(rt, G[4] + 0x24u); G[3] = 0u; if (G[6] == 0u) { G[2] = 0u; return; } G[2] = load8(G[4] + 0x20u); G[7] = 0u; G[5] = G[4]; G[3] = 0u; if (G[2] == 0u) { for (;;) { G[3] += 1u; if (G[6] == G[3]) { G[3] = 0u; G[2] = 0u; return; } G[2] = load8(G[5] + 0x21u); G[5] += 1u; if (G[2] != 0u) break; } G[7] = G[3]; if (static_cast<std::int32_t>(G[3]) < 0) { G[3] = 0u; G[2] = 0u; return; } } G[2] = G[7] << 2; G[2] += G[4]; G[4] = word(rt, G[2]); if (G[4] == 0u) { G[3] = 0u; G[2] = 0u; return; } G[3] = word(rt, G[4]); for (;;) { G[2] = load8(G[3] + 4u); if (G[2] != 0u) { G[2] = G[3]; return; } G[4] = word(rt, G[4] + 8u); if (G[4] == 0u) { G[3] = 0u; G[2] = 0u; return; } G[3] = word(rt, G[4]); } }
void func_08B3F3D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, G[4] + 0x28u); G[2] = 4u; G[5] = 0xFFFFFFFFu; if (G[3] == G[2]) { G[2] = G[5]; return; } G[6] = word(rt, G[4] + 0x24u); if (G[6] == 0u) { G[2] = G[5]; return; } G[2] = load8(G[4] + 0x20u); G[7] = 0u; G[3] = G[4]; G[5] = 0u; if (G[2] == 0u) { for (;;) { G[5] += 1u; if (G[6] == G[5]) { G[5] = 0xFFFFFFFFu; G[2] = G[5]; return; } G[2] = load8(G[3] + 0x21u); G[3] += 1u; if (G[2] != 0u) break; } G[7] = G[5]; if (static_cast<std::int32_t>(G[5]) < 0) { G[5] = 0xFFFFFFFFu; G[2] = G[5]; return; } } G[2] = G[7] << 2; G[2] += G[4]; G[4] = word(rt, G[2]); G[6] = 0xFFFFFFFFu; if (G[4] == 0u) { G[5] = 0xFFFFFFFFu; G[2] = G[5]; return; } do { G[3] = word(rt, G[4]); G[4] = word(rt, G[4] + 8u); G[2] = load16(G[3]); G[6] = static_cast<std::int32_t>(G[6]) > static_cast<std::int32_t>(G[2]) ? G[6] : G[2]; } while (G[4] != 0u); G[5] = static_cast<std::int32_t>(G[6]) >= 0 ? G[6] + 1u : 0xFFFFFFFFu; G[2] = G[5]; }
void func_08B6F110(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CB0000u; G[17] = word(rt, 0x08CB6914u); G[16] = word(rt, 0x08CB6910u); G[7] = G[17]; G[6] = G[16]; G[19] = G[5]; G[18] = G[4]; call_here(rt, ctx, 0x08B71B30u); G[6] = G[16]; G[7] = G[17]; G[4] = G[18]; G[5] = G[19]; if (static_cast<std::int32_t>(G[2]) < 0) call_here(rt, ctx, 0x08B71DC8u); else { call_here(rt, ctx, 0x08B712B0u); G[5] = G[3]; G[4] = G[2]; call_here(rt, ctx, 0x08B71DC8u); G[3] = 0x80000000u; G[2] += G[3]; } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B760A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = G[6]; G[18] = G[5]; G[16] = G[4]; G[5] = G[16]; G[4] = word(rt, G[4] + 0x10u); G[4] = (G[4] >> 3) & 0xFFu; call_here(rt, ctx, 0x08B75EDCu); G[4] = word(rt, G[16] + 0x10u); G[6] = G[18] + 8u; G[5] = G[2]; G[4] = (G[4] >> 3) & 0xFFu; G[7] = frame.at(0u); G[17] = G[2]; call_here(rt, ctx, 0x08B75DA0u); G[4] = word(rt, G[16] + 0x10u); G[5] = G[17]; G[6] = G[19] + 8u; G[4] = (G[4] >> 3) & 0xFFu; G[7] = frame.at(4u); call_here(rt, ctx, 0x08B75DA0u); G[5] = word(rt, frame.at(0u)); G[4] = word(rt, frame.at(4u)); G[2] = G[4] < G[5] ? 1u : 0u; G[3] = 1u; if (G[2] == 0u) { G[2] = G[5] < G[4] ? 1u : 0u; G[3] = 0xFFFFFFFFu; if (G[2] == 0u) G[3] = 0u; } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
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
