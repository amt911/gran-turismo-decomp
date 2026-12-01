// Hot batch 223: sixty-one- to sixty-four-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_223 {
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
    if (!(value >= -2237483648.0f && value < 2237483648.0f)) return 0x7FFFFFFF;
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

// A function-local static initialised once (guard byte at `guard`, storage at `object`). While the guard byte is clear, the
// acquire call decides: nonzero means this caller zeroes the object's words +0, +4, +8 and then releases the guard.
// Returns `object`. v1 is the guard byte as loaded, then as the last call left it.
std::uint32_t once_static(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object) {
    ctx.gpr[3] = sext(rt.memory().load8(guard), 8);
    if (ctx.gpr[3] == 0u) {
        ctx.gpr[4] = guard;
        call_here(rt, ctx, 0x08B6441Cu);
        if (ctx.gpr[2] != 0u) {
            put(rt, object + 4u, 0u);
            put(rt, object + 8u, 0u);
            put(rt, object, 0u);
            ctx.gpr[4] = guard;
            call_here(rt, ctx, 0x08B64494u);
        }
    }
    return object;
}
// The gate of the eighteen functions below (see func_08B9C7D4). `holder` (a0) points at a pointer p. The first object is
// the method at +8 of p (called with a0 = p) when p is set, else the static 0x08D75878. The second once-initialised static
// (`guard`, `object`) is then checked: when the first object is that static the result is word(holder) + add, else 0.
std::uint32_t gate_result(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t holder, std::uint32_t guard,
                          std::uint32_t object, std::uint32_t add) {
    ctx.gpr[4] = word(rt, holder);
    std::uint32_t first = 0u;
    if (ctx.gpr[4] != 0u) {
        ctx.gpr[3] = word(rt, ctx.gpr[4]);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 8u);
        call_here(rt, ctx, ctx.gpr[2]);
        first = ctx.gpr[2];
    } else {
        first = once_static(rt, ctx, 0x08D75290u, 0x08D75878u);
    }
    once_static(rt, ctx, guard, object);
    if (first != object) return 0u;
    return word(rt, holder) + add;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D757DC (guard 0x08D75798) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08B9C7D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D75798u, 0x08D757DCu, 4u);
}
// a2 == 0: fetches a pointer through 0897E844 into sp+4 (a null one goes to 08A5BB7C), reads f12 from its +0x200, then
// 08A87EEC on sp+8, 08A5BAD8 on a0 when it is not that, and 08A5B9EC on sp+8 and sp+4. a2 == 1: 0897E844 into sp+0, then the
// method at +0x54 of the pointer in a3, stores its f0 at +0x200 of the handle and calls 08A5B9EC on sp+0. Other a2: v0 = 1.
void func_0898037C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    const std::uint32_t object = G[4];
    const std::uint32_t pointer_argument = G[7];
    if (G[6] == 0u) {
        const std::uint32_t slot = frame.at(4u);
        G[4] = slot;
        call_here(rt, ctx, 0x0897E844u);
        const std::uint32_t handle = word(rt, frame.at(4u));
        if (handle == 0u) {
            G[4] = 0x08CA3400u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.fpr[12] = float_at(rt, handle + 0x200u);
        const std::uint32_t out = frame.at(8u);
        G[4] = out;
        call_here(rt, ctx, 0x08A87EECu);
        G[5] = word(rt, frame.at(8u));
        if (object != out) {
            G[4] = object;
            call_here(rt, ctx, 0x08A5BAD8u);
        }
        G[4] = out;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == G[2]) {
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x0897E844u);
            const std::uint32_t handle = word(rt, frame.at(0u));
            if (handle == 0u) {
                G[4] = 0x08CA3400u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            const std::uint32_t pointer = word(rt, pointer_argument);
            if (pointer == 0u) {
                G[4] = 0x08CA3390u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            G[3] = word(rt, pointer);
            G[2] = word(rt, G[3] + 0x54u);
            G[4] = pointer;
            call_here(rt, ctx, G[2]);
            put_float(rt, handle + 0x200u, ctx.fpr[0]);
            G[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}
// Calls the method at +0x108 of the vtable of *a0 (filled through 08B85EB8 into sp+4) on a0 with a1 = sp+4; checks the word
// at sp+4 - 0xC against 0x08D74FD0 and, when it differs, calls 08B60804 and (on a result <= 0) 08B8542C; then 089B9E60,
// 08A5BA08 and 08A5B930 on the old and new pointers of +0x38, stores the new one there, and calls 08B8850C and 08B8A004.
void func_0899C558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x14u), G[17]);
    const std::uint32_t object = G[4];
    const std::uint32_t buffer = frame.at(4u);
    G[5] = 0x08CA482Cu;
    G[6] = frame.at(1u);
    G[2] = word(rt, object);
    G[4] = buffer;
    const std::uint32_t method = word(rt, G[2] + 0x108u);
    call_here(rt, ctx, 0x08B85EB8u);
    G[5] = buffer;
    G[4] = object;
    call_here(rt, ctx, method);
    G[3] = word(rt, frame.at(4u));
    G[2] = 0x08D74FD0u;
    const std::uint32_t node = G[3] - 0xCu;
    G[5] = 0xFFFFFFFFu;
    G[4] = G[3] - 4u;
    if (node != G[2]) {
        call_here(rt, ctx, 0x08B60804u);
        G[4] = node;
        G[5] = frame.at(0u);
        if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    call_here(rt, ctx, 0x089B9E60u);
    const std::uint32_t result = G[2];
    G[4] = G[2];
    if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u);
    G[2] = word(rt, object + 0x38u);
    G[4] = G[2];
    if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, object + 0x38u, result);
    G[4] = object;
    G[5] = 0x08CF6F14u;
    G[6] = 0x0899CD50u;
    call_here(rt, ctx, 0x08B8850Cu);
    G[4] = object;
    G[5] = 0x08CF6F24u;
    G[6] = 0x0899CE20u;
    call_here(rt, ctx, 0x08B8A004u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D757E8 (guard 0x08D757C8) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BA0394(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D757C8u, 0x08D757E8u, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D757F4 (guard 0x08D75790) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BA04F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D75790u, 0x08D757F4u, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D75800 (guard 0x08D75708) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BA0654(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D75708u, 0x08D75800u, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D7580C (guard 0x08D75780) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BA07B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D75780u, 0x08D7580Cu, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D75818 (guard 0x08D75778) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BA0914(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D75778u, 0x08D75818u, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D75824 (guard 0x08D75770) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BA0A74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D75770u, 0x08D75824u, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D75830 (guard 0x08D75768) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BA0BD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D75768u, 0x08D75830u, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D75848 (guard 0x08D75788) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BA0E34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D75788u, 0x08D75848u, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D75854 (guard 0x08D75760) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BA0F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D75760u, 0x08D75854u, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D75860 (guard 0x08D75758) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BA10F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D75758u, 0x08D75860u, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D7586C (guard 0x08D757B8) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BA1254(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D757B8u, 0x08D7586Cu, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D76388 (guard 0x08D762D8) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BBE2D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D762D8u, 0x08D76388u, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D76394 (guard 0x08D76380) is then initialised once, and v0 = *a0 + 8
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BC9F18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D76380u, 0x08D76394u, 8u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D763A0 (guard 0x08D76378) is then initialised once, and v0 = *a0 + 8
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BCA078(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D76378u, 0x08D763A0u, 8u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D763AC (guard 0x08D76370) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BCA1D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D76370u, 0x08D763ACu, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D763B8 (guard 0x08D76368) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BCA338(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D76368u, 0x08D763B8u, 4u);
}
// Gate on the pointer at a0 (0 when a0 is 0): the first object is the method at +8 of that pointer, or the static
// 0x08D75878 when it is null; the static 0x08D763C4 (guard 0x08D76360) is then initialised once, and v0 = *a0 + 4
// when the first object is that static, else 0. s0-s3 and ra are saved to the frame as the original does.
void func_08BCA498(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x0u), G[16]);
    put(rt, frame.at(0x4u), G[17]);
    put(rt, frame.at(0x8u), G[18]);
    put(rt, frame.at(0xCu), G[19]);
    put(rt, frame.at(0x10u), G[31]);
    G[2] = G[4] == 0u ? 0u : gate_result(rt, ctx, G[4], 0x08D76360u, 0x08D763C4u, 4u);
}
void func_08BCA5F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D76358u), 8); G[18] = 0x08D76358u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D763D0u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D763D0u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D763D0u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCA758(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D76350u), 8); G[18] = 0x08D76350u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D763DCu; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D763DCu, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D763DCu; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCA8B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D76348u), 8); G[18] = 0x08D76348u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D763E8u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D763E8u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D763E8u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCAA18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D76340u), 8); G[18] = 0x08D76340u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D763F4u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D763F4u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D763F4u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCAB78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D76338u), 8); G[18] = 0x08D76338u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D76400u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D76400u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D76400u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCACD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D762D0u), 8); G[18] = 0x08D762D0u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D7640Cu; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D7640Cu, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D7640Cu; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCAE38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D762C8u), 8); G[18] = 0x08D762C8u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D76418u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D76418u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D76418u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCAF98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D762B8u), 8); G[18] = 0x08D762B8u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D76424u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D76424u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D76424u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCB0F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D762B0u), 8); G[18] = 0x08D762B0u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D76430u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D76430u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D76430u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08BCB258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D762C0u), 8); G[18] = 0x08D762C0u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D7643Cu; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D7643Cu, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D7643Cu; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 4u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08C4E6B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x0u), G[16]); put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); G[16] = G[4]; if (G[4] == 0u) { G[2] = 0u; } else { G[4] = word(rt, G[16]); G[2] = 0x08D70000u; if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 8u); call_here(rt, ctx, G[2]); G[17] = G[2]; } else { G[3] = sext(load8(0x08D75290u), 8); G[17] = 0x08D75290u; if (G[3] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] == 0u) { G[17] = 0x08D75878u; } else { G[3] = 0x08D70000u; G[2] = 0x08D75878u; G[4] = G[17]; put(rt, G[2] + 4u, 0u); G[17] = G[2]; put(rt, G[2] + 8u, 0u); put(rt, 0x08D75878u, 0u); call_here(rt, ctx, 0x08B64494u); } } else { G[17] = 0x08D75878u; } } G[2] = 0x08D70000u; G[3] = sext(load8(0x08D77378u), 8); G[18] = 0x08D77378u; G[19] = 0x08D70000u; if (G[3] == 0u) { G[4] = G[18]; call_here(rt, ctx, 0x08B6441Cu); if (G[2] != 0u) { G[2] = 0x08D77380u; G[4] = G[18]; put(rt, G[2] + 8u, 0u); put(rt, G[2] + 4u, 0u); put(rt, 0x08D77380u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D77380u; if (G[17] != G[2]) { G[2] = 0u; } else { G[2] = word(rt, G[16]); G[2] += 8u; } } G[16] = word(rt, frame.at(0x0u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); } }
void func_08981438(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0897E844u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1ACu); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0897E844u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3390u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x1ACu, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898152C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0897E844u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1B0u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0897E844u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3390u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x1B0u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_08981810(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0897E844u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x138u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0897E844u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3390u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x138u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_08981B28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0897E844u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x160u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0897E844u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3400u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3390u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x160u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898C258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x089896CCu); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1ACu); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x089896CCu); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA39E8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x1ACu, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898C34C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x089896CCu); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1B0u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x089896CCu); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA39E8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x1B0u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898C630(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x089896CCu); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x138u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x089896CCu); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA39E8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x138u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898C948(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x089896CCu); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x160u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x089896CCu); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA39F0u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA39E8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x160u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898F26C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1ECu); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x1ECu, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898F360(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1F0u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x1F0u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898F644(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x178u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x178u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_0898F95C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x0898E170u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1A0u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x0898E170u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA3CB8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA3C7Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x1A0u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_089954A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); G[17] = G[4]; G[16] = G[7]; if (G[6] == 0u) { G[18] = frame.at(4u); G[4] = G[18]; call_here(rt, ctx, 0x08995460u); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08CA4294u; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x128u); G[16] = frame.at(8u); G[4] = G[16]; call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[2] = 1u; if (G[6] == G[2]) { G[4] = frame.at(0u); call_here(rt, ctx, 0x08995460u); G[17] = word(rt, frame.at(0u)); if (G[17] == 0u) { G[4] = 0x08CA4294u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16]); if (G[16] == 0u) { G[4] = 0x08CA4208u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[17] + 0x128u, ctx.fpr[0]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x18u)); } }
void func_089F0F5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CA8058u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x089FD934u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x089F1468u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x089F15E4u; call_here(rt, ctx, 0x08B8A004u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_089FD1BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CA878Cu; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x089BA3DCu); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x089FCE88u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x089FD0D8u; call_here(rt, ctx, 0x08B8A004u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A0EF38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CA95E0u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A0EE9Cu; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CA95ECu; G[6] = 0x08A0EBF4u; call_here(rt, ctx, 0x08B87108u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A11D04(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CA98D8u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08965418u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A11C60u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A11A98u; call_here(rt, ctx, 0x08B8A004u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A442DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CADD98u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CADDA0u; G[6] = 0x08A4412Cu; call_here(rt, ctx, 0x08B86FB0u); G[4] = G[18]; G[5] = 0x08CADDA8u; G[6] = 0x08A43F60u; call_here(rt, ctx, 0x08B86FB0u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A55774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CAF654u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A5261Cu); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A555F0u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A55398u; call_here(rt, ctx, 0x08B8A004u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A58CE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CAF8D8u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A5261Cu); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A59014u; call_here(rt, ctx, 0x08BFD550u); G[4] = G[18]; G[5] = 0x08CF6F24u; G[6] = 0x08A58C2Cu; call_here(rt, ctx, 0x08B8A004u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08A8964C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CB1A40u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A719ACu); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CF6F14u; G[6] = 0x08A89528u; call_here(rt, ctx, 0x08B8850Cu); G[4] = G[18]; G[5] = 0x08CB1A4Cu; G[6] = 0x08A89750u; call_here(rt, ctx, 0x08B87108u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }
void func_08AB4EE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x14u), G[17]); G[5] = 0x08CB3E70u; G[6] = frame.at(1u); G[18] = G[4]; G[16] = frame.at(4u); G[2] = word(rt, G[4]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x108u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[18]; call_here(rt, ctx, G[17]); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } call_here(rt, ctx, 0x08A76A94u); G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5BA08u); G[2] = word(rt, G[18] + 0x38u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); put(rt, G[18] + 0x38u, G[16]); G[4] = G[18]; G[5] = 0x08CB3E78u; G[6] = 0x08AB4E18u; call_here(rt, ctx, 0x08B87108u); G[4] = G[18]; G[5] = 0x08CB3E80u; G[6] = 0x08AB4CECu; call_here(rt, ctx, 0x08B87108u); G[18] = word(rt, frame.at(0x18u)); G[16] = word(rt, frame.at(0x10u)); G[17] = word(rt, frame.at(0x14u)); } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_223
} // namespace gt::game

