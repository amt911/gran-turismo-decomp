// Hot batch 254: seventy-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (handle-guarded calls through temporaries, class registrations, destructors, reference-count
// releases, block copies and list walks).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_254 {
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

// From the asm of 0x0882FBDC (a2 = count, a3 = the slot holding an object pointer). For count > 0: fill a block through
// 0x088297A8, then 0x088294D0 and 0x08A5B9EC on it; call slot 0x50 of the object's vtable; pass its results to 0x0885E41C
// and 0x08829490; release the block through 0x08A52AB8, 0x08A5BAD8 and 0x08A5B9EC. Returns with the callee's v0 / v1.
void func_0882FBDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{20u, 0x20u}, {17u, 0x14u}, {19u, 0x1Cu}, {18u, 0x18u}, {16u, 0x10u}});
    put(rt, frame.at(0x24u), ctx.gpr[31]);
    const u32 value = frame.at(0u), first = frame.at(4u), second = frame.at(8u);
    if (count > 0) {
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x088297A8u);
        const u32 block = word(rt, first);
        if (block == 0u) { ctx.gpr[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); }
        ctx.gpr[4] = block;
        call_here(rt, ctx, 0x088294D0u);
        const u32 mid = ctx.gpr[2]; // the delay slot of the next call keeps this, not the release's v0
        ctx.gpr[4] = first;
        call_here(rt, ctx, 0x08A5B9ECu);
        u32 object = word(rt, holder);
        if (object == 0u) { ctx.gpr[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); }
        const u32 vtable = word(rt, object);
        const u32 method = word(rt, vtable + 0x50u);
        ctx.gpr[4] = object;
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = method;
        call_here(rt, ctx, method);
        const u32 result = ctx.gpr[2];
        const u32 result_v1 = ctx.gpr[3];
        ctx.gpr[4] = mid;
        ctx.gpr[6] = result;
        ctx.gpr[7] = result_v1;
        call_here(rt, ctx, 0x0885E41Cu);
        const u32 pair = ctx.gpr[2];
        ctx.gpr[4] = second;
        call_here(rt, ctx, 0x08829490u);
        const u32 block2 = word(rt, second);
        if (block2 == 0u) { ctx.gpr[4] = 0x08C9B1D4u; call_here(rt, ctx, 0x08A5BB7Cu); }
        ctx.gpr[5] = block2;
        ctx.gpr[6] = pair;
        ctx.gpr[4] = value;
        ctx.gpr[7] = 0xFFFFFFFFu;
        ctx.gpr[8] = 0u;
        ctx.gpr[9] = 0u;
        call_here(rt, ctx, 0x08A52AB8u);
        ctx.gpr[5] = word(rt, value);
        if (out != value) { ctx.gpr[4] = out; call_here(rt, ctx, 0x08A5BAD8u); }
        ctx.gpr[4] = value;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = second;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[31] = word(rt, frame.at(0x24u));
}
void func_088330DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); const std::uint32_t value = frame.at(0u); put(rt, frame.at(0x14u), G[17]); G[17] = frame.at(4u); put(rt, frame.at(0x28u), G[22]); G[22] = G[4]; G[4] = G[17]; put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x24u), G[21]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885EE58u); G[4] = G[2]; call_here(rt, ctx, 0x08893768u); G[19] = sext(load16(G[2] + 6u), 16); G[21] = frame.at(8u); G[4] = G[21]; G[5] = G[19]; G[16] = G[2]; call_here(rt, ctx, 0x08A98C1Cu); G[17] = G[16]; if (static_cast<std::int32_t>(G[19]) > 0) { G[20] = value; G[18] = 0u; G[3] = word(rt, frame.at(8u)); do { G[5] = sext(load16(G[17] + 0x560u), 16); G[2] = G[18] << 2; G[16] = word(rt, G[3] + 0x14u); G[4] = value; G[18] += 1u; G[16] += G[2]; G[17] += 2u; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[16]; if (G[16] != value) { G[5] = word(rt, value); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(8u)); } while (G[19] != G[18]); } G[5] = word(rt, frame.at(8u)); if (G[22] != G[21]) { G[4] = G[22]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x0882EC60 (a0 = the destination, a2 = a count, a3 = the holder of an object): with a count above 0 the text at sp+8 is fetched
// (0x088297A8), resolved (0x088294D0, then 0x0885EE58 into a handle) and released (0x08A5B9EC); the object at [a3] (a null one calls
// 0x08A5BB7C(0x08C9A2B4)) gets its virtual +0x3C, and 0x0889367C(handle, answer) runs. With no count the text at sp+4 goes through the
// same fetch, then 0x0885EE4C and 0x08893674 into 0x08A85B1C(sp, value); the destination takes the text at sp unless it is sp itself
// (0x08A5BAD8), and the slot at sp is released.
void func_0882EC60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); const std::uint32_t value = frame.at(0u); put(rt, frame.at(0x18u), G[18]); G[18] = G[7]; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x10u), G[16]); auto object = [&](std::uint32_t handle) { G[4] = handle; call_here(rt, ctx, 0x088297A8u); G[16] = word(rt, handle); G[4] = 0x08CA0000u; if (G[16] == 0u) { G[4] = 0x08C9A2F8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = handle; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; }; if (static_cast<std::int32_t>(G[6]) > 0) { G[17] = frame.at(8u); object(G[17]); call_here(rt, ctx, 0x0885EE58u); G[16] = word(rt, G[18]); G[17] = G[2]; if (G[16] == 0u) { G[4] = 0x08C9A2B4u; call_here(rt, ctx, 0x08A5BB7Cu); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x0889367Cu); } else { G[18] = frame.at(4u); object(G[18]); call_here(rt, ctx, 0x0885EE4Cu); G[4] = G[2]; call_here(rt, ctx, 0x08893674u); G[5] = G[2]; G[4] = value; call_here(rt, ctx, 0x08A85B1Cu); G[5] = word(rt, value); if (G[17] != value) { G[4] = G[17]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = value; call_here(rt, ctx, 0x08A5B9ECu); } G[31] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08857798(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); const std::uint32_t value = frame.at(0u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(8u); put(rt, frame.at(0x24u), G[21]); G[21] = G[4]; G[4] = G[19]; put(rt, frame.at(0x20u), G[20]); G[20] = frame.at(0xCu); put(rt, frame.at(0x14u), G[17]); G[17] = frame.at(4u); put(rt, frame.at(0x10u), G[16]); put(rt, frame.at(0x28u), G[31]); put(rt, frame.at(0x18u), G[18]); call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[19]; G[18] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[5] = 2u; G[4] = G[20]; call_here(rt, ctx, 0x08A98C1Cu); auto assign = [&](std::uint32_t getter, std::uint32_t offset, std::uint32_t local) { G[2] = word(rt, frame.at(0xCu)); G[4] = G[18]; G[16] = word(rt, G[2] + 0x14u); call_here(rt, ctx, getter); G[5] = G[2]; G[4] = local; G[16] += offset; call_here(rt, ctx, 0x08A85B1Cu); G[4] = G[16]; if (G[16] != local) { G[5] = word(rt, local); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = local; call_here(rt, ctx, 0x08A5B9ECu); }; assign(0x088A60A8u, 0u, G[17]); assign(0x088A60C8u, 4u, value); G[4] = G[21]; if (G[21] != G[20]) { G[5] = word(rt, frame.at(0xCu)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// From the asm of 0x0887A400: three calls on the frame's probe (08AB85F0, 08AB856C twice). If the count at sp+0x10 is
// positive, 0x08875860 gives an owner; when it is non-null, 0x0886C798 and 0x0887F7E8 act on it and a released item is
// freed through 0x08B60804 / 0x08B93554 unless it is the sentinel 0x08D75298. The last item is released the same way.
void func_0887A400(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[16]); G[16] = frame.at(8u); put(rt, frame.at(0x24u), G[17]); G[17] = G[4]; G[4] = G[16]; put(rt, frame.at(0x2Cu), G[31]); put(rt, frame.at(0x28u), G[18]); call_here(rt, ctx, 0x08AB85F0u); G[4] = G[16]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[16]; G[18] = G[2]; call_here(rt, ctx, 0x08AB856Cu); G[5] = G[2]; G[2] = word(rt, frame.at(0x10u)); G[4] = word(rt, frame.at(8u)); bool tail = true; if (static_cast<std::int32_t>(G[2]) > 0) { G[4] = G[17]; call_here(rt, ctx, 0x08875860u); G[16] = G[2]; if (G[2] == 0u) G[4] = word(rt, frame.at(8u)); else { G[5] = word(rt, G[17]); G[6] = G[18]; G[4] = frame.at(4u); call_here(rt, ctx, 0x0886C798u); G[5] = word(rt, frame.at(4u)); G[4] = G[16]; G[6] = 0u; call_here(rt, ctx, 0x0887F7E8u); G[4] = word(rt, frame.at(4u)); G[17] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] != G[17]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); const bool live = static_cast<std::int32_t>(G[2]) > 0; G[4] = word(rt, frame.at(8u)); if (!live) { G[4] = G[16]; G[5] = frame.at(1u); call_here(rt, ctx, 0x08B93554u); G[4] = word(rt, frame.at(8u)); } } else G[4] = word(rt, frame.at(8u)); G[16] = G[4] - 0xCu; if (G[17] == G[16]) tail = false; else G[4] -= 4u; goto release; } } G[2] = 0x08D75298u; G[16] = G[4] - 0xCu; if (G[16] == G[2]) tail = false; else G[4] -= 4u; release: if (tail) { G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[16]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08B93554u); } } G[31] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); } } }
void func_088E15BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x20u), G[31]); G[2] = G[4] << 3; G[3] = G[4] << 5; put(rt, frame.at(0x1Cu), G[19]); G[19] = G[5] + 0xC8u; put(rt, frame.at(0x14u), G[17]); G[17] = G[5]; put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x10u), G[16]); G[18] = word(rt, G[5] + 0x780u) + G[2]; put(rt, G[18], G[4]); G[2] = G[4] << 7; G[2] -= G[3]; put(rt, G[18] + 4u, G[5]); G[2] -= G[4]; G[2] <<= 3; G[16] = word(rt, G[5] + 0xC0u); G[4] = G[19]; G[16] += G[2]; call_here(rt, ctx, 0x08B344E0u); G[5] = word(rt, G[16] + 0x1Cu); G[4] = G[16]; G[6] = 0u; G[7] = 0u; call_here(rt, ctx, 0x088E7F94u); G[4] = G[19]; call_here(rt, ctx, 0x08B3457Cu); G[2] = 0x088DF4F8u; G[5] = G[17] + 0x718u; G[4] = frame.at(0u); G[6] = frame.at(8u); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[18]); call_here(rt, ctx, 0x08B1A338u); G[16] = word(rt, frame.at(4u)); G[3] = G[16] + 4u; auto release = [&](std::uint32_t at) { G[3] = at; G[4] = word(rt, G[3]); put(rt, G[3], G[4] - 1u); G[2] = 1u; return G[4] == G[2]; }; if (G[16] != 0u && release(G[16] + 4u)) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 8u); G[4] = G[16]; call_here(rt, ctx, G[2]); if (release(G[16] + 8u)) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } } G[31] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
void func_08937098(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x1D0u); put(rt, frame.at(0x1C0u), G[16]); G[16] = frame.at(0x80u); G[5] = G[4] + 0xCu; put(rt, frame.at(0x1C4u), G[17]); G[17] = G[4]; G[4] = G[16]; put(rt, frame.at(0x1CCu), G[31]); put(rt, frame.at(0x1C8u), G[18]); call_here(rt, ctx, 0x08B7BB6Cu); G[5] = 0x08CA21ECu; G[4] = G[16]; call_here(rt, ctx, 0x08B7B9ACu); G[18] = frame.at(0x40u); G[4] = G[17] + 0x1F4u; G[5] = G[16]; call_here(rt, ctx, 0x08939D50u); G[17] = frame.at(0x180u); G[4] = G[18]; call_here(rt, ctx, 0x08B0CE58u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08B0EC60u); auto copy = [&](std::uint32_t &from, std::uint32_t &to, std::uint32_t end) { do { G[2] = word(rt, from); G[3] = word(rt, from + 4u); G[4] = word(rt, from + 8u); G[5] = word(rt, from + 0xCu); put(rt, to, G[2]); from += 0x10u; to += 0x10u; put(rt, to - 0xCu, G[3]); put(rt, to - 8u, G[4]); put(rt, to - 4u, G[5]); } while (from != end); G[2] = word(rt, from + 8u); G[3] = word(rt, from); G[4] = word(rt, from + 4u); }; G[7] = frame.at(0u); G[6] = frame.at(0x1B0u); copy(G[17], G[7], G[6]); G[8] = G[18]; put(rt, G[7] + 8u, G[2]); G[6] = frame.at(0u); G[9] = frame.at(0x30u); put(rt, G[7], G[3]); put(rt, G[7] + 4u, G[4]); copy(G[6], G[8], G[9]); put(rt, G[8] + 8u, G[2]); put(rt, G[8], G[3]); put(rt, G[8] + 4u, G[4]); G[2] = word(rt, frame.at(0x50u)); G[31] = word(rt, frame.at(0x1CCu)); G[18] = word(rt, frame.at(0x1C8u)); G[17] = word(rt, frame.at(0x1C4u)); G[16] = word(rt, frame.at(0x1C0u)); } } }
void func_089371B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x1D0u); put(rt, frame.at(0x1C0u), G[16]); G[16] = frame.at(0x80u); G[5] = G[4] + 0xCu; put(rt, frame.at(0x1C4u), G[17]); G[17] = G[4]; G[4] = G[16]; put(rt, frame.at(0x1CCu), G[31]); put(rt, frame.at(0x1C8u), G[18]); call_here(rt, ctx, 0x08B7BB6Cu); G[5] = 0x08CA21FCu; G[4] = G[16]; call_here(rt, ctx, 0x08B7B9ACu); G[18] = frame.at(0x40u); G[4] = G[17] + 0x2D0u; G[5] = G[16]; call_here(rt, ctx, 0x08939D50u); G[17] = frame.at(0x180u); G[4] = G[18]; call_here(rt, ctx, 0x08B0CE58u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08B0EC60u); auto copy = [&](std::uint32_t &from, std::uint32_t &to, std::uint32_t end) { do { G[2] = word(rt, from); G[3] = word(rt, from + 4u); G[4] = word(rt, from + 8u); G[5] = word(rt, from + 0xCu); put(rt, to, G[2]); from += 0x10u; to += 0x10u; put(rt, to - 0xCu, G[3]); put(rt, to - 8u, G[4]); put(rt, to - 4u, G[5]); } while (from != end); G[2] = word(rt, from + 8u); G[3] = word(rt, from); G[4] = word(rt, from + 4u); }; G[7] = frame.at(0u); G[6] = frame.at(0x1B0u); copy(G[17], G[7], G[6]); G[8] = G[18]; put(rt, G[7] + 8u, G[2]); G[6] = frame.at(0u); G[9] = frame.at(0x30u); put(rt, G[7], G[3]); put(rt, G[7] + 4u, G[4]); copy(G[6], G[8], G[9]); put(rt, G[8] + 8u, G[2]); put(rt, G[8], G[3]); put(rt, G[8] + 4u, G[4]); G[2] = word(rt, frame.at(0x50u)); G[31] = word(rt, frame.at(0x1CCu)); G[18] = word(rt, frame.at(0x1C8u)); G[17] = word(rt, frame.at(0x1C4u)); G[16] = word(rt, frame.at(0x1C0u)); } } }
// 0x08969658 (a2 = a count, a3 = a holder): count 1 fetches the block at sp+4 (0x08969244), then 0x08A0FD80(sp, holder), and calls the
// block's virtual +0x1C8 with (block, 0, sp); count 2 fetches three slots (sp: 0x08969244; sp+4: 0x089AB370(holder); sp+8: 0x08A0FD80(holder+4))
// and calls the same virtual with (block, sp+4, sp+8); the slots are released in reverse order. Any other count does nothing and returns 2.
void func_08969658(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[6], holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 slot0 = frame.at(0x0u), slot1 = frame.at(0x4u), slot2 = frame.at(0x8u);
    if (count == 1u) {
        call_set(rt, ctx, 0x08969244u, {slot1});
        call_set(rt, ctx, 0x08A0FD80u, {slot0, holder});
        const u32 block = word(rt, slot1);
        if (block == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2880u});
        const u32 table = word(rt, block);
        ctx.gpr[3] = table;
        call_set(rt, ctx, word(rt, table + 0x1C8u), {block, 0u, word(rt, slot0)});
        call_set(rt, ctx, 0x08A5B9ECu, {slot0});
        call_set(rt, ctx, 0x08A5B9ECu, {slot1});
        return;
    }
    ctx.gpr[2] = 2u;
    if (count != 2u) {
        ctx.gpr[4] = slot0;
        return;
    }
    call_set(rt, ctx, 0x08969244u, {slot0});
    call_set(rt, ctx, 0x089AB370u, {slot1, holder});
    call_set(rt, ctx, 0x08A0FD80u, {slot2, holder + 0x4u});
    const u32 block = word(rt, slot0);
    if (block == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2880u});
    const u32 table = word(rt, block);
    ctx.gpr[3] = table;
    call_set(rt, ctx, word(rt, table + 0x1C8u), {block, word(rt, slot1), word(rt, slot2)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot2});
    call_set(rt, ctx, 0x08A5B9ECu, {slot1});
    call_set(rt, ctx, 0x08A5B9ECu, {slot0});
}
// 0x08974180 (a0 = self): builds an object into the slot at sp+4 (0x08B85EB8(sp+4, 0x08CA2BF0, sp+1)) and calls self's virtual +0x108 with
// (self, that object); the object's +-0x0C item goes to 0x08B60804(object-4, -1), and when that answer is not above 0 (and the item is not
// the 0x08D74FD0 sentinel) to 0x08B8542C(item, sp). Then 0x08A76A94 gives a result (non-null is released by 0x08A5BA08); self's old
// +0x38 is released by 0x08A5B930 and replaced by the result, and three registrations 0x08B87108 and 0x08B878E8 run on self.
void func_08974180(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 made_slot = frame.at(0x4u);
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x108u);
    call_set(rt, ctx, 0x08B85EB8u, {made_slot, 0x08CA2BF0u, frame.at(0x1u)});
    call_set(rt, ctx, method, {self, made_slot});
    const u32 made = word(rt, made_slot);
    const u32 item = made - 0x0Cu;
    ctx.gpr[4] = made - 0x4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (item != 0x08D74FD0u) {
        const s32 answer = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {made - 0x4u, 0xFFFFFFFFu}));
        ctx.gpr[4] = item;
        if (answer <= 0) call_set(rt, ctx, 0x08B8542Cu, {item, frame.at(0x0u)});
    }
    const u32 result = call_set(rt, ctx, 0x08A76A94u, {});
    ctx.gpr[4] = result;
    if (result != 0u) call_set(rt, ctx, 0x08A5BA08u, {result});
    const u32 old = word(rt, self + 0x38u);
    ctx.gpr[4] = old;
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, self + 0x38u, result);
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CA2C40u, 0x08974058u});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CA2C48u, 0x08974004u});
    call_set(rt, ctx, 0x08B878E8u, {self, 0x08CA2C50u, 0x089740A4u, 0x08973F38u});
}
// From the asm of 0x0897AFF0 (a2 == 1 only; otherwise v0 = 1 and nothing else): 0x08978000 fills a block, slot 0x108 of its
// table gives a method, slot 0x3C of the object in the a3 slot gives a result that is passed with the block to that method,
// then 0x08A6D2D4 and 0x08A5BAD8 / 0x08A5B9EC on the frame's temporaries; the temporary's item is released through 0x08B60804
// and 0x08B8542C unless it is the sentinel 0x08D74FD0.
void func_0897AFF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 holder = ctx.gpr[7];
    const u32 mode = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{19u, 0x1Cu}, {16u, 0x10u}, {21u, 0x24u}, {20u, 0x20u}, {18u, 0x18u}, {17u, 0x14u}});
    put(rt, frame.at(0x28u), ctx.gpr[31]);
    ctx.gpr[2] = 1u;
    if (mode == 1u) {
        const u32 slot = frame.at(0xCu), first = frame.at(4u), second = frame.at(8u);
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08978000u);
        const u32 block = word(rt, slot);
        if (block == 0u) { ctx.gpr[4] = 0x08CA2F94u; call_here(rt, ctx, 0x08A5BB7Cu); }
        const u32 table = word(rt, block);
        const u32 object_slot = word(rt, holder);
        const u32 method = word(rt, table + 0x108u);
        if (object_slot == 0u) { ctx.gpr[4] = 0x08CA2F84u; call_here(rt, ctx, 0x08A5BB7Cu); }
        const u32 object = object_slot;
        const u32 vtable = word(rt, object);
        const u32 first_method = word(rt, vtable + 0x3Cu);
        ctx.gpr[4] = object;
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = first_method;
        call_here(rt, ctx, first_method);
        const u32 result = ctx.gpr[2];
        ctx.gpr[6] = result;
        ctx.gpr[5] = block;
        ctx.gpr[4] = first;
        call_here(rt, ctx, method);
        ctx.gpr[5] = first;
        ctx.gpr[4] = second;
        call_here(rt, ctx, 0x08A6D2D4u);
        ctx.gpr[5] = word(rt, second);
        if (out != second) { ctx.gpr[4] = out; call_here(rt, ctx, 0x08A5BAD8u); }
        ctx.gpr[4] = second;
        call_here(rt, ctx, 0x08A5B9ECu);
        const u32 item = word(rt, first);
        const u32 node = item - 0xCu;
        ctx.gpr[4] = item - 4u;
        if (node != 0x08D74FD0u) {
            ctx.gpr[5] = 0xFFFFFFFFu;
            call_here(rt, ctx, 0x08B60804u);
            if (static_cast<s32>(ctx.gpr[2]) <= 0) {
                ctx.gpr[4] = node;
                ctx.gpr[5] = frame.at(0u);
                call_here(rt, ctx, 0x08B8542Cu);
            }
        }
        ctx.gpr[4] = slot;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
    ctx.gpr[31] = word(rt, frame.at(0x28u));
}
// 0x08994E6C (a0 = self): builds an object into the slot at sp+4 (0x08B85EB8(sp+4, 0x08CA41DC, sp+1)) and calls self's virtual +0x108 with
// (self, that object); the object's -0x0C item goes to 0x08B60804(object-4, -1), and when that answer is not above 0 (and the item is not the
// 0x08D74FD0 sentinel) to 0x08B8542C(item, sp). Then 0x08A003B4 gives a result (non-null is released by 0x08A5BA08); self's old +0x38 is
// released by 0x08A5B930 and replaced by the result, and registrations 0x08B8850C, 0x08B878E8 (twice) run on self.
void func_08994E6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 made_slot = frame.at(0x4u);
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x108u);
    call_set(rt, ctx, 0x08B85EB8u, {made_slot, 0x08CA41DCu, frame.at(0x1u)});
    call_set(rt, ctx, method, {self, made_slot});
    const u32 made = word(rt, made_slot);
    const u32 item = made - 0x0Cu;
    ctx.gpr[4] = made - 0x4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (item != 0x08D74FD0u) {
        const s32 answer = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {made - 0x4u, 0xFFFFFFFFu}));
        ctx.gpr[4] = item;
        if (answer <= 0) call_set(rt, ctx, 0x08B8542Cu, {item, frame.at(0x0u)});
    }
    const u32 result = call_set(rt, ctx, 0x08A003B4u, {});
    ctx.gpr[4] = result;
    if (result != 0u) call_set(rt, ctx, 0x08A5BA08u, {result});
    const u32 old = word(rt, self + 0x38u);
    ctx.gpr[4] = old;
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, self + 0x38u, result);
    call_set(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08994B2Cu});
    call_set(rt, ctx, 0x08B878E8u, {self, 0x08CA41E8u, 0x08994C80u, 0x08994C80u});
    call_set(rt, ctx, 0x08B878E8u, {self, 0x08CA41F8u, 0x08994994u, 0x08994994u});
}
void func_089E2548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CBC4E0u; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CBC71Cu; put(rt, G[16] + 0x38u, G[2]); for (std::uint32_t field = 0x220u; field >= 0x20Cu; field -= 4u) { G[4] = G[16] + field; call_here(rt, ctx, 0x08A5B9ECu); } G[18] = 0x08D74FD0u; auto release = [&](std::uint32_t field, unsigned loaded, std::uint32_t spare) { G[loaded] = word(rt, G[16] + field); G[17] = G[loaded] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[loaded] - 4u; if (G[17] == G[18]) return; call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = spare; if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); }; G[2] = 0x08D70000u; release(0x1ACu, 3, frame.at(2u)); release(0x1A8u, 2, frame.at(1u)); release(0x1A4u, 2, frame.at(0u)); G[4] = G[16]; call_here(rt, ctx, 0x08A08B2Cu); G[31] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// 0x089FDE5C (a0 = self): builds an object into the slot at sp+4 (0x08B85EB8(sp+4, 0x08CA8818, sp+1)) and calls self's virtual +0x108 with
// (self, that object); the object's -0x0C item goes to 0x08B60804(object-4, -1), and when that answer is not above 0 (and the item is not the
// 0x08D74FD0 sentinel) to 0x08B8542C(item, sp). Then 0x08A76A94 gives a result (non-null is released by 0x08A5BA08); self's old +0x38 is
// released by 0x08A5B930 and replaced by the result, and registrations 0x08B8D51C, 0x08B878E8 (twice) and 0x08B87108 run on self.
void func_089FDE5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    const u32 made_slot = frame.at(0x4u);
    const u32 vtable = word(rt, self);
    const u32 method = word(rt, vtable + 0x108u);
    call_set(rt, ctx, 0x08B85EB8u, {made_slot, 0x08CA8818u, frame.at(0x1u)});
    call_set(rt, ctx, method, {self, made_slot});
    const u32 made = word(rt, made_slot);
    const u32 item = made - 0x0Cu;
    ctx.gpr[4] = made - 0x4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (item != 0x08D74FD0u) {
        const s32 answer = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {made - 0x4u, 0xFFFFFFFFu}));
        ctx.gpr[4] = item;
        if (answer <= 0) call_set(rt, ctx, 0x08B8542Cu, {item, frame.at(0x0u)});
    }
    const u32 result = call_set(rt, ctx, 0x08A76A94u, {});
    ctx.gpr[4] = result;
    if (result != 0u) call_set(rt, ctx, 0x08A5BA08u, {result});
    const u32 old = word(rt, self + 0x38u);
    ctx.gpr[4] = old;
    if (old != 0u) call_set(rt, ctx, 0x08A5B930u, {old});
    put(rt, self + 0x38u, result);
    call_set(rt, ctx, 0x08B8D51Cu, {self, 0x08CA8820u, 0x089FDC8Cu, 0u});
    call_set(rt, ctx, 0x08B878E8u, {self, 0x08CA8828u, 0x089FDD0Cu, 0x089FDD0Cu});
    call_set(rt, ctx, 0x08B87108u, {self, 0x08CA8834u, 0x089FDBBCu});
}
// From the asm of 0x089FF904 (a2 == 1 or 2; other counts return with v0 = 2). Count 1: 0x089FF65C and 0x08A0FD80 fill the
// frame, slot 0x1CC of the object gives a call with a1 = 0, then two releases. Count 2: 0x089FF65C, 0x089AB370 and 0x08A0FD80
// fill the frame, the same slot is called with the two frame words, then three releases.
void func_089FF904(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 holder = ctx.gpr[7];
    const u32 mode = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x14u}, {16u, 0x10u}, {18u, 0x18u}});
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 slot0 = frame.at(0u), slot4 = frame.at(4u), slot8 = frame.at(8u);
    if (mode == 1u) {
        ctx.gpr[4] = slot4;
        call_here(rt, ctx, 0x089FF65Cu);
        ctx.gpr[4] = slot0;
        ctx.gpr[5] = holder;
        call_here(rt, ctx, 0x08A0FD80u);
        const u32 object = word(rt, slot4);
        if (object == 0u) { ctx.gpr[4] = 0x08CA8A30u; call_here(rt, ctx, 0x08A5BB7Cu); }
        const u32 vtable = word(rt, object);
        ctx.gpr[3] = vtable;
        const u32 method = word(rt, vtable + 0x1CCu);
        ctx.gpr[6] = word(rt, slot0);
        ctx.gpr[5] = 0u;
        ctx.gpr[4] = object;
        call_here(rt, ctx, method);
        ctx.gpr[4] = slot0;
        call_here(rt, ctx, 0x08A5B9ECu);
        ctx.gpr[4] = slot4;
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        ctx.gpr[2] = 2u;
        if (mode == 2u) {
            ctx.gpr[4] = slot0;
            call_here(rt, ctx, 0x089FF65Cu);
            ctx.gpr[4] = slot4;
            ctx.gpr[5] = holder;
            call_here(rt, ctx, 0x089AB370u);
            ctx.gpr[4] = slot8;
            ctx.gpr[5] = holder + 4u;
            call_here(rt, ctx, 0x08A0FD80u);
            const u32 object = word(rt, slot0);
            if (object == 0u) { ctx.gpr[4] = 0x08CA8A30u; call_here(rt, ctx, 0x08A5BB7Cu); }
            const u32 vtable = word(rt, object);
            ctx.gpr[3] = vtable;
            const u32 method = word(rt, vtable + 0x1CCu);
            ctx.gpr[5] = word(rt, slot4);
            ctx.gpr[6] = word(rt, slot8);
            ctx.gpr[4] = object;
            call_here(rt, ctx, method);
            ctx.gpr[4] = slot8;
            call_here(rt, ctx, 0x08A5B9ECu);
            ctx.gpr[4] = slot4;
            call_here(rt, ctx, 0x08A5B9ECu);
            ctx.gpr[4] = slot0;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    ctx.gpr[31] = word(rt, frame.at(0x1Cu));
}
// 0x08A22CF0 (a0 = the destination text, a2 = a count, a3 = the holder of the object, t0 = 0x08ABC2B8's argument, t1 = an offset): five words on the frame
// (+4..+0x14) are zeroed and 0x08ABC2B8(t0) gives a handle (null ends the function); 0x08ABC608(handle, sp + 4) then fills the block it points into (a zero
// answer ends it too). With the count above 0 the object at [a3] (a null one calls 0x08A5BB7C(0x08CAAA48)) is asked its virtual +0x54; its float answer,
// when it differs from the float at sp + 4 + t1, is stored there and 0x08ABBE30(handle, sp + 4) runs. With no count the float at sp + 4 + t1 goes to
// 0x08A87EEC(sp) whose text the destination takes (0x08A5BAD8 unless it is sp itself) and the slot is released (0x08A5B9EC).
void func_08A22CF0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4], count = ctx.gpr[6], holder = ctx.gpr[7];
    const u32 source = ctx.gpr[8], offset = ctx.gpr[9];
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(rt, ctx, frame, {{21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {17u, 0x24u}, {16u, 0x20u}, {31u, 0x38u}, {18u, 0x28u}});
    const u32 text = frame.at(0x0u);
    ctx.gpr[21] = destination;
    ctx.gpr[20] = offset;
    ctx.gpr[19] = holder;
    ctx.gpr[16] = count;
    put(rt, frame.at(0x4u), 0u);
    put(rt, frame.at(0x8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    put(rt, frame.at(0x14u), 0u);
    const u32 handle = call_set(rt, ctx, 0x08ABC2B8u, {source});
    ctx.gpr[17] = handle;
    if (handle == 0u) return;
    const u32 slot = frame.at(0x4u);
    ctx.gpr[18] = slot;
    if (call_set(rt, ctx, 0x08ABC608u, {handle, slot}) == 0u) return;
    const u32 value_at = slot + offset;
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(rt, holder);
        ctx.gpr[16] = object;
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAAA48u});
        const u32 table = word(rt, object);
        const u32 method = word(rt, table + 0x54u);
        ctx.gpr[2] = table;
        call_set(rt, ctx, method, {object});
        const float answer = ctx.fpr[0];
        ctx.gpr[9] = value_at;
        if (!(answer == float_at(rt, value_at))) {
            put_float(rt, value_at, answer);
            call_set(rt, ctx, 0x08ABBE30u, {handle, slot});
        }
        return;
    }
    ctx.fpr[12] = float_at(rt, value_at);
    call_set(rt, ctx, 0x08A87EECu, {text});
    if (destination != text) call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, text)});
    call_set(rt, ctx, 0x08A5B9ECu, {text});
}
void func_08A54718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x24u), G[21]); G[21] = G[4] + 0x3Cu; put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x30u), G[30]); put(rt, frame.at(0x2Cu), G[23]); put(rt, frame.at(0x28u), G[22]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[18] = word(rt, G[4] + 0x44u); G[20] = G[5]; if (G[18] != G[21]) { G[23] = frame.at(0u); G[22] = G[5] + 0x18u; G[30] = 0x08CB0000u; do { G[16] = word(rt, G[18] + 0x14u); G[19] = G[18] + 0x14u; if (G[16] == 0u) { G[4] = 0x08CAF594u; call_here(rt, ctx, 0x08A5BB7Cu); } G[16] = word(rt, G[16] + 0x10u); G[2] = word(rt, G[20] + 0x1Cu); G[17] = G[2] + G[16]; if (G[2] == 0u) { G[17] = word(rt, G[20] + 0x18u); if (G[17] == 0u) { G[2] = 0x08CB0000u; G[4] = 0x08CAF540u; call_here(rt, ctx, 0x08A5BB7Cu); } G[2] = word(rt, G[17] + 0xCu); G[17] = G[2] + G[16]; } G[16] = word(rt, G[19]); G[5] = G[16] + 0xCu; if (G[16] == 0u) { G[4] = 0x08CAF594u; call_here(rt, ctx, 0x08A5BB7Cu); G[5] = G[16] + 0xCu; } G[7] = G[17]; G[4] = G[23]; G[6] = G[22]; call_here(rt, ctx, 0x08A57B54u); G[16] = word(rt, G[23]); G[2] = 0x08CB0000u; if (G[16] == 0u) { G[4] = 0x08CAF5E0u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A56974u); G[4] = G[23]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; call_here(rt, ctx, 0x08B5F16Cu); G[18] = G[2]; } while (G[2] != G[21]); } G[31] = word(rt, frame.at(0x34u)); G[30] = word(rt, frame.at(0x30u)); G[23] = word(rt, frame.at(0x2Cu)); G[22] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// From the asm of 0x08A89B78 (the object in a0): slot 0x108 of its vtable fills a frame temporary (0x08B85EB8), then that
// method is called on the object with the temporary. The temporary's item is released through 0x08B60804 / 0x08B8542C unless it
// is the sentinel 0x08D74FD0. 0x08A76A94 gives a new value for the object's field 0x38 (the old one is released through
// 0x08A5B930), and three registrations follow (0x08B8850C, 0x08B8A004, 0x08B878E8).
void func_08A89B78(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 obj = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {16u, 0x10u}, {17u, 0x14u}});
    put(rt, frame.at(0x1Cu), ctx.gpr[31]);
    const u32 temp = frame.at(4u);
    const u32 method = word(rt, word(rt, obj) + 0x108u);
    ctx.gpr[5] = 0x08CB1B08u;
    ctx.gpr[6] = frame.at(1u);
    ctx.gpr[4] = temp;
    call_here(rt, ctx, 0x08B85EB8u);
    ctx.gpr[5] = temp;
    ctx.gpr[4] = obj;
    call_here(rt, ctx, method);
    const u32 item = word(rt, temp);
    const u32 node = item - 0xCu;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = item - 4u;
    if (node != 0x08D74FD0u) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = node;
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    call_here(rt, ctx, 0x08A76A94u);
    const u32 result = ctx.gpr[2];
    ctx.gpr[4] = result;
    if (result != 0u) call_here(rt, ctx, 0x08A5BA08u);
    const u32 old = word(rt, obj + 0x38u);
    ctx.gpr[4] = old;
    if (old != 0u) call_here(rt, ctx, 0x08A5B930u);
    put(rt, obj + 0x38u, result);
    ctx.gpr[5] = 0x08CF6F14u;
    ctx.gpr[6] = 0x08A89E08u;
    ctx.gpr[4] = obj;
    call_here(rt, ctx, 0x08B8850Cu);
    ctx.gpr[5] = 0x08CF6F24u;
    ctx.gpr[6] = 0x08A8A034u;
    ctx.gpr[4] = obj;
    call_here(rt, ctx, 0x08B8A004u);
    ctx.gpr[5] = 0x08CB1B14u;
    ctx.gpr[6] = 0x08A89C9Cu;
    ctx.gpr[7] = 0x08A89F5Cu;
    ctx.gpr[4] = obj;
    call_here(rt, ctx, 0x08B878E8u);
    ctx.gpr[31] = word(rt, frame.at(0x1Cu));
}
// From the asm of 0x08A99864 (a2 = mode, a3 = the holder). Mode 0: 0x08A98674 fills a temporary; its item (null-checked)
// is passed to 0x08A997D0 with a frame word, and 0x08A5B9EC releases the temporary. Mode 1: the same with a second frame slot,
// 0x08A76ABC on the holder, then 0x08A997D0 and 0x08A5B9EC twice. Other modes return with v0 = 1.
void func_08A99864(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{18u, 0x18u}, {17u, 0x14u}, {20u, 0x20u}, {19u, 0x1Cu}, {16u, 0x10u}});
    put(rt, frame.at(0x24u), ctx.gpr[31]);
    const u32 temp = frame.at(4u);
    if (mode == 0u) {
        ctx.gpr[4] = temp;
        call_here(rt, ctx, 0x08A98674u);
        const u32 item = word(rt, temp);
        if (item == 0u) { ctx.gpr[4] = 0x08CB23CCu; call_here(rt, ctx, 0x08A5BB7Cu); }
        ctx.gpr[4] = item;
        ctx.gpr[5] = frame.at(0u);
        put(rt, frame.at(0u), 0x08CD4890u);
        call_here(rt, ctx, 0x08A997D0u);
        ctx.gpr[4] = temp;
        put(rt, frame.at(0u), 0x08CBE7C8u);
        call_here(rt, ctx, 0x08A5B9ECu);
    } else {
        ctx.gpr[2] = 1u;
        if (mode == 1u) {
            const u32 slot = frame.at(0xCu);
            ctx.gpr[4] = temp;
            call_here(rt, ctx, 0x08A98674u);
            const u32 item = word(rt, temp);
            if (item == 0u) { ctx.gpr[4] = 0x08CB23CCu; call_here(rt, ctx, 0x08A5BB7Cu); }
            const u32 table = 0x08CD48A8u;
            ctx.gpr[5] = holder;
            ctx.gpr[4] = slot;
            put(rt, frame.at(8u), table);
            call_here(rt, ctx, 0x08A76ABCu);
            ctx.gpr[4] = item;
            ctx.gpr[5] = frame.at(8u);
            call_here(rt, ctx, 0x08A997D0u);
            ctx.gpr[4] = slot;
            put(rt, frame.at(8u), table);
            call_here(rt, ctx, 0x08A5B9ECu);
            ctx.gpr[4] = temp;
            put(rt, frame.at(8u), 0x08CBE7C8u);
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    ctx.gpr[31] = word(rt, frame.at(0x24u));
}
void func_08A9DDCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CD48C0u; put(rt, frame.at(0x1Cu), G[31]); put(rt, frame.at(0x18u), G[18]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[16] = G[4]; put(rt, G[4], G[2]); G[4] = 1u; call_here(rt, ctx, 0x08A9DCB0u); auto drop = [&](std::uint32_t target, std::uint32_t field) { G[4] = G[16] + field; call_here(rt, ctx, target); }; drop(0x08A5B9ECu, 0x78u); drop(0x08A5B9ECu, 0x74u); drop(0x08B28DC4u, 0x4Cu); G[18] = 0x08D74FD0u; auto release = [&](std::uint32_t field, unsigned loaded, std::uint32_t spare) { G[loaded] = word(rt, G[16] + field); G[17] = G[loaded] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[loaded] - 4u; if (G[17] == G[18]) return; call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = spare; if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); }; G[2] = 0x08D70000u; release(0x48u, 3, frame.at(1u)); release(0x44u, 2, frame.at(0u)); for (std::uint32_t field = 0x40u; field >= 0x34u; field -= 4u) drop(0x08A5B9ECu, field); drop(0x08C2F9F0u, 0x2Cu); drop(0x08C2F9A4u, 0x24u); G[4] = G[16] + 0xCu; G[5] = word(rt, G[4] + 8u); call_here(rt, ctx, 0x08C301B0u); G[4] = G[16]; call_here(rt, ctx, 0x08A5BB5Cu); G[4] = G[16]; G[5] = 0x80u; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); G[31] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_254
} // namespace gt::game

