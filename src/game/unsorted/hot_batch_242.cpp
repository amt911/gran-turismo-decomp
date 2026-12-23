// Hot batch 242: sixty- to sixty-one-instruction functions no route reaches, written by hand from `tools.disasm` and verified
// by synthetic cases (quaternion products, sorted inserts, pointer-to-member calls and record copies).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_242 {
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

// A guest call with the argument registers set as the original sets them before the jal; v0 / v1 / f0 afterwards are the callee's.
std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target,
                       std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08BF0784(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x38u), G[18]); G[18] = G[5]; put(rt, frame.at(0x30u), G[16]); G[16] = G[4]; put(rt, frame.at(0x3Cu), G[31]); put(rt, frame.at(0x34u), G[17]); G[7] = word(rt, G[4] + 0x18u); G[6] = word(rt, G[6]); G[5] = word(rt, G[16] + 0x14u); G[4] = sra(G[7], 1); G[3] = G[7] & 1u; G[4] = G[6] + G[4]; G[2] = G[5]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[5]; G[2] = word(rt, G[2]); } else { G[4] = sra(G[7], 1); G[4] = G[6] + G[4]; } call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = sra(G[2], 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); G[16] = frame.at(0x10u); G[5] = G[2]; G[17] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x0896418Cu); G[2] = word(rt, G[17] + 0x10u); G[4] = frame.at(0u); G[5] = G[16]; put(rt, frame.at(0x20u), G[2]); call_here(rt, ctx, 0x08BEFE64u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } } }
