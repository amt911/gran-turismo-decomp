// Hot batch 322: functions no route reaches (arbitrary control flow: several exits, tail calls, loops and FPU arithmetic),
// drafted from `tools.disasm` with a register-level emitter (pipeline/bodyg.py: labels and gotos over the same register-level operations as bodyx), read against the asm and verified
// by synthetic cases.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_322 {
namespace {

using namespace gt::game::hot;

std::uint32_t sext(std::uint32_t value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(value << shift) >> shift);
}
std::uint32_t sra(std::uint32_t value, unsigned bits) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(value) >> bits); }
std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
// `trunc.w.s` as the recompiled baseline does it: NaN and +inf give 0x7FFFFFFF, -inf 0x80000000, finite values
// truncate toward zero and clamp to the int32 range.
std::uint32_t trunc_to_word(float value) {
    if (std::isnan(value)) return 0x7FFFFFFFu;
    const double t = std::trunc(static_cast<double>(value));
    if (t >= 2147483647.0) return 0x7FFFFFFFu;
    if (t <= -2147483648.0) return 0x80000000u;
    return static_cast<std::uint32_t>(static_cast<std::int32_t>(t));
}
void jump(psprecomp::AllegrexContext &ctx, std::uint32_t target) { ctx.pc = target; }
// A `jal` with the registers as they stand (the caller's frame already open); v0 / v1 / f0 back as the callee left them.
void call_here(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee
// does not take stays as the caller had it; v0 / v1 / f0 afterwards are the callee's.
u32 call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Where the prologue of a function stores a callee-saved register: `reg` 0-31 is a general register, 32-63 a floating one (32 + its number).
struct SavedSlot {
    unsigned reg;
    u32 offset;
};

// The callee-saved registers (s0-s7, fp, f20-f31) a function keeps values in, and the stores of its prologue: the rewrite stores them where the asm
// does (a callee can read the stack below its caller's frame), sets the registers as the asm does because callees can read them too, and gives
// the caller's values back when it returns.
class SavedRegisters {
public:
    SavedRegisters(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::initializer_list<SavedSlot> slots) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        for (unsigned i = 0; i < 12; ++i) fpr_[i] = ctx.fpr[20 + i];
        for (const SavedSlot &slot : slots) {
            if (slot.reg < 32u) put(rt, frame.at(slot.offset), ctx.gpr[slot.reg]);
            else put_float(rt, frame.at(slot.offset), ctx.fpr[slot.reg - 32u]);
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        for (unsigned i = 0; i < 12; ++i) ctx_.fpr[20 + i] = fpr_[i];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float fpr_[12];
};

u32 signed_byte(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(rt.memory().load8(address))));
}



