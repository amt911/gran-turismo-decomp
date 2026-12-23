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

// Shared body of the string-holder releases below. Stores the vtable at self, then reads the shared string at self+offset: its header is
// characters - 0xC, and the empty string (0x08D74FD0) is never released. Otherwise 0x08B60804(characters - 4, -1) drops the reference,
// and when its result is <= 0 it frees the header through 0x08B8542C(header, &slot), where slot is frame offset 0. Last, `finish`(self).
void release_shared_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, u32 vtable, u32 offset, u32 finish) {
    const u32 self = ctx.gpr[4];
    const u32 characters = word(rt, self + offset);
    const u32 header = characters - 0xCu;
    put(rt, self, vtable);
    if (header != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_set(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call_set(rt, ctx, finish, {self});
}
// 0x08A40104: stores the vtable 0x08CD12A0, releases the shared string at +0x108, then calls 0x08A780B0(self).
void func_08A40104(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CD12A0u, 0x108u, 0x08A780B0u);
}
// 0x08A6D494: stores the vtable 0x08CB7328, releases the shared string at +0x14, then calls 0x08A780B0(self).
void func_08A6D494(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CB7328u, 0x14u, 0x08A780B0u);
}
// 0x08B862D8: stores the vtable 0x08CB7218, releases the shared string at +0x14, then calls 0x08A780B0(self).
void func_08B862D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[3] = 0x08CB7218u; G[16] = G[4]; G[5] = 0xFFFFFFFFu; G[2] = word(rt, G[4] + 0x14u); G[4] = G[2] - 4u; G[17] = G[2] - 0xCu; G[2] = 0x08D74FD0u; put(rt, G[16], G[3]); if (G[17] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08A780B0u); } G[16] = s0; G[17] = s1; }
// 0x08BE9A88: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BE9A88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BEC208: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BEC208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BEC2E0: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BEC2E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BEC3B8: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BEC3B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BEC490: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BEC490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BEC568: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BEC568(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BEC640: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BEC640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BEC718: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BEC718(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BEC7F0: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BEC7F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BED854: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BED854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BED92C: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BED92C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BEF8CC: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BEF8CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BEF9A4: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BEF9A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BF3A74: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BF3A74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BF5598: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BF5598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BF5670: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BF5670(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08BFD374: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08BFD374(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08C09498: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08C09498(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08C0CBE4: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08C0CBE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08C0CCBC: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08C0CCBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08C0CD94: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08C0CD94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08C0F548: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08C0F548(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08C11BBC: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08C11BBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08C11C94: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08C11C94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08C13D14: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
void func_08C13D14(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CCD990u, 0x4u, 0x08B64654u);
}
// 0x08C22CE4: stores the vtable 0x08CD3150, releases the shared string at +0x14, then calls 0x08A780B0(self).
void func_08C22CE4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    release_shared_string(rt, ctx, frame, 0x08CD3150u, 0x14u, 0x08A780B0u);
}
// The destructor shape of a holder of a shared string: self gets the vtable; the string's characters pointer (at `characters_offset`)
// has its header 0xC below it. The header is released by 0x08B60804(characters - 4, -1) unless it is the `empty` one; when that returns
// <= 0, `destroy` runs on the header (a1 = the frame slot `scratch`). Then `base` runs on self.
void destroy_shared_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 scratch, u32 vtable, u32 characters_offset,
                           u32 empty, u32 destroy, u32 base) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    put(rt, self, vtable);
    const u32 characters = word(rt, self + characters_offset);
    const u32 header = characters - 0xCu;
    ctx.gpr[17] = header;
    if (header != empty) {
        const u32 count = call_set(rt, ctx, 0x08B60804u, {characters - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call_set(rt, ctx, destroy, {header, scratch});
    }
    call_set(rt, ctx, base, {self});
}
// The value of a virtual call on the handle that `pointer` names: a null handle first runs 0x08A5BB7C with `fallback`. a0 = the handle,
// a1 is left as it is; the result is the callee's v0.
u32 virtual_of_handle(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 pointer, u32 fallback, u32 slot) {
    const u32 handle = word(rt, pointer);
    ctx.gpr[16] = handle;
    if (handle == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {fallback});
    const u32 method = word(rt, word(rt, handle) + slot);
    return call_set(rt, ctx, method, {handle});
}
// The shape of the handle functions: the value of the handle's virtual `slot` goes to `store` (a0 = the stack temporary, a1 = the value);
// then 0x08A76ABC(self, temporary) takes it, 0x08A5B9EC destroys the temporary, and v0 = self.
void apply_handle_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 temporary, u32 pointer, u32 fallback, u32 slot,
                        u32 store) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[17] = self;
    const u32 value = virtual_of_handle(rt, ctx, pointer, fallback, slot);
    call_set(rt, ctx, store, {temporary, value});
    call_set(rt, ctx, 0x08A76ABCu, {self, temporary});
    call_set(rt, ctx, 0x08A5B9ECu, {temporary});
    ctx.gpr[2] = self;
}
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
// 0x08B5F060: destructor of a shared-string holder (vtable 0x08CDAEE0, string at +4): releases the string unless it is the empty one, then 0x08B640F4 on self (the empty one 0x08D77498; a count <= 0 goes to 0x08C74884).
void func_08B5F060(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    destroy_shared_string(rt, ctx, frame.at(0x0u), 0x08CDAEE0u, 0x4u, 0x08D77498u, 0x08C74884u, 0x08B640F4u);
}
// 0x08AA2420: the handle at *a1 (null: 0x08A5BB7C with 0x08CB2B50) gives a value through its virtual +0x4C; 0x08A5FA8C stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08AA2420(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AA2508: the handle at *a1 (null: 0x08A5BB7C with 0x08CB2B50) gives a value through its virtual +0x48; 0x08AB022C stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08AA2508(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB022Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AA257C: the handle at *a1 (null: 0x08A5BB7C with 0x08CB2B50) gives a value through its virtual +0x38; 0x08A7334C stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08AA257C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A7334Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AA25F0: the handle at *a1 (null: 0x08A5BB7C with 0x08CB2B50) gives a value through its virtual +0x44; 0x08AB19B0 stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08AA25F0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB19B0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AA2664: the handle at *a1 (null: 0x08A5BB7C with 0x08CB2B50) gives a value through its virtual +0x34; 0x08A960C0 stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08AA2664(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A960C0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AA26D8: the handle at *a1 (null: 0x08A5BB7C with 0x08CB2B50) gives a value through its virtual +0x30; 0x08A97A6C stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08AA26D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2B50u; G[16] = word(rt, G[5]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08A5FAEC: the handle at *a2 (null: 0x08A5BB7C with 0x08CB00F8) gives a value through its virtual +0x4C; 0x08A5FA8C stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08A5FAEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB00F8u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x4Cu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5FA8Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08A733AC: the handle at *a2 (null: 0x08A5BB7C with 0x08CB0BA8) gives a value through its virtual +0x38; 0x08A7334C stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08A733AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB0BA8u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x38u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A7334Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08A96120: the handle at *a2 (null: 0x08A5BB7C with 0x08CB21E8) gives a value through its virtual +0x34; 0x08A960C0 stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08A96120(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB21E8u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x34u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A960C0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08A97ACC: the handle at *a2 (null: 0x08A5BB7C with 0x08CB2298) gives a value through its virtual +0x30; 0x08A97A6C stores it in a stack temporary, 0x08A76ABC takes it, 0x08A5B9EC destroys it. Returns self.
void func_08A97ACC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB2298u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x30u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A97A6Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AB028C (a0 = self, a2 = slot holding an object): a null object is reported through 0x08A5BB7C (string 0x08CB3A78) first;
// the object's vtable slot +0x48 gives a value for 0x08AB022C, then the frame word goes to 0x08A76ABC and 0x08A5B9EC; v0 = self.
void func_08AB028C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB3A78u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x48u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB022Cu); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08AB1A10 (a0 = self, a2 = slot holding an object): as 0x08AB028C, but the object's vtable slot +0x44 gives the value for 0x08AB19B0;
// a null object is reported through 0x08A5BB7C (string 0x08CB3AF0); v0 = self.
void func_08AB1A10(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[17] = G[4]; G[4] = 0x08CB3AF0u; G[16] = word(rt, G[6]); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0x44u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08AB19B0u); G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08B95E40: once-only setup of the static object at 0x08D752A8 (vtable 0x08CBF670, name 0x08D752B4). When the guard byte at 0x08D750F0 is 0
// and 0x08B6441C on the guard says the object is new, its fields are set, its first word cleared and 0x08B64494 called; v0 = object.
void func_08B95E40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 guard = 0x08D750F0u;
    const u32 object = 0x08D752A8u;
    ctx.gpr[3] = signed_byte(rt, guard);
    ctx.gpr[4] = guard;
    if (ctx.gpr[3] == 0u) {
        call_here(rt, ctx, 0x08B6441Cu);
        ctx.gpr[4] = guard;
        if (ctx.gpr[2] != 0u) {
            put(rt, object + 8u, 0x08CBF670u);
            put(rt, object + 4u, 0x08D752B4u);
            put(rt, object, 0u);
            ctx.gpr[2] = object;
            ctx.gpr[3] = 0x08CBF670u;
            ctx.gpr[5] = 0x08D752B4u;
            call_here(rt, ctx, 0x08B64494u);
        }
    }
    ctx.gpr[2] = object;
}
// 0x08BA4F74: as 0x08B95E40 for the static object at 0x08D7524C (guard 0x08D74FF0, vtable 0x08CBF5C0, name 0x08D75258); v0 = object.
void func_08BA4F74(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 guard = 0x08D74FF0u;
    const u32 object = 0x08D7524Cu;
    ctx.gpr[3] = signed_byte(rt, guard);
    ctx.gpr[4] = guard;
    if (ctx.gpr[3] == 0u) {
        call_here(rt, ctx, 0x08B6441Cu);
        ctx.gpr[4] = guard;
        if (ctx.gpr[2] != 0u) {
            put(rt, object + 8u, 0x08CBF5C0u);
            put(rt, object + 4u, 0x08D75258u);
            put(rt, object, 0u);
            ctx.gpr[2] = object;
            ctx.gpr[3] = 0x08CBF5C0u;
            ctx.gpr[5] = 0x08D75258u;
            call_here(rt, ctx, 0x08B64494u);
        }
    }
    ctx.gpr[2] = object;
}
// 0x08C44884: as 0x08B95E40 for the static object at 0x08D7728C (guard 0x08D74FC0, vtable 0x08CD7988, name 0x08D77298); v0 = object.
void func_08C44884(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 guard = 0x08D74FC0u;
    const u32 object = 0x08D7728Cu;
    ctx.gpr[3] = signed_byte(rt, guard);
    ctx.gpr[4] = guard;
    if (ctx.gpr[3] == 0u) {
        call_here(rt, ctx, 0x08B6441Cu);
        ctx.gpr[4] = guard;
        if (ctx.gpr[2] != 0u) {
            put(rt, object + 8u, 0x08CD7988u);
            put(rt, object + 4u, 0x08D77298u);
            put(rt, object, 0u);
            ctx.gpr[2] = object;
            ctx.gpr[3] = 0x08CD7988u;
            ctx.gpr[5] = 0x08D77298u;
            call_here(rt, ctx, 0x08B64494u);
        }
    }
    ctx.gpr[2] = object;
}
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
// 0x08BD6054 (a0 = self): stores the vtable 0x08CC55F8, then calls a function with a0 = self+8 + (flags >> 1), flags = the word at +0x10:
// the function is the word at +0xC when flags is even, and when flags is odd the word at (the table entry at that address) + word(+0xC). Then the
// vtable 0x08CC52E0 is stored and returned in v0 as the callee left it.
void func_08BD6054(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC55F8u; G[16] = G[4]; G[3] = word(rt, G[4] + 0x10u); put(rt, G[16], G[2]); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[3] %= 2u; G[2] = word(rt, G[16] + 8u); if (G[3] != 0u) { G[4] = G[2] + G[5]; G[2] = word(rt, G[4]); G[3] = word(rt, G[16] + 0xCu); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[4] = G[2] + G[5]; G[2] = word(rt, G[16] + 0xCu); } call_here(rt, ctx, G[2]); G[2] = 0x08CC52E0u; put(rt, G[16], G[2]); } G[16] = s0; }
// func_08BD6054 with other constants:
void func_08BBD5F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC52D0u; G[16] = G[4]; G[3] = word(rt, G[4] + 0x10u); put(rt, G[16], G[2]); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[3] %= 2u; G[2] = word(rt, G[16] + 8u); if (G[3] != 0u) { G[4] = G[2] + G[5]; G[2] = word(rt, G[4]); G[3] = word(rt, G[16] + 0xCu); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[4] = G[2] + G[5]; G[2] = word(rt, G[16] + 0xCu); } call_here(rt, ctx, G[2]); G[2] = 0x08CC52E0u; put(rt, G[16], G[2]); } G[16] = s0; }
void func_08BCF86C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CC53F8u; G[16] = G[4]; G[3] = word(rt, G[4] + 0x10u); put(rt, G[16], G[2]); G[5] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[3] %= 2u; G[2] = word(rt, G[16] + 8u); if (G[3] != 0u) { G[4] = G[2] + G[5]; G[2] = word(rt, G[4]); G[3] = word(rt, G[16] + 0xCu); G[2] += G[3]; G[2] = word(rt, G[2]); } else { G[4] = G[2] + G[5]; G[2] = word(rt, G[16] + 0xCu); } call_here(rt, ctx, G[2]); G[2] = 0x08CC52E0u; put(rt, G[16], G[2]); } G[16] = s0; }
// 0x08BE06B0 (a0 = self): as 0x08BD6054 with the vtable 0x08CC68C0 stored first; the call and the final vtable 0x08CC52E0 are the same.
void func_08BE06B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 flags = word(rt, self + 0x10u);
    ctx.gpr[2] = 0x08CC68C0u;
    put(rt, self, ctx.gpr[2]);
    const u32 index = sra(flags, 1u);
    const u32 base = word(rt, self + 8u);
    ctx.gpr[5] = index;
    ctx.gpr[3] = flags & 1u;
    ctx.gpr[4] = base + index;
    u32 target = word(rt, self + 0xCu);
    if ((flags & 1u) != 0u) {
        const u32 entry = word(rt, base + index);
        ctx.gpr[3] = word(rt, self + 0xCu);
        u32 target = word(rt, entry + ctx.gpr[3]);
    }
    ctx.gpr[2] = target;
    call_here(rt, ctx, target);
    ctx.gpr[2] = 0x08CC52E0u;
    put(rt, self, ctx.gpr[2]);
}
// 0x08BD3008 (a0 = self, a1 = key, a2 = out): 0x08AF8904 on word(self+4); then 0x08BD2DC4(key, the signed byte at self+0x24, ...) whose result is
// a3; tail-calls 0x08AFA170(word(link), out, link, result), link = word(self+4).
void func_08BD3008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[5]; G[5] = 0u; G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[4] = word(rt, G[2]); call_here(rt, ctx, 0x08AF8904u); G[17] = word(rt, G[16] + 4u); G[5] = sext(load8(G[16] + 0x24u), 8u); G[4] = G[18]; G[16] = word(rt, G[17]); call_here(rt, ctx, 0x08BD2DC4u); G[7] = G[2]; G[4] = G[16]; G[5] = G[19]; G[6] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08AFA170u); }
// 0x08BD311C: as 0x08BD3008, with the signed byte at self+0x14 instead of +0x24.
void func_08BD311C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[6]; G[18] = G[5]; G[5] = 0u; G[16] = G[4]; G[2] = word(rt, G[4] + 4u); G[4] = word(rt, G[2]); call_here(rt, ctx, 0x08AF8904u); G[17] = word(rt, G[16] + 4u); G[5] = sext(load8(G[16] + 0x14u), 8u); G[4] = G[18]; G[16] = word(rt, G[17]); call_here(rt, ctx, 0x08BD2DC4u); G[7] = G[2]; G[4] = G[16]; G[5] = G[19]; G[6] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08AFA170u); }
// 0x08ACB484 (a0 = self): 0x08B34888 on the member at self+0x60; while the byte at self+0x8D is set, 0x08B34B2C on that member; then the
// vtable slot +0x20 on self; then 0x08B34B24 on the member. v0 = the word at self+0x90.
void func_08ACB484(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x60u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0x8Du); while (G[2] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B34B2Cu); G[2] = load8(G[16] + 0x8Du); } G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x20u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[16] = word(rt, G[16] + 0x90u); G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// 0x08ACC640: the same steps as 0x08ACB484 (0x08B34888, 0x08B34B2C while the byte at self+0x8D is set, the vtable slot +0x20, 0x08B34B24).
// v0 = the word at self+0x90.
void func_08ACC640(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 0x60u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0x8Du); while (G[2] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08B34B2Cu); G[2] = load8(G[16] + 0x8Du); } G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0x20u); G[4] = G[16]; call_here(rt, ctx, G[3]); G[16] = word(rt, G[16] + 0x90u); G[4] = G[17]; call_here(rt, ctx, 0x08B34B24u); G[2] = G[16]; } G[16] = s0; G[17] = s1; }
// 0x08AC4E60 (a0 = self, f12 = limit): 0x08B344E0 on self+8; then +0x25A0 = 0, +0x25A8 = 1 / limit when 1/64 < limit (else 64.0), +0x25AC = 0.
// Tail-calls 0x08B3457C. f20 carries the limit through the call and is given back as it was.
void func_08AC4E60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float entry_f20 = ctx.fpr[20];
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0x10u), bits_of(entry_f20));
        const u32 self = ctx.gpr[4];
        const float limit = ctx.fpr[12];
        ctx.fpr[20] = limit;
        ctx.gpr[4] = self + 8u;
        call_here(rt, ctx, 0x08B344E0u);
        // Allegrex `c.lt.s`: 1/64 < limit (false for NaN); the scale is 1/limit then, else 64.0.
        const bool large = std::bit_cast<float>(0x3C800000u) < limit;
        const float scale = large ? std::bit_cast<float>(0x3F800000u) / limit : std::bit_cast<float>(0x42800000u);
        put(rt, self + 0x25A0u, 0u);
        put_float(rt, self + 0x25A8u, scale);
        put(rt, self + 0x25ACu, 0u);
        ctx.gpr[4] = self + 8u;
    }
    ctx.fpr[20] = entry_f20;
    jump(ctx, 0x08B3457Cu);
}
// 0x08AC75F8 (a0 = self, f12 = limit): 0x08B34888 on self+8; then +0x558 = 0, +0x55C = 1 / limit when 1/64 < limit (else 64.0), +0x560 = 0.
// Tail-calls 0x08B34B24. f20 carries the limit through the call and is given back as it was.
void func_08AC75F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float entry_f20 = ctx.fpr[20];
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, frame.at(0x10u), bits_of(entry_f20));
        const u32 self = ctx.gpr[4];
        const float limit = ctx.fpr[12];
        ctx.fpr[20] = limit;
        ctx.gpr[4] = self + 8u;
        call_here(rt, ctx, 0x08B34888u);
        // Allegrex `c.lt.s`: 1/64 < limit (false for NaN); the scale is 1/limit then, else 64.0.
        const bool large = std::bit_cast<float>(0x3C800000u) < limit;
        const float scale = large ? std::bit_cast<float>(0x3F800000u) / limit : std::bit_cast<float>(0x42800000u);
        put(rt, self + 0x558u, 0u);
        put_float(rt, self + 0x55Cu, scale);
        put(rt, self + 0x560u, 0u);
        ctx.gpr[4] = self + 8u;
    }
    ctx.fpr[20] = entry_f20;
    jump(ctx, 0x08B34B24u);
}
// 0x08A34788 (a0 = self): a 0x24-byte object (0x08A5BC20) goes to 0x08A342CC, its address is stored at sp+0 and 0x08A76AB4 builds the
// slot at sp+4 from it. When self is not the slot, 0x08A5BAD8(self, word(sp+4)) runs; finally 0x08A5B9EC(slot).
void func_08A34788(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(4u);
    ctx.gpr[5] = 4u;
    ctx.gpr[4] = 0x24u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08A342CCu);
    put(rt, frame.at(0u), object);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A76AB4u);
    ctx.gpr[4] = self;
    if (self != slot) {
        ctx.gpr[5] = word(rt, frame.at(4u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A3D0A4 (a0 = self): as 0x08A34788 with a 0x40-byte object (0x08A5BC20) passed to 0x08A3CB7C.
void func_08A3D0A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 slot = frame.at(4u);
    ctx.gpr[5] = 4u;
    ctx.gpr[4] = 0x40u;
    call_here(rt, ctx, 0x08A5BC20u);
    const u32 object = ctx.gpr[2];
    ctx.gpr[4] = object;
    call_here(rt, ctx, 0x08A3CB7Cu);
    put(rt, frame.at(0u), object);
    ctx.gpr[4] = slot;
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08A76AB4u);
    ctx.gpr[4] = self;
    if (self != slot) {
        ctx.gpr[5] = word(rt, frame.at(4u));
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = slot;
    call_here(rt, ctx, 0x08A5B9ECu);
}
// 0x08A2E660 (a2 = count, a3 = key): when count > 0, 0x08A449B8(scratch, key) and 0x08B0980C(word(0x08CF6648)) give an owner; the item in the
// scratch slot (0x08A5BB7C with string 0x08CAC380 when null) gives a value for 0x08B08D30(owner, ...), then 0x08A5B9EC(scratch).
void func_08A2E660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    ctx.gpr[4] = scratch;
    ctx.gpr[5] = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_here(rt, ctx, 0x08A449B8u);
        ctx.gpr[4] = word(rt, 0x08CF6648u);
        call_here(rt, ctx, 0x08B0980Cu);
        const u32 item = word(rt, scratch);
        const u32 owner = ctx.gpr[2];
        ctx.gpr[4] = 0x08CAC380u;
        if (item == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[5] = word(rt, item + 0x14u);
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x08B08D30u);
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A2E6D4: as 0x08A2E660, with 0x08B089BC instead of 0x08B08D30.
void func_08A2E6D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 scratch = frame.at(0u);
    ctx.gpr[4] = scratch;
    ctx.gpr[5] = ctx.gpr[7];
    if (static_cast<s32>(ctx.gpr[6]) > 0) {
        call_here(rt, ctx, 0x08A449B8u);
        ctx.gpr[4] = word(rt, 0x08CF6648u);
        call_here(rt, ctx, 0x08B0980Cu);
        const u32 item = word(rt, scratch);
        const u32 owner = ctx.gpr[2];
        ctx.gpr[4] = 0x08CAC380u;
        if (item == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
        ctx.gpr[5] = word(rt, item + 0x14u);
        ctx.gpr[4] = owner;
        call_here(rt, ctx, 0x08B089BCu);
        ctx.gpr[4] = scratch;
        call_here(rt, ctx, 0x08A5B9ECu);
    }
}
// 0x08A2E328 (a2 = mode, a3 points at an object): when mode == 1 the object (0x08A5BB7C with string 0x08CAC378 when null) gets its method
// +0x3C called, and its result is the second argument; then the tail call 0x08B093C8(word(0x08CF6648), second, ...). v0 = 1 unless the call ran.
void func_08A2E328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 1u;
    ctx.gpr[5] = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (ctx.gpr[6] == 1u) {
            const u32 object = word(rt, ctx.gpr[7]);
            ctx.gpr[4] = 0x08CAC378u;
            if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[3] = word(rt, object);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
            ctx.gpr[4] = object;
            call_here(rt, ctx, ctx.gpr[2]);
            ctx.gpr[5] = ctx.gpr[2];
        }
        ctx.gpr[4] = word(rt, 0x08CF6648u);
    }
    jump(ctx, 0x08B093C8u);
}
// 0x08A2E39C: as 0x08A2E328, with the tail call 0x08B0A79C.
void func_08A2E39C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.gpr[2] = 1u;
    ctx.gpr[5] = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (ctx.gpr[6] == 1u) {
            const u32 object = word(rt, ctx.gpr[7]);
            ctx.gpr[4] = 0x08CAC378u;
            if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            ctx.gpr[3] = word(rt, object);
            ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x3Cu);
            ctx.gpr[4] = object;
            call_here(rt, ctx, ctx.gpr[2]);
            ctx.gpr[5] = ctx.gpr[2];
        }
        ctx.gpr[4] = word(rt, 0x08CF6648u);
    }
    jump(ctx, 0x08B0A79Cu);
}
// 0x089C7128 (a0 = self, a1 = key): member = word(self+0x2C). When it is set, 0x08C00C10(member) gives r; direct = r != word(self+0x2C)+4
// and the result is r+0x14 then. Otherwise 0x08C00B08(self+0x14, key) gives r and the result is r+0x14 when word(self+0x18) != r, else 0. v0 = result.
void func_089C7128(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[2] = word(rt, G[4] + 0x2Cu); G[4] = G[2]; bool direct = false; if (G[2] != 0u) { call_here(rt, ctx, 0x08C00C10u); G[3] = word(rt, G[16] + 0x2Cu) + 4u; G[4] = G[2] + 0x14u; direct = G[2] != G[3]; } if (!direct) { G[4] = G[16] + 0x14u; G[5] = G[17]; call_here(rt, ctx, 0x08C00B08u); G[3] = (G[16] + 0x18u) ^ G[2]; G[4] = 0u; G[2] += 0x14u; if (G[3] != 0u) G[4] = G[2]; } G[2] = G[4]; } G[16] = s0; G[17] = s1; }
// 0x089C72A0 (a0 = owner, a1 = key): when the pointer at +0x2C is set, 0x08C00C10(key) selects a node and a result other
// than that node's +4 base comes back as +0x14; otherwise 0x08C00C10(owner+0x14, key) searches the inline container and
// its result +0x14 is the answer, or 0 when the result is the +0x18 slot.
void func_089C72A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 owner = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 node = word(rt, owner + 0x2Cu);
    if (node != 0u) {
        const u32 found = call_set(rt, ctx, 0x08C00C10u, {node, key});
        if (found != word(rt, owner + 0x2Cu) + 4u) {
            ctx.gpr[2] = found + 0x14u;
            return;
        }
    }
    const u32 found = call_set(rt, ctx, 0x08C00C10u, {owner + 0x14u, key});
    ctx.gpr[2] = found == owner + 0x18u ? 0u : found + 0x14u;
}
// 0x089A0A40 (a0 = container, f12 = value): while a counter is below the virtual count at vtable+0x1C8, writes the value at
// container+0xA8 + counter*0x28 + 0x20 and moves one entry further.
void func_089A0A40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}, {52u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const float value = ctx.fpr[12];
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const u32 count = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x1C8u), {self});
        const u32 more = static_cast<s32>(index) < static_cast<s32>(count) ? 1u : 0u;
        ++index;
        if (more == 0u) break;
        put_float(rt, word(rt, self + 0xA8u) + offset + 0x20u, value);
        offset += 0x28u;
    }
    ctx.gpr[2] = 0u;  // the comparison that ends the loop leaves v0 = 0, which is what the original returns
}
// 0x089A0AB4: the same walk as 0x089A0A40, writing the value at +0x24 of each entry instead of +0x20.
void func_089A0AB4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}, {52u, 0x10u}});
    const u32 self = ctx.gpr[4];
    const float value = ctx.fpr[12];
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const u32 count = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x1C8u), {self});
        const u32 more = static_cast<s32>(index) < static_cast<s32>(count) ? 1u : 0u;
        ++index;
        if (more == 0u) break;
        put_float(rt, word(rt, self + 0xA8u) + offset + 0x24u, value);
        offset += 0x28u;
    }
    ctx.gpr[2] = 0u;  // the comparison that ends the loop leaves v0 = 0, which is what the original returns
}
// 0x0880B2D8 (a2 = count, a3 = argument of the second call): with a positive count, 0x0880AD24 fills the stack slot, the
// pointer it leaves there (0x08A5BB7C when null) hands its +0xE8 word with a2 and a3 to 0x0880B184, and 0x08A5B9EC clears
// the slot.
void func_0880B2D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 count = ctx.gpr[6];
    const u32 second = ctx.gpr[7];
    if (static_cast<s32>(count) <= 0) return;
    call_set(rt, ctx, 0x0880AD24u, {frame.at(0u), ctx.gpr[5]});
    const u32 holder = word(rt, frame.at(0u));
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98334u});
    call_set(rt, ctx, 0x0880B184u, {word(rt, holder + 0xE8u), count, second});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}