#define HOT254(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_254::name, gt::ReturnKind::kind)
HOT254(0x0882FBDCu, func_0882FBDC, Word);
// HOT254(0x088330DCu, func_088330DC, Word);  // no comparable synthetic case yet
// HOT254(0x0882EC60u, func_0882EC60, Word);  // no comparable synthetic case yet
// HOT254(0x08857798u, func_08857798, Word);  // no comparable synthetic case yet
HOT254(0x0887A400u, func_0887A400, Word);
// HOT254(0x088E15BCu, func_088E15BC, Word);  // no comparable synthetic case yet
// HOT254(0x08937098u, func_08937098, Word);  // no comparable synthetic case yet
// HOT254(0x089371B0u, func_089371B0, Word);  // no comparable synthetic case yet
HOT254(0x08969658u, func_08969658, Word);
HOT254(0x08974180u, func_08974180, Word);
HOT254(0x0897AFF0u, func_0897AFF0, Word);
HOT254(0x08994E6Cu, func_08994E6C, Word);
// HOT254(0x089E2548u, func_089E2548, Word);  // no comparable synthetic case yet
HOT254(0x089FDE5Cu, func_089FDE5C, Word);
HOT254(0x089FF904u, func_089FF904, Word);
HOT254(0x08A22CF0u, func_08A22CF0, Word);
// HOT254(0x08A54718u, func_08A54718, Word);  // no comparable synthetic case yet
HOT254(0x08A89B78u, func_08A89B78, Word);
HOT254(0x08A99864u, func_08A99864, Word);
// HOT254(0x08A9DDCCu, func_08A9DDCC, Word);  // no comparable synthetic case yet
