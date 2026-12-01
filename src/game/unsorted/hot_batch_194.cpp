// Hot batch 194: twenty-nine-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_194 {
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
u32 call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// Destructor: the vtable, the shared string at +4 released (0x08B60804 / 0x08C74884 unless it is the empty one), then the base (0x08B640F4).
void destroy_string_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable, u32 slot) {
    const u32 self = ctx.gpr[4];
    const u32 characters = word(rt, self + 4u);
    const u32 rep = characters - 0xCu;
    put(rt, self, vtable);
    if (rep != 0x08D77498u) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08C74884u, {rep, slot});
    }
    call(rt, ctx, 0x08B640F4u, {self});
}
// Release the words at +8, +0x14 and +0x1C (0x08B61FC0) when the flag byte at +0x64 is set, after storing the vtable.
void release_flagged_members(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 vtable) {
    const u32 self = ctx.gpr[4];
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
    if (rt.memory().load8(self + 0x64u) == 0u) return;
    for (const u32 offset : {8u, 0x14u, 0x1Cu}) {
        const u32 member = word(rt, self + offset);
        ctx.gpr[2] = member;
        if (member != 0u) call(rt, ctx, 0x08B61FC0u, {member});
    }
}
// `read(a1, a2)` with the errno slot (0x08D774A8) cleared first; on -1 the slot's value (when set) is stored through a0.
void call_with_errno_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    put(rt, 0x08D774A8u, 0u);
    const u32 result = call(rt, ctx, 0x08B779D8u, {ctx.gpr[5], ctx.gpr[6]});
    if (result == 0xFFFFFFFFu) {
        const u32 error = word(rt, 0x08D774A8u);
        if (error != 0u) put(rt, out, error);
    }
    ctx.gpr[2] = result;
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