void func_08C0CA90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x14u), G[21]); G[21] = G[5]; G[5] += 0x40u; put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); G[3] = word(rt, G[4] + 4u); G[20] = G[4]; if (G[5] != G[3]) { G[2] = G[3] - G[5]; G[19] = sra(G[2], 6); G[17] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[16] = G[21]; G[18] = 0u; do { G[3] = word(rt, G[17] + 8u); ctx.fpr[0] = float_at(rt, G[17] + 0xCu); ctx.fpr[1] = float_at(rt, G[17] + 0x10u); ctx.fpr[2] = float_at(rt, G[17] + 0x14u); ctx.fpr[3] = float_at(rt, G[17] + 0x18u); ctx.fpr[4] = float_at(rt, G[17] + 0x1Cu); G[2] = word(rt, G[17] + 4u); G[4] = G[16] + 0x20u; G[5] = G[17] + 0x20u; put(rt, G[16] + 8u, G[3]); G[18] += 1u; put_float(rt, G[16] + 0xCu, ctx.fpr[0]); put_float(rt, G[16] + 0x10u, ctx.fpr[1]); put_float(rt, G[16] + 0x14u, ctx.fpr[2]); put_float(rt, G[16] + 0x18u, ctx.fpr[3]); put_float(rt, G[16] + 0x1Cu, ctx.fpr[4]); put(rt, G[16] + 4u, G[2]); call_here(rt, ctx, 0x089FB570u); G[4] = G[16] + 0x30u; G[5] = G[17] + 0x30u; call_here(rt, ctx, 0x089FB570u); G[17] += 0x40u; G[16] += 0x40u; } while (G[19] != G[18]); G[3] = word(rt, G[20] + 4u); } } G[4] = G[3] - 0x40u; put(rt, G[20] + 4u, G[4]); G[2] = word(rt, G[3] - 0x40u); G[3] = word(rt, G[2]); call_here(rt, ctx, G[3]); G[2] = G[21]; G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
void func_0884308C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(0xCu); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[19]; put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[17] = frame.at(8u); call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(0xCu)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[5] = G[2] + 0x20u; G[6] = frame.at(1u); G[4] = G[20]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[20]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08855B74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(0xCu); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[19]; put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[17] = frame.at(8u); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(0xCu)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x088A6184u); G[5] = G[2]; G[6] = frame.at(1u); G[4] = G[20]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[20]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(8u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_0880D054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[31]); G[2] = G[5]; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[6]; G[6] = frame.at(1u); put(rt, frame.at(0x18u), G[18]); G[18] = G[7]; put(rt, frame.at(0x10u), G[16]); G[16] = frame.at(4u); put(rt, frame.at(0x14u), G[17]); G[5] = sext(load8(G[5]), 8); G[17] = word(rt, G[4] + 4u); G[4] = G[16]; G[5] ^= 0x2Fu; G[5] = G[5] == 0u ? 1u : 0u; G[5] = G[2] + G[5]; call_here(rt, ctx, 0x08B85EB8u); G[4] = G[17]; G[5] = G[16]; G[7] = frame.at(8u); G[6] = frame.at(2u); call_here(rt, ctx, 0x089A3348u); G[3] = word(rt, frame.at(4u)); G[17] = G[2]; G[16] = G[3] - 0xCu; G[2] = 0x08D74FD0u; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[6] = word(rt, frame.at(8u)); if (static_cast<std::int32_t>(G[18]) >= 0) { G[2] = G[18] < G[6] ? 1u : 0u; if (G[2] != 0u) { G[6] = G[18]; put(rt, frame.at(8u), G[18]); } } G[4] = G[19]; G[5] = G[17]; call_here(rt, ctx, 0x08B79A88u); G[3] = load8(frame.at(2u)); G[4] = G[17]; if (G[3] != 0u) call_here(rt, ctx, 0x08B35254u); G[2] = word(rt, frame.at(8u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Shared by func_08978F6C (field 0x174) and func_08979060 (field 0x176). a2 == 0: the object at a0 is looked up through
// func_08978000 and its 16-bit field is passed to func_08A85B1C; a2 == 1: the object is looked up the same way, the
// field's pointer chain is followed (a vtable call at slot 0x3C with a0 = the inner object) and the 16-bit result is
// stored back into the field. Other a2 values only leave v0 = 1.
static void update_object_field(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::uint32_t field) {
    const std::uint32_t self = G[4];
    const std::uint32_t item = G[7];
    const std::uint32_t out_slot = frame.at(4u);  // sp+4: out parameter of func_08978000
    const std::uint32_t sp_out = frame.at(0u);    // sp+0: out parameter of func_08A85B1C
    if (G[6] == 0u) {
        G[4] = out_slot;
        call_here(rt, ctx, 0x08978000u);
        const std::uint32_t object = word(rt, out_slot);
        if (object == 0u) { G[4] = 0x08CA2F94u; call_here(rt, ctx, 0x08A5BB7Cu); }
        G[5] = sext(load16(object + field), 16);
        G[4] = sp_out;
        call_here(rt, ctx, 0x08A85B1Cu);
        G[5] = word(rt, sp_out);
        if (self != sp_out) { G[4] = self; call_here(rt, ctx, 0x08A5BAD8u); }
        G[4] = sp_out;
        call_here(rt, ctx, 0x08A5B9ECu);
        G[4] = out_slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        G[2] = 1u;
        if (G[6] == G[2]) {
            G[4] = out_slot;
            call_here(rt, ctx, 0x08978000u);
            const std::uint32_t object = word(rt, out_slot);
            if (object == 0u) { G[4] = 0x08CA2F94u; call_here(rt, ctx, 0x08A5BB7Cu); }
            const std::uint32_t owner = word(rt, item);
            if (owner == 0u) { G[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); }
            G[3] = word(rt, owner);
            G[2] = word(rt, G[3] + 0x3Cu);
            G[4] = owner;
            call_here(rt, ctx, G[2]);
            store16(object + field, G[2]);
            G[4] = out_slot;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
}

void func_08978F6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    update_object_field(rt, ctx, frame, 0x174u);
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
void func_08979060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0x14u), G[17]);
    put(rt, frame.at(0x10u), G[16]);
    put(rt, frame.at(0x1Cu), G[31]);
    put(rt, frame.at(0x18u), G[18]);
    update_object_field(rt, ctx, frame, 0x176u);
    G[18] = word(rt, frame.at(0x18u));
    G[17] = word(rt, frame.at(0x14u));
    G[16] = word(rt, frame.at(0x10u));
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_242
} // namespace gt::game

#define HOT242(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_242::name, gt::ReturnKind::kind)
// HOT242(0x08BF0784u, func_08BF0784, Word);  // no comparable synthetic case yet
// HOT242(0x08C0CA90u, func_08C0CA90, Word);  // no comparable synthetic case yet
// HOT242(0x0884308Cu, func_0884308C, Word);  // no comparable synthetic case yet
// HOT242(0x08855B74u, func_08855B74, Word);  // no comparable synthetic case yet
// HOT242(0x0880D054u, func_0880D054, Word);  // no comparable synthetic case yet
HOT242(0x08978F6Cu, func_08978F6C, Word);
HOT242(0x08979060u, func_08979060, Word);
