// Hot batch 176: eleven-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_176 {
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

// Families of identical shape: each registration keeps its own thin function (and its own frame), the constants differ.
// `callee(self, value)`; returns self.
void call_with_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 callee, u32 value) {
    const u32 self = ctx.gpr[4];
    call(rt, ctx, callee, {self, value});
    ctx.gpr[2] = self;
}
// Copy-construct `[first, last)` into `dest` (null destination slots are skipped, not written) with `unit` bytes per element;
// returns the end of the destination.
void uninitialized_copy(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 unit) {
    u32 first = ctx.gpr[4];
    const u32 last = ctx.gpr[5];
    u32 dest = ctx.gpr[6];
    if (first != last) {
        do {
            if (dest != 0u) {
                if (unit == 4u) ctx.gpr[2] = word(rt, first);
                else ctx.gpr[2] = half_at(rt, first);
                if (unit == 4u) put(rt, dest, ctx.gpr[2]);
                else set_half(rt, dest, ctx.gpr[2]);
            }
            first += unit;
            dest += unit;
        } while (last != first);
    }
    ctx.gpr[3] = dest;
    ctx.gpr[2] = dest;
}
// Fill `count` bytes at dest with the byte at `source`, skipping a null destination.
void fill_bytes(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    u32 dest = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    if (count == 0u) return;
    const u32 end = dest + count;
    do {
        if (dest != 0u) {
            ctx.gpr[2] = byte_at(rt, source);
            set_byte(rt, dest, ctx.gpr[2]);
        }
        ++dest;
    } while (end != dest);
}

std::uint32_t bits_of(float value) { return std::bit_cast<std::uint32_t>(value); }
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

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_08BE96DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x08B88F44u); G[2] = G[16]; } G[16] = s0; }
void func_08BF7AB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x08A76ABCu); G[2] = G[16]; } G[16] = s0; }
void func_08BF7BAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x08A0FD38u); G[2] = G[16]; } G[16] = s0; }
void func_08C12194(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] = 0u; G[16] = G[4]; call_here(rt, ctx, 0x089FA280u); G[2] = G[16]; } G[16] = s0; }
void func_08C31B00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] &= 0xFFFFu; G[16] = G[4]; call_here(rt, ctx, 0x08AA9360u); G[2] = G[16]; } G[16] = s0; }
void func_08C31C08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[5] &= 0xFFu; G[16] = G[4]; call_here(rt, ctx, 0x08AA9480u); G[2] = G[16]; } G[16] = s0; }
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_176
} // namespace gt::game

#define HOT176(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_176::name, gt::ReturnKind::kind)
// HOT176(0x08BE96DCu, func_08BE96DC, Word);  // no comparable synthetic case yet
// HOT176(0x08BF7AB0u, func_08BF7AB0, Word);  // no comparable synthetic case yet
// HOT176(0x08BF7BACu, func_08BF7BAC, Word);  // no comparable synthetic case yet
// HOT176(0x08C12194u, func_08C12194, Word);  // no comparable synthetic case yet
// HOT176(0x08C31B00u, func_08C31B00, Word);  // no comparable synthetic case yet
// HOT176(0x08C31C08u, func_08C31C08, Word);  // no comparable synthetic case yet
