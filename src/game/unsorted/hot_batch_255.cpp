// Hot batch 255: sixty-eight- and seventy-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (handle-guarded calls, destructors, reference-count releases, an unaligned block
// copy, a jump-table switch, an unsigned 64-bit ratio and tree walks).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_255 {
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

// Word: builds a record in a frame scratch block (08AAB5DC, 08AABA8C, a virtual at +0x24 of the source, 08A7BDB0, 08AAB710,
// 08AAB8F0, 08AAB540, 08B88F44 on the object) with a string argument for each step, then releases the scratch block (08B60804,
// and 08B8542C for its header). Returns the object.
void func_08AAF720(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); put(rt, frame.at(0x18u), G[18]); G[18] = frame.at(4u); put(rt, frame.at(0x1Cu), G[19]); G[19] = G[4]; G[4] = G[18]; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[16] = G[5]; call_here(rt, ctx, 0x08AAB5DCu); G[5] = 0x08CB3A44u; G[4] = G[18]; call_here(rt, ctx, 0x08AABA8Cu); G[3] = word(rt, G[16]); G[17] = G[2]; G[2] = word(rt, G[3] + 0x24u); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = G[2]; call_here(rt, ctx, 0x08A7BDB0u); G[5] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08AABA8Cu); auto put_next = [&](std::uint32_t target, std::uint32_t argument) { G[4] = G[2]; G[5] = argument; call_here(rt, ctx, target); }; put_next(0x08AABA8Cu, 0x08CB3A48u); put_next(0x08AAB710u, G[16] + 0x14u); put_next(0x08AABA8Cu, 0x08CB3A58u); put_next(0x08AAB8F0u, word(rt, G[16] + 0x18u)); put_next(0x08AABA8Cu, 0x08CB3A5Cu); G[4] = G[18]; call_here(rt, ctx, 0x08AAB540u); G[5] = G[2]; G[4] = G[19]; call_here(rt, ctx, 0x08B88F44u); G[3] = word(rt, frame.at(4u)); G[2] = 0x08D74FD0u; G[16] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = G[19]; G[31] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Float: the ratio of two 64-bit unsigned values (08B0D5FC / 08B0D580 return each as v0:v1). Each operand is halved with its
// low bit folded in, then the divisor is scaled by 2 for the exact path, and the quotient is in f0.
void func_08B0D678(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    auto &F = ctx.fpr;
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {52u, 0x20u}});
    call_here(rt, ctx, 0x08B0D5FCu);
    const u32 a_lo = ctx.gpr[2];
    const u32 a_hi = ctx.gpr[3];
    call_here(rt, ctx, 0x08B0D580u);
    const u32 b_lo = ctx.gpr[2];
    const u32 b_hi = ctx.gpr[3];
    float scale = 1.0f;
    if ((a_lo | a_hi) != 0u) {
        ctx.gpr[4] = a_lo;
        ctx.gpr[5] = a_hi;
        ctx.gpr[6] = 0u;
        ctx.gpr[7] = 0u;
        call_here(rt, ctx, 0x08B6EE4Cu);
        ctx.gpr[4] = a_lo;
        ctx.gpr[5] = a_hi;
        if (static_cast<s32>(ctx.gpr[2]) > 0) {
            call_here(rt, ctx, 0x08B6EF68u);
            scale = F[0];
        } else {
            ctx.gpr[4] = (a_lo & 1u) | (a_lo >> 1) | (a_hi << 31);
            ctx.gpr[5] = a_hi >> 1;
            call_here(rt, ctx, 0x08B6EF68u);
            scale = F[0] + F[0];
        }
    }
    ctx.gpr[4] = b_lo;
    ctx.gpr[5] = b_hi;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    call_here(rt, ctx, 0x08B6EE4Cu);
    ctx.gpr[4] = b_lo;
    if (static_cast<s32>(ctx.gpr[2]) > 0) {
        ctx.gpr[5] = b_hi;
        call_here(rt, ctx, 0x08B6EF68u);
        F[0] = F[0] / scale;
    } else {
        ctx.gpr[4] = (b_lo & 1u) | (b_lo >> 1) | (b_hi << 31);
        ctx.gpr[5] = b_hi >> 1;
        call_here(rt, ctx, 0x08B6EF68u);
        F[0] = F[0] + F[0];
        F[0] = F[0] / scale;
    }
}
// Word: looks up the record for the value at a1 (08B3F210, else 08B3F144 with a1 + 0x1A) in the object's table at +0x8DC; when
// it matches the value at the record's +8 (or no record was asked for), calls the virtual +0xA0 of the object, and when that
// returns nonzero reads the record through 08B3F478, 08B36018 and 08B3E7FC, runs 08B42A90 and 08B41F70; otherwise 08B41F70 runs
// alone on the record. Then 08B402AC and 08B43A38. Returns 1, or 0 when the record does not match.
void func_08B44698(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x80u); const std::uint32_t buffer = frame.at(0u); put(rt, frame.at(0x6Cu), G[19]); G[19] = G[4]; put(rt, frame.at(0x68u), G[18]); put(rt, frame.at(0x64u), G[17]); G[17] = G[5]; put(rt, frame.at(0x60u), G[16]); G[16] = G[4] + 0x8DCu; G[4] = G[16]; put(rt, frame.at(0x70u), G[31]); G[5] = word(rt, G[5]); call_here(rt, ctx, 0x08B3F210u); G[18] = G[2]; G[4] = G[16]; G[5] = G[17] + 0x1Au; bool check = true; if (G[2] == 0u) { call_here(rt, ctx, 0x08B3F144u); G[18] = G[2]; check = G[2] != 0u; } if (check) { G[3] = word(rt, G[17]); G[2] = word(rt, G[18] + 8u); G[4] = 0u; if (G[2] != G[3]) goto done; } G[3] = word(rt, G[19]); G[2] = word(rt, G[3] + 0xA0u); G[4] = G[19]; call_here(rt, ctx, G[2]); G[16] = frame.at(8u); if (G[2] != 0u) { G[4] = G[16]; if (G[18] != 0u) { call_here(rt, ctx, 0x08B3F478u); G[4] = buffer; G[6] = 0x58u; G[5] = 0u; call_here(rt, ctx, 0x08B36018u); G[4] = G[16]; G[5] = G[18]; call_here(rt, ctx, 0x08B3E7FCu); G[4] = G[19]; G[5] = 0x4E25u; G[6] = buffer; G[7] = 0x58u; G[8] = 0u; G[9] = 1u; G[10] = 0u; G[11] = 0u; call_here(rt, ctx, 0x08B42A90u); G[5] = load16(G[18]); G[4] = G[19]; call_here(rt, ctx, 0x08B41F70u); } } else if (G[18] != 0u) { G[5] = load16(G[18]); G[4] = G[19]; call_here(rt, ctx, 0x08B41F70u); } G[4] = G[19]; call_here(rt, ctx, 0x08B402ACu); G[4] = G[19]; call_here(rt, ctx, 0x08B43A38u); G[4] = 1u; done: G[31] = word(rt, frame.at(0x70u)); G[19] = word(rt, frame.at(0x6Cu)); G[18] = word(rt, frame.at(0x68u)); G[17] = word(rt, frame.at(0x64u)); G[16] = word(rt, frame.at(0x60u)); G[2] = G[4]; } } }
// Word: stores the pair from 08B7DC1C at a1 when it is a valid entry (the word it returns is not 0x22); otherwise sets bit 2 of
// the flags word at a2. Does nothing at all when that flag is already set.
void func_08B61CDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 flags_address = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{31u, 0x28u}, {21u, 0x24u}, {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    ctx.gpr[2] = word(rt, flags_address) & 4u;
    ctx.gpr[4] = 0u;
    ctx.gpr[5] = 0u;
    if (ctx.gpr[2] != 0u) return;
    const u32 end = frame.at(0u);
    call_here(rt, ctx, 0x08B79794u);
    ctx.gpr[4] = ctx.gpr[2];
    call_here(rt, ctx, 0x08B7BBF4u);
    ctx.gpr[5] = 0x08CB5B14u;
    ctx.gpr[4] = 0u;
    const u32 scope = ctx.gpr[2];
    call_here(rt, ctx, 0x08B79794u);
    call_here(rt, ctx, 0x08B77D40u);
    put(rt, ctx.gpr[2], 0u);
    ctx.gpr[4] = object;
    ctx.gpr[5] = end;
    call_here(rt, ctx, 0x08B7DC1Cu);
    const u32 entry_lo = ctx.gpr[2];
    const u32 entry_hi = ctx.gpr[3];
    bool fail = true;
    if (object != word(rt, end)) {
        call_here(rt, ctx, 0x08B77D40u);
        const u32 kind = word(rt, ctx.gpr[2]);
        if (kind != 0x22u) {
            put(rt, out, entry_lo);
            put(rt, out + 4u, entry_hi);
            fail = false;
        }
    }
    if (fail) {
        ctx.gpr[2] = word(rt, flags_address) | 4u;
        put(rt, flags_address, ctx.gpr[2]);
    }
    ctx.gpr[5] = scope;
    ctx.gpr[4] = 0u;
    call_here(rt, ctx, 0x08B79794u);
    ctx.gpr[4] = scope;
    call_here(rt, ctx, 0x08B35254u);
}
// Word: stores the 0x08CC5EE0 vtable at the object and tears down its three arrays (at +0x148 down to +0x1CC, +0xC4 down to
// +0x148, +0x40 down to +0xC4): each record is 0x2C bytes, three entries per array, and the virtual method of each is called
// with the record in a0. Then a tail call to 08925F98.
void func_08BDD028(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); G[2] = 0x08CC5EE0u; put(rt, frame.at(0x14u), G[21]); G[21] = G[4] + 0x148u; put(rt, frame.at(8u), G[18]); G[18] = G[4]; put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(0x10u), G[20]); put(rt, frame.at(0xCu), G[19]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); put(rt, G[4], G[2]); auto destroy = [&](std::uint32_t vtable) { G[17] = vtable; G[19] = 3u; G[2] = word(rt, G[17]); do { G[16] -= 0x2Cu; G[19] -= 1u; G[3] = word(rt, G[2]); G[4] = G[16]; G[17] -= 0x2Cu; call_here(rt, ctx, G[3]); if (G[19] != 0u) G[2] = word(rt, G[17]); } while (G[19] != 0u); }; if (G[21] != 0u) { G[16] = G[4] + 0x1CCu; G[20] = G[18] + 0xC4u; if (G[21] != G[16]) { destroy(G[4] + 0x1A0u); G[20] = G[18] + 0xC4u; } } else G[20] = G[18] + 0xC4u; G[2] = G[18] + 0x40u; if (G[20] != 0u) { G[16] = G[21]; if (G[20] != G[21]) { destroy(G[18] + 0x11Cu); G[2] = G[18] + 0x40u; } } G[4] = G[18]; if (G[2] != 0u) { G[16] = G[20]; if (G[2] != G[20]) { destroy(G[18] + 0x98u); G[4] = G[18]; } } G[31] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08925F98u); } }
// 0x08BE0010 (a0 = the object; v0 = 1, the first call's result when both children are null, or the tail call's): stores the vtable
// 0x08CC6838 at +0 and runs 0x08B28DC4(object + 0x18), then releases two reference-counted children at +0x10 and +8 (the count at +4
// drops and at zero the virtual +8 runs, then the count at +8 drops and at zero the virtual +0xC runs). The second child's last virtual
// +0xC is the tail call 0x08BE0010(object), made after the frame is gone.
void func_08BE0010(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
    ctx.gpr[17] = self;  // the callees see s0 and s1
    ctx.gpr[2] = 0x08CC6838u;
    put(rt, self, 0x08CC6838u);
    call_set(rt, ctx, 0x08B28DC4u, {self + 0x18u});
    // drops the use count at `slot` and reports whether it reached zero (v0 = 1, as the delay slot of the `beqz` leaves it)
    const auto release = [&](u32 slot) {
        const u32 count = word(rt, slot);
        put(rt, slot, count - 1u);
        ctx.gpr[2] = 1u;
        return count == 1u;
    };
    // the child's virtual slot with the child in a0
    const auto call_virtual = [&](u32 child, u32 slot) { call_indirect(rt, ctx, word(rt, word(rt, child) + slot), {child}); };
    const u32 first = word(rt, self + 0x10u);
    ctx.gpr[16] = first;
    if (first != 0u && release(first + 0x4u)) {
        call_virtual(first, 0x8u);
        if (release(first + 0x8u)) call_virtual(first, 0xCu);
    }
    const u32 second = word(rt, self + 0x8u);
    ctx.gpr[16] = second;
    u32 tail_target = 0u;
    if (second != 0u && release(second + 0x4u)) {
        call_virtual(second, 0x8u);
        if (release(second + 0x8u)) tail_target = word(rt, word(rt, second) + 0xCu);
    }
    if (tail_target != 0u) tail_call(ctx, tail_target, {second});
}
// Word: when the header's count (+4) is positive, walks its 0x188-byte records: each live record (flag bytes +0x16 and +0x17)
// is visited through 08B37640 / 0885D480 (when its byte +4 is 0), 08862150 and 0885D5E0 (when that returns 0). Then 08B2E2B8
// (0x493E0), 088622CC and 0885E6E0 run; returns the value of 088622CC.
void func_0885CF00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); const std::uint32_t text = frame.at(0u); put(rt, frame.at(0x18u), G[18]); G[18] = G[4]; put(rt, frame.at(0x24u), G[31]); put(rt, frame.at(0x20u), G[20]); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x14u), G[17]); put(rt, frame.at(0x10u), G[16]); G[4] = word(rt, G[4]); G[2] = word(rt, G[4] + 4u); if (static_cast<std::int32_t>(G[2]) > 0) { G[17] = 0u; G[19] = 0u; G[20] = 0x08CA0000u; do { G[2] = word(rt, G[4]); G[16] = G[2] + G[19]; G[3] = load8(G[16] + 0x16u); bool visit = false; if (G[3] != 0u) { G[2] = load8(G[16] + 0x17u); visit = G[2] == 0u; } if (visit) { G[2] = sext(load8(G[16] + 4u), 8); G[6] = G[17]; G[4] = text; G[5] = 0x08C9F57Cu; if (G[2] == 0u) { call_here(rt, ctx, 0x08B37640u); G[4] = G[16]; G[5] = text; call_here(rt, ctx, 0x0885D480u); } G[4] = word(rt, G[18] + 4u); G[5] = G[17]; call_here(rt, ctx, 0x08862150u); G[4] = G[16]; if (G[2] == 0u) call_here(rt, ctx, 0x0885D5E0u); G[4] = word(rt, G[18]); } G[2] = word(rt, G[4] + 4u); G[17] += 1u; G[2] = static_cast<std::int32_t>(G[17]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[19] += 0x188u; } while (G[2] != 0u); } G[4] = 0x000493E0u; call_here(rt, ctx, 0x08B2E2B8u); G[4] = word(rt, G[18] + 4u); call_here(rt, ctx, 0x088622CCu); G[16] = G[2]; G[2] = word(rt, G[18]); G[4] = word(rt, G[18] + 4u); G[5] = 0u; G[6] = word(rt, G[2] + 0x10u); call_here(rt, ctx, 0x0885E6E0u); G[2] = G[16]; G[31] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Word: releases the two owned sub-objects at +4 and +0 (virtual +0x18 and +0x6C, then virtual +4, each slot cleared), and when
// bit 30 of the flag word at +0x24 is set, calls 0887B060 for each of the +0x2C entries (38 bytes apart, the count at +0xC),
// clears the count and the pointers at +4 / +8 and the bit.
void func_0887B0DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(4u), G[17]); G[17] = G[4]; put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(0u), G[16]); auto virtual_call = [&](std::uint32_t slot) { G[3] = word(rt, G[4]); G[2] = word(rt, G[3] + slot); call_here(rt, ctx, G[2]); }; auto drop = [&](std::uint32_t field, std::uint32_t slot) { G[4] = word(rt, G[17] + field); if (G[4] != 0u) { virtual_call(slot); G[4] = word(rt, G[17] + field); if (G[4] != 0u) virtual_call(4u); put(rt, G[17] + field, 0u); } }; drop(4u, 0x18u); drop(0u, 0x6Cu); G[2] = word(rt, G[17] + 0x24u); G[2] = (G[2] >> 30) & 1u; if (G[2] != 0u) { G[2] = word(rt, G[17] + 0xCu); G[3] = G[17] + 0xCu; if (static_cast<std::int32_t>(G[2]) > 0) { G[18] = 0u; G[16] = G[17] + 0x2Cu; do { G[4] = G[16]; call_here(rt, ctx, 0x0887B060u); G[2] = word(rt, G[17] + 0xCu); G[18] += 1u; G[2] = static_cast<std::int32_t>(G[18]) < static_cast<std::int32_t>(G[2]) ? 1u : 0u; G[16] += 0x38u; } while (G[2] != 0u); G[3] = G[17] + 0xCu; } put(rt, G[3] + 8u, 0u); put(rt, G[3] + 4u, 0u); G[2] = word(rt, G[17] + 0x24u); put(rt, G[17] + 0xCu, 0u); G[2] &= ~(1u << 30); put(rt, G[17] + 0x24u, G[2]); } G[31] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// Word: when the flag byte at object+0x18 is clear and at least 0x21 bytes are free in the block (object+4 - object+0xC), copies
// 32 bytes from the unaligned source a1 to object's buffer (object+0) at the write pointer, advances the count and the pointer,
// and returns 1; when less than 0x20 bytes remain it flushes through 08894EC4. Returns 0 otherwise.
void func_08894F64(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    u32 copied = 0u;
    if (load8(object + 0x18u) == 0u) {
        const auto unaligned = [&](u32 at) {
            return load8(at) | (load8(at + 1u) << 8) | (load8(at + 2u) << 16) | (static_cast<u32>(load8(at + 3u)) << 24);
        };
        const auto put_unaligned = [&](u32 at, u32 value) {
            for (unsigned i = 0; i < 4u; ++i) store8(at + i, value >> (8u * i));
        };
        const u32 record = word(rt, object + 0xCu);
        u32 room = word(rt, object + 4u) - record;
        if (static_cast<s32>(room) >= 0x21) {
            static constexpr std::uint8_t regs[8] = {3, 5, 6, 7, 8, 9, 10, 11};
            u32 values[8];
            for (unsigned i = 0; i < 8u; ++i) values[i] = unaligned(source + 4u * i);
            for (unsigned i = 0; i < 8u; ++i) ctx.gpr[regs[i]] = values[i];
            const u32 base = record + word(rt, object);
            for (unsigned i = 0; i < 8u; ++i) put_unaligned(base + 4u * i, values[i]);
            copied = 1u;
            const u32 count = word(rt, object + 8u);
            const u32 next = word(rt, object + 0xCu) + 0x20u;
            put(rt, object + 8u, count + 1u);
            put(rt, object + 0xCu, next);
            room = word(rt, object + 4u) - next;
        }
        if (static_cast<s32>(room) < 0x20) {
            put(rt, object + 0x10u, word(rt, object + 8u));
            call_here(rt, ctx, 0x08894EC4u);
        }
    }
    ctx.gpr[2] = copied;
}
// Word: waits 10 ms once (08B2E2B8), then for the two slots that the object's head (+4) and its next link (word at the object)
// point to, when the slot is live and its ready flag +0x521 is set: clears the counter at +0x50C, waits 500 ms while +0x508 is 1,
// runs the virtual +0xC of the first member, 088EEEB0 / 088ECB14 / 088ED6F4 on the slot, clears +0x530 and +0x525, runs
// 08B08D54 / 08B08D84 / 08B09040 on the member at +0xA8, and clears the flag +0x521. Ends in a tail call to 08B09918.
void func_088E57CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x20u); put(rt, frame.at(0xCu), G[19]); G[19] = G[4]; G[4] = 0x2710u; put(rt, frame.at(0x14u), G[21]); G[21] = 1u; put(rt, frame.at(0x10u), G[20]); G[20] = 0u; put(rt, frame.at(4u), G[17]); G[17] = 2u; put(rt, frame.at(0u), G[16]); put(rt, frame.at(0x18u), G[31]); put(rt, frame.at(8u), G[18]); call_here(rt, ctx, 0x08B2E2B8u); G[16] = word(rt, G[19] + 4u); do { if (G[16] != 0u && load8(G[16] + 0x521u) != 0u) { put(rt, G[16] + 0x50Cu, G[20]); G[2] = word(rt, G[16] + 0x508u); if (G[2] == G[21]) { G[18] = 1u; do { G[4] = 0x1F4u; call_here(rt, ctx, 0x08B2E2B8u); G[2] = word(rt, G[16] + 0x508u); } while (G[2] == G[18]); } G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); G[4] = word(rt, G[16] + 0x118u); call_here(rt, ctx, 0x088EEEB0u); G[5] = G[2]; G[4] = G[16]; call_here(rt, ctx, 0x088ECB14u); G[5] = 0u; G[4] = G[16]; call_here(rt, ctx, 0x088ED6F4u); G[4] = word(rt, G[16] + 0xA8u); put(rt, G[16] + 0x530u, 0u); store8(G[16] + 0x525u, 0u); call_here(rt, ctx, 0x08B08D54u); G[5] = 0u; G[4] = word(rt, G[16] + 0xA8u); call_here(rt, ctx, 0x08B08D84u); G[4] = word(rt, G[16] + 0xA8u); G[5] = 0u; call_here(rt, ctx, 0x08B09040u); store8(G[16] + 0x521u, 0u); } else if (G[16] != 0u) G[2] = load8(G[16] + 0x521u); G[17] -= 1u; G[16] = word(rt, G[19]); } while (G[17] != 0u); call_here(rt, ctx, 0x08B0979Cu); G[4] = G[2]; G[31] = word(rt, frame.at(0x18u)); G[21] = word(rt, frame.at(0x14u)); G[20] = word(rt, frame.at(0x10u)); G[19] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } jump(ctx, 0x08B09918u); } }
// Word: writes the header text (a1, or the default string when a1 is 0) and a fixed string into the object's block at +0xC,
// clears the running total at +4 and adds up: 44 calls to 0893769C, then the bytes of the string at 0x08CDDEF1 (up to the
// closing 0x2C) through 08937574, then 08937460, 08937098 and 089371B0, each result added to the total stored at +4.
void func_089377C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); put(rt, frame.at(4u), G[17]); G[2] = G[5]; G[17] = G[4]; put(rt, frame.at(0xCu), G[31]); put(rt, frame.at(8u), G[18]); put(rt, frame.at(0u), G[16]); if (G[5] == 0u) G[2] = 0x08CA21A8u; G[16] = G[17] + 0xCu; G[4] = G[16]; G[5] = G[2]; call_here(rt, ctx, 0x08B7B9ACu); G[5] = 0x08CA221Cu; G[4] = G[16]; call_here(rt, ctx, 0x08B7B9ACu); G[16] = 0u; put(rt, G[17] + 4u, 0u); G[18] = 0x2Cu; auto add = [&]() { G[3] = word(rt, G[17] + 4u); G[2] += G[3]; put(rt, G[17] + 4u, G[2]); }; do { G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x0893769Cu); G[3] = word(rt, G[17] + 4u); G[16] += 1u; G[2] += G[3]; put(rt, G[17] + 4u, G[2]); } while (G[16] != G[18]); G[2] = 0x08CE0000u; G[5] = sext(load8(0x08CDDEF0u), 8); G[3] = 0x2Cu; if (G[5] != G[3]) { G[16] = 0x08CDDEF1u; G[18] = 0x2Cu; do { G[4] = G[17]; call_here(rt, ctx, 0x08937574u); add(); G[5] = sext(load8(G[16]), 8); G[16] += 1u; } while (G[5] != G[18]); } G[4] = G[17]; call_here(rt, ctx, 0x08937460u); G[4] = G[17]; add(); call_here(rt, ctx, 0x08937098u); G[4] = G[17]; add(); call_here(rt, ctx, 0x089371B0u); add(); G[31] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// Word: makes a fresh record (08955300 returns it) with scale 1.0 at +0x5C, cleared fields at +0xA4..+0xB9, then reads the
// block at the object's pointer +0x64 (08895EA38 / 08895EA44 tests) and sets the record's +0x5C, +0xB0, +0xB9 from it.
void func_08940A98(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x10u); auto &F = ctx.fpr; put(rt, frame.at(8u), G[18]); put(rt, frame.at(4u), G[17]); put(rt, frame.at(0u), G[16]); put(rt, frame.at(0xCu), G[31]); G[16] = G[4]; call_here(rt, ctx, 0x08955300u); G[1] = 0x3F800000u; F[0] = std::bit_cast<float>(G[1]); put_float(rt, G[2] + 0x5Cu, F[0]); G[17] = G[2]; put(rt, G[2] + 0xA4u, 0u); put_float(rt, G[2] + 0xA8u, F[0]); put(rt, G[2] + 0xB4u, 0u); store8(G[2] + 0xB9u, 0u); store8(G[2] + 0xB8u, 0u); put(rt, G[2] + 0xACu, 0u); put(rt, G[2] + 0xB0u, 0u); G[16] = word(rt, G[16]); G[18] = G[16] + 0x64u; G[4] = G[18]; call_here(rt, ctx, 0x0895EA38u); G[4] = G[18]; if (G[2] != 0u) { F[0] = float_at(rt, G[16] + 0x64u); put_float(rt, G[17] + 0xB4u, F[0]); call_here(rt, ctx, 0x0895EA44u); if (G[2] == 0u) { F[1] = float_at(rt, G[17] + 0xB4u); F[0] = 0.0f; if (F[1] < F[0]) { G[2] = 0xFFFFFFC1u; store8(G[17] + 0xB9u, G[2]); } else store8(G[17] + 0xB9u, 0u); } F[1] = float_at(rt, G[18] + 4u); G[1] = 0x3F800000u; F[0] = std::bit_cast<float>(G[1]); F[0] = F[0] - F[1]; put_float(rt, G[17] + 0x5Cu, F[0]); } G[4] = G[18]; call_here(rt, ctx, 0x0895EA44u); F[0] = 0.0f; if (G[2] != 0u) { F[1] = float_at(rt, G[18] + 0x50u); put_float(rt, G[17] + 0xB0u, F[1]); if (F[1] < F[0]) { G[2] = 0xFFFFFFC1u; store8(G[17] + 0xB9u, G[2]); } else store8(G[17] + 0xB9u, 0u); F[2] = float_at(rt, G[18] + 0x54u); G[1] = 0x3F800000u; F[0] = std::bit_cast<float>(G[1]); F[1] = float_at(rt, G[17] + 0x5Cu); F[0] = F[0] - F[2]; F[1] = psp_mul(F[1], F[0]); put_float(rt, G[17] + 0x5Cu, F[1]); } G[31] = word(rt, frame.at(0xCu)); G[18] = word(rt, frame.at(8u)); G[17] = word(rt, frame.at(4u)); G[16] = word(rt, frame.at(0u)); } } }
// 0x08946C70 (a0 = the object): four records 0x70 bytes apart are set up — 0x08955300(object, index) gives each one, its floats at +0x30 and +0x2C squared and
// summed into 0x08B49D7C (with f12; the object in a0 as the original leaves it). Above 2.7778 the result at the record's +0x70 is 1.0, otherwise it is 0.0 when
// the sum is at most 0.2778 and (sum - 0.2778) * 0.4 above it. A non-zero value runs 0x08B4A430 (with f12 = -the record's +0x2C, f13 = its +0x30) and its
// answer goes to the record's +0x28, else 0.0 does.
void func_08946C70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame,
                         {{20u, 0x10u}, {19u, 0xCu}, {17u, 0x4u}, {55u, 0x2Cu}, {54u, 0x28u}, {31u, 0x14u}, {18u, 0x8u}, {16u, 0x0u}, {53u, 0x24u}, {52u, 0x20u}});
    ctx.gpr[20] = 4u;
    ctx.gpr[19] = self;
    ctx.gpr[17] = 0u;
    ctx.fpr[23] = std::bit_cast<float>(0x3ECCCCCDu);
    ctx.fpr[22] = std::bit_cast<float>(0x4031C71Du);
    do {
        const u32 record = call_set(rt, ctx, 0x08955300u, {self, ctx.gpr[17]});
        const u32 pair = record + 0x70u;
        ctx.gpr[18] = pair;
        ctx.gpr[16] = record;
        ctx.fpr[21] = float_at(rt, record + 0x30u);
        ctx.fpr[20] = float_at(rt, record + 0x2Cu);
        const float first = psp_mul(ctx.fpr[21], ctx.fpr[21]);
        const float second = psp_mul(ctx.fpr[20], ctx.fpr[20]);
        ctx.gpr[17] += 1u;
        ctx.fpr[12] = second + first;
        call_set(rt, ctx, 0x08B49D7Cu, {self});
        const bool far = ctx.fpr[22] <= ctx.fpr[0];
        ctx.fpr[4] = std::bit_cast<float>(0x3E8E38E4u);
        ctx.fpr[12] = -ctx.fpr[20];
        ctx.fpr[2] = 0.0f;
        ctx.fpr[1] = 1.0f;
        ctx.fpr[13] = ctx.fpr[21];
        if (!far) {
            const bool near = ctx.fpr[0] <= ctx.fpr[4];
            ctx.fpr[3] = ctx.fpr[0] - ctx.fpr[4];
            ctx.fpr[1] = ctx.fpr[2];
            if (!near) ctx.fpr[1] = psp_mul(ctx.fpr[3], ctx.fpr[23]);
        }
        put_float(rt, pair, ctx.fpr[1]);
        if (!(ctx.fpr[1] == ctx.fpr[2])) {
            call_set(rt, ctx, 0x08B4A430u, {});
            ctx.fpr[2] = ctx.fpr[0];
        }
        put_float(rt, ctx.gpr[16] + 0x28u, ctx.fpr[2]);
    } while (ctx.gpr[17] != ctx.gpr[20]);
}
// Word: with a nonzero third argument, builds a record in the frame through 089BB6C0, 08969244, 089E5E90 and 089E5D98, runs
// 0896A35C on its member, and releases the temporaries (08A5B9EC); with a zero third argument it does the same chain through
// 08969188 and 089E5E90 with a fixed string, and releases the frame temporary.
void func_089E6050(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); G[2] = G[6]; put(rt, frame.at(0x10u), G[16]); G[16] = frame.at(8u); G[7] = 0u; put(rt, frame.at(0x20u), G[20]); G[6] = 0u; G[20] = frame.at(4u); put(rt, frame.at(0x1Cu), G[19]); G[19] = frame.at(0xCu); put(rt, frame.at(0x18u), G[18]); G[18] = G[5]; G[5] = G[2]; put(rt, frame.at(0x14u), G[17]); G[17] = G[4]; G[4] = G[16]; put(rt, frame.at(0x24u), G[31]); if (G[2] != 0u) { call_here(rt, ctx, 0x089BB6C0u); G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x08969244u); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[17]; G[5] = G[18]; G[6] = G[19]; call_here(rt, ctx, 0x089E5E90u); G[4] = G[20]; G[5] = G[17]; call_here(rt, ctx, 0x089E5D98u); G[16] = word(rt, frame.at(4u)); G[4] = 0x08CA7A08u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[8] = G[17] + 0x164u; G[4] = G[16]; G[5] = 0u; G[6] = 0u; G[7] = G[17] + 0x160u; call_here(rt, ctx, 0x0896A35Cu); G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); } else { G[5] = 0x08CF6ED8u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08969188u); G[4] = G[17]; G[5] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x089E5E90u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[31] = word(rt, frame.at(0x24u)); G[20] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }
// Word: sets up the object's +0x54 / +0x48 / +0x50 / +0x4C / +0x1BC fields from the rate word at +0x1B8, allocates a block
// (08B2B4D8, 0x40) of the computed size, clears it (08B36018), carves two sub-ranges with 08B24D20, stores the start at
// +0x58, runs 08ACCF00 on the block and tail-calls 08ACCF90 with 0x80, 0 and 0x2000.
void func_08A12E88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    put(rt, object + 0x54u, 0x110u);
    const u32 rate = word(rt, object + 0x1B8u);
    const u32 first_offset = ((rate << 2) + (rate << 4) + 0x3Fu) & ~0x3Fu;
    const u32 tail_offset = (rate << 15) + (rate << 19);
    const u32 total = first_offset + tail_offset + 0x00100400u;
    put(rt, object + 0x48u, 0x1E0u);
    put(rt, object + 0x50u, 0x200u);
    put(rt, object + 0x4Cu, 0x110u);
    put(rt, object + 0x1BCu, 0x00088000u);
    ctx.gpr[4] = 0x40u;
    ctx.gpr[5] = total;
    call_here(rt, ctx, 0x08B2B4D8u);
    put(rt, object + 0x44u, ctx.gpr[2]);
    ctx.gpr[4] = ctx.gpr[2];
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = total;
    call_here(rt, ctx, 0x08B36018u);
    const u32 block = word(rt, object + 0x44u);
    const u32 first_chunk = block + first_offset;
    const u32 second_chunk = first_chunk + tail_offset;
    ctx.gpr[4] = object + 0x5Cu;
    ctx.gpr[5] = block;
    ctx.gpr[6] = 0x14u;
    ctx.gpr[7] = word(rt, object + 0x1B8u);
    call_here(rt, ctx, 0x08B24D20u);
    put(rt, object + 0x58u, first_chunk);
    ctx.gpr[4] = object + 0xA0u;
    ctx.gpr[5] = second_chunk;
    ctx.gpr[6] = 0x2008u;
    ctx.gpr[7] = 0x80u;
    call_here(rt, ctx, 0x08B24D20u);
    ctx.gpr[4] = block;
    ctx.gpr[5] = word(rt, object + 0x1B8u);
    ctx.gpr[6] = word(rt, object + 0x58u);
    ctx.gpr[7] = word(rt, object + 0x1BCu);
    call_here(rt, ctx, 0x08ACCF00u);
    ctx.gpr[4] = second_chunk;
    ctx.gpr[5] = 0x80u;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0x2000u;
    jump(ctx, 0x08ACCF90u);
}
// Word: resets the object's block (08B36018 over 0x600 bytes), stores the table entry for the index at 0x08D69524 (12 known
// values, 0 when out of range) at +4, calls 08B2ED74 for the record at +8, stores 0x600 at +0 and four 08B2E314 results at
// +0xC, +0x10, +0x14, +0x18. Returns the last callee's v0.
void func_08A1CDBC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    ctx.gpr[5] = 0u;
    ctx.gpr[6] = 0x600u;
    call_here(rt, ctx, 0x08B36018u);
    const u32 index = word(rt, 0x08D69524u);
    u32 kind = 0u;
    if (index < 0xDu) {
        const u32 entry = 0x08C8E464u + (index << 2);
        kind = entry;
        switch (word(rt, entry)) {
        case 0x08A1CE08u: kind = 0xBu; break;
        case 0x08A1CE10u: kind = 0u; break;
        case 0x08A1CE18u: kind = 1u; break;
        case 0x08A1CE20u: kind = 2u; break;
        case 0x08A1CE28u: kind = 3u; break;
        case 0x08A1CE30u: kind = 4u; break;
        case 0x08A1CE38u: kind = 5u; break;
        case 0x08A1CE40u: kind = 6u; break;
        case 0x08A1CE48u: kind = 7u; break;
        case 0x08A1CE50u: kind = 8u; break;
        case 0x08A1CE58u: kind = 9u; break;
        case 0x08A1CE60u: kind = 0xAu; break;
        default: break;
        }
    }
    put(rt, object + 4u, kind);
    ctx.gpr[5] = object + 8u;
    ctx.gpr[4] = 9u;
    call_here(rt, ctx, 0x08B2ED74u);
    put(rt, object, 0x600u);
    static constexpr u32 calls[4][3] = {{5u, 0xFFFFFFFFu, 0xCu}, {3u, 2u, 0x10u}, {3u, 0u, 0x14u}, {6u, 0xFFFFFFFFu, 0x18u}};
    for (const auto &call : calls) {
        ctx.gpr[4] = call[0];
        ctx.gpr[5] = call[1];
        call_here(rt, ctx, 0x08B2E314u);
        put(rt, object + call[2], ctx.gpr[2]);
    }
}
// Word: with the frame's scratch buffers (sp+4, sp+0x10, sp+0x14), runs 08A431F8, 08A5BB7C when the first member is null,
// 08B855E0, 08B88F44, 08A40C24 and 08C1C1A8 on the object's member at +0x2C, stores the results in the frame, releases the
// buffers (08A5B9EC, and 08B60804 / 08B8542C for the block at the header word).
void func_08A43288(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x50u); put(rt, frame.at(0x40u), G[20]); G[20] = frame.at(4u); put(rt, frame.at(0x3Cu), G[19]); G[19] = G[4] + 0x2Cu; G[4] = G[20]; put(rt, frame.at(0x48u), G[22]); G[22] = frame.at(0x14u); put(rt, frame.at(0x44u), G[21]); G[21] = frame.at(0x10u); put(rt, frame.at(0x38u), G[18]); G[18] = G[5]; put(rt, frame.at(0x34u), G[17]); put(rt, frame.at(0x30u), G[16]); put(rt, frame.at(0x4Cu), G[31]); G[17] = G[6]; call_here(rt, ctx, 0x08A431F8u); G[4] = 0x08CADBFCu; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16] + 0x44u; G[5] = G[17]; call_here(rt, ctx, 0x08B855E0u); G[5] = G[18]; G[4] = G[21]; call_here(rt, ctx, 0x08B88F44u); G[4] = G[22]; G[5] = G[20]; call_here(rt, ctx, 0x08A40C24u); G[5] = G[21]; G[4] = G[19]; call_here(rt, ctx, 0x08C1C1A8u); put(rt, frame.at(0x24u), G[3]); G[4] = G[22]; G[3] = load8(frame.at(0x24u)); put(rt, frame.at(8u), G[2]); store8(frame.at(0xCu), G[3]); put(rt, frame.at(0x20u), G[2]); call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, frame.at(0x10u)); G[2] = 0x08D74FD0u; G[5] = 0xFFFFFFFFu; G[16] = G[3] - 0xCu; G[4] = G[3] - 4u; if (G[16] != G[2]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[20]; call_here(rt, ctx, 0x08A5B9ECu); G[31] = word(rt, frame.at(0x4Cu)); G[22] = word(rt, frame.at(0x48u)); G[21] = word(rt, frame.at(0x44u)); G[20] = word(rt, frame.at(0x40u)); G[19] = word(rt, frame.at(0x3Cu)); G[18] = word(rt, frame.at(0x38u)); G[17] = word(rt, frame.at(0x34u)); G[16] = word(rt, frame.at(0x30u)); } } }
// Word: when the count (a1) is positive, calls a virtual method (+0x3C of the first member, when count >= 2, and +0xC of the
// second member) on the array at a2, passes the results on to 08B0F06C and 08A85B1C, releases the object's old member
// (08A5BAD8 when it is not the temporary) and the temporary through 08A5B9EC, and frees the block 08B60804 / 08B8542C.
// Does nothing when the count is not positive.
void func_08A4B830(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 array = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    if (static_cast<s32>(count) <= 0) return;
    const auto member = [&](u32 slot) {
        const u32 value = word(rt, slot);
        if (value == 0u) {
            ctx.gpr[4] = 0x08CAED38u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        return value;
    };
    u32 first_handled = 0u;
    if (static_cast<s32>(count) >= 2) {
        const u32 first = member(array + 4u);
        const u32 method = word(rt, word(rt, first) + 0x3Cu);
        ctx.gpr[2] = method;
        ctx.gpr[4] = first;
        call_here(rt, ctx, method);
        first_handled = ctx.gpr[2] != 0u ? 1u : 0u;
    }
    const u32 second = member(array);
    const u32 method2 = word(rt, word(rt, second) + 0xCu);
    const u32 out = frame.at(4u);
    ctx.gpr[5] = second;
    ctx.gpr[4] = frame.at(8u);
    call_here(rt, ctx, method2);
    ctx.gpr[4] = word(rt, frame.at(8u));
    ctx.gpr[5] = first_handled;
    call_here(rt, ctx, 0x08B0F06Cu);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = out;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[5] = word(rt, out);
    if (object != out) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = out;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = word(rt, frame.at(8u));
    const u32 block = ctx.gpr[4] - 0xCu;
    if (block != 0x08D74FD0u) {
        ctx.gpr[4] -= 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = block;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
}
// Word: when the count (a1) is positive, calls a virtual method (+0x3C of the first member, when count >= 2, and +0xC of the
// second member) on the array at a2, passes the results on to 08B0F0E8 and 08A85B1C, releases the object's old member
// (08A5BAD8 when it is not the temporary) and the temporary through 08A5B9EC, and frees the block 08B60804 / 08B8542C.
// Does nothing when the count is not positive.
void func_08A4B940(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 count = ctx.gpr[5];
    const u32 array = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    if (static_cast<s32>(count) <= 0) return;
    const auto member = [&](u32 slot) {
        const u32 value = word(rt, slot);
        if (value == 0u) {
            ctx.gpr[4] = 0x08CAED38u;
            call_here(rt, ctx, 0x08A5BB7Cu);
        }
        return value;
    };
    u32 first_handled = 0u;
    if (static_cast<s32>(count) >= 2) {
        const u32 first = member(array + 4u);
        const u32 method = word(rt, word(rt, first) + 0x3Cu);
        ctx.gpr[2] = method;
        ctx.gpr[4] = first;
        call_here(rt, ctx, method);
        first_handled = ctx.gpr[2] != 0u ? 1u : 0u;
    }
    const u32 second = member(array);
    const u32 method2 = word(rt, word(rt, second) + 0xCu);
    const u32 out = frame.at(4u);
    ctx.gpr[5] = second;
    ctx.gpr[4] = frame.at(8u);
    call_here(rt, ctx, method2);
    ctx.gpr[4] = word(rt, frame.at(8u));
    ctx.gpr[5] = first_handled;
    call_here(rt, ctx, 0x08B0F0E8u);
    ctx.gpr[5] = ctx.gpr[2];
    ctx.gpr[4] = out;
    call_here(rt, ctx, 0x08A85B1Cu);
    ctx.gpr[5] = word(rt, out);
    if (object != out) {
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08A5BAD8u);
    }
    ctx.gpr[4] = out;
    call_here(rt, ctx, 0x08A5B9ECu);
    ctx.gpr[4] = word(rt, frame.at(8u));
    const u32 block = ctx.gpr[4] - 0xCu;
    if (block != 0x08D74FD0u) {
        ctx.gpr[4] -= 4u;
        ctx.gpr[5] = 0xFFFFFFFFu;
        call_here(rt, ctx, 0x08B60804u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) {
            ctx.gpr[4] = block;
            ctx.gpr[5] = frame.at(0u);
            call_here(rt, ctx, 0x08B8542Cu);
        }
    }
}
// Word: walks the object's list (nodes linked at +0x14, sentinel at object+0xC): each node's virtual +4 runs, then 08B5F100
// steps to the next node until the sentinel is reached; then the list head at +8 is reset through 08C3295C and 08C32A04, the
// inner block at +0x20 is set up, the triple at +0x38 / +0x3C / +0x40 goes to 08C2FBF8 and the byte count it leaves is freed
// through 08A5BC54.
void func_08AA97D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x30u); const std::uint32_t local = frame.at(0u); put(rt, frame.at(0x1Cu), G[19]); put(rt, frame.at(0x18u), G[18]); G[18] = G[4] + 8u; put(rt, frame.at(0x14u), G[17]); G[17] = G[4] + 0xCu; put(rt, frame.at(0x20u), G[31]); put(rt, frame.at(0x10u), G[16]); G[2] = word(rt, G[18] + 0xCu); G[19] = G[4]; if (G[2] != G[17]) { G[16] = G[2]; G[2] = word(rt, G[2] + 0x14u); do { G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[4] = G[16]; call_here(rt, ctx, 0x08B5F100u); G[16] = G[2]; if (G[17] == G[16]) break; G[2] = word(rt, G[2] + 0x14u); } while (true); } G[5] = word(rt, G[18] + 8u); G[4] = G[18]; G[16] = G[19] + 0x20u; call_here(rt, ctx, 0x08C3295Cu); put(rt, G[18] + 0x10u, G[17]); G[4] = G[16]; put(rt, G[18] + 0x14u, 0u); put(rt, G[18] + 0xCu, G[17]); put(rt, G[18] + 8u, 0u); G[5] = word(rt, G[16] + 8u); call_here(rt, ctx, 0x08C32A04u); G[2] = G[19] + 0x24u; put(rt, G[16] + 0x10u, G[2]); G[6] = local; put(rt, G[16] + 0x14u, 0u); put(rt, G[16] + 0xCu, G[2]); put(rt, G[16] + 8u, 0u); G[2] = word(rt, G[19] + 0x38u); G[3] = word(rt, G[19] + 0x3Cu); G[7] = word(rt, G[19] + 0x40u); put(rt, G[19] + 0x38u, 0u); G[4] = G[2]; G[5] = G[3]; put(rt, G[19] + 0x40u, 0u); put(rt, G[19] + 0x3Cu, 0u); put(rt, local + 4u, G[2]); put(rt, local + 0xCu, G[7]); put(rt, local + 8u, G[3]); call_here(rt, ctx, 0x08C2FBF8u); G[4] = word(rt, local + 4u); G[2] = word(rt, local + 0xCu); G[2] -= G[4]; G[2] = sra(G[2], 2); if (G[4] != 0u) { G[5] = G[2] << 2; G[6] = 4u; call_here(rt, ctx, 0x08A5BC54u); } G[31] = word(rt, frame.at(0x20u)); G[19] = word(rt, frame.at(0x1Cu)); G[18] = word(rt, frame.at(0x18u)); G[17] = word(rt, frame.at(0x14u)); G[16] = word(rt, frame.at(0x10u)); } } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_255
} // namespace gt::game

