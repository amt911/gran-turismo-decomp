// Hot batch 307: eighty-six to ninety-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (script bindings, a file seek, a request allocator, a string-to-object bridge,
// a recursive tree copy, name lookups, a float setter and a pair collector).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_307 {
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

void func_089BB55C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x38u), G[22]); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x3Cu), G[31]); put(rt, frame.at(0x34u), G[21]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); G[22] = G[4]; G[20] = G[5]; call_here(rt, ctx, 0x089BA708u); G[18] = word(rt, G[22] + 0x44u); G[19] = word(rt, G[20] + 0x44u); while (G[18] != 0u) { G[16] = word(rt, G[18] + 0xCu); G[17] = word(rt, G[19] + 0xCu); while (G[16] != 0u) { G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x089BB55Cu); G[16] = word(rt, G[16] + 0x54u); G[17] = word(rt, G[17] + 0x54u); } G[18] = word(rt, G[18] + 0x18u); G[19] = word(rt, G[19] + 0x18u); } G[21] = frame.at(8u); G[4] = G[21]; G[19] = frame.at(0xCu); call_here(rt, ctx, 0x08A76AA0u); G[4] = G[19]; call_here(rt, ctx, 0x08A5D438u); G[2] = word(rt, G[20]); G[6] = 0x08CF6F30u; G[4] = G[20]; G[3] = word(rt, G[2] + 0x10Cu); G[5] = G[19]; call_here(rt, ctx, G[3]); G[18] = word(rt, frame.at(0xCu)); G[16] = frame.at(4u); if (G[18] != 0u) { G[2] = word(rt, G[18]); G[4] = G[16]; G[17] = word(rt, G[2] + 0x1Cu); G[5] = frame.at(0u); put(rt, frame.at(0u), G[22]); call_here(rt, ctx, 0x089BAC3Cu); G[4] = G[18]; G[5] = G[21]; G[6] = G[16]; call_here(rt, ctx, G[17]); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); } G[2] = word(rt, frame.at(8u)); G[17] = frame.at(0x10u); if (G[2] != 0u) { G[4] = G[17]; call_here(rt, ctx, 0x08A76AA0u); G[16] = word(rt, frame.at(8u)); if (G[16] == 0u) { G[4] = 0x08CA5CA8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[2] = word(rt, G[16]); G[4] = G[16]; G[5] = G[17]; G[3] = word(rt, G[2] + 0xCCu); G[6] = 0u; G[7] = 0u; call_here(rt, ctx, G[3]); G[4] = G[17]; call_here(rt, ctx, 0x08A5B9ECu); } G[4] = G[19]; call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[21]; call_here(rt, ctx, 0x08A5B9ECu); G[22] = word(rt, frame.at(0x38u)); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[21] = word(rt, frame.at(0x34u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); }  } }
void func_0883976C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x220u); put(rt, frame.at(0x1F4u), G[17]); put(rt, frame.at(0x20Cu), G[23]); put(rt, frame.at(0x1F0u), G[16]); put(rt, frame.at(0x214u), G[31]); put(rt, frame.at(0x210u), G[30]); put(rt, frame.at(0x208u), G[22]); put(rt, frame.at(0x204u), G[21]); put(rt, frame.at(0x200u), G[20]); put(rt, frame.at(0x1FCu), G[19]); put(rt, frame.at(0x1F8u), G[18]); G[17] = frame.at(4u); G[23] = G[4]; G[4] = G[17]; call_here(rt, ctx, 0x08838FBCu); G[16] = word(rt, frame.at(4u)); if (G[16] == 0u) { G[4] = 0x08C9BBF8u; call_here(rt, ctx, 0x08A5BB7Cu); } G[4] = G[16]; call_here(rt, ctx, 0x08838DC4u); G[22] = frame.at(8u); G[4] = G[17]; G[16] = G[2]; G[17] = frame.at(0x10u); call_here(rt, ctx, 0x08A5B9ECu); G[4] = G[22]; call_here(rt, ctx, 0x08A98A70u); G[4] = G[16]; G[5] = G[17]; call_here(rt, ctx, 0x08930F8Cu); G[19] = G[17]; if (G[2] != 0u) { G[21] = frame.at(0x1F0u); G[20] = 0xFFFFFFFFu; G[30] = 0x08CA0000u; G[16] = word(rt, G[19]); do { G[17] = word(rt, G[19] + 4u); if (G[20] != G[16] || G[20] != G[17]) { G[18] = word(rt, frame.at(8u)); if (G[18] == 0u) { G[4] = 0x08C9BC1Cu; call_here(rt, ctx, 0x08A5BB7Cu); } G[18] += 0x14u; G[6] = G[16]; G[7] = G[17]; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5DEE8u); G[5] = word(rt, G[18] + 4u); G[2] = word(rt, G[18] + 8u); if (G[5] == G[2]) { G[4] = G[18]; G[6] = frame.at(0u); call_here(rt, ctx, 0x08B8A03Cu); } else { G[4] = G[5]; if (G[5] != 0u) { G[5] = frame.at(0u); call_here(rt, ctx, 0x08A76ABCu); G[5] = word(rt, G[18] + 4u); } G[5] += 4u; put(rt, G[18] + 4u, G[5]); } G[4] = frame.at(0u); call_here(rt, ctx, 0x08A5B9ECu); } G[19] += 8u; if (G[19] == G[21]) break; G[16] = word(rt, G[19]); } while (true); } G[5] = word(rt, frame.at(8u)); if (G[23] != G[22]) { G[4] = G[23]; call_here(rt, ctx, 0x08A5BAD8u); } G[4] = G[22]; call_here(rt, ctx, 0x08A5B9ECu); G[17] = word(rt, frame.at(0x1F4u)); G[23] = word(rt, frame.at(0x20Cu)); G[16] = word(rt, frame.at(0x1F0u)); G[30] = word(rt, frame.at(0x210u)); G[22] = word(rt, frame.at(0x208u)); G[21] = word(rt, frame.at(0x204u)); G[20] = word(rt, frame.at(0x200u)); G[19] = word(rt, frame.at(0x1FCu)); G[18] = word(rt, frame.at(0x1F8u)); }  } }

#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_307
} // namespace gt::game

#define HOT307(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_307::name, gt::ReturnKind::kind)
// HOT307(0x089BB55Cu, func_089BB55C, Word);  // no comparable synthetic case yet
// HOT307(0x0883976Cu, func_0883976C, Word);  // no comparable synthetic case yet
