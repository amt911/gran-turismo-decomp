// Hot batch 305: eighty-three to eighty-five-instruction functions no route reaches, written by hand from `tools.disasm`
// and verified by synthetic cases (visitor-name copies, script bindings, number formatting, a bounded counter,
// paired object setup, field lookups, lazy children and a virtual dispatcher).
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <utility>

namespace gt::game {
namespace hot_batch_305 {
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

// Releases a reference to a temporary string: 0x08B60804(data - 4, -1) drops one and, when the count reaches zero,
// 0x08B8542C(header, scratch) frees the buffer. The empty header 0x08D74FD0 is left alone. v0 is the caller's (the asm
// does not load it in every block) and stays so when nothing is freed.
void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    ctx.gpr[16] = header;
    if (header == 0x08D74FD0u) return;
    const u32 count = call_set(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
    if (static_cast<s32>(count) > 0) return;
    call_set(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

#define G ctx.gpr
#define load8(address) rt.memory().load8(address)
#define load16(address) rt.memory().load16(address)
#define store8(address, value) rt.memory().store8((address), static_cast<std::uint8_t>(value))
#define store16(address, value) rt.memory().store16((address), static_cast<std::uint16_t>(value))

void func_0880B184(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { { { GuestFrame frame(ctx, 0x40u); put(rt, frame.at(0x30u), G[20]); put(rt, frame.at(0x34u), G[31]); put(rt, frame.at(0x2Cu), G[19]); put(rt, frame.at(0x28u), G[18]); put(rt, frame.at(0x24u), G[17]); put(rt, frame.at(0x20u), G[16]); G[2] = G[4]; G[20] = G[4]; G[5] = G[6]; G[3] = 0u; G[4] = 4u; do { G[3] += 1u; put(rt, G[2] + 0xCu, 0u); G[2] += 4u; } while (G[3] != G[4]); G[16] = frame.at(0xCu); G[4] = G[16]; call_here(rt, ctx, 0x08969244u); G[17] = word(rt, frame.at(0xCu)); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); G[18] = frame.at(8u); G[16] = frame.at(0x10u); put(rt, G[20] + 0xCu, G[17]); G[5] = 0x08C98400u; G[4] = G[18]; call_here(rt, ctx, 0x08A69B3Cu); G[4] = G[16]; call_here(rt, ctx, 0x08969160u); G[6] = G[18]; G[5] = G[16]; G[4] = G[17]; call_here(rt, ctx, 0x08A7BFD0u); G[17] = word(rt, frame.at(0x10u)); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); put(rt, G[20] + 0x10u, G[17]); G[4] = G[18]; call_here(rt, ctx, 0x08A69D68u); G[18] = frame.at(4u); G[19] = word(rt, G[20] + 0x10u); G[5] = 0x08C98408u; G[4] = G[18]; call_here(rt, ctx, 0x08A69B3Cu); G[4] = G[16]; call_here(rt, ctx, 0x08969160u); G[6] = G[18]; G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x08A7BFD0u); G[17] = word(rt, frame.at(0x10u)); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); put(rt, G[20] + 0x14u, G[17]); G[4] = G[18]; call_here(rt, ctx, 0x08A69D68u); G[5] = 0x08C98410u; G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69B3Cu); G[4] = G[16]; call_here(rt, ctx, 0x08969160u); G[6] = frame.at(0u); G[5] = G[16]; G[4] = G[19]; call_here(rt, ctx, 0x08A7BFD0u); G[17] = word(rt, frame.at(0x10u)); G[4] = G[16]; call_here(rt, ctx, 0x08A5B9ECu); put(rt, G[20] + 0x18u, G[17]); G[4] = frame.at(0u); call_here(rt, ctx, 0x08A69D68u); G[2] = 1u; store8(G[20] + 8u, G[2]); G[20] = word(rt, frame.at(0x30u)); G[19] = word(rt, frame.at(0x2Cu)); G[18] = word(rt, frame.at(0x28u)); G[17] = word(rt, frame.at(0x24u)); G[16] = word(rt, frame.at(0x20u)); }  } }
// 0x0887BB3C (a0 = self; v0 = the object at +4): when the flag at +0x24 has bit 30 clear, the fields +0x18/+0x1C/+0x20
// are copied to +0xC/+0x10/+0x14 and, with a positive count at +0xC, 0x0887B980 fills each 0x38-byte record at +0x2C and
// bit 30 is set. With a positive count and no object at +0, 0x08B62344(0x64) / 0x088A31B4 make one whose virtual +8 is
// called and whose virtual +0x68 gets (0, 0). Without an object at +4, one is made and set up (0x088982C4, 0x08898664)
// and the function ends in that object's virtual +0x14 (0, 0, 0) instead of returning.
void func_0887BB3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    SavedRegisters saved(rt, ctx, frame, {{17u, 0x4u}, {31u, 0xCu}, {18u, 0x8u}, {16u, 0x0u}});
    ctx.gpr[17] = self;
    u32 count = 0u;
    bool proceed = true;
    if (((word(rt, self + 0x24u) >> 30) & 1u) == 0u) {
        const u32 low = word(rt, self + 0x1Cu);
        const u32 high = word(rt, self + 0x20u);
        count = word(rt, self + 0x18u);
        put(rt, self + 0x10u, low);
        put(rt, self + 0x14u, high);
        put(rt, self + 0xCu, count);
        if (static_cast<s32>(count) <= 0) {
            proceed = false;
        } else {
            u32 index = 0u;
            u32 slot = self + 0x2Cu;
            do {
                call_set(rt, ctx, 0x0887B980u, {slot, word(rt, self + 0x10u), word(rt, self + 0x14u)});
                ++index;
                slot += 0x38u;
            } while (static_cast<s32>(index) < static_cast<s32>(word(rt, self + 0xCu)));
            put(rt, self + 0x24u, word(rt, self + 0x24u) | 0x40000000u);
        }
    } else {
        count = word(rt, self + 0xCu);
    }
    if (proceed && static_cast<s32>(count) > 0 && word(rt, self) == 0u) {
        const u32 made = call_set(rt, ctx, 0x08B62344u, {0x64u});
        ctx.gpr[16] = made;
        call_set(rt, ctx, 0x088A31B4u, {made, word(rt, self + 0xCu)});
        put(rt, self, made);
        call_set(rt, ctx, word(rt, word(rt, made) + 0x8u), {made});
        const u32 owner = word(rt, self);
        call_set(rt, ctx, word(rt, word(rt, owner) + 0x68u), {owner, 0u, 0u});
    }
    const u32 pending = word(rt, self + 0x4u);
    if (pending != 0u) {
        ctx.gpr[2] = pending;
        return;
    }
    const u32 made = call_set(rt, ctx, 0x08B62344u, {0x44u});
    ctx.gpr[16] = made;
    call_set(rt, ctx, 0x088982C4u, {made});
    const u32 owner = word(rt, self);
    put(rt, self + 0x4u, made);
    call_set(rt, ctx, 0x08898664u, {made, word(rt, owner + 0x54u)});
    const u32 last = word(rt, self + 0x4u);
    const u32 target = word(rt, word(rt, last) + 0x14u);
    ctx.gpr[2] = word(rt, last);
    tail_call(ctx, target, {last, 0u, 0u, 0u});
}
#undef G
#undef load8
#undef load16
#undef store8
#undef store16

} // namespace hot_batch_305
} // namespace gt::game

#define HOT305(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_305::name, gt::ReturnKind::kind)
// HOT305(0x0880B184u, func_0880B184, Word);  // no comparable synthetic case yet
HOT305(0x0887BB3Cu, func_0887BB3C, Word);
