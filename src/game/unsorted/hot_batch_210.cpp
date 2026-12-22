// Hot batch 210: forty-five-instruction functions no route reaches, written by hand from `tools.disasm` and verified by
// synthetic cases (calls that set up an argument or adjust the result, guarded tail calls, fills and copies, copy loops and calls that keep a0 in s0).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace hot_batch_210 {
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
// A `jal` with a0.. loaded from `arguments` first (the registers the original sets before it); v0 / v1 / f0 as the callee left them.
u32 call_args(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// A `lw v0, slot(vtable); jalr v0` call: v0 holds the target when the callee starts.
u32 call_virtual(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = target;
    call_here(rt, ctx, target);
    return ctx.gpr[2];
}
// Reads one 32-bit value from the stream object a1 (its virtual +8 gets the descriptor at frame + 8, whose tag is `tag`, whose value
// slot is frame + 4 and whose temporary string is at frame + 0xC, empty to begin with), releases the descriptor's string (the empty
// representation 0x08D74FD0 is shared: 0x08B60804 drops a reference at data - 4, 0x08B8542C frees the representation at zero or below)
// and returns what the slot holds. Seventeen wrappers store it into the object a0, as a float, a word or a halfword.
u32 extract_value(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 tag) {
    GuestFrame frame(ctx, 0x30u);
    constexpr u32 kEmptyRepresentation = 0x08D74FD0u;
    const u32 stream = ctx.gpr[5];
    const u32 value_slot = frame.at(4u);
    const u32 descriptor = frame.at(8u);
    const u32 vtable = word(rt, stream);
    put(rt, frame.at(0xCu), kEmptyRepresentation + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), value_slot);
    put(rt, descriptor, tag);
    call_virtual(rt, ctx, word(rt, vtable + 8u), {stream, descriptor, vtable});
    const u32 data = word(rt, frame.at(0xCu));
    const u32 representation = data - 0xCu;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, descriptor, 0x08CCD990u);
    if (representation != kEmptyRepresentation) {
        const s32 remaining = static_cast<s32>(call_args(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu}));
        if (remaining <= 0) call_args(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
    }
    return word(rt, value_slot);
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

