// Hot batch 235: fifty-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (handle-guarded calls through temporaries, destructors, scaled-ratio tables, threshold setters and
// state polls).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_235 {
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
u32 signed_half(psprecomp::Runtime &rt, u32 address) {
    return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(rt.memory().load16(address))));
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

// Stores f12 * 100, truncated toward zero, at +0xBC of the object in a0 (kept as s0). When the word at +0xC0 (a
// counter) is below 0x7530, it is replaced: by counter + the byte at +0x49, +0x47 or +0x45, picked by comparing the
// truncated value with the bytes at +0x48, +0x46 and +0x44; or by counter + 0xA when it is below the +0x44 byte.
// Then func_08B499B8 is called with f12 = f13, and f20 (the float at +0xC4) plus its f0 * f21 * 0x3C88AB7C is stored
// back at +0xC4.
void func_088CF5F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.fpr[0] = 100.0f;
    ctx.fpr[12] = psp_mul(ctx.fpr[12], ctx.fpr[0]);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), ctx.gpr[16]);
    ctx.gpr[16] = ctx.gpr[4];
    ctx.fpr[12] = std::bit_cast<float>(static_cast<u32>(trunc_w_s(ctx.fpr[12])));
    put_float(rt, frame.at(0x14u), ctx.fpr[21]);
    ctx.fpr[21] = ctx.fpr[14];
    put(rt, frame.at(4u), ctx.gpr[31]);
    ctx.gpr[3] = bits_of(ctx.fpr[12]);
    put_float(rt, frame.at(0x10u), ctx.fpr[20]);
    const u32 self = ctx.gpr[16];
    const u32 counter = word(rt, self + 0xC0u);
    ctx.gpr[4] = counter;
    ctx.gpr[2] = static_cast<s32>(counter) < 0x7530 ? 1u : 0u;
    put_float(rt, self + 0xBCu, ctx.fpr[12]);
    if (ctx.gpr[2] != 0u) {
        const s32 level = static_cast<s32>(ctx.gpr[3]);
        if (level >= static_cast<s32>(load8(self + 0x48u))) {
            ctx.gpr[2] = counter + load8(self + 0x49u);
            put(rt, self + 0xC0u, ctx.gpr[2]);
        } else if (level >= static_cast<s32>(load8(self + 0x46u))) {
            ctx.gpr[2] = counter + load8(self + 0x47u);
            put(rt, self + 0xC0u, ctx.gpr[2]);
        } else {
            ctx.gpr[5] = counter + 0xAu;
            if (level < static_cast<s32>(load8(self + 0x44u))) {
                ctx.gpr[2] = 1u;
                put(rt, self + 0xC0u, ctx.gpr[5]);
            } else {
                ctx.gpr[2] = counter + load8(self + 0x45u);
                put(rt, self + 0xC0u, ctx.gpr[2]);
            }
        }
    } else {
        ctx.gpr[2] = 0u;
    }
    ctx.fpr[12] = ctx.fpr[13];
    ctx.fpr[20] = float_at(rt, self + 0xC4u);
    call_here(rt, ctx, 0x08B499B8u);
    ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[21]);
    ctx.gpr[1] = 0x3C88AB7Cu;
    ctx.fpr[1] = std::bit_cast<float>(ctx.gpr[1]);
    ctx.fpr[0] = psp_mul(ctx.fpr[0], ctx.fpr[1]);
    ctx.fpr[20] = ctx.fpr[20] + ctx.fpr[0];
    put_float(rt, ctx.gpr[16] + 0xC4u, ctx.fpr[20]);
    ctx.gpr[16] = word(rt, frame.at(0u));
    ctx.fpr[21] = float_at(rt, frame.at(0x14u));
    ctx.fpr[20] = float_at(rt, frame.at(0x10u));
}
// Calls the method in entry 1 of the vtable of the object at a0 (object as a0) when the slot is set.
static void call_vtable_method(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 object) {
    ctx.gpr[4] = object;
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + 4u);
    ctx.gpr[3] = target;
    call_here(rt, ctx, target);
}