void func_08A40104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CD12A0u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x108u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
void func_08A6D494(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CB7328u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x14u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
void func_08B862D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CB7218u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x14u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
void func_08BE9A88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BEC208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BEC2E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BEC3B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BEC490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BEC568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BEC640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BEC718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BEC7F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BED854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BED92C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BEF8CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BEF9A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BF3A74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BF5598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BF5670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08BFD374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08C09498(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08C0CBE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08C0CCBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08C0CD94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08C0F548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08C11BBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08C11C94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08C13D14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CCD990u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x4u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = s0; G[17] = s1; }
void func_08C22CE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CD3150u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x14u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
void func_08B5B55C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    destroy_string_holder(rt, ctx, 0x08CDAE40u, frame.at(0x0u));
}
void func_08B5B5FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    destroy_string_holder(rt, ctx, 0x08CDAE40u, frame.at(0x0u));
}
void func_08B5EA98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    destroy_string_holder(rt, ctx, 0x08CDAEC8u, frame.at(0x0u));
}
void func_08B5ECB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    destroy_string_holder(rt, ctx, 0x08CDAEC8u, frame.at(0x0u));
}
void func_08B5EEA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    destroy_string_holder(rt, ctx, 0x08CDAEE0u, frame.at(0x0u));
}
void func_08B5F060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = 0x08CDAEE0u; G[3] = 0x08D77498u; G[4] = word(rt, G[4] + 4u); G[17] = G[4] - 0xCu; put(rt, G[16], G[2]); if (G[17] != G[3]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; if (static_cast<std::int32_t>(G[2]) <= 0) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08C74884u); } } G[4] = G[16]; call_here(rt, ctx, 0x08B640F4u); } G[16] = s0; G[17] = s1; }
void func_08AA2420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08AA2508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB022Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08AA257C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A7334Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08AA25F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB19B0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08AA2664(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A960C0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08AA26D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08A5FAEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB00F8u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08A733AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB0BA8u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A7334Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08A96120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB21E8u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A960C0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08A97ACC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2298u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08AB028C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB3A78u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB022Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08AB1A10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB3AF0u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB19B0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
void func_08B95E40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = 0x08D750F0u; G[3] = sext(load8(0x08D750F0u), 8u); G[4] = G[16]; if (G[3] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[4] = G[16]; if (G[2] != 0u) { G[2] = 0x08D752A8u; G[3] = 0x08CBF670u; G[5] = 0x08D752B4u; put(rt, G[2] + 8u, G[3]); put(rt, G[2] + 4u, G[5]); put(rt, 0x08D752A8u, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D752A8u; } G[16] = s0; G[17] = s1; }
void func_08BA4F74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = 0x08D74FF0u; G[3] = sext(load8(0x08D74FF0u), 8u); G[4] = G[16]; if (G[3] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[4] = G[16]; if (G[2] != 0u) { G[2] = 0x08D7524Cu; G[3] = 0x08CBF5C0u; G[5] = 0x08D75258u; put(rt, G[2] + 8u, G[3]); put(rt, G[2] + 4u, G[5]); put(rt, 0x08D7524Cu, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D7524Cu; } G[16] = s0; G[17] = s1; }
void func_08C44884(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = 0x08D74FC0u; G[3] = sext(load8(0x08D74FC0u), 8u); G[4] = G[16]; if (G[3] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[4] = G[16]; if (G[2] != 0u) { G[2] = 0x08D7728Cu; G[3] = 0x08CD7988u; G[5] = 0x08D77298u; put(rt, G[2] + 8u, G[3]); put(rt, G[2] + 4u, G[5]); put(rt, 0x08D7728Cu, 0u); call_here(rt, ctx, 0x08B64494u); } } G[2] = 0x08D7728Cu; } G[16] = s0; G[17] = s1; }
void func_08C595BC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        release_flagged_members(rt, ctx, 0x08CDBAD8u);
    }
    tail_call(ctx, 0x08B5C280u, {self});
}
void func_08C59630(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        release_flagged_members(rt, ctx, 0x08CDBAD8u);
    }
    tail_call(ctx, 0x08B5C280u, {self});
}
void func_08BD6054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC55F8u; G[16] = G[4]; G[3] = word(rt, G[4] + 0x10u); put(rt, G[16], G[2]); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[3] %= 2u; G[2] = word(rt, G[16] + 8u); if (G[3] != 0u) { G[4] = G[2] + G[5]; G[2] = word(rt, G[4]); G[3] = word(rt, G[16] + 0xCu); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[4] = G[2] + G[5]; G[2] = word(rt, G[16] + 0xCu); } call_here(rt, ctx, G[2]); G[2] = 0x08CC52E0u; put(rt, G[16], G[2]); } G[16] = s0; }
void func_08BE06B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC68C0u; G[16] = G[4]; G[3] = word(rt, G[4] + 0x10u); put(rt, G[16], G[2]); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[3] %= 2u; G[2] = word(rt, G[16] + 8u); if (G[3] != 0u) { G[4] = G[2] + G[5]; G[2] = word(rt, G[4]); G[3] = word(rt, G[16] + 0xCu); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[4] = G[2] + G[5]; G[2] = word(rt, G[16] + 0xCu); } call_here(rt, ctx, G[2]); G[2] = 0x08CC52E0u; put(rt, G[16], G[2]); } G[16] = s0; }
void func_08BD3008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[5]; G[5] = 0u; G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[4] = word(rt, G[2]); call_here(rt, ctx, 0x08AF8904u); G[17] = word(rt, G[16] + 4u); G[5] = sext(load8(G[16] + 0x24u), 8u); G[4] = G[18]; G[16] = word(rt, G[17]); call_here(rt, ctx, 0x08BD2DC4u); G[7] = G[2]; G[4] = G[16]; G[5] = G[19]; G[6] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08AFA170u); }
void func_08BD311C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[5]; G[5] = 0u; G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[4] = word(rt, G[2]); call_here(rt, ctx, 0x08AF8904u); G[17] = word(rt, G[16] + 4u); G[5] = sext(load8(G[16] + 0x14u), 8u); G[4] = G[18]; G[16] = word(rt, G[17]); call_here(rt, ctx, 0x08BD2DC4u); G[7] = G[2]; G[4] = G[16]; G[5] = G[19]; G[6] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08AFA170u); }
void func_08ACB484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x60u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0x8Du); while (G[2] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B34B2Cu); G[2] = load8(G[16] + 0x8Du); } G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x20u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[16] = word(rt, G[16] + 0x90u); G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08ACC640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x60u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0x8Du); while (G[2] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B34B2Cu); G[2] = load8(G[16] + 0x8Du); } G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x20u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[16] = word(rt, G[16] + 0x90u); G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_08AC4E60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[16] = G[4] + 8u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B344E0u); G[1] = 0x3C800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); const bool c = ctx.fpr[0] < ctx.fpr[20]; G[4] = G[16]; G[1] = 0x42800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put(rt, G[17] + 0x25A0u, 0u); if (c) { G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[20]; } put_float(rt, G[17] + 0x25A8u, ctx.fpr[0]); put(rt, G[17] + 0x25ACu, 0u); } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x08B3457Cu); }
void func_08AC75F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[16] = G[4] + 8u; G[17] = G[4]; G[4] = G[16]; call_here(rt, ctx, 0x08B34888u); G[1] = 0x3C800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); const bool c = ctx.fpr[0] < ctx.fpr[20]; G[4] = G[16]; G[1] = 0x42800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); put(rt, G[17] + 0x558u, 0u); if (c) { G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] / ctx.fpr[20]; } put_float(rt, G[17] + 0x55Cu, ctx.fpr[0]); put(rt, G[17] + 0x560u, 0u); } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x08B34B24u); }
void func_08A34788(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[5] = 4u; G[17] = G[4]; G[4] = 0x24u; G[18] = frame.at(4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08A342CCu); G[4] = G[18]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A3D0A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[5] = 4u; G[17] = G[4]; G[4] = 0x40u; G[18] = frame.at(4u); call_here(rt, ctx, 0x08A5BC20u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08A3CB7Cu); G[4] = G[18]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[16]); call_here(rt, ctx, 0x08A76AB4u); G[4] = G[17]; if (G[17] != G[18]) { G[5] = word(rt, frame.at(4u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[18]; call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A2E660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[5] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A449B8u); G[4] = word(rt, 0x08CF6648u); call_here(rt, ctx, 0x08B0980Cu); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CAC380u; G[17] = G[2]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x14u); G[4] = G[17]; call_here(rt, ctx, 0x08B08D30u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_08A2E6D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[5] = G[7]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x08A449B8u); G[4] = word(rt, 0x08CF6648u); call_here(rt, ctx, 0x08B0980Cu); G[16] = word(rt, frame.at(0u)); G[4] = 0x08CAC380u; G[17] = G[2]; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = word(rt, G[16] + 0x14u); G[4] = G[17]; call_here(rt, ctx, 0x08B089BCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; }
void func_08A2E328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; G[5] = 0u; if (G[6] == G[2]) { G[16] = word(rt, G[7]); G[4] = 0x08CAC378u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; } G[4] = word(rt, 0x08CF6648u); } G[16] = s0; jump(ctx, 0x08B093C8u); }
void func_08A2E39C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; G[5] = 0u; if (G[6] == G[2]) { G[16] = word(rt, G[7]); G[4] = 0x08CAC378u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x3Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; } G[4] = word(rt, 0x08CF6648u); } G[16] = s0; jump(ctx, 0x08B0A79Cu); }
void func_089C7128(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[4] + 0x2Cu); G[4] = G[2]; bool direct = false; if (G[2] != 0u) { call_here(rt, ctx, 0x08C00C10u); G[3] = word(rt, G[16] + 0x2Cu) + 4u; G[4] = G[2] + 0x14u; direct = G[2] != G[3]; } if (!direct) { G[4] = G[16] + 0x14u; G[5] = G[17]; call_here(rt, ctx, 0x08C00B08u); G[3] = (G[16] + 0x18u) ^ G[2]; G[4] = 0u; G[2] += 0x14u; if (G[3] != 0u) G[4] = G[2]; } G[2] = G[4]; } G[16] = s0; G[17] = s1; }
void func_089C72A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[4] + 0x2Cu); G[4] = G[2]; bool direct = false; if (G[2] != 0u) { call_here(rt, ctx, 0x08C00C10u); G[3] = word(rt, G[16] + 0x2Cu) + 4u; G[4] = G[2] + 0x14u; direct = G[2] != G[3]; } if (!direct) { G[4] = G[16] + 0x14u; G[5] = G[17]; call_here(rt, ctx, 0x08C00C10u); G[3] = (G[16] + 0x18u) ^ G[2]; G[4] = 0u; G[2] += 0x14u; if (G[3] != 0u) G[4] = G[2]; } G[2] = G[4]; } G[16] = s0; G[17] = s1; }
void func_089A0A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[18] = 0u; G[17] = 0u; G[16] = G[4]; for (;;) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x1C8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[17] += 1u; if (G[2] == 0u) break; G[2] = word(rt, G[16] + 0xA8u); G[2] = G[18] + G[2]; put_float(rt, G[2] + 0x20u, ctx.fpr[20]); G[18] += 0x28u; } } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_089A0AB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[18] = 0u; G[17] = 0u; G[16] = G[4]; for (;;) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x1C8u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[17] += 1u; if (G[2] == 0u) break; G[2] = word(rt, G[16] + 0xA8u); G[2] = G[18] + G[2]; put_float(rt, G[2] + 0x24u, ctx.fpr[20]); G[18] += 0x28u; } } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_0880B2D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[4] = frame.at(0u); G[18] = G[7]; G[17] = G[6]; if (static_cast<std::int32_t>(G[6]) > 0) { call_here(rt, ctx, 0x0880AD24u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C98334u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = word(rt, G[16] + 0xE8u); G[5] = G[17]; G[6] = G[18]; call_here(rt, ctx, 0x0880B184u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0880DDC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[2] = 1u; G[3] = G[5]; if (G[4] != G[2]) return; G[4] = 0x08CE29D4u; G[5] = 0x08C986A4u; G[7] = 0x0880DB54u; G[8] = 0x0880FBF4u; G[9] = 0x0880DB78u; G[2] = 0xFFFFu; G[6] = 0xF0u; if (G[3] != G[2]) return; call_here(rt, ctx, 0x08A92114u); G[3] = 0x08CE0000u; G[2] = 0x08CE29F0u; put(rt, G[2] + 0xCu, 0u); put(rt, 0x08CE29F0u, 0u); put(rt, G[2] + 4u, 0u); put(rt, G[2] + 8u, 0u); } }
void func_0882C234(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBBBC0u; G[17] = G[4] + 0x18u; G[16] = G[4]; put(rt, G[4], G[2]); put(rt, G[4] + 0x14u, 0u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x18u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x18u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08A2A4B0u); G[4] = G[16]; G[5] = 0x20u; G[6] = 4u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5BC54u); }
void func_0885F77C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = G[5] << 6; G[5] <<= 4; G[5] += G[2]; G[5] += 0x4120u; G[3] = G[4] + G[5]; G[2] = load8(G[3] + 0x18u); G[7] = G[4]; if (G[2] == 0u) { G[2] = 1u; return; } G[5] = G[3]; G[6] = 0u; G[9] = 0xFFFFFFFFu; G[8] = 2u; G[2] = sext(load8(G[5] + 4u), 8u); for (;;) { G[6] += 1u; G[5] += 1u; G[4] = G[2] << 6; G[3] = G[2] << 4; G[3] += G[4]; G[3] += G[7]; if (G[2] != G[9]) { G[2] = load8(G[3] + 0x4138u); if (G[2] == 0u) { G[2] = 1u; return; } } if (G[6] == G[8]) break; G[2] = sext(load8(G[5] + 4u), 8u); } G[2] = 0u; }
void func_0886F268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF7D8u; G[5] = 5u; G[16] = G[4]; G[17] = G[16] + 0x70u; put(rt, G[4], G[2]); call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 2u; call_here(rt, ctx, 0x0886AA0Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x70u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0886A858u); }
void func_088741E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBFA98u; G[16] = G[4]; G[17] = G[16] + 0xCu; G[4] = word(rt, G[4] + 0xCu); put(rt, G[16], G[2]); call_here(rt, ctx, 0x088740A8u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xCu, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
void func_088755E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[7]; if (static_cast<std::int32_t>(G[7]) > 0) { G[16] = G[5]; G[17] = 0u; do { G[4] = G[19]; call_here(rt, ctx, 0x08AB856Cu); G[4] = G[2]; call_here(rt, ctx, 0x08B77BF4u); G[4] = G[2]; G[5] = G[3]; call_here(rt, ctx, 0x08B71EC8u); G[17] += 1u; put_float(rt, G[16], ctx.fpr[0]); G[16] += 4u; } while (G[18] != G[17]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_088757EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[6] = G[5]; G[5] = 0u; call_here(rt, ctx, 0x088756F0u); G[5] = 0x08C9FF94u; G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x0886A950u); G[5] = 0x08C9FF90u; G[4] = G[16]; if (G[2] == 0u) { call_here(rt, ctx, 0x0886A950u); G[4] = G[16]; tail = G[2] == 0u; } } } G[16] = s0; if (tail) jump(ctx, 0x0886AB7Cu); }
void func_0887C4C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; G[4] = G[5]; G[17] = G[6]; G[16] = G[5]; G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0x28u); G[5] = G[6]; call_here(rt, ctx, G[2]); G[5] = G[16]; G[6] = G[17]; if (G[2] == 0u) { G[4] = word(rt, G[18] + 4u); tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x0887C2F8u); }
void func_0887CFC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x410u); G[16] = word(rt, G[4] + 8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x0887CDA4u); G[6] = frame.at(0u); G[7] = frame.at(0x3F0u); do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[16], G[2]); G[6] += 0x10u; G[16] += 0x10u; put(rt, G[16] - 0xCu, G[3]); put(rt, G[16] - 8u, G[4]); put(rt, G[16] - 4u, G[5]); } while (G[6] != G[7]); G[2] = word(rt, G[6] + 8u); G[3] = word(rt, G[6]); G[4] = word(rt, G[6] + 4u); put(rt, G[16] + 8u, G[2]); put(rt, G[16], G[3]); put(rt, G[16] + 4u, G[4]); } G[16] = s0; }
void func_0887F9E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[17] = G[4] + 0x64u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x0887C5A4u); ctx.fpr[12] = ctx.fpr[20]; G[4] = word(rt, G[16] + 0x74u) + 0x14u; call_here(rt, ctx, 0x0886F82Cu); G[4] = word(rt, G[16] + 0x74u); ctx.fpr[12] = ctx.fpr[20]; G[4] += 4u; call_here(rt, ctx, 0x08885B50u); G[4] = word(rt, G[16] + 0x74u); ctx.fpr[12] = ctx.fpr[20]; G[4] += 0x50u; call_here(rt, ctx, 0x0886F86Cu); G[4] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x0887C5A4u); }
void func_0888195C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[5] = word(rt, 0x08C898D0u); G[18] = G[4]; bool found = false; if (G[5] != 0u) { G[3] = 0x08C898D0u; G[16] = 0x08C898D8u; G[17] = G[3] + 4u; do { G[4] = G[18]; call_here(rt, ctx, 0x08B7B8C4u); if (G[2] == 0u) { G[2] = word(rt, G[17]); found = true; break; } G[5] = word(rt, G[16]); G[17] += 8u; G[16] += 8u; } while (G[5] != 0u); } if (!found) G[2] = 0xFFFFFFFFu; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088920A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x08891290u); G[3] = 0u; if (G[2] != 0u) { G[2] = (word(rt, G[16] + 0x74u) << 2) + G[16]; G[4] = word(rt, G[2] + 0x44u); call_here(rt, ctx, 0x08890788u); G[2] = (word(rt, G[16] + 0x74u) << 2) + G[16]; G[4] = word(rt, G[2] + 0x44u); call_here(rt, ctx, 0x08890554u); G[3] = (word(rt, G[16] + 0x74u) << 2) + G[16]; G[4] = word(rt, G[3] + 0x44u); call_here(rt, ctx, 0x0888F548u); G[3] = word(rt, G[2] + 0xCu); G[3] = __builtin_bswap32(G[3]); } G[2] = G[3]; } G[16] = s0; }
void func_088A10B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; call_here(rt, ctx, 0x08B083E4u); G[2] = 0x08CC27D0u; put(rt, G[17], G[2]); put(rt, G[17] + 0x3Cu, G[16]); put(rt, G[17] + 0x38u, G[18]); if (static_cast<std::int32_t>(G[18]) > 0) { G[4] = 0u; G[3] = 0u; do { G[2] = word(rt, G[17] + 0x3Cu); G[4] += 1u; G[2] = G[3] + G[2]; put(rt, G[2] + 4u, G[17]); G[3] += 0x7Cu; } while (G[18] != G[4]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088A24D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[6]; G[18] = G[5]; call_here(rt, ctx, 0x088A2364u); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x088A2364u); G[3] = 0xFFFFFFFFu; if (G[18] != G[3]) { G[2] = word(rt, G[17] + 0xCu) + G[18]; store8(G[2], G[16]); } if (G[16] != G[3]) { G[2] = word(rt, G[17] + 0xCu) + G[16]; store8(G[2], G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_088C4B30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; call_here(rt, ctx, 0x088C4AE0u); ctx.fpr[2] = std::bit_cast<float>(G[16]); G[2] = G[16] >> 1; G[3] = G[16] % 2u; G[1] = 0x3F800000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[1] = ctx.fpr[1] - ctx.fpr[0]; G[3] |= G[2]; ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[16])); if (static_cast<std::int32_t>(G[16]) < 0) { ctx.fpr[2] = std::bit_cast<float>(G[3]); ctx.fpr[0] = static_cast<float>(static_cast<std::int32_t>(G[3])); ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[0]; } ctx.fpr[0] = ctx.fpr[1] * ctx.fpr[0]; G[1] = 0xBC23D70Au; ctx.fpr[1] = std::bit_cast<float>(G[1]); G[1] = 0x3F800000u; ctx.fpr[2] = std::bit_cast<float>(G[1]); ctx.fpr[0] = ctx.fpr[0] * ctx.fpr[1]; ctx.fpr[0] = ctx.fpr[0] + ctx.fpr[2]; } G[16] = s0; }
void func_088D201C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[5] = word(rt, G[4] + 4u); G[2] = 0x51EB851Fu; { const std::uint64_t p = static_cast<std::uint64_t>(G[5]) * G[2]; ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[7] = 0x88888889u; G[5] = ctx.hi >> 4; { const std::uint64_t p = static_cast<std::uint64_t>(G[5]) * G[7]; ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[4] = ctx.hi >> 5; G[8] = G[4] << 2; G[2] = G[4] << 6; G[2] -= G[8]; G[5] -= G[2]; G[6] = G[5] << 2; G[3] = G[5] << 7; G[3] -= G[6]; G[3] += G[5]; G[3] <<= 3; { const std::uint64_t p = static_cast<std::uint64_t>(G[3]) * G[7]; ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(p >> 32); } G[2] = G[4] << 7; G[2] -= G[8]; G[2] += G[4]; G[2] <<= 3; G[3] = ctx.hi >> 5; G[2] += G[3]; }
void func_088D45D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[4] = load8(G[4] + 0x79u); G[2] = sext(G[4], 8u); G[2] = static_cast<std::int32_t>(G[2]) < 3 ? 1u : 0u; if (G[2] != 0u) G[4] = sext(G[4], 8u); else { store8(G[16] + 0x79u, 0u); G[4] = 0u; } G[2] = G[4] << 5; G[4] <<= 3; G[4] += G[2]; G[4] = G[16] + G[4]; call_here(rt, ctx, 0x08B09298u); G[3] = sext(load8(G[16] + 0x78u), 8u); G[2] = load8(G[16] + 0x79u); G[4] = G[3] + 1u; G[2] += 1u; G[3] = static_cast<std::int32_t>(G[3]) < 3 ? 1u : 0u; store8(G[16] + 0x79u, G[2]); if (G[3] != 0u) store8(G[16] + 0x78u, G[4]); } G[16] = s0; }
void func_088ECF3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 0x1C8u; G[17] = G[4]; G[4] = G[19]; G[18] = G[5] + G[17]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; G[2] = load8(G[18] + 0x210u); G[5] = G[16]; if (G[2] != 0u) { G[2] = word(rt, G[17]); G[3] = word(rt, G[2] + 0x74u); call_here(rt, ctx, G[3]); store8(G[18] + 0x210u, 0u); } G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
void func_088EF034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[16] + 4u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[2] = word(rt, G[16]); put(rt, G[16] + 4u, 0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B28DC4u); }
void func_088EFC00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = static_cast<std::int32_t>(G[5]) < 0x1F ? 1u : 0u; G[6] = G[4]; if (G[2] == 0u) { G[2] = word(rt, G[4] + 0xD4u) + G[5]; G[3] = sext(load8(G[2]), 8u); const bool set = G[3] != 0u; G[3] = 0x80000000u; if (set) { G[2] = word(rt, G[4] + 0xE8u) | G[3]; put(rt, G[4] + 0xE8u, G[2]); } return; } G[3] = word(rt, G[4] + 0xD4u); G[4] = 1u << (G[5] % 32u); G[3] += G[5]; G[5] = sext(load8(G[3]), 8u); G[7] = G[4]; G[4] = ~G[4]; if (G[5] != 0u) G[2] = word(rt, G[6] + 0xE8u) | G[7]; else G[2] = word(rt, G[6] + 0xE8u) & G[4]; put(rt, G[6] + 0xE8u, G[2]); }
void func_08926008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 4u; G[18] = 0u; G[17] = G[4]; G[16] = G[4] + 0xC0u; store8(G[4] + 0xB0u, 0u); store8(G[4] + 0xB1u, 0u); put(rt, G[4] + 0xB4u, 0u); put(rt, G[4] + 0xB8u, 0u); do { G[4] = G[16]; G[18] += 1u; call_here(rt, ctx, 0x08B4E648u); G[16] += 0x40u; } while (G[18] != G[19]); G[2] = 1u; store8(G[17] + 0xBCu, G[2]); put(rt, G[17] + 0x1C0u, 0u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08927278(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[18] = 0xDu; G[17] = 0u; G[16] = G[4]; G[4] = word(rt, G[16] + 0x1F70u); for (;;) { G[17] += 1u; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x10u); G[16] += 4u; call_here(rt, ctx, G[2]); if (G[17] == G[18]) break; G[4] = word(rt, G[16] + 0x1F70u); } G[3] = word(rt, G[19] + 0x1F70u); G[2] = 0xFFFFFFFFu; put(rt, G[19] + 0x1FB0u, G[2]); put(rt, G[19] + 0x1FA4u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_0892C8DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = 0x72u; G[18] = G[4]; G[17] = 0u; G[16] = 0x08C8AB10u; G[4] = word(rt, G[16]); bool found = false; for (;;) { G[5] = G[18]; G[16] += 8u; call_here(rt, ctx, 0x08B35FD8u); if (G[2] == 0u) { found = true; break; } G[17] += 1u; if (G[17] == G[19]) break; G[4] = word(rt, G[16]); } G[2] = found ? G[17] : 0xFFFFFFFFu; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08930A28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[6]; G[16] = G[4]; call_here(rt, ctx, 0x089363FCu); G[4] = G[2]; G[5] = G[16]; G[6] = 0x27u; G[7] = frame.at(0u); call_here(rt, ctx, 0x08936544u); G[5] = 0u; if (G[2] != 0u) { G[4] = word(rt, frame.at(4u)); G[3] = word(rt, frame.at(8u)); G[2] = word(rt, frame.at(0u)); G[5] = 1u; put(rt, G[18] + 8u, G[3]); put(rt, G[18], G[2]); put(rt, G[18] + 4u, G[4]); } G[2] = G[5]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08944304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[2] = 0x66660000u; G[3] = 0x08CF0000u; G[8] = 0x66666667u; G[7] = 0x08CF2AB0u; G[5] = 5u; G[1] = 0x3C23D70Au; ctx.fpr[2] = std::bit_cast<float>(G[1]); G[6] = 0x37u; for (;;) { G[2] = G[5] - 5u; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[2])) * static_cast<std::int32_t>(G[8]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } ctx.fpr[0] = std::bit_cast<float>(G[5]); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 31); G[4] = static_cast<std::int32_t>(G[5]) < 0x32 ? 1u : 0u; ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(G[5])); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(ctx.hi) >> 1); G[3] -= G[2]; G[3] <<= 2; G[5] += 5u; G[1] = 0x3F800000u; ctx.fpr[0] = std::bit_cast<float>(G[1]); G[3] += G[7]; if (G[4] != 0u) ctx.fpr[0] = ctx.fpr[1] * ctx.fpr[2]; put_float(rt, G[3], ctx.fpr[0]); if (G[5] == G[6]) break; } }
void func_089B5BD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[2] = word(rt, G[4] + 0x124u); G[16] = 0xFFFFFFFFu; bool done = false; if (G[2] != 0u) { G[4] = word(rt, G[2] + 0xF4u); G[16] = 0u; if (G[4] != 0u) for (;;) { G[2] = word(rt, G[4] + 0xE0u) % 0x2000u / 0x1000u * 0x1000u; G[3] = static_cast<std::int32_t>(G[16]) < static_cast<std::int32_t>(G[17]) ? 1u : 0u; if (G[2] == 0u) { if (G[3] == 0u) { G[2] = G[16]; done = true; break; } G[16] += 1u; } call_here(rt, ctx, 0x08968A38u); G[4] = G[2]; if (G[2] == 0u) break; } if (!done) G[16] = 0xFFFFFFFFu; } if (!done) G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_089B5CD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[4] + 0x124u); G[17] = G[5]; bool found = false; if (G[2] != 0u) { G[3] = word(rt, G[2] + 0xF4u); G[16] = 0xFFFFFFFFu; if (G[3] != 0u) for (;;) { G[2] = word(rt, G[3] + 0xE0u) % 0x2000u / 0x1000u * 0x1000u; G[4] = G[3]; if (G[2] == 0u) { const bool hit = G[3] == G[17]; G[16] += 1u; if (hit) { found = true; break; } } call_here(rt, ctx, 0x08968A38u); G[3] = G[2]; if (G[2] == 0u) { found = true; break; } } } if (!found) G[16] = 0xFFFFFFFFu; G[2] = G[16]; } G[16] = s0; G[17] = s1; }
void func_089BBB3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CB8F58u; G[16] = G[4]; put(rt, G[4], G[2]); G[2] = 0x08CB90F4u; G[4] += 0x58u; put(rt, G[16] + 0x38u, G[2]); call_here(rt, ctx, 0x08A69D68u); G[2] = word(rt, G[16] + 0x40u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[2] = word(rt, G[16] + 0x3Cu); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[4] = G[16] + 0x38u; call_here(rt, ctx, 0x0897D548u); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08A7D4E4u); }
void func_089BEC50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x089E20D0u); G[2] = 0x08CCA568u; put(rt, G[16], G[2]); G[2] = 0x08CCA7A8u; put(rt, G[16] + 0x38u, G[2]); G[4] = G[16] + 0x22Cu; call_here(rt, ctx, 0x08A19CC0u); G[5] = 0x08CF6ED8u; G[4] = G[16] + 0x264u; call_here(rt, ctx, 0x089C15FCu); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0x2A8u, G[2]); G[4] = G[16] + 0x2B0u; store8(G[16] + 0x2ACu, 0u); call_here(rt, ctx, 0x08B28DCCu); store8(G[16] + 0x268u, 0u); put(rt, G[16] + 0x2D8u, 0u); put(rt, G[16] + 0x2DCu, 0u); } G[16] = s0; }
void func_089C12F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x2B0u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0x230u; G[5] = G[17]; call_here(rt, ctx, 0x08B855E0u); G[2] = word(rt, G[16] + 0x264u); G[16] += 0x22Cu; G[5] = G[16]; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x1Cu); call_here(rt, ctx, G[3]); } G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
void func_089D8474(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[3] = word(rt, G[4]); G[2] = load8(G[4] + 0x8Cu); G[18] = word(rt, G[3] + 0x1D4u); if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[17] = G[2] - 1u; } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, G[18]); put_float(rt, G[2] + 0x1Cu, ctx.fpr[20]); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
void func_089DA370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[4]); G[2] = load8(G[4] + 0x8Cu); G[18] = word(rt, G[3] + 0x1D0u); if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[17] = G[2] - 1u; } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, G[18]); G[2] = word(rt, G[2] + 8u); G[4] = load8(G[16] + 0x8Cu); G[3] = G[2] < 1u ? 1u : 0u; if (G[4] != 0u) G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A20858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; std::uint32_t target = 0u; { GuestFrame frame(ctx, 0x10u); ctx.fpr[12] = 0.0f; G[17] = word(rt, G[4] + 0x18u); G[16] = word(rt, G[4] + 0x14u); put(rt, G[4] + 0x18u, 0u); G[5] = G[17]; put(rt, G[4] + 0x14u, 0u); if (G[17] != 0u) { G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); G[4] = G[16]; G[5] = G[17]; G[25] = word(rt, G[3] + 0x38u); target = G[25]; } } G[16] = s0; G[17] = s1; if (target != 0u) jump(ctx, target); }
void func_08A23F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CD06F8u; G[17] = G[4] + 0x14u; G[16] = G[4]; put(rt, G[4], G[2]); call_here(rt, ctx, 0x08A23A2Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x14u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x14u, 0u); } G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); G[4] = G[16]; G[5] = 0x1Cu; G[6] = 4u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08A5BC54u); }
void func_08A580A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0xD8u); G[16] = G[4]; call_here(rt, ctx, G[2]); G[2] = G[17] < G[2] ? 1u : 0u; G[3] = 0u; if (G[2] != 0u) { G[2] = word(rt, G[16] + 0x1Cu); G[3] = G[2] + G[17]; if (G[2] == 0u) { G[16] = word(rt, G[16] + 0x18u); G[4] = 0x08CAF7A0u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0xCu); G[3] = G[2] + G[17]; } } G[2] = G[3]; } G[16] = s0; G[17] = s1; }
void func_08A59434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[5] + 0x1Cu); G[17] = G[6]; G[16] = G[2]; if (G[2] == 0u) { G[16] = word(rt, G[5] + 0x18u); G[4] = 0x08CAF934u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0xCu); } G[3] = word(rt, G[17]); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x40u); call_here(rt, ctx, G[2]); put(rt, G[16], G[2]); put(rt, G[16] + 4u, G[3]); } } G[16] = s0; G[17] = s1; }
void func_08A60E5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[17] = G[4] + 0x18u; call_here(rt, ctx, 0x08A77FF8u); G[5] = 0x08CF6ED8u; G[4] = frame.at(0u); G[16] = G[18] + 0x14u; call_here(rt, ctx, 0x08A61BC0u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08C1F510u); put(rt, G[18] + 0x18u, G[17]); put(rt, G[17] + 4u, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A6576C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0xBu; G[18] = G[7]; G[17] = G[6]; G[16] = G[4]; store8(G[4] + 4u, G[2]); G[2] = 0x08CD2A48u; G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[3] %= 0x100u; put(rt, G[4] + 4u, G[3]); G[4] += 8u; call_here(rt, ctx, 0x08A75D04u); G[5] = G[17]; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A6972Cu); G[4] = G[16] + 0x18u; G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A6972Cu); }
void func_08A81380(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CB8798u; G[3] = G[16] + 0x14u; G[5] = G[16] + 0x18u; put(rt, G[16], G[2]); G[4] = frame.at(0u); put(rt, G[3] + 0x10u, G[5]); put(rt, G[3] + 0xCu, G[5]); put(rt, G[3] + 0x14u, 0u); put(rt, G[3] + 4u, 0u); put(rt, G[3] + 8u, 0u); put(rt, G[16] + 0x14u, G[16]); call_here(rt, ctx, 0x08A812D4u); G[5] = frame.at(0u); G[4] = G[16] + 0x2Cu; call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16] + 0x30u; call_here(rt, ctx, 0x08A76AA0u); } G[16] = s0; }
void func_08ABAB9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x14u; G[17] = G[4]; G[4] = G[18]; G[16] = G[5]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0x10u); G[4] = G[18]; if (G[2] == 0u) { G[2] = 1u; store8(G[16] + 0x10u, G[2]); G[2] = word(rt, G[17] + 0x48u); if (G[2] == 0u) put(rt, G[17] + 0x44u, G[16]); else put(rt, G[2] + 4u, G[16]); put(rt, G[17] + 0x48u, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08B28BE8u); G[4] = G[18]; } } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
void func_08AC3030(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x53423031u; G[7] = G[4] + 0x15u; G[3] = 0xFFFFFFFFu; G[16] = G[4]; G[5] = 0u; put(rt, G[4], G[2]); G[2] = 1u; G[4] += 0x18u; store8(G[16] + 0x15u, 0u); G[6] = 0x80u; store8(G[16] + 0x14u, G[2]); put(rt, G[16] + 8u, G[3]); put(rt, G[16] + 4u, G[3]); put(rt, G[16] + 0xCu, 0u); put(rt, G[16] + 0x10u, 0u); store8(G[7] + 2u, 0u); store8(G[7] + 1u, 0u); call_here(rt, ctx, 0x08B36018u); G[4] = G[16] + 0x98u; G[5] = 0u; G[6] = 0x80u; } G[16] = s0; jump(ctx, 0x08B36018u); }
void func_08AC6590(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; G[16] = G[5]; if (G[5] != 0u) { call_here(rt, ctx, 0x08AC5014u); G[4] = 0x08CFFCCCu; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16]; call_here(rt, ctx, 0x08AC653Cu); G[4] = 0x08CFFCF4u; G[5] = G[16]; call_here(rt, ctx, 0x08B2B800u); G[4] = 0x08CFFCCCu; tail = true; } } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B3457Cu); }
void func_08AC793C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 8u; G[18] = G[4]; G[4] = G[16]; G[17] = G[5]; call_here(rt, ctx, 0x08B34888u); G[3] = word(rt, G[18] + 0x5A8u); G[6] = word(rt, G[18] + 0x5B4u); G[5] = G[3] + G[17]; G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[4] = G[16]; if (G[2] == 0u) { G[3] = word(rt, G[18] + 0x5B8u) + 1u; G[2] = word(rt, G[18] + 0x5B0u); G[2] = G[6] + G[2]; G[5] -= G[2]; put(rt, G[18] + 0x5B8u, G[3]); } put(rt, G[18] + 0x5A8u, G[5]); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
void func_08AC99F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x10u); G[19] = G[5]; G[18] = G[4]; G[16] = 0u; call_here(rt, ctx, 0x08AC99A4u); G[4] = 0x40u; if (G[2] == 0u) { call_here(rt, ctx, 0x08B62344u); G[4] = G[2]; G[16] = G[2]; call_here(rt, ctx, 0x08AD38E4u); G[4] = 0x08D00114u; put(rt, G[16] + 0x10u, G[18]); G[5] = G[16]; put(rt, G[16] + 0x14u, G[19]); call_here(rt, ctx, 0x08B1FBECu); } G[2] = G[16]; } G[16] = s0; G[18] = s2; G[19] = s3; }
void func_08AD3638(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; G[2] = word(rt, G[4] + 0x1Cu); put(rt, G[4] + 0x18u, 0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[2] = word(rt, G[16] + 0x20u); put(rt, G[16] + 0x1Cu, 0u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[2] = word(rt, G[16] + 0x24u); put(rt, G[16] + 0x20u, 0u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); put(rt, G[16] + 0x24u, 0u); } G[16] = s0; }
void func_08AD3970(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = word(rt, G[4] + 0x10u); G[19] = G[5]; bool found = false; if (G[18] != 0u) { G[16] = word(rt, G[4] + 0x14u); G[17] = 0u; G[4] = word(rt, G[16]); for (;;) { G[5] = G[19]; G[16] += 0x30u; call_here(rt, ctx, 0x08B35FD8u); if (G[2] == 0u) { found = true; break; } G[17] += 1u; if (G[17] == G[18]) break; G[4] = word(rt, G[16]); } } G[2] = found ? G[17] : 0xFFFFFFFFu; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08AD6854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[16] = (G[5] + 3u) >> 2 << 2; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[6])) * static_cast<std::int32_t>(G[16]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[18] = G[4]; G[17] = G[6]; G[19] = ctx.lo; call_here(rt, ctx, 0x08C3E138u); G[5] = G[17]; G[4] = G[18] + 0x1Cu; call_here(rt, ctx, 0x08B2AE10u); G[4] = G[19]; call_here(rt, ctx, 0x08B2B5E0u); G[5] = G[2]; G[4] = G[18]; G[6] = G[19]; G[7] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B2B760u); }
void func_08AD8294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = 0xFFFFFFFFu; G[19] = 2u; G[18] = G[4]; G[17] = 0u; G[16] = G[4]; do { G[3] = word(rt, G[18]); G[5] = G[17]; G[4] = G[18]; G[2] = word(rt, G[3] + 0x28u); G[17] += 1u; call_here(rt, ctx, G[2]); store8(G[16] + 8u, G[20]); G[16] += 0x10u; } while (G[17] != G[19]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08ADE2B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[3] = word(rt, 0x08D4067Cu); G[6] = 0u; G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] == 0u) G[6] = G[3]; G[7] = 0u; while (G[6] != 0u) { G[2] = load8(G[6] + 0x8Bu) % 4u / 2u * 2u; if (G[2] == 0u) { bool store = true; if (G[5] == 0u) { G[2] = sext(load8(G[6] + 0xE9u), 8u); if (static_cast<std::int32_t>(G[2]) > 0) store = false; } if (store) { put(rt, G[4], G[6]); G[7] += 1u; G[4] += 4u; } } G[3] = word(rt, G[6] + 4u); G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] != 0u) G[3] = 0u; G[6] = G[3]; } G[2] = G[7]; }
void func_08ADEACC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 index = ctx.gpr[4];
    if (index < 0x20u) {
        ctx.gpr[2] = word(rt, 0x08D40674u + (index << 2) + 0x234u);
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x2D4u, 0x08C9101Cu, index, ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
    }
    ctx.gpr[2] = 0u;
}
// 0x08AE1EE4 (a0 / a1 = two signed limits): both are clamped to [-0x1000, 0x1000] (the Allegrex signed min for the upper bound, -0x1000 when
// below the lower one) and compared with the words at 0x08D40674 + 0x2C and + 0x30: when either differs both are stored (+0x30 first, then +0x2C)
// and 0x08AE2088(0, the second limit) is called.
void func_08AE1EE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 state = 0x08D40674u;
    const s32 first = static_cast<s32>(ctx.gpr[4]), second = static_cast<s32>(ctx.gpr[5]);
    const u32 clamped_first = first < -0x1000 ? 0xFFFFF000u : static_cast<u32>(first < 0x1000 ? first : 0x1000);
    const u32 clamped_second = second < -0x1000 ? 0xFFFFF000u : static_cast<u32>(second < 0x1000 ? second : 0x1000);
    const u32 stored_first = word(rt, state + 0x2Cu), stored_second = word(rt, state + 0x30u);
    if (stored_first == clamped_first && stored_second == clamped_second) {
        // the asm leaves the stored second limit in v0 on this exit
        ctx.gpr[2] = stored_second;
        return;
    }
    put(rt, state + 0x30u, clamped_second);
    put(rt, state + 0x2Cu, clamped_first);
    call_set(rt, ctx, 0x08AE2088u, {0u, clamped_second});
}
// 0x08ADEACC: an index below 0x20 returns the word at 0x08D40674 + index*4 + 0x234; a larger one runs the assert
// 0x08AD83B8(0x08CDFB40's word, 0x08C90FE4, 0x2D4, 0x08C9101C) when 0x08CDFB3C's low bit is set and returns 0 either way.
void func_08AE3604(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[3] = word(rt, G[4] + 0x18u); G[4] = 0u; G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] == 0u) G[4] = G[3]; G[17] = G[5]; while (G[4] != 0u) { G[2] = word(rt, G[4] + 4u); G[5] = word(rt, G[4] + 8u); G[16] = 0u; G[3] = word(rt, G[2] + 8u); G[3] = static_cast<std::int32_t>(G[3]) < 0 ? 1u : 0u; if (G[3] == 0u) G[16] = G[2]; if (G[5] == G[17]) call_here(rt, ctx, 0x08AE34A8u); G[4] = G[16]; } } G[16] = s0; G[17] = s1; }
void func_08AE8684(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[16] = G[5]; G[5] = 0u; call_here(rt, ctx, 0x08AE655Cu); G[3] = 0xFFFFFFFFu; if (G[2] != 0u) { G[2] = word(rt, G[2] + 0x1Cu); G[3] = word(rt, G[2] + 8u); if (static_cast<std::int32_t>(G[3]) < 0) G[2] = 0u; bool found = false; if (G[2] != 0u) { G[4] = G[2]; for (;;) { G[2] = word(rt, G[4] + 8u); G[3] = 3u; if (G[2] == G[16]) { found = true; break; } G[3] = word(rt, G[4] + 4u); G[2] = word(rt, G[3] + 8u); G[2] = static_cast<std::int32_t>(G[2]) < 0 ? 1u : 0u; if (G[2] != 0u) G[3] = 0u; G[4] = G[3]; if (G[3] == 0u) break; } } if (!found) G[3] = 0u; } G[2] = G[3]; } G[16] = s0; }
void func_08AEE8C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[4] = G[5]; G[16] = G[5]; if (static_cast<std::int32_t>(G[5]) >= 0) { call_here(rt, ctx, 0x08C7A840u); G[9] = G[2]; if (static_cast<std::int32_t>(G[2]) < 0) { G[2] = 0x08CE0000u; G[3] = word(rt, 0x08CDFB3Cu) % 2u; G[5] = 0x08C91F50u; G[7] = 0x08C924F8u; G[8] = G[16]; G[6] = 0xC0Cu; if (G[3] != 0u) { G[4] = word(rt, 0x08CDFB40u); call_here(rt, ctx, 0x08AD83B8u); } } } } G[16] = s0; }
void func_08AEF9CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[6] = frame.at(4u); G[16] = G[5]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08AEF8E4u); ctx.fpr[0] = 0.0f; const bool ok = G[2] != 0u; G[2] = word(rt, frame.at(0u)); if (ok) { G[3] = word(rt, frame.at(4u)); G[2] <<= 5; G[2] += G[3]; G[2] <<= 2; G[2] += G[16]; G[3] = 0x08D40000u; G[2] <<= 1; G[3] = 0x08D41AD0u; G[2] += G[3]; G[2] = sext(load16(G[2] + 0xA4u), 16u); ctx.fpr[0] = std::bit_cast<float>(G[2]); G[2] = 0x08CB0000u; ctx.fpr[1] = static_cast<float>(static_cast<std::int32_t>(bits_of(ctx.fpr[0]))); ctx.fpr[0] = float_at(rt, 0x08CB615Cu); ctx.fpr[0] = ctx.fpr[1] * ctx.fpr[0]; } } G[16] = s0; }
void func_08AFAB80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4] + 0x2Cu; G[16] = G[4]; G[6] = word(rt, G[4] + 8u); G[5] = word(rt, G[4] + 4u); G[4] = G[17]; call_here(rt, ctx, 0x08B52CDCu); G[6] = word(rt, G[16] + 0x14u); G[7] = word(rt, G[16] + 0x18u); G[8] = word(rt, G[16] + 0x1Cu); G[5] = word(rt, G[16] + 0x10u); G[4] = G[17]; call_here(rt, ctx, 0x08B52CE4u); G[6] = word(rt, G[16] + 0xD4u); G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08B52CECu); G[2] = G[2] != 0u ? 1u : 0u; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B0A9F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x48u; G[16] = G[4]; G[4] = G[18]; G[17] = 0u; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 4u); G[5] = word(rt, G[16]); if (G[4] != G[5]) { do { G[2] = (G[4] << 2) + G[16]; G[3] = G[4] + 1u; G[4] = G[3] % 0x10u; G[17] = word(rt, G[2] + 8u); } while (G[4] != G[5]); } G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B0C290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[4] = 0x08D47454u; call_here(rt, ctx, 0x08B34D40u); G[4] = 0x08D47454u; G[2] = load8(G[17] + 0x30u); G[16] = 0u; if (G[2] != 0u) { G[16] = word(rt, G[17] + 0x28u); store8(G[17] + 0x30u, 0u); put(rt, G[17] + 0x28u, 0u); } call_here(rt, ctx, 0x08B34D80u); G[4] = G[16]; tail = G[16] != 0u; } G[16] = s0; G[17] = s1; if (tail) jump(ctx, 0x08B154C0u); }
// 64-bit difference: the (lo, hi) pair that 0x08B2E05C(0, 0) returns, minus the pair at self+0x28 / +0x2C. (0, 0) when that
// pair is zero, and then 0x08B2E05C is not called.
void func_08B1B000(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s2 = G[18];
    const u32 s3 = G[19];
    u32 diff_lo = 0u;
    u32 diff_hi = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        G[16] = self;
        call_here(rt, ctx, 0x08B344E0u);
        const u32 lo = word(rt, self + 0x28u);
        const u32 hi = word(rt, self + 0x2Cu);
        G[18] = lo;
        G[19] = hi;
        G[4] = self;
        call_here(rt, ctx, 0x08B3457Cu);
        G[4] = 0u;
        G[5] = 0u;
        if ((lo | hi) != 0u) {
            call_here(rt, ctx, 0x08B2E05Cu);
            const u32 value_lo = G[2];
            const u32 value_hi = G[3];
            diff_lo = value_lo - lo;
            const u32 borrow = value_lo < diff_lo ? 1u : 0u;
            diff_hi = value_hi - hi - borrow;
        }
        G[4] = diff_lo;
        G[5] = diff_hi;
    }
    G[2] = diff_lo;
    G[3] = diff_hi;
    G[16] = s0;
    G[18] = s2;
    G[19] = s3;
}
// Calls 0x08B1BE40(a1) and then 0x08B1C140(self, first result). A nonzero second result returns the first; a zero one
// tail-jumps to 0x08B1C158 with a0 = self and a1 = the original a1.
void func_08B1C1A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 s2 = G[18];
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        G[16] = self;
        G[17] = arg;
        G[4] = arg;
        call_here(rt, ctx, 0x08B1BE40u);
        const u32 first = G[2];
        G[18] = first;
        G[5] = first;
        G[4] = self;
        call_here(rt, ctx, 0x08B1C140u);
        G[4] = self;
        G[5] = arg;
        if (G[2] == 0u) {
            tail = true;
        } else {
            G[2] = first;
        }
    }
    G[16] = s0;
    G[17] = s1;
    G[18] = s2;
    if (tail) jump(ctx, 0x08B1C158u);
}
// Calls 0x08B1E048(word(self+0xC)). When that returns zero and the byte at 0x08D68AE0 is clear, calls slot 0xC of self's vtable.
// A nonzero result tail-jumps through slot 8 of self's vtable (a0 = self, a1 = that result); otherwise it returns v0
// (0x08D70000 when the byte is set).
void func_08B1E14C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        G[16] = self;
        G[4] = word(rt, self + 0xCu);
        call_here(rt, ctx, 0x08B1E048u);
        G[5] = G[2];
        bool go = G[2] != 0u;
        if (!go) {
            G[2] = 0x08D70000u;
            G[4] = self;
            G[3] = load8(0x08D68AE0u);
            if (G[3] == 0u) {
                G[2] = word(rt, word(rt, self) + 0xCu);
                call_here(rt, ctx, G[2]);
                G[5] = G[2];
                go = G[2] != 0u;
            }
        }
        if (go) {
            G[2] = word(rt, self);
            G[4] = self;
            target = word(rt, G[2] + 8u);
        }
    }
    G[16] = s0;
    if (target != 0u) jump(ctx, target);
}
// Builds a 0x30-byte frame record (0xE, 4, 0, 0, 0 and self+0x12A8) and calls 0x08B344E0(self+0x8FC, 4, frame). When the hook at
// self+0x14 is set it is called with (frame, word(self+0x18)). Then 0x08B3457C(self+0x8FC).
void func_08B2F690(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 self = ctx.gpr[4];
        const u32 mixer = self + 0x8FCu;
        G[16] = self;
        G[17] = mixer;
        put(rt, frame.at(0x14u), self + 0x12A8u);
        put(rt, frame.at(0u), 0xEu);
        put(rt, frame.at(0x10u), 4u);
        put(rt, frame.at(4u), 0u);
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
        G[4] = mixer;
        G[5] = 4u;
        call_here(rt, ctx, 0x08B344E0u);
        G[2] = word(rt, self + 0x14u);
        G[4] = frame.at(0u);
        if (G[2] != 0u) {
            G[5] = word(rt, self + 0x18u);
            call_here(rt, ctx, G[2]);
        }
        G[4] = mixer;
        call_here(rt, ctx, 0x08B3457Cu);
    }
    G[16] = s0;
    G[17] = s1;
}
// Sets the object at self to vtable 0x08CDA720, clears the word at 0x08D69160, then: 0x08B35214(self) gives the object;
// 0x08B344E0(object), 0x08B2F1B4(self+0x964C), 0x08B35238(0), 0x08B3457C(object) and 0x08B28DC4(self+0x8FC) run in order.
// Tail-jumps to 0x08B64654 with a0 = self.
void func_08B2FF8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        G[16] = self;
        put(rt, self, 0x08CDA720u);
        put(rt, 0x08D69160u, 0u);
        G[4] = self;
        call_here(rt, ctx, 0x08B35214u);
        const u32 object = G[2];
        G[17] = object;
        G[4] = object;
        call_here(rt, ctx, 0x08B344E0u);
        G[4] = self + 0x964Cu;
        call_here(rt, ctx, 0x08B2F1B4u);
        G[4] = 0u;
        call_here(rt, ctx, 0x08B35238u);
        G[4] = object;
        call_here(rt, ctx, 0x08B3457Cu);
        G[4] = self + 0x8FCu;
        call_here(rt, ctx, 0x08B28DC4u);
        G[4] = self;
    }
    G[16] = s0;
    G[17] = s1;
    jump(ctx, 0x08B64654u);
}
// Calls 0x08B3DF80(0x08CB563C, sp+0x24, 2, 0) after spilling a1..a3 and t0..t3 to the frame (the address sp+0x24 is also
// stored at sp+0). Then, when the pointer at 0x08D694F0 is set, calls it with (0x08CB563C, sp+0x24, 0).
void func_08B3A5E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    {
        GuestFrame frame(ctx, 0x40u);
        const u32 saved_a1 = frame.at(0x24u);
        put(rt, frame.at(0x24u), G[5]);
        put(rt, frame.at(0x28u), G[6]);
        put(rt, frame.at(0x2Cu), G[7]);
        put(rt, frame.at(0x30u), G[8]);
        put(rt, frame.at(0x34u), G[9]);
        put(rt, frame.at(0x38u), G[10]);
        put(rt, frame.at(0x3Cu), G[11]);
        put(rt, frame.at(0u), saved_a1);
        G[16] = 0x004B0000u;
        G[4] = 0x08CB563Cu;
        G[5] = saved_a1;
        G[6] = 2u;
        G[7] = 0u;
        call_here(rt, ctx, 0x08B3DF80u);
        G[2] = word(rt, 0x08D694F0u);
        G[4] = 0x08CB563Cu;
        G[6] = 0u;
        if (G[2] != 0u) {
            G[5] = word(rt, frame.at(0u));
            call_here(rt, ctx, G[2]);
        }
    }
    G[16] = s0;
}
// Resets the record at self: -1 at +8 and +0xC, zero at +0, +2, +0x10 (halfwords), +4 and +5 (bytes); calls 0x08B3F838(self+0x12);
// then zeroes the words at +0x28, +0x30..+0x44 and +0x48 / +0x4C. Returns 0.
void func_08B3E788(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        G[16] = self;
        put(rt, self + 0xCu, 0xFFFFFFFFu);
        put(rt, self + 8u, 0xFFFFFFFFu);
        store16(self, 0u);
        store16(self + 2u, 0u);
        store8(self + 4u, 0u);
        store8(self + 5u, 0u);
        store16(self + 0x10u, 0u);
        G[4] = self + 0x12u;
        call_here(rt, ctx, 0x08B3F838u);
        put(rt, self + 0x48u, 0u);
        put(rt, self + 0x4Cu, 0u);
        put(rt, self + 0x28u, 0u);
        for (u32 offset = 0x30u; offset <= 0x44u; offset += 4u) put(rt, self + offset, 0u);
        G[2] = 0u;
        G[3] = 0u;
    }
    G[16] = s0;
}
// Searches the table at self: entry i matches when the flag byte at self+0x20+i is set and the word at self+0x10+4i equals a1
// (entries are the count at self+0x24). The first match gives the word at self+4i read through once more (0 when that is 0);
// no match gives 0. Leaf: no frame, no calls.
void func_08B3EE18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    const u32 count = word(rt, self + 0x24u);
    G[2] = 0u;
    if (count == 0u) return;
    u32 flag_at = self;
    u32 entry_at = self;
    u32 index = 0u;
    for (;;) {
        const u32 flag = load8(flag_at + 0x20u);
        flag_at += 1u;
        if (flag != 0u && word(rt, entry_at + 0x10u) == wanted) {
            if (static_cast<s32>(index) >= 0) {
                const u32 pointer = word(rt, self + (index << 2));
                G[2] = pointer != 0u ? word(rt, pointer) : 0u;
                return;
            }
            G[2] = 0u;
            return;
        }
        index += 1u;
        entry_at += 4u;
        if (index == count) {
            G[2] = 0u;
            return;
        }
    }
}
// Calls vtable slot 0x94 of self. A result of -1 returns the byte at self+0xBA. Otherwise slot 0x94 is called again and its
// result must equal slot 0x90's result: returns 1 when they are equal, 0 when not.
void func_08B40238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        G[17] = self;
        G[4] = self;
        G[2] = word(rt, word(rt, self) + 0x94u);
        call_here(rt, ctx, G[2]);
        if (G[2] == 0xFFFFFFFFu) {
            G[2] = load8(self + 0xBAu);
        } else {
            G[4] = self;
            G[2] = word(rt, word(rt, self) + 0x94u);
            call_here(rt, ctx, G[2]);
            const u32 pass_value = G[2];
            G[16] = pass_value;
            G[4] = self;
            G[2] = word(rt, word(rt, self) + 0x90u);
            call_here(rt, ctx, G[2]);
            G[2] = (pass_value ^ G[2]) == 0u ? 1u : 0u;
        }
    }
    G[16] = s0;
    G[17] = s1;
}
// Scales f12 by a constant chosen by the mode at a0+0x10 (returns in f0): mode 2 multiplies by 0x3E61413B, mode 1 by 0x3E874251,
// modes 3 and 4 give 0x42C80000 / f12; any other mode returns f12. Leaf: no frame, no calls.
void func_08B48FA0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 mode = word(rt, ctx.gpr[4] + 0x10u);
    const float input = ctx.fpr[12];
    G[2] = 2u;
    G[4] = static_cast<s32>(mode) < 3 ? 1u : 0u;
    if (mode == 2u) {
        ctx.fpr[0] = input * std::bit_cast<float>(0x3E61413Bu);
        return;
    }
    ctx.fpr[0] = input;
    G[2] = static_cast<s32>(mode) < 5 ? 1u : 0u;
    if (G[4] != 0u) {
        G[2] = 1u;
        if (mode == 1u) ctx.fpr[0] = input * std::bit_cast<float>(0x3E874251u);
        return;
    }
    if (G[2] != 0u) ctx.fpr[0] = std::bit_cast<float>(0x42C80000u) / input;
}
// Entry item = self + (index << 6) + 0x900. Index 0xF returns self+0x8C0. Otherwise the item is returned, and when bit
// (index + 16) is set in the word at self+0xD1C that bit is cleared and 0x08B56E20(self, index) and 0x08B57F2C(item, result) run.
void func_08B56EC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 index = ctx.gpr[5];
        const u32 item = self + (index << 6) + 0x900u;
        const u32 bit = 1u << ((index + 0x10u) & 31u);
        G[16] = item;
        if (index == 0xFu) {
            result = self + 0x8C0u;
        } else {
            result = item;
            const u32 mask_word = word(rt, self + 0xD1Cu);
            if ((mask_word & bit) != 0u) {
                put(rt, self + 0xD1Cu, mask_word & ~bit);
                G[4] = self;
                G[5] = index;
                call_here(rt, ctx, 0x08B56E20u);
                G[5] = G[2];
                G[4] = item;
                call_here(rt, ctx, 0x08B57F2Cu);
            }
        }
        G[2] = result;
    }
    G[16] = s0;
}
// While the byte at self+0x204 is not 0xFF: 0x08B59BC0(self, &list, byte) then 0x08B59D6C(self, byte), with byte the list's
// next entry read again after each pass.
void func_08B59ED0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0xFFu; G[16] = load8(G[4] + 0x204u); G[17] = G[4]; if (G[16] != G[2]) { G[18] = G[4] + 0x204u; G[19] = 0xFFu; G[6] = G[16]; do { G[4] = G[17]; G[5] = G[18]; call_here(rt, ctx, 0x08B59BC0u); G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08B59D6Cu); G[16] = load8(G[17] + 0x204u); G[6] = G[16]; } while (G[16] != G[19]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Stores vtable 0x08CDC1B8 at self, calls 0x08B6534C(self, 0) and 0x08B653DC(self). The pointer at self+0x68 is released
// (0x08B61FC0 when non-null) and cleared unless it is self+0x24. Calls 0x08B5D34C(self+0x6C), then tail-jumps to
// 0x08B64654 with a0 = self.
void func_08B6553C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        G[17] = self;
        put(rt, self, 0x08CDC1B8u);
        G[5] = 0u;
        call_here(rt, ctx, 0x08B6534Cu);
        G[4] = self;
        call_here(rt, ctx, 0x08B653DCu);
        const u32 pointer = word(rt, self + 0x68u);
        G[4] = pointer;
        if (pointer != self + 0x24u) {
            if (pointer != 0u) call_here(rt, ctx, 0x08B61FC0u);
            put(rt, self + 0x68u, 0u);
        }
        G[4] = self + 0x6Cu;
        call_here(rt, ctx, 0x08B5D34Cu);
        G[4] = self;
    }
    G[16] = s0;
    G[17] = s1;
    jump(ctx, 0x08B64654u);
}
void func_08B78EC8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call_with_errno_pair(rt, ctx);
}
// Allocates a 0x10-byte block (0x08B62344) and passes it to 0x08B9FC30. Clears the words at self+0 and +4 and the byte at +8,
// clears the block's words at +0, +4, +8 and +0xC, calls 0x08B9D388(self, block, 0), sets the byte at self+8 to 1 and returns self.
void func_08B9FCD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        G[17] = self;
        G[4] = 0x10u;
        call_here(rt, ctx, 0x08B62344u);
        const u32 block = G[2];
        G[16] = block;
        G[4] = block;
        call_here(rt, ctx, 0x08B9FC30u);
        put(rt, block + 8u, 0u);
        put(rt, block + 4u, 0u);
        put(rt, block, 0u);
        put(rt, block + 0xCu, 0u);
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
        store8(self + 8u, 0u);
        G[5] = block;
        G[4] = self;
        G[6] = 0u;
        call_here(rt, ctx, 0x08B9D388u);
        store8(self + 8u, 1u);
        G[2] = self;
    }
    G[16] = s0;
    G[17] = s1;
}
// Copies `count` 0x28-byte records from a2 into the array at a0: each record gets word +4 and +8, floats +0xC..+0x1C, and then
// the vtable 0x08CCE6E0 at +0 and floats +0x20 and +0x24. A zero destination skips the copy but the pointer still advances by
// 0x28. v0 is 0x08CD0000 or the last word copied; v1 is the last word copied.
void func_08BE6C50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    u32 dest = ctx.gpr[4];
    u32 v0 = 0x08CD0000u;
    u32 v1 = ctx.gpr[3];
    u32 copied = 0u;
    while (copied != count) {
        copied += 1u;
        if (dest != 0u) {
            const float rec_0c = float_at(rt, source + 0xCu);
            const float rec_10 = float_at(rt, source + 0x10u);
            v0 = word(rt, source + 4u);
            v1 = word(rt, source + 8u);
            const float rec_14 = float_at(rt, source + 0x14u);
            const float rec_18 = float_at(rt, source + 0x18u);
            const float rec_1c = float_at(rt, source + 0x1Cu);
            put(rt, dest + 4u, v0);
            put(rt, dest + 8u, v1);
            put_float(rt, dest + 0xCu, rec_0c);
            put_float(rt, dest + 0x10u, rec_10);
            put_float(rt, dest + 0x14u, rec_14);
            put_float(rt, dest + 0x18u, rec_18);
            put_float(rt, dest + 0x1Cu, rec_1c);
            const float rec_20 = float_at(rt, source + 0x20u);
            const float rec_24 = float_at(rt, source + 0x24u);
            put(rt, dest, 0x08CCE6E0u);
            put_float(rt, dest + 0x20u, rec_20);
            put_float(rt, dest + 0x24u, rec_24);
            ctx.fpr[0] = rec_20;
            ctx.fpr[1] = rec_24;
            ctx.fpr[2] = rec_14;
            ctx.fpr[3] = rec_18;
            ctx.fpr[4] = rec_1c;
        }
        dest += 0x28u;
    }
    G[2] = v0;
    G[3] = v1;
    G[4] = dest;
}
// Calls slot 0xFC of the object whose pointer is word(a1) (the null pointer first goes to 0x08A5BB7C) and copies the four floats
// of the vector it returns to a0. Returns a0.
void func_08BE9114(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[16] = word(rt, G[5]); G[17] = G[4]; G[4] = 0x08CA2878u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xFCu); G[4] = G[16]; call_here(rt, ctx, G[2]); ctx.fpr[3] = float_at(rt, G[2] + 0xCu); ctx.fpr[0] = float_at(rt, G[2]); ctx.fpr[1] = float_at(rt, G[2] + 4u); ctx.fpr[2] = float_at(rt, G[2] + 8u); put_float(rt, G[17], ctx.fpr[0]); G[2] = G[17]; put_float(rt, G[17] + 4u, ctx.fpr[1]); put_float(rt, G[17] + 8u, ctx.fpr[2]); put_float(rt, G[17] + 0xCu, ctx.fpr[3]); } G[16] = s0; G[17] = s1; }
// Walks 0xC-byte records from a0 up to a1 and writes them to the array at a2. A nonzero destination gets 0x08A6972C(dst, src),
// then the word at src+4 is stored at dst+4 and 0x08A76ABC(dst+8, src+8) runs. Cursors advance by 0xC either way.
// Returns the next destination.
void func_08C2C46C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { do { G[4] = G[16]; G[5] = G[17]; if (G[16] != 0u) { call_here(rt, ctx, 0x08A6972Cu); G[2] = word(rt, G[17] + 4u); G[4] = G[16] + 8u; G[5] = G[17] + 8u; put(rt, G[16] + 4u, G[2]); call_here(rt, ctx, 0x08A76ABCu); } G[17] += 0xCu; G[16] += 0xCu; } while (G[18] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// Insertion step on the 16-bit index list that ends at a0 (scanning down from a0 - 2): while the key of the new index a1 is smaller
// than the key of the index read, that index moves one slot up; then a1 is stored in the gap. A key is the float at
// base + index*240 + 4*[a2] + 0x98, with base = word([a2+4]) and a1 sign-extended. Leaf: no frame, no calls.
void func_08C48FC4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { G[7] = word(rt, G[6]); G[5] = sext(G[5] % 0x10000u, 16u); G[11] = word(rt, G[6] + 4u); G[3] = G[5] << 4; G[2] = G[5] << 8; G[9] = G[4]; G[10] = G[2] - G[3]; G[7] <<= 2; G[8] = G[4] - 2u; for (;;) { G[6] = sext(load16(G[8]), 16u); G[3] = word(rt, G[11]); G[4] = G[6] << 4; G[2] = G[6] << 8; G[2] -= G[4]; G[2] = G[3] + G[2]; G[3] += G[10]; G[3] += G[7]; G[2] += G[7]; ctx.fpr[1] = float_at(rt, G[3] + 0x98u); ctx.fpr[0] = float_at(rt, G[2] + 0x98u); if (!(ctx.fpr[1] < ctx.fpr[0])) break; store16(G[9], G[6]); G[9] = G[8]; G[8] -= 2u; } store16(G[9], G[5]); }
// Fills the object at self from the descriptor table at 0x08CDB0E0: self+8 gets the word at table+0xC, self+0 the word at
// table+4, self+4 is cleared, self+0xC gets vtable 0x08CDB088, and two more words go to self+off+8 and self+off2 (their offsets
// are the words at the -0xC of those links). Then calls 0x08B6543C(self+0xC) and tail-jumps to 0x08B64654 with a0 = self.
void func_08C55490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDB0E0u; G[6] = word(rt, G[2] + 0xCu); G[8] = word(rt, G[2] + 4u); G[16] = G[4]; G[3] = word(rt, G[6] - 0xCu); G[5] = word(rt, G[8] - 0xCu); G[9] = word(rt, G[2] + 8u); G[7] = word(rt, G[2] + 0x10u); G[2] = 0x08CDB088u; G[3] = G[4] + G[3]; G[5] = G[4] + G[5]; put(rt, G[4] + 8u, G[6]); G[4] += 0xCu; put(rt, G[3] + 8u, G[7]); put(rt, G[16] + 4u, 0u); put(rt, G[16], G[8]); put(rt, G[5], G[9]); put(rt, G[16] + 0xCu, G[2]); call_here(rt, ctx, 0x08B6543Cu); G[4] = G[16]; } G[16] = s0; jump(ctx, 0x08B64654u); }
// Calls 0x08B78850(a1, 1, a2, word(self+0x20)) which returns n. Then stores the byte before a1+n at self+0x24 when n > 0, or -1
// when n <= 0. Returns n.
void func_08C6F458(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16];
    const u32 s1 = G[17];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = ctx.gpr[4];
        const u32 ptr = ctx.gpr[5];
        G[17] = self;
        G[16] = ptr;
        G[7] = word(rt, self + 0x20u);
        G[4] = ptr;
        G[5] = 1u;
        call_here(rt, ctx, 0x08B78850u);
        const u32 n = G[2];
        G[3] = n;
        G[16] = ptr + n;
        const u32 field = static_cast<s32>(n) > 0 ? static_cast<u32>(load8(G[16] - 1u)) : 0xFFFFFFFFu;
        put(rt, self + 0x24u, field);
        G[2] = n;
    }
    G[16] = s0;
    G[17] = s1;
}
void func_08C72C84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x30u); G[16] = G[4]; G[3] = word(rt, G[5]); G[2] = word(rt, G[3] + 0x10u); G[4] = frame.at(0u); call_here(rt, ctx, G[2]); G[2] = word(rt, frame.at(0u)); G[3] = word(rt, frame.at(4u)); G[4] = word(rt, frame.at(8u)); G[5] = word(rt, frame.at(0xCu)); G[6] = word(rt, frame.at(0x10u)); G[7] = word(rt, frame.at(0x14u)); G[8] = word(rt, frame.at(0x18u)); G[9] = word(rt, frame.at(0x1Cu)); put(rt, G[16], G[2]); G[2] = G[16]; put(rt, G[16] + 4u, G[3]); put(rt, G[16] + 8u, G[4]); put(rt, G[16] + 0xCu, G[5]); put(rt, G[16] + 0x10u, G[6]); put(rt, G[16] + 0x14u, G[7]); put(rt, G[16] + 0x18u, G[8]); put(rt, G[16] + 0x1Cu, G[9]); } G[16] = s0; }
void func_08C7A730(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CDC454u; G[16] = G[4]; G[3] = 0x08CDC468u; put(rt, G[4], G[2]); G[2] = 0x08CDC47Cu; put(rt, G[16] + 0xB0u, G[2]); G[4] += 0xCu; put(rt, G[16] + 8u, G[3]); call_here(rt, ctx, 0x08C786B4u); G[5] = 0x08CDC424u; G[4] = G[16]; call_here(rt, ctx, 0x08C553B0u); G[2] = 0x08CDB088u; put(rt, G[16] + 0xB0u, G[2]); G[4] = G[16] + 0xB0u; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B6543Cu); }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_194
} // namespace gt::game