void func_08973898(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD9F0u);
    ctx.fpr[0] = std::bit_cast<float>(value);
    put(rt, self + 0xC4u, value);
}
// 0x089857C4: calls slot +8 of the object a1 with out-pointer sp+8 = 0x08CCD978; then, unless (word at sp+0xC) - 0xC is the
// list head 0x08D74FD0, calls 0x08B60804 and (when that is <= 0) 0x08B8542C; stores the word at sp+4 at self+0xC8.
void func_089857C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}});
    const u32 head = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    ctx.gpr[16] = head;
    ctx.gpr[18] = self;
    put(rt, frame.at(0xCu), head + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), frame.at(4u));
    put(rt, frame.at(8u), 0x08CCD978u);
    const u32 vtable = word(rt, item);
    ctx.gpr[2] = word(rt, vtable + 8u);
    ctx.gpr[3] = frame.at(4u);
    ctx.gpr[4] = item;
    ctx.gpr[5] = frame.at(8u);
    ctx.gpr[6] = vtable;
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 found = word(rt, frame.at(0xCu));
    ctx.gpr[3] = found;
    ctx.gpr[17] = found - 0xCu;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(8u), 0x08CCD990u);
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = found - 4u;
    if (ctx.gpr[17] != head) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = ctx.gpr[17];
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.gpr[2] = word(rt, frame.at(4u));
    put(rt, self + 0xC8u, ctx.gpr[2]);
}
void func_0899B5DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = sext(extract_value(rt, ctx, 0x08CCD978u), 16u);
    ctx.gpr[2] = value;
    store16(self + 0x124u, value);
}
void func_08985238(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD9F0u);
    ctx.fpr[0] = std::bit_cast<float>(value);
    put(rt, self + 0x48u, value);
}
void func_089E44A4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD9F0u);
    ctx.fpr[0] = std::bit_cast<float>(value);
    put(rt, self + 0x1E0u, value);
}
// 0x089E4558: as 0x089857C4 with out-pointer word 0x08CCD9F0; stores the float at sp+4 at self+0x1E4.
void func_089E4558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD9F0u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } ctx.fpr[0] = float_at(rt, frame.at(4u)); put_float(rt, G[18] + 0x1E4u, ctx.fpr[0]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x089E4854: as 0x089E4558 (out-pointer word 0x08CCD9F0); stores the float at sp+4 at self+0x1E4.
void func_089E4854(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD9F0u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } ctx.fpr[0] = float_at(rt, frame.at(4u)); put_float(rt, G[18] + 0x1E4u, ctx.fpr[0]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x089F059C: as 0x089E4558; stores the float at sp+4 at self+0x250.
void func_089F059C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD9F0u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } ctx.fpr[0] = float_at(rt, frame.at(4u)); put_float(rt, G[18] + 0x250u, ctx.fpr[0]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_089F0650(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD9F0u);
    ctx.fpr[0] = std::bit_cast<float>(value);
    put(rt, self + 0x24Cu, value);
}
void func_089F0704(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD9F0u);
    ctx.fpr[0] = std::bit_cast<float>(value);
    put(rt, self + 0x248u, value);
}
// 0x089F07B8: as 0x089E4558; stores the float at sp+4 at self+0x234.
void func_089F07B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}});
    const u32 head = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    ctx.gpr[16] = head;
    ctx.gpr[18] = self;
    put(rt, frame.at(0xCu), head + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), frame.at(4u));
    put(rt, frame.at(8u), 0x08CCD9F0u);
    const u32 vtable = word(rt, item);
    ctx.gpr[2] = word(rt, vtable + 8u);
    ctx.gpr[3] = frame.at(4u);
    ctx.gpr[4] = item;
    ctx.gpr[5] = frame.at(8u);
    ctx.gpr[6] = vtable;
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 found = word(rt, frame.at(0xCu));
    ctx.gpr[3] = found;
    ctx.gpr[17] = found - 0xCu;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(8u), 0x08CCD990u);
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = found - 4u;
    if (ctx.gpr[17] != head) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = ctx.gpr[17];
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.fpr[0] = float_at(rt, frame.at(4u));
    put_float(rt, self + 0x234u, ctx.fpr[0]);
}
void func_089F0920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD9F0u);
    ctx.fpr[0] = std::bit_cast<float>(value);
    put(rt, self + 0x254u, value);
}
// 0x08985C60: as 0x089857C4; stores the word at sp+4 at self+0xE0.
void func_08985C60(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[3] = frame.at(4u); G[18] = G[4]; G[4] = G[5]; G[6] = word(rt, G[5]); put(rt, frame.at(0xCu), G[2]); G[2] = 0xFFFFFFFFu; put(rt, frame.at(0x10u), G[2]); G[2] = 0x08CCD978u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(8u), G[2]); G[2] = word(rt, G[6] + 8u); G[5] = frame.at(8u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(0xCu)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(8u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[2] = word(rt, frame.at(4u)); put(rt, G[18] + 0xE0u, G[2]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_0898D328(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD978u);
    ctx.gpr[2] = value;
    put(rt, self + 0x1E4u, value);
}
void func_0899942C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD978u);
    ctx.gpr[2] = value;
    put(rt, self + 0x120u, value);
}
void func_0899A838(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD978u);
    ctx.gpr[2] = value;
    put(rt, self + 0x120u, value);
}
void func_089D82C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD978u);
    ctx.gpr[2] = value;
    put(rt, self + 0x8u, value);
}
void func_089DF7D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD978u);
    ctx.gpr[2] = value;
    put(rt, self + 0x144u, value);
}
void func_089F086C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD978u);
    ctx.gpr[2] = value;
    put(rt, self + 0x22Cu, value);
}
void func_08A1A28C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = extract_value(rt, ctx, 0x08CCD978u);
    ctx.gpr[2] = value;
    put(rt, self + 0x20u, value);
}
void func_0899B690(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = sext(extract_value(rt, ctx, 0x08CCD978u), 16u);
    ctx.gpr[2] = value;
    store16(self + 0x122u, value);
}
void func_0899B744(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 value = sext(extract_value(rt, ctx, 0x08CCD978u), 16u);
    ctx.gpr[2] = value;
    store16(self + 0x120u, value);
}
// 0x0899B7F8: as 0x089857C4; stores the halfword at sp+4 (sign-extended) at self+0x126.
void func_0899B7F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}});
    const u32 head = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    ctx.gpr[16] = head;
    ctx.gpr[18] = self;
    put(rt, frame.at(0xCu), head + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), frame.at(4u));
    put(rt, frame.at(8u), 0x08CCD978u);
    const u32 vtable = word(rt, item);
    ctx.gpr[2] = word(rt, vtable + 8u);
    ctx.gpr[3] = frame.at(4u);
    ctx.gpr[4] = item;
    ctx.gpr[5] = frame.at(8u);
    ctx.gpr[6] = vtable;
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 found = word(rt, frame.at(0xCu));
    ctx.gpr[3] = found;
    ctx.gpr[17] = found - 0xCu;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(8u), 0x08CCD990u);
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = found - 4u;
    if (ctx.gpr[17] != head) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = ctx.gpr[17];
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.gpr[2] = sext(load16(frame.at(4u)), 16);
    store16(self + 0x126u, ctx.gpr[2]);
}
// 0x08841ECC: looks up an object (0x088418B4, 0x0884177C), passes its byte-swapped record words at +0x18/+0x1C to 0x08A83160
// with sp as the out-pointer, then releases through 0x08A5B9EC and 0x08A5BAD8 (when self is not sp). No synthetic case yet.
void func_08841ECC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[6] = word(rt, G[2] + 0x18u); G[8] = word(rt, G[2] + 0x1Cu); G[9] = 0u; G[6] = __builtin_bswap32(G[6]); G[8] = __builtin_bswap32(G[8]); G[7] = G[6]; G[6] = 0u; G[4] = frame.at(0u); G[6] |= G[8]; G[7] |= G[9]; call_here(rt, ctx, 0x08A83160u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x0899D3D8: a1 is classified by the answer of 0x0899D3CC (a0 passed on). Non-zero answer: 1 for a1 = 0xFEE6, 0xFF51 or
// 0xFF96 (above 0xFEE6, signed) and for 0xFEE4 (not above); zero answer: 1 for a1 = 0xFF52, 0xFF97 (above 0xFF52, signed)
// and for 0xFEE4 or 0xFEE5 (not above 0xFF52); else 0.
void func_0899D3D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 a = ctx.gpr[5];
    call_here(rt, ctx, 0x0899D3CCu);
    const u32 answer = ctx.gpr[2];
    u32 result = 0u;
    if (answer != 0u) {
        if (a == 0xFEE6u) {
            result = 1u;
        } else if (static_cast<s32>(a) > static_cast<s32>(0xFEE6u)) {
            result = (a == 0xFF51u || a == 0xFF96u) ? 1u : 0u;
        } else {
            result = a == 0xFEE4u ? 1u : 0u;
        }
    } else {
        if (a == 0xFF52u) {
            result = 1u;
        } else if (static_cast<s32>(a) > static_cast<s32>(0xFF52u)) {
            result = a == 0xFF97u ? 1u : 0u;
        } else {
            result = (a + 0xFFFF011Cu) < 2u ? 1u : 0u;
        }
    }
    ctx.gpr[2] = result;
}
// 0x089A01F8: as 0x089857C4 with a2 = self+0x128 for the call and out-pointer word 0x08CCD9F0; afterwards the float at
// self+0x128 goes to self+0x130.
void func_089A01F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}});
    const u32 head = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    ctx.gpr[16] = head;
    ctx.gpr[18] = self;
    put(rt, frame.at(8u), head + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(4u), 0x08CCD9F0u);
    put(rt, frame.at(0x10u), self + 0x128u);
    ctx.gpr[6] = self + 0x128u;
    ctx.gpr[7] = word(rt, item);
    ctx.gpr[2] = word(rt, ctx.gpr[7] + 8u);
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = item;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 found = word(rt, frame.at(8u));
    ctx.gpr[3] = found;
    ctx.gpr[17] = found - 0xCu;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(4u), 0x08CCD990u);
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = found - 4u;
    if (ctx.gpr[17] != head) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = ctx.gpr[17];
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.fpr[0] = float_at(rt, self + 0x128);
    put_float(rt, self + 0x130, ctx.fpr[0]);
}
// 0x08A0A4EC: as 0x089A01F8 with a2 = self+0x130 and out-pointer word 0x08CCE190; then calls 0x08A075E4 with a0 = self.
void func_08A0A4EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x30u); G[16] = 0x08D74FD0u; G[2] = G[16] + 0xCu; G[6] = G[4] + 0x130u; G[3] = 0xFFFFFFFFu; G[18] = G[4]; G[4] = G[5]; G[7] = word(rt, G[5]); put(rt, frame.at(8u), G[2]); G[2] = 0x08CCE190u; put(rt, frame.at(0xCu), G[3]); put(rt, frame.at(4u), G[2]); put(rt, frame.at(0x10u), G[6]); G[2] = word(rt, G[7] + 8u); G[5] = frame.at(4u); call_here(rt, ctx, G[2]); G[3] = word(rt, frame.at(8u)); G[2] = 0x08CCD990u; G[17] = G[3] - 0xCu; G[5] = 0xFFFFFFFFu; put(rt, frame.at(4u), G[2]); G[4] = G[3] - 4u; if (G[17] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[17]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[18]; call_here(rt, ctx, 0x08A075E4u); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x089B7230: as 0x089857C4 with out-pointer word 0x08CCD9C0 at sp+4 and v1 = sp+1; stores the byte at sp+1 at self+0x15A.
void func_089B7230(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}});
    const u32 head = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    ctx.gpr[16] = head;
    ctx.gpr[18] = self;
    put(rt, frame.at(8u), head + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), frame.at(1u));
    put(rt, frame.at(4u), 0x08CCD9C0u);
    const u32 vtable = word(rt, item);
    ctx.gpr[2] = word(rt, vtable + 8u);
    ctx.gpr[3] = frame.at(1u);
    ctx.gpr[4] = item;
    ctx.gpr[5] = frame.at(4u);
    ctx.gpr[6] = vtable;
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 found = word(rt, frame.at(8u));
    ctx.gpr[3] = found;
    ctx.gpr[17] = found - 0xCu;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(4u), 0x08CCD990u);
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = found - 4u;
    if (ctx.gpr[17] != head) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = ctx.gpr[17];
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.gpr[2] = load8(frame.at(1u));
    store8(self + 0x15A, ctx.gpr[2]);
}
// 0x08C0E0F8: for each 12-byte item from a0 to a1: allocates (last - first, low 5 bits cleared) bytes via 0x08B35840, stores
// the block at +0, the result of 0x08C0D7F8 at +4 and the block end at +8 of the output a2; returns the output end.
void func_08C0E0F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[5]; G[19] = G[4]; G[17] = G[6]; if (G[5] != G[4]) { G[18] = G[4]; do { G[16] = word(rt, G[18] + 4u); G[2] = word(rt, G[18]); put(rt, G[17] + 4u, 0u); G[4] = 0x10u; G[16] -= G[2]; G[16] &= ~0x1Fu; G[5] = G[16]; put(rt, G[17], 0u); G[19] += 0xCu; put(rt, G[17] + 8u, 0u); call_here(rt, ctx, 0x08B35840u); G[16] = G[2] + G[16]; put(rt, G[17], G[2]); G[6] = G[2]; G[7] = frame.at(0u); put(rt, G[17] + 4u, G[2]); G[5] = word(rt, G[18] + 4u); G[4] = word(rt, G[18]); put(rt, G[17] + 8u, G[16]); G[18] = G[19]; call_here(rt, ctx, 0x08C0D7F8u); put(rt, G[17] + 4u, G[2]); G[17] += 0xCu; } while (G[20] != G[19]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x08842148: as 0x08841ECC with the record words at +0xF8/+0xFC. No synthetic case yet.
void func_08842148(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x088418B4u); G[4] = 0x08C9C584u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x0884177Cu); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0888EB9Cu); G[6] = word(rt, G[2] + 0xF8u); G[8] = word(rt, G[2] + 0xFCu); G[9] = 0u; G[6] = __builtin_bswap32(G[6]); G[8] = __builtin_bswap32(G[8]); G[7] = G[6]; G[6] = 0u; G[4] = frame.at(0u); G[6] |= G[8]; G[7] |= G[9]; call_here(rt, ctx, 0x08A83160u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x089A02AC: as 0x089A01F8 with a2 = self+0x124; the float at self+0x124 goes to self+0x12C.
void func_089A02AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}});
    const u32 head = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    ctx.gpr[16] = head;
    ctx.gpr[18] = self;
    put(rt, frame.at(8u), head + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(4u), 0x08CCD9F0u);
    put(rt, frame.at(0x10u), self + 0x124u);
    ctx.gpr[6] = self + 0x124u;
    ctx.gpr[7] = word(rt, item);
    ctx.gpr[2] = word(rt, ctx.gpr[7] + 8u);
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = item;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 found = word(rt, frame.at(8u));
    ctx.gpr[3] = found;
    ctx.gpr[17] = found - 0xCu;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(4u), 0x08CCD990u);
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = found - 4u;
    if (ctx.gpr[17] != head) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = ctx.gpr[17];
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.fpr[0] = float_at(rt, self + 0x124);
    put_float(rt, self + 0x12C, ctx.fpr[0]);
}
// 0x089B86C4: as 0x089B7230; stores the byte at sp+1 at self+0x144.
void func_089B86C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}});
    const u32 head = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    ctx.gpr[16] = head;
    ctx.gpr[18] = self;
    put(rt, frame.at(8u), head + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), frame.at(1u));
    put(rt, frame.at(4u), 0x08CCD9C0u);
    const u32 vtable = word(rt, item);
    ctx.gpr[2] = word(rt, vtable + 8u);
    ctx.gpr[3] = frame.at(1u);
    ctx.gpr[4] = item;
    ctx.gpr[5] = frame.at(4u);
    ctx.gpr[6] = vtable;
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 found = word(rt, frame.at(8u));
    ctx.gpr[3] = found;
    ctx.gpr[17] = found - 0xCu;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(4u), 0x08CCD990u);
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = found - 4u;
    if (ctx.gpr[17] != head) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = ctx.gpr[17];
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.gpr[2] = load8(frame.at(1u));
    store8(self + 0x144, ctx.gpr[2]);
}
// 0x08A0A5A0: as 0x08A0A4EC with a2 = self+0x180 and out-pointer word 0x08CCE190; then calls 0x08A0761C with a0 = self.
void func_08A0A5A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x2Cu}, {16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}});
    const u32 head = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    const u32 item = ctx.gpr[5];
    ctx.gpr[16] = head;
    ctx.gpr[18] = self;
    put(rt, frame.at(8u), head + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(4u), 0x08CCE190u);
    put(rt, frame.at(0x10u), self + 0x180u);
    ctx.gpr[6] = self + 0x180u;
    ctx.gpr[7] = word(rt, item);
    ctx.gpr[2] = word(rt, ctx.gpr[7] + 8u);
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = item;
    ctx.gpr[5] = frame.at(4u);
    call_here(rt, ctx, ctx.gpr[2]);
    const u32 found = word(rt, frame.at(8u));
    ctx.gpr[3] = found;
    ctx.gpr[17] = found - 0xCu;
    ctx.gpr[2] = 0x08CCD990u;
    put(rt, frame.at(4u), 0x08CCD990u);
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = found - 4u;
    if (ctx.gpr[17] != head) {
        call_here(rt, ctx, 0x08B60804u);
        ctx.gpr[4] = ctx.gpr[17];
        ctx.gpr[5] = frame.at(0u);
        if (static_cast<s32>(ctx.gpr[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu);
    }
    ctx.gpr[4] = self;
    call_here(rt, ctx, 0x08A0761Cu);
}
// 0x08C0E258: same as 0x08C0E0F8 (copy of 12-byte items into the output, block per item).
void func_08C0E258(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[20] = G[5]; G[19] = G[4]; G[17] = G[6]; if (G[5] != G[4]) { G[18] = G[4]; do { G[16] = word(rt, G[18] + 4u); G[2] = word(rt, G[18]); put(rt, G[17] + 4u, 0u); G[4] = 0x10u; G[16] -= G[2]; G[16] &= ~0x1Fu; G[5] = G[16]; put(rt, G[17], 0u); G[19] += 0xCu; put(rt, G[17] + 8u, 0u); call_here(rt, ctx, 0x08B35840u); G[16] = G[2] + G[16]; put(rt, G[17], G[2]); G[6] = G[2]; G[7] = frame.at(0u); put(rt, G[17] + 4u, G[2]); G[5] = word(rt, G[18] + 4u); G[4] = word(rt, G[18]); put(rt, G[17] + 8u, G[16]); G[18] = G[19]; call_here(rt, ctx, 0x08C0D7F8u); put(rt, G[17] + 4u, G[2]); G[17] += 0xCu; } while (G[20] != G[19]); } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
// 0x0899D48C: classifies a1 by the answer of 0x0899D3CC. Non-zero answer: 1 for a1 = 0xFEE7, for 0xFF53 or 0xFF98 when
// a1 is above 0xFEE7 (signed), for 0xFEE5 when below. Zero answer: 1 for a1 = 0xFF54, for 0xFF99 when above it, for
// 0xFEE6 or 0xFEE7 when below (a1 - 0xFEE6 < 2). Else 0.
void func_0899D48C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    const u32 value = ctx.gpr[5];
    ctx.gpr[16] = value;
    call_here(rt, ctx, 0x0899D3CCu);
    const s32 signed_value = static_cast<s32>(value);
    u32 answer;
    if (ctx.gpr[2] != 0u) {
        if (value == 0xFEE7u) answer = 1u;
        else if (signed_value > 0xFEE7) answer = value == 0xFF53u || value == 0xFF98u ? 1u : 0u;
        else answer = value == 0xFEE5u ? 1u : 0u;
    } else {
        if (value == 0xFF54u) answer = 1u;
        else if (signed_value > 0xFF54) answer = value == 0xFF99u ? 1u : 0u;
        else answer = value - 0xFEE6u < 2u ? 1u : 0u;
    }
    ctx.gpr[2] = answer;
}
// 0x088062D0: a0 points at a word; for each of three constant pairs (0x08C97E24/0x08806FA0, 0x08C97E30/0x0880714C,
// 0x08C97E3C/0x0880602C) it calls 0x08A5BB7C first when that word is 0 (a0 = 0x08C97DCC), then 0x08B87108 with the word
// as a0 and the pair as a1/a2; the third call is a tail jump.
void func_088062D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = word(rt, G[17]); G[4] = 0x08C97DCCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = 0x08C97E24u; G[6] = 0x08806FA0u; G[4] = G[16]; call_here(rt, ctx, 0x08B87108u); G[16] = word(rt, G[17]); G[4] = 0x08C97DCCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = 0x08C97E30u; G[6] = 0x0880714Cu; G[4] = G[16]; call_here(rt, ctx, 0x08B87108u); G[16] = word(rt, G[17]); G[4] = 0x08C97DCCu; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[5] = 0x08C97E3Cu; G[6] = 0x0880602Cu; G[4] = G[16]; } G[16] = s0; G[17] = s1; jump(ctx, 0x08B87108u); }
// 0x0881FB90 (a0 = the base, a1 = the start offset, a2 = how many entries, a3 = the entry stride, t0 = a compare
// function; v0 = an offset): binary search. Each round halves the count, asks compare(base, start + half * stride)
// (a signed, 64-bit `madd` into lo) and takes a zero answer as the hit, a negative one as "go down" (count = half),
// anything else as "go up" (count -= half, start = the offset). No room left answers the start.
void func_0881FB90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4], stride = ctx.gpr[7], compare = ctx.gpr[8];
    u32 start = ctx.gpr[5];
    u32 count = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {});
    for (;;) {
        const u32 half = count >> 1;
        if (half == 0u) break;
        ctx.lo = start;
        {  // `madd half, stride`: the signed product added to hi:lo, its low word the offset
            const std::uint64_t acc = ((static_cast<std::uint64_t>(ctx.hi) << 32) | ctx.lo) +
                                      static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<s32>(half)) *
                                                                 static_cast<s32>(stride));
            ctx.lo = static_cast<u32>(acc);
            ctx.hi = static_cast<u32>(acc >> 32);
        }
        const u32 offset = ctx.lo;
        const s32 answer = static_cast<s32>(call_set(rt, ctx, compare, {base, offset}));
        if (answer == 0) {
            start = offset;
            break;
        }
        if (answer < 0) {
            count = half;
            continue;
        }
        count -= half;
        start = offset;
    }
    ctx.gpr[2] = start;
}
// 0x08821558 (a0 = a pointer to an object, a1 = a value, a2 = a flag): formats the value into one of two frame
// buffers, tagged 0x08CBE7B0 at +8 when the flag byte is set and 0x08CBE7E0 at +0 otherwise, with the value at +4;
// the object's pointer is asserted (0x08C99660), 0x08A997D0 formats it with the buffer and the byte, and the shared
// empty representation 0x08CBE7C8 is written back, which is also what v0 answers.
void func_08821558(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[6] &= 0xFFu; G[17] = G[5]; G[16] = word(rt, G[4]); G[4] = 0x08C99660u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); if (G[6] != 0u) { G[2] = 0x08CBE7B0u; G[4] = G[16]; G[5] = frame.at(8u); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0xCu), G[17]); call_here(rt, ctx, 0x08A997D0u); G[2] = 0x08CBE7C8u; put(rt, frame.at(8u), G[2]); } else { G[2] = 0x08CBE7E0u; G[4] = G[16]; G[5] = frame.at(0u); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[17]); call_here(rt, ctx, 0x08A997D0u); G[2] = 0x08CBE7C8u; put(rt, frame.at(0u), G[2]); } } G[16] = s0; G[17] = s1; }
// 0x0882160C (a0 = an object, a1 = how many, a2 = a holder; nothing): with a positive count, builds a value at
// frame+4 (0x08A98674) and a string at frame+0 (0x08A983E8), then formats it (0x08821558) with the tag 0x08821ADC
// and a flag that is 1 for a count of exactly one and otherwise a virtual +0x3C predicate on the holder's object
// (asserted with 0x08C995EC), releasing both frame slots afterwards.
void func_0882160C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 count = ctx.gpr[5], holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    if (static_cast<s32>(count) <= 0) return;
    const u32 slot = frame.at(4u);
    call_set(rt, ctx, 0x08A98674u, {slot, holder});
    call_set(rt, ctx, 0x08A983E8u, {frame.at(0u), slot});
    u32 flag;
    if (count == 1u) {
        flag = 1u;
    } else {
        const u32 object = word(rt, holder + 4u);
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C995ECu});
        const u32 vtable = word(rt, object);
        flag = call_indirect(rt, ctx, word(rt, vtable + 0x3Cu), {object, slot, holder}) != 0u ? 1u : 0u;
    }
    call_set(rt, ctx, 0x08821558u, {frame.at(0u), 0x08821ADCu, flag});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    call_set(rt, ctx, 0x08A5B9ECu, {slot});
}
// 0x0882F5C0 (a0 = an object, a1 = an argument; nothing): looks a key up in a container the frame slot receives
// (0x088297A8 fills it, the pointer is asserted with 0x08C9A2F8, 0x088294D0 makes the key, 0x08A5B9EC releases the
// slot) and, unless 0x0885E9D8 answers the pair (-1, -1), formats it (0x08A5DEE8 with -1) and moves the result into
// the object unless it is already the same, then releases the buffer.
void func_0882F5C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[17] = frame.at(4u); G[18] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x088297A8u); G[4] = 0x08C9A2F8u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x088294D0u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[16]; call_here(rt, ctx, 0x0885E9D8u); G[5] = 0xFFFFFFFFu; G[4] = G[16]; if (G[2] != G[5] || G[3] != G[5]) { call_here(rt, ctx, 0x0885E9D8u); G[6] = G[2]; G[4] = frame.at(0u); G[7] = G[3]; call_here(rt, ctx, 0x08A5DEE8u); G[4] = G[18]; if (G[18] != frame.at(0u)) { G[5] = word(rt, frame.at(0u)); call_here(rt, ctx, 0x08A5BAD8u); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// 0x088549C4 (a0 = the container, a1 / a3 = two args, v0 = 0x088A6C48's answer): two key lookups. 0x088547C4 fills a
// smart pointer in a frame slot from the container and an argument, the pointer is asserted (0x08C9E188), 0x08854678
// takes the key out of the pointer and 0x08A5B9EC releases it; the first lookup passes the incoming a1, the second a3.
void func_088549C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[19] = frame.at(4u); G[4] = G[19]; G[17] = G[7]; call_here(rt, ctx, 0x088547C4u); G[4] = 0x08C9E188u; G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[4] = G[19]; G[18] = G[2]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = frame.at(0u); G[5] = G[17]; call_here(rt, ctx, 0x088547C4u); G[16] = word(rt, frame.at(0u)); G[4] = 0x08C9E188u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[4] = G[16]; call_here(rt, ctx, 0x08854678u); G[16] = G[2]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[18]; G[5] = G[16]; call_here(rt, ctx, 0x088A6C48u); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x0887AE54 (a0 = an object, v0 = object + 0xC): clears the object's word, +4, +8 and +0x28, keeps only the top bit
// of +0x24, then clears 0x18 entries of 0x38 bytes from +0x2C (words +0, +4, +8, +0xC, a 0x08B9AB4C construct at +0x10
// and +0x2C, +0x30, +0x34) and the two 12-byte lists at +0xC and +0x18.
void func_0887AE54(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    const u32 tail = object + 0x28u;
    put(rt, object, 0u);
    put(rt, object + 0x24u, word(rt, object + 0x24u) & 0x80000000u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    put(rt, tail, 0u);
    u32 entry = object + 0x2Cu;
    for (u32 remaining = 0x18u; remaining != 0u; --remaining) {
        put(rt, entry, 0u);
        put(rt, entry + 4u, 0u);
        put(rt, entry + 8u, 0u);
        put(rt, entry + 0xCu, 0u);
        call_set(rt, ctx, 0x08B9AB4Cu, {entry + 0x10u});
        put(rt, entry + 0x2Cu, 0u);
        put(rt, entry + 0x30u, 0u);
        put(rt, entry + 0x34u, 0u);
        entry += 0x38u;
    }
    const u32 first = object + 0xCu, second = object + 0x18u;
    put(rt, first + 8u, 0u);
    put(rt, first + 4u, 0u);
    put(rt, object + 0x18u, 0u);
    put(rt, second + 8u, 0u);
    put(rt, object + 0xCu, 0u);
    put(rt, second + 4u, 0u);
    put(rt, tail, 0u);
    ctx.gpr[2] = first;
}
// func_0887AE54 with other constants:
void func_0887BCD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    const u32 tail = object + 0x28u;
    put(rt, object, 0u);
    put(rt, object + 0x24u, word(rt, object + 0x24u) & 0x80000000u);
    put(rt, object + 4u, 0u);
    put(rt, object + 8u, 0u);
    put(rt, tail, 0u);
    u32 entry = object + 0x2Cu;
    for (u32 remaining = 0x18u; remaining != 0u; --remaining) {
        put(rt, entry, 0u);
        put(rt, entry + 4u, 0u);
        put(rt, entry + 8u, 0u);
        put(rt, entry + 0xCu, 0u);
        call_set(rt, ctx, 0x08B9AB4Cu, {entry + 0x10u});
        put(rt, entry + 0x2Cu, 0u);
        put(rt, entry + 0x30u, 0u);
        put(rt, entry + 0x34u, 0u);
        entry += 0x38u;
    }
    const u32 first = object + 0xCu, second = object + 0x18u;
    put(rt, first + 8u, 0u);
    put(rt, first + 4u, 0u);
    put(rt, object + 0x18u, 0u);
    put(rt, second + 8u, 0u);
    put(rt, object + 0xCu, 0u);
    put(rt, second + 4u, 0u);
    put(rt, tail, 0u);
    ctx.gpr[2] = first;
}
// 0x0887C2F8 (a0 = an object, a1 = an entry, a2 = a pointer to a value; v0 = the new count): while the signed
// halfword count at +0x366 is below 0x30, stores an entry's three words at object + 0x124 + 12 * count: a virtual +0x10
// answer from a1, a1 itself and the value at *a2 (the count re-read each time), then answers count + 1 and bumps the
// halfword. At the limit it answers 0.
void func_0887C2F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], argument1 = ctx.gpr[5], argument2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    if (static_cast<s32>(sext(load16(object + 0x366u), 16)) >= 0x30) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, argument1) + 0x10u), {argument1});
    put(rt, object + 0x124u + sext(load16(object + 0x366u), 16) * 12u, answer);
    put(rt, object + 0x128u + sext(load16(object + 0x366u), 16) * 12u, argument1);
    put(rt, object + 0x12Cu + sext(load16(object + 0x366u), 16) * 12u, word(rt, argument2));
    const u32 count = load16(object + 0x366u) + 1u;
    store16(object + 0x366u, count);
    ctx.gpr[2] = count;
}
// 0x088BC9A8 (a0 = an object; v0 = 1 when both distances are under their thresholds, f0 = the last threshold):
// squares the three floats at +0x6F4.. and the three at +0x6CC.. of the object at a0 + 4, takes the first sum's square
// root (0x08B49D7C) and answers 1 only when the second sum is below 0x3B9E0653 and that root below 0x3D567750.
void func_088BC9A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = word(rt, ctx.gpr[4] + 4u);
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    const float x = float_at(rt, object + 0x6F4u), y = float_at(rt, object + 0x6F8u);
    const float z = float_at(rt, object + 0x6F0u);
    const float a = float_at(rt, object + 0x6CCu), b = float_at(rt, object + 0x6D0u);
    const float c = float_at(rt, object + 0x6D4u);
    const float second = psp_mul(a, a) + psp_mul(b, b) + psp_mul(c, c);
    ctx.fpr[12] = psp_mul(y, y) + psp_mul(x, x) + psp_mul(z, z);
    call_set(rt, ctx, 0x08B49D7Cu, {});
    const float first = ctx.fpr[0];
    u32 answer = 1u;
    ctx.fpr[0] = std::bit_cast<float>(0x3B9E0653u);
    if (ctx.fpr[0] <= second) {
        answer = 0u;
    } else {
        ctx.fpr[0] = std::bit_cast<float>(0x3D567750u);
        if (ctx.fpr[0] <= first) answer = 0u;
    }
    ctx.gpr[2] = answer;
}
// 0x088CB26C (a0 = an object; nothing, or 0x08B3457C's answer when it tails into it): with the words at +0xC, +0x10
// and +0x14 and the byte at +8 all set, locks the mutex at +0x38 (0x08B344E0) and, when the object at +0x10 answers a
// code below 0xA (0x088FDA60), stores that code at +0x28, runs 0x088CAB30 and 0x088CB1CC and clears the byte; the lock
// is then released by a tail call to 0x08B3457C. Every other path answers 0.
void func_088CB26C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mutex = self + 0x38u;
    bool locked = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {});
        if (word(rt, self + 0xCu) != 0u && word(rt, self + 0x10u) != 0u && word(rt, self + 0x14u) != 0u &&
            load8(self + 8u) != 0u) {
            call_set(rt, ctx, 0x08B344E0u, {mutex});
            locked = true;
            const u32 object = word(rt, self + 0x10u);
            if (object != 0u) {
                if (static_cast<s32>(call_set(rt, ctx, 0x088FDA60u, {object})) < 0xA) {
                    put(rt, self + 0x28u, call_set(rt, ctx, 0x088FDA60u, {word(rt, self + 0x10u)}));
                    call_set(rt, ctx, 0x088CAB30u, {self});
                    call_set(rt, ctx, 0x088CB1CCu, {self});
                    store8(self + 8u, 0u);
                }
            }
        }
    }
    if (!locked) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[4] = mutex;
    jump(ctx, 0x08B3457Cu);
}
// 0x088CDE3C (a0 = an object, a1 = another one; v0 = the last virtual's answer): calls the virtual at +0x14 of a1 with
// (a1, a0), then the ones at +0x10, +0x18, +0x1C and +0x20 of a1 with a0 and the out-params at +0x10, +0x1C, +0x28 and
// +0x34; a zero answer from the last clears the 16 bytes at +0x34.
void func_088CDE3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object, self});
    const u32 table = word(rt, object);  // the compiler leaves the table pointer in a2 for the rest
    call_indirect(rt, ctx, word(rt, table + 0x10u), {object, self + 0x10u, table});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object, self + 0x1Cu, table});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x1Cu), {object, self + 0x28u, table});
    if (call_indirect(rt, ctx, word(rt, word(rt, object) + 0x20u), {object, self + 0x34u, table}) == 0u) {
        const u32 state = self + 0x34u;
        put(rt, state, 0u);
        put(rt, state + 0xCu, 0u);
        put(rt, state + 4u, 0u);
        put(rt, state + 8u, 0u);
    }
}
// 0x088D5108 (a0 = a pointer to the destination, a1 = the source; v0 = the source + 0x60): copies 0x60 bytes to
// *a0 in sixteen-byte steps, a word at a time when source and destination are both aligned and byte by byte (the
// unaligned lwl/lwr pair) otherwise, then answers the source plus the size 0x088D4808 reports (0x60).
void func_088D5108(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {});
    const u32 destination = word(rt, ctx.gpr[4]);
    const auto unaligned = [&](u32 address) {
        return load8(address) | (load8(address + 1u) << 8) | (load8(address + 2u) << 16) | (load8(address + 3u) << 24);
    };
    if (((source | destination) & 3u) != 0u) {
        for (u32 offset = 0u; offset != 0x60u; offset += 0x10u) {
            const u32 w0 = unaligned(source + offset);
            const u32 w1 = unaligned(source + offset + 4u);
            const u32 w2 = unaligned(source + offset + 8u);
            const u32 w3 = unaligned(source + offset + 0xCu);
            put(rt, destination + offset, w0);
            put(rt, destination + offset + 4u, w1);
            put(rt, destination + offset + 8u, w2);
            put(rt, destination + offset + 0xCu, w3);
        }
    } else {
        for (u32 offset = 0u; offset != 0x60u; offset += 0x10u) {
            const u32 w0 = word(rt, source + offset);
            const u32 w1 = word(rt, source + offset + 4u);
            const u32 w2 = word(rt, source + offset + 8u);
            const u32 w3 = word(rt, source + offset + 0xCu);
            put(rt, destination + offset, w0);
            put(rt, destination + offset + 4u, w1);
            put(rt, destination + offset + 8u, w2);
            put(rt, destination + offset + 0xCu, w3);
        }
    }
    call_here(rt, ctx, 0x088D4808u);
    ctx.gpr[2] = source + ctx.gpr[2];
}
// 0x088E5A34 (a0 = an object; nothing, or the tail callee's answer): runs 0x088E59A0 and 0x088E57CC on the object, and
// when word(*object + 0xA4) is set waits 0x4E20 (0x08B2E2B8), destroys that object through its virtual +0x2C and clears
// the slot; destroys the object at +4 through its virtual +4 and tails into the virtual +4 of the object at *object.
void func_088E5A34(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[16] = G[4]; call_here(rt, ctx, 0x088E59A0u); G[4] = G[16]; call_here(rt, ctx, 0x088E57CCu); G[2] = word(rt, G[16]); G[3] = word(rt, G[2] + 0xA4u); G[4] = 0x4E20u; if (G[3] != 0u) { call_here(rt, ctx, 0x08B2E2B8u); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xA4u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 0x2Cu); call_here(rt, ctx, G[3]); G[2] = word(rt, G[16]); put(rt, G[2] + 0xA4u, 0u); G[3] = word(rt, G[16]); } put(rt, G[3] + 0xA4u, 0u); } G[2] = word(rt, G[16] + 4u); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[3] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[2] = word(rt, G[16]); G[4] = G[2]; if (G[2] != 0u) { G[2] = word(rt, G[2]); G[25] = word(rt, G[2] + 4u); tail = true; } } G[16] = s0; if (tail) jump(ctx, G[25]); }
// 0x089061F4 (a0 = an object, f12 = a value; nothing): records the value at 0x08CE9F28 and adds it times 100, truncated
// toward zero (the VFPU trunc.w.s), to the counter at 0x08CE9F2C; runs 0x08905984 and then 0x089061D8 on the five words
// at +4..+0x14, and tails into 0x08905EB4(object, -1, the value).
void func_089061F4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; { G[1] = 0x447A0000u; ctx.fpr[1] = std::bit_cast<float>(G[1]); ctx.fpr[1] = psp_mul(ctx.fpr[12], ctx.fpr[1]); GuestFrame frame(ctx, 0x20u); G[5] = 0x08CF0000u; { const std::uint32_t t = trunc_w_s(ctx.fpr[1]); ctx.fpr[0] = std::bit_cast<float>(t); } G[2] = 0x08CF0000u; G[16] = G[4]; ctx.fpr[20] = ctx.fpr[12]; G[3] = word(rt, 0x08CE9F2Cu); put_float(rt, 0x08CE9F28u, ctx.fpr[12]); G[2] = std::bit_cast<std::uint32_t>(ctx.fpr[0]); G[3] = G[2] + G[3]; put(rt, 0x08CE9F2Cu, G[3]); G[4] = word(rt, G[16] + 0x4u); call_here(rt, ctx, 0x08905984u); G[4] = word(rt, G[16] + 0x8u); call_here(rt, ctx, 0x08905984u); G[4] = word(rt, G[16] + 0xCu); call_here(rt, ctx, 0x08905984u); G[4] = word(rt, G[16] + 0x10u); call_here(rt, ctx, 0x08905984u); G[4] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x08905984u); G[4] = word(rt, G[16] + 0x4u); call_here(rt, ctx, 0x089061D8u); G[4] = word(rt, G[16] + 0x8u); call_here(rt, ctx, 0x089061D8u); G[4] = word(rt, G[16] + 0xCu); call_here(rt, ctx, 0x089061D8u); G[4] = word(rt, G[16] + 0x10u); call_here(rt, ctx, 0x089061D8u); G[4] = word(rt, G[16] + 0x14u); call_here(rt, ctx, 0x089061D8u); ctx.fpr[12] = ctx.fpr[20]; G[4] = G[16]; G[5] = 0xFFFFFFFFu; } G[16] = s0; ctx.fpr[20] = f20; jump(ctx, 0x08905EB4u); }
// 0x089A6D70 (a0 = an object, a1 = an argument; nothing): the constructor: 0x08A76ACC on the object, vtable
// 0x08CBAF98 at +0, 0x089A32B4(+0x14, &a1), 3 at +0x18 and 2 at +0x1C, 0x08A0FD28 at +0x20 and +0x24, 0x08A76AAC at
// +0x28, +0x2C, +0x30 and +0x34 (all with the tag 0x08CF6ED8) and 3 at +0x38.
void func_089A6D70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4], argument1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    call_set(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self, 0x08CBAF98u);
    put(rt, frame.at(0u), argument1);
    call_set(rt, ctx, 0x089A32B4u, {self + 0x14u, frame.at(0u)});
    put(rt, self + 0x18u, 3u);
    put(rt, self + 0x1Cu, 2u);
    call_set(rt, ctx, 0x08A0FD28u, {self + 0x20u, 0x08CF6ED8u});
    call_set(rt, ctx, 0x08A0FD28u, {self + 0x24u, 0x08CF6ED8u});
    call_set(rt, ctx, 0x08A76AACu, {self + 0x28u, 0x08CF6ED8u});
    call_set(rt, ctx, 0x08A76AACu, {self + 0x2Cu, 0x08CF6ED8u});
    call_set(rt, ctx, 0x08A76AACu, {self + 0x30u, 0x08CF6ED8u});
    call_set(rt, ctx, 0x08A76AACu, {self + 0x34u, 0x08CF6ED8u});
    put(rt, self + 0x38u, 3u);
}
// 0x089AD750 (a0 = an object with a three-word range at +0x12C; nothing): takes the words at +0x12C, +0x130 and +0x134
// out of the object (zeroing them), spills them to the frame (+8, +0xC, +0x10) and passes them to 0x08BF919C (first,
// middle, the frame area), deletes the range the frame holds afterwards (0x08A5BC54(begin, ((end - begin) >> 2) << 2, 4)),
// formats a temp at frame+4 with 0x089B395C(tag 0x08CF6ED8) and assigns it to the string at +0xB8 (0x08A5BAD8) unless
// they are the same object, then releases the temp.
void func_089AD750(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {});
    const u32 first = word(rt, self + 0x12Cu), middle = word(rt, self + 0x130u);
    const u32 last = word(rt, self + 0x134u);
    put(rt, self + 0x12Cu, 0u);
    put(rt, self + 0x130u, 0u);
    put(rt, self + 0x134u, 0u);
    put(rt, frame.at(8u), first);
    put(rt, frame.at(0xCu), middle);
    put(rt, frame.at(0x10u), last);
    call_set(rt, ctx, 0x08BF919Cu, {first, middle, frame.at(0u)});
    const u32 begin = word(rt, frame.at(8u));
    const u32 size = static_cast<u32>(static_cast<s32>(word(rt, frame.at(0x10u)) - begin) >> 2) << 2;
    if (begin != 0u) call_set(rt, ctx, 0x08A5BC54u, {begin, size, 4u});
    call_set(rt, ctx, 0x089B395Cu, {frame.at(4u), 0x08CF6ED8u});
    if (self + 0xB8u != frame.at(4u)) call_set(rt, ctx, 0x08A5BAD8u, {self + 0xB8u, word(rt, frame.at(4u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
}
// 0x089CD738 (a0 = an object, f12 = a first value, f13 = a second; nothing): spills both values to the frame (+0 the
// first, +4 the second) and calls 0x0896A9C4 with the object at +0x188 (asserted with 0x08CA6984), the two slots in
// the order word(+0x120) picks, and two zero words.
void func_089CD738(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float first = ctx.fpr[12], second = ctx.fpr[13];
    GuestFrame frame(ctx, 0x30u);
    SavedRegisters saved(rt, ctx, frame, {});
    const bool swap = word(rt, self + 0x120u) != 0u;
    const u32 object = word(rt, self + 0x188u);
    if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6984u});
    put_float(rt, frame.at(0u), first);
    put_float(rt, frame.at(4u), second);
    call_set(rt, ctx, 0x0896A9C4u,
             {object, swap ? frame.at(4u) : frame.at(0u), swap ? frame.at(0u) : frame.at(4u), 0u, 0u});
}
// 0x089CF190 (a0 = an object, a1 = an argument; v0 = the state word when nothing is undone): formats a temp at frame+0
// (0x08969188 with the tag 0x08CF6ED8), passes it with the argument to 0x089CDDF8, releases it, and while the signed
// index at +0x1A0 is set and differs from the one at +0x198 undoes it: 0x089CF134(object, index), the entry through
// 0x089CE6F0 with a zero flag when it came back non-null, 0x089CCA54(object), 0x089CE6F0(object, its answer, bit 0 of
// +0x14C), then sets +0x1C0 to 1 and +0x1A0 to -1 (which is v0).
void func_089CF190(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[5] = 0x08CF6ED8u; G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08969188u); G[4] = G[17]; G[5] = G[16]; G[6] = frame.at(0u); call_here(rt, ctx, 0x089CDDF8u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[17] + 0x1A0u); G[5] = G[3]; if (static_cast<std::int32_t>(G[3]) >= 0) { G[2] = word(rt, G[17] + 0x198u); G[4] = G[17]; if (G[2] != G[3]) { call_here(rt, ctx, 0x089CF134u); G[6] = 0u; G[4] = G[17]; if (G[2] != 0u) { G[5] = word(rt, G[17] + 0x1A0u); call_here(rt, ctx, 0x089CE6F0u); } G[4] = G[17]; call_here(rt, ctx, 0x089CCA54u); G[6] = word(rt, G[17] + 0x14Cu); G[5] = G[2]; G[4] = G[17]; G[6] &= 1u; call_here(rt, ctx, 0x089CE6F0u); G[2] = 1u; put(rt, G[17] + 0x1C0u, G[2]); G[2] = 0xFFFFFFFFu; put(rt, G[17] + 0x1A0u, G[2]); } } } G[16] = s0; G[17] = s1; }
// 0x089E6EEC (a0 = an object, a1 = an argument; v0 = the state word when nothing is undone): formats a temp at frame+0
// (0x08969188 with the tag 0x08CF6ED8), passes it with the argument to 0x089E6218, releases it, and while the signed
// index at +0x1A4 is set and differs from the one at +0x19C undoes it: 0x089E6E60(object, index), the entry through
// 0x089E6D0C with a zero flag when it came back non-null, then 0x089E6D0C(object, word(+0x19C), bit 0 of +0x150) when
// that index is not negative, and sets +0x1D8 to 1 and +0x1A4 to -1 (which is v0).
void func_089E6EEC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[5]; G[5] = 0x08CF6ED8u; G[17] = G[4]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08969188u); G[4] = G[17]; G[5] = G[16]; G[6] = frame.at(0u); call_here(rt, ctx, 0x089E6218u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); G[3] = word(rt, G[17] + 0x1A4u); G[5] = G[3]; if (static_cast<std::int32_t>(G[3]) >= 0) { G[2] = word(rt, G[17] + 0x19Cu); G[4] = G[17]; if (G[2] != G[3]) { call_here(rt, ctx, 0x089E6E60u); G[4] = G[17]; G[6] = 0u; if (G[2] != 0u) { G[5] = word(rt, G[17] + 0x1A4u); call_here(rt, ctx, 0x089E6D0Cu); } G[2] = word(rt, G[17] + 0x19Cu); G[4] = G[17]; G[5] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { G[6] = word(rt, G[17] + 0x150u) & 1u; call_here(rt, ctx, 0x089E6D0Cu); } G[2] = 1u; put(rt, G[17] + 0x1D8u, G[2]); G[2] = 0xFFFFFFFFu; put(rt, G[17] + 0x1A4u, G[2]); } } } G[16] = s0; G[17] = s1; }
// 0x08A1EA50 (a0 = an object, a1 = an argument; nothing): 0x08A76ACC on the object, vtable 0x08CD0A28 at +0, then a
// 0x60C-byte object (0x08B62344, constructed by 0x08ACB6A0 with +0x608 cleared) stored at +0x14; +0x18 gets the
// once-only static at 0x08D77130, whose vtable 0x08CD0DB8 is installed through the guard byte at 0x08D77128 (0x08B6441C
// and 0x08B64494).
void func_08A1EA50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CD0A28u; put(rt, G[17], G[2]); G[4] = 0x60Cu; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08ACB6A0u); put(rt, G[16] + 0x608u, 0u); G[3] = 0x08D70000u; G[2] = 0x08D70000u; put(rt, G[17] + 0x14u, G[16]); G[18] = 0x08D77130u; G[16] = 0x08D77128u; G[2] = sext(load8(0x08D77128u), 8); G[4] = G[16]; G[17] += 0x14u; if (G[2] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D77130u; G[4] = G[16]; if (G[2] != 0u) { G[2] = 0x08CD0DB8u; put(rt, 0x08D77130u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
// func_08A1EA50 with other constants:
void func_08A1E99C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; call_here(rt, ctx, 0x08A76ACCu); G[2] = 0x08CD0A28u; put(rt, G[17], G[2]); G[4] = 0x60Cu; call_here(rt, ctx, 0x08B62344u); G[16] = G[2]; G[4] = G[2]; call_here(rt, ctx, 0x08ACB6A0u); put(rt, G[16] + 0x608u, 0u); G[3] = 0x08D70000u; G[2] = 0x08D70000u; put(rt, G[17] + 0x14u, G[16]); G[18] = 0x08D77130u; G[16] = 0x08D77128u; G[2] = sext(load8(0x08D77128u), 8); G[4] = G[16]; G[17] += 0x14u; if (G[2] == 0u) { call_here(rt, ctx, 0x08B6441Cu); G[5] = 0x08D70000u; G[18] = 0x08D77130u; G[4] = G[16]; if (G[2] != 0u) { G[2] = 0x08CD0DB8u; put(rt, 0x08D77130u, G[2]); call_here(rt, ctx, 0x08B64494u); } } put(rt, G[17] + 4u, G[18]); } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08A24B9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {});
    call_set(rt, ctx, 0x08A237A8u, {self});
    const auto release = [&](u32 address, u32 stack_slot) {
        const u32 data = word(rt, address);
        const u32 representation = data - 0xCu;
        if (representation == 0x08D74FD0u) return;
        if (static_cast<s32>(call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0)
            call_set(rt, ctx, 0x08B8542Cu, {representation, stack_slot});
    };
    release(self + 0x68u, frame.at(1u));
    release(self + 0x64u, frame.at(0u));
    call_set(rt, ctx, 0x08AB9194u, {self + 0x34u});
    call_set(rt, ctx, 0x08AB9194u, {self + 0x10u});
    ctx.gpr[2] = call_set(rt, ctx, 0x08AB9118u, {self});
}
// Only when a2 == 2 (otherwise v0 stays 2 and nothing runs): calls 08A57854 with a0 = frame+4 and reads the word there (value); the object
// at *a3 must be non-null (0x08CAF778 is checked otherwise) and its vtable +0x5C is called with a0 = frame+0 and a1 = object; then
// 08A565C0(value, frame+0, a3+4), 08A69D68(frame+0) and 08A5B9EC(frame+4).
void func_08A57930(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16]; const u32 s1 = G[17]; const u32 s2 = G[18]; const u32 s3 = G[19];
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 pointer_slot = G[7];
        const u32 slot = frame.at(4u);
        const u32 scratch = frame.at(0u);
        G[2] = 2u; G[19] = slot; G[17] = pointer_slot; G[4] = slot;
        if (G[6] == 2u) {
            call_here(rt, ctx, 0x08A57854u);
            const u32 value = word(rt, slot);
            G[18] = value; G[4] = 0x08CAF7ECu;
            if (value == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            const u32 object = word(rt, pointer_slot);
            G[16] = object; G[4] = 0x08CAF778u;
            if (object == 0u) call_here(rt, ctx, 0x08A5BB7Cu);
            const u32 vtable = word(rt, object);
            G[3] = vtable; G[5] = object; G[4] = scratch;
            G[2] = word(rt, vtable + 0x5Cu);
            call_here(rt, ctx, G[2]);
            G[4] = value; G[5] = scratch; G[6] = pointer_slot + 4u;
            call_here(rt, ctx, 0x08A565C0u);
            G[4] = scratch;
            call_here(rt, ctx, 0x08A69D68u);
            G[4] = slot;
            call_here(rt, ctx, 0x08A5B9ECu);
        }
    }
    G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3;
}
// Stores a2 into the table entry at (a1 << 2) + the table at object+0x30 (+0x1C); an old non-null entry is released first through its
// vtable +8 (with a0 = a2 and a1 = old+4 >> 8) and +0xC. The object at a0+0x30 must be non-null (0x08CB1E08 is checked otherwise).
// 0x08A24B9C (a0 = an object; nothing): 0x08A237A8 on the object, releases the two string representations at +0x68 and
// +0x64 (a representation other than the shared empty one 0x08D74FD0 has its reference dropped by 0x08B60804 and is
// freed by 0x08B8542C when none is left, with a stack slot at +1 and +0), then destroys +0x34 and +0x10 (0x08AB9194)
// and the object itself (0x08AB9118).
void func_08A90644(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[19] = G[4]; G[18] = G[5] << 2; G[17] = G[6]; G[16] = word(rt, G[4] + 0x30u); G[4] = 0x08CB1E08u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = word(rt, G[16] + 0x1Cu) + G[18]; G[16] = word(rt, G[2]); G[4] = G[17]; if (G[16] != 0u) { G[3] = word(rt, G[17]); G[5] = word(rt, G[16] + 4u); G[2] = word(rt, G[3] + 8u); G[5] >>= 8; call_here(rt, ctx, G[2]); G[3] = word(rt, G[16]); G[2] = word(rt, G[3] + 0xCu); G[4] = G[16]; call_here(rt, ctx, G[2]); } G[16] = word(rt, G[19] + 0x30u); G[4] = 0x08CB1E08u; if (G[16] == 0u) call_here(rt, ctx, 0x08A5BB7Cu); G[2] = G[18] + word(rt, G[16] + 0x1Cu); put(rt, G[2], G[17]); } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Initialises the record at a0: vtable 0x08CD6308 at +0, -1 at +0x10, 1 at +0x18, zero words at +4, +8, +0xC and +0x1C, zero bytes at
// +0x14 and +0x15; calls 08C3C47C(+0x20), clears the 32 bytes at +0x64 (four pairs of words), then 08B344E0(+0x3C) and
// 08B24D20(+0x20, +0x64, 8, 4), and tail-calls 08B3457C with a0 = +0x3C.
void func_08ABD2E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 s0 = G[16]; const u32 s1 = G[17]; const u32 s2 = G[18];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 self = G[4];
        const u32 inner = self + 0x20u;
        const u32 array = self + 0x64u;
        const u32 block = inner + 0x1Cu;
        put(rt, self, 0x08CD6308u);
        put(rt, self + 0x10u, 0xFFFFFFFFu);
        put(rt, self + 0x18u, 1u);
        put(rt, self + 4u, 0u);
        put(rt, self + 8u, 0u);
        put(rt, self + 0xCu, 0u);
        store8(self + 0x14u, 0u);
        store8(self + 0x15u, 0u);
        put(rt, self + 0x1Cu, 0u);
        G[17] = inner; G[18] = array; G[3] = self; G[5] = 1u; G[2] = 0xFFFFFFFFu; G[4] = inner;
        call_here(rt, ctx, 0x08C3C47Cu);
        u32 cursor = array;
        for (u32 count = 4u; count != 0u; --count) {
            put(rt, cursor, 0u);
            put(rt, cursor + 4u, 0u);
            cursor += 8u;
        }
        G[2] = cursor; G[3] = 0u;
        G[16] = block; G[4] = block;
        call_here(rt, ctx, 0x08B344E0u);
        G[4] = inner; G[5] = array; G[6] = 8u; G[7] = 4u;
        call_here(rt, ctx, 0x08B24D20u);
        G[4] = block;
    }
    G[16] = s0; G[17] = s1; G[18] = s2;
    jump(ctx, 0x08B3457Cu);
}
// Mode a0 == 1 with a1 == 0xFFFF: calls 08C3C230(0x08CFFD10, 0x08CB470C, 1), 08C3C1B4(0x08CFFCF4) and 08B28DCC(0x08CFFCCC), then
// tail-calls 08B2EE10(0x08CFFCB8, 2, 0x304). Mode 0 with a1 == 0xFFFF: calls 08B28DC4(0x08CFFCCC) and 08C3C274(0x08CFFCF4), then
// tail-calls 08C3C284(0x08CFFD10). Other cases return at once, with v0 and a0 as the asm leaves them.
void func_08AC46B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    u32 tail_target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 mode = G[4];
        const u32 argument = G[5];
        G[2] = 1u;
        G[3] = argument;
        if (mode == 1u) {
            G[2] = 0xFFFFu; G[4] = 0x08CFFD10u; G[5] = 0x08CB470Cu; G[6] = 1u;
            if (argument == 0xFFFFu) {
                call_here(rt, ctx, 0x08C3C230u);
                G[4] = 0x08CFFCF4u;
                call_here(rt, ctx, 0x08C3C1B4u);
                G[4] = 0x08CFFCCCu;
                call_here(rt, ctx, 0x08B28DCCu);
                G[4] = 0x08CFFCB8u; G[5] = 2u; G[6] = 0x304u;
                tail = true; tail_target = 0x08B2EE10u;
            }
        } else if (mode == 0u) {
            G[2] = 0xFFFFu; G[4] = 0x08CFFCCCu;
            if (argument == 0xFFFFu) {
                call_here(rt, ctx, 0x08B28DC4u);
                G[4] = 0x08CFFCF4u;
                call_here(rt, ctx, 0x08C3C274u);
                G[4] = 0x08CFFD10u;
                tail = true; tail_target = 0x08C3C284u;
            }
        }
    }
    if (tail) jump(ctx, tail_target);
}
// Walks the six 0x1C-byte records from 0x08CFFD90: each clears its byte +0xC, calls 08B28C74(word +4) and 08B1B99C(word +0), and
// releases its non-null words +4 and +8 through 08B28BE0 and 08B64654. Then 08B2B6F4(0x08CFFD58) and a tail call to 08B35254 with its result.
void func_08AC6B24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x08D00000u; G[19] = 6u; G[18] = 0u; G[17] = 0x08CFFD90u; do { G[16] = word(rt, G[17]); G[4] = word(rt, G[17] + 4u); store8(G[17] + 0xCu, 0u); G[18] += 1u; call_here(rt, ctx, 0x08B28C74u); G[4] = G[16]; call_here(rt, ctx, 0x08B1B99Cu); G[16] = word(rt, G[17] + 4u); G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } G[16] = word(rt, G[17] + 8u); G[17] += 0x1Cu; G[4] = G[16]; if (G[16] != 0u) { call_here(rt, ctx, 0x08B28BE0u); G[4] = G[16]; call_here(rt, ctx, 0x08B64654u); } } while (G[18] != G[19]); G[4] = 0x08CFFD58u; call_here(rt, ctx, 0x08B2B6F4u); G[4] = G[2]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; jump(ctx, 0x08B35254u); }
void func_08ACEA8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[4] = 0x40u; G[16] = G[5]; G[5] = 0x2000u; call_here(rt, ctx, 0x08B35840u); G[4] = G[2]; put(rt, G[16] + 0xE4u, G[2]); G[5] = 0u; G[6] = 0x2000u; call_here(rt, ctx, 0x08B36018u); G[6] = word(rt, G[16] + 0xE4u); G[7] = 0x2000u; G[5] = 2u; G[4] = 0u; call_here(rt, ctx, 0x08AF0508u); ctx.fpr[12] = float_at(rt, G[16] + 0xD8u); G[4] = 0u; ctx.fpr[13] = ctx.fpr[12]; call_here(rt, ctx, 0x08AF0A74u); G[2] = 1u; store8(G[16] + 0xEDu, G[2]); G[3] = 0x2800u; G[5] = 0xFFFFFFFFu; G[4] = 3u; G[2] = 0x08ACE6D4u; put(rt, frame.at(4u), G[3]); put(rt, frame.at(0xCu), G[16]); put(rt, frame.at(8u), G[2]); put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08B2E314u); G[4] = G[2]; call_here(rt, ctx, 0x08B2E134u); G[6] = G[2]; G[4] = frame.at(8u); G[5] = frame.at(0u); G[7] = 0u; call_here(rt, ctx, 0x08B1B92Cu); put(rt, G[16] + 0xE8u, G[2]); } G[16] = s0; }
void func_08AD95EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const float f20 = ctx.fpr[20]; const float f21 = ctx.fpr[21]; { GuestFrame frame(ctx, 0x20u); G[16] = 0x08D40000u; G[2] = 0x08D405D0u; ctx.fpr[21] = ctx.fpr[12]; ctx.fpr[20] = 0.0f; G[4] = word(rt, 0x08D405F8u); call_here(rt, ctx, 0x08AEB908u); G[2] = 0x08CB0000u; ctx.fpr[0] = float_at(rt, 0x08CB6070u); if (!(ctx.fpr[21] < ctx.fpr[0])) ctx.fpr[20] = ctx.fpr[0]; else if (!(ctx.fpr[21] < ctx.fpr[20])) { ctx.fpr[20] = ctx.fpr[21]; if (!(ctx.fpr[21] < ctx.fpr[0])) ctx.fpr[20] = ctx.fpr[0]; } ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08ADE5A4u); ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08AE63E0u); ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08AE9250u); ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08AEB4CCu); ctx.fpr[12] = ctx.fpr[20]; call_here(rt, ctx, 0x08ADE8C4u); G[2] = 0x08D405D0u; G[4] = word(rt, 0x08D405F8u); call_here(rt, ctx, 0x08AEB930u); } G[16] = s0; ctx.fpr[20] = f20; ctx.fpr[21] = f21; }
void func_08ADDCD4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { GuestFrame frame(ctx, 0x10u); G[2] = 0x08D40000u; G[3] = 0x08D40674u; G[8] = G[5]; bool bad = true; if (static_cast<std::int32_t>(G[4]) >= 0) { G[2] = word(rt, G[3] + 0x28u) - 1u; G[2] = static_cast<std::int32_t>(G[2]) < static_cast<std::int32_t>(G[4]) ? 1u : 0u; G[5] = G[4] << 8; if (G[2] == 0u) { G[3] = word(rt, G[3] + 0x24u) + G[5]; G[2] = word(rt, G[3] + 0xCu) & 1u; if (G[2] != 0u) { G[2] = load8(G[3] + 0x8Bu) & 2u; G[5] = G[3]; if (G[2] == 0u) { G[2] = sext(load8(G[3] + 0xE9u), 8); if (static_cast<std::int32_t>(G[2]) <= 0) bad = false; } } } } if (bad) { if (G[8] != 0u) { G[2] = 0x08CE0000u; G[3] = word(rt, 0x08CDFB3Cu) & 2u; G[5] = 0x08C90FE4u; G[7] = 0x08C90FF0u; G[9] = G[4]; G[6] = 0x5Bu; if (G[3] != 0u) { G[2] = 0x08CE0000u; G[4] = word(rt, 0x08CDFB44u); call_here(rt, ctx, 0x08AD83B8u); } } G[5] = 0u; } G[2] = G[5]; } }
void func_08AE0EB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const float f20 = ctx.fpr[20]; { GuestFrame frame(ctx, 0x20u); G[2] = 0x1000u; G[3] = static_cast<std::int32_t>(G[5]) < -0x1000 ? 1u : 0u; G[18] = G[6]; G[17] = static_cast<std::int32_t>(G[5]) < 0x1000 ? G[5] : 0x1000u; G[16] = G[4]; ctx.fpr[20] = ctx.fpr[12]; if (G[3] != 0u) G[17] = 0xFFFFF000u; call_here(rt, ctx, 0x08AEB808u); ctx.fpr[0] = 0.0f; G[5] = 0u; G[4] = G[16]; if (ctx.fpr[0] < ctx.fpr[20]) { G[2] = load16(G[16] + 0x2Au); put_float(rt, G[16] + 0x30u, ctx.fpr[0]); store16(G[16] + 0x2Cu, G[17]); put_float(rt, G[16] + 0x34u, ctx.fpr[20]); store16(G[16] + 0x2Eu, G[2]); } else { store16(G[16] + 0x2Au, G[17]); put_float(rt, G[16] + 0x34u, ctx.fpr[0]); put_float(rt, G[16] + 0x30u, ctx.fpr[0]); call_here(rt, ctx, 0x08ADDF88u); } G[2] = 1u; if (G[18] != 0u) store8(G[16] + 0xE9u, G[2]); call_here(rt, ctx, 0x08AEB82Cu); } G[16] = s0; G[17] = s1; G[18] = s2; ctx.fpr[20] = f20; }
// 0x08AE417C (a0 = the object, a1 = a code, a2 = a value; v0 = 1 on the error paths, else 0): code -1 sets the byte at +0x55 and answers 1; code -2
// stores the value at +0x48 and a zero at +0x4C, answering 1. Otherwise a code of 0 up to word(+0x44) - 1 (signed) makes +0x48 = word(+0x40) + code and
// answers 0; any other code, and every negative one, is logged when bit 0 of 0x08CDFB3C is set (0x08AD83B8(word(0x08CDFB40), 0x08C9145C, 0x484,
// 0x08C91538)) and answers 1.
void func_08AE417C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], code = ctx.gpr[5], value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x0u}});
    if (code == 0xFFFFFFFFu) {
        store8(object + 0x55u, 0x1u);
        ctx.gpr[2] = 0x1u;
        return;
    }
    if (code == 0xFFFFFFFEu) {
        put(rt, object + 0x48u, value);
        put(rt, object + 0x4Cu, 0u);
        ctx.gpr[2] = 0x1u;
        return;
    }
    if (static_cast<s32>(code) >= 0 && static_cast<s32>(code) <= static_cast<s32>(word(rt, object + 0x44u) - 0x1u)) {
        put(rt, object + 0x48u, word(rt, object + 0x40u) + code);
        ctx.gpr[2] = 0u;
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 0x1u) != 0u) {
        call_set(rt, ctx, 0x08AD83B8u,
                 {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x484u, 0x08C91538u, ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
    }
    ctx.gpr[2] = 0x1u;
}
// Copies the record at a0 into the call frame and runs the first part of its update: 08AF29B8(a1, flag ^ 1) with flag = byte +0x15 of a0,
// then, if byte +0x14 is set, 08AF2B70(frame, a1), 08C3F42C(frame+0xC, frame+4, frame, a3) and 08AF296C / 08AF1124 / 08AF296C / 08AF1068
// on a1 and on the result; otherwise 08AF23C0(a0, a1) and return.
void func_08AF23FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x30u); G[17] = G[4]; G[16] = G[5]; G[2] = load8(G[4] + 0x15u); G[4] = G[5]; G[5] = G[2] ^ 1u; call_here(rt, ctx, 0x08AF29B8u); G[2] = load8(G[17] + 0x14u); G[4] = frame.at(0u); G[5] = G[16]; if (G[2] == 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08AF23C0u); } else { call_here(rt, ctx, 0x08AF2B70u); G[3] = word(rt, G[17] + 8u); G[2] = word(rt, G[17] + 4u); G[6] = frame.at(0u); G[5] = frame.at(4u); G[4] = frame.at(0xCu); put(rt, frame.at(8u), G[3]); put(rt, frame.at(0xCu), G[2]); put(rt, frame.at(0x10u), 0u); put(rt, frame.at(4u), 0u); call_here(rt, ctx, 0x08C3F42Cu); G[4] = G[16]; call_here(rt, ctx, 0x08AF296Cu); G[4] = G[2]; call_here(rt, ctx, 0x08AF1124u); G[4] = G[16]; call_here(rt, ctx, 0x08AF296Cu); G[6] = load8(G[17] + 0x15u); G[4] = G[2]; G[5] = G[16]; call_here(rt, ctx, 0x08AF1068u); } } G[16] = s0; G[17] = s1; }
void func_08AF9FB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; { GuestFrame frame(ctx, 0x40u); G[21] = G[6]; G[6] = 0u; G[20] = G[7]; G[2] = word(rt, G[4] + 0x34u); G[19] = G[4]; if (G[2] != 0u) { call_here(rt, ctx, 0x08AF9DF0u); G[18] = G[3]; G[16] = G[2]; put(rt, frame.at(0x10u), G[2]); G[6] = 0u; put(rt, frame.at(0x14u), G[3]); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[3]); if (G[2] != G[3]) { G[17] = 0u; do { G[5] = word(rt, G[16] + 4u); G[4] = G[19]; G[6] = G[21]; G[7] = G[20]; call_here(rt, ctx, 0x08AF9E88u); G[2] = G[17] | G[2]; G[16] += 8u; G[17] = G[2] != 0u ? 1u : 0u; } while (G[16] != G[18]); G[6] = G[17]; } } G[2] = G[6]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; }
// 0x08AFA208 (a0 = the object, a1 = ?, a2 = a selector, a3 = an index, t0 = an extra word; v0 = 0 or a callee's): the index must be below the
// halfword at +0x10, and the 0x30-byte entry at word(object + 0x30) + 48 * index must have bit 0 or bit 1 of its halfword +0x2E set (else 0).
// The selector at 0 clears the byte result (the entry's byte +0x13): zero with a zero entry byte answers the bit-0 flag, and one runs
// 0x08AFCC0C(a1, word(entry + 0x14), entry's byte +0x13, bit-0 set ? entry's byte +0x10 : -1); a set selector and every other case spill a1 at sp
// and run 0x08C44434(object, sp, index, t0, 5, t1, t2, t3).
void func_08AFA208(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4], argument1 = ctx.gpr[5], selector = ctx.gpr[6] & 0xFFu;
    const u32 index = ctx.gpr[7], extra = ctx.gpr[8];
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x10u}});
    if (index >= load16(object + 0x10u)) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 entry = word(rt, object + 0x30u) + ((index << 6) - (index << 4));
    const u32 state = load16(entry + 0x2Eu);
    const u32 first_bit = state & 0x1u, second_bit = (state >> 1) & 0x1u;
    if (first_bit == 0u && second_bit == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 byte13 = load8(entry + 0x13u);
    ctx.gpr[2] = first_bit;  // v0 at both calls below: a callee that leaves it alone returns it
    if (selector == 0u) {
        if (byte13 == 0u) {
            ctx.gpr[2] = first_bit;
            return;
        }
        const u32 limit = first_bit != 0u ? load8(entry + 0x10u) : 0xFFFFFFFFu;
        ctx.gpr[2] = call_set(rt, ctx, 0x08AFCC0Cu, {argument1, word(rt, entry + 0x14u), byte13, limit});
        return;
    }
    put(rt, frame.at(0u), argument1);
    ctx.gpr[2] = call_set(rt, ctx, 0x08C44434u, {object, frame.at(0u), index, extra, 0x5u, ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
}
void func_08B17D00(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; { GuestFrame frame(ctx, 0x20u); G[2] = 1u; if (G[4] == G[2]) { G[16] = 0x08D60000u; G[2] = 0xFFFFu; G[4] = 0x08D62BD8u; if (G[5] == G[2]) { call_here(rt, ctx, 0x08B17C44u); G[7] = 0x08D70000u; G[8] = word(rt, 0x08D77350u); G[2] = 0x08CE0000u; G[9] = word(rt, 0x08CE0A2Cu); G[2] = 0x08D60000u; G[3] = 0x08D62BD0u; put(rt, 0x08D62BD0u, G[8]); G[4] = 0x08D60000u; G[6] = 0x08D62BD8u; G[2] = 0x08D62C88u; G[4] = 0x08D62B80u; G[5] = frame.at(0u); put(rt, 0x08D77350u, G[3]); put(rt, G[3] + 4u, G[6]); put(rt, frame.at(0u), G[2]); put(rt, frame.at(4u), G[9]); call_here(rt, ctx, 0x08B2B97Cu); } } else { const bool nz = G[4] != 0u; G[2] = 0xFFFFu; if (!nz) { G[4] = 0x08D62B80u; if (G[5] == G[2]) { call_here(rt, ctx, 0x08B2B910u); G[4] = 0x08D62BD8u; call_here(rt, ctx, 0x08B17CBCu); } else G[4] = 0x08D62B80u; } } } G[16] = s0; }
void func_08B187E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[2] = 1u; if (G[4] == G[2]) { G[2] = 0xFFFFu; if (G[5] == G[2]) { G[2] = 0x08D60000u; G[3] = 0x08D70000u; G[16] = 0x08D63C88u; G[17] = 0x08D68888u; G[4] = G[16]; do { G[16] += 0x130u; call_here(rt, ctx, 0x08B0DC34u); G[4] = G[16]; } while (G[16] != G[17]); } } else { G[2] = 0xFFFFu; if (G[4] == 0u && G[5] == G[2]) { G[2] = 0x08D68888u; G[3] = 0x08D60000u; G[16] = G[2]; G[18] = 0x08D63C88u; G[17] = G[2] - 0x130u; G[3] = word(rt, G[17]); for (;;) { G[16] -= 0x130u; G[4] = G[16]; G[2] = word(rt, G[3]); G[17] -= 0x130u; call_here(rt, ctx, G[2]); if (G[16] == G[18]) break; G[3] = word(rt, G[17]); } } } } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B1A9E4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[17] = 0x08D70000u; G[2] = 0x08D70000u; G[4] = 0x08D689E4u; G[18] = 1u; store8(0x08D689E0u, G[18]); call_here(rt, ctx, 0x08B344E0u); G[2] = 0x08D70000u; G[16] = load8(0x08D68A2Fu); G[4] = 0x08D689E4u; store8(0x08D68A2Fu, G[18]); call_here(rt, ctx, 0x08B3457Cu); const bool busy = G[16] != 0u; G[2] = 0x08D70000u; if (!busy) { G[16] = word(rt, 0x08D773DCu); while (G[16] != 0u) { G[2] = word(rt, G[16] + 4u); G[3] = word(rt, G[2] + 8u); G[2] += 8u; if (G[3] != 0u) { G[4] = word(rt, G[2] + 4u); call_here(rt, ctx, G[3]); } G[16] = word(rt, G[16]); } G[2] = 0x08D70000u; G[25] = word(rt, 0x08D68A28u); tail = G[25] != 0u; } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, G[25]); }
void func_08B28470(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x10u); G[18] = G[4]; call_here(rt, ctx, 0x08B273CCu); G[4] = G[18]; call_here(rt, ctx, 0x08B27384u); G[4] = G[18]; call_here(rt, ctx, 0x08B27460u); G[16] = word(rt, G[18] + 0x64u); G[17] = word(rt, G[18] + 0x5Cu); bool fail = false; for (;;) { G[5] = G[17]; if (G[16] == 0u) break; G[6] = G[16]; G[4] = G[18]; call_here(rt, ctx, 0x08B2811Cu); G[16] -= G[2]; G[17] += G[2]; if (static_cast<std::int32_t>(G[2]) < 0) { fail = true; break; } } G[3] = 0u; if (!fail) { G[4] = G[18]; G[5] = 0x100u; call_here(rt, ctx, 0x08B273A0u); G[3] = 0u; if (G[2] != 0u) { G[5] = 0x100u; G[4] = G[18]; call_here(rt, ctx, 0x08B2740Cu); G[4] = G[18]; call_here(rt, ctx, 0x08B27780u); G[4] = G[18]; call_here(rt, ctx, 0x08B27C28u); G[3] = G[2] != 0u ? 1u : 0u; } } G[2] = G[3]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B2CA08(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { G[6] -= 1u; G[2] = G[5] + 0x10u; G[3] = ~G[6]; G[6] += G[2]; G[3] = G[6] & G[3]; GuestFrame frame(ctx, 0x10u); G[6] = G[3] - G[2]; G[8] = G[6] < 0x20u ? 1u : 0u; G[18] = G[4]; G[17] = G[5]; if (G[2] != G[3]) { G[7] = G[3] - 0x10u; if (G[8] != 0u) { G[4] = word(rt, G[5] + 4u); G[2] = word(rt, G[5]); put(rt, G[7] + 4u, G[4]); put(rt, G[3] - 0x10u, G[2]); if (G[2] == 0u) put(rt, G[18] + 0xCu, G[7]); else put(rt, G[2] + 4u, G[7]); G[2] = word(rt, G[18] + 8u); G[2] = G[4] < G[2] ? 1u : 0u; G[17] = G[7]; if (G[2] != 0u) put(rt, G[4], G[7]); } else { call_here(rt, ctx, 0x08B2C42Cu); G[16] = G[2]; G[5] = G[17]; G[4] = G[18]; call_here(rt, ctx, 0x08B2C504u); G[17] = G[16]; } } G[2] = G[17]; } G[16] = s0; G[17] = s1; G[18] = s2; }
void func_08B2F950(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; bool tail = false; { GuestFrame frame(ctx, 0x10u); G[18] = G[5]; G[17] = G[4]; G[5] = word(rt, G[5]); call_here(rt, ctx, 0x08B2F948u); G[16] = G[2]; if (G[2] != 0u) { G[17] += 0x8FCu; G[4] = G[17]; call_here(rt, ctx, 0x08B344E0u); G[6] = G[18]; G[7] = G[16]; G[8] = G[18] + 0x1A0u; do { G[2] = word(rt, G[6]); G[3] = word(rt, G[6] + 4u); G[4] = word(rt, G[6] + 8u); G[5] = word(rt, G[6] + 0xCu); put(rt, G[7], G[2]); G[6] += 0x10u; G[7] += 0x10u; put(rt, G[7] - 0xCu, G[3]); put(rt, G[7] - 8u, G[4]); put(rt, G[7] - 4u, G[5]); } while (G[6] != G[8]); G[2] = word(rt, G[6] + 4u); G[3] = word(rt, G[6]); G[4] = G[17]; put(rt, G[7] + 4u, G[2]); put(rt, G[7], G[3]); tail = true; } } G[16] = s0; G[17] = s1; G[18] = s2; if (tail) jump(ctx, 0x08B3457Cu); }
void func_08B30110(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[2] = word(rt, G[4] + 0xCu); G[4] = G[2]; if (static_cast<std::int32_t>(G[2]) >= 0) { call_here(rt, ctx, 0x08C7AE78u); call_here(rt, ctx, 0x08B2E0B0u); G[19] = G[2]; call_here(rt, ctx, 0x08B35214u); G[4] = G[2]; G[18] = G[2]; call_here(rt, ctx, 0x08B344E0u); G[4] = word(rt, G[16] + 0xCu); call_here(rt, ctx, 0x08C7AEB8u); G[3] = 0x10000u; G[17] = G[16] + G[3]; G[2] = word(rt, G[17] - 0x69B4u); G[5] = 0u; G[4] = 0x4C00u; if (G[2] == 0u) { call_here(rt, ctx, 0x08B2F17Cu); put(rt, G[17] - 0x69B4u, G[2]); G[4] = 0u; call_here(rt, ctx, 0x08B35238u); } G[4] = G[18]; call_here(rt, ctx, 0x08B3457Cu); G[4] = G[19]; call_here(rt, ctx, 0x08B2E0A4u); G[2] = 0xFFFFFFFFu; put(rt, G[16] + 0xCu, G[2]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
void func_08B35598(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[6] = word(rt, G[4] + 8u); G[7] = word(rt, G[4] + 0xCu); G[5] = word(rt, G[16] + 4u); G[4] = word(rt, G[4]); call_here(rt, ctx, 0x08C7A930u); G[17] = G[2]; G[4] = G[2]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) > 0) { put(rt, frame.at(0u), 0u); call_here(rt, ctx, 0x08C7A950u); G[2] = 0x08D70000u; G[3] = word(rt, G[16] + 8u); G[5] = word(rt, 0x08D694C0u); G[6] = word(rt, frame.at(0u)); G[4] = word(rt, 0x08D694C4u); G[3] = (G[3] + 0xFFu) & 0xFFFFFF00u; G[5] = (G[5] + 0xFFu) & 0xFFFFFF00u; G[3] = G[6] + G[3]; G[3] = G[4] < G[3] ? 1u : 0u; G[4] = G[4] + G[5]; G[6] = G[6] < G[4] ? 1u : 0u; if (G[3] != 0u) { G[4] = G[16]; if (G[6] != 0u) { call_here(rt, ctx, 0x08B35598u); G[16] = G[2]; G[4] = G[17]; call_here(rt, ctx, 0x08C7A938u); G[17] = G[16]; } } } G[2] = G[17]; } G[16] = s0; G[17] = s1; }
// 0x08B411D4: calls 0x08B344E0 on a0+0x12C, then 0x08B3EE18 on a0+0x8DC with a1; its result R (when nonzero) is the a1 of
// 0x08B40950, whose result is returned (0 when R is 0); then calls 0x08B3457C on a0+0x12C. Returns that value in v0.
void func_08B411D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    SavedRegisters saved(rt, ctx, frame, {{31u, 0x1Cu}, {22u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 object = ctx.gpr[4];
    const u32 record = object + 0x12Cu;
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9] & 0xFFu;
    ctx.gpr[16] = object;
    ctx.gpr[17] = a1;
    ctx.gpr[18] = a2;
    ctx.gpr[19] = a3;
    ctx.gpr[20] = t0;
    ctx.gpr[21] = t1;
    ctx.gpr[22] = record;
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08B344E0u);
    ctx.gpr[4] = object + 0x8DCu;
    ctx.gpr[5] = a1;
    call_here(rt, ctx, 0x08B3EE18u);
    const u32 result = ctx.gpr[2];
    ctx.gpr[5] = result;
    ctx.gpr[4] = object;
    ctx.gpr[6] = a2;
    ctx.gpr[7] = a3;
    ctx.gpr[8] = t0;
    ctx.gpr[9] = t1;
    ctx.gpr[16] = 0u;
    if (result != 0u) {
        call_here(rt, ctx, 0x08B40950u);
        ctx.gpr[16] = ctx.gpr[2];
    }
    ctx.gpr[4] = record;
    call_here(rt, ctx, 0x08B3457Cu);
    ctx.gpr[2] = ctx.gpr[16];
}
// 0x08B4341C: only when t0 is 0xC, the halfword at a3+8 is below 0x20, the signed halfword at a3+0xA is not negative, and
// 0x08B3F098(a0+0x8DC) returns a pointer P whose halfword equals the signed halfword at a0 + 2 * (a3's +8) + 0x948: calls
// 0x08B40B48(a0, sext(+8), 0, halfword at P), then tail-jumps to 0x08B43370 with a0, a1 = signed +8 and a2 = signed +0xA.
// Every other exit returns with v0 (and v1) as the asm leaves them.
void func_08B4341C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    bool tail = false;
    {
        GuestFrame frame(ctx, 0x10u);
        SavedRegisters saved(rt, ctx, frame, {{31u, 0x8u}, {16u, 0x0u}, {17u, 0x4u}});
        const u32 object = ctx.gpr[4];
        const u32 record = ctx.gpr[7];
        ctx.gpr[17] = object;
        ctx.gpr[16] = record;
        ctx.gpr[6] = ctx.gpr[10];
        ctx.gpr[7] = ctx.gpr[11];
        ctx.gpr[2] = 0xCu;
        if (ctx.gpr[8] != 0xCu) return;
        if (load16(record + 8u) >= 0x20u) {
            ctx.gpr[2] = 0u;
            return;
        }
        ctx.gpr[2] = signed_half(rt, record + 0xAu);
        if (static_cast<s32>(ctx.gpr[2]) < 0) return;
        ctx.gpr[4] = object + 0x8DCu;
        call_here(rt, ctx, 0x08B3F098u);
        ctx.gpr[3] = ctx.gpr[2];
        if (ctx.gpr[2] == 0u) return;
        const u32 pointer = ctx.gpr[2];
        const u32 index = load16(record + 8u);
        const u32 scaled = object + (index << 1);
        ctx.gpr[7] = load16(pointer);
        ctx.gpr[6] = 0u;
        ctx.gpr[5] = sext(index, 16);
        ctx.gpr[2] = scaled;
        ctx.gpr[3] = signed_half(rt, scaled + 0x948u);
        if (ctx.gpr[7] != ctx.gpr[3]) return;
        ctx.gpr[4] = object;
        call_here(rt, ctx, 0x08B40B48u);
        ctx.gpr[6] = signed_half(rt, record + 0xAu);
        ctx.gpr[5] = signed_half(rt, record + 8u);
        ctx.gpr[4] = object;
        tail = true;
    }
    if (tail) jump(ctx, 0x08B43370u);
}
// Transform setup of the object at a0: the four 16-bit fields +0x130/+0x132 (scaled by 16 and added to the words at
// +0xAC/+0xAE) and +0x134/+0x136 become floats at +0x110..+0x124 through the constants at 0x08CB61E0..EC; flags |= 0x18
// at +0x6C; +0x180/+0x184 cleared. Exit: v0 = 0x08CB0000, v1 = the flags, f0 = the last constant (as the original).
void func_08B589A0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float f136 = static_cast<float>(static_cast<s32>(sext(load16(self + 0x136u), 16)));
    const float f134 = static_cast<float>(static_cast<s32>(sext(load16(self + 0x134u), 16)));
    const u32 x = load16(self + 0xACu) + (sext(load16(self + 0x130u), 16) << 4);
    const u32 y = load16(self + 0xAEu) + (sext(load16(self + 0x132u), 16) << 4);
    const float fx = static_cast<float>(static_cast<s32>(x));
    const float fy = static_cast<float>(static_cast<s32>(y));
    const float k0 = float_at(rt, 0x08CB61E0u);
    const float k1 = float_at(rt, 0x08CB61E4u);
    const float k2 = float_at(rt, 0x08CB61E8u);
    const float k3 = float_at(rt, 0x08CB61ECu);
    const u32 flags = word(rt, self + 0x6Cu) | 0x18u;
    const float f110 = psp_mul(f134, k1);
    put(rt, self + 0x6Cu, flags);
    put_float(rt, self + 0x114u, psp_mul(f136, k2));
    put_float(rt, self + 0x120u, psp_mul(fx, k0) + f110);
    put_float(rt, self + 0x124u, psp_mul(fy, k0) + psp_mul(f136, k1));
    put_float(rt, self + 0x174u, k3);
    put_float(rt, self + 0x110u, f110);
    put_float(rt, self + 0x170u, k3);
    put(rt, self + 0x180u, 0u);
    put(rt, self + 0x184u, 0u);
    ctx.gpr[2] = 0x08CB0000u;
    ctx.gpr[3] = flags;
    ctx.fpr[0] = k3;
}
// 0x08B92AA4: one partition pass of a quicksort over 8-byte records (a float key at +0, a signed word at +4) between a2 (up) and
// a1 (down), with the pivot's float in f2 and its word in a3. Scans up past records below the pivot and down past records above
// it, swaps the two records where the scans stop, and repeats until they cross. Returns the up position in v0.
void func_08B92AA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    ctx.fpr[2] = float_at(rt, ctx.gpr[6]);
    ctx.gpr[7] = word(rt, ctx.gpr[6] + 4u);
    const u32 pivot_key = ctx.gpr[7];
    u32 up = ctx.gpr[4];
    u32 down = ctx.gpr[5];
    for (;;) {
        for (;;) {
            ctx.fpr[1] = float_at(rt, up);
            if (ctx.fpr[1] < ctx.fpr[2]) { up += 8u; continue; }
            if (ctx.fpr[2] < ctx.fpr[1]) break;
            if (!(static_cast<s32>(word(rt, up + 4u)) < static_cast<s32>(pivot_key))) break;
            up += 8u;
        }
        down -= 8u;
        for (;;) {
            ctx.fpr[0] = float_at(rt, down);
            if (ctx.fpr[2] < ctx.fpr[0]) { down -= 8u; continue; }
            if (ctx.fpr[0] < ctx.fpr[2]) break;
            if (!(static_cast<s32>(pivot_key) < static_cast<s32>(word(rt, down + 4u)))) break;
            down -= 8u;
        }
        if (!(up < down)) break;
        const u32 low_word = word(rt, down);
        const u32 low_tag = word(rt, down + 4u);
        const u32 high_tag = word(rt, up + 4u);
        put(rt, up, low_word);
        put(rt, up + 4u, low_tag);
        up += 8u;
        put(rt, down + 4u, high_tag);
        put_float(rt, down, ctx.fpr[1]);
        ctx.gpr[2] = low_word;
        ctx.gpr[3] = low_tag;
        ctx.gpr[4] = high_tag;
    }
    ctx.gpr[2] = up;
    ctx.gpr[5] = down;
    ctx.gpr[6] = up;
}
void func_08BB0D40(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; const std::uint32_t s5 = G[21]; const std::uint32_t fp = G[30]; { GuestFrame frame(ctx, 0x40u); G[21] = G[5]; G[17] = G[4]; G[18] = word(rt, G[6]); G[30] = word(rt, G[6] + 4u); if (G[4] != G[5]) { G[19] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[30]) >> 1); G[20] = G[30] & 1u; G[16] = G[4] + G[19]; G[4] = G[17] + G[19]; do { G[2] = G[18]; G[17] += 0x400u; if (G[20] != 0u) { G[2] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[2] + G[18]); } G[16] += 0x400u; call_here(rt, ctx, G[2]); G[4] = G[17] + G[19]; } while (G[21] != G[17]); } G[2] = G[18]; G[3] = G[30]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; G[21] = s5; G[30] = fp; }
// Copies the run of 0x40-byte records from a0 up to a1 into the records at a2: each gets its two header words (+4, +8),
// five floats (+0xC..+0x1C) and the vtable 0x08CCFC90 at +0; then two calls to 0x089FA280 on the +0x20 and +0x30
// sub-records. A null destination record copies and calls nothing. Exit: v0 = the next destination record.
void func_08BE864C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x20u); G[18] = G[5]; G[17] = G[4]; G[16] = G[6]; if (G[4] != G[5]) { G[2] = 0x08CD0000u; G[19] = 0x08CCFC90u; do { G[4] = G[16] + 0x20u; G[5] = G[17] + 0x20u; if (G[16] != 0u) { G[2] = word(rt, G[17] + 4u); G[3] = word(rt, G[17] + 8u); ctx.fpr[0] = float_at(rt, G[17] + 0xCu); ctx.fpr[1] = float_at(rt, G[17] + 0x10u); ctx.fpr[2] = float_at(rt, G[17] + 0x14u); ctx.fpr[3] = float_at(rt, G[17] + 0x18u); ctx.fpr[4] = float_at(rt, G[17] + 0x1Cu); put(rt, G[16] + 4u, G[2]); put(rt, G[16] + 8u, G[3]); put_float(rt, G[16] + 0xCu, ctx.fpr[0]); put_float(rt, G[16] + 0x10u, ctx.fpr[1]); put_float(rt, G[16] + 0x14u, ctx.fpr[2]); put_float(rt, G[16] + 0x18u, ctx.fpr[3]); put_float(rt, G[16] + 0x1Cu, ctx.fpr[4]); put(rt, G[16], G[19]); call_here(rt, ctx, 0x089FA280u); G[4] = G[16] + 0x30u; G[5] = G[17] + 0x30u; call_here(rt, ctx, 0x089FA280u); } G[17] += 0x40u; G[16] += 0x40u; } while (G[18] != G[17]); } G[2] = G[16]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// Two virtual-style dispatches, then a copy. The object at a1 holds the first callee at +0x14, or a table slot when bit 0
// of +0x18 is set (its argument a0 = a2 + (+0x18 >> 1)); the value it returns is the object for the second dispatch,
// whose callee is at +0x1C or a slot of its table (bit 0 of +0x20). The two floats of the second result are copied to a0.
// Exit: v0 = a0 (the destination), v1 = the second result.
void func_08BEBF8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; { GuestFrame frame(ctx, 0x10u); G[17] = G[4]; G[16] = G[5]; G[3] = word(rt, G[5] + 0x18u); G[2] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[3]) >> 1); G[4] = G[6] + G[2]; G[2] = G[3] & 1u; G[5] = word(rt, G[5] + 0x14u); if (G[2] != 0u) G[2] = word(rt, word(rt, G[4]) + G[5]); else G[2] = G[5]; call_here(rt, ctx, G[2]); G[5] = G[2]; G[2] = word(rt, G[16] + 0x20u); G[3] = static_cast<std::uint32_t>(static_cast<std::int32_t>(G[2]) >> 1); G[2] &= 1u; G[4] = G[5] + G[3]; if (G[2] != 0u) { G[3] = word(rt, G[16] + 0x1Cu); G[2] = word(rt, word(rt, G[4]) + G[3]); } else { G[2] = word(rt, G[16] + 0x1Cu); G[4] = G[3] + G[5]; } call_here(rt, ctx, G[2]); ctx.fpr[1] = float_at(rt, G[2]); G[3] = G[2]; G[2] = G[17]; put_float(rt, G[17], ctx.fpr[1]); ctx.fpr[0] = float_at(rt, G[3] + 4u); put_float(rt, G[17] + 4u, ctx.fpr[0]); } G[16] = s0; G[17] = s1; }
void func_08C18D28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; const std::uint32_t s4 = G[20]; { GuestFrame frame(ctx, 0x30u); G[17] = word(rt, G[4]); G[19] = G[4]; if (G[17] != G[4]) { G[2] = 0x08D70000u; G[20] = 0x08D74FD0u; do { G[2] = word(rt, G[17] + 0xCu); G[18] = word(rt, G[17]); G[4] = G[2]; if (G[2] != 0u) call_here(rt, ctx, 0x08A5B930u); G[2] = word(rt, G[17] + 8u); G[5] = 0xFFFFFFFFu; G[16] = G[2] - 0xCu; G[4] = G[2] - 4u; if (G[20] != G[16]) { call_here(rt, ctx, 0x08B60804u); G[4] = G[16]; G[5] = frame.at(0u); if (static_cast<std::int32_t>(G[2]) <= 0) call_here(rt, ctx, 0x08B8542Cu); } G[4] = G[17]; G[5] = 0x10u; G[6] = 4u; G[17] = G[18]; call_here(rt, ctx, 0x08A5BC54u); } while (G[19] != G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; G[20] = s4; }
void func_08C54C20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; const std::uint32_t s3 = G[19]; { GuestFrame frame(ctx, 0x30u); G[18] = frame.at(4u); G[17] = G[6]; G[16] = G[5]; G[5] += 0x6Cu; G[19] = G[4]; call_here(rt, ctx, 0x08B5C450u); G[4] = G[18]; G[5] = G[16]; G[6] = G[17]; call_here(rt, ctx, 0x08B6594Cu); G[4] = G[18]; call_here(rt, ctx, 0x08B5D34Cu); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08C548C4u); G[16] = word(rt, G[16] + 0x78u); G[18] = G[16] + 0x1Cu; if (G[16] != 0u) { G[4] = frame.at(0u); G[5] = G[18]; call_here(rt, ctx, 0x08B5C450u); G[3] = word(rt, G[16]); G[4] = G[16]; G[2] = word(rt, G[3] + 8u); G[5] = G[17]; call_here(rt, ctx, G[2]); G[4] = G[18]; G[5] = G[17]; call_here(rt, ctx, 0x08B5D1E0u); G[4] = frame.at(0u); call_here(rt, ctx, 0x08B5D34Cu); } G[2] = G[19]; } G[16] = s0; G[17] = s1; G[18] = s2; G[19] = s3; }
// 0x08C75840: P = the word at *a0. Unless word(P-8) == a1 and word(P-4) <= 0, calls 0x08C74458(P-0xC, frame, max(a1, N) - N)
// with N = word(P-0xC). Then, unless *a0 - 0xC is the list head 0x08D77498, calls 0x08B60804(*a0 - 4, -1) and, when that is
// <= 0, 0x08C74884(*a0 - 0xC, frame); stores the result of 0x08C74458 at *a0. Early exits return word(P-4) in v0.
void func_08C75840(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { const std::uint32_t s0 = G[16]; const std::uint32_t s1 = G[17]; const std::uint32_t s2 = G[18]; { GuestFrame frame(ctx, 0x20u); G[16] = G[4]; G[4] = word(rt, G[4]); G[2] = word(rt, G[4] - 8u); G[3] = G[5]; bool go = true; if (G[2] == G[5]) { G[2] = word(rt, G[4] - 4u); go = static_cast<std::int32_t>(G[2]) > 0; } if (go) { G[6] = word(rt, G[4] - 0xCu); G[5] = frame.at(0u); G[4] -= 0xCu; G[2] = G[3] < G[6] ? 1u : 0u; if (G[2] != 0u) G[3] = G[6]; G[6] = G[3] - G[6]; call_here(rt, ctx, 0x08C74458u); G[4] = word(rt, G[16]); G[18] = G[2]; G[2] = 0x08D70000u; G[17] = G[4] - 0xCu; G[2] = 0x08D77498u; if (G[17] != G[2]) { G[4] -= 4u; G[5] = 0xFFFFFFFFu; call_here(rt, ctx, 0x08B60804u); if (static_cast<std::int32_t>(G[2]) <= 0) { G[4] = G[17]; G[5] = frame.at(0u); call_here(rt, ctx, 0x08C74884u); } } put(rt, G[16], G[18]); } } G[16] = s0; G[17] = s1; G[18] = s2; }
// Init of the object at a0: the sub-object at +0xA8 is built by 0x08B65660 and its fields cleared, the object takes the
// vtables 0x08CDC374 (at +0) and 0x08CDC388 (at +0xA8), a field at an offset read from the vtable of 0x08CDC358 gets that
// table's entry, and +0x78..+0x84 are zeroed. Then 0x08C771D4 runs on the base at +4 and 0x08C54A7C on the sub-object.
void func_08C79A90(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 sub = self + 0xA8u;
    const u32 base = self + 4u;
    const u32 table = 0x08CDC358u;
    ctx.gpr[4] = sub;
    call_here(rt, ctx, 0x08B65660u);
    const u32 table_vtable = word(rt, table + 4u);
    store8(sub + 0x74u, 0u);
    put(rt, sub + 0x70u, 0u);
    const u32 field_offset = word(rt, table_vtable - 0xCu);
    put(rt, self + field_offset, word(rt, table + 8u));
    put(rt, self, 0x08CDC374u);
    put(rt, self + 0xA8u, 0x08CDC388u);
    store8(sub + 0x75u, 0u);
    put(rt, sub + 0x78u, 0u);
    put(rt, sub + 0x7Cu, 0u);
    put(rt, sub + 0x80u, 0u);
    put(rt, sub + 0x84u, 0u);
    ctx.gpr[4] = base;
    ctx.gpr[5] = table;
    call_here(rt, ctx, 0x08C771D4u);
    ctx.gpr[4] = sub;
    ctx.gpr[5] = base;
    call_here(rt, ctx, 0x08C54A7Cu);
}

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_210
} // namespace gt::game