#define HOT223(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_223::name, gt::ReturnKind::kind)
HOT223(0x08B9C7D4u, func_08B9C7D4, Word);
HOT223(0x0898037Cu, func_0898037C, Word);
HOT223(0x0899C558u, func_0899C558, Word);
HOT223(0x08BA0394u, func_08BA0394, Word);
HOT223(0x08BA04F4u, func_08BA04F4, Word);
HOT223(0x08BA0654u, func_08BA0654, Word);
HOT223(0x08BA07B4u, func_08BA07B4, Word);
HOT223(0x08BA0914u, func_08BA0914, Word);
HOT223(0x08BA0A74u, func_08BA0A74, Word);
HOT223(0x08BA0BD4u, func_08BA0BD4, Word);
HOT223(0x08BA0E34u, func_08BA0E34, Word);
HOT223(0x08BA0F94u, func_08BA0F94, Word);
HOT223(0x08BA10F4u, func_08BA10F4, Word);
HOT223(0x08BA1254u, func_08BA1254, Word);
HOT223(0x08BBE2D0u, func_08BBE2D0, Word);
HOT223(0x08BC9F18u, func_08BC9F18, Word);
HOT223(0x08BCA078u, func_08BCA078, Word);
HOT223(0x08BCA1D8u, func_08BCA1D8, Word);
HOT223(0x08BCA338u, func_08BCA338, Word);
HOT223(0x08BCA498u, func_08BCA498, Word);
HOT223(0x08BCA5F8u, func_08BCA5F8, Word);
HOT223(0x08BCA758u, func_08BCA758, Word);
HOT223(0x08BCA8B8u, func_08BCA8B8, Word);
HOT223(0x08BCAA18u, func_08BCAA18, Word);
HOT223(0x08BCAB78u, func_08BCAB78, Word);
HOT223(0x08BCACD8u, func_08BCACD8, Word);
HOT223(0x08BCAE38u, func_08BCAE38, Word);
HOT223(0x08BCAF98u, func_08BCAF98, Word);
HOT223(0x08BCB0F8u, func_08BCB0F8, Word);
HOT223(0x08BCB258u, func_08BCB258, Word);
HOT223(0x08C4E6B0u, func_08C4E6B0, Word);
HOT223(0x08981438u, func_08981438, Word);
HOT223(0x0898152Cu, func_0898152C, Word);
HOT223(0x08981810u, func_08981810, Word);
HOT223(0x08981B28u, func_08981B28, Word);
HOT223(0x0898C258u, func_0898C258, Word);
HOT223(0x0898C34Cu, func_0898C34C, Word);
HOT223(0x0898C630u, func_0898C630, Word);
HOT223(0x0898C948u, func_0898C948, Word);
HOT223(0x0898F26Cu, func_0898F26C, Word);
HOT223(0x0898F360u, func_0898F360, Word);
HOT223(0x0898F644u, func_0898F644, Word);
HOT223(0x0898F95Cu, func_0898F95C, Word);
HOT223(0x089954A0u, func_089954A0, Word);
HOT223(0x089F0F5Cu, func_089F0F5C, Word);
HOT223(0x089FD1BCu, func_089FD1BC, Word);
HOT223(0x08A0EF38u, func_08A0EF38, Word);
HOT223(0x08A11D04u, func_08A11D04, Word);
HOT223(0x08A442DCu, func_08A442DC, Word);
HOT223(0x08A55774u, func_08A55774, Word);
HOT223(0x08A58CE8u, func_08A58CE8, Word);
HOT223(0x08A8964Cu, func_08A8964C, Word);
HOT223(0x08AB4EE8u, func_08AB4EE8, Word);
