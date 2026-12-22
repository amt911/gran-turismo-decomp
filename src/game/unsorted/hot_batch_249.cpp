// Hot batch 249: sixty-five- and sixty-six-instruction functions no route reaches, written by hand from `tools.disasm` and
// verified by synthetic cases (variable-length reads, stream reads, destructors and handle-guarded calls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_249 {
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
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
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
// A `jal` with the argument registers set as the original sets them before it (a0-a3, t0-t3 in order).
std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// The same inside a frame of `bytes` (`addiu sp, sp, -bytes; sw ra; jal; ...; jr ra`).
void call_with(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t bytes) {
    GuestFrame frame(ctx, bytes);
    call_here(rt, ctx, target);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// 0x08C0C414 (a0 = the object, a1 = a destination, a2 = a container, t0 = an argument): runs 0x08AA2A30 on t0, resolves
// the two virtual accessors its +0x14/+0x18 and +0x1C/+0x20 pairs select, then has 0x08C0C384 build the destination from
// their results, releases the source smart pointer and tears the temporary down (0x089FA280, 0x089F9B74).
void func_08C0C414(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x24u), G[17]); G[17] = G[4]; G[4] = G[8]; put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); G[18] = G[5]; put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x30u), G[31]); G[16] = G[6]; call_here(rt, ctx, 0x08AA2A30u); G[19] = G[2]; G[5] = word(rt, G[17] + 0x18u); G[16] = word(rt, G[16]); G[6] = word(rt, G[17] + 0x14u); G[4] = sra(G[5], 1); G[3] = G[5] & 1u; G[7] = G[6]; G[4] = G[16] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } else { G[4] = sra(G[5], 1); G[4] = G[16] + G[4]; } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[17] + 0x20u); G[3] = sra(G[2], 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[17] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[17] + 0x1Cu); G[4] = G[3] + G[5]; } G[5] = G[19]; call_here(rt, ctx, G[2]); G[16] = frame.at(4u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x089FA280u); G[4] = frame.at(0u); G[5] = G[16]; call_here(rt, ctx, 0x08C0C384u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x089F9B74u); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// 0x08C6F250 (a0 = the object, a2 = a destination, t0-t3 = the extra arguments): takes a handle for the 0x08CB5818
// table (0x08B79794) and looks the entry up (0x08B35FD8); when it exists it clones the text (0x08B35F60, 0x08B6461C,
// 0x08B7BB6C) and releases the handle, then runs 0x08B37640 with the caller's arguments and frees the temporary.
void func_08C6F250(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = ctx.gpr[4], destination = ctx.gpr[6];
    const std::uint32_t first = ctx.gpr[8], second = ctx.gpr[9], third = ctx.gpr[11];
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x1Cu), ctx.gpr[23]);
    put(rt, frame.at(0x20u), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[22]);
    put(rt, frame.at(0x14u), ctx.gpr[21]);
    put(rt, frame.at(0x10u), ctx.gpr[20]);
    put(rt, frame.at(0x0Cu), ctx.gpr[19]);
    put(rt, frame.at(8u), ctx.gpr[18]);
    put(rt, frame.at(4u), ctx.gpr[17]);
    put(rt, frame.at(0u), ctx.gpr[16]);
    ctx.gpr[23] = object;
    ctx.gpr[21] = destination;
    ctx.gpr[20] = third;
    ctx.gpr[19] = second;
    ctx.gpr[18] = first;
    ctx.gpr[17] = 0u;
    ctx.gpr[4] = 4u;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08B79794u);

    const std::uint32_t handle = ctx.gpr[2];
    ctx.gpr[4] = handle;
    ctx.gpr[5] = 0x08CB5818u;
    ctx.gpr[16] = handle;
    call_here(rt, ctx, 0x08B35FD8u);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = handle;
        call_here(rt, ctx, 0x08B35F60u);
        ctx.gpr[4] = ctx.gpr[2] + 1u;
        call_here(rt, ctx, 0x08B6461Cu);
        const std::uint32_t copy = ctx.gpr[2];
        ctx.gpr[4] = copy;
        ctx.gpr[5] = handle;
        ctx.gpr[17] = copy;
        call_here(rt, ctx, 0x08B7BB6Cu);
        ctx.gpr[4] = 4u;
        ctx.gpr[5] = 0x08CB5818u;
        call_here(rt, ctx, 0x08B79794u);
    }

    ctx.gpr[4] = ctx.gpr[23];
    ctx.gpr[5] = ctx.gpr[21];
    ctx.gpr[6] = ctx.gpr[20];
    ctx.gpr[8] = ctx.gpr[18];
    ctx.gpr[9] = ctx.gpr[19];
    call_here(rt, ctx, 0x08B37640u);
    const std::uint32_t result = ctx.gpr[2];
    ctx.gpr[16] = result;
    ctx.gpr[4] = 4u;
    ctx.gpr[5] = ctx.gpr[17];
    if (ctx.gpr[17] != 0u) {
        call_here(rt, ctx, 0x08B79794u);
        ctx.gpr[4] = ctx.gpr[17];
        call_here(rt, ctx, 0x08B61FC0u);
    }
    ctx.gpr[2] = result;

    ctx.gpr[23] = word(rt, frame.at(0x1Cu));
    ctx.gpr[22] = word(rt, frame.at(0x18u));
    ctx.gpr[21] = word(rt, frame.at(0x14u));
    ctx.gpr[20] = word(rt, frame.at(0x10u));
    ctx.gpr[19] = word(rt, frame.at(0x0Cu));
    ctx.gpr[18] = word(rt, frame.at(8u));
    ctx.gpr[17] = word(rt, frame.at(4u));
    ctx.gpr[16] = word(rt, frame.at(0u));
}
// 0x08C79B94 (a0 = the object, a1 = a three-word block, a2 = a value, a3 = flags): moves the block's words into the
// object and into the heap nodes their prefixes point at (self + the -0xC prefix), then has 0x08C771D4 /
// 0x08C54A7C / 0x08C7835C fix the object up, clearing or setting bit 2 of the +0x14 flags on the way out.
void func_08C79B94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); G[21] = G[5] + 4u; put(rt, frame.at(0x10u), G[20]); G[20] = G[5] + 8u; put(rt, frame.at(0xCu), G[19]); G[19] = G[6]; put(rt, frame.at(8u), G[18]); G[18] = G[7]; put(rt, frame.at(4u), G[17]); G[17] = G[4] + 4u; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0x18u), G[31]); G[10] = word(rt, G[5]); G[3] = word(rt, G[5] + 4u); G[11] = word(rt, G[5] + 0xCu); G[8] = word(rt, G[10] - 0xCu); G[2] = word(rt, G[3] - 0xCu); G[9] = word(rt, G[5] + 8u); G[8] = G[4] + G[8]; G[2] = G[4] + G[2]; put(rt, G[2], G[9]); put(rt, G[4], G[10]); G[4] = G[17]; put(rt, G[8], G[11]); call_here(rt, ctx, 0x08C771D4u); G[2] = word(rt, G[16]); G[5] = G[17]; G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C54A7Cu); G[4] = G[17]; G[5] = G[19]; G[6] = G[18] | 0x10u; call_here(rt, ctx, 0x08C7835Cu); if (G[2] != 0u) { G[2] = word(rt, G[16]); G[5] = 0u; G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08C54CFCu); } else { G[2] = word(rt, G[16]); G[4] = word(rt, G[2] - 0xCu); G[4] = G[16] + G[4]; G[5] = word(rt, G[4] + 0x14u); G[5] |= 4u; call_here(rt, ctx, 0x08C54CFCu); } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08C6F354 (a0 = the object, a2 = a destination, t0-t3 = the extra arguments): the same handle lookup, clone and
// 0x08B37640 call as 0x08C6F250, kept separate because the original emits its own copy of the sequence.
void func_08C6F354(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = ctx.gpr[4], destination = ctx.gpr[6];
    const std::uint32_t first = ctx.gpr[8], second = ctx.gpr[9], third = ctx.gpr[11];
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x1Cu), ctx.gpr[23]);
    put(rt, frame.at(0x20u), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[22]);
    put(rt, frame.at(0x14u), ctx.gpr[21]);
    put(rt, frame.at(0x10u), ctx.gpr[20]);
    put(rt, frame.at(0x0Cu), ctx.gpr[19]);
    put(rt, frame.at(8u), ctx.gpr[18]);
    put(rt, frame.at(4u), ctx.gpr[17]);
    put(rt, frame.at(0u), ctx.gpr[16]);
    ctx.gpr[23] = object;
    ctx.gpr[21] = destination;
    ctx.gpr[20] = third;
    ctx.gpr[19] = second;
    ctx.gpr[18] = first;
    ctx.gpr[17] = 0u;
    ctx.gpr[4] = 4u;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, 0x08B79794u);

    const std::uint32_t handle = ctx.gpr[2];
    ctx.gpr[4] = handle;
    ctx.gpr[5] = 0x08CB5818u;
    ctx.gpr[16] = handle;
    call_here(rt, ctx, 0x08B35FD8u);
    if (ctx.gpr[2] != 0u) {
        ctx.gpr[4] = handle;
        call_here(rt, ctx, 0x08B35F60u);
        ctx.gpr[4] = ctx.gpr[2] + 1u;
        call_here(rt, ctx, 0x08B6461Cu);
        const std::uint32_t copy = ctx.gpr[2];
        ctx.gpr[4] = copy;
        ctx.gpr[5] = handle;
        ctx.gpr[17] = copy;
        call_here(rt, ctx, 0x08B7BB6Cu);
        ctx.gpr[4] = 4u;
        ctx.gpr[5] = 0x08CB5818u;
        call_here(rt, ctx, 0x08B79794u);
    }

    ctx.gpr[4] = ctx.gpr[23];
    ctx.gpr[5] = ctx.gpr[21];
    ctx.gpr[6] = ctx.gpr[20];
    ctx.gpr[8] = ctx.gpr[18];
    ctx.gpr[9] = ctx.gpr[19];
    call_here(rt, ctx, 0x08B37640u);
    const std::uint32_t result = ctx.gpr[2];
    ctx.gpr[16] = result;
    ctx.gpr[4] = 4u;
    ctx.gpr[5] = ctx.gpr[17];
    if (ctx.gpr[17] != 0u) {
        call_here(rt, ctx, 0x08B79794u);
        ctx.gpr[4] = ctx.gpr[17];
        call_here(rt, ctx, 0x08B61FC0u);
    }
    ctx.gpr[2] = result;

    ctx.gpr[23] = word(rt, frame.at(0x1Cu));
    ctx.gpr[22] = word(rt, frame.at(0x18u));
    ctx.gpr[21] = word(rt, frame.at(0x14u));
    ctx.gpr[20] = word(rt, frame.at(0x10u));
    ctx.gpr[19] = word(rt, frame.at(0x0Cu));
    ctx.gpr[18] = word(rt, frame.at(8u));
    ctx.gpr[17] = word(rt, frame.at(4u));
    ctx.gpr[16] = word(rt, frame.at(0u));
}
// 0x08A6DB54 (a0 = the list, a1 = a smart pointer, a3 = a slot): makes room for the slot's value in the list (the two
// size words go through 0x08B36170), reports the new size (0x08A97A6C) and releases the two temporaries, the second
// through its deleting destructor when 0x08B60804 says this was the last reference.
void func_08A6DB54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[19]); G[19] = G[5]; put(rt, frame.at(0x28u), G[18]); G[18] = frame.at(8u); put(rt, frame.at(0x24u), G[17]); G[17] = G[4]; G[4] = 0x08CB06B8u; put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x20u), G[16]); G[16] = word(rt, G[7]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(4u); call_here(rt, ctx, G[2]); G[4] = word(rt, G[17] + 0x14u); G[2] = word(rt, frame.at(4u)); G[7] = frame.at(0x10u); G[16] = word(rt, G[4] - 0xCu); G[5] = G[2]; put(rt, frame.at(0xCu), G[16]); G[17] = word(rt, G[2] - 0xCu); G[2] = frame.at(0xCu); G[3] = G[17] < G[16] ? 1u : 0u; if (G[3] == 0u) G[7] = G[2]; put(rt, frame.at(0x10u), G[17]); G[16] -= G[17]; G[6] = word(rt, G[7]); call_here(rt, ctx, 0x08B36170u); if (G[2] != 0u) G[16] = G[2]; G[4] = G[18]; G[16] = ~G[16]; G[5] = G[16] >> 31; call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[19]; if (G[19] != G[18]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
// 0x0881F9E4 (a0, a1, a2 = count, a3 = a slot): takes the vtable+0x30 word out of the slot's first object when the count
// is positive, and out of its second object when it is at least 2, reads the smart pointer 0x0881BD98 yields and hands
// 0x0881F5CC the pointer plus both words.
void func_0881F9E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x24u), G[21]); G[21] = 0u; put(rt, frame.at(0x20u), G[20]); G[20] = G[4]; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[5]; put(rt, frame.at(0x18u), G[18]); G[18] = G[7]; put(rt, frame.at(0x14u), G[17]); G[17] = G[6]; put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x10u), G[16]); if (static_cast<std::int32_t>(G[6]) > 0) { G[16] = word(rt, G[7]); if (G[16] == 0u) { G[4] = 0x08C98EFCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[21] = G[2]; } G[2] = static_cast<std::int32_t>(G[17]) < 2 ? 1u : 0u; G[17] = 0u; if (G[2] == 0u) { G[16] = word(rt, G[18] + 4u); if (G[16] == 0u) { G[4] = 0x08C98EFCu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[17] = G[2]; } G[5] = G[19]; G[4] = frame.at(0u); call_here(rt, ctx, 0x0881BD98u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C98F48u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0881B068u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; G[5] = G[20]; G[6] = G[21]; G[7] = G[17]; call_here(rt, ctx, 0x0881F5CCu); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x0882A84C (a0, a1, a2 = count, a3 = the slot): when the count is at least 2, builds the temporary smart pointer
// (0x088297A8 / 0x088294D0, destroyed with 0x08A5B9EC), takes three vtable words out of the two slot objects
// (+0x3C, +0xDC with a zero argument, +0xD8) and passes them to 0x0885E68C.
void func_0882A84C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t slot = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const bool long_count = static_cast<std::int32_t>(ctx.gpr[6]) >= 2;
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x24u), ctx.gpr[31]);
    put(rt, frame.at(0x20u), ctx.gpr[20]);
    put(rt, frame.at(0x1Cu), ctx.gpr[19]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    ctx.gpr[17] = slot;

    if (long_count) {
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x088297A8u);
        ctx.gpr[16] = word(rt, frame.at(0u));
        if (ctx.gpr[16] == 0u) {
            ctx.gpr[4] = 0x08C9A2F8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = ctx.gpr[16];
        call_here(rt, ctx, 0x088294D0u);
        ctx.gpr[20] = ctx.gpr[2];
        ctx.gpr[4] = frame.at(0u);
        call_here(rt, ctx, 0x08A5B9ECu);

        ctx.gpr[16] = word(rt, ctx.gpr[17]);
        if (ctx.gpr[16] == 0u) {
            ctx.gpr[4] = 0x08C9A2B4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const std::uint32_t vtable1 = word(rt, ctx.gpr[16]);
        ctx.gpr[4] = ctx.gpr[16];
        call_here(rt, ctx, word(rt, vtable1 + 0x3Cu));
        ctx.gpr[19] = ctx.gpr[2];

        ctx.gpr[16] = word(rt, ctx.gpr[17] + 4u);
        if (ctx.gpr[16] == 0u) {
            ctx.gpr[4] = 0x08C9A2B4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const std::uint32_t vtable2 = word(rt, ctx.gpr[16]);
        ctx.gpr[4] = ctx.gpr[16];
        ctx.gpr[5] = 0u;
        call_here(rt, ctx, word(rt, vtable2 + 0xDCu));
        ctx.gpr[18] = ctx.gpr[2];

        ctx.gpr[16] = word(rt, ctx.gpr[17] + 4u);
        if (ctx.gpr[16] == 0u) {
            ctx.gpr[4] = 0x08C9A2B4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const std::uint32_t vtable3 = word(rt, ctx.gpr[16]);
        ctx.gpr[4] = ctx.gpr[16];
        call_here(rt, ctx, word(rt, vtable3 + 0xD8u));
        const std::uint32_t third = ctx.gpr[2];

        ctx.gpr[4] = ctx.gpr[20];
        ctx.gpr[5] = ctx.gpr[19];
        ctx.gpr[6] = ctx.gpr[18];
        ctx.gpr[7] = third;
        call_here(rt, ctx, 0x0885E68Cu);
    }

    ctx.gpr[20] = word(rt, frame.at(0x20u));
    ctx.gpr[19] = word(rt, frame.at(0x1Cu));
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}
// 0x088B5414 (a0 = the request, a1 = its value): advertises 0x08CC3288 in the graphics state (+0x6C of 0x08CE3000)
// and counts the request, and on the matching pair (1, 0xFFFF) sets the 0x08D75F5C descriptor up and tail-jumps to
// 0x08B77B1C; the pair (0, 0xFFFF) instead advertises 0x08CC3200. Anything else answers 0xFFFF (or the count's value).
void func_088B5414(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t request = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(4u), ctx.gpr[31]);
    put(rt, frame.at(0u), ctx.gpr[16]);
    ctx.gpr[8] = request;
    ctx.gpr[2] = 1u;

    if (request == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (ctx.gpr[5] == 0xFFFFu) {
            const std::uint32_t counter = word(rt, 0x08D75F48u);
            const std::uint32_t high = word(rt, 0x08D75F4Cu);
            const std::uint32_t next = counter + 1u;
            const std::uint32_t carry = next < counter ? 1u : 0u;
            const std::uint32_t high_next = carry + high;
            const std::uint32_t table = 0x08CC3288u;
            put(rt, 0x08CE3034u, table);
            put(rt, 0x08D75F48u, next);
            put(rt, 0x08D75F4Cu, high_next);
            ctx.gpr[2] = table;
            if (next == request && high_next == 0u) {
                const std::uint32_t descriptor = 0x08D75F50u;
                ctx.gpr[2] = 0x08D70000u;
                ctx.gpr[16] = descriptor;
                if (sext(load8(descriptor), 8) == 0u) {
                    ctx.gpr[4] = descriptor;
                    call_here(rt, ctx, 0x08B6441Cu);
                    if (ctx.gpr[2] != 0u) {
                        const std::uint32_t block = 0x08D75F5Cu;
                        const std::uint32_t linked = 0x08D75F68u;
                        put(rt, block + 0x18u, 0x1001u);
                        put(rt, block + 0x0Cu, linked);
                        put(rt, block + 0x10u, 0u);
                        put(rt, block + 4u, 0u);
                        put(rt, block + 8u, 0u);
                        put(rt, block + 0x14u, linked);
                        put(rt, block + 0x1Cu, 0u);
                        put(rt, block + 0x20u, 0u);
                        put(rt, block + 0x24u, 0u);
                        put(rt, block, 0u);
                        ctx.gpr[4] = descriptor;
                        call_here(rt, ctx, 0x08B64494u);
                        ctx.gpr[4] = 0x088B4E94u;
                        ctx.gpr[16] = word(rt, frame.at(0u));
                        jump(ctx, 0x08B77B1Cu);
                        return;
                    }
                }
            }
        }
    } else {
        ctx.gpr[2] = 0xFFFFu;
        if (request == 0u && ctx.gpr[5] == 0xFFFFu) {
            put(rt, 0x08CE3034u, 0x08CC3200u);
            ctx.gpr[2] = 0x08CC3200u;
        }
    }

    ctx.gpr[16] = word(rt, frame.at(0u));
}
// 0x089A90B4 (a0 = the object, a1 = the entries, a2 = count, a3 = the values): makes an 8-byte-per-entry temporary
// (0x08B6461C), copies the entries in (0x08B4AC54), runs the object's vtable+0x10C method over them with the values
// table and frees the temporary (0x08B61FC0) when it is not null.
void func_089A90B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = ctx.gpr[4], source = ctx.gpr[5], count = ctx.gpr[6], values = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x18u), ctx.gpr[22]);
    put(rt, frame.at(0x14u), ctx.gpr[21]);
    put(rt, frame.at(0x10u), ctx.gpr[20]);
    put(rt, frame.at(8u), ctx.gpr[18]);
    put(rt, frame.at(0u), ctx.gpr[16]);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    put(rt, frame.at(0x0Cu), ctx.gpr[19]);
    put(rt, frame.at(4u), ctx.gpr[17]);
    ctx.gpr[22] = object;
    ctx.gpr[21] = values;
    ctx.gpr[18] = count;
    ctx.gpr[16] = source;

    ctx.gpr[4] = count << 3;
    call_here(rt, ctx, 0x08B6461Cu);
    ctx.gpr[20] = ctx.gpr[2];

    if (ctx.gpr[18] != 0u) {
        std::uint32_t spin = 1u;
        for (;;) {
            const bool more = spin != ctx.gpr[18];
            spin += 1u;
            if (!more) break;
        }
    }

    if (static_cast<std::int32_t>(ctx.gpr[18]) > 0) {
        ctx.gpr[17] = ctx.gpr[16];
        ctx.gpr[19] = 0u;
        ctx.gpr[16] = ctx.gpr[20];
        do {
            ctx.gpr[4] = ctx.gpr[16];
            ctx.gpr[5] = ctx.gpr[17];
            ctx.gpr[6] = ctx.gpr[21];
            ctx.gpr[19] += 1u;
            call_here(rt, ctx, 0x08B4AC54u);
            ctx.gpr[16] += 8u;
            ctx.gpr[17] += 8u;
        } while (ctx.gpr[18] != ctx.gpr[19]);
    }

    const std::uint32_t head = word(rt, ctx.gpr[22]);
    ctx.gpr[5] = word(rt, 0x08C8CC10u);
    ctx.gpr[4] = ctx.gpr[22];
    ctx.gpr[6] = ctx.gpr[18];
    ctx.gpr[7] = ctx.gpr[20];
    ctx.gpr[8] = 0u;
    ctx.gpr[9] = 0u;
    call_here(rt, ctx, word(rt, head + 0x10Cu));

    const std::uint32_t temporary = ctx.gpr[20];
    ctx.gpr[22] = word(rt, frame.at(0x18u));
    ctx.gpr[21] = word(rt, frame.at(0x14u));
    ctx.gpr[20] = word(rt, frame.at(0x10u));
    ctx.gpr[19] = word(rt, frame.at(0x0Cu));
    ctx.gpr[18] = word(rt, frame.at(8u));
    ctx.gpr[17] = word(rt, frame.at(4u));
    ctx.gpr[16] = word(rt, frame.at(0u));
    ctx.gpr[4] = temporary;
    if (temporary != 0u) jump(ctx, 0x08B61FC0u);
}
// 0x089D04F4 (a0 = the object): its destructor body: writes the two vtable words (+0 and +0x38), destroys the four smart
// pointers at +0x17C..+0x188 and the element array at +0x160 (0x08C02614 per element plus its buffer), then the
// container at +0x154, the refcounted +0x150 and the base destructor 0x08995714.
void func_089D04F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); G[2] = 0x08CC9D60u; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; G[18] = G[17] + 0x160u; put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); put(rt, G[4], G[2]); G[2] = 0x08CC9FB8u; put(rt, G[17] + 0x38u, G[2]); G[4] += 0x188u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17] + 0x184u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17] + 0x180u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17] + 0x17Cu; call_here(rt, ctx, 0x08A5B9ECu); G[16] = G[17] + 0x178u; if (G[18] != 0u) { const bool any = G[18] != G[16]; G[16] -= 0xCu; if (any) { G[19] = frame.at(1u); bool more; do { G[4] = word(rt, G[16]); G[5] = word(rt, G[16] + 4u); G[6] = G[19]; call_here(rt, ctx, 0x08C02614u); G[2] = word(rt, G[16]); G[5] = word(rt, G[16] + 8u); G[6] = 4u; G[4] = G[2]; G[5] -= G[2]; G[5] = sra(G[5], 2); G[5] <<= 2; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BC54u); more = G[18] != G[16]; G[16] -= 0xCu; } while (more); } } G[4] = G[17] + 0x154u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, G[17] + 0x150u); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; G[4] -= 4u; if (G[16] != G[2]) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08B8542Cu); } } G[4] = G[17]; call_here(rt, ctx, 0x08995714u); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08A123E8 (a0 = the object): reads the +0x108 method through the temporary 0x08B85EB8 fills, calls it, releases the
// temporary, swaps the object's +0x38 handle for the one 0x08A76A94 makes (releasing the old) and installs the two
// (name, hooks) pairs through 0x08B878E8.
void func_08A123E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    ctx.gpr[18] = object;
    ctx.gpr[16] = frame.at(4u);
    ctx.gpr[5] = 0x08CA9930u;
    ctx.gpr[6] = frame.at(1u);
    ctx.gpr[17] = word(rt, word(rt, ctx.gpr[4]) + 0x108u);
    ctx.gpr[4] = ctx.gpr[16];
    call_here(rt, ctx, 0x08B85EB8u);
    ctx.gpr[5] = ctx.gpr[16];
    ctx.gpr[4] = ctx.gpr[18];
    call_here(rt, ctx, ctx.gpr[17]);

    const std::uint32_t holder = word(rt, frame.at(4u));
    const std::uint32_t inner = holder - 0xCu;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = holder - 4u;
    if (inner != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = inner;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }

    call_here(rt, ctx, 0x08A76A94u);
    ctx.gpr[16] = ctx.gpr[2];
    ctx.gpr[4] = ctx.gpr[2];
    if (ctx.gpr[2] != 0u) call_here(rt, ctx, 0x08A5BA08u);
    ctx.gpr[2] = word(rt, ctx.gpr[18] + 0x38u);
    ctx.gpr[4] = ctx.gpr[2];
    if (ctx.gpr[2] != 0u) call_here(rt, ctx, 0x08A5B930u);

    ctx.gpr[5] = 0x08CA997Cu;
    ctx.gpr[6] = 0x08A122E0u;
    ctx.gpr[7] = 0x08A12218u;
    put(rt, ctx.gpr[18] + 0x38u, ctx.gpr[16]);
    ctx.gpr[4] = ctx.gpr[18];
    call_here(rt, ctx, 0x08B878E8u);
    ctx.gpr[4] = ctx.gpr[18];
    ctx.gpr[5] = 0x08CA9988u;
    ctx.gpr[6] = 0x08A12364u;
    ctx.gpr[7] = 0x08A12190u;
    call_here(rt, ctx, 0x08B878E8u);

    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
}
// 0x08A9DEE4 (a0 = the object): its destructor body: writes the vtable word, runs the base destructor 0x08A9DCB0, then
// tears down the members from +0x78 down to +0xC, releasing the two refcounted blocks at +0x48/+0x44 and ending with the
// deleting 0x08A5BB5C.
void func_08A9DEE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CD48C0u; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[16] = G[4]; put(rt, G[4], G[2]); G[4] = 1u; call_here(rt, ctx, 0x08A9DCB0u); G[4] = G[16] + 0x78u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x74u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x4Cu; call_here(rt, ctx, 0x08B28DC4u); G[3] = word(rt, G[16] + 0x48u); G[2] = 0x08D70000u; G[18] = 0x08D74FD0u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[17] != G[18]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, G[16] + 0x44u); G[5] = 0xFFFFFFFFu; G[17] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[18] != G[17]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16] + 0x40u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x3Cu; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x38u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x34u; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x2Cu; call_here(rt, ctx, 0x08C2F9F0u); G[4] = G[16] + 0x24u; call_here(rt, ctx, 0x08C2F9A4u); G[4] = G[16] + 0xCu; G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C301B0u); G[4] = G[16]; call_here(rt, ctx, 0x08A5BB5Cu); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08AA4A54 (a0 = the object, a1 = the kind, a2 = the slot): only for kind 1, unpacks the smart pointer 0x08AA4748
// produces out of the slot's vtable+0xC result, converts it with 0x08A6D2D4 and releases the two temporaries, the
// second through its deleting destructor when 0x08B60804 reports the last reference.
void func_08AA4A54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    G[2] = 1u;
    put(rt, frame.at(0x18u), G[18]);
    const std::uint32_t object = G[4];
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    if (G[5] == G[2]) {
        const std::uint32_t pointer = word(rt, G[6]);
        if (pointer == 0u) {
            G[4] = 0x08CB2CD4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[2] = word(rt, pointer);
        const std::uint32_t temp_a = frame.at(4u);
        const std::uint32_t temp_b = frame.at(8u);
        const std::uint32_t temp_c = frame.at(0xCu);
        G[4] = temp_a;
        G[5] = pointer;
        call_here(rt, ctx, word(rt, G[2] + 0xCu));
        G[4] = temp_b;
        G[5] = temp_a;
        call_here(rt, ctx, 0x08AA4748u);
        G[4] = temp_c;
        G[5] = temp_b;
        call_here(rt, ctx, 0x08A6D2D4u);
        if (object != temp_c) {
            G[4] = object;
            G[5] = word(rt, temp_c);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = temp_c;
        call_here(rt, ctx, 0x08A5B9ECu);

        // Release the block behind temp_b, then the one behind temp_a. A block whose header (pointer - 0xC) is the
        // static empty block 0x08D74FD0 is skipped; otherwise 0x08B60804 decides whether to run the deleting dtor.
        const std::uint32_t empty = 0x08D74FD0u;
        const std::uint32_t first = word(rt, temp_b);
        if (first - 0xCu != empty) {
            G[4] = first - 4u;
            G[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<std::int32_t>(G[2]) <= 0) {
                G[4] = first - 0xCu;
                G[5] = frame.at(1u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
        const std::uint32_t second = word(rt, temp_a);
        if (second - 0xCu != empty) {
            G[4] = second - 4u;
            G[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<std::int32_t>(G[2]) <= 0) {
                G[4] = second - 0xCu;
                G[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
    }
}
// 0x08AA4B5C (a0 = the object, a1 = the kind, a2 = the slot): the same kind-1 unpacking as 0x08AA4A54 but with the
// 0x08AA4850 conversion step, kept separate because the original emits its own copy of the sequence.
void func_08AA4B5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    G[2] = 1u;
    put(rt, frame.at(0x18u), G[18]);
    const std::uint32_t object = G[4];
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    if (G[5] == G[2]) {
        const std::uint32_t pointer = word(rt, G[6]);
        if (pointer == 0u) {
            G[4] = 0x08CB2CD4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        G[2] = word(rt, pointer);
        const std::uint32_t temp_a = frame.at(4u);
        const std::uint32_t temp_b = frame.at(8u);
        const std::uint32_t temp_c = frame.at(0xCu);
        G[4] = temp_a;
        G[5] = pointer;
        call_here(rt, ctx, word(rt, G[2] + 0xCu));
        G[4] = temp_b;
        G[5] = temp_a;
        call_here(rt, ctx, 0x08AA4850u);
        G[4] = temp_c;
        G[5] = temp_b;
        call_here(rt, ctx, 0x08A6D2D4u);
        if (object != temp_c) {
            G[4] = object;
            G[5] = word(rt, temp_c);
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = temp_c;
        call_here(rt, ctx, 0x08A5B9ECu);

        // Release the block behind temp_b, then the one behind temp_a. A block whose header (pointer - 0xC) is the
        // static empty block 0x08D74FD0 is skipped; otherwise 0x08B60804 decides whether to run the deleting dtor.
        const std::uint32_t empty = 0x08D74FD0u;
        const std::uint32_t first = word(rt, temp_b);
        if (first - 0xCu != empty) {
            G[4] = first - 4u;
            G[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<std::int32_t>(G[2]) <= 0) {
                G[4] = first - 0xCu;
                G[5] = frame.at(1u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
        const std::uint32_t second = word(rt, temp_a);
        if (second - 0xCu != empty) {
            G[4] = second - 4u;
            G[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<std::int32_t>(G[2]) <= 0) {
                G[4] = second - 0xCu;
                G[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
    }
}
void func_08B51400(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); auto& F = ctx.fpr; F[4] = float_at(rt, frame.at(0x10u)); F[10] = float_at(rt, frame.at(0x18u)); F[5] = float_at(rt, frame.at(0x1Cu)); F[9] = float_at(rt, frame.at(0x28u)); F[3] = float_at(rt, frame.at(0x2Cu)); put_float(rt, frame.at(8u), F[22]); F[7] = psp_mul(F[13], F[4]); F[1] = psp_mul(F[9], F[19]); F[22] = float_at(rt, frame.at(0x14u)); put_float(rt, frame.at(0xCu), F[23]); F[0] = psp_mul(F[12], F[17]); F[23] = psp_mul(F[16], F[13]); put_float(rt, frame.at(0u), F[20]); F[8] = psp_mul(F[10], F[3]); F[20] = psp_mul(F[9], F[5]); F[6] = psp_mul(F[12], F[22]); F[2] = psp_mul(F[3], F[18]); F[11] = float_at(rt, frame.at(0x24u)); put_float(rt, frame.at(4u), F[21]); F[0] = F[0] - F[23]; F[2] = F[2] - F[1]; F[21] = float_at(rt, frame.at(0x20u)); F[1] = psp_mul(F[5], F[18]); F[8] = F[8] - F[20]; F[6] = F[6] - F[7]; F[13] = psp_mul(F[13], F[21]); F[7] = psp_mul(F[10], F[19]); F[12] = psp_mul(F[12], F[11]); F[6] = psp_mul(F[6], F[2]); F[0] = psp_mul(F[0], F[8]); F[2] = psp_mul(F[16], F[22]); F[1] = F[1] - F[7]; F[12] = F[12] - F[13]; F[7] = psp_mul(F[17], F[4]); F[3] = psp_mul(F[3], F[14]); F[9] = psp_mul(F[9], F[15]); F[17] = psp_mul(F[17], F[21]); F[0] = F[0] - F[6]; F[12] = psp_mul(F[12], F[1]); F[3] = F[3] - F[9]; F[2] = F[2] - F[7]; F[16] = psp_mul(F[16], F[11]); F[5] = psp_mul(F[5], F[14]); F[10] = psp_mul(F[10], F[15]); F[22] = psp_mul(F[22], F[21]); F[0] = F[0] + F[12]; F[2] = psp_mul(F[2], F[3]); F[16] = F[16] - F[17]; F[5] = F[5] - F[10]; F[4] = psp_mul(F[4], F[11]); F[19] = psp_mul(F[19], F[14]); F[18] = psp_mul(F[18], F[15]); F[0] = F[0] + F[2]; F[4] = F[4] - F[22]; F[16] = psp_mul(F[16], F[5]); F[19] = F[19] - F[18]; F[23] = float_at(rt, frame.at(0xCu)); F[22] = float_at(rt, frame.at(8u)); F[0] = F[0] - F[16]; F[4] = psp_mul(F[4], F[19]); F[21] = float_at(rt, frame.at(4u)); F[20] = float_at(rt, frame.at(0u)); F[0] = F[0] + F[4]; } } }
// 0x08AEC6F8 (a0 = the object): after 0x08AEC800, reads the object's code word at +0x30 (0x1000 or 0x1001) and, when the
// matching counter at 0x08D41AD0+0x48C/0x488 is below its limit at +0x484/+0x480, stores the 0x08C7AB48 result at +0x34,
// bumps that counter and closes the guarded update with 0x08C7AA20 / 0x08C7AA08; answers 1 when it did, 0 else.
void func_08AEC6F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, frame.at(0u), ctx.gpr[16]);
    put(rt, frame.at(0xCu), ctx.gpr[31]);
    put(rt, frame.at(8u), ctx.gpr[18]);
    put(rt, frame.at(4u), ctx.gpr[17]);
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x08AEC800u);

    const std::uint32_t raw = load16(ctx.gpr[16] + 0x30u);
    const std::uint32_t code = sext(raw, 16);
    std::uint32_t counter = 0u;
    std::uint32_t limit = 0u;
    bool tracked = false;
    if (code == 0x1000u) {
        counter = word(rt, 0x08D41AD0u + 0x48Cu);
        limit = word(rt, 0x08D41AD0u + 0x484u);
        tracked = true;
    } else if (code == 0x1001u) {
        counter = word(rt, 0x08D41AD0u + 0x488u);
        limit = word(rt, 0x08D41AD0u + 0x480u);
        tracked = true;
    }

    std::uint32_t result = 0u;
    if (tracked && static_cast<std::int32_t>(counter) < static_cast<std::int32_t>(limit)) {
        ctx.gpr[4] = sext(raw, 16);
        call_here(rt, ctx, 0x08C7AB48u);
        if (static_cast<std::int32_t>(ctx.gpr[2]) >= 0) {
            ctx.gpr[17] = 0x08D41AD0u;
            store8(ctx.gpr[16] + 0x34u, ctx.gpr[2]);
            ctx.gpr[5] = 1u;
            ctx.gpr[4] = word(rt, ctx.gpr[17] + 0x474u);
            call_here(rt, ctx, 0x08C7AA20u);
            const std::uint32_t scaled = sext(load16(ctx.gpr[16] + 0x30u), 16);
            if (scaled == 0x1000u) {
                put(rt, ctx.gpr[17] + 0x48Cu, word(rt, ctx.gpr[17] + 0x48Cu) + 1u);
            } else if (scaled == 0x1001u) {
                put(rt, ctx.gpr[17] + 0x488u, word(rt, ctx.gpr[17] + 0x488u) + 1u);
            }
            ctx.gpr[4] = word(rt, ctx.gpr[17] + 0x474u);
            ctx.gpr[5] = 1u;
            call_here(rt, ctx, 0x08C7AA08u);
            result = 1u;
        }
    }

    ctx.gpr[18] = word(rt, frame.at(8u));
    ctx.gpr[17] = word(rt, frame.at(4u));
    ctx.gpr[16] = word(rt, frame.at(0u));
    ctx.gpr[2] = result;
}
// 0x08B44420 (a0 = the object, a1 = the index): when the index is in range (below 0x20) and the object's own code
// (vtable+0x90) differs from the table's entry at +0x948, decides through vtable+0xA0: with a zero entry it runs the
// 0x08B40B48 / 0x08B43370 pair, otherwise it reports through 0x08B429D0 with the index and the code; answers 1 or 0.
void func_08B44420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); G[18] = sext(G[5], 16); G[2] = G[18] << 1; G[3] = static_cast<std::int32_t>(G[18]) < 0x20 ? 1u : 0u; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[2] + G[4]; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x10u), G[16]); if (G[3] == 0u) goto zero; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x90u); G[16] = sext(load16(G[19] + 0x948u), 16); call_here(rt, ctx, G[2]); G[4] = G[17]; if (G[16] == G[2]) goto zero; G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0xA0u); call_here(rt, ctx, G[2]); G[4] = G[17]; if (G[2] != 0u) { G[2] = sext(load16(G[19] + 0x948u), 16); if (G[2] != 0u) { G[2] = 0u; goto out; } G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x90u); call_here(rt, ctx, G[2]); G[6] = sext(G[2], 16); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08B40B48u); G[6] = sext(load16(G[19] + 0x948u), 16); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08B43370u); G[2] = 1u; goto out; } G[3] = word(rt, G[17]); put(rt, frame.at(8u), 0u); put(rt, frame.at(0u), 0u); store16(frame.at(8u), G[18]); put(rt, frame.at(4u), 0u); G[2] = word(rt, G[3] + 0x90u); call_here(rt, ctx, G[2]); G[4] = G[17]; G[5] = 9u; G[6] = frame.at(0u); G[7] = 0xCu; G[8] = 1u; store16(frame.at(0xAu), G[2]); call_here(rt, ctx, 0x08B429D0u); goto out; zero: G[2] = 0u; out: G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x08ACE5CC (a0, a1 = the object): drains the object's queue: each pass reads the two flags at +0xEC/+0xED, and while
// the first is set advances 0x08B2450C, runs 0x08AF0A74 / 0x08AF0B78 and decays +0xD8 by +0xDC (never below zero) under
// the 0x08B344E0 / 0x08B3457C guard pair.
void func_08ACE5CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[5];
    GuestFrame frame(ctx, 0x2030u);
    put(rt, frame.at(0x2020u), ctx.gpr[20]);
    put(rt, frame.at(0x201Cu), ctx.gpr[19]);
    put(rt, frame.at(0x2014u), ctx.gpr[17]);
    put(rt, frame.at(0x2024u), ctx.gpr[31]);
    put(rt, frame.at(0x2018u), ctx.gpr[18]);
    put(rt, frame.at(0x2010u), ctx.gpr[16]);
    ctx.gpr[20] = 0xFFFFFFFFu;
    ctx.gpr[19] = self + 0x80u;
    ctx.gpr[17] = self;

    for (;;) {
        ctx.gpr[4] = ctx.gpr[19];
        call_here(rt, ctx, 0x08B344E0u);
        const std::uint32_t active = load8(ctx.gpr[17] + 0xEDu) & 0xFFu;
        const std::uint32_t armed = load8(ctx.gpr[17] + 0xECu) & 0xFFu;
        ctx.gpr[16] = active;
        ctx.gpr[18] = armed;
        ctx.gpr[4] = ctx.gpr[19];
        call_here(rt, ctx, 0x08B3457Cu);
        ctx.gpr[4] = ctx.gpr[17] + 0x28u;
        if (active == 0u) break;
        if (armed != 0u) call_here(rt, ctx, 0x08B28C44u);
        ctx.gpr[4] = word(rt, ctx.gpr[17] + 0xA8u);
        call_here(rt, ctx, 0x08B2450Cu);
        ctx.gpr[5] = frame.at(0u);
        ctx.gpr[6] = 1u;
        if (ctx.gpr[2] == ctx.gpr[20]) break;
        ctx.gpr[4] = word(rt, ctx.gpr[17] + 0xA8u);
        call_here(rt, ctx, 0x08B2432Cu);

        ctx.fpr[12] = float_at(rt, ctx.gpr[17] + 0xD8u);
        ctx.fpr[13] = ctx.fpr[12];
        ctx.gpr[4] = 0u;
        call_here(rt, ctx, 0x08AF0A74u);
        ctx.gpr[6] = word(rt, frame.at(0x2000u));
        ctx.gpr[5] = frame.at(0u);
        ctx.gpr[7] = 1u;
        ctx.gpr[4] = 0u;
        call_here(rt, ctx, 0x08AF0B78u);

        ctx.gpr[4] = ctx.gpr[19];
        call_here(rt, ctx, 0x08B344E0u);
        ctx.fpr[0] = float_at(rt, ctx.gpr[17] + 0xD8u);
        ctx.fpr[1] = float_at(rt, ctx.gpr[17] + 0xDCu);
        ctx.fpr[2] = 0.0f;
        ctx.gpr[2] = word(rt, frame.at(0x2004u));
        ctx.fpr[0] = ctx.fpr[0] - ctx.fpr[1];
        ctx.gpr[4] = ctx.gpr[19];
        put(rt, ctx.gpr[17] + 0xE0u, ctx.gpr[2]);
        const bool below = ctx.fpr[0] < ctx.fpr[2];
        put_float(rt, ctx.gpr[17] + 0xD8u, ctx.fpr[0]);
        if (below) put_float(rt, ctx.gpr[17] + 0xDCu, ctx.fpr[2]);
        call_here(rt, ctx, 0x08B3457Cu);
    }

    ctx.gpr[20] = word(rt, frame.at(0x2020u));
    ctx.gpr[19] = word(rt, frame.at(0x201Cu));
    ctx.gpr[18] = word(rt, frame.at(0x2018u));
    ctx.gpr[17] = word(rt, frame.at(0x2014u));
    ctx.gpr[16] = word(rt, frame.at(0x2010u));
}
// 0x08AC2324 (a0 = the stream, a1 = a byte count): 0x08AC2230 decides whether the stream advances; then it adds the
// count to the +0x24 offset and walks the chunks (marker 0x454F434D at the chunk head) until one does not fit under the
// size at +0x28, handing the overflow to the +0x8 callback between 0x08AC26A4 and 0x08AC26B4 and finally storing the
// offset at +0x28.
void func_08AC2324(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t stream = ctx.gpr[4], count = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    put(rt, frame.at(0x18u), ctx.gpr[18]);
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    put(rt, frame.at(0x20u), ctx.gpr[31]);
    put(rt, frame.at(0x1Cu), ctx.gpr[19]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);

    if (call_set(rt, ctx, 0x08AC2230u, {stream, count}) == 0u) return;

    constexpr std::uint32_t marker = 0x454F434Du;
    const auto first_chunk = [&]() {
        const std::uint32_t head = word(rt, stream + 0xCu);
        ctx.gpr[3] = head;
        return head + load16(head + 4u);
    };
    std::uint32_t chunk = word(rt, stream + 0x10u);
    std::uint32_t offset = word(rt, stream + 0x24u);
    if (chunk == 0u) chunk = first_chunk();
    offset += count;
    put(rt, stream + 0x24u, offset);

    std::uint32_t magic = 0u;
    bool overflow = false;
    while ((magic = word(rt, chunk)) != marker) {
        const std::uint32_t previous = offset;
        const std::uint32_t size = load16(chunk + 4u) << 16;
        const bool below = static_cast<std::int32_t>(word(rt, stream + 0x28u)) < static_cast<std::int32_t>(size);
        ctx.gpr[3] = below ? 1u : 0u;
        if (below) {
            if (static_cast<std::int32_t>(offset) < static_cast<std::int32_t>(size)) {
                overflow = true;
                break;
            }
            if (word(rt, stream + 8u) != 0u) {
                call_set(rt, ctx, 0x08AC26A4u, {frame.at(0u), chunk});
                const std::uint32_t listener = word(rt, stream + 8u);
                put(rt, stream + 0x14u, frame.at(0u));
                const std::uint32_t vtable = word(rt, listener);
                ctx.gpr[3] = vtable;
                call_set(rt, ctx, word(rt, vtable + 0x1Cu), {listener, stream, frame.at(0u)});
                put(rt, stream + 0x14u, 0u);
                call_set(rt, ctx, 0x08AC26B4u, {frame.at(0u)});
                offset = word(rt, stream + 0x24u);
            }
        }
        if (previous == offset) {
            put(rt, stream + 0x10u, chunk);
            chunk += load8(chunk + 6u);
        } else {
            chunk = first_chunk();
        }
    }
    put(rt, stream + 0x28u, offset);
    ctx.gpr[2] = overflow ? 1u : magic;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_249
} // namespace gt::game