// A `lw v0, slot(vtable); jalr v0` call with the argument registers set as the original sets them: the callee starts with v0 = its own address.
u32 call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_indirect(rt, ctx, target, arguments);
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_088D4014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x60u); put(rt, frame.at(0x3Cu), G[19]); put(rt, frame.at(0x38u), G[18]); put(rt, frame.at(0x40u), G[31]); put(rt, frame.at(0x34u), G[17]); put(rt, frame.at(0x30u), G[16]); auto &F = ctx.fpr; G[19] = G[5]; G[18] = G[4]; G[4] = frame.at(0u); G[17] = G[6]; put_float(rt, frame.at(0x50u), F[20]); call_here(rt, ctx, 0x088D2F9Cu); G[4] = word(rt, G[19] + 0x0u); call_here(rt, ctx, 0x088DB5C4u); G[4] = word(rt, G[19] + 0x0u); G[16] = G[2]; call_here(rt, ctx, 0x088D9F80u); G[4] = G[16]; G[5] = G[19]; G[6] = G[17]; { const bool tk = G[16] != 0u; G[7] = 0xFFFFFFFFu; if (tk) goto L_088D407C; } G[4] = G[18]; call_here(rt, ctx, 0x088D3E98u); G[2] = G[18]; goto L_088D412C; L_088D407C: ; F[0] = std::bit_cast<float>(G[2]); { const bool tk = static_cast<std::int32_t>(G[2]) > 0; F[20] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[0]))); if (tk) goto L_088D4094; } G[2] = 0x1u; G[1] = 0x3F800000u; F[20] = std::bit_cast<float>(G[1]); L_088D4094: ; G[3] = G[2] + 0xFFFFFFFFu; G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; if (G[2] == 0u) G[17] = G[3]; call_here(rt, ctx, 0x088FB028u); F[0] = F[0] / F[20]; F[2] = std::bit_cast<float>(G[17]); G[2] = word(rt, G[19] + 0x0u); F[13] = std::bit_cast<float>(0u); F[1] = static_cast<float>(static_cast<std::int32_t>(bits_of(F[2]))); G[5] = frame.at(0u); G[6] = frame.at(0xCu); G[7] = 0x6u; F[0] = psp_mul(F[0], F[1]); put_float(rt, frame.at(0x18u), F[0]); F[12] = F[0]; G[4] = word(rt, G[2] + 0x61Cu); call_here(rt, ctx, 0x088D390Cu); F[5] = float_at(rt, frame.at(0x18u)); G[4] = word(rt, frame.at(0x1Cu)); F[2] = float_at(rt, frame.at(0x4u)); F[3] = float_at(rt, frame.at(0x8u)); F[4] = float_at(rt, frame.at(0xCu)); F[6] = float_at(rt, frame.at(0x10u)); F[1] = float_at(rt, frame.at(0x14u)); F[0] = float_at(rt, frame.at(0x0u)); G[3] = 0x1u; G[2] = G[18] + 0xCu; put_float(rt, G[18] + 0x0u, F[0]); put_float(rt, G[18] + 0x4u, F[2]); put_float(rt, G[18] + 0x8u, F[3]); put_float(rt, G[18] + 0xCu, F[4]); put_float(rt, G[2] + 0x8u, F[1]); put_float(rt, G[2] + 0x4u, F[6]); store8(G[18] + 0x20u, G[3]); put_float(rt, G[18] + 0x18u, F[5]); put(rt, G[18] + 0x1Cu, G[4]); store8(frame.at(0x20u), G[3]); G[2] = G[18]; L_088D412C: ; F[20] = float_at(rt, frame.at(0x50u)); goto exit_;  exit_: ; G[19] = word(rt, frame.at(0x3Cu)); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } } if (tail != 0u) jump(ctx, tail); } }
void func_08B03CE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x60u); put(rt, frame.at(0x50u), G[20]); put(rt, frame.at(0x4Cu), G[19]); put(rt, frame.at(0x54u), G[31]); put(rt, frame.at(0x48u), G[18]); put(rt, frame.at(0x44u), G[17]); put(rt, frame.at(0x40u), G[16]); auto &F = ctx.fpr; G[9] = G[4]; G[10] = G[5]; G[20] = G[6]; G[2] = sext(load16(G[7] + 0x4u), 16); { const bool tk = static_cast<std::int32_t>(G[2]) < 0; G[19] = G[8]; if (tk) goto L_08B03DFC; } G[3] = G[2] << 4; G[2] = G[2] << 2; G[5] = word(rt, G[4] + 0x60u); G[3] = G[3] - G[2]; G[7] = word(rt, G[4] + 0x0u); G[2] = G[3] << 3; G[6] = word(rt, frame.at(0x10u)); G[2] = G[2] - G[3]; G[4] = G[10] << 8; G[3] = G[10] << 4; G[5] = G[5] + G[2]; G[4] = G[4] - G[3]; G[17] = G[9] + 0x60u; G[18] = G[7] + G[4]; G[16] = G[5]; put(rt, frame.at(0x30u), G[6]); put(rt, frame.at(0x1Cu), 0u); put(rt, frame.at(0x18u), G[5]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[6]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x28u), G[5]); put(rt, frame.at(0x2Cu), 0u); put(rt, frame.at(0x0u), G[6]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x8u), G[5]); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(0x34u), G[17]); put(rt, frame.at(0x38u), G[5]); put(rt, frame.at(0x3Cu), 0u); goto L_08B03DE0; L_08B03D94: ; G[2] = load8(G[16] + 0x50u); G[2] = G[2] < 0x3u ? 1u : 0u; if (G[2] == 0u) { G[5] = sext(load16(G[16] + 0x52u), 16); goto L_08B03DC0; } G[3] = word(rt, G[19] + 0x0u); F[12] = float_at(rt, G[16] + 0x34u); F[13] = float_at(rt, G[16] + 0x24u); G[2] = word(rt, G[3] + 0x8u); { const std::uint32_t tg = G[2]; F[14] = float_at(rt, G[16] + 0x2Cu); call_here(rt, ctx, tg); } G[5] = sext(load16(G[16] + 0x52u), 16); L_08B03DC0: ; G[2] = G[5] << 4; G[3] = G[5] << 2; G[2] = G[2] - G[3]; G[4] = G[2] << 3; { const bool tk = static_cast<std::int32_t>(G[5]) < 0; G[4] = G[4] - G[2]; if (tk) goto L_08B03DFC; } G[2] = word(rt, G[17] + 0x0u); G[16] = G[2] + G[4]; L_08B03DE0: ; G[7] = G[16] + 0x18u; G[8] = G[16] + 0xCu; G[9] = G[16]; G[4] = G[19]; G[5] = G[18]; { const bool tk = G[16] != 0u; G[6] = G[20]; if (tk) goto L_08B03D94; } L_08B03DFC: ; goto exit_;  exit_: ; G[20] = word(rt, frame.at(0x50u)); G[19] = word(rt, frame.at(0x4Cu)); G[18] = word(rt, frame.at(0x48u)); G[17] = word(rt, frame.at(0x44u)); G[16] = word(rt, frame.at(0x40u)); } } if (tail != 0u) jump(ctx, tail); } }
void func_08B047D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x60u); put(rt, frame.at(0x50u), G[20]); put(rt, frame.at(0x4Cu), G[19]); put(rt, frame.at(0x54u), G[31]); put(rt, frame.at(0x48u), G[18]); put(rt, frame.at(0x44u), G[17]); put(rt, frame.at(0x40u), G[16]); auto &F = ctx.fpr; G[9] = G[4]; G[20] = G[5]; G[10] = G[6]; G[2] = sext(load16(G[7] + 0x4u), 16); { const bool tk = static_cast<std::int32_t>(G[2]) < 0; G[19] = G[8]; if (tk) goto L_08B048E8; } G[3] = G[2] << 4; G[2] = G[2] << 2; G[5] = word(rt, G[4] + 0x60u); G[3] = G[3] - G[2]; G[7] = word(rt, G[4] + 0x0u); G[2] = G[3] << 3; G[2] = G[2] - G[3]; G[4] = G[6] << 8; G[3] = G[10] << 4; G[6] = word(rt, frame.at(0x10u)); G[5] = G[5] + G[2]; G[4] = G[4] - G[3]; G[17] = G[9] + 0x60u; G[18] = G[7] + G[4]; G[16] = G[5]; put(rt, frame.at(0x30u), G[6]); put(rt, frame.at(0x1Cu), 0u); put(rt, frame.at(0x18u), G[5]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[6]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x28u), G[5]); put(rt, frame.at(0x2Cu), 0u); put(rt, frame.at(0x0u), G[6]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x8u), G[5]); put(rt, frame.at(0xCu), 0u); put(rt, frame.at(0x34u), G[17]); put(rt, frame.at(0x38u), G[5]); put(rt, frame.at(0x3Cu), 0u); goto L_08B048CC; L_08B04880: ; G[2] = load8(G[16] + 0x50u); G[2] = G[2] < 0x3u ? 1u : 0u; if (G[2] == 0u) { G[5] = sext(load16(G[16] + 0x52u), 16); goto L_08B048AC; } G[3] = word(rt, G[19] + 0x0u); F[12] = float_at(rt, G[16] + 0x34u); F[13] = float_at(rt, G[16] + 0x24u); G[2] = word(rt, G[3] + 0x8u); { const std::uint32_t tg = G[2]; F[14] = float_at(rt, G[16] + 0x2Cu); call_here(rt, ctx, tg); } G[5] = sext(load16(G[16] + 0x52u), 16); L_08B048AC: ; G[2] = G[5] << 4; G[3] = G[5] << 2; G[2] = G[2] - G[3]; G[4] = G[2] << 3; { const bool tk = static_cast<std::int32_t>(G[5]) < 0; G[4] = G[4] - G[2]; if (tk) goto L_08B048E8; } G[2] = word(rt, G[17] + 0x0u); G[16] = G[2] + G[4]; L_08B048CC: ; G[7] = G[16] + 0xCu; G[8] = G[16] + 0x18u; G[9] = G[16]; G[4] = G[19]; G[5] = G[20]; { const bool tk = G[16] != 0u; G[6] = G[18]; if (tk) goto L_08B04880; } L_08B048E8: ; goto exit_;  exit_: ; G[20] = word(rt, frame.at(0x50u)); G[19] = word(rt, frame.at(0x4Cu)); G[18] = word(rt, frame.at(0x48u)); G[17] = word(rt, frame.at(0x44u)); G[16] = word(rt, frame.at(0x40u)); } } if (tail != 0u) jump(ctx, tail); } }
// The two converters 0x0896DD54 and 0x0896DE90 (a0 = the destination object, a1 = the source, a2 = mode, a3 = extra) differ only in the two callees they
// run on a vector (`mode_0_call`, `mode_1_call`). Mode 0 builds a handle holder at frame + 8 with 0x08969244(holder, source...) (the string 0x08CA2880 reports a
// missing handle through 0x08A5BB7C), unpacks four floats into frame + 0x20 with `mode_0_call(handle, +0x20, +0x24, +0x28, +0x2C)`, releases the holder (0x08A5B9EC),
// copies the vector to frame + 0x10, rebuilds it into a temporary at frame + 4 with 0x08BE9708 and assigns it over the destination (0x08A5BAD8) unless it is that
// temporary, then releases it. Mode 1 builds the vector at frame + 0x20 with 0x08BE9114(vector, extra), makes the holder at frame + 0 with 0x08969244(holder, source) and calls
// `mode_1_call(handle, vector, +0x24, +0x28, +0x2C)`, then releases the holder. Any other mode returns v0 = 1; v0 otherwise is the last callee's.
namespace {
void convert_vector(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 mode_0_call, u32 mode_1_call) {
    const u32 destination = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 mode = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x34u}, {16u, 0x30u}, {31u, 0x3Cu}, {18u, 0x38u}});
    if (mode == 0u) {
        const u32 holder = frame.at(8u);
        put(rt, frame.at(0x20u), 0u);
        put(rt, frame.at(0x24u), 0u);
        put(rt, frame.at(0x28u), 0u);
        put(rt, frame.at(0x2Cu), 0u);
        call_set(rt, ctx, 0x08969244u, {holder});
        const u32 handle = word(rt, holder);
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2880u});
        call_set(rt, ctx, mode_0_call, {handle, frame.at(0x20u), frame.at(0x24u), frame.at(0x28u), frame.at(0x2Cu)});
        call_set(rt, ctx, 0x08A5B9ECu, {holder});
        const u32 temporary = frame.at(4u);
        put(rt, frame.at(0x10u), word(rt, frame.at(0x20u)));
        put(rt, frame.at(0x14u), word(rt, frame.at(0x24u)));
        put(rt, frame.at(0x18u), word(rt, frame.at(0x28u)));
        put(rt, frame.at(0x1Cu), word(rt, frame.at(0x2Cu)));
        call_set(rt, ctx, 0x08BE9708u, {temporary, frame.at(0x10u)});
        ctx.gpr[5] = word(rt, temporary);
        if (destination != temporary) call_set(rt, ctx, 0x08A5BAD8u, {destination, ctx.gpr[5]});
        call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    } else if (mode == 1u) {
        const u32 vector = frame.at(0x20u);
        call_set(rt, ctx, 0x08BE9114u, {vector, extra});
        call_set(rt, ctx, 0x08969244u, {frame.at(0u), source});
        const u32 handle = word(rt, frame.at(0u));
        if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2880u});
        call_set(rt, ctx, mode_1_call, {handle, vector, frame.at(0x24u), frame.at(0x28u), frame.at(0x2Cu)});
        call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    } else {
        ctx.gpr[2] = 1u;
    }
}
} // namespace
void func_08B42710(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x550u); put(rt, frame.at(0x53Cu), G[19]); put(rt, frame.at(0x538u), G[18]); put(rt, frame.at(0x534u), G[17]); put(rt, frame.at(0x530u), G[16]); put(rt, frame.at(0x540u), G[31]); G[17] = G[4]; G[4] = word(rt, G[4] + 0xB0u); G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x1Cu); { const std::uint32_t tg = G[2]; G[16] = G[5] & 0xFFu; call_here(rt, ctx, tg); } G[6] = word(rt, G[17] + 0x918u); G[7] = word(rt, G[17] + 0x91Cu); G[18] = G[2]; G[2] = G[2] - G[6]; G[5] = G[18] < G[2] ? 1u : 0u; G[19] = G[3]; G[3] = G[3] - G[7]; G[3] = G[3] - G[5]; G[6] = sra(G[3], 31); G[2] = G[6] ^ G[2]; G[3] = G[6] ^ G[3]; G[8] = G[2] - G[6]; G[5] = G[2] < G[8] ? 1u : 0u; G[9] = G[3] - G[6]; G[4] = frame.at(0u); { const bool tk = G[16] != 0u; G[9] = G[9] - G[5]; if (tk) goto L_08B427C8; } { const bool tk = static_cast<std::int32_t>(G[9]) > 0; if (tk) goto L_08B427C8; } { const bool tk = G[9] != 0u; G[2] = G[8] < 0x4E21u ? 1u : 0u; if (tk) goto L_08B4279C; } { const bool tk = G[2] == 0u; if (tk) goto L_08B427C8; } L_08B4279C: ; G[2] = word(rt, G[17] + 0x930u); G[3] = 0x64u; G[5] = word(rt, G[2] + 0x644u); { const bool tk = G[5] == G[3]; if (tk) goto L_08B42838; } { const bool tk = static_cast<std::int32_t>(G[9]) > 0; if (tk) goto L_08B427C8; } { const bool tk = G[9] != 0u; G[2] = G[8] < 0xBB9u ? 1u : 0u; if (tk) goto L_08B42838; } if (G[2] != 0u) { goto L_08B4283C; } L_08B427C8: ; call_here(rt, ctx, 0x08B47AB8u); G[2] = 0x2u; G[5] = 0x10u; G[4] = frame.at(0u); put(rt, frame.at(0x14u), G[2]); call_here(rt, ctx, 0x08B47AD4u); G[5] = 0u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08B47B40u); put(rt, G[2] + 0x8u, G[18]); put(rt, G[2] + 0xCu, G[19]); put(rt, G[2] + 0x0u, 0u); put(rt, G[2] + 0x4u, 0u); G[3] = word(rt, G[17] + 0x0u); put(rt, G[17] + 0x918u, G[18]); put(rt, G[17] + 0x91Cu, G[19]); G[2] = word(rt, G[3] + 0x94u); { const std::uint32_t tg = G[2]; G[4] = G[17]; call_here(rt, ctx, tg); } G[5] = G[2]; G[4] = G[17]; G[6] = frame.at(0u); G[7] = 0x1u; call_here(rt, ctx, 0x08B426A8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B47ACCu); L_08B42838: ; L_08B4283C: ; goto exit_;  exit_: ; G[19] = word(rt, frame.at(0x53Cu)); G[18] = word(rt, frame.at(0x538u)); G[17] = word(rt, frame.at(0x534u)); G[16] = word(rt, frame.at(0x530u)); } } if (tail != 0u) jump(ctx, tail); } }
void func_08C64BB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x60u); put(rt, frame.at(0x54u), G[21]); put(rt, frame.at(0x50u), G[20]); put(rt, frame.at(0x44u), G[17]); put(rt, frame.at(0x58u), G[31]); put(rt, frame.at(0x4Cu), G[19]); put(rt, frame.at(0x48u), G[18]); put(rt, frame.at(0x40u), G[16]); G[2] = 0x08D70000u; G[21] = 0x08D77498u; G[2] = G[21] + 0xCu; G[7] = G[7] & 0xFFu; G[20] = G[10]; G[17] = G[9]; G[3] = word(rt, G[5] + 0x4u); G[11] = word(rt, G[5] + 0x0u); G[12] = word(rt, G[6] + 0x0u); G[5] = word(rt, G[6] + 0x4u); put(rt, frame.at(0x1Cu), G[11]); put(rt, frame.at(0x20u), G[3]); put(rt, frame.at(0x18u), G[5]); put(rt, frame.at(0x14u), G[12]); { const bool tk = G[7] == 0u; put(rt, frame.at(0x8u), G[2]); if (tk) goto L_08C64CAC; } G[7] = G[8]; G[5] = frame.at(0x1Cu); G[8] = G[9]; G[6] = frame.at(0x14u); G[9] = frame.at(0x8u); call_here(rt, ctx, 0x08C637BCu); put(rt, frame.at(0x1Cu), G[2]); L_08C64C30: ; put(rt, frame.at(0x20u), G[3]); put(rt, frame.at(0x30u), G[2]); put(rt, frame.at(0x34u), G[3]); G[16] = word(rt, frame.at(0x8u)); call_here(rt, ctx, 0x08B5C230u); put(rt, frame.at(0x4u), G[2]); G[4] = G[16]; G[5] = G[20]; G[6] = G[17]; G[7] = frame.at(0x4u); call_here(rt, ctx, 0x08B61A80u); G[4] = word(rt, frame.at(0x8u)); G[2] = word(rt, frame.at(0x1Cu)); G[3] = word(rt, frame.at(0x20u)); G[16] = G[4] + 0xFFFFFFF4u; put(rt, frame.at(0xCu), G[2]); { const bool tk = G[21] != G[16]; put(rt, frame.at(0x10u), G[3]); if (tk) goto L_08C64CCC; } G[18] = word(rt, frame.at(0xCu)); L_08C64C7C: ; G[19] = word(rt, frame.at(0x10u)); G[2] = G[18]; G[3] = G[19]; goto exit_; L_08C64CAC: ; G[7] = G[8]; G[5] = frame.at(0x1Cu); G[8] = G[9]; G[6] = frame.at(0x14u); G[9] = frame.at(0x8u); call_here(rt, ctx, 0x08C61C54u); put(rt, frame.at(0x1Cu), G[2]); goto L_08C64C30; L_08C64CCC: ; G[4] = G[4] + 0xFFFFFFFCu; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) > 0) { G[18] = word(rt, frame.at(0xCu)); goto L_08C64C7C; } G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08C74884u); G[18] = word(rt, frame.at(0xCu)); goto L_08C64C7C;  exit_: ; G[21] = word(rt, frame.at(0x54u)); G[20] = word(rt, frame.at(0x50u)); G[17] = word(rt, frame.at(0x44u)); G[19] = word(rt, frame.at(0x4Cu)); G[18] = word(rt, frame.at(0x48u)); G[16] = word(rt, frame.at(0x40u)); } } if (tail != 0u) jump(ctx, tail); } }
void func_0886A13C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x420u); put(rt, frame.at(0x40Cu), G[19]); put(rt, frame.at(0x400u), G[16]); put(rt, frame.at(0x418u), G[22]); put(rt, frame.at(0x414u), G[21]); put(rt, frame.at(0x408u), G[18]); put(rt, frame.at(0x41Cu), G[31]); put(rt, frame.at(0x410u), G[20]); put(rt, frame.at(0x404u), G[17]); G[19] = G[4] + 0x8u; G[16] = G[4]; G[4] = G[19]; G[22] = 0x1u; G[21] = G[16] + 0x4210u; G[18] = G[16] + 0xCu; call_here(rt, ctx, 0x08875088u); L_0886A17C: ; G[4] = G[19]; call_here(rt, ctx, 0x08875090u); { const bool tk = G[2] != 0u; G[2] = G[22]; if (tk) goto L_0886A258; } G[4] = G[21]; call_here(rt, ctx, 0x08B344E0u); G[16] = load16(G[18] + 0x4202u); G[2] = load16(G[18] + 0x4200u); G[17] = 0xFFFFFFFFu; { const bool tk = G[2] == G[16]; G[20] = 0u; if (tk) goto L_0886A1E0; } G[2] = G[16] << 7; G[16] = G[16] << 2; G[16] = G[16] + G[2]; G[16] = G[18] + G[16]; G[4] = frame.at(0u); G[5] = G[16] + 0x5u; G[6] = 0x7Eu; call_here(rt, ctx, 0x08B7C830u); G[3] = load16(G[18] + 0x4202u); G[20] = word(rt, G[16] + 0x0u); G[3] = G[3] + 0x1u; G[3] = G[3] & 0x7Fu; store16(G[18] + 0x4202u, G[3]); G[17] = sext(load8(G[16] + 0x4u), 8); L_0886A1E0: ; G[4] = G[21]; call_here(rt, ctx, 0x08B3457Cu); { const bool tk = static_cast<std::int32_t>(G[17]) < 0; G[5] = G[20]; if (tk) goto L_0886A254; } G[4] = G[19]; call_here(rt, ctx, 0x08875108u); { const bool tk = G[17] == 0u; G[4] = G[19]; if (tk) goto L_0886A214; } G[2] = 0x1u; { const bool tk = G[17] != G[2]; if (tk) goto L_0886A244; } goto L_0886A22C; L_0886A214: ; G[5] = frame.at(0u); call_here(rt, ctx, 0x088750ACu); if (G[2] == 0u) { G[22] = 0u; goto L_0886A240; } G[4] = G[19]; goto L_0886A244; L_0886A22C: ; G[5] = frame.at(0u); call_here(rt, ctx, 0x088750C8u); if (G[2] != 0u) { G[4] = G[19]; goto L_0886A244; } G[22] = 0u; L_0886A240: ; G[4] = G[19]; L_0886A244: ; G[5] = 0u; call_here(rt, ctx, 0x08875108u); goto L_0886A17C; L_0886A254: ; G[2] = G[22]; L_0886A258: ; goto exit_;  exit_: ; G[19] = word(rt, frame.at(0x40Cu)); G[16] = word(rt, frame.at(0x400u)); G[22] = word(rt, frame.at(0x418u)); G[21] = word(rt, frame.at(0x414u)); G[18] = word(rt, frame.at(0x408u)); G[20] = word(rt, frame.at(0x410u)); G[17] = word(rt, frame.at(0x404u)); } } if (tail != 0u) jump(ctx, tail); } }
void func_088DF4F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { std::uint32_t tail = 0u; { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(0x4u), G[17]); put(rt, frame.at(0x14u), G[31]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0x8u), G[18]); put(rt, frame.at(0x0u), G[16]); G[20] = word(rt, G[4] + 0x0u); G[18] = word(rt, G[4] + 0x4u); G[3] = G[20] << 5; G[2] = G[20] << 7; G[2] = G[2] - G[3]; G[4] = word(rt, G[18] + 0xC0u); G[2] = G[2] - G[20]; G[2] = G[2] << 3; G[19] = G[4] + G[2]; G[3] = load8(G[19] + 0x11u); { const bool tk = G[3] == 0u; G[17] = G[18] + 0xF0u; if (tk) goto L_088DF588; } L_088DF544: ; call_here(rt, ctx, 0x08B1A844u); { const bool tk = G[2] != 0u; G[4] = 0x1F4u; if (tk) goto L_088DF61C; } call_here(rt, ctx, 0x08B2E2B8u); G[2] = load8(G[19] + 0x11u); { const bool tk = G[2] != 0u; if (tk) goto L_088DF544; } G[17] = G[18] + 0xF0u; goto L_088DF588; L_088DF570: ; call_here(rt, ctx, 0x08B1A844u); { const bool tk = G[2] != 0u; G[4] = 0x1F4u; if (tk) goto L_088DF61C; } call_here(rt, ctx, 0x08B2E2B8u); L_088DF588: ; G[4] = G[17]; call_here(rt, ctx, 0x08B3453Cu); { const bool tk = G[2] == 0u; G[5] = G[20]; if (tk) goto L_088DF570; } G[4] = word(rt, G[18] + 0x148u); G[3] = word(rt, G[4] + 0x0u); G[2] = word(rt, G[3] + 0x2Cu); { const std::uint32_t tg = G[2]; G[16] = G[18] + 0xC8u; call_here(rt, ctx, tg); } G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[2] = 0x3u; put(rt, G[19] + 0x2C8u, G[2]); G[4] = G[18]; G[6] = word(rt, G[18] + 0x90u); G[7] = word(rt, G[18] + 0x94u); call_here(rt, ctx, 0x088D9C24u); put(rt, G[19] + 0x2D0u, G[2]); G[4] = G[16]; put(rt, G[19] + 0x2D4u, G[3]); store8(G[19] + 0x2B4u, 0u); call_here(rt, ctx, 0x08B3457Cu); G[4] = word(rt, G[18] + 0x14Cu); if (G[4] == 0u) { G[4] = G[17]; goto L_088DF5FC; } G[5] = G[20]; call_here(rt, ctx, 0x088F8A20u); G[4] = G[17]; L_088DF5FC: ; tail = 0x08B3457Cu; goto exit_; L_088DF61C: ; goto exit_;  exit_: ; G[19] = word(rt, frame.at(0xCu)); G[17] = word(rt, frame.at(0x4u)); G[20] = word(rt, frame.at(0x10u)); G[18] = word(rt, frame.at(0x8u)); G[16] = word(rt, frame.at(0x0u)); } } if (tail != 0u) jump(ctx, tail); } }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_322
} // namespace gt::game

#define HOT322(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_322::name, gt::ReturnKind::kind)
// HOT322(0x088D4014u, func_088D4014, Word);  // no comparable synthetic case yet
// HOT322(0x08B03CE4u, func_08B03CE4, Word);  // no comparable synthetic case yet
// HOT322(0x08B047D0u, func_08B047D0, Word);  // no comparable synthetic case yet
// HOT322(0x08B42710u, func_08B42710, Word);  // no comparable synthetic case yet
// HOT322(0x08C64BB4u, func_08C64BB4, Word);  // no comparable synthetic case yet
// HOT322(0x0886A13Cu, func_0886A13C, Word);  // no comparable synthetic case yet
// HOT322(0x088DF4F8u, func_088DF4F8, Word);  // no comparable synthetic case yet