// 0x0880DDC0 (a0 = 1, a1 = 0xFFFF): for that pair of arguments the graphics-library initialiser 0x08A92114 runs with
// 0x08CE29D4, 0x08C986A4, 0xF0, 0x0880DB54, 0x0880FBF4 and 0x0880DB78 and the four words at 0x08CE29F0 are cleared; v0
// ends as 1, 0xFFFF or 0x08CE29F0, whichever test the original left it at.
void func_0880DDC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    u32 result = 1u;
    if (ctx.gpr[4] == 1u) {
        const u32 second = ctx.gpr[5];
        result = 0xFFFFu;
        if (second == 0xFFFFu) {
            call_set(rt, ctx, 0x08A92114u,
                     {0x08CE29D4u, 0x08C986A4u, 0xF0u, 0x0880DB54u, 0x0880FBF4u, 0x0880DB78u});
            const u32 block = 0x08CE29F0u;
            put(rt, block + 0xCu, 0u);
            put(rt, block, 0u);
            put(rt, block + 4u, 0u);
            put(rt, block + 8u, 0u);
            result = block;
        }
    }
    ctx.gpr[2] = result;
}
// 0x0882C234 (a0 = object): stores the vtable at +0, clears +0x14, releases the shared pointer at +0x1C (its vtable's
// first entry, given the word at +0x18) and clears both, calls 0x08A2A4B0, then tail-calls 0x08A5BC54(object, 0x20, 4).
void func_0882C234(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, self, 0x08CBBBC0u);
        put(rt, self + 0x14u, 0u);
        const u32 holder_slot = self + 0x18u;
        const u32 holder = word(rt, holder_slot + 4u);
        if (holder != 0u) {
            const u32 vtable = word(rt, holder);
            call_indirect(rt, ctx, word(rt, vtable), {holder, word(rt, holder_slot)});
            put(rt, holder_slot + 4u, 0u);
            put(rt, holder_slot, 0u);
        }
        call_set(rt, ctx, 0x08A2A4B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x20u, 4u});
}
// 0x0885F77C (a0 = table, a1 = index): 1 when the entry at table + index*0x50 + 0x4120 is unused (its +0x18 byte clear),
// otherwise up to two signed child indices are followed through the +0x4138 byte of each child entry and an unused child
// again answers 1; 0 when both children are in use.
void func_0885F77C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 entry = base + (index << 4) + (index << 6) + 0x4120u;  // index * 0x50, as the original's two shifts
    if (load8(entry + 0x18u) == 0u) {
        ctx.gpr[2] = 1u;
        return;
    }
    u32 cursor = entry;
    u32 child = signed_byte(rt, entry + 4u);
    for (u32 i = 0u; i < 2u; ++i) {
        ++cursor;
        const u32 node = base + (child << 4) + (child << 6);
        if (static_cast<s32>(child) != -1 && load8(node + 0x4138u) == 0u) {
            ctx.gpr[2] = 1u;
            return;
        }
        child = signed_byte(rt, cursor + 4u);
    }
    ctx.gpr[2] = 0u;
}
// 0x0886F268 (a0 = object): stores the vtable at +0, calls 0x0886AA0C(object, 5) and 0x0886AA0C(object, 2), releases the
// shared pointer at +0x74 (its vtable's first entry, given the word at +0x70) and clears both, then tail-calls
// 0x0886A858(object).
void func_0886F268(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBF7D8u; G[5] = 5u; G[16] = G[4]; G[17] = G[16] + 0x70u; put(rt, G[4], G[2]); call_here(rt, ctx, 0x0886AA0Cu); G[4] = G[16]; G[5] = 2u; call_here(rt, ctx, 0x0886AA0Cu); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0x70u); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0x70u, 0u); } G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x0886A858u); }
// 0x088741E4 (a0 = object): stores 0x08CBFA98 at +0, calls 0x088740A8(word +0xC), releases the shared pointer at +0x10
// (its vtable's first entry, given the word at +0xC) and clears both, stores 0x08CBF428 at +0 and tail-calls
// 0x08B64654(object).
void func_088741E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = 0x08CBFA98u; G[16] = G[4]; G[17] = G[16] + 0xCu; G[4] = word(rt, G[4] + 0xCu); put(rt, G[16], G[2]); call_here(rt, ctx, 0x088740A8u); G[3] = word(rt, G[17] + 4u); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3]); G[5] = word(rt, G[16] + 0xCu); call_here(rt, ctx, G[2]); put(rt, G[17] + 4u, 0u); put(rt, G[16] + 0xCu, 0u); } G[2] = 0x08CBF428u; put(rt, G[16], G[2]); G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B64654u); }
// 0x088755E4 (a1 = out, a2 = argument, a3 = count): for each of the count entries, 0x08AB856C(a2) feeds 0x08B77BF4, whose
// pair goes to 0x08B71EC8, and the f0 it leaves is stored at out[i].
void func_088755E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 argument = ctx.gpr[6];
    const u32 count = ctx.gpr[7];
    if (static_cast<s32>(count) <= 0) return;
    u32 out = ctx.gpr[5];
    u32 index = 0u;
    do {
        const u32 value = call_set(rt, ctx, 0x08AB856Cu, {argument});
        const u32 pair = call_set(rt, ctx, 0x08B77BF4u, {value});
        call_set(rt, ctx, 0x08B71EC8u, {pair, ctx.gpr[3]});
        ++index;
        put_float(rt, out, ctx.fpr[0]);
        out += 4u;
    } while (count != index);
}
// 0x088757EC (a0, a1): 0x088756F0(a0, 0, a1) gives a value that 0x0886A950 compares with 0x08C9FF94 and 0x08C9FF90; when
// both match, 0x0886AB7C(value, 0x08C9FF90) is tail-called, otherwise the function just returns.
void func_088757EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[6] = G[5]; G[5] = 0u; call_here(rt, ctx, 0x088756F0u); G[5] = 0x08C9FF94u; G[16] = G[2]; G[4] = G[2]; if (G[2] != 0u) { call_here(rt, ctx, 0x0886A950u); G[5] = 0x08C9FF90u; G[4] = G[16]; if (G[2] == 0u) { call_here(rt, ctx, 0x0886A950u); G[4] = G[16]; tail = G[2] == 0u; } } } G[16] = s0; if (tail) jump(ctx, 0x0886AB7Cu); }
// 0x0887C4C4 (a0 = owner, a1 = object, a2 = argument): the object's virtual +0x28 runs with the argument and, when it
// reports 0, 0x0887C2F8(owner+4, object, argument) is tail-called.
void func_0887C4C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 object = ctx.gpr[5];
    const u32 argument = ctx.gpr[6];
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
        const u32 vtable = word(rt, object);
        const u32 mismatch = call_indirect(rt, ctx, word(rt, vtable + 0x28u), {object, argument});
        ctx.gpr[5] = object;
        ctx.gpr[6] = argument;
        if (mismatch == 0u) {
            ctx.gpr[4] = word(rt, owner + 4u);
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x0887C2F8u);
}
// 0x0887CFC0 (a0 = holder): 0x0887CDA4 fills a 0x3FC-byte stack record and it is copied to the pointer at holder+8, sixteen
// bytes per pass plus the final three words.
void func_0887CFC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x410u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x400u}, {31u, 0x404u}});
    u32 out = word(rt, ctx.gpr[4] + 8u);
    call_set(rt, ctx, 0x0887CDA4u, {frame.at(0u)});
    u32 in = frame.at(0u);
    const u32 end = frame.at(0x3F0u);
    do {
        const u32 w0 = word(rt, in);
        const u32 w1 = word(rt, in + 4u);
        const u32 w2 = word(rt, in + 8u);
        const u32 w3 = word(rt, in + 0xCu);
        in += 0x10u;
        put(rt, out, w0);
        put(rt, out + 4u, w1);
        put(rt, out + 8u, w2);
        put(rt, out + 0xCu, w3);
        out += 0x10u;
    } while (in != end);
    put(rt, out + 8u, word(rt, in + 8u));
    put(rt, out, word(rt, in));
    put(rt, out + 4u, word(rt, in + 4u));
}
// 0x0887F9E0 (a0 = object, f12 = value): 0x0887C5A4(object+0x64) runs first, then 0x0886F82C(word(+0x74)+0x14),
// 0x08885B50(word(+0x74)+4) and 0x0886F86C(word(+0x74)+0x50) each get the value in f12, and 0x0887C5A4(object+0x64) is
// tail-called with whatever f12 the last callee left.
void func_0887F9E0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[17] = G[4] + 0x64u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x0887C5A4u); ctx.fpr[12] = ctx.fpr[20]; G[4] = word(rt, G[16] + 0x74u) + 0x14u; call_here(rt, ctx, 0x0886F82Cu); G[4] = word(rt, G[16] + 0x74u); ctx.fpr[12] = ctx.fpr[20]; G[4] += 4u; call_here(rt, ctx, 0x08885B50u); G[4] = word(rt, G[16] + 0x74u); ctx.fpr[12] = ctx.fpr[20]; G[4] += 0x50u; call_here(rt, ctx, 0x0886F86Cu); G[4] = G[17]; } G[16] = s0; G[17] = s1; ctx.fpr[20] = f20; jump(ctx, 0x0887C5A4u); }
// 0x0888195C (a0 = needle): walks the 8-byte table at 0x08C898D0 (key at +8k, value at +4+8k), calling 0x08B7B8C4(needle)
// with each key; the matching entry's value comes back, or -1 when the table has none.
void func_0888195C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 needle = ctx.gpr[4];
    u32 key = word(rt, 0x08C898D0u);
    u32 pair = 0x08C898D8u;
    while (key != 0u) {
        if (call_set(rt, ctx, 0x08B7B8C4u, {needle, key}) == 0u) {
            ctx.gpr[2] = word(rt, pair - 4u);
            return;
        }
        key = word(rt, pair);
        pair += 8u;
    }
    ctx.gpr[2] = 0xFFFFFFFFu;
}
// 0x088920A0 (a0 = object): when 0x08891290(object) reports 0 nothing else happens and v0 = 0; otherwise the word at
// object + word(+0x74)*4 + 0x44 goes through 0x08890788 and 0x08890554 and into 0x0888F548, whose result's +0xC word
// comes back byte-swapped.
void func_088920A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = ctx.gpr[4];
    u32 result = 0u;
    if (call_set(rt, ctx, 0x08891290u, {self}) != 0u) {
        const u32 first = (word(rt, self + 0x74u) << 2) + self;
        call_set(rt, ctx, 0x08890788u, {word(rt, first + 0x44u)});
        const u32 second = (word(rt, self + 0x74u) << 2) + self;
        call_set(rt, ctx, 0x08890554u, {word(rt, second + 0x44u)});
        const u32 third = (word(rt, self + 0x74u) << 2) + self;
        const u32 object = call_set(rt, ctx, 0x0888F548u, {word(rt, third + 0x44u)});
        result = __builtin_bswap32(word(rt, object + 0xCu));
    }
    ctx.gpr[2] = result;
}
// 0x088A10B4 (a0 = object, a1 = count, a2 = array): 0x08B083E4(object) initialises the base, the vtable goes at +0, the
// array and the count at +0x3C and +0x38, and each of the count 0x7C-byte entries gets the object at its +4 word.
void func_088A10B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 array = ctx.gpr[6];
    call_here(rt, ctx, 0x08B083E4u);
    put(rt, self, 0x08CC27D0u);
    put(rt, self + 0x3Cu, array);
    put(rt, self + 0x38u, static_cast<u32>(count));
    u32 last_entry = 0x08CC27D0u;
    u32 offset = 0u;
    u32 index = 0u;
    if (count > 0) {
        do {
            last_entry = word(rt, self + 0x3Cu) + offset;
            ++index;
            put(rt, last_entry + 4u, self);
            offset += 0x7Cu;
        } while (index != static_cast<u32>(count));
        ctx.gpr[3] = offset;
        ctx.gpr[4] = index;
    }
    ctx.gpr[2] = last_entry;
}
// 0x088A24D0 (a0 = object, a1 = first, a2 = second): both indices are checked through 0x088A2364, then the byte table at
// object+0xC is written at the two indices, skipping either one that is -1.
void func_088A24D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[6]; G[18] = G[5]; call_here(rt, ctx, 0x088A2364u); G[4] = G[17]; G[5] = G[16]; call_here(rt, ctx, 0x088A2364u); G[3] = 0xFFFFFFFFu; if (G[18] != G[3]) { G[2] = word(rt, G[17] + 0xCu) + G[18]; store8(G[2], G[16]); } if (G[16] != G[3]) { G[2] = word(rt, G[17] + 0xCu) + G[16]; store8(G[2], G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088C4B30 (a1 = value read as unsigned): 0x088C4AE0(...) gives a fraction that is subtracted from 1, and the product of
// that, the value converted to float (the original's fold-and-double sequence for a negative word) and -0.01 is returned
// plus 1.
void func_088C4B30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 value = ctx.gpr[5];
    call_set(rt, ctx, 0x088C4AE0u, {ctx.gpr[4]});
    const float scale = 1.0f - ctx.fpr[0];
    float converted = static_cast<float>(static_cast<s32>(value));
    if (static_cast<s32>(value) < 0) {
        const u32 folded = (value >> 1) | (value & 1u);
        converted = 2.0f * static_cast<float>(static_cast<s32>(folded));
    }
    ctx.fpr[0] = (scale * converted) * -0.01f + 1.0f;
    ctx.gpr[2] = value >> 1u;
}
// 0x088D201C (a0 = object): the word at +4 counts hundredths of a second; /100 and then /60 split it into minutes and a
// remainder, and v0 returns minutes*1000 + (remainder*1000)/60.
void func_088D201C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 hundredths_of_second = word(rt, ctx.gpr[4] + 4u);
    const u32 hundredths = static_cast<u32>((static_cast<std::uint64_t>(hundredths_of_second) * 0x51EB851Fu) >> 32) >> 4;
    const u32 minutes = static_cast<u32>((static_cast<std::uint64_t>(hundredths) * 0x88888889u) >> 32) >> 5;
    const u32 remainder = hundredths - minutes * 60u;
    const u32 remainder_ms =
        static_cast<u32>((static_cast<std::uint64_t>(remainder * 1000u) * 0x88888889u) >> 32) >> 5;
    ctx.gpr[2] = minutes * 1000u + remainder_ms;
}
void func_088D45D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = ctx.gpr[4];
    ctx.gpr[16] = self;
    const s32 pick = static_cast<s32>(sext(load8(self + 0x79u), 8u));
    if (pick >= 3) store8(self + 0x79u, 0u);
    const u32 index = pick < 3 ? static_cast<u32>(pick) : 0u;
    ctx.gpr[4] = self + index * 40u;
    call_here(rt, ctx, 0x08B09298u);
    const s32 count = static_cast<s32>(sext(load8(self + 0x78u), 8u));
    const u32 next79 = load8(self + 0x79u) + 1u;
    store8(self + 0x79u, next79);
    const bool below = count < 3;
    if (below) store8(self + 0x78u, static_cast<u32>(count + 1));
    ctx.gpr[2] = next79;
    ctx.gpr[3] = below ? 1u : 0u;
    ctx.gpr[4] = static_cast<u32>(count + 1);
}
// 0x088D45D8: the two small counters of the object at a0: the signed byte +0x78 counts up to 3 and the unsigned byte +0x79 picks
// the 40-byte entry for the call (0x08B09298); +0x79 restarts at 0 once it has reached 3 (signed test), then both advance.
// 0x088ECF3C: the object at a0 (self) and the sub-object at self + 0x1C8: calls 0x08B344E0 on the sub-object; when the byte at
// (a1 + self) + 0x210 is set, calls the function at slot +0x74 of self's vtable (with self and a1) and clears the byte; then
// tail-calls 0x08B3457C on the sub-object.
void func_088ECF3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4] + 0x1C8u; G[17] = G[4]; G[4] = G[19]; G[18] = G[5] + G[17]; G[16] = G[5]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[17]; G[2] = load8(G[18] + 0x210u); G[5] = G[16]; if (G[2] != 0u) { G[2] = word(rt, G[17]); G[3] = word(rt, G[2] + 0x74u); call_here(rt, ctx, G[3]); store8(G[18] + 0x210u, 0u); } G[4] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B3457Cu); }
// 0x088EF034: the object at a0 (self) with the sub-object at self + 8: calls 0x08B344E0 on the sub-object; releases the word at +4
// (0x08B61FC0) when set and clears it; then, from the word at +0 (an object), calls the function at its vtable slot +4 with that
// object when it is set; then calls 0x08B3457C on the sub-object and tail-calls 0x08B28DC4 on it.
void func_088EF034(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4] + 8u; G[16] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[2] = word(rt, G[16] + 4u); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08B61FC0u); G[2] = word(rt, G[16]); put(rt, G[16] + 4u, 0u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[4] = G[17]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[17]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B28DC4u); }
// 0x088EFC00: bit a1 of the word at +0xE8 of the object at a0. The flag is the signed byte at (word(self + 0xD4) + a1). For a1 < 31
// the bit 1 << (a1 & 31) is set when the flag is nonzero and cleared otherwise; for a1 >= 31 bit 31 is set when the flag is nonzero
// and nothing is stored otherwise. v0 is the word stored (or, without a store, the byte's address); v1 is the address and 0x80000000.
void func_088EFC00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 address = word(rt, self + 0xD4u) + index;
    const bool flag = sext(load8(address), 8u) != 0u;
    if (static_cast<s32>(index) < 0x1F) {
        const u32 mask = 1u << (index & 31u);
        const u32 bits = word(rt, self + 0xE8u);
        const u32 value = flag ? (bits | mask) : (bits & ~mask);
        ctx.gpr[2] = value;
        ctx.gpr[3] = address;
        put(rt, self + 0xE8u, value);
        return;
    }
    ctx.gpr[2] = address;
    ctx.gpr[3] = 0x80000000u;
    if (flag) {
        const u32 value = word(rt, self + 0xE8u) | 0x80000000u;
        ctx.gpr[2] = value;
        put(rt, self + 0xE8u, value);
    }
}
// 0x08926008: resets the object at a0: the bytes at +0xB0 / +0xB1 and the words at +0xB4 / +0xB8 are cleared, then 0x08B4E648 runs
// on each of the four 0x40-byte entries from +0xC0 in turn; finally the byte at +0xBC is set to 1, the word at +0x1C0 to 0, and v0 = 1.
void func_08926008(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        ctx.gpr[17] = self;
        ctx.gpr[19] = 4u;
        store8(self + 0xB0u, 0u);
        store8(self + 0xB1u, 0u);
        put(rt, self + 0xB4u, 0u);
        put(rt, self + 0xB8u, 0u);
        u32 entry = self + 0xC0u;
        for (u32 i = 0; i < 4u; ++i) {
            ctx.gpr[16] = entry;
            ctx.gpr[18] = i;
            ctx.gpr[4] = entry;
            call_here(rt, ctx, 0x08B4E648u);
            entry += 0x40u;
        }
        ctx.gpr[16] = entry;
        ctx.gpr[18] = 4u;
    }
    store8(self + 0xBCu, 1u);
    put(rt, self + 0x1C0u, 0u);
    ctx.gpr[2] = 1u;
}
// 0x08927278: calls slot +0x10 of the vtable of each of the 13 objects at self + 0x1F70 + 4k (k = 0..12), in order; then stores -1
// at +0x1FB0 and the word at +0x1F70 (read again after the calls) at +0x1FA4. v0 = -1 on exit.
void func_08927278(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[18] = 0xDu; G[17] = 0u; G[16] = G[4]; G[4] = word(rt, G[16] + 0x1F70u); for (;;) { G[17] += 1u; G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + 0x10u); G[16] += 4u; call_here(rt, ctx, G[2]); if (G[17] == G[18]) break; G[4] = word(rt, G[16] + 0x1F70u); } G[3] = word(rt, G[19] + 0x1F70u); G[2] = 0xFFFFFFFFu; put(rt, G[19] + 0x1FB0u, G[2]); put(rt, G[19] + 0x1FA4u, G[3]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x0892C8DC: walks 0x72 entries of the table at 0x08C8AB10 (eight bytes each; the word at +0 is passed as a0, self as a1) and calls
// 0x08B35FD8 on each: returns the index of the first entry whose call returns 0, or -1 when every call returns nonzero.
void func_0892C8DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
        ctx.gpr[18] = self;
        ctx.gpr[19] = 0x72u;
        u32 index = 0u;
        u32 entry = 0x08C8AB10u;
        for (;;) {
            ctx.gpr[4] = word(rt, entry);
            ctx.gpr[5] = self;
            entry += 8u;
            call_here(rt, ctx, 0x08B35FD8u);
            if (ctx.gpr[2] == 0u) {
                ctx.gpr[2] = index;
                break;
            }
            ++index;
            if (index == 0x72u) {
                ctx.gpr[2] = 0xFFFFFFFFu;
                break;
            }
        }
    }
}
// 0x08930A28: calls 0x089363FC on a0, then 0x08936544 with (its result, a0, 0x27, a3 = a frame of three words). When that call
// returns nonzero, the three words are stored at a2 (+0 = first, +4 = second, +8 = third). v0 = 1 when stored, 0 otherwise.
void func_08930A28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[6];
    u32 stored = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
        ctx.gpr[16] = self;
        ctx.gpr[18] = out;
        call_here(rt, ctx, 0x089363FCu);
        ctx.gpr[4] = ctx.gpr[2];
        ctx.gpr[5] = self;
        ctx.gpr[6] = 0x27u;
        ctx.gpr[7] = frame.at(0u);
        call_here(rt, ctx, 0x08936544u);
        if (ctx.gpr[2] != 0u) {
            const u32 first = word(rt, frame.at(0u));
            const u32 second = word(rt, frame.at(4u));
            const u32 third = word(rt, frame.at(8u));
            stored = 1u;
            ctx.gpr[4] = second;
            ctx.gpr[3] = third;
            put(rt, out + 8u, third);
            put(rt, out + 0u, first);
            put(rt, out + 4u, second);
        }
    }
    ctx.gpr[2] = stored;
}
// 0x08944304: fills ten floats at 0x08CF2AB0 (a leaf, no frame). For i = 5, 10, ..., 50 the index is (i - 5) / 5 (the signed
// multiply-high by 0x66666667, then the arithmetic shift and the sign fix-up), the value (float)i * 0.01f while i < 50 and 1.0f after.
void func_08944304(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr u32 table = 0x08CF2AB0u;
    const float step = std::bit_cast<float>(0x3C23D70Au);
    u32 i = 5u;
    do {
        const u32 d = i - 5u;
        const s32 signed_d = static_cast<s32>(d);
        const std::int64_t product = static_cast<std::int64_t>(signed_d) * static_cast<std::int32_t>(0x66666667u);
        const u32 hi = static_cast<u32>(static_cast<std::uint64_t>(product) >> 32);
        const u32 sign = static_cast<u32>(signed_d >> 31);
        const float as_float = static_cast<float>(static_cast<s32>(i));
        const bool below = static_cast<s32>(i) < 0x32;
        const float value = below ? as_float * step : 1.0f;
        const u32 index = static_cast<u32>(static_cast<s32>(hi) >> 1) - sign;
        const u32 address = table + (index << 2);
        put_float(rt, address, value);
        ctx.gpr[2] = sign;
        ctx.gpr[3] = address;
        ctx.fpr[0] = value;
        ctx.fpr[1] = as_float;
        ctx.gpr[4] = below ? 1u : 0u;
        i += 5u;
        ctx.gpr[5] = i;
    } while (i != 0x37u);
}
// 0x089B5BD8: walks the object chain from self's word at +0x124 (then its +0xF4 word, then 0x08968A38 on each object while it returns
// nonzero). The first object whose word at +0xE0 lacks bit 0x1000 gives its index: the index is returned when it reaches a1, or -1
// when the chain ends first. v0 = the index.
void func_089B5BD8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 limit = ctx.gpr[5];
    s32 index = -1;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[17] = limit;
        const u32 head = word(rt, self + 0x124u);
        if (head != 0u) {
            u32 object = word(rt, head + 0xF4u);
            if (object != 0u) {
                index = 0;
                for (;;) {
                    if ((word(rt, object + 0xE0u) & 0x1000u) == 0u) {
                        ctx.gpr[3] = index < static_cast<s32>(limit) ? 1u : 0u;
                        if (index >= static_cast<s32>(limit)) break;
                        ++index;
                    }
                    ctx.gpr[4] = object;
                    call_here(rt, ctx, 0x08968A38u);
                    object = ctx.gpr[2];
                    if (object == 0u) {
                        index = -1;
                        break;
                    }
                }
            }
        }
    }
    ctx.gpr[2] = static_cast<u32>(index);
}
// 0x089B5CD4: the walk of 0x089B5BD8 that stops at a1 itself. From the word at +0x124 of a0 (then its +0xF4 word) each object whose word at
// +0xE0 lacks bit 0x1000 is counted, and the count is returned when that object is a1; the others are only passed to 0x08968A38, whose
// result is the next object (a zero result returns the count so far). -1 when the chain is empty.
void func_089B5CD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 target = ctx.gpr[5];
    s32 index = -1;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[17] = target;
        const u32 head = word(rt, self + 0x124u);
        if (head != 0u) {
            u32 object = word(rt, head + 0xF4u);
            if (object != 0u) {
                for (;;) {
                    if ((word(rt, object + 0xE0u) & 0x1000u) == 0u) {
                        ++index;
                        if (object == target) {
                            ctx.gpr[3] = object;
                            break;
                        }
                    }
                    ctx.gpr[4] = object;
                    call_here(rt, ctx, 0x08968A38u);
                    object = ctx.gpr[2];
                    ctx.gpr[3] = object;
                    if (object == 0u) break;
                }
            }
        }
    }
    ctx.gpr[2] = static_cast<u32>(index);
}
// 0x089BBB3C: sets the vtable at +0 of the object at a0 to 0x08CB8F58 and the word at +0x38 to 0x08CB90F4, calls 0x08A69D68 on
// self + 0x58, releases the words at +0x40 and +0x3C through 0x08A5B930 when they are set, calls 0x0897D548 on self + 0x38, then
// tail-calls 0x08A7D4E4 on self.
void func_089BBB3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        ctx.gpr[16] = self;
        put(rt, self, 0x08CB8F58u);
        put(rt, self + 0x38u, 0x08CB90F4u);
        ctx.gpr[4] = self + 0x58u;
        call_here(rt, ctx, 0x08A69D68u);
        const u32 first = word(rt, self + 0x40u);
        if (first != 0u) {
            ctx.gpr[4] = first;
            call_here(rt, ctx, 0x08A5B930u);
        }
        const u32 second = word(rt, self + 0x3Cu);
        if (second != 0u) {
            ctx.gpr[4] = second;
            call_here(rt, ctx, 0x08A5B930u);
        }
        ctx.gpr[4] = self + 0x38u;
        call_here(rt, ctx, 0x0897D548u);
    }
    tail_call(ctx, 0x08A7D4E4u, {self});
}
// 0x089BEC50: calls 0x089E20D0 on the object at a0, sets its vtable to 0x08CCA568 and the word at +0x38 to 0x08CCA7A8, calls 0x08A19CC0 on
// self + 0x22C and 0x089C15FC on self + 0x264 (a1 = 0x08CF6ED8), sets the word at +0x2A8 to -1 and the byte at +0x2AC to 0, calls
// 0x08B28DCC on self + 0x2B0 and clears the byte at +0x268 and the words at +0x2D8 / +0x2DC.
void func_089BEC50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[16] = self;
    call_here(rt, ctx, 0x089E20D0u);
    put(rt, self, 0x08CCA568u);
    put(rt, self + 0x38u, 0x08CCA7A8u);
    ctx.gpr[4] = self + 0x22Cu;
    call_here(rt, ctx, 0x08A19CC0u);
    ctx.gpr[4] = self + 0x264u;
    ctx.gpr[5] = 0x08CF6ED8u;
    call_here(rt, ctx, 0x089C15FCu);
    put(rt, self + 0x2A8u, 0xFFFFFFFFu);
    store8(self + 0x2ACu, 0u);
    ctx.gpr[4] = self + 0x2B0u;
    call_here(rt, ctx, 0x08B28DCCu);
    store8(self + 0x268u, 0u);
    put(rt, self + 0x2D8u, 0u);
    put(rt, self + 0x2DCu, 0u);
}
// 0x089C12F4: calls 0x08B344E0 on self + 0x2B0 and 0x08B855E0 on self + 0x230 (a1 = the argument); then, when the word at +0x264 is set,
// calls its vtable slot +0x1C with that object and self + 0x22C as a1. Tail-calls 0x08B3457C on self + 0x2B0.
void func_089C12F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x2B0u; G[17] = G[5]; G[16] = G[4]; G[4] = G[18]; call_here(rt, ctx, 0x08B344E0u); G[4] = G[16] + 0x230u; G[5] = G[17]; call_here(rt, ctx, 0x08B855E0u); G[2] = word(rt, G[16] + 0x264u); G[16] += 0x22Cu; G[5] = G[16]; G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x1Cu); call_here(rt, ctx, G[3]); } G[4] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B3457Cu); }
// 0x089D8474: stores the float argument (f12) at +0x1C of the object returned by its method at vtable slot +0x1D4 (called with a0 = self
// and a1 = the index). When the byte at +0x8C of self is set, first calls the method at vtable slot +0x1C8 and takes the index as
// result - index - 1.
void func_089D8474(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[17] = G[5]; G[16] = G[4]; put(rt, frame.at(0x10u), bits_of(f20)); ctx.fpr[20] = ctx.fpr[12]; G[3] = word(rt, G[4]); G[2] = load8(G[4] + 0x8Cu); G[18] = word(rt, G[3] + 0x1D4u); if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[17] = G[2] - 1u; } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, G[18]); put_float(rt, G[2] + 0x1Cu, ctx.fpr[20]); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
// 0x089DA370: the same walk as 0x089D8474 without the float: when the byte at +0x8C of the object at a0 is set, calls its vtable slot
// +0x1C8 first (index = result - index - 1); then calls the method at vtable slot +0x1D0 and returns the word at +8 of its result,
// or, when the byte at +0x8C is set, 1 if that word is 0 and 0 otherwise.
void func_089DA370(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[5]; G[16] = G[4]; G[3] = word(rt, G[4]); G[2] = load8(G[4] + 0x8Cu); G[18] = word(rt, G[3] + 0x1D0u); if (G[2] != 0u) { G[2] = word(rt, G[3] + 0x1C8u); call_here(rt, ctx, G[2]); G[2] -= G[17]; G[17] = G[2] - 1u; } G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, G[18]); G[2] = word(rt, G[2] + 8u); G[4] = load8(G[16] + 0x8Cu); G[3] = G[2] < 1u ? 1u : 0u; if (G[4] != 0u) G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08A20858: takes the pair at +0x14 (object) and +0x18 (count) of the object at a0, clearing both. With a nonzero count it calls the
// object's vtable slot +0x34 with (object, count) and f12 = 0.0, then tail-calls its vtable slot +0x38 with the same arguments.
void func_08A20858(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 object = 0u;
    u32 count = 0u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        object = word(rt, self + 0x14u);
        count = word(rt, self + 0x18u);
        ctx.gpr[16] = object;
        ctx.gpr[17] = count;
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x14u, 0u);
        ctx.gpr[5] = count;
        ctx.fpr[12] = 0.0f;
        if (count == 0u) return;
        ctx.gpr[3] = word(rt, object);  // v1 = the vtable at the jalr: a method with no high word leaves it
        const GuestResult result = call_guest(rt, ctx, word(rt, word(rt, object) + 0x34u), {object, count}, {0.0f});
        ctx.gpr[2] = result.v0;
        ctx.fpr[0] = result.f0;
        ctx.gpr[3] = word(rt, object);  // v1 = the vtable again at the `jr`
        target = word(rt, ctx.gpr[3] + 0x38u);
    }
    tail_call(ctx, target, {object, count});
}
// 0x08A23F64: sets the vtable of the object at a0 to 0x08CD06F8 and calls 0x08A23A2C on it. When the member at +0x18 is set, calls its
// vtable slot 0 with the member and the word at +0x14 as a1, then clears the member and the word at +0x14. Then calls 0x08A780B0 on
// the object and tail-calls 0x08A5BC54 on it with a1 = 0x1C and a2 = 4.
void func_08A23F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = self;
        put(rt, self, 0x08CD06F8u);
        call_here(rt, ctx, 0x08A23A2Cu);
        const u32 member = word(rt, self + 0x18u);
        if (member != 0u) {
            ctx.gpr[17] = self + 0x14u;
            ctx.gpr[4] = member;
            ctx.gpr[5] = word(rt, self + 0x14u);
            call_here(rt, ctx, word(rt, word(rt, member)));
            put(rt, self + 0x18u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        ctx.gpr[4] = self;
        call_here(rt, ctx, 0x08A780B0u);
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x1Cu, 4u});
}
// 0x08A580A4: calls vtable slot +0xD8 of the object at a0 with a1 (the count) and returns: 0 when the count is not below the result;
// otherwise the word at +0x1C of the object plus the count when that word is set; otherwise the word at +0xC of the object at +0x18
// plus the count (0x08A5BB7C is called first, with 0x08CAF7A0, when that object is 0).
void func_08A580A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        ctx.gpr[16] = self;
        ctx.gpr[17] = count;
        const u32 vtable = word(rt, self);
        call_here(rt, ctx, word(rt, vtable + 0xD8u));
        const u32 limit = ctx.gpr[2];
        if (count < limit) {
            const u32 slot = word(rt, self + 0x1Cu);
            if (slot != 0u) {
                result = slot + count;
            } else {
                const u32 object = word(rt, self + 0x18u);
                if (object == 0u) {
                    ctx.gpr[4] = 0x08CAF7A0u;
                    call_here(rt, ctx, 0x08A5BB7Cu);
                }
                result = word(rt, object + 0xCu) + count;
            }
        }
    }
    ctx.gpr[2] = result;
}
// 0x08A59434: the word at +0x1C of the object at a1 (or, when that is 0, the word at +0xC of the object at +0x18, after 0x08A5BB7C with
// 0x08CAF934 when that object is 0) is the destination; when the word at a2 is an object, its vtable slot +0x40 is called on it with
// a1 and a2 as they are, and the two result words are stored at the destination (+0 = v0, +4 = v1). v0 is the loaded word on exit,
// or the last call's v0.
void func_08A59434(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[2] = word(rt, G[5] + 0x1Cu); G[17] = G[6]; G[16] = G[2]; if (G[2] == 0u) { G[16] = word(rt, G[5] + 0x18u); G[4] = 0x08CAF934u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[16] = word(rt, G[16] + 0xCu); } G[3] = word(rt, G[17]); G[4] = G[3]; if (G[3] != 0u) { G[3] = word(rt, G[3]); G[2] = word(rt, G[3] + 0x40u); call_here(rt, ctx, G[2]); put(rt, G[16], G[2]); put(rt, G[16] + 4u, G[3]); } } G[16] = s0; G[17] = s1; }
void func_08A60E5C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[18] = G[4]; G[17] = G[4] + 0x18u; call_here(rt, ctx, 0x08A77FF8u); G[5] = 0x08CF6ED8u; G[4] = frame.at(0u); G[16] = G[18] + 0x14u; call_here(rt, ctx, 0x08A61BC0u); G[4] = G[16]; if (G[16] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; call_here(rt, ctx, 0x08C1F510u); put(rt, G[18] + 0x18u, G[17]); put(rt, G[17] + 4u, G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A6576C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 0xBu; G[18] = G[7]; G[17] = G[6]; G[16] = G[4]; store8(G[4] + 4u, G[2]); G[2] = 0x08CD2A48u; G[3] = word(rt, G[4] + 4u); put(rt, G[4], G[2]); G[3] %= 0x100u; put(rt, G[4] + 4u, G[3]); G[4] += 8u; call_here(rt, ctx, 0x08A75D04u); G[5] = G[17]; G[4] = G[16] + 0x14u; call_here(rt, ctx, 0x08A6972Cu); G[4] = G[16] + 0x18u; G[5] = G[18]; } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08A6972Cu); }
// 0x08A81380: initialises the record at a0 (vtable 0x08CB8798; its node at +0x14 links to itself, with empty lists at +0x18..+0x28), then
// calls 0x08A812D4 on the frame scratch and 0x08A76ABC / 0x08A5B9EC / 0x08A76AA0 on the sub-objects at +0x2C and +0x30.
void func_08A81380(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 self = ctx.gpr[4];
    call_set(rt, ctx, 0x08A76ACCu, {self});
    const u32 node = self + 0x14u;
    const u32 tail = self + 0x18u;
    put(rt, self, 0x08CB8798u);
    put(rt, node + 0x10u, tail);
    put(rt, node + 0xCu, tail);
    put(rt, node + 0x14u, 0u);
    put(rt, node + 4u, 0u);
    put(rt, node + 8u, 0u);
    put(rt, self + 0x14u, self);
    call_set(rt, ctx, 0x08A812D4u, {frame.at(0u), tail});
    call_set(rt, ctx, 0x08A76ABCu, {self + 0x2Cu, frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A76AA0u, {self + 0x30u});
}
// 0x08ABAB9C: calls 0x08B34888(a0 + 0x14, a1). A record (a1) whose flag byte at +0x10 is still clear gets it set and is linked at the
// end of the list at +0x44/+0x48 of a0; then 0x08B28BE8 runs on the list head (a0 + 0x14). Ends with a tail call into 0x08B34B24 with a0 = a0 + 0x14.
void func_08ABAB9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x14u; G[17] = G[4]; G[4] = G[18]; G[16] = G[5]; call_here(rt, ctx, 0x08B34888u); G[2] = load8(G[16] + 0x10u); G[4] = G[18]; if (G[2] == 0u) { G[2] = 1u; store8(G[16] + 0x10u, G[2]); G[2] = word(rt, G[17] + 0x48u); if (G[2] == 0u) put(rt, G[17] + 0x44u, G[16]); else put(rt, G[2] + 4u, G[16]); put(rt, G[17] + 0x48u, G[16]); G[4] = G[18]; call_here(rt, ctx, 0x08B28BE8u); G[4] = G[18]; } } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
// 0x08AC3030: initialises the record at a0 (tag 0x53423031, flag bytes, -1 links, zeroed counters, two cleared bytes at +0x16/+0x17),
// calls 0x08B36018(a0 + 0x18, 0, 0x80, a0 + 0x15), then tail-calls 0x08B36018(a0 + 0x98, 0, 0x80).
void func_08AC3030(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 self = ctx.gpr[4];
        const u32 flags = self + 0x15u;
        put(rt, self, 0x53423031u);
        store8(flags, 0u);
        store8(self + 0x14u, 1u);
        put(rt, self + 8u, 0xFFFFFFFFu);
        put(rt, self + 4u, 0xFFFFFFFFu);
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
        store8(flags + 2u, 0u);
        store8(flags + 1u, 0u);
        call_set(rt, ctx, 0x08B36018u, {self + 0x18u, 0u, 0x80u, flags});
        ctx.gpr[4] = self + 0x98u;
        ctx.gpr[5] = 0u;
        ctx.gpr[6] = 0x80u;
    }
    jump(ctx, 0x08B36018u);
}
// 0x08AC6590: for a non-zero a1, calls 0x08AC5014(a1), 0x08B344E0(0x08CFFCCC), 0x08AC653C(a1) and 0x08B2B800(0x08CFFCF4, a1), then tail-calls
// 0x08B3457C with a0 = 0x08CFFCCC. Zero a1 returns at once.
void func_08AC6590(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 value = ctx.gpr[5];
        if (value != 0u) {
            call_set(rt, ctx, 0x08AC5014u, {value});
            call_set(rt, ctx, 0x08B344E0u, {0x08CFFCCCu});
            call_set(rt, ctx, 0x08AC653Cu, {value});
            call_set(rt, ctx, 0x08B2B800u, {0x08CFFCF4u, value});
            ctx.gpr[4] = 0x08CFFCCCu;
            tail = true;
        }
    }
    if (tail) jump(ctx, 0x08B3457Cu);
}
// 0x08AC793C: calls 0x08B34888(a0 + 8, a1), then adds a1 to the word at +0x5A8; when the sum reaches the limit at +0x5B4 (signed) it
// wraps: +0x5B8 is incremented and the limit plus the word at +0x5B0 is taken off. The new sum is stored at +0x5A8, and the
// function tail-calls 0x08B34B24 with a0 = self + 8 and a1 = the new sum; v0 is the comparison result, or the wrap amount.
void func_08AC793C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[16] = G[4] + 8u; G[18] = G[4]; G[4] = G[16]; G[17] = G[5]; call_here(rt, ctx, 0x08B34888u); G[3] = word(rt, G[18] + 0x5A8u); G[6] = word(rt, G[18] + 0x5B4u); G[5] = G[3] + G[17]; G[2] = static_cast<std::int32_t>(G[5]) < static_cast<std::int32_t>(G[6]) ? 1u : 0u; G[4] = G[16]; if (G[2] == 0u) { G[3] = word(rt, G[18] + 0x5B8u) + 1u; G[2] = word(rt, G[18] + 0x5B0u); G[2] = G[6] + G[2]; G[5] -= G[2]; put(rt, G[18] + 0x5B8u, G[3]); } put(rt, G[18] + 0x5A8u, G[5]); } G[16] = s0; G[17] = s1; G[18] = s2; jump(ctx, 0x08B34B24u); }
// 0x08AC99F4: calls 0x08AC99A4(a0, a1); when it returns 0, allocates a 0x40-byte record (0x08B62344, initialised by 0x08AD38E4), stores
// a0 at +0x10 and a1 at +0x14, and registers it with 0x08B1FBEC(0x08D00114, record). Returns the record, or 0 when the check fails.
void func_08AC99F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {18u, 0x4u}, {19u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    u32 record = 0u;
    const u32 absent = call_set(rt, ctx, 0x08AC99A4u, {self, argument});
    ctx.gpr[4] = 0x40u;
    if (absent == 0u) {
        record = call_set(rt, ctx, 0x08B62344u, {0x40u});
        call_set(rt, ctx, 0x08AD38E4u, {record});
        put(rt, record + 0x10u, self);
        put(rt, record + 0x14u, argument);
        call_set(rt, ctx, 0x08B1FBECu, {0x08D00114u, record});
    }
    ctx.gpr[2] = record;
}
// 0x08AD3638: releases the three owned pointers of a0: the one at +0x1C (its vtable's slot +4 is called on it first, then it is cleared),
// then +0x20 and +0x24 through 0x08B61FC0 (each cleared). Every release stores 0 in its slot; v0 is the last value or callee result.
void func_08AD3638(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 self = ctx.gpr[4];
    const u32 first = word(rt, self + 0x1Cu);
    put(rt, self + 0x18u, 0u);
    ctx.gpr[2] = first;
    if (first != 0u) {
        const u32 vtable = word(rt, first);
        ctx.gpr[2] = vtable;
        call_set(rt, ctx, word(rt, vtable + 4u), {first});
    }
    const u32 second = word(rt, self + 0x20u);
    put(rt, self + 0x1Cu, 0u);
    ctx.gpr[2] = second;
    if (second != 0u) call_set(rt, ctx, 0x08B61FC0u, {second});
    const u32 third = word(rt, self + 0x24u);
    put(rt, self + 0x20u, 0u);
    ctx.gpr[2] = third;
    if (third != 0u) call_set(rt, ctx, 0x08B61FC0u, {third});
    put(rt, self + 0x24u, 0u);
}
// 0x08AD3970: scans the table at a0 (count at +0x10, base at +0x14, 0x30-byte records) and returns the index of the first record for which
// 0x08B35FD8(record, a1) returns 0; -1 when none does or the count is 0.
void func_08AD3970(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 table = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 count = word(rt, table + 0x10u);
    s32 answer = -1;
    if (count != 0u) {
        u32 record = word(rt, table + 0x14u);
        for (u32 index = 0u; index != count; ++index) {
            const u32 status = call_set(rt, ctx, 0x08B35FD8u, {word(rt, record), key});
            record += 0x30u;
            if (status == 0u) {
                answer = static_cast<s32>(index);
                break;
            }
        }
    }
    ctx.gpr[2] = static_cast<u32>(answer);
}
void func_08AD6854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[16] = (G[5] + 3u) >> 2 << 2; { const std::int64_t p = static_cast<std::int64_t>(static_cast<std::int32_t>(G[6])) * static_cast<std::int32_t>(G[16]); ctx.lo = static_cast<std::uint32_t>(p); ctx.hi = static_cast<std::uint32_t>(static_cast<std::uint64_t>(p) >> 32); } G[18] = G[4]; G[17] = G[6]; G[19] = ctx.lo; call_here(rt, ctx, 0x08C3E138u); G[5] = G[17]; G[4] = G[18] + 0x1Cu; call_here(rt, ctx, 0x08B2AE10u); G[4] = G[19]; call_here(rt, ctx, 0x08B2B5E0u); G[5] = G[2]; G[4] = G[18]; G[6] = G[19]; G[7] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B2B760u); }
// 0x08AD8294: twice (index 0, then 1) calls the vtable slot +0x28 of a0 with (a0, index), then stores 0xFF at +8 of the output record
// (a0 + 0x10 * index). Writes two 0x10-byte records from a0.
void func_08AD8294(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x20u); G[20] = 0xFFFFFFFFu; G[19] = 2u; G[18] = G[4]; G[17] = 0u; G[16] = G[4]; do { G[3] = word(rt, G[18]); G[5] = G[17]; G[4] = G[18]; G[2] = word(rt, G[3] + 0x28u); G[17] += 1u; call_here(rt, ctx, G[2]); store8(G[16] + 8u, G[20]); G[16] += 0x10u; } while (G[17] != G[19]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08ADE2B4: walks the list from the root word at 0x08D4067C (a node is kept while its +8 word is non-negative; links at +4). A node
// whose byte at +0x8B has bit 1 clear is stored at a0 (advancing 4 bytes), unless a1 is zero and its signed byte at +0xE9 is positive.
// Returns the number stored.
void func_08ADE2B4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 wanted = ctx.gpr[5];
    u32 out = ctx.gpr[4];
    const u32 root = word(rt, 0x08D4067Cu);
    u32 node = static_cast<s32>(word(rt, root + 8u)) < 0 ? 0u : root;
    u32 count = 0u;
    while (node != 0u) {
        if ((load8(node + 0x8Bu) & 2u) == 0u) {
            bool store = true;
            if (wanted == 0u && static_cast<s32>(signed_byte(rt, node + 0xE9u)) > 0) store = false;
            if (store) {
                put(rt, out, node);
                count += 1u;
                out += 4u;
            }
        }
        const u32 link = word(rt, node + 4u);
        node = static_cast<s32>(word(rt, link + 8u)) < 0 ? 0u : link;
    }
    ctx.gpr[2] = count;
}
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
// 0x08AE3604: walks the list from a0's root word (+0x18); a node is kept only while its +8 word is non-negative, its next link is at +4.
// Each node whose key (+8) equals a1 is passed to 0x08AE34A8 with (node, key). v0 is the last link read, or 1 when the root is negative.
void func_08AE3604(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    const u32 key = ctx.gpr[5];
    const u32 root = word(rt, ctx.gpr[4] + 0x18u);
    ctx.gpr[2] = static_cast<s32>(word(rt, root + 8u)) < 0 ? 1u : 0u;
    u32 node = ctx.gpr[2] == 0u ? root : 0u;
    while (node != 0u) {
        const u32 link = word(rt, node + 4u);
        ctx.gpr[2] = link;
        const u32 node_key = word(rt, node + 8u);
        const u32 next = static_cast<s32>(word(rt, link + 8u)) < 0 ? 0u : link;
        if (node_key == key) call_set(rt, ctx, 0x08AE34A8u, {node, node_key});
        node = next;
    }
}
// 0x08AE8684: looks the key (a1) up in the list that 0x08AE655C(a0, 0) finds: the node's +0x1C word, then the links at +4 while each
// node's +8 word is non-negative. Returns 3 when a node's key matches, 0 when none does, -1 when 0x08AE655C finds nothing.
void func_08AE8684(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 key = ctx.gpr[5];
    const u32 owner = call_set(rt, ctx, 0x08AE655Cu, {ctx.gpr[4], 0u});
    s32 answer = -1;
    if (owner != 0u) {
        u32 node = word(rt, owner + 0x1Cu);
        if (static_cast<s32>(word(rt, node + 8u)) < 0) node = 0u;
        answer = 0;
        while (node != 0u) {
            if (word(rt, node + 8u) == key) {
                answer = 3;
                break;
            }
            const u32 next = word(rt, node + 4u);
            node = static_cast<s32>(word(rt, next + 8u)) < 0 ? 0u : next;
        }
    }
    ctx.gpr[2] = static_cast<u32>(answer);
}
// 0x08AEE8C0: a non-negative a1 goes to 0x08C7A840 and its result is returned; a negative result (or a negative a1, which returns at once)
// is the assert path: when the low bit of the word at 0x08CDFB3C is set, 0x08AD83B8(word at 0x08CDFB40, 0x08C91F50, 0xC0C, 0x08C924F8, a1) runs.
// v0 is 0x08CE0000 when that path does not call.
void func_08AEE8C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 value = ctx.gpr[5];
    if (static_cast<s32>(value) < 0) return;
    const u32 result = call_set(rt, ctx, 0x08C7A840u, {value});
    if (static_cast<s32>(result) >= 0) return;
    ctx.gpr[2] = 0x08CE0000u;
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call_set(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C91F50u, 0xC0Cu, 0x08C924F8u, value});
    }
}
void func_08AEF9CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 table = ctx.gpr[5];
    ctx.gpr[6] = frame.at(4u);
    ctx.gpr[5] = frame.at(0u);
    call_here(rt, ctx, 0x08AEF8E4u);
    ctx.fpr[0] = 0.0f;
    const bool found = ctx.gpr[2] != 0u;
    ctx.gpr[2] = word(rt, frame.at(0u));
    if (found) {
        const u32 column = word(rt, frame.at(4u));
        const u32 indexed = ((ctx.gpr[2] << 5) + column) << 2;
        const u32 address = ((indexed + table) << 1) + 0x08D41AD0u + 0xA4u;
        const float converted = static_cast<float>(static_cast<s32>(signed_half(rt, address)));
        ctx.fpr[1] = converted;
        ctx.gpr[2] = 0x08CB0000u;
        ctx.fpr[0] = converted * float_at(rt, 0x08CB615Cu);
    }
}
// 0x08AFAB80: calls 0x08B52CDC(self+0x2C, self[4], self[8]), 0x08B52CE4(self+0x2C, self[0x10], self[0x14], self[0x18], self[0x1C]) and
// 0x08B52CEC(self+0x2C, a1, self[0xD4]); returns 1 when the last call's result is non-zero, else 0.
void func_08AFAB80(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 self = ctx.gpr[4];
    const u32 value = ctx.gpr[5];
    const u32 part = self + 0x2Cu;
    call_set(rt, ctx, 0x08B52CDCu, {part, word(rt, self + 4u), word(rt, self + 8u)});
    call_set(rt, ctx, 0x08B52CE4u, {part, word(rt, self + 0x10u), word(rt, self + 0x14u), word(rt, self + 0x18u), word(rt, self + 0x1Cu)});
    const u32 last = call_set(rt, ctx, 0x08B52CECu, {part, value, word(rt, self + 0xD4u)});
    ctx.gpr[2] = last != 0u ? 1u : 0u;
}
void func_08B0A9F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4] + 0x48u; G[16] = G[4]; G[4] = G[18]; G[17] = 0u; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 4u); G[5] = word(rt, G[16]); if (G[4] != G[5]) { do { G[2] = (G[4] << 2) + G[16]; G[3] = G[4] + 1u; G[4] = G[3] % 0x10u; G[17] = word(rt, G[2] + 8u); } while (G[4] != G[5]); } G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x08B0C290: calls 0x08B34D40 and 0x08B34D80 on 0x08D47454; in between it takes the pointer at +0x28 (cleared with its flag byte at +0x30)
// when the flag is set. A non-zero pointer is tail-called into 0x08B154C0.
void func_08B0C290(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    u32 pending = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        const u32 self = ctx.gpr[4];
        call_set(rt, ctx, 0x08B34D40u, {0x08D47454u});
        if (load8(self + 0x30u) != 0u) {
            pending = word(rt, self + 0x28u);
            store8(self + 0x30u, 0u);
            put(rt, self + 0x28u, 0u);
        }
        call_set(rt, ctx, 0x08B34D80u, {0x08D47454u});
        tail = pending != 0u;
    }
    if (tail) {
        ctx.gpr[4] = pending;
        jump(ctx, 0x08B154C0u);
    }
}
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
        G[16] = 0x08CB0000u;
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
// 64-bit difference: the (lo, hi) pair that 0x08B2E05C(0, 0) returns, minus the pair at self+0x28 / +0x2C. (0, 0) when that
// pair is zero, and then 0x08B2E05C is not called.
// Calls 0x08B1BE40(a1) and then 0x08B1C140(self, first result). A nonzero second result returns the first; a zero one
// tail-jumps to 0x08B1C158 with a0 = self and a1 = the original a1.
// Calls 0x08B1E048(word(self+0xC)). When that returns zero and the byte at 0x08D68AE0 is clear, calls slot 0xC of self's vtable.
// A nonzero result tail-jumps through slot 8 of self's vtable (a0 = self, a1 = that result); otherwise it returns v0
// (0x08D70000 when the byte is set).
// Builds a 0x30-byte frame record (0xE, 4, 0, 0, 0 and self+0x12A8) and calls 0x08B344E0(self+0x8FC, 4, frame). When the hook at
// self+0x14 is set it is called with (frame, word(self+0x18)). Then 0x08B3457C(self+0x8FC).
// Sets the object at self to vtable 0x08CDA720, clears the word at 0x08D69160, then: 0x08B35214(self) gives the object;
// 0x08B344E0(object), 0x08B2F1B4(self+0x964C), 0x08B35238(0), 0x08B3457C(object) and 0x08B28DC4(self+0x8FC) run in order.
// Tail-jumps to 0x08B64654 with a0 = self.
// Calls 0x08B3DF80(0x08CB563C, sp+0x24, 2, 0) after spilling a1..a3 and t0..t3 to the frame (the address sp+0x24 is also
// stored at sp+0). Then, when the pointer at 0x08D694F0 is set, calls it with (0x08CB563C, sp+0x24, 0).
// Resets the record at self: -1 at +8 and +0xC, zero at +0, +2, +0x10 (halfwords), +4 and +5 (bytes); calls 0x08B3F838(self+0x12);
// then zeroes the words at +0x28, +0x30..+0x44 and +0x48 / +0x4C. Returns 0.
// Searches the table at self: entry i matches when the flag byte at self+0x20+i is set and the word at self+0x10+4i equals a1
// (entries are the count at self+0x24). The first match gives the word at self+4i read through once more (0 when that is 0);
// no match gives 0. Leaf: no frame, no calls.
// Calls vtable slot 0x94 of self. A result of -1 returns the byte at self+0xBA. Otherwise slot 0x94 is called again and its
// result must equal slot 0x90's result: returns 1 when they are equal, 0 when not.
// Scales f12 by a constant chosen by the mode at a0+0x10 (returns in f0): mode 2 multiplies by 0x3E61413B, mode 1 by 0x3E874251,
// modes 3 and 4 give 0x42C80000 / f12; any other mode returns f12. Leaf: no frame, no calls.
// Entry item = self + (index << 6) + 0x900. Index 0xF returns self+0x8C0. Otherwise the item is returned, and when bit
// (index + 16) is set in the word at self+0xD1C that bit is cleared and 0x08B56E20(self, index) and 0x08B57F2C(item, result) run.
// While the byte at self+0x204 is not 0xFF: 0x08B59BC0(self, &list, byte) then 0x08B59D6C(self, byte), with byte the list's
// next entry read again after each pass.
void func_08B59ED0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {31u, 0x10u}});
    const u32 object = ctx.gpr[4];
    const u32 state_address = object + 0x204u;
    u32 state = load8(state_address);
    ctx.gpr[2] = 0xFFu;
    if (state != 0xFFu) {
        do {
            ctx.gpr[6] = state;
            ctx.gpr[4] = object;
            ctx.gpr[5] = state_address;
            call_here(rt, ctx, 0x08B59BC0u);
            ctx.gpr[5] = state;
            ctx.gpr[4] = object;
            call_here(rt, ctx, 0x08B59D6Cu);
            state = load8(state_address);
        } while (state != 0xFFu);
        ctx.gpr[6] = state;
    }
}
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
void func_08C72C84(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x24u}, {16u, 0x20u}});
    const u32 out = ctx.gpr[4];
    ctx.gpr[16] = out;
    ctx.gpr[3] = word(rt, ctx.gpr[5]);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x10u);
    ctx.gpr[4] = frame.at(0u);
    call_here(rt, ctx, ctx.gpr[2]);
    for (unsigned i = 0; i < 8; ++i) ctx.gpr[2 + i] = word(rt, frame.at(4u * i));
    for (unsigned i = 0; i < 8; ++i) put(rt, out + 4u * i, ctx.gpr[2 + i]);
    ctx.gpr[2] = out;
}
// 0x08C72C84 (a0 = the record's address, a1 = an object): calls the object's vtable slot 0x10 with a0 pointing at a stack record,
// then copies the eight words it returned to the record's address, which is also returned in v0.
// 0x08C7A730 (a0 = an object): sets its vtable words at +0, +8 and +0xB0, calls 0x08C786B4 on the base at +0xC, then calls 0x08C553B0 on
// the object with a1 = 0x08CDC424, sets the +0xB0 vtable to 0x08CDB088 and tail-calls 0x08B6543C with the +0xB0 base as a0.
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
HOT194(0x08BBD5F8u, func_08BBD5F8, Word);
HOT194(0x08BCF86Cu, func_08BCF86C, Word);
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
