// Hot batch 310: ninety-seven to one-hundred-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bindings with method tables, record field accessors, a string search,
// a packet builder, a flagged one-time setup, an object constructor and a request allocator).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <utility>

namespace gt::game {
namespace hot_batch_310 {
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

void func_0884EFAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x38u), G[31]); put(rt, frame.at(0x2Cu), G[19]); G[20] = frame.at(0xCu); G[21] = G[4]; G[4] = G[20]; G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x0884D660u); G[16] = word(rt, frame.at(0xCu)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9D198u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0884D3D8u); G[4] = G[20]; G[19] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) > 0) { G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9D158u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(0x10u); call_here(rt, ctx, G[2]); G[4] = G[19]; call_here(rt, ctx, 0x08896FB0u); G[5] = word(rt, frame.at(0x10u)); G[4] = G[2] + 0x80u; G[6] = 0x8u; call_here(rt, ctx, 0x08B7C830u); G[4] = word(rt, frame.at(0x10u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[4] = G[19]; call_here(rt, ctx, 0x08896FB0u); G[16] = frame.at(4u); G[5] = G[2] + 0x80u; G[4] = G[16]; G[17] = frame.at(8u); G[6] = frame.at(2u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = word(rt, frame.at(8u)); if (G[21] != G[17]) { G[4] = G[21]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } G[20] = word(rt, frame.at(0x30u)); G[21] = word(rt, frame.at(0x34u)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x2Cu)); }  } }
void func_0884F138(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); put(rt, frame.at(0x38u), G[31]); put(rt, frame.at(0x2Cu), G[19]); G[20] = frame.at(0xCu); G[21] = G[4]; G[4] = G[20]; G[18] = G[7]; G[17] = G[6]; call_here(rt, ctx, 0x0884D660u); G[16] = word(rt, frame.at(0xCu)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9D198u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x0884D3D8u); G[4] = G[20]; G[19] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); if (static_cast<std::int32_t>(G[17]) > 0) { G[16] = word(rt, G[18]); if (G[16] == 0u) { G[4] = 0x08C9D158u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[5] = G[16]; G[2] = word(rt, G[3] + 0xCu); G[4] = frame.at(0x10u); call_here(rt, ctx, G[2]); G[4] = G[19]; call_here(rt, ctx, 0x08896FB0u); G[5] = word(rt, frame.at(0x10u)); G[4] = G[2] + 0x0u; G[6] = 0x80u; call_here(rt, ctx, 0x08B7C830u); G[4] = word(rt, frame.at(0x10u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x1u); call_here(rt, ctx, 0x08B8542Cu); } } } else { G[4] = G[19]; call_here(rt, ctx, 0x08896FB0u); G[16] = frame.at(4u); G[5] = G[2] + 0x0u; G[4] = G[16]; G[17] = frame.at(8u); G[6] = frame.at(2u); call_here(rt, ctx, 0x08B85EB8u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A6D2D4u); G[5] = word(rt, frame.at(8u)); if (G[21] != G[17]) { G[4] = G[21]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[4] - 0xCu; if (G[16] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0x0u); call_here(rt, ctx, 0x08B8542Cu); } } } G[20] = word(rt, frame.at(0x30u)); G[21] = word(rt, frame.at(0x34u)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x2Cu)); }  } }
// Runs only when a2 (signed) is at least 3: asks the object in a3's slot for a record (func_088248E4 fills the frame's +8),
// then three virtual calls on that object (vtable +0x3C, +0xDC with a1 = 0, +0xD8), the helpers func_088418B4, func_0884177C,
// func_0885CCDC and func_08A97A6C, and func_08A5BAD8 when a0 is not the frame. v0 is the result of the last helper
// (func_08A5B9EC); with a2 < 3 the function returns at once and v0 is left as it was.
void func_08825960(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    if (static_cast<std::int32_t>(ctx.gpr[6]) < 3) return;
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t slot = ctx.gpr[7];
    const std::uint32_t base = frame.at(0u);

    ctx.gpr[4] = frame.at(8u);
    call_here(rt, ctx, 0x088248E4u);
    const std::uint32_t record = word(rt, frame.at(8u));
    if (record == 0u) {
        ctx.gpr[4] = 0x08C99B4Cu;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = frame.at(8u);
    const std::uint32_t record_link = word(rt, record + 0x14u);  // the delay slot of the jal below
    call_here(rt, ctx, 0x08A5B9ECu);

    const std::uint32_t object = word(rt, slot);
    if (object == 0u) {
        ctx.gpr[4] = 0x08C99B24u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = object;
    call_here(rt, ctx, word(rt, word(rt, object) + 0x3Cu));
    const std::uint32_t first_result = ctx.gpr[2];  // the delay slot of the next jal: s4 = v0

    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = slot + 4u;
    call_here(rt, ctx, 0x088418B4u);
    const std::uint32_t handle = word(rt, frame.at(4u));
    if (handle == 0u) {
        ctx.gpr[4] = 0x08C9A174u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = handle;
    call_here(rt, ctx, 0x0884177Cu);
    const std::uint32_t size_result = ctx.gpr[2];  // the delay slot of the bnez below: s3 = v0

    const std::uint32_t object2 = word(rt, slot + 8u);
    if (object2 == 0u) {
        ctx.gpr[4] = 0x08C99B24u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = object2;
    ctx.gpr[5] = 0u;
    call_here(rt, ctx, word(rt, word(rt, object2) + 0xDCu));
    const std::uint32_t second_result = ctx.gpr[2];  // s2 = v0 (the delay slot of the bnez below)

    const std::uint32_t object3 = word(rt, slot + 8u);
    if (object3 == 0u) {
        ctx.gpr[4] = 0x08C99B24u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = object3;
    call_here(rt, ctx, word(rt, word(rt, object3) + 0xD8u));
    const std::uint32_t third_result = ctx.gpr[2];  // t0

    ctx.gpr[4] = record_link;
    ctx.gpr[5] = first_result;
    ctx.gpr[6] = size_result;
    ctx.gpr[7] = second_result;
    ctx.gpr[8] = third_result;
    call_here(rt, ctx, 0x0885CCDCu);
    const std::uint32_t done = ctx.gpr[2];

    ctx.gpr[4] = frame.at(4u);
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = base;
    ctx.gpr[5] = done;
    call_here(rt, ctx, 0x08A97A6Cu);
    ctx.gpr[5] = word(rt, base);  // the delay slot of the beq below
    if (out != base) {
        ctx.gpr[4] = out;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = base;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Asks the object for a record into the frame (func_08B85EB8 with the frame's +4 and +1), calls its vtable slot +0x108 with
// the frame's +4 as the out-parameter, and reads back that record's size. A record that is not the constant 0x08D74FD0 is
// released (func_08B60804, func_08B8542C); then the object's +0x38 is replaced and the rest is sent to func_08A0F03C,
// func_08A5BA08, func_08A5B930, func_08B8850C, func_08B8A004, func_08B8C958 and func_08B8C7DC with two constant tables.
// v0 is the result of the last call (func_08B8C7DC).
void func_088357A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t obj = ctx.gpr[4];
    const std::uint32_t query = word(rt, word(rt, obj) + 0x108u);  // loaded in the delay slot of the first jal

    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = 0x08C9B5DCu;
    ctx.gpr[6] = frame.at(1u);
    call_here(rt, ctx, 0x08B85EB8u);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, query);

    const std::uint32_t entry = word(rt, frame.at(4u));
    const std::uint32_t record = entry - 0xCu;
    ctx.gpr[4] = entry - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (record != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = record;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    call_here(rt, ctx, 0x08A0F03Cu);
    const std::uint32_t found = ctx.gpr[2];
    ctx.gpr[4] = found;
    if (found != 0u) call_here(rt, ctx, 0x08A5BA08u);

    const std::uint32_t previous = word(rt, obj + 0x38u);
    ctx.gpr[4] = previous;
    if (previous != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, obj + 0x38u, found);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CF6F14u;
    ctx.gpr[6] = 0x08835760u;
    call_here(rt, ctx, 0x08B8850Cu);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CF6F24u;
    ctx.gpr[6] = 0x088355B4u;
    call_here(rt, ctx, 0x08B8A004u);

    const std::uint32_t first_a = word(rt, 0x08C880D4u);
    const std::uint32_t first_b = word(rt, 0x08C880D8u);
    const std::uint32_t second_a = word(rt, 0x08C880CCu);
    const std::uint32_t second_b = word(rt, 0x08C880D0u);
    put(rt, frame.at(0x20u), first_a);
    put(rt, frame.at(0x24u), first_b);
    put(rt, frame.at(0x18u), second_a);
    put(rt, frame.at(0x1Cu), second_b);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08C9B5ECu;
    ctx.gpr[6] = frame.at(0x20u);
    ctx.gpr[7] = frame.at(0x18u);
    call_here(rt, ctx, 0x08B8C958u);

    const std::uint32_t third_a = word(rt, 0x08C880C4u);
    const std::uint32_t third_b = word(rt, 0x08C880C8u);
    const std::uint32_t fourth_a = word(rt, 0x08C880BCu);
    const std::uint32_t fourth_b = word(rt, 0x08C880C0u);
    put(rt, frame.at(0x10u), third_a);
    put(rt, frame.at(0x14u), third_b);
    put(rt, frame.at(8u), fourth_a);
    put(rt, frame.at(0xCu), fourth_b);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08C9B5F4u;
    ctx.gpr[6] = frame.at(0x10u);
    ctx.gpr[7] = frame.at(8u);
    call_here(rt, ctx, 0x08B8C7DCu);
}
// The same shape as func_088357A0: a record is asked for into the frame (func_08B85EB8), the object's vtable slot +0x108
// fills it, and its size is read back; a record that is not the constant 0x08D74FD0 is released (func_08B60804,
// func_08B8542C). Then func_089DF9E4 gives the value that replaces the object's +0x38 (after func_08A5BA08 / func_08A5B930
// release the old and the new), and the rest is sent to func_08BFD550, func_08BFD880, func_08BFD704 and func_08B878E8
// with three constant tables. v0 is the result of the last call (func_08B878E8).
void func_089B4E2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t obj = ctx.gpr[4];
    const std::uint32_t query = word(rt, word(rt, obj) + 0x108u);  // loaded in the delay slot of the first jal

    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = 0x08CA57CCu;
    ctx.gpr[6] = frame.at(1u);
    call_here(rt, ctx, 0x08B85EB8u);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, query);

    const std::uint32_t entry = word(rt, frame.at(4u));
    const std::uint32_t record = entry - 0xCu;
    ctx.gpr[4] = entry - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (record != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = record;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    call_here(rt, ctx, 0x089DF9E4u);
    const std::uint32_t found = ctx.gpr[2];
    ctx.gpr[4] = found;
    if (found != 0u) call_here(rt, ctx, 0x08A5BA08u);

    const std::uint32_t previous = word(rt, obj + 0x38u);
    ctx.gpr[4] = previous;
    if (previous != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, obj + 0x38u, found);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CF6F14u;
    ctx.gpr[6] = 0x089B4D10u;
    call_here(rt, ctx, 0x08BFD550u);

    const std::uint32_t first_a = word(rt, 0x08C8C968u);
    const std::uint32_t first_b = word(rt, 0x08C8C96Cu);
    const std::uint32_t second_a = word(rt, 0x08C8C960u);
    const std::uint32_t second_b = word(rt, 0x08C8C964u);
    put(rt, frame.at(0x20u), first_a);
    put(rt, frame.at(0x24u), first_b);
    put(rt, frame.at(0x18u), second_a);
    put(rt, frame.at(0x1Cu), second_b);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CA57DCu;
    ctx.gpr[6] = frame.at(0x20u);
    ctx.gpr[7] = frame.at(0x18u);
    call_here(rt, ctx, 0x08BFD880u);

    const std::uint32_t third_a = word(rt, 0x08C8C958u);
    const std::uint32_t third_b = word(rt, 0x08C8C95Cu);
    const std::uint32_t fourth_a = word(rt, 0x08C8C950u);
    const std::uint32_t fourth_b = word(rt, 0x08C8C954u);
    put(rt, frame.at(0x10u), third_a);
    put(rt, frame.at(0x14u), third_b);
    put(rt, frame.at(8u), fourth_a);
    put(rt, frame.at(0xCu), fourth_b);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CA57E8u;
    ctx.gpr[6] = frame.at(0x10u);
    ctx.gpr[7] = frame.at(8u);
    call_here(rt, ctx, 0x08BFD704u);

    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CA57F4u;
    ctx.gpr[6] = 0x089B4838u;
    ctx.gpr[7] = 0x089B4838u;
    call_here(rt, ctx, 0x08B878E8u);
}
// Mode a2 (0 or 1) decides the path; any other mode returns at once with v0 = 1. Both paths first ask func_0897E844 for a
// record into the frame's +8. Mode 0 reads the record's flag byte (+0x128): when set it calls func_08A85B1C on the record's
// +0x12C word, otherwise func_08A85B1C with -1 on the frame; then the object is released (func_08A5BAD8, unless it is the
// frame's area) and func_08A5B9EC runs on the frame. Mode 1 calls the vtable slot +0x3C of the object in a3's slot; a
// negative result clears the record's flag byte, otherwise the flag becomes the mode and the record's +0x12C word the
// result. Both end with func_08A5B9EC on the frame's +8 (v0 = its result).
void func_08980F94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t obj = ctx.gpr[4];
    const std::uint32_t mode = ctx.gpr[6];
    const std::uint32_t slot = ctx.gpr[7];
    if (mode == 0u) {
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, 0x0897E844u);
        const std::uint32_t record = word(rt, frame.at(8u));
        if (record == 0u) {
            ctx.gpr[4] = 0x08CA3400u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const std::uint32_t flag = load8(record + 0x128u);
        if (flag != 0u) {
            const std::uint32_t target = word(rt, frame.at(8u));
            if (target == 0u) {
                ctx.gpr[4] = 0x08CA3400u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            ctx.gpr[4] = frame.at(4u);
            ctx.gpr[5] = word(rt, target + 0x12Cu);
            call_here(rt, ctx, 0x08A85B1Cu);
            ctx.gpr[5] = word(rt, frame.at(4u));  // the delay slot of the beq below
            if (obj != frame.at(4u)) {
                ctx.gpr[4] = obj;
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            ctx.gpr[4] = frame.at(4u);
            call_here(rt, ctx, 0x08A5B9ECu);
        } else {
            ctx.gpr[4] = frame.at(0u);
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08A85B1Cu);
            ctx.gpr[5] = word(rt, frame.at(0u));  // the delay slot of the beq below
            if (obj != frame.at(0u)) {
                ctx.gpr[4] = obj;
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, 0x08A5B9ECu);
        return;
    }
    if (mode != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[4] = frame.at(8u);
    call_here(rt, ctx, 0x0897E844u);
    const std::uint32_t slot_object = word(rt, slot);
    if (slot_object == 0u) {
        ctx.gpr[4] = 0x08CA3390u;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = slot_object;
    call_here(rt, ctx, word(rt, word(rt, slot_object) + 0x3Cu));
    const std::uint32_t result = ctx.gpr[2];
    if (static_cast<std::int32_t>(result) < 0) {
        const std::uint32_t record = word(rt, frame.at(8u));
        if (record == 0u) {
            ctx.gpr[4] = 0x08CA3400u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        store8(record + 0x128u, 0u);
    } else {
        const std::uint32_t record = word(rt, frame.at(8u));
        if (record == 0u) {
            ctx.gpr[4] = 0x08CA3400u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        store8(record + 0x128u, mode);
        const std::uint32_t target = word(rt, frame.at(8u));
        if (target == 0u) {
            ctx.gpr[4] = 0x08CA3400u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        put(rt, target + 0x12Cu, result);
    }
    ctx.gpr[4] = frame.at(8u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Mode a2 (0 or 1) decides the path; any other mode returns at once with v0 = 1. Both paths first ask func_0897E844 for a
// record into the frame's +8. Mode 0 reads the record's flag byte (+0x168): when set it calls func_08A85B1C on the record's
// +0x16C word, otherwise func_08A85B1C with -1 on the frame; then the object is released (func_08A5BAD8, unless it is the
// frame's area) and func_08A5B9EC runs on the frame. Mode 1 calls the vtable slot +0x3C of the object in a3's slot; a
// negative result clears the record's flag byte, otherwise the flag becomes the mode and the record's +0x16C word the
// result. Both end with func_08A5B9EC on the frame's +8 (v0 = its result).
void func_0898EDC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t obj = ctx.gpr[4];
    const std::uint32_t mode = ctx.gpr[6];
    const std::uint32_t slot = ctx.gpr[7];
    if (mode == 0u) {
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, 0x0898E170u);
        const std::uint32_t record = word(rt, frame.at(8u));
        if (record == 0u) {
            ctx.gpr[4] = 0x08CA3CB8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        const std::uint32_t flag = load8(record + 0x168u);
        if (flag != 0u) {
            const std::uint32_t target = word(rt, frame.at(8u));
            if (target == 0u) {
                ctx.gpr[4] = 0x08CA3CB8u;
                call_here(rt, ctx, 0x08A5BB7Cu);
            }
            ctx.gpr[4] = frame.at(4u);
            ctx.gpr[5] = word(rt, target + 0x16Cu);
            call_here(rt, ctx, 0x08A85B1Cu);
            ctx.gpr[5] = word(rt, frame.at(4u));  // the delay slot of the beq below
            if (obj != frame.at(4u)) {
                ctx.gpr[4] = obj;
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            ctx.gpr[4] = frame.at(4u);
            call_here(rt, ctx, 0x08A5B9ECu);
        } else {
            ctx.gpr[4] = frame.at(0u);
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08A85B1Cu);
            ctx.gpr[5] = word(rt, frame.at(0u));  // the delay slot of the beq below
            if (obj != frame.at(0u)) {
                ctx.gpr[4] = obj;
                call_here(rt, ctx, 0x08A5BAD8u);
            }
            ctx.gpr[4] = frame.at(0u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
        ctx.gpr[4] = frame.at(8u);
        call_here(rt, ctx, 0x08A5B9ECu);
        return;
    }
    if (mode != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    ctx.gpr[4] = frame.at(8u);
    call_here(rt, ctx, 0x0898E170u);
    const std::uint32_t slot_object = word(rt, slot);
    if (slot_object == 0u) {
        ctx.gpr[4] = 0x08CA3C7Cu;
        call_here(rt, ctx, 0x08A5BB7Cu);
    }
    ctx.gpr[4] = slot_object;
    call_here(rt, ctx, word(rt, word(rt, slot_object) + 0x3Cu));
    const std::uint32_t result = ctx.gpr[2];
    if (static_cast<std::int32_t>(result) < 0) {
        const std::uint32_t record = word(rt, frame.at(8u));
        if (record == 0u) {
            ctx.gpr[4] = 0x08CA3CB8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        store8(record + 0x168u, 0u);
    } else {
        const std::uint32_t record = word(rt, frame.at(8u));
        if (record == 0u) {
            ctx.gpr[4] = 0x08CA3CB8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        store8(record + 0x168u, mode);
        const std::uint32_t target = word(rt, frame.at(8u));
        if (target == 0u) {
            ctx.gpr[4] = 0x08CA3CB8u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        put(rt, target + 0x16Cu, result);
    }
    ctx.gpr[4] = frame.at(8u);
    call_here(rt, ctx, 0x08A5B9ECu);
}
// Returns a0 (v0 = a0 on every path). When the record in a2's slot has no inner word (word(v1 - 0xC) == 0) it asks the object
// func_08B85EB8 for it into the frame's +4; otherwise it builds three values through func_08A9BE00, func_08B88F44,
// func_08AA45F8 and func_08AA51E0 in the frame, then releases each of three entries with func_08B60804 / func_08B8542C
// (sizes of the 0x08D74FD0 table entry are skipped) and calls func_08AA553C and func_08B88F44 on the object.
void func_08A9CD70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t out = ctx.gpr[4];
    const std::uint32_t slot = ctx.gpr[6];
    const std::uint32_t inner = word(rt, slot);
    if (word(rt, inner - 0xCu) == 0u) {
        ctx.gpr[5] = 0x08C8FA68u;
        ctx.gpr[6] = frame.at(4u);
        call_here(rt, ctx, 0x08B85EB8u);
        ctx.gpr[2] = out;
        return;
    }

    const std::uint32_t source = ctx.gpr[5];
    ctx.gpr[4] = source;
    call_here(rt, ctx, 0x08A9BE00u);
    ctx.gpr[4] = frame.at(0xCu);
    ctx.gpr[5] = ctx.gpr[2];
    call_here(rt, ctx, 0x08B88F44u);
    ctx.gpr[4] = frame.at(8u);
    call_here(rt, ctx, 0x08AA45F8u);
    ctx.gpr[4] = frame.at(0x10u);
    ctx.gpr[5] = frame.at(8u);
    ctx.gpr[6] = slot;
    call_here(rt, ctx, 0x08AA51E0u);

    const std::uint32_t first = word(rt, frame.at(8u));
    std::uint32_t entry = first - 0xCu;
    if (entry != 0x08D74FD0u) {
        ctx.gpr[4] = first - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = entry;
            ctx.gpr[5] = frame.at(3u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    entry = frame.at(0x14u);
    ctx.gpr[4] = entry;
    ctx.gpr[5] = frame.at(0xCu);
    ctx.gpr[6] = frame.at(0x10u);
    call_here(rt, ctx, 0x08AA553Cu);
    ctx.gpr[4] = out;
    ctx.gpr[5] = entry;
    call_here(rt, ctx, 0x08B88F44u);

    const std::uint32_t second = word(rt, frame.at(0x14u));
    if (second - 0xCu != 0x08D74FD0u) {
        ctx.gpr[4] = second - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = second - 0xCu;
            ctx.gpr[5] = frame.at(2u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    const std::uint32_t third = word(rt, frame.at(0x10u));
    if (third - 0xCu != 0x08D74FD0u) {
        ctx.gpr[4] = third - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = third - 0xCu;
            ctx.gpr[5] = frame.at(1u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    const std::uint32_t fourth = word(rt, frame.at(0xCu));
    if (fourth - 0xCu != 0x08D74FD0u) {
        ctx.gpr[4] = fourth - 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = fourth - 0xCu;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    ctx.gpr[2] = out;
}
void func_08A75738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[21] = G[7]; G[20] = G[4]; G[19] = G[5]; G[18] = 0x08CB0000u; G[17] = frame.at(4u); G[16] = G[6]; call_here(rt, ctx, 0x08A98220u); G[2] = 0x08CD3AE8u; G[7] = 0x08CB0D94u; put(rt, G[20], G[2]); G[5] = G[16]; G[6] = 0u; G[16] = frame.at(8u); G[4] = G[17]; call_here(rt, ctx, 0x08A7F8E8u); G[5] = G[17]; G[4] = G[16]; call_here(rt, ctx, 0x08B88F44u); G[6] = 2u; G[4] = G[16]; G[5] = 0x08CB0D94u; call_here(rt, ctx, 0x08BEED1Cu); G[3] = word(rt, G[19]); G[17] = frame.at(0xCu); G[5] = G[16]; G[18] = word(rt, G[3] + 4u); G[4] = G[17]; call_here(rt, ctx, 0x08B88F44u); G[4] = G[18]; call_here(rt, ctx, 0x08B35F60u); G[16] = G[20] + 0x14u; G[4] = G[17]; G[5] = G[18]; G[6] = G[2]; call_here(rt, ctx, 0x08BEED1Cu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08A69654u); G[2] = 0x08D70000u; G[17] = 0x08D74FD0u; G[3] = word(rt, frame.at(0xCu)); G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x2u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, frame.at(0x8u)); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x1u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, frame.at(0x4u)); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0x0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[20] + 0x18u; G[5] = G[21]; call_here(rt, ctx, 0x08A76ABCu); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_08A9C340(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[2] = load8(G[4] + 0x7Cu); G[18] = G[4]; if (G[2] == 0u) { G[2] = 1u; store8(G[4] + 0x7Cu, G[2]); G[4] = 0u; call_here(rt, ctx, 0x08A920E0u); G[17] = G[2]; if (G[2] != 0u) { G[16] = G[2]; do { G[2] = word(rt, G[16] + 4u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16] + 0x10u); } while (G[16] != 0u); G[16] = G[17]; do { G[2] = word(rt, G[16] + 8u); call_here(rt, ctx, G[2]); G[16] = word(rt, G[16] + 0x10u); } while (G[16] != 0u); } G[16] = frame.at(8u); G[17] = G[18] + 0x34u; G[4] = G[16]; call_here(rt, ctx, 0x08AA0AA4u); G[5] = word(rt, frame.at(8u)); if (G[17] != G[16]) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = 4u; G[4] = 0x38u; call_here(rt, ctx, 0x08A5BC20u); G[5] = 0x08CF6F0Cu; G[4] = G[2]; G[17] = frame.at(4u); G[16] = G[2]; G[19] = G[18] + 0x38u; call_here(rt, ctx, 0x08A7E914u); G[4] = G[17]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); G[5] = word(rt, frame.at(4u)); if (G[19] != G[17]) { G[4] = G[19]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[16] = word(rt, G[18] + 0x38u); if (G[16] == 0u) { G[4] = 0x08CB2570u; call_here(rt, ctx, 0x08A5BB7Cu); } G[5] = word(rt, G[18] + 0x34u); G[4] = G[16]; call_here(rt, ctx, 0x08A7BE18u); G[16] = word(rt, G[18] + 0x34u); if (G[16] == 0u) { G[4] = 0x08CB2570u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[6] = 0x08CF6F38u; G[5] = G[18] + 0x3Cu; call_here(rt, ctx, 0x08A7BFD0u); G[16] = word(rt, G[18] + 0x34u); if (G[16] == 0u) { G[4] = 0x08CB2570u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; G[5] = G[18] + 0x40u; G[6] = 0x08CF6FECu; call_here(rt, ctx, 0x08A7BFD0u); } G[18] = word(rt, frame.at(0x18u)); G[19] = word(rt, frame.at(0x1Cu)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); }  } }
void func_088E6E14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { bool tail = true; { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x0u), G[16]); G[18] = G[5]; G[5] = 0xFFFFFFFFu; G[17] = G[4]; G[2] = word(rt, G[4]); G[16] = word(rt, G[2] + 0xACu); call_here(rt, ctx, 0x088E6D90u); G[7] = G[3]; G[6] = G[2]; G[5] = 0x50u; G[4] = G[16]; call_here(rt, ctx, 0x088EF438u); call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B09974u); G[6] = G[2]; G[5] = 3u; G[4] = G[16]; call_here(rt, ctx, 0x088EF430u); G[2] = word(rt, G[17]); G[4] = word(rt, G[2] + 0xA8u); call_here(rt, ctx, 0x08B08A88u); G[3] = 0u; G[6] = G[2]; G[7] = 0u; G[5] = 0x18u; G[4] = G[16]; call_here(rt, ctx, 0x088EF438u); G[2] = word(rt, G[17]); G[4] = word(rt, G[2] + 0xA8u); call_here(rt, ctx, 0x08B08A70u); G[3] = sra(G[2], 31); G[6] = G[2]; G[7] = G[3]; G[4] = G[16]; G[5] = 5u; call_here(rt, ctx, 0x088EF438u); G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x550u); G[6] = G[2]; G[7] = sra(G[6], 31); G[4] = G[16]; G[5] = 0x6u; call_here(rt, ctx, 0x088EF438u); G[4] = word(rt, G[17]); G[2] = 0xFFFFFFFFu; G[3] = word(rt, G[4] + 0x548u); if (G[3] == G[2]) { G[4] = 0u; } else { G[2] = word(rt, G[4] + 0x54Cu); G[4] = G[3] == G[2] ? 1u : 0u; } G[6] = G[4]; G[7] = 0u; G[4] = G[16]; G[5] = 4u; call_here(rt, ctx, 0x088EF438u); G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x548u); G[6] = G[2]; G[7] = sra(G[6], 31); G[4] = G[16]; G[5] = 0x1u; call_here(rt, ctx, 0x088EF438u); G[2] = word(rt, G[17]); G[4] = word(rt, G[2] + 0xA8u); call_here(rt, ctx, 0x08B08AA0u); G[6] = G[2]; G[4] = G[16]; G[5] = 0x2Eu; call_here(rt, ctx, 0x088EF430u); G[3] = word(rt, G[17]); G[2] = word(rt, G[3] + 0x54Cu); G[6] = G[2]; G[7] = sra(G[6], 31); G[4] = G[16]; G[5] = 0x2u; call_here(rt, ctx, 0x088EF438u); G[6] = G[18]; G[7] = sra(G[6], 31); G[4] = G[16]; G[5] = 0x17u; call_here(rt, ctx, 0x088EF438u); G[4] = G[16]; G[18] = word(rt, frame.at(0x8u)); G[17] = word(rt, frame.at(0x4u)); G[16] = word(rt, frame.at(0x0u)); }  if (tail) jump(ctx, 0x088EF440u); } } }
void func_088E5E60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); G[2] = 1u; G[21] = G[5]; G[20] = G[6]; G[17] = G[4]; G[4] = word(rt, G[4]); G[3] = word(rt, G[4] + 0x534u); G[19] = G[7]; if (G[3] == G[2]) { G[2] = 0u; } else { G[4] += 0xECu; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17]); G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = word(rt, G[4] + 0x548u); call_here(rt, ctx, G[2]); G[4] = word(rt, G[17]); G[18] = G[2]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x50u); G[5] = 0xFFFFFFFFu; call_here(rt, ctx, G[2]); G[16] = G[2]; if (G[18] != 0u && G[2] != 0u) { G[3] = word(rt, G[18] + 0x28u); G[2] = word(rt, G[2] + 0x28u); if (G[3] != G[2]) { G[16] = 0u; } else { G[3] = word(rt, G[18] + 0x2Cu); G[2] = word(rt, G[16] + 0x2Cu); if (G[3] != G[2]) G[16] = 0u; } } G[4] = word(rt, G[17]); G[4] += 0xECu; call_here(rt, ctx, 0x08B3457Cu); G[2] = 0u; if (G[16] != 0u) { G[4] = word(rt, G[17]); G[4] += 0xC4u; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[17] + 4u); if (G[4] != 0u) { G[4] += 0xC4u; call_here(rt, ctx, 0x08B344E0u); } G[4] = word(rt, G[17]); G[5] = 1u; call_here(rt, ctx, 0x088ED374u); G[16] = G[2]; if (G[2] != 0u) { G[7] = 1u; put(rt, G[2], G[21]); put(rt, G[2] + 4u, G[20]); store8(G[2] + 8u, G[7]); store8(G[2] + 9u, 0u); if (G[19] != 0u) { G[6] = word(rt, G[19] + 0x10u); G[2] = word(rt, G[19]); G[3] = word(rt, G[19] + 4u); G[4] = word(rt, G[19] + 8u); G[5] = word(rt, G[19] + 0xCu); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 0x10u, G[3]); put(rt, G[16] + 0x14u, G[4]); put(rt, G[16] + 0x18u, G[5]); put(rt, G[16] + 0x1Cu, G[6]); store8(G[16] + 9u, G[7]); } } G[4] = word(rt, G[17] + 4u); if (G[4] != 0u) { G[4] += 0xC4u; call_here(rt, ctx, 0x08B3457Cu); } G[4] = word(rt, G[17]); G[4] += 0xC4u; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[16] != 0u ? 1u : 0u; } } G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); }  } }
// Allocates a 0x38-byte record (func_08A5BC20, size 4), hands it to func_08A7E914 and func_08A76AB4 (the object in a0 and the
// frame's +4), then runs six checked calls on the object's word (func_08B86FB0 with a1 / a2 constants; a zero word is
// reported first through func_08A5BB7C). v0 = the object (a0) on every path.
void func_08AA4468(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t out = ctx.gpr[4];
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = 0x08CB2CDCu;
    call_here(rt, ctx, 0x08A69B3Cu);
    ctx.gpr[4] = 0x38u;
    ctx.gpr[5] = 4u;
    call_here(rt, ctx, 0x08A5BC20u);
    const std::uint32_t record = ctx.gpr[2];
    ctx.gpr[4] = record;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A7E914u);
    ctx.gpr[4] = out;
    ctx.gpr[5] = frame.at(4u);
    put(rt, frame.at(4u), record);  // the delay slot of the jal below
    call_here(rt, ctx, 0x08A76AB4u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, 0x08A69D68u);

    const auto checked = [&rt, &ctx, out](std::uint32_t a1, std::uint32_t a2) {
        const std::uint32_t object = word(rt, out);
        if (object == 0u) {
            ctx.gpr[4] = 0x08CB2CE4u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        ctx.gpr[4] = object;
        ctx.gpr[5] = a1;
        ctx.gpr[6] = a2;
        call_here(rt, ctx, 0x08B86FB0u);
    };
    checked(0x08CB2CECu, 0x08AA575Cu);
    checked(0x08CB2CF8u, 0x08AA53C4u);
    checked(0x08CB2D04u, 0x08AA4B5Cu);
    checked(0x08CB2D10u, 0x08AA4A54u);
    checked(0x08CB2D1Cu, 0x08AA49B8u);
    checked(0x08CB2D2Cu, 0x08AA48E0u);
    ctx.gpr[2] = out;
}
// Asks the object (a0) for a 0xF0-byte table: the object's vtable slot +0x108 fills the frame's +4 record, whose size word
// is checked (func_08B60804, func_08B8542C), then func_08A76A94 gives a value that replaces the object's +0x38 (the old one
// released through func_08A5B930 / func_08A5BA08), and three calls on the object follow (func_08B8850C, func_08B8A004,
// func_08B878E8). The constant table at 0x08C8F518 is copied into the frame at +8, and func_08C2A7B8 runs on each 0xC-byte
// entry until its first word equals the constant word at 0x08CF6FDC. v0 = that word on every path.
void func_08A889E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x120u);
    const std::uint32_t obj = ctx.gpr[4];
    const std::uint32_t query = word(rt, word(rt, obj) + 0x108u);  // loaded in the delay slot of the first jal

    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = 0x08CB19CCu;
    ctx.gpr[6] = frame.at(1u);
    call_here(rt, ctx, 0x08B85EB8u);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, query);

    const std::uint32_t entry = word(rt, frame.at(4u));
    const std::uint32_t record = entry - 0xCu;
    ctx.gpr[4] = entry - 4u;  // the delay slot of the beq below
    if (record != 0x08D74FD0u) {
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = record;  // the delay slot of the bgtz below
        if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) {
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    call_here(rt, ctx, 0x08A76A94u);
    const std::uint32_t found = ctx.gpr[2];
    if (found != 0u) {
        ctx.gpr[4] = found;
        call_here(rt, ctx, 0x08A5BA08u);
    }

    const std::uint32_t previous = word(rt, obj + 0x38u);
    ctx.gpr[4] = previous;
    if (previous != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, obj + 0x38u, found);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CF6F14u;
    ctx.gpr[6] = 0x08A889A0u;
    call_here(rt, ctx, 0x08B8850Cu);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CF6F24u;
    ctx.gpr[6] = 0x08A87DC4u;
    call_here(rt, ctx, 0x08B8A004u);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CB19D4u;
    ctx.gpr[6] = 0x08A8781Cu;
    ctx.gpr[7] = 0x08A8781Cu;
    call_here(rt, ctx, 0x08B878E8u);

    // The 240-byte table copy (16 bytes per iteration, four words each) into the frame at +8.
    const std::uint32_t table = 0x08C8F518u;
    for (std::uint32_t offset = 0u; offset < 0xF0u; offset += 4u) {
        put(rt, frame.at(8u + offset), word(rt, table + offset));
    }
    ctx.gpr[7] = table + 0xF0u;
    ctx.gpr[8] = frame.at(0xF8u);
    ctx.gpr[9] = table + 0xF0u;

    const std::uint32_t expected = word(rt, 0x08CF6FDCu);
    ctx.gpr[5] = word(rt, frame.at(8u));
    std::uint32_t value = word(rt, ctx.gpr[5]);
    if (value != expected) {
        std::uint32_t cursor = frame.at(0xCu);
        std::uint32_t next = frame.at(0x14u);
        do {
            ctx.gpr[4] = obj;
            ctx.gpr[6] = cursor;
            call_here(rt, ctx, 0x08C2A7B8u);
            ctx.gpr[5] = word(rt, next);
            cursor += 0xCu;
            value = word(rt, ctx.gpr[5]);
            next += 0xCu;
        } while (value != expected);
    }
    ctx.gpr[2] = expected;
    ctx.gpr[3] = expected;
}
// Asks the object (a0) for a 0xF0-byte table: the object's vtable slot +0x108 fills the frame's +4 record, whose size word
// is checked (func_08B60804, func_08B8542C), then func_08A76A94 gives a value that replaces the object's +0x38 (the old one
// released through func_08A5B930 / func_08A5BA08), and three calls on the object follow (func_08B8850C, func_08B8A004,
// func_08B878E8). The constant table at 0x08C8F648 is copied into the frame at +8, and func_08C2A9E8 runs on each 0xC-byte
// entry until its first word equals the constant word at 0x08CF6FDC. v0 = that word on every path.
void func_08A8BD64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x120u);
    const std::uint32_t obj = ctx.gpr[4];
    const std::uint32_t query = word(rt, word(rt, obj) + 0x108u);  // loaded in the delay slot of the first jal

    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = 0x08CB1C58u;
    ctx.gpr[6] = frame.at(1u);
    call_here(rt, ctx, 0x08B85EB8u);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, query);

    const std::uint32_t entry = word(rt, frame.at(4u));
    const std::uint32_t record = entry - 0xCu;
    ctx.gpr[4] = entry - 4u;  // the delay slot of the beq below
    if (record != 0x08D74FD0u) {
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = record;  // the delay slot of the bgtz below
        if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) {
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    call_here(rt, ctx, 0x08A76A94u);
    const std::uint32_t found = ctx.gpr[2];
    if (found != 0u) {
        ctx.gpr[4] = found;
        call_here(rt, ctx, 0x08A5BA08u);
    }

    const std::uint32_t previous = word(rt, obj + 0x38u);
    ctx.gpr[4] = previous;
    if (previous != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, obj + 0x38u, found);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CF6F14u;
    ctx.gpr[6] = 0x08A8BD1Cu;
    call_here(rt, ctx, 0x08B8850Cu);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CF6F24u;
    ctx.gpr[6] = 0x08A8AF5Cu;
    call_here(rt, ctx, 0x08B8A004u);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CB1C60u;
    ctx.gpr[6] = 0x08A8A9C8u;
    ctx.gpr[7] = 0x08A8A9C8u;
    call_here(rt, ctx, 0x08B878E8u);

    // The 240-byte table copy (16 bytes per iteration, four words each) into the frame at +8.
    const std::uint32_t table = 0x08C8F648u;
    for (std::uint32_t offset = 0u; offset < 0xF0u; offset += 4u) {
        put(rt, frame.at(8u + offset), word(rt, table + offset));
    }
    ctx.gpr[7] = table + 0xF0u;
    ctx.gpr[8] = frame.at(0xF8u);
    ctx.gpr[9] = table + 0xF0u;

    const std::uint32_t expected = word(rt, 0x08CF6FDCu);
    ctx.gpr[5] = word(rt, frame.at(8u));
    std::uint32_t value = word(rt, ctx.gpr[5]);
    if (value != expected) {
        std::uint32_t cursor = frame.at(0xCu);
        std::uint32_t next = frame.at(0x14u);
        do {
            ctx.gpr[4] = obj;
            ctx.gpr[6] = cursor;
            call_here(rt, ctx, 0x08C2A9E8u);
            ctx.gpr[5] = word(rt, next);
            cursor += 0xCu;
            value = word(rt, ctx.gpr[5]);
            next += 0xCu;
        } while (value != expected);
    }
    ctx.gpr[2] = expected;
    ctx.gpr[3] = expected;
}
// Asks the object (a0) for a 0x60-byte table: the object's vtable slot +0x108 fills the frame's +4 record, whose size word
// is checked (func_08B60804, func_08B8542C), then func_08A76A94 gives a value that replaces the object's +0x38 (the old one
// released through func_08A5B930 / func_08A5BA08), and three calls on the object follow (func_08B8850C, func_08B8A004,
// func_08B878E8). The constant table at 0x08C8F98C is copied into the frame at +8, and func_08C2DB60 runs on each 0xC-byte
// entry until its first word equals the constant word at 0x08CF6FDC. v0 = that word on every path.
void func_08A97FF8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    const std::uint32_t obj = ctx.gpr[4];
    const std::uint32_t query = word(rt, word(rt, obj) + 0x108u);  // loaded in the delay slot of the first jal

    ctx.gpr[4] = frame.at(4u);
    ctx.gpr[5] = 0x08CB2310u;
    ctx.gpr[6] = frame.at(1u);
    call_here(rt, ctx, 0x08B85EB8u);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, query);

    const std::uint32_t entry = word(rt, frame.at(4u));
    const std::uint32_t record = entry - 0xCu;
    ctx.gpr[4] = entry - 4u;  // the delay slot of the beq below
    if (record != 0x08D74FD0u) {
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = record;  // the delay slot of the bgtz below
        if (static_cast<std::int32_t>(ctx.gpr[2]) <= 0) {
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
    call_here(rt, ctx, 0x08A76A94u);
    const std::uint32_t found = ctx.gpr[2];
    if (found != 0u) {
        ctx.gpr[4] = found;
        call_here(rt, ctx, 0x08A5BA08u);
    }

    const std::uint32_t previous = word(rt, obj + 0x38u);
    ctx.gpr[4] = previous;
    if (previous != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, obj + 0x38u, found);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CF6F14u;
    ctx.gpr[6] = 0x08A97C30u;
    call_here(rt, ctx, 0x08B8850Cu);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CF6F24u;
    ctx.gpr[6] = 0x08A978D4u;
    call_here(rt, ctx, 0x08B8A004u);
    ctx.gpr[4] = obj;
    ctx.gpr[5] = 0x08CB2318u;
    ctx.gpr[6] = 0x08A974C8u;
    ctx.gpr[7] = 0x08A974C8u;
    call_here(rt, ctx, 0x08B878E8u);

    // The 96-byte table copy (16 bytes per iteration, four words each) into the frame at +8.
    const std::uint32_t table = 0x08C8F98Cu;
    for (std::uint32_t offset = 0u; offset < 0x60u; offset += 4u) {
        put(rt, frame.at(8u + offset), word(rt, table + offset));
    }
    ctx.gpr[7] = table + 0x60u;
    ctx.gpr[8] = frame.at(0x68u);
    ctx.gpr[9] = table + 0x60u;

    const std::uint32_t expected = word(rt, 0x08CF6FDCu);
    ctx.gpr[5] = word(rt, frame.at(8u));
    std::uint32_t value = word(rt, ctx.gpr[5]);
    if (value != expected) {
        std::uint32_t cursor = frame.at(0xCu);
        std::uint32_t next = frame.at(0x14u);
        do {
            ctx.gpr[4] = obj;
            ctx.gpr[6] = cursor;
            call_here(rt, ctx, 0x08C2DB60u);
            ctx.gpr[5] = word(rt, next);
            cursor += 0xCu;
            value = word(rt, ctx.gpr[5]);
            next += 0xCu;
        } while (value != expected);
    }
    ctx.gpr[2] = expected;
    ctx.gpr[3] = expected;
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_310
} // namespace gt::game

#define HOT310(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_310::name, gt::ReturnKind::kind)
// HOT310(0x0884EFACu, func_0884EFAC, Word);  // no comparable synthetic case yet
// HOT310(0x0884F138u, func_0884F138, Word);  // no comparable synthetic case yet
HOT310(0x08825960u, func_08825960, Word);
HOT310(0x088357A0u, func_088357A0, Word);
HOT310(0x089B4E2Cu, func_089B4E2C, Word);
HOT310(0x08980F94u, func_08980F94, Word);
HOT310(0x0898EDC8u, func_0898EDC8, Word);
HOT310(0x08A9CD70u, func_08A9CD70, Word);
// HOT310(0x08A75738u, func_08A75738, Word);  // no comparable synthetic case yet
// HOT310(0x08A9C340u, func_08A9C340, Word);  // left unregistered: routes reach this one-time setup, and registering it un-verifies ~390 callees (docs/FINDINGS.md)
// HOT310(0x088E6E14u, func_088E6E14, Word);  // no comparable synthetic case yet
// HOT310(0x088E5E60u, func_088E5E60, Word);  // no comparable synthetic case yet
HOT310(0x08AA4468u, func_08AA4468, Word);
HOT310(0x08A889E4u, func_08A889E4, Word);
HOT310(0x08A8BD64u, func_08A8BD64, Word);
HOT310(0x08A97FF8u, func_08A97FF8, Word);