#define HOT210(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_210::name, gt::ReturnKind::kind)
HOT210(0x08973898u, func_08973898, Word);
HOT210(0x089857C4u, func_089857C4, Word);
HOT210(0x0899B5DCu, func_0899B5DC, Word);
HOT210(0x08985238u, func_08985238, Word);
HOT210(0x089E44A4u, func_089E44A4, Word);
HOT210(0x089E4558u, func_089E4558, Word);
HOT210(0x089E4854u, func_089E4854, Word);
HOT210(0x089F059Cu, func_089F059C, Word);
HOT210(0x089F0650u, func_089F0650, Word);
HOT210(0x089F0704u, func_089F0704, Word);
HOT210(0x089F07B8u, func_089F07B8, Word);
HOT210(0x089F0920u, func_089F0920, Word);
HOT210(0x08985C60u, func_08985C60, Word);
HOT210(0x0898D328u, func_0898D328, Word);
HOT210(0x0899942Cu, func_0899942C, Word);
HOT210(0x0899A838u, func_0899A838, Word);
HOT210(0x089D82C0u, func_089D82C0, Word);
HOT210(0x089DF7D4u, func_089DF7D4, Word);
HOT210(0x089F086Cu, func_089F086C, Word);
HOT210(0x08A1A28Cu, func_08A1A28C, Word);
HOT210(0x0899B690u, func_0899B690, Word);
HOT210(0x0899B744u, func_0899B744, Word);
HOT210(0x0899B7F8u, func_0899B7F8, Word);
// HOT210(0x08841ECCu, func_08841ECC, Word);  // no comparable synthetic case yet
HOT210(0x0899D3D8u, func_0899D3D8, Word);
HOT210(0x089A01F8u, func_089A01F8, Word);
HOT210(0x08A0A4ECu, func_08A0A4EC, Word);
HOT210(0x089B7230u, func_089B7230, Word);
HOT210(0x08C0E0F8u, func_08C0E0F8, Word);
// HOT210(0x08842148u, func_08842148, Word);  // no comparable synthetic case yet
HOT210(0x089A02ACu, func_089A02AC, Word);
HOT210(0x089B86C4u, func_089B86C4, Word);
HOT210(0x08A0A5A0u, func_08A0A5A0, Word);
HOT210(0x08C0E258u, func_08C0E258, Word);
HOT210(0x0899D48Cu, func_0899D48C, Word);
// HOT210(0x088062D0u, func_088062D0, Word);  // no comparable synthetic case yet
HOT210(0x0881FB90u, func_0881FB90, Word);
// HOT210(0x08821558u, func_08821558, Word);  // no comparable synthetic case yet
HOT210(0x0882160Cu, func_0882160C, Word);
// HOT210(0x0882F5C0u, func_0882F5C0, Word);  // no comparable synthetic case yet
// HOT210(0x088549C4u, func_088549C4, Word);  // no comparable synthetic case yet
HOT210(0x0887AE54u, func_0887AE54, Word);
HOT210(0x0887BCD4u, func_0887BCD4, Word);
HOT210(0x0887C2F8u, func_0887C2F8, Word);
HOT210(0x088BC9A8u, func_088BC9A8, Float);
HOT210(0x088CB26Cu, func_088CB26C, Word);
HOT210(0x088CDE3Cu, func_088CDE3C, Word);
HOT210(0x088D5108u, func_088D5108, Word);
// HOT210(0x088E5A34u, func_088E5A34, Word);  // no comparable synthetic case yet
// HOT210(0x089061F4u, func_089061F4, Word);  // no comparable synthetic case yet
HOT210(0x089A6D70u, func_089A6D70, Word);
HOT210(0x089AD750u, func_089AD750, Word);
HOT210(0x089CD738u, func_089CD738, Word);
// HOT210(0x089CF190u, func_089CF190, Word);  // no comparable synthetic case yet
// HOT210(0x089E6EECu, func_089E6EEC, Word);  // no comparable synthetic case yet
HOT210(0x08A1EA50u, func_08A1EA50, Word);
HOT210(0x08A1E99Cu, func_08A1E99C, Word);
HOT210(0x08A24B9Cu, func_08A24B9C, Word);
HOT210(0x08A57930u, func_08A57930, Word);
HOT210(0x08A90644u, func_08A90644, Word);
HOT210(0x08ABD2E4u, func_08ABD2E4, Word);
HOT210(0x08AC46B8u, func_08AC46B8, Word);
// HOT210(0x08AC6B24u, func_08AC6B24, Word);  // no comparable synthetic case yet
// HOT210(0x08ACEA8Cu, func_08ACEA8C, Word);  // no comparable synthetic case yet
HOT210(0x08AD95ECu, func_08AD95EC, Word);
HOT210(0x08ADDCD4u, func_08ADDCD4, Word);
HOT210(0x08AE0EB0u, func_08AE0EB0, Word);
HOT210(0x08AE417Cu, func_08AE417C, Word);
HOT210(0x08AF23FCu, func_08AF23FC, Word);
HOT210(0x08AF9FB0u, func_08AF9FB0, Word);
HOT210(0x08AFA208u, func_08AFA208, Word);
HOT210(0x08B17D00u, func_08B17D00, Word);
HOT210(0x08B187E4u, func_08B187E4, Word);
// HOT210(0x08B1A9E4u, func_08B1A9E4, Word);  // no comparable synthetic case yet
// HOT210(0x08B28470u, func_08B28470, Word);  // no comparable synthetic case yet
HOT210(0x08B2CA08u, func_08B2CA08, Word);
HOT210(0x08B2F950u, func_08B2F950, Word);
// HOT210(0x08B30110u, func_08B30110, Word);  // no comparable synthetic case yet
HOT210(0x08B35598u, func_08B35598, Word);
HOT210(0x08B411D4u, func_08B411D4, Word);
HOT210(0x08B4341Cu, func_08B4341C, Word);
HOT210(0x08B589A0u, func_08B589A0, Word);
HOT210(0x08B92AA4u, func_08B92AA4, Word);
// HOT210(0x08BB0D40u, func_08BB0D40, DoubleWord);  // no comparable synthetic case yet
// HOT210(0x08BE864Cu, func_08BE864C, Word);  // no comparable synthetic case yet
// HOT210(0x08BEBF8Cu, func_08BEBF8C, Word);  // no comparable synthetic case yet
// HOT210(0x08C18D28u, func_08C18D28, Word);  // no comparable synthetic case yet
// HOT210(0x08C54C20u, func_08C54C20, Word);  // no comparable synthetic case yet
HOT210(0x08C75840u, func_08C75840, Word);
HOT210(0x08C79A90u, func_08C79A90, Word);