#define HOT194(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_194::name, gt::ReturnKind::kind)
HOT194(0x08A40104u, func_08A40104, Word);
HOT194(0x08A6D494u, func_08A6D494, Word);
// HOT194(0x08B862D8u, func_08B862D8, Word);  // no comparable synthetic case yet
HOT194(0x08BE9A88u, func_08BE9A88, Word);
HOT194(0x08BEC208u, func_08BEC208, Word);
HOT194(0x08BEC2E0u, func_08BEC2E0, Word);
HOT194(0x08BEC3B8u, func_08BEC3B8, Word);
HOT194(0x08BEC490u, func_08BEC490, Word);
HOT194(0x08BEC568u, func_08BEC568, Word);
HOT194(0x08BEC640u, func_08BEC640, Word);
HOT194(0x08BEC718u, func_08BEC718, Word);
HOT194(0x08BEC7F0u, func_08BEC7F0, Word);
HOT194(0x08BED854u, func_08BED854, Word);
HOT194(0x08BED92Cu, func_08BED92C, Word);
HOT194(0x08BEF8CCu, func_08BEF8CC, Word);
HOT194(0x08BEF9A4u, func_08BEF9A4, Word);
HOT194(0x08BF3A74u, func_08BF3A74, Word);
HOT194(0x08BF5598u, func_08BF5598, Word);
HOT194(0x08BF5670u, func_08BF5670, Word);
HOT194(0x08BFD374u, func_08BFD374, Word);
HOT194(0x08C09498u, func_08C09498, Word);
HOT194(0x08C0CBE4u, func_08C0CBE4, Word);
HOT194(0x08C0CCBCu, func_08C0CCBC, Word);
HOT194(0x08C0CD94u, func_08C0CD94, Word);
HOT194(0x08C0F548u, func_08C0F548, Word);
HOT194(0x08C11BBCu, func_08C11BBC, Word);
HOT194(0x08C11C94u, func_08C11C94, Word);
HOT194(0x08C13D14u, func_08C13D14, Word);
HOT194(0x08C22CE4u, func_08C22CE4, Word);
HOT194(0x08B5B55Cu, func_08B5B55C, Word);
HOT194(0x08B5B5FCu, func_08B5B5FC, Word);
HOT194(0x08B5EA98u, func_08B5EA98, Word);
HOT194(0x08B5ECB8u, func_08B5ECB8, Word);
HOT194(0x08B5EEA0u, func_08B5EEA0, Word);
HOT194(0x08B5F060u, func_08B5F060, Word);
HOT194(0x08AA2420u, func_08AA2420, Word);
// HOT194(0x08AA2508u, func_08AA2508, Word);  // no comparable synthetic case yet
// HOT194(0x08AA257Cu, func_08AA257C, Word);  // no comparable synthetic case yet
// HOT194(0x08AA25F0u, func_08AA25F0, Word);  // no comparable synthetic case yet
// HOT194(0x08AA2664u, func_08AA2664, Word);  // no comparable synthetic case yet
// HOT194(0x08AA26D8u, func_08AA26D8, Word);  // no comparable synthetic case yet
HOT194(0x08A5FAECu, func_08A5FAEC, Word);
// HOT194(0x08A733ACu, func_08A733AC, Word);  // no comparable synthetic case yet
// HOT194(0x08A96120u, func_08A96120, Word);  // no comparable synthetic case yet
HOT194(0x08A97ACCu, func_08A97ACC, Word);
// HOT194(0x08AB028Cu, func_08AB028C, Word);  // no comparable synthetic case yet
// HOT194(0x08AB1A10u, func_08AB1A10, Word);  // no comparable synthetic case yet
HOT194(0x08B95E40u, func_08B95E40, Word);
HOT194(0x08BA4F74u, func_08BA4F74, Word);
HOT194(0x08C44884u, func_08C44884, Word);
HOT194(0x08C595BCu, func_08C595BC, Word);
HOT194(0x08C59630u, func_08C59630, Word);
HOT194(0x08BD6054u, func_08BD6054, Word);
HOT194(0x08BE06B0u, func_08BE06B0, Word);
// HOT194(0x08BD3008u, func_08BD3008, Word);  // no comparable synthetic case yet
// HOT194(0x08BD311Cu, func_08BD311C, Word);  // no comparable synthetic case yet
// HOT194(0x08ACB484u, func_08ACB484, Word);  // no comparable synthetic case yet
// HOT194(0x08ACC640u, func_08ACC640, Word);  // no comparable synthetic case yet
HOT194(0x08AC4E60u, func_08AC4E60, Word);
HOT194(0x08AC75F8u, func_08AC75F8, Word);
HOT194(0x08A34788u, func_08A34788, Word);
HOT194(0x08A3D0A4u, func_08A3D0A4, Word);
HOT194(0x08A2E660u, func_08A2E660, Word);
HOT194(0x08A2E6D4u, func_08A2E6D4, Word);
HOT194(0x08A2E328u, func_08A2E328, Word);
HOT194(0x08A2E39Cu, func_08A2E39C, Word);
HOT194(0x089C7128u, func_089C7128, Word);
HOT194(0x089C72A0u, func_089C72A0, Word);
HOT194(0x089A0A40u, func_089A0A40, Word);
HOT194(0x089A0AB4u, func_089A0AB4, Word);
HOT194(0x0880B2D8u, func_0880B2D8, Word);
HOT194(0x0880DDC0u, func_0880DDC0, Word);
HOT194(0x0882C234u, func_0882C234, Word);
HOT194(0x0885F77Cu, func_0885F77C, Word);
// HOT194(0x0886F268u, func_0886F268, Word);  // no comparable synthetic case yet
// HOT194(0x088741E4u, func_088741E4, Word);  // no comparable synthetic case yet
HOT194(0x088755E4u, func_088755E4, Word);
// HOT194(0x088757ECu, func_088757EC, Word);  // no comparable synthetic case yet
HOT194(0x0887C4C4u, func_0887C4C4, Word);
HOT194(0x0887CFC0u, func_0887CFC0, Word);
// HOT194(0x0887F9E0u, func_0887F9E0, Word);  // no comparable synthetic case yet
HOT194(0x0888195Cu, func_0888195C, Word);
HOT194(0x088920A0u, func_088920A0, Word);
HOT194(0x088A10B4u, func_088A10B4, Word);
// HOT194(0x088A24D0u, func_088A24D0, Word);  // no comparable synthetic case yet
HOT194(0x088C4B30u, func_088C4B30, Float);
HOT194(0x088D201Cu, func_088D201C, Word);
HOT194(0x088D45D8u, func_088D45D8, Word);
// HOT194(0x088ECF3Cu, func_088ECF3C, Word);  // no comparable synthetic case yet
// HOT194(0x088EF034u, func_088EF034, Word);  // no comparable synthetic case yet
HOT194(0x088EFC00u, func_088EFC00, Word);
HOT194(0x08926008u, func_08926008, Word);
// HOT194(0x08927278u, func_08927278, Word);  // no comparable synthetic case yet
HOT194(0x0892C8DCu, func_0892C8DC, Word);
HOT194(0x08930A28u, func_08930A28, Word);
HOT194(0x08944304u, func_08944304, Word);
HOT194(0x089B5BD8u, func_089B5BD8, Word);
HOT194(0x089B5CD4u, func_089B5CD4, Word);
HOT194(0x089BBB3Cu, func_089BBB3C, Word);
HOT194(0x089BEC50u, func_089BEC50, Word);
// HOT194(0x089C12F4u, func_089C12F4, Word);  // no comparable synthetic case yet
// HOT194(0x089D8474u, func_089D8474, Word);  // no comparable synthetic case yet
// HOT194(0x089DA370u, func_089DA370, Word);  // no comparable synthetic case yet
HOT194(0x08A20858u, func_08A20858, Word);
HOT194(0x08A23F64u, func_08A23F64, Word);
HOT194(0x08A580A4u, func_08A580A4, Word);
HOT194(0x08A59434u, func_08A59434, Word);
// HOT194(0x08A60E5Cu, func_08A60E5C, Word);  // no comparable synthetic case yet
// HOT194(0x08A6576Cu, func_08A6576C, Word);  // no comparable synthetic case yet
HOT194(0x08A81380u, func_08A81380, Word);
// HOT194(0x08ABAB9Cu, func_08ABAB9C, Word);  // no comparable synthetic case yet
HOT194(0x08AC3030u, func_08AC3030, Word);
HOT194(0x08AC6590u, func_08AC6590, Word);
HOT194(0x08AC793Cu, func_08AC793C, Word);
HOT194(0x08AC99F4u, func_08AC99F4, Word);
HOT194(0x08AD3638u, func_08AD3638, Word);
HOT194(0x08AD3970u, func_08AD3970, Word);
// HOT194(0x08AD6854u, func_08AD6854, Word);  // no comparable synthetic case yet
HOT194(0x08AD8294u, func_08AD8294, Word);
HOT194(0x08ADE2B4u, func_08ADE2B4, Word);
HOT194(0x08ADEACCu, func_08ADEACC, Word);
HOT194(0x08AE1EE4u, func_08AE1EE4, Word);
HOT194(0x08AE3604u, func_08AE3604, Word);
HOT194(0x08AE8684u, func_08AE8684, Word);
HOT194(0x08AEE8C0u, func_08AEE8C0, Word);
HOT194(0x08AEF9CCu, func_08AEF9CC, Float);
HOT194(0x08AFAB80u, func_08AFAB80, Word);
// HOT194(0x08B0A9F4u, func_08B0A9F4, Word);  // no comparable synthetic case yet
HOT194(0x08B0C290u, func_08B0C290, Word);
HOT194(0x08B1B000u, func_08B1B000, DoubleWord);
HOT194(0x08B1C1A4u, func_08B1C1A4, Word);
HOT194(0x08B1E14Cu, func_08B1E14C, Word);
HOT194(0x08B2F690u, func_08B2F690, Word);
HOT194(0x08B2FF8Cu, func_08B2FF8C, Word);
HOT194(0x08B3A5E8u, func_08B3A5E8, Word);
HOT194(0x08B3E788u, func_08B3E788, Word);
HOT194(0x08B3EE18u, func_08B3EE18, Word);
HOT194(0x08B40238u, func_08B40238, Word);
HOT194(0x08B48FA0u, func_08B48FA0, Float);
HOT194(0x08B56EC0u, func_08B56EC0, Word);
HOT194(0x08B59ED0u, func_08B59ED0, Word);
HOT194(0x08B6553Cu, func_08B6553C, Word);
HOT194(0x08B78EC8u, func_08B78EC8, Word);
HOT194(0x08B9FCD0u, func_08B9FCD0, Word);
HOT194(0x08BE6C50u, func_08BE6C50, Word);
HOT194(0x08BE9114u, func_08BE9114, Word);
// HOT194(0x08C2C46Cu, func_08C2C46C, Word);  // no comparable synthetic case yet
// HOT194(0x08C48FC4u, func_08C48FC4, Word);  // no comparable synthetic case yet
HOT194(0x08C55490u, func_08C55490, Word);
HOT194(0x08C6F458u, func_08C6F458, Word);
HOT194(0x08C72C84u, func_08C72C84, Word);
// HOT194(0x08C7A730u, func_08C7A730, Word);  // no comparable synthetic case yet