#define HOT255(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_255::name, gt::ReturnKind::kind)
// HOT255(0x08AAF720u, func_08AAF720, Word);  // no comparable synthetic case yet
HOT255(0x08B0D678u, func_08B0D678, Float);
// HOT255(0x08B44698u, func_08B44698, Word);  // no comparable synthetic case yet
HOT255(0x08B61CDCu, func_08B61CDC, Word);
// HOT255(0x08BDD028u, func_08BDD028, Word);  // no comparable synthetic case yet
HOT255(0x08BE0010u, func_08BE0010, Word);
// HOT255(0x0885CF00u, func_0885CF00, Word);  // no comparable synthetic case yet
// HOT255(0x0887B0DCu, func_0887B0DC, Word);  // no comparable synthetic case yet
HOT255(0x08894F64u, func_08894F64, Word);
// HOT255(0x088E57CCu, func_088E57CC, Word);  // no comparable synthetic case yet
// HOT255(0x089377C4u, func_089377C4, Word);  // no comparable synthetic case yet
HOT255(0x08940A98u, func_08940A98, Word);
HOT255(0x08946C70u, func_08946C70, Word);
HOT255(0x089E6050u, func_089E6050, Word);
HOT255(0x08A12E88u, func_08A12E88, Word);
HOT255(0x08A1CDBCu, func_08A1CDBC, Word);
// HOT255(0x08A43288u, func_08A43288, Word);  // no comparable synthetic case yet
HOT255(0x08A4B830u, func_08A4B830, Word);
HOT255(0x08A4B940u, func_08A4B940, Word);
// HOT255(0x08AA97D4u, func_08AA97D4, Word);  // no comparable synthetic case yet