// Object at a0: stores its vtable, then for 44 rounds calls the vtable method of the pointers at +0x8C + 4i and
// +0x13C + 4i that are set. Then the pointers at +0x1EC and +0x1F0 get the same method call, func_08938FCC runs on
// +0x2D0, and it tail-calls func_08938FCC with +0x1F4 as a0.
void func_08936ED0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC67B8u; put(rt, frame.at(0xCu), G[19]); G[19] = G[4]; put(rt, frame.at(8u), G[18]); G[18] = 0x2Cu; put(rt, frame.at(4u), G[17]); G[17] = 0u; put(rt, frame.at(0u), G[16]); G[16] = G[4]; put(rt, frame.at(0x10u), G[31]); put(rt, G[4], G[2]); G[2] = word(rt, G[16] + 0x8Cu); for (;;) { G[17] += 1u; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[2] = word(rt, G[16] + 0x13Cu); G[16] += 4u; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } if (G[17] == G[18]) break; G[2] = word(rt, G[16] + 0x8Cu); } G[4] = word(rt, G[19] + 0x1ECu); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 4u); call_here(rt, ctx, G[2]); } G[4] = word(rt, G[19] + 0x1F0u); if (G[4] != 0u) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 4u); call_here(rt, ctx, G[2]); } G[4] = G[19] + 0x2D0u; call_here(rt, ctx, 0x08938FCCu); G[4] = G[19] + 0x1F4u; G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08938FCCu); } }
// Calls func_08A08228 into a stack temporary (slot at sp+4), reads the pointer kept at sp+4 once more and, when the count
// a2 is positive, calls the method at +0x3C of the object that pointer names (its result is kept as s2; -1 otherwise).
// Then func_08A06E94, func_08A042F4, func_08A5BAD8 (when the destination is not the frame slot) and func_08A5B9EC on
// both temporaries.
void func_08A084D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x1Cu), G[19]); G[19] = G[4]; G[4] = G[20]; put(rt, frame.at(0x10u), G[16]); G[16] = G[6]; put(rt, frame.at(0x18u), G[18]); G[18] = 0xFFFFFFFFu; put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x24u), G[31]); G[17] = G[7]; call_here(rt, ctx, 0x08A08228u); { const bool none = static_cast<std::int32_t>(G[16]) <= 0; G[16] = word(rt, frame.at(4u)); if (!none) { G[16] = word(rt, G[17]); G[4] = 0x08CA90B8u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[18] = G[2]; G[16] = word(rt, frame.at(4u)); } } G[4] = 0x08CA90C0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x08A06E94u); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A042F4u); G[4] = G[19]; if (G[19] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Calls func_08A21818 into a stack temporary (slot at sp+4). When the count a2 is positive it calls the method at +0x54
// of the object at the pointer kept at sp+4 (a1 when that is null, after func_08A5BB7C), stores its f0 result at +0x1C
// of the destination a0. Otherwise it calls func_08A87EEC on the object of a1 and func_08A5BAD8 when the destination is
// not the frame slot. Both paths end with func_08A5B9EC on the temporary and on the frame slot.
void func_08A21928(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(4u); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[19]; put(rt, frame.at(0x10u), G[16]); G[16] = G[6]; put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x20u), G[31]); G[17] = G[7]; call_here(rt, ctx, 0x08A21818u); { const bool none = static_cast<std::int32_t>(G[16]) <= 0; G[16] = word(rt, frame.at(4u)); if (!none) { G[18] = word(rt, frame.at(4u)); if (G[18] == 0u) { G[4] = 0x08CAA91Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[17]); if (G[16] == 0u) { G[4] = 0x08CAA8B4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x54u); G[4] = G[16]; call_here(rt, ctx, G[2]); put_float(rt, G[18] + 0x1Cu, ctx.fpr[0]); goto release; } } if (G[16] == 0u) { G[4] = 0x08CAA91Cu; call_here(rt, ctx, 0x08A5BB7Cu); } ctx.fpr[12] = float_at(rt, G[16] + 0x1Cu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A87EECu); G[5] = word(rt, frame.at(0u)); if (G[18] != frame.at(0u)) { G[4] = G[18]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); release: G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Calls func_08A40E90 into a stack temporary (sp+4), then func_08B88F44 and func_08A6D2D4 on the pieces at sp+8
// and sp+0xC, func_08A5BAD8 when a0 is not that piece, func_08A5B9EC on the temporaries. The tail is a check of the
// count word at sp+8 (func_08B60804, then func_08B8542C when it is not positive).
void func_08A41F4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; G[4] = G[20]; put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(8u); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x24u), G[31]); G[17] = frame.at(0xCu); call_here(rt, ctx, 0x08A40E90u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CADBFCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16] + 0x44u; G[4] = G[19]; call_here(rt, ctx, 0x08B88F44u); G[4] = G[17]; G[5] = G[19]; call_here(rt, ctx, 0x08A6D2D4u); G[4] = G[18]; if (G[18] != G[17]) { G[5] = word(rt, frame.at(0xCu)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(8u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// The object at a0 keeps a sub-object at +0xA8 (s2): it goes through func_08B34888 and func_08C7B198 (the result is
// kept as s0), then a small state machine over the flags at +0xA4 / +0xA5 (func_08C7B188, func_08C7B1B0,
// func_08C7B1E8, func_08B34CA0). Tail-calls func_08B34B24 with a0 = the sub-object.
void func_08ACBACC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(8u), G[18]); G[18] = G[4] + 0xA8u; put(rt, frame.at(4u), G[17]); G[17] = G[4]; G[4] = G[18]; put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08B34888u); call_here(rt, ctx, 0x08C7B198u); G[16] = G[2]; G[2] = load8(G[17] + 0xA5u); if (G[2] != 0u) { G[2] = G[16] - 1u; const bool known = G[2] < 4u; G[2] = 2u; if (!known) { G[4] = G[17] + 0x60u; call_here(rt, ctx, 0x08C7B188u); const bool failed = static_cast<std::int32_t>(G[2]) < 0; G[2] = 1u; if (!failed) store8(G[17] + 0xA4u, 1u); store8(G[17] + 0xA5u, 0u); G[4] = G[18]; goto done; } } else { G[2] = 2u; } G[3] = 0u; if (G[16] == G[2]) { G[4] = 1u; call_here(rt, ctx, 0x08C7B1B0u); G[3] = G[2]; } G[2] = 3u; if (G[16] == G[2] || static_cast<std::int32_t>(G[3]) < 0) { call_here(rt, ctx, 0x08C7B1E8u); G[4] = G[18]; if (static_cast<std::int32_t>(G[2]) < 0) goto done; } G[4] = G[18]; if (G[16] != 0u) goto done; G[2] = load8(G[17] + 0xA4u); if (G[2] == 0u) goto done; store8(G[17] + 0xA4u, 0u); G[4] = G[18]; call_here(rt, ctx, 0x08B34CA0u); G[4] = G[18]; done: G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08B34B24u); } }
void func_08BBE774(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x2Cu), G[23]); G[23] = G[4] + 4u; put(rt, frame.at(0x28u), G[22]); G[22] = G[6]; put(rt, frame.at(0x24u), G[21]); G[21] = G[5]; put(rt, frame.at(0x20u), G[20]); G[20] = G[4]; put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x30u), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); G[2] = word(rt, G[4] + 4u); G[2] -= G[6]; G[19] = sra(G[2], 4); G[16] = G[5]; if (static_cast<std::int32_t>(G[19]) > 0) { G[17] = G[6]; G[18] = 0u; do { G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08B957D8u); G[3] = word(rt, G[17] + 4u); G[2] = word(rt, G[17] + 8u); G[4] = word(rt, G[17] + 0xCu); G[18] += 1u; put(rt, G[16] + 4u, G[3]); G[17] += 0x10u; put(rt, G[16] + 8u, G[2]); put(rt, G[16] + 0xCu, G[4]); G[16] += 0x10u; } while (G[19] != G[18]); } G[5] = word(rt, G[23]); G[4] = G[16]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08BBE6F0u); G[3] = word(rt, G[20] + 4u); G[2] = G[22] - G[21]; G[2] &= ~0xFu; G[3] -= G[2]; put(rt, G[20] + 4u, G[3]); G[2] = G[21]; G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08BF48E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(8u), G[18]); G[18] = G[4]; G[4] = G[8]; put(rt, frame.at(0u), G[16]); G[16] = G[8]; put(rt, frame.at(0x10u), G[31]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(4u), G[17]); G[17] = G[6]; put_float(rt, frame.at(0x20u), ctx.fpr[20]); call_here(rt, ctx, 0x08AA2A30u); G[4] = G[16] + 4u; G[19] = G[2]; call_here(rt, ctx, 0x08AA2898u); G[5] = word(rt, G[18] + 0x18u); G[17] = word(rt, G[17]); G[6] = word(rt, G[18] + 0x14u); G[4] = sra(G[5], 1); G[3] = G[5] & 1u; ctx.fpr[20] = ctx.fpr[0]; G[7] = G[6]; G[4] = G[17] + G[4]; if (G[3] != 0u) { G[2] = word(rt, G[4]); G[2] += G[6]; G[7] = word(rt, G[2]); } else { G[4] = sra(G[5], 1); G[4] = G[17] + G[4]; } call_here(rt, ctx, G[7]); G[5] = G[2]; G[2] = word(rt, G[18] + 0x20u); G[3] = sra(G[2], 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[18] + 0x1Cu); G[2] = word(rt, G[4]); G[2] += G[3]; G[25] = word(rt, G[2]); } else { G[25] = word(rt, G[18] + 0x1Cu); G[4] = G[3] + G[5]; } ctx.fpr[12] = ctx.fpr[20]; G[5] = G[19]; G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); ctx.fpr[20] = float_at(rt, frame.at(0x20u)); } jump(ctx, G[25]); } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_235
} // namespace gt::game

#define HOT235(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_235::name, gt::ReturnKind::kind)
HOT235(0x088CF5F4u, func_088CF5F4, Word);
// HOT235(0x08936ED0u, func_08936ED0, Word);  // no comparable synthetic case yet
// HOT235(0x08A084D4u, func_08A084D4, Word);  // no comparable synthetic case yet
// HOT235(0x08A21928u, func_08A21928, Word);  // no comparable synthetic case yet
// HOT235(0x08A41F4Cu, func_08A41F4C, Word);  // no comparable synthetic case yet
// HOT235(0x08ACBACCu, func_08ACBACC, Word);  // no comparable synthetic case yet
// HOT235(0x08BBE774u, func_08BBE774, Word);  // no comparable synthetic case yet
// HOT235(0x08BF48E4u, func_08BF48E4, Word);  // no comparable synthetic case yet