#define HOT249(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_249::name, gt::ReturnKind::kind)
// HOT249(0x08C0C414u, func_08C0C414, Word);  // no comparable synthetic case yet
HOT249(0x08C6F250u, func_08C6F250, Word);
// HOT249(0x08C79B94u, func_08C79B94, Word);  // no comparable synthetic case yet
HOT249(0x08C6F354u, func_08C6F354, Word);
// HOT249(0x08A6DB54u, func_08A6DB54, Word);  // no comparable synthetic case yet
// HOT249(0x0881F9E4u, func_0881F9E4, Word);  // no comparable synthetic case yet
HOT249(0x0882A84Cu, func_0882A84C, Word);
HOT249(0x088B5414u, func_088B5414, Word);
HOT249(0x089A90B4u, func_089A90B4, Word);
// HOT249(0x089D04F4u, func_089D04F4, Word);  // no comparable synthetic case yet
HOT249(0x08A123E8u, func_08A123E8, Word);
// HOT249(0x08A9DEE4u, func_08A9DEE4, Word);  // no comparable synthetic case yet
HOT249(0x08AA4A54u, func_08AA4A54, Word);
HOT249(0x08AA4B5Cu, func_08AA4B5C, Word);
HOT249(0x08B51400u, func_08B51400, Float);
HOT249(0x08AEC6F8u, func_08AEC6F8, Word);
HOT249(0x08B44420u, func_08B44420, Word);
HOT249(0x08ACE5CCu, func_08ACE5CC, Word);
HOT249(0x08AC2324u, func_08AC2324, Word);
